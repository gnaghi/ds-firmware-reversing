/* nioufw-flags: -opt speed */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_main.c

  Boot sequence of the ARM9 shared with the ARM7: initialization of the
  shared area and of the card load segments, wait for the ARM7, state
  machine stepping to the start of the program (card, NAND-less download,
  menu).

  Original functions: 0x0232752C, 0x02327730 .. 0x02327B2F (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt speed (as boot_system.c), NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_main.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

/* load segment of the card header (address, size) */
typedef struct FWSegment
{
    u32     addr;
    u32     size;
}
FWSegment;

/* program start callbacks given by NitroMain */
typedef struct FWBootCallbacks
{
    void    (*startPictoChat)(void);    /* status 0x80 (0x02363B68) */
    void    (*startDownloadPlay)(void); /* status 0x100 (0x02367604) */
    void    (*startSettings)(void);     /* status 0x40 (gui_main) */
}
FWBootCallbacks;

#define FW_ROM_ARM9_SEGMENT         ((FWSegment *)(HW_ROM_HEADER_BUF + 0x28))
#define FW_ROM_ARM7_SEGMENT         ((FWSegment *)(HW_ROM_HEADER_BUF + 0x38))
#define FW_ROM_CARD_CONTROL         (*(u32 *)(HW_ROM_HEADER_BUF + 0x60))
#define FW_BOOT_LOGO                ((u16 *)(HW_ROM_HEADER_BUF + 0xC0))
#define FW_BOOT_NO_CARD_CONTROL     (*(s16 *)(HW_RED_RESERVED + 0x14))

extern char fwGuiBssStart[];            /* 0x02373AA0 */
extern char fwClearSize[];
extern void     slot2_device_handshake(void);   /* ITCM 0x01FF8084 (load 0x02330864): Slot-2 device handshake, spec 04 4.7.4 */

BOOL            boot_status_test(u32 mask);
BOOL            boot_update(void);
int             boot_wait_arm7(void);
void            segment_clamp(FWSegment *seg, u32 lo, u32 hi);
void            card_check_segments(void);
void            boot_init(const FWBootCallbacks *callbacks);

static const FWBootCallbacks *sCallbacks;   /* 0x02355608 */

/*---------------------------------------------------------------------------*
  Name:         boot_status_test

  Description:  TRUE when one of the boot status bits is set.

  Original:     0x0232752C
 *---------------------------------------------------------------------------*/
BOOL boot_status_test(u32 mask)
{
    if (FW_BOOT_STATUS & mask)
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         boot_update

  Description:  one step of the boot state machine.

  Returns:      TRUE once the program is started

  Original:     0x02327730
 *---------------------------------------------------------------------------*/
BOOL boot_update(void)
{
    switch (fwBootParts.state)
    {
    case 2:
        {
            u32     status;

            tp_apply_calibration();
            rtc_apply_clock_adjust();
            status = 0;
            if (card_header_is_valid())
            {
                status |= FW_STATUS_CARD;
                if (!logo_is_valid(FW_BOOT_LOGO))
                {
                    status |= FW_STATUS_CARD_BAD_LOGO;
                }
            }
            if (agb_is_inserted())
            {
                status |= FW_STATUS_AGB;
                CTRDGi_GetModuleInfoAddr()->isAgbCartridge = 1;
            }
            ctrdg_init_module_info();
            slot2_device_handshake();
            status |= FW_STATUS_ARM9_GO;
            boot_set_status(status);
            fwBootParts.state = 3;
        }
        break;
    case 3:
        if (!(FW_BOOT_STATUS & FW_STATUS_SELECTED))
        {
            break;
        }
        if (FW_BOOT_STATUS & FW_STATUS_BOOT_CARD)
        {
            boot_send_arm7(3);
            fwBootParts.state = 4;
        }
        else if (FW_BOOT_STATUS & FW_STATUS_BOOT_AGB)
        {
            fwBootParts.state = 5;
        }
        else if (FW_BOOT_STATUS & FW_STATUS_BOOT_GUI)
        {
            boot_send_arm7(6);
            fwBootParts.state = 6;
        }
        break;
    case 4:
        if (boot_status_test(FW_STATUS_CARD_LOADED))
        {
            boot_prepare_start();
            return TRUE;
        }
        break;
    case 5:
        if (fwBootParts.arm7State == 2)
        {
            boot_send_arm7(4);
            system_shutdown_to_agb();
        }
        break;
    case 6:
        if (FW_BOOT_STATUS & FW_STATUS_GUI_LOADED)
        {
            boot_check_gui_crc();
            boot_set_status(FW_STATUS_GUI_CHECKED);
            MI_CpuClearFast((void *)HW_MAIN_MEM, 0x300000);
            if ((u32)fwClearSize != 0)
            {
                SVC_CpuClearFast(0, fwGuiBssStart, (u32)fwClearSize);
            }
            DC_StoreAll();
            boot_send_arm7(7);
            fwBootParts.state = 8;
        }
        break;
    case 8:
        if ((FW_BOOT_STATUS & FW_STATUS_ARM7_GUI_STARTED) && (FW_BOOT_STATUS & FW_STATUS_GUI_READY))
        {
            if (FW_BOOT_STATUS & FW_STATUS_BOOT_PICTOCHAT)
            {
                sCallbacks->startPictoChat();
            }
            else if (FW_BOOT_STATUS & FW_STATUS_BOOT_DOWNLOAD)
            {
                if ((FW_BOOT_STATUS & FW_STATUS_CARD) ? TRUE : FALSE)
                {
                    FW_ROM_ARM7_SEGMENT->addr = fwBootParts.arm7Entry;
                    MI_CpuCopyFast((void *)HW_ROM_HEADER_BUF, (void *)0x023FE940, 0x160);
                    MI_CpuClearFast((void *)HW_ROM_HEADER_BUF, 0x160);
                }
                sCallbacks->startDownloadPlay();
                DC_StoreAll();
                boot_prepare_start();
            }
            else if (FW_BOOT_STATUS & FW_STATUS_BOOT_SETTINGS)
            {
                sCallbacks->startSettings();
            }
            return TRUE;
        }
        break;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         boot_wait_arm7

  Description:  waits for the ARM7, then repairs the user settings and reads
                the card information.

  Original:     0x02327980
 *---------------------------------------------------------------------------*/
int boot_wait_arm7(void)
{
    for (;;)
    {
        u32     status = FW_BOOT_STATUS;

        SVC_WaitByLoop(0x1000);
        if (status & FW_STATUS_DATA_CHECKED)
        {
            break;
        }
        if (status & FW_STATUS_DATA_LOADED)
        {
            boot_check_data_crc();
            boot_set_status(FW_STATUS_DATA_CHECKED);
        }
    }
    settings_repair();
    FW_BOOT_STATE = 2;
    reg_OS_PAUSE |= REG_OS_PAUSE_CHK_MASK;      /* POSTFLG: boot done */
    card_init_check();
    card_check_ac_mark();
    card_read_banner();
    return 0;
}

/*---------------------------------------------------------------------------*
  Name:         segment_clamp

  Description:  clamps a load segment to [lo, hi].

  Original:     0x023279F0
 *---------------------------------------------------------------------------*/
void segment_clamp(FWSegment *seg, u32 lo, u32 hi)
{
    u32     start = seg->addr;
    u32     end = start + seg->size;

    if (start < lo || start > hi)
    {
        seg->size = 0;
        return;
    }
    if (end > hi)
    {
        seg->size = seg->size - (end - hi);
    }
}

/*---------------------------------------------------------------------------*
  Name:         card_check_segments

  Description:  checks the load segments of the card header; an ARM7
                program loaded high in main memory is loaded to 0x022C0000
                first.

  Original:     0x02327A18
 *---------------------------------------------------------------------------*/
void card_check_segments(void)
{
    if (!card_header_is_valid())
    {
        return;
    }
    if (FW_ROM_ARM7_SEGMENT->addr >= 0x037F8000)
    {
        segment_clamp(FW_ROM_ARM7_SEGMENT, 0x037F8000, 0x0380F000);
        fwBootParts.arm7Entry = FW_ROM_ARM7_SEGMENT->addr;
        FW_ROM_ARM7_SEGMENT->addr = 0x022C0000;
    }
    else
    {
        segment_clamp(FW_ROM_ARM7_SEGMENT, HW_MAIN_MEM, 0x023FE000);
        if (FW_ROM_ARM7_SEGMENT->addr >= 0x02300000)
        {
            fwBootParts.arm7Entry = FW_ROM_ARM7_SEGMENT->addr;
            FW_ROM_ARM7_SEGMENT->addr = 0x022C0000;
            if (FW_ROM_ARM7_SEGMENT->size > 0x40000)
            {
                FW_ROM_ARM7_SEGMENT->size = 0x40000;
            }
        }
        else if (FW_ROM_ARM7_SEGMENT->addr + FW_ROM_ARM7_SEGMENT->size > 0x02300000)
        {
            FW_ROM_ARM7_SEGMENT->size -= FW_ROM_ARM7_SEGMENT->addr + FW_ROM_ARM7_SEGMENT->size - 0x02300000;
        }
    }
    segment_clamp(FW_ROM_ARM9_SEGMENT, HW_MAIN_MEM, 0x022C0000);
}

/*---------------------------------------------------------------------------*
  Name:         boot_init

  Description:  initializes the boot sequence.

  Original:     0x02327AB8
 *---------------------------------------------------------------------------*/
void boot_init(const FWBootCallbacks *callbacks)
{
    u8     *red = (u8 *)HW_RED_RESERVED;

    MI_SetMainMemoryPriority(MI_PROCESSOR_ARM7);
    MI_SetCartridgeRomCycle1st(MI_CTRDG_ROMCYCLE1_10);
    MI_SetCartridgeRomCycle2nd(MI_CTRDG_ROMCYCLE2_6);
    MI_SetWramBank(MI_WRAM_ARM7_ALL);
    DC_InvalidateRange((void *)0x022C0000, 0x40000);
    SVC_CpuClearFast(0, &fwBootParts, 0x6C);
    sCallbacks = callbacks;
    FW_BOOT_STATE = 1;
    card_check_segments();
    boot_copy_check_info();
    MI_CpuFill8(red + 25, 0, 55);
    if (FW_BOOT_NO_CARD_CONTROL == 0)
    {
        FW_ROM_CARD_CONTROL |= 0x00406000;
    }
}

