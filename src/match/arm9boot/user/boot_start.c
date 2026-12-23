/* nioufw-flags: -opt speed */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_start.c

  Start of a program: copy of the final boot code to the end of main memory,
  DMA / interrupt / hardware reset, synchronisation with the ARM7; boot
  status bits shared with the ARM7 (under the boot lock word).

  Original functions: 0x02327590 .. 0x02327723 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt speed (as boot_system.c), NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_start.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

#define FW_BOOT_LOCK_ID         110

/* boot status shared with the ARM7 (HW_RED_RESERVED + 0x88, linker-placed) */
typedef struct FWBootLock
{
    OSLockWord  lock;                   /* +0x00 */
    u32         status;                 /* +0x08 */
}
FWBootLock;

#define FW_BOOT_LOGO            ((u16 *)(HW_ROM_HEADER_BUF + 0xC0))
#define FW_BOOT_LOGO_SKIP       (*(s16 *)(HW_RED_RESERVED + 0x12))

extern FWBootLock fwBootLock;
extern u8 fwFinalBootCode[];            /* 0x02327D80 */
extern u8 fwFinalBootCode_end[];

void            boot_prepare_start(void);
void            boot_arm7_intr(void);
void            boot_set_status(u32 status);
void            boot_select_settings(void);
void            boot_select_download_play(void);
void            boot_select_pictochat(void);
void            boot_select_agb(void);
BOOL            boot_select_card(void);
void            boot_check_gui_ready(void);

/*---------------------------------------------------------------------------*
  Name:         boot_prepare_start

  Description:  prepares the start of a program and waits for the ARM7.

  Original:     0x02327590
 *---------------------------------------------------------------------------*/
void boot_prepare_start(void)
{
    int     i;

    card_check_entries();
    MI_CpuCopyFast(fwFinalBootCode, (void *)0x023FEE00, (u32)(fwFinalBootCode_end - fwFinalBootCode));
    DC_StoreRange(fwFinalBootCode, 0x200);
    for (i = 0; i <= 3; i++)
    {
        MI_StopDma((u32)i);
    }
    card_finish_read_id();
    system_reset_hw();
    (void)GX_VBlankIntr(FALSE);
    OS_SetIrqFunction(OS_IE_SUBP, boot_arm7_intr);
    (void)OS_SetIrqMask(OS_IE_SUBP);
    reg_PXI_SUBPINTF = 0x4F00;
    FW_BOOT_STATE = 7;
    OS_WaitIrq(TRUE, OS_IE_SUBP);
    reg_PXI_SUBPINTF &= 0x0F00;
    (void)OS_DisableIrq();
    (void)OS_SetIrqMask(0);
    (void)OS_ResetRequestIrqMask((OSIrqMask)~0);
}

/*---------------------------------------------------------------------------*
  Name:         boot_arm7_intr

  Description:  ARM7 interrupt during boot_prepare_start.

  Original:     0x02327638
 *---------------------------------------------------------------------------*/
void boot_arm7_intr(void)
{
    OS_SetIrqCheckFlag(OS_IE_SUBP);
}

/*---------------------------------------------------------------------------*
  Name:         boot_set_status

  Description:  sets boot status bits.

  Original:     0x02327654
 *---------------------------------------------------------------------------*/
void boot_set_status(u32 status)
{
    (void)OS_LockByWord(FW_BOOT_LOCK_ID, &fwBootLock.lock, NULL);
    fwBootLock.status |= status;
    (void)OS_UnLockByWord(FW_BOOT_LOCK_ID, &fwBootLock.lock, NULL);
}

/*---------------------------------------------------------------------------*
  Name:         boot_select_settings .. boot_select_agb

  Original:     0x0232767C, 0x0232768C, 0x0232769C, 0x023276AC
 *---------------------------------------------------------------------------*/
void boot_select_settings(void)
{
    boot_set_status(FW_STATUS_SELECTED | FW_STATUS_BOOT_SETTINGS);
}

void boot_select_download_play(void)
{
    boot_set_status(FW_STATUS_SELECTED | FW_STATUS_BOOT_DOWNLOAD);
}

void boot_select_pictochat(void)
{
    boot_set_status(FW_STATUS_SELECTED | FW_STATUS_BOOT_PICTOCHAT);
}

void boot_select_agb(void)
{
    boot_set_status(FW_STATUS_SELECTED | FW_STATUS_BOOT_AGB);
}

/*---------------------------------------------------------------------------*
  Name:         boot_select_card

  Description:  checks the Nintendo logo of the card header.

  Original:     0x023276BC
 *---------------------------------------------------------------------------*/
BOOL boot_select_card(void)
{
    if (!logo_is_valid(FW_BOOT_LOGO) || FW_BOOT_LOGO_SKIP == 1)
    {
        boot_set_status(FW_STATUS_CARD_BAD_LOGO);
        return FALSE;
    }
    boot_set_status(FW_STATUS_SELECTED | FW_STATUS_BOOT_CARD);
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         boot_check_gui_ready

  Description:  reports the GUI ready once its parts are checked.

  Original:     0x023276FC
 *---------------------------------------------------------------------------*/
void boot_check_gui_ready(void)
{
    u32     status = FW_BOOT_STATUS;

    if (!(status & FW_STATUS_GUI_BAD_CRC) && (status & FW_STATUS_GUI_CHECKED))
    {
        boot_set_status(FW_STATUS_GUI_READY);
    }
}
