/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM7 boot (Part 2), matching reconstruction
  File:     boot_main.c

  Firmware-specific code (non-SDK) of the boot part: NitroSpMain, the ARM7 main
  function called by crt0 (_start). It initialises the hardware and the SDK subsystems, starts
  the NVRAM worker thread, loads the GUI part, then runs a VBlank-paced
  service loop driven by a state word shared with the ARM9
  (HW_RED_RESERVED + 0x84): the ARM9 requests states through PXI tag 2
  (boot_PxiSystemCallback, boot_load.c) and the loop performs them until the
  final hand-over to the loaded ARM7 code.

  States of the service loop:
    2 idle (takes the requested state, if any)     3 wait for the ARM9 go
    4 run the ARM9-provided step until it returns -2
    5 load the ARM9 parts, then 7                  6 hand-over when the ARM9 is in state 7
    7 idle, ARM9 parts loaded                      8 run the step once, then flush (ARM9 side)
    9 restart: copy the jump code to WRAM and run it when the ARM9 is in state 9

  Original functions: 0x037FAD68 .. 0x037FAFEB (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space (see docs/method/toolchain_identification.md).
  Check:    python tools/match/check.py --part arm7boot src/match/arm7boot/user/boot_main.c --asm
 *---------------------------------------------------------------------------*/

#include <nitro.h>

/*---------------------------------------------------------------------------*
    Shared area (HW_RED_RESERVED = 0x027FF800). The loop reads the ARM7 state
    through the block pointer and writes it through the absolute address, as
    the firmware does (two literals).
 *---------------------------------------------------------------------------*/
typedef struct FWBootSync
{
    u8      reserved[0x20];
    vu32    arm9State;                  /* 0x027FF880 */
    vu32    arm7State;                  /* 0x027FF884 */
}
FWBootSync;
#define FW_BOOT_SYNC                ((FWBootSync *)(HW_RED_RESERVED + 0x60))
#define FW_ARM7_STATE               (*(vu32 *)(HW_RED_RESERVED + 0x84))
#define FW_ARM9_STATE               (*(vu32 *)(HW_RED_RESERVED + 0x80))
#define FW_BOOT_STATUS              (*(vu32 *)(HW_RED_RESERVED + 0x90))  /* see boot_load.c FWBootShared */
#define FW_BIOS_CARD_SEQUENCE_NO    (*(vu16 *)(HW_RED_RESERVED + 0x10))  /* BIOS SharedWork.cardSequenceNo (6 = only set the check flag) */

/* bits of the boot status word (names shared with src/match/arm9boot/user/fw_boot9.h) */
#define FW_STATUS_ARM9_GO           0x20000000  /* the ARM9 sent the cartridge information */
#define FW_STATUS_CARD              0x00000002  /* DS card with a valid header */
#define FW_STATUS_CARD_BAD_LOGO     0x00000004  /* DS card logo different from the BIOS one */
#define FW_STATUS_CARD_LOADED       0x00000200  /* card program loaded */
#define FW_BIOS_CARD_CHECKED            (-2)
#define FW_CARD_LOCK_ID             0xAC

#define FW_ARM7_STATE_IDLE          2
#define FW_ARM7_STATE_WAIT_GO       3
#define FW_ARM7_STATE_LOAD_CARD      4
#define FW_ARM7_STATE_LOAD_ARM9     5
#define FW_ARM7_STATE_HANDOVER      6
#define FW_ARM7_STATE_LOADED        7
#define FW_ARM7_STATE_SKIP_CARD          8
#define FW_ARM7_STATE_AGB_MODE       9

/* main memory cleared at start: 0x800 bytes at 0x023FE800 (no SDK name; 4 MB mirror of the shared area) */
#define FW_MAIN_CLEAR_AREA          ((void *)0x023FE800)
#define FW_MAIN_CLEAR_SIZE          0x800
/* DS Lite TV-out control (docs/analysis/tvout_patch_analysis.md), set to 0xFFFF */
#define FW_DSL_TVCTL0               (*(vu16 *)0x04001080)
#define FW_IPCSYNC_HANDOVER         0x2100      /* send IRQ + output value 1 */
#define FW_PXI_TAG_SYSTEM_REQ       ((PXIFifoTag)2)
#define FW_NVRAM_THREAD_PRIO        14
#define FW_NVRAM_THREAD_STACK_SIZE  0x400
#define FW_AGB_MODE_CODE_SIZE        0x400
#define FW_AGB_MODE_WAIT             0x1000

extern u32      nvramDevice;            /* 0x038053AC */
extern OSThread nvramThread;            /* 0x038053EC */
extern u32      nvramThreadStack[];     /* 0x03805464 .. 0x03805864 */
extern u32      bootBiosCardIntr;       /* 0x038053A8: BIOS CardIntr, set by boot_GetBiosProcs */
extern u32      bootBiosCardLoadStep;   /* 0x038053A4: BIOS CalledFormIPL2 (returns -2 once the REG_PAUSE check flag is set) */
extern u32      bootRequestedState;     /* 0x03805398 */
extern u8       arm7_data_end[];        /* 0x03807A94, linker symbol */

/* code outside this part, reached at fixed addresses */
void    boot_SetHandOverCallback(void (*func)(void));   /* 0x0380F618, boot_reset.c (WRAM autoload) */
void    boot_WramHandOver(void);                         /* 0x037F8148, boot_patch.c (shared WRAM autoload) */
void    gui_Startup(void);                               /* 0x023002EC, Part 4 (ARM7 GUI, main memory): arm7gui/user/gui_main.c */

/* other units */
void    PMi_SetControl(u32 bits);                        /* 0x03804434 */
void    boot_InitRtcStatus(void);
BOOL    boot_LoadWifiCalibration(void);
void    boot_GetBiosProcs(void);
void    boot_ReadFirmwareHeader(void);
void    boot_LoadGuiData(void);
void    boot_ClearUnusedRam(void);
void    boot_SetStatusFlag(u32 flags);
void    boot_LoadGuiCode(void);
void    boot_Arm7Finalize(void);
void    boot_EnterAgbMode(void);
void    boot_NvramThread(void *arg);
void    boot_VBlankLedUpdate(void);
void    boot_RequestHandOver(void);
void    boot_PxiSystemCallback(PXIFifoTag tag, u32 data, BOOL err);

void    NitroSpMain(void);

/*---------------------------------------------------------------------------*
  Name:         NitroSpMain

  Description:  ARM7 main function (named arm7_main in Ghidra before 2026-09-23). Initialises the hardware (sound power,
                SIO, RTC interrupts, WiFi calibration), the OS and the SPI,
                sound and RTC subsystems, starts the NVRAM worker thread,
                installs the VBlank LED blink handler, loads the GUI part,
                then serves the states requested by the ARM9 until the
                hand-over (see the file header).

  Arguments:    None.

  Returns:      None (returns only after the hand-over).

  Original:     0x037FAD68
 *---------------------------------------------------------------------------*/
void NitroSpMain(void)
{
    FWBootSync *sync;

    SVC_CpuClearFast(0, FW_MAIN_CLEAR_AREA, FW_MAIN_CLEAR_SIZE);
    FW_DSL_TVCTL0 = 0xFFFF;
    reg_EXI_SIOCNT = REG_EXI_SIOCNT_BITLEN_MASK;
    reg_EXI_SIODATA32 = 0;
    *(vu32 *)REG_SIOCNT_ADDR = 0;
    PMi_SetControl(1);
    reg_SND_POWCNT = REG_SND_POWCNT_SPE_MASK;
    SVC_SetSoundBias(0x10);
    boot_InitRtcStatus();
    OS_Init();
    boot_SetHandOverCallback(boot_RequestHandOver);
    (void)boot_LoadWifiCalibration();
    OS_SetArenaLo(OS_ARENA_WRAM_SUBPRIV, arm7_data_end);
    OS_SetArenaHi(OS_ARENA_WRAM_SUBPRIV, (void *)(HW_PRV_WRAM_END - 0xA00));
    (void)PAD_InitXYButton();
    SPI_Init(2);
    SND_Init(3);
    RTC_Init(8);
    nvramDevice = (u32)OS_GetLockID();
    PXI_SetFifoRecvCallback(FW_PXI_TAG_SYSTEM_REQ, boot_PxiSystemCallback);
    OS_CreateThread(&nvramThread, (void (*)(void *))boot_NvramThread, NULL,
                    nvramThreadStack, FW_NVRAM_THREAD_STACK_SIZE, FW_NVRAM_THREAD_PRIO);
    boot_GetBiosProcs();
    (void)OS_SetIrqFunction(REG_OS_IE_MC_MASK, (OSIrqFunction)bootBiosCardIntr);
    (void)OS_SetIrqFunction(OS_IE_V_BLANK, boot_VBlankLedUpdate);
    (void)OS_EnableIrqMask(OS_IE_V_BLANK);
    (void)OS_EnableInterrupts();
    (void)GX_VBlankIntr(TRUE);
    (void)OS_EnableIrq();
    boot_ReadFirmwareHeader();
    boot_LoadGuiData();

    FW_ARM7_STATE = FW_ARM7_STATE_WAIT_GO;
    sync = FW_BOOT_SYNC;
    while (1)
    {
        OS_WaitInterrupt(TRUE, OS_IE_V_BLANK);
        if (sync->arm7State == FW_ARM7_STATE_WAIT_GO)
        {
            if (FW_BOOT_STATUS & FW_STATUS_ARM9_GO)
            {
                if ((FW_BOOT_STATUS & FW_STATUS_CARD) && !(FW_BOOT_STATUS & FW_STATUS_CARD_BAD_LOGO))
                {
                    boot_ClearUnusedRam();
                    (void)OS_UnlockCard(FW_CARD_LOCK_ID);
                    FW_ARM7_STATE = FW_ARM7_STATE_LOAD_CARD;
                }
                else
                {
                    FW_ARM7_STATE = FW_ARM7_STATE_IDLE;
                }
            }
        }
        else if (sync->arm7State == FW_ARM7_STATE_LOAD_CARD)
        {
            if (((int (*)(void))bootBiosCardLoadStep)() == FW_BIOS_CARD_CHECKED)
            {
                (void)OS_LockCard(FW_CARD_LOCK_ID);
                boot_SetStatusFlag(FW_STATUS_CARD_LOADED);
                FW_ARM7_STATE = FW_ARM7_STATE_IDLE;
            }
        }
        else if (sync->arm7State == FW_ARM7_STATE_IDLE || sync->arm7State == FW_ARM7_STATE_LOADED)
        {
            if (bootRequestedState)
            {
                FW_ARM7_STATE = bootRequestedState;
                bootRequestedState = 0;
            }
        }
        else if (sync->arm7State == FW_ARM7_STATE_HANDOVER)
        {
            if (FW_ARM9_STATE == FW_ARM7_STATE_LOADED)
            {
                (void)OS_DisableIrq();
                (void)OS_SetIrqMask(0);
                boot_WramHandOver();
                boot_Arm7Finalize();
                reg_PXI_MAINPINTF = FW_IPCSYNC_HANDOVER;
                return;
            }
        }
        else if (sync->arm7State == FW_ARM7_STATE_LOAD_ARM9)
        {
            boot_LoadGuiCode();
            FW_ARM7_STATE = FW_ARM7_STATE_LOADED;
        }
        else if (sync->arm7State == FW_ARM7_STATE_SKIP_CARD)
        {
            FW_BIOS_CARD_SEQUENCE_NO = FW_ARM7_STATE_HANDOVER;
            ((void (*)(void))bootBiosCardLoadStep)();
            gui_Startup();
            FW_ARM7_STATE = FW_ARM7_STATE_IDLE;
        }
        else if (sync->arm7State == FW_ARM7_STATE_AGB_MODE)
        {
            if (FW_ARM9_STATE == FW_ARM7_STATE_AGB_MODE)
            {
                (void)OS_DisableIrq();
                SVC_CpuCopyFast(boot_EnterAgbMode, (void *)HW_WRAM, FW_AGB_MODE_CODE_SIZE);
                SVC_ResetSoundBias(0x10);
                SVC_WaitByLoop(FW_AGB_MODE_WAIT);
                ((void (*)(void))HW_WRAM)();
            }
        }
    }
}
