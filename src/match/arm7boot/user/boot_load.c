/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM7 boot (Part 2), matching reconstruction
  File:     boot_load.c

  Firmware-specific code (non-SDK) of the boot part: loading of the ARM9 and
  GUI parts from the SPI flash through the NVRAM worker thread, boot status
  publication in the shared area, final hardware clean-up.

  Original functions: 0x037FA96C .. 0x037FAD64 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space (see docs/method/toolchain_identification.md).
  Check:    python tools/match/check.py --part arm7boot src/match/arm7boot/user/boot_load.c --asm
 *---------------------------------------------------------------------------*/
#include <nitro.h>
#include <nitro/card/rom.h>

/*---------------------------------------------------------------------------*
    Shared area used by the firmware (HW_RED_RESERVED = 0x027FF800). These
    addresses appear as absolute constants in the literal pools: no relocation.
 *---------------------------------------------------------------------------*/
#define FW_SHARED_USER_SETTINGS_OFS (*(vu32 *)(HW_RED_RESERVED + 0x68))   /* (header+0x20) * 8 */
#define FW_SHARED_PART4_DST         (*(vu32 *)(HW_RED_RESERVED + 0x6c))   /* fwBootParts.part4Dst: run address of part 4 */
#define FW_SHARED_PART4_SRC         (*(vu32 *)(HW_RED_RESERVED + 0x70))   /* fwBootParts.part4Src: packed part 4, after part 3 */
#define FW_SHARED_DATA_CRC          (*(vu16 *)(HW_RED_RESERVED + 0x74))   /* header+0x26: CRC of part 5 */
#define FW_SHARED_GUI_CRC           (*(vu16 *)(HW_RED_RESERVED + 0x76))   /* header+0x04: CRC of parts 3 and 4 */
#define FW_SHARED_GUI_CODE_END      (*(vu32 *)(HW_RED_RESERVED + 0x7c))   /* end of the packed parts 3 and 4 */

typedef struct FWBootShared
{
    OSLockWord lock;                    /* 0x027FF888: lock (id 0xAE) shared by ARM9/ARM7 */
    u32        status;                  /* 0x027FF890: boot progress flags */
}
FWBootShared;
#define FW_SHARED_BOOT              ((FWBootShared *)(HW_RED_RESERVED + 0x88))

#define FW_BOOT_LOCK_ID             0xAE
/* bits of the boot status word (names shared with src/match/arm9boot/user/fw_boot9.h) */
#define FW_STATUS_GUI_LOADED        0x00001000  /* parts 3 and 4 (GUI code) loaded */
#define FW_STATUS_DATA_LOADED       0x00002000  /* part 5 (GUI data) loaded */

/* NitroSpMain service-loop states (shared word HW_RED_RESERVED + 0x84) and PXI requests (tag 2) */
#define FW_ARM7_STATE_HANDOVER      6
#define FW_ARM7_STATE_AGB_ENTERED     10
#define FW_AGB_MODE_VCOUNT           200
#define FW_ARM7_STATE_LOAD_ARM9     5
#define FW_ARM7_STATE_AGB_MODE       9
#define FW_ARM7_STATE_SKIP_CARD          8
#define FW_PXI_REQ_HANDOVER         3
#define FW_PXI_REQ_LOAD_ARM9        6
#define FW_PXI_REQ_AGB_MODE          4
#define FW_PXI_REQ_SKIP_CARD             7

/* load buffers of the GUI parts (main memory), decompressed by the ARM9 */
#define FW_GUI_CODE_LOAD_BUF        ((void *)0x022C0000)   /* packed parts 3 and 4 */
#define FW_GUI_CODE_MAXLEN          0x00040000
#define FW_PART4_RUN_ADDR           0x02300200             /* ARM7 GUI (part 4) */
#define FW_ARM9_RAM_END             0x02300000
#define FW_GUI_DATA_LOAD_BUF        ((void *)0x022C0000)   /* packed part 5 */
#define FW_GUI_DATA_MAXLEN          0x00040000

/* ROM header copied at HW_ROM_HEADER_BUF: ARM9 RAM address / size */
#define FW_ROM_HEADER               ((CARDRomHeader *)HW_ROM_HEADER_BUF)

/* WRAM range cleared by boot_Arm7Finalize: [arm7_data_end .. FW_WRAM_CLEAR_END[ */
#define FW_WRAM_CLEAR_END           (HW_PRV_WRAM_END - 0xA00)                  /* 0x0380F600 */

/*---------------------------------------------------------------------------*
    NVRAM command block (0x038053B0) and worker thread
 *---------------------------------------------------------------------------*/
typedef struct FWNvramCmd
{
    u32     mode;                       /* 0 = raw read, 1 = read a part (size from its header) */
    u32     offset;                     /* flash offset */
    void   *dst;
    u32     size;                       /* read size (in words once the part header is read) */
    u32     len;                        /* maximum length */
}
FWNvramCmd;

extern FWNvramCmd nvramCmd;             /* 0x038053B0 */
extern u32      nvramDevice;            /* 0x038053AC */
extern OSThread nvramThread;            /* 0x038053EC */
extern u32      pmLedBlinkEnabled;      /* 0x03807A38 */
extern u8       fwHeader[0x2C];         /* 0x038053C4: copy of the firmware header */
/* ARM7 BIOS procedures for the IPL2, returned XOR-masked by SWI 0x1D (BIOS GetFuncp4IPL2) */
extern u32      bootBiosProcKey;        /* 0x038050D8: unmasking key, bytes I 2 0 0 (BIOS eor_code) */
extern u32      bootBiosCardIntr;       /* 0x038053A8: BIOS CardIntr (card interrupt handler) */
extern u32      bootBiosCardLoadStep;   /* 0x038053A4: BIOS CalledFormIPL2 (card loading state machine) */
extern u32      bootBiosEnterAgbMode;   /* 0x038053A0: BIOS SetPause2Agb (switch to GBA mode) */
extern u32      bootRequestedState;     /* 0x03805398: next state requested to NitroSpMain (0 = none) */
extern RTCRawAlarm rtcAlarmZero;        /* 0x0380539C: zero alarm setting written to both RTC alarms */
extern void     arm7_data_end(void);    /* 0x03807A94, linker symbol, declared as a function like the SDK LCF symbols */
extern u8       arm9_clear_lo[];        /* 0x02010000, linker symbol */

/* other firmware units */
void    NVRAM_ReadDataBytes(u32 offset, u32 size, void *dst);       /* 0x03803F54, nvram_instruction.c */
void    SPI_Lock(u32 id);                                           /* 0x03802F38, spi_sp.c */
void    SPI_Unlock(u32 id);                                         /* 0x03802EF0, spi_sp.c */
void    MI_StopDma(u32 dmaNo);                                      /* 0x037FF1E4, mi_dma.c */
void    PM_SelfBlinkProc(void);                                     /* 0x038047D4 */

/* this unit */
void    boot_GetBiosProcs(void);
void    boot_SetStatusFlag(u32 flags);
void    boot_LoadGuiData(void);
void    boot_ReadFirmwareHeader(void);
void    boot_ClearUnusedRam(void);
void    boot_InitRtcStatus(void);
void    boot_EnterAgbMode(void);
void    boot_RequestHandOver(void);
void    boot_PxiSystemCallback(PXIFifoTag tag, u32 data, BOOL err);
void    boot_Arm7Finalize(void);
void    boot_LoadGuiCode(void);
void    boot_PostNvramCommand(u32 offset, void *dst, u32 size, u32 len, u32 mode);
void    boot_NvramThread(void);
void    boot_VBlankLedUpdate(void);

/*---------------------------------------------------------------------------*
  Name:         boot_GetBiosProcs

  Description:  Gets the ARM7 BIOS procedures the IPL2 may call: SWI 0x1D
                (BIOS GetFuncp4IPL2) returns r0 = CalledFormIPL2 ^ CardIntr,
                r1 = CardIntr ^ key, r3 = SetPause2Agb ^ CalledFormIPL2;
                unmasked in chain with the key bootBiosProcKey.
                Assembly function: the swi + nop sequence and the use of the
                SWI result registers cannot come from a C body.

  Arguments:    None.

  Returns:      None.

  Original:     0x037FA96C
 *---------------------------------------------------------------------------*/
asm void boot_GetBiosProcs(void)
{
    swi     0x1d
    nop
    ldr     r2, =bootBiosProcKey
    ldr     r2, [r2, #0]
    eor     r1, r2
    ldr     r2, =bootBiosCardIntr
    str     r1, [r2, #0]
    eor     r1, r0
    ldr     r2, =bootBiosCardLoadStep
    str     r1, [r2, #0]
    eor     r1, r3
    ldr     r2, =bootBiosEnterAgbMode
    str     r1, [r2, #0]
    bx      lr
}

/*---------------------------------------------------------------------------*
  Name:         boot_EnterAgbMode

  Description:  GBA mode entry (ARM). NitroSpMain copies it to the shared
                WRAM (HW_WRAM) and jumps there in state 9: it publishes state
                10, waits for the VCOUNT line 200, then calls the BIOS
                SetPause2Agb (bootBiosEnterAgbMode), which switches the
                console to GBA mode.

  Arguments:    None.

  Returns:      None.

  Original:     0x037FA998 (ARM)
 *---------------------------------------------------------------------------*/
#pragma thumb off
void boot_EnterAgbMode(void)
{
    void    (*func) (void) = (void (*)(void))bootBiosEnterAgbMode;

    *(vu32 *)(HW_RED_RESERVED + 0x84) = FW_ARM7_STATE_AGB_ENTERED;
    while (reg_GX_VCOUNT != FW_AGB_MODE_VCOUNT)
    {
    }
    func();
}
#pragma thumb reset

/*---------------------------------------------------------------------------*
  Name:         boot_RequestHandOver

  Description:  Callback registered by NitroSpMain (through the routine at
                0x0380F618): requests state 6, the final hand-over.

  Arguments:    None.

  Returns:      None.

  Original:     0x037FAD00
 *---------------------------------------------------------------------------*/
void boot_RequestHandOver(void)
{
    bootRequestedState = FW_ARM7_STATE_HANDOVER;
}

/*---------------------------------------------------------------------------*
  Name:         boot_PxiSystemCallback

  Description:  PXI receive callback of tag 2: the ARM9 requests a state of
                the NitroSpMain service loop.
                3 -> hand-over, 6 -> load the ARM9 parts, 4 -> restart from
                WRAM, 7 -> run the ARM9-provided step.

  Arguments:    tag         PXI tag (unused)
                data        request code
                err         error flag (unused)

  Returns:      None.

  Original:     0x037FAD0C
 *---------------------------------------------------------------------------*/
void boot_PxiSystemCallback(PXIFifoTag tag, u32 data, BOOL err)
{
#pragma unused(tag, err)
    if (data == FW_PXI_REQ_HANDOVER)
    {
        bootRequestedState = FW_ARM7_STATE_HANDOVER;
    }
    else if (data == FW_PXI_REQ_LOAD_ARM9)
    {
        bootRequestedState = FW_ARM7_STATE_LOAD_ARM9;
    }
    else if (data == FW_PXI_REQ_AGB_MODE)
    {
        bootRequestedState = FW_ARM7_STATE_AGB_MODE;
    }
    else if (data == FW_PXI_REQ_SKIP_CARD)
    {
        bootRequestedState = FW_ARM7_STATE_SKIP_CARD;
    }
}

/*---------------------------------------------------------------------------*
  Name:         boot_SetStatusFlag

  Description:  ORs flags into the boot status word, under the shared lock.
                The lock and the status word are reached through one struct
                pointer (two separate constants give a different literal pool).

  Arguments:    flags       bits to set

  Returns:      None.

  Original:     0x037FAD40
 *---------------------------------------------------------------------------*/
void boot_SetStatusFlag(u32 flags)
{
    FWBootShared *shared = FW_SHARED_BOOT;

    (void)OS_LockByWord(FW_BOOT_LOCK_ID, &shared->lock, NULL);
    shared->status |= flags;
    (void)OS_UnlockByWord(FW_BOOT_LOCK_ID, &shared->lock, NULL);
}

/*---------------------------------------------------------------------------*
  Name:         boot_LoadGuiData

  Description:  Loads the GUI part (flash offset = header+0x16, in 8-byte
                units) through the NVRAM thread, then raises the status flag.
                The "<< 3" is computed before the store to the shared area.

  Arguments:    None.

  Returns:      None.

  Original:     0x037FAB20
 *---------------------------------------------------------------------------*/
void boot_LoadGuiData(void)
{
    u32     offset = (u32)*(u16 *)(fwHeader + 0x16) << 3;

    FW_SHARED_DATA_CRC = *(u16 *)(fwHeader + 0x26);
    boot_PostNvramCommand(offset, FW_GUI_DATA_LOAD_BUF, 0, FW_GUI_DATA_MAXLEN, 1);
    boot_SetStatusFlag(FW_STATUS_DATA_LOADED);
}

/*---------------------------------------------------------------------------*
  Name:         boot_ReadFirmwareHeader

  Description:  Reads the 0x2C-byte firmware header (flash offset 0) through
                the NVRAM thread, then publishes the user settings offset.

  Arguments:    None.

  Returns:      None.

  Original:     0x037FAB60
 *---------------------------------------------------------------------------*/
void boot_ReadFirmwareHeader(void)
{
    boot_PostNvramCommand(0, fwHeader, 0x2C, 0x2C, 0);
    FW_SHARED_USER_SETTINGS_OFS = (u32)*(u16 *)(fwHeader + 0x20) << 3;
}

/*---------------------------------------------------------------------------*
  Name:         boot_ClearUnusedRam

  Description:  Clears the main memory left unused around the ARM9 image:
                [arm9_clear_lo .. main_ram_address[ then
                [main_ram_address + main_size .. FW_ARM9_RAM_END[.
                The low bound is a relocated symbol (only that form gives the
                literal pool order); the first test is "end > lo", the second
                "lo < end" (cmp operand order).

  Arguments:    None.

  Returns:      None.

  Original:     0x037FAB8C
 *---------------------------------------------------------------------------*/
void boot_ClearUnusedRam(void)
{
    u8     *clearStart = arm9_clear_lo;
    u8     *end = (u8 *)FW_ROM_HEADER->main_ram_address;
    u32     clearSize;

    if (end > clearStart && (clearSize = (u32)(end - clearStart)) != 0)
    {
        SVC_CpuClearFast(0, clearStart, clearSize);
    }
    clearStart = (u8 *)FW_ROM_HEADER->main_ram_address + FW_ROM_HEADER->main_size;
    if (clearStart < (u8 *)FW_ARM9_RAM_END && (clearSize = (u32)((u8 *)FW_ARM9_RAM_END - clearStart)) != 0)
    {
        SVC_CpuClearFast(0, clearStart, clearSize);
    }
}

/*---------------------------------------------------------------------------*
  Name:         boot_Arm7Finalize

  Description:  Cleans the hardware state before handing over: clears the
                WRAM data area, stops the 4 DMA channels, clears the
                DMA/timer, sound and sound capture registers, resets DISPSTAT
                and SPICNT, clears the PXI send FIFO, then masks every IRQ.

  Arguments:    None.

  Returns:      None.

  Original:     0x037FA9E4
 *---------------------------------------------------------------------------*/
void boot_Arm7Finalize(void)
{
    int     dmaNo;

    SVC_CpuClearFast(0, (u32)arm7_data_end, FW_WRAM_CLEAR_END - (u32)arm7_data_end);
    for (dmaNo = 0; dmaNo <= 3; dmaNo++)
    {
        MI_StopDma((u32)dmaNo);
    }
    SVC_CpuClearFast(0, REG_DMA0SAD_ADDR, 0x23 * 4);        /* DMA0..3 + TIMER0..3 */
    SVC_CpuClearFast(0, REG_SOUND0CNT_ADDR, 0x41 * 4);      /* sound channels 0..15 + SOUNDCNT */
    SVC_CpuClearFast(0, REG_SNDCAP0CNT_ADDR, 0x05 * 4);     /* sound capture */
    reg_GX_DISPSTAT = 0;
    reg_SPI_SPICNT = 0;
    reg_PXI_FIFO_CNT = REG_PXI_FIFO_CNT_ERR_MASK | REG_PXI_FIFO_CNT_SEND_CL_MASK;
    (void)OS_ResetRequestIrqMask(0xFFFFFFFF);
}

/*---------------------------------------------------------------------------*
  Name:         boot_LoadGuiCode

  Description:  Loads the packed parts 3 and 4 (GUI code) through the NVRAM
                thread: part 3 at FW_GUI_CODE_LOAD_BUF, part 4 right after it (its destination is
                published in the shared area and re-read into a local before
                the call), then raises the status flag.

  Arguments:    None.

  Returns:      None.

  Original:     0x037FAA90
 *---------------------------------------------------------------------------*/
void boot_LoadGuiCode(void)
{
    u32     offset0 = (u32)*(u16 *)(fwHeader + 0x0) << 3;
    u32     offset1 = (u32)*(u16 *)(fwHeader + 0x2) << 3;
    u32     dst;

    FW_SHARED_GUI_CRC = *(u16 *)(fwHeader + 0x4);
    FW_SHARED_PART4_DST = FW_PART4_RUN_ADDR;
    boot_PostNvramCommand(offset0, FW_GUI_CODE_LOAD_BUF, 0, FW_GUI_CODE_MAXLEN, 1);
    FW_SHARED_PART4_SRC = nvramCmd.size + (u32)FW_GUI_CODE_LOAD_BUF;
    dst = FW_SHARED_PART4_SRC;
    boot_PostNvramCommand(offset1, (void *)dst, 0, FW_ARM9_RAM_END - dst, 1);
    FW_SHARED_GUI_CODE_END = FW_SHARED_PART4_SRC + nvramCmd.size;
    boot_SetStatusFlag(FW_STATUS_GUI_LOADED);
}

/*---------------------------------------------------------------------------*
  Name:         boot_InitRtcStatus

  Description:  Resets the RTC interrupt configuration at boot: selects the
                alarm interrupt mode with INT2 enabled, clears both alarm
                settings, then disables every RTC interrupt.

  Arguments:    None.

  Returns:      None.

  Original:     0x037FABFC
 *---------------------------------------------------------------------------*/
void boot_InitRtcStatus(void)
{
    RTCRawStatus2 stat2;

    RTC_ReadStatus2(&stat2);
    stat2.intr_mode = RTC_INTERRUPT_MODE_ALARM;
    stat2.intr2_mode = TRUE;
    RTC_WriteStatus2(&stat2);
    (void)RTC_WriteAlarm1(&rtcAlarmZero);
    (void)RTC_WriteAlarm2(&rtcAlarmZero);
    stat2.intr_mode = RTC_INTERRUPT_MODE_NONE;
    stat2.intr2_mode = FALSE;
    RTC_WriteStatus2(&stat2);
}

/*---------------------------------------------------------------------------*
  Name:         boot_PostNvramCommand

  Description:  Fills the NVRAM command block and wakes the worker thread.

  Arguments:    offset      flash offset
                dst         destination buffer
                size        read size
                len         maximum length
                mode        0 = raw read, 1 = read a part

  Returns:      None.

  Original:     0x037FAC50
 *---------------------------------------------------------------------------*/
void boot_PostNvramCommand(u32 offset, void *dst, u32 size, u32 len, u32 mode)
{
    FWNvramCmd *cmd = &nvramCmd;

    cmd->mode = mode;
    cmd->offset = offset;
    cmd->dst = dst;
    cmd->size = size;
    cmd->len = len;
    OS_WakeupThreadDirect(&nvramThread);
}

/*---------------------------------------------------------------------------*
  Name:         boot_NvramThread

  Description:  Worker thread: executes the posted command (flash read), then
                sleeps. Mode 1 first reads the 3-byte size field of the part
                header, converts it to words and hangs if it exceeds the
                allowed length. The globals are accessed directly: that is the
                only form giving r4 = &nvramCmd, r5 = &nvramDevice hoisted
                after the constants 0 and 3.

  Arguments:    None.

  Returns:      Never.

  Original:     0x037FAC78
 *---------------------------------------------------------------------------*/
void boot_NvramThread(void)
{
    u32     words;

    while (1)
    {
        SPI_Lock(nvramDevice);
        if (nvramCmd.mode != 0)
        {
            nvramCmd.size = 0;
            NVRAM_ReadDataBytes(nvramCmd.offset, 3, &nvramCmd.size);
            words = nvramCmd.size >> 2;
            nvramCmd.size = words;
            if (words > nvramCmd.len)
            {
                while (1)
                {
                }
            }
            NVRAM_ReadDataBytes(nvramCmd.offset, words, nvramCmd.dst);
        }
        else
        {
            NVRAM_ReadDataBytes(nvramCmd.offset, nvramCmd.size, nvramCmd.dst);
        }
        SPI_Unlock(nvramDevice);
        OS_SleepThread(NULL);
    }
}

/*---------------------------------------------------------------------------*
  Name:         boot_VBlankLedUpdate

  Description:  VBlank-side LED update, then sets the VBlank flag of the IRQ
                check buffer (HW_INTR_CHECK_BUF).

  Arguments:    None.

  Returns:      None.

  Original:     0x037FACD8
 *---------------------------------------------------------------------------*/
void boot_VBlankLedUpdate(void)
{
    if (pmLedBlinkEnabled != 0)
    {
        PM_SelfBlinkProc();
    }
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}
