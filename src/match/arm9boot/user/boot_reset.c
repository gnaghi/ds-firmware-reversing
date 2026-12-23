/* nioufw-flags: -opt speed */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_reset.c

  End of the ARM9 boot: hardware reset before starting a program, reset
  hand-over to the ARM7 (stub run from the ITCM), check of the entry points
  of the card header.

  Original functions: 0x0232734C .. 0x02327573 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt speed (as boot_system.c), NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_reset.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

#define FW_BOOT_SETTINGS_BAD        (*(u32 *)(HW_RED_RESERVED + 0x64))
#define FW_ROM_HEADER_ARM9_ENTRY    (*(u32 *)(HW_ROM_HEADER_BUF + 0x24))
#define FW_ROM_HEADER_ARM7_ENTRY    (*(u32 *)(HW_ROM_HEADER_BUF + 0x34))

extern void     reset_handover_stub(void);     /* reset stub, ARM (boot_system_arm.c) */

void            system_shutdown_to_agb(void);
void            system_reset_hw(void);
void            card_check_entries(void);

/*---------------------------------------------------------------------------*
  Name:         system_shutdown_to_agb

  Description:  turns the system off: backlight, interrupts, VRAM, 2D / 3D
                power, then runs the reset stub from the ITCM.

  Original:     0x0232734C
 *---------------------------------------------------------------------------*/
void system_shutdown_to_agb(void)
{
    if (FW_CONFIG_OPTION.agbLcd && FW_BOOT_SETTINGS_BAD == 0)
    {
        (void)PM_SetBackLight(PM_LCD_TOP, PM_BACKLIGHT_OFF);
    }
    else
    {
        (void)PM_SetBackLight(PM_LCD_BOTTOM, PM_BACKLIGHT_OFF);
    }
    (void)OS_DisableIrq();
    (void)OS_SetIrqMask(0);
    (void)GX_DisableBankForBG();
    (void)GX_DisableBankForOBJ();
    (void)GX_DisableBankForSubBG();
    (void)GX_DisableBankForSubOBJ();
    (void)GX_DisableBankForARM7();
    GX_SetBankForLCDC(GX_VRAM_LCDC_ALL);
    MI_CpuClearFast((void *)HW_LCDC_VRAM, HW_LCDC_VRAM_SIZE);
    (void)GX_DisableBankForLCDC();
    vram_clear_ab();
    GX_DispOn();
    GX_Power2DMain(TRUE);
    GX_Power2DSub(FALSE);
    GX_Power3D(FALSE);
    if (FW_CONFIG_OPTION.agbLcd && FW_BOOT_SETTINGS_BAD == 0)
    {
        GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
    }
    SVC_CpuCopyFast(reset_handover_stub, (void *)HW_ITCM, 0x400);
    ((void (*)(void))HW_ITCM)();
}

/*---------------------------------------------------------------------------*
  Name:         system_reset_hw

  Description:  resets the interrupts, VRAM, OAM, palettes and the 2D / DIV
                registers.

  Original:     0x02327430
 *---------------------------------------------------------------------------*/
void system_reset_hw(void)
{
    (void)OS_SetIrqMask(0);
    (void)OS_ResetRequestIrqMask((OSIrqMask)~0);
    GX_SetBankForLCDC(GX_VRAM_LCDC_ALL);
    MI_CpuClearFast((void *)HW_LCDC_VRAM, HW_LCDC_VRAM_SIZE);
    (void)GX_DisableBankForLCDC();
    MI_CpuClearFast((void *)HW_OAM, HW_OAM_SIZE);
    MI_CpuClearFast((void *)HW_PLTT, HW_PLTT_SIZE);
    MI_CpuClearFast((void *)HW_DB_OAM, HW_DB_OAM_SIZE);
    MI_CpuClearFast((void *)HW_DB_PLTT, HW_DB_PLTT_SIZE);
    MI_CpuClearFast((void *)REG_BG0CNT_ADDR, 0x12C);
    MI_CpuClearFast((void *)REG_DIVCNT_ADDR, 0x40);
    MI_CpuClearFast((void *)REG_DB_DISPCNT_ADDR, 0x6E);
    reg_CP_DIVCNT = 0;
    reg_CP_DIV_NUMER_L = 0;
    reg_CP_DIV_DENOM = 1;
    reg_PXI_FIFO_CNT = 0x4008;
    reg_GX_DISPCNT = 0;
    reg_GX_DISPSTAT = 0;
}

/*---------------------------------------------------------------------------*
  Name:         card_check_entries

  Description:  stops here when the entry points of the card header are not
                in main memory (ARM9) or main memory / ARM7 WRAM (ARM7).

  Original:     0x02327544
 *---------------------------------------------------------------------------*/
void card_check_entries(void)
{
    u32     entry = FW_ROM_HEADER_ARM9_ENTRY;

    if (entry >= HW_MAIN_MEM && entry < 0x02280000)
    {
        entry = FW_ROM_HEADER_ARM7_ENTRY;
        if ((entry >= HW_MAIN_MEM && entry < 0x023FE000) || (entry >= 0x037F8000 && entry < 0x0380F000))
        {
            return;
        }
    }
    for (;;)
    {
    }
}
