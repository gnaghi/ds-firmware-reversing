/*
 * boot.c  --  ARM7 boot sequence of the firmware (Part 2)
 *
 * Clean-room implementation from the behaviour spec:
 *   kameware/docs/spec/03_arm7_boot.md (crt0 3.2, main init 3.3, service loop 3.5,
 *   parts loading 3.14, card boot 3.15, hand-over 3.16, GBA mode 3.18) and
 *   kameware/docs/spec/05_pxi_shared_memory.md (tags 1/2, status word, locks).
 *
 * The runtime (OS_, SVC_, MIi_, PXI_, PAD_, CTRDG_) is the clean-room
 * runtime of src/arm7/rt/ (fw_os.h). Traceability: "Original: name @ addr"
 * refers to the Ghidra function of arm7boot_rebased.bin (base 0x037FA800).
 */

#include "fw_os.h"
#include "fw_hw.h"
#include "fw_boot.h"
#include "fw_nvram.h"   /* boot worker thread, firmware header             */
#include "fw_pm.h"      /* Pm_SetControlBits, boot_VBlankLedUpdate          */
#include "fw_spi.h"

/* ======================================================================== */
/* Hardware registers (GBATEK)                                               */
/* ======================================================================== */

#define REG_IME_WORD        (*(vu32 *)0x04000208)
#define REG_DISPSTAT        (*(vu16 *)0x04000004)
#define REG_VCOUNT          (*(vu16 *)0x04000006)
#define REG_SIODATA32       (*(vu32 *)0x04000120)
#define REG_SIOCNT          (*(vu16 *)0x04000128)
#define REG_SIOCNT_WORD     (*(vu32 *)0x04000128)
#define REG_IPCSYNC         (*(vu16 *)0x04000180)
#define REG_IPCFIFOCNT      (*(vu16 *)0x04000184)
#define REG_POWCNT2         (*(vu16 *)0x04000304)

#define IME_DISABLE_WORD    0x04000000u     /* written by crt0: bit 0 clear   */
#define DISPSTAT_VBLANK_IRQ 0x0008
#define SIOCNT_NORMAL_32BIT 0x1000
#define POWCNT2_SOUND_ON    0x0001
#define IPCFIFOCNT_SHUTDOWN 0x4008          /* send clear + error ack, off   */
#define IPCSYNC_HANDOVER    0x2100          /* IRQ to the ARM9, output 1     */

/* BIOS CpuSet control: 32-bit units (bit 26), fixed source (bit 24). */
#define CPUSET_FILL32(words)   (((words) & 0x001FFFFF) | 0x05000000)
#define CPUSET_COPY32(words)   (((words) & 0x001FFFFF) | 0x04000000)

/* ======================================================================== */
/* Memory map (kameware/docs/spec/03_arm7_boot.md, 05 section 10)                     */
/* ======================================================================== */

#define WRAM_BSS_END            0x03807A94  /* end of Part 2 .bss           */
#define WRAM_PRIVATE_START      0x03800000
#define WRAM_CLEAR_END          0x0380FF00  /* BIOS stacks above are kept   */
#define WRAM_ARENA_END          0x0380F600  /* autoload 2 starts here       */
#define ARM7_IRQ_VECTOR         (*(vu32 *)0x0380FFFC)
#define SHARED_WRAM_ROUTINE     0x037F8000  /* GBA-mode routine destination */
#define AGB_ROUTINE_SIZE        0x400
#define AGB_BIAS_STEP_DELAY     0x10
#define AGB_PRE_JUMP_WAIT_LOOPS 0x1000
#define SOUND_BIAS_STEP_DELAY   0x10

#define MAIN_MEMORY_PROBE       ((vu16 *)0x027FFFFA)
#define MAIN_MEMORY_4MB_MIRROR  0x00400000  /* probe compared 4 MB lower    */
#define MAIN_MEMORY_SIZE_4MB    1
#define MAIN_MEMORY_SIZE_8MB    2

#define DOWNLOAD_PARAM_BLOCK    0x023FE800  /* cleared at start, 0x800 bytes */
#define DOWNLOAD_PARAM_SIZE     0x800

#define LOAD_BUFFER             0x022C0000  /* parts 3, 4, 5 load buffer    */
#define LOAD_BUFFER_MAX         0x40000
#define PART4_RUN_ADDRESS       0x02300200
#define PART4_LIMIT             0x02300000
#define CARD_CLEAR_LOW          0x02010000
#define CARD_CLEAR_HIGH         0x02300000

/* Shared words in main memory. */
#define SHARED_CARD_SEQUENCE_NO (*(vu32 *)0x027FF810)
#define SHARED_PART4_RUN_ADDR   (*(vu32 *)0x027FF86C)
#define SHARED_PART4_LOAD_ADDR  (*(vu32 *)0x027FF870)
#define SHARED_PART5_CRC        (*(vu16 *)0x027FF874)
#define SHARED_PARTS34_CRC      (*(vu16 *)0x027FF876)
#define SHARED_PARTS34_END      (*(vu32 *)0x027FF87C)
#define SHARED_ARM9_STATE       (*(vu32 *)0x027FF880)
#define SHARED_ARM7_STATE       (*(vu32 *)0x027FF884)
#define SHARED_STATUS_LOCK      ((OSLockWord *)0x027FF888)
#define SHARED_STATUS_WORD      (*(vu32 *)0x027FF890)

/* Card ROM header copy (0x027FFE00). */
#define ROM_HEADER_ARM9_RAM_ADDR  (*(vu32 *)0x027FFE28)
#define ROM_HEADER_ARM9_SIZE      (*(vu32 *)0x027FFE2C)

/* Firmware flash header fields (in g_fwHeaderBuf). */
#define FWHDR_PART3_OFFSET      0x00        /* u16, x8                      */
#define FWHDR_PART4_OFFSET      0x02        /* u16, x8                      */
#define FWHDR_PARTS34_CRC       0x04        /* u16                          */
#define FWHDR_PART5_OFFSET      0x16        /* u16, x8                      */
#define FWHDR_PART5_CRC         0x26        /* u16                          */

/* Boot status word bits (05 section 10.3). */
#define BOOT_STATUS_AGB           0x00000001
#define BOOT_STATUS_CARD          0x00000002
#define BOOT_STATUS_CARD_BAD_LOGO 0x00000004
#define BOOT_STATUS_CARD_LOADED   0x00000200
#define BOOT_STATUS_GUI_LOADED    0x00001000
#define BOOT_STATUS_DATA_LOADED   0x00002000
#define BOOT_STATUS_ARM9_GO       0x20000000

/* ARM9 states read by the ARM7 (05 section 10.4). */
#define ARM9_STATE_READY_FOR_HANDOVER  7
#define ARM9_STATE_READY_FOR_AGB       9

/* Value written to cardSequenceNo before the "check only" BIOS call. */
#define CARD_SEQUENCE_CHECK_ONLY 6
#define BIOS_CARD_LOAD_COMPLETE  (-2)

/* Tag-2 request codes (05 section 4.1). */
#define BOOT_REQUEST_HANDOVER    3
#define BOOT_REQUEST_AGB_MODE    4
#define BOOT_REQUEST_LOAD_PARTS  6
#define BOOT_REQUEST_START_GUI   7

#define BOOT_PXI_TAG_SYSTEM      2

/* Threads, priorities and stacks (03 section 3.4.2). */
#define SPI_THREAD_PRIORITY      2
#define SND_THREAD_PRIORITY      3
#define RTC_THREAD_PRIORITY      8
#define NVRAM_THREAD_PRIORITY    14
#define NVRAM_THREAD_STACK_SIZE  0x400

/* SWI 0x1D unmasking key: the word whose bytes are 'I', '2', 0, 0. */
#define BIOS_PROCS_KEY           0x00003249u

/* ======================================================================== */
/* External code                                                             */
/* ======================================================================== */

/* Autoload sections (WRAM hand-over code, spec 03 sections 3.16, 3.17). */
extern void boot_SetHandOverCallback(void (*handOver)(void)); /* @ 0x0380F618 */
extern void boot_WramHandOver(void);                          /* @ 0x037F8148 */
extern void boot_StartProgram(void);                          /* @ 0x0380F818 */

/* Part 4 entry point (ARM7 GUI part, run from main memory). */
extern void gui_Startup(void);                                /* @ 0x023002EC */

/* RTC boot alarm reset (boot/rtc.c) and WiFi calibration (boot/wifi_nic.c). */
extern void boot_InitRtcStatus(void);
extern BOOL boot_LoadWifiCalibration(void);

/* Linker-provided autoload table (crt0). */
extern const BootAutoloadTable g_bootAutoloadTable;

/* ======================================================================== */
/* Boot state                                                                */
/* ======================================================================== */

u16 g_nvramLockId;                          /* lock ID of the NVRAM worker      */

static OSThread     sNvramThread;
static NvramCommand sNvramCommand;
static u32          sNvramStack[NVRAM_THREAD_STACK_SIZE / sizeof(u32)];
OSThread           *g_nvramThread = &sNvramThread;
NvramCommand       *g_nvramCmd    = &sNvramCommand;

static volatile u32 sPendingRequest;        /* next state requested (0 = none) */

/* BIOS procedures returned (masked) by SWI 0x1D (spec 03 section 3.15.1). */
static void (*sBiosCardIntr)(void);
static s32  (*sBiosCalledFormIPL2)(void);
static void (*sBiosSetPause2Agb)(void);

/* ======================================================================== */
/* crt0  --  Original: _start @ 0x037FA800 (ARM), spec 03 section 3.2         */
/* (Stack set-up per CPU mode belongs to the assembly start-up, see TODO.)    */
/* ======================================================================== */

/* Original: do_autoload @ 0x037FA8B8
 * Copies each autoload section from the image, zeroes its .bss, then zeroes
 * the static .bss of Part 2. */
void boot_DoAutoload(void)
{
    const BootAutoloadTable *table = &g_bootAutoloadTable;
    const BootAutoloadEntry *entry;
    const u32 *source = table->imageData;
    u32 *word;

    for (entry = table->first; entry != table->last; entry++) {
        u32 *dest     = entry->runAddress;
        u32 *copyEnd  = (u32 *)((u8 *)dest + entry->copySize);
        u32 *bssEnd;

        while (dest < copyEnd)
            *dest++ = *source++;
        bssEnd = (u32 *)((u8 *)dest + entry->bssSize);
        while (dest < bssEnd)
            *dest++ = 0;
    }

    for (word = table->staticBssStart; word < table->staticBssEnd; word++)
        *word = 0;
}

/* Original: detect_main_memory_size @ 0x037FA92C
 * Writes 0 then 1 to the probe halfword and compares it with the same
 * address 4 MB lower: mirrored both times = 4 MB console. */
void boot_DetectMainMemorySize(void)
{
    vu16 *probe  = MAIN_MEMORY_PROBE;
    vu16 *mirror = (vu16 *)((u32)probe - MAIN_MEMORY_4MB_MIRROR);
    u16   size   = MAIN_MEMORY_SIZE_4MB;
    u16   value;

    for (value = 0; value < 2; value++) {
        *probe = value;
        if (*mirror != value) {
            size = MAIN_MEMORY_SIZE_8MB;
            break;
        }
    }
    *probe = size;
}

/* Original: _start @ 0x037FA800 */
void boot_Start(void)
{
    u32 *word;

    REG_IME_WORD = IME_DISABLE_WORD;

    /* Clear private WRAM above .bss, keeping the BIOS stacks in use. */
    word = (u32 *)(WRAM_BSS_END > WRAM_PRIVATE_START ? WRAM_BSS_END : WRAM_PRIVATE_START);
    for (; (u32)word < WRAM_CLEAR_END; word++)
        *word = 0;

    /* TODO (spec 03 section 3.2 step 3): SVC/IRQ/SYS stacks are set by the
     * assembly start-up (crt0/linker script not written yet). */

    boot_DoAutoload();
    boot_DetectMainMemorySize();
    ARM7_IRQ_VECTOR = (u32)arm7_irq_handler;

    NitroSpMain();
    boot_StartProgram();               /* NitroSpMain returns only for a hand-over */
}

/* ======================================================================== */
/* boot_GetBiosProcs  --  Original @ 0x037FA96C (named boot_ComputeSyncSeed)  */
/* SWI 0x1D returns r0 = CalledFormIPL2 ^ CardIntr, r1 = CardIntr ^ key,     */
/* r3 = SetPause2Agb ^ CalledFormIPL2 (spec 03 section 3.15.1).              */
/* ======================================================================== */

void boot_GetBiosProcs(void)
{
    register u32 maskedIpl2 __asm__("r0");
    register u32 maskedCardIntr __asm__("r1");
    register u32 maskedPause2Agb __asm__("r3");
    u32 cardIntr, calledFormIpl2, setPause2Agb;

    __asm__ volatile ("swi 0x1D\n\tnop"
                      : "=r" (maskedIpl2), "=r" (maskedCardIntr), "=r" (maskedPause2Agb)
                      :
                      : "r2", "r12", "lr", "memory", "cc");

    cardIntr       = maskedCardIntr ^ BIOS_PROCS_KEY;
    calledFormIpl2 = cardIntr ^ maskedIpl2;
    setPause2Agb   = calledFormIpl2 ^ maskedPause2Agb;

    sBiosCardIntr       = (void (*)(void))cardIntr;
    sBiosCalledFormIPL2 = (s32 (*)(void))calledFormIpl2;
    sBiosSetPause2Agb   = (void (*)(void))setPause2Agb;
}

/* ======================================================================== */
/* boot_EnterAgbMode  --  Original @ 0x037FA998 (ARM, named                  */
/* boot_SyncJumpThread). GBA-mode routine, copied to shared WRAM 0x037F8000 */
/* and run from there (spec 03 section 3.18 step 5): announce state 10,     */
/* wait for VCOUNT = 200, then the BIOS switch, which never returns.        */
/* ======================================================================== */

#define ARM7_STATE_AGB_SWITCH   10
#define AGB_SWITCH_VCOUNT       200

__attribute__((target("arm"), noinline, noreturn))
void boot_EnterAgbMode(void)
{
    void (*setPause2Agb)(void) = sBiosSetPause2Agb;

    SHARED_ARM7_STATE = ARM7_STATE_AGB_SWITCH;
    while (REG_VCOUNT != AGB_SWITCH_VCOUNT)
        ;
    setPause2Agb();
    for (;;)
        ;
}

/* ======================================================================== */
/* boot_Arm7Finalize  --  Original @ 0x037FA9E4                              */
/* Hardware clean-up before a hand-over (spec 03 section 3.16.2, steps 3-6;  */
/* IME/IE are already 0 and the old-game patch has run).                     */
/* ======================================================================== */

static void boot_FillWords32(u32 start, u32 end)
{
    u32 zero = 0;
    SVC_CpuSet(&zero, (void *)start, CPUSET_FILL32((end - start) / 4));
}

void boot_Arm7Finalize(void)
{
    u32 dmaNo;

    boot_FillWords32(WRAM_BSS_END, WRAM_ARENA_END);    /* .bss tail + heap   */

    for (dmaNo = 0; dmaNo < 4; dmaNo++)
        MIi_StopDmaChannel(dmaNo);
    boot_FillWords32(0x040000B0, 0x0400013C);   /* DMA, timers, SIO/key/RCNT/RTC */
    boot_FillWords32(0x04000400, 0x04000504);   /* sound channels + SOUNDCNT     */
    boot_FillWords32(0x04000508, 0x0400051C);   /* sound capture                 */

    REG_DISPSTAT   = 0;
    REG_SPICNT     = 0;
    REG_IPCFIFOCNT = IPCFIFOCNT_SHUTDOWN;

    /* Acknowledge every pending interrupt (IF), IE was already cleared. */
    FW_REG_IF = 0xFFFFFFFF;
}

/* ======================================================================== */
/* Parts loading (spec 03 section 3.14)                                      */
/* ======================================================================== */

static u16 boot_HeaderHalfword(u32 offset)
{
    return *(const u16 *)(g_fwHeaderBuf + offset);
}

/* Original: boot_LoadGuiCode @ 0x037FAA90 (named boot_LoadArm9Parts)
 * Loads parts 3 and 4 into the load buffer. Part 4 follows part 3: its
 * address comes from the stored length that the worker left in the
 * command block's size field. */
void boot_LoadGuiCode(void)
{
    u32 part4Address;

    SHARED_PARTS34_CRC    = boot_HeaderHalfword(FWHDR_PARTS34_CRC);
    SHARED_PART4_RUN_ADDR = PART4_RUN_ADDRESS;

    boot_PostNvramCommand((u32)boot_HeaderHalfword(FWHDR_PART3_OFFSET) << 3,
                          (void *)LOAD_BUFFER, 0, LOAD_BUFFER_MAX, NVRAM_MODE_PART);

    part4Address = LOAD_BUFFER + g_nvramCmd->size;
    SHARED_PART4_LOAD_ADDR = part4Address;
    boot_PostNvramCommand((u32)boot_HeaderHalfword(FWHDR_PART4_OFFSET) << 3,
                          (void *)part4Address, 0, PART4_LIMIT - part4Address,
                          NVRAM_MODE_PART);

    SHARED_PARTS34_END = part4Address + g_nvramCmd->size;
    boot_SetStatusFlag(BOOT_STATUS_GUI_LOADED);
}

/* Original: boot_LoadGuiData @ 0x037FAB20 (named boot_LoadGuiPart)
 * Loads part 5 (GUI data) into the load buffer. */
void boot_LoadGuiData(void)
{
    SHARED_PART5_CRC = boot_HeaderHalfword(FWHDR_PART5_CRC);
    boot_PostNvramCommand((u32)boot_HeaderHalfword(FWHDR_PART5_OFFSET) << 3,
                          (void *)LOAD_BUFFER, 0, LOAD_BUFFER_MAX, NVRAM_MODE_PART);
    boot_SetStatusFlag(BOOT_STATUS_DATA_LOADED);
}

/* ======================================================================== */
/* boot_ClearUnusedRam  --  Original @ 0x037FAB8C                            */
/* Before the card load: clear [0x02010000, ARM9 RAM address) and            */
/* [ARM9 address + ARM9 size, 0x02300000) when non-empty (spec 03 3.15.2).   */
/* ======================================================================== */

void boot_ClearUnusedRam(void)
{
    u32 arm9Start = ROM_HEADER_ARM9_RAM_ADDR;
    u32 arm9End   = arm9Start + ROM_HEADER_ARM9_SIZE;

    if (CARD_CLEAR_LOW < arm9Start)
        boot_FillWords32(CARD_CLEAR_LOW, arm9Start);
    if (arm9End < CARD_CLEAR_HIGH)
        boot_FillWords32(arm9End, CARD_CLEAR_HIGH);
}

/* ======================================================================== */
/* Requests and status word                                                  */
/* ======================================================================== */

/* Original: boot_RequestHandOver @ 0x037FAD00 -- hand-over callback (tag 1). */
void boot_RequestHandOver(void)
{
    sPendingRequest = BOOT_ST_HANDOVER;
}

/* Original: boot_PxiSystemCallback @ 0x037FAD0C -- tag-2 boot requests.
 * Stores the requested state; a newer request overwrites a pending one;
 * unknown codes are ignored. */
void boot_PxiSystemCallback(u32 tag, u32 data, BOOL err)
{
    (void)tag;
    (void)err;

    switch (data) {
    case BOOT_REQUEST_HANDOVER:   sPendingRequest = BOOT_ST_HANDOVER;   break;
    case BOOT_REQUEST_AGB_MODE:   sPendingRequest = BOOT_ST_AGB_MODE;   break;
    case BOOT_REQUEST_LOAD_PARTS: sPendingRequest = BOOT_ST_LOAD_PARTS; break;
    case BOOT_REQUEST_START_GUI:  sPendingRequest = BOOT_ST_START_GUI;  break;
    default:                                                            break;
    }
}

/* Original: boot_SetStatusFlag @ 0x037FAD40
 * ORs `flags` into the boot status word under its lock (fixed ID 0xAE). */
void boot_SetStatusFlag(u32 flags)
{
    OS_LockByWord(OS_LOCK_ID_STATUS_WORD, SHARED_STATUS_LOCK, NULL);
    SHARED_STATUS_WORD |= flags;
    OS_UnlockByWord(OS_LOCK_ID_STATUS_WORD, SHARED_STATUS_LOCK, NULL);
}

/* ======================================================================== */
/* NitroSpMain  --  Original @ 0x037FAD68 (Thumb, named arm7_main before)    */
/* ======================================================================== */

/* ------------------------------------------------------------------------ */
/* DS-Lite TV video output (see docs/analysis/tvout_patch_analysis.md).              */
/*                                                                          */
/* NIOUFW_TVOUT = 0 (default): original behaviour, TVCTL0 = 0xFFFF.          */
/* NIOUFW_TVOUT = 1: behaviour of the "ndstvout" firmware -- no write       */
/*   to TVCTL0, then TVEN = 1 and TVMODE = 0x4000. Requires the composite   */
/*   DAC board on the top-screen connector (Lost-NDS-TV).                   */
/* Must stay before the SIO init (same position as the original sequence).  */
/* ------------------------------------------------------------------------ */
#ifndef NIOUFW_TVOUT
#define NIOUFW_TVOUT 0
#endif

static void boot_InitDsLiteVideoOut(void)
{
#if NIOUFW_TVOUT
    REG_DSL_TVEN   = DSL_TVEN_ON;
    REG_DSL_TVMODE = DSL_TVMODE_DEFAULT;
#else
    REG_DSL_TVCTL0 = DSL_TVCTL0_OFF;
#endif
}

/* Main initialisation (spec 03 section 3.3). */
static void boot_InitSystem(void)
{
    boot_FillWords32(DOWNLOAD_PARAM_BLOCK, DOWNLOAD_PARAM_BLOCK + DOWNLOAD_PARAM_SIZE);
    boot_InitDsLiteVideoOut();
    REG_SIOCNT      = SIOCNT_NORMAL_32BIT;
    REG_SIODATA32   = 0;
    REG_SIOCNT_WORD = 0;

    Pm_SetControlBits(PM_CTL_SOUND_AMP);    /* sound amplifier on            */
    REG_POWCNT2 = POWCNT2_SOUND_ON;         /* sound circuit on, WiFi off    */
    SVC_SetSoundBias(SOUND_BIAS_STEP_DELAY);
    boot_InitRtcStatus();                   /* before OS_Init (spec 3.21 #1) */

    OS_Init();
    boot_SetHandOverCallback(boot_RequestHandOver);   /* tag 1, boot type   */
    boot_LoadWifiCalibration();                       /* result ignored     */

    OS_SetArenaLo(OS_ARENA_WRAM_SUBPRIV, (void *)WRAM_BSS_END);
    OS_SetArenaHi(OS_ARENA_WRAM_SUBPRIV, (void *)WRAM_ARENA_END);
    PAD_InitXYButton();

    SPI_Init(SPI_THREAD_PRIORITY);          /* publishes tags 4, 6, 8 ready  */
    SND_Init(SND_THREAD_PRIORITY);          /* tag 7                         */
    RTC_Init(RTC_THREAD_PRIORITY);          /* tag 5                         */

    g_nvramLockId = (u16)OS_GetLockID();
    PXI_SetFifoRecvCallback(BOOT_PXI_TAG_SYSTEM, boot_PxiSystemCallback);
    OS_CreateThread(&sNvramThread, boot_NvramThread, NULL,
                    sNvramStack, sizeof(sNvramStack), NVRAM_THREAD_PRIORITY);
    boot_GetBiosProcs();

    /* Interrupts: card -> BIOS CardIntr, VBlank -> LED step + check flag.
     * The card source is the card data-transfer interrupt (SDK "MC"); its IE
     * bit is left to the BIOS loader (spec 03 section 3.4.3, inferred). */
    OS_SetIrqFunction(OS_IE_CARD_DATA, sBiosCardIntr);
    OS_SetIrqFunction(OS_IE_VBLANK, boot_VBlankLedUpdate);
    OS_EnableIrqMask(OS_IE_VBLANK);
    OS_EnableInterrupts();
    REG_DISPSTAT |= DISPSTAT_VBLANK_IRQ;
    FW_REG_IME = 1;

    boot_ReadFirmwareHeader();
    boot_LoadGuiData();
}

/* GBA mode (spec 03 section 3.18): run the routine from shared WRAM. */
static void boot_StartAgbMode(void)
{
    OS_DisableInterrupts();
    SVC_CpuSetFast((const void *)boot_EnterAgbMode, (void *)SHARED_WRAM_ROUTINE,
                   AGB_ROUTINE_SIZE / 4);
    SVC_ResetSoundBias(AGB_BIAS_STEP_DELAY);
    SVC_WaitByLoop(AGB_PRE_JUMP_WAIT_LOOPS);
    ((void (*)(void))SHARED_WRAM_ROUTINE)();
}

void NitroSpMain(void)
{
    boot_InitSystem();

    /* Service loop (spec 03 section 3.5): one step per VBlank. */
    SHARED_ARM7_STATE = BOOT_ST_WAIT_GO;
    for (;;) {
        u32 status;

        OS_WaitIrq(TRUE, OS_IE_VBLANK);

        switch (SHARED_ARM7_STATE) {
        case BOOT_ST_WAIT_GO:
            status = SHARED_STATUS_WORD;
            if (status & BOOT_STATUS_ARM9_GO) {
                if ((status & BOOT_STATUS_CARD) && !(status & BOOT_STATUS_CARD_BAD_LOGO)) {
                    boot_ClearUnusedRam();
                    OS_UnlockCard(OS_LOCK_ID_CARD);
                    SHARED_ARM7_STATE = BOOT_ST_LOAD_CARD;
                } else {
                    SHARED_ARM7_STATE = BOOT_ST_IDLE;
                }
            }
            break;

        case BOOT_ST_LOAD_CARD:
            if (sBiosCalledFormIPL2() == BIOS_CARD_LOAD_COMPLETE) {
                OS_LockCard(OS_LOCK_ID_CARD);
                boot_SetStatusFlag(BOOT_STATUS_CARD_LOADED);
                SHARED_ARM7_STATE = BOOT_ST_IDLE;
            }
            break;

        case BOOT_ST_IDLE:
        case BOOT_ST_LOADED:
            if (sPendingRequest != 0) {
                SHARED_ARM7_STATE = sPendingRequest;
                sPendingRequest = 0;
            }
            break;

        case BOOT_ST_HANDOVER:
            if (SHARED_ARM9_STATE == ARM9_STATE_READY_FOR_HANDOVER) {
                FW_REG_IME = 0;
                FW_REG_IE  = 0;
                boot_WramHandOver();            /* old-game WiFi patch (3.17) */
                boot_Arm7Finalize();
                REG_IPCSYNC = IPCSYNC_HANDOVER;
                return;                         /* to boot_StartProgram      */
            }
            break;

        case BOOT_ST_LOAD_PARTS:
            boot_LoadGuiCode();
            SHARED_ARM7_STATE = BOOT_ST_LOADED;
            break;

        case BOOT_ST_START_GUI:
            SHARED_CARD_SEQUENCE_NO = CARD_SEQUENCE_CHECK_ONLY;
            sBiosCalledFormIPL2();              /* sets the BIOS check flag only */
            gui_Startup();                      /* Part 4 entry               */
            SHARED_ARM7_STATE = BOOT_ST_IDLE;
            break;

        case BOOT_ST_AGB_MODE:
            if (SHARED_ARM9_STATE == ARM9_STATE_READY_FOR_AGB)
                boot_StartAgbMode();            /* never returns              */
            break;

        default:
            break;
        }
    }
}
