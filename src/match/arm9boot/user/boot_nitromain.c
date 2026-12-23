/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_nitromain.c

  NitroMain of the ARM9 boot: boot sequence and system initialization, then
  the frame loop (OBJ, labels, power / rumble / sound, boot state machine,
  main menu screen) until a program is started.

  Original functions: 0x023200A0 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_nitromain.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

extern const void *const fwBootCallbacks[3];    /* 0x0232FE84 */
extern void     VBlankIntr(void);
extern void     GX_Init(void);
extern void     boot_init(const void *callbacks);

void            NitroMain(void);

/*---------------------------------------------------------------------------*
  Name:         NitroMain

  Original:     0x023200A0
 *---------------------------------------------------------------------------*/
void NitroMain(void)
{
    BOOL    menu = FALSE;
    int     action = 0;

    boot_init(fwBootCallbacks);
    OS_Init();
    OS_InitTick();
    GX_Init();
    TP_Init();
    GX_SetBankForLCDC(GX_VRAM_LCDC_ALL);
    MI_CpuClearFast((void *)HW_LCDC_VRAM, HW_LCDC_VRAM_SIZE);
    (void)GX_DisableBankForLCDC();
    MI_CpuFillFast((void *)HW_OAM, 192, HW_OAM_SIZE);
    MI_CpuClearFast((void *)HW_PLTT, HW_PLTT_SIZE);
    OS_SetIrqFunction(OS_IE_V_BLANK, VBlankIntr);
    (void)OS_EnableIrqMask(OS_IE_V_BLANK);
    (void)OS_EnableIrq();
    (void)OS_EnableInterrupts();
    (void)GX_VBlankIntr(TRUE);
    RTC_Init();
    if (boot_wait_arm7())
    {
        return;
    }
    (void)boot_update();
    power_init();
    rumble_pattern_init();
    font_init_all();
    msg_init();
    snd_init();
    boot_info_init();
    boot_info_compute();
    boot_info_check_agb_start();
    {
        PMLCDTarget lcd = PM_LCD_ALL;
        int     level;

        if (boot_info_get()->startAgb)
        {
            lcd = (PMLCDTarget)FW_CONFIG_OPTION.agbLcd;
        }
        level = FW_CONFIG_OPTION.backLight;
        (void)PMi_WriteRegister(4, (u16)level);
        (void)PM_SetBackLight(lcd, PM_BACKLIGHT_ON);
    }
    if (boot_info_get()->startAgb)
    {
        action = 5;
    }
    else
    {
        menu_init();
        menu = TRUE;
    }
    for (;;)
    {
        obj_end_frame();
        label_list_transfer(label_get_main_list());
        label_list_transfer(label_get_sub_list());
        system_update();
        if (boot_update())
        {
            return;
        }
        if (menu)
        {
            action = menu_update();
            if (action)
            {
                switch (action)
                {
                case 1:
                    boot_select_settings();
                    break;
                case 2:
                    boot_select_pictochat();
                    break;
                case 3:
                    boot_select_download_play();
                    break;
                }
                menu = FALSE;
            }
        }
        switch (action)
        {
        case 1:
        case 2:
        case 3:
            boot_check_gui_ready();
            break;
        case 4:
            GX_DispOff();
            GXS_DispOff();
            (void)boot_select_card();
            break;
        case 5:
            GX_DispOff();
            GXS_DispOff();
            boot_select_agb();
            break;
        }
        snd_main();
    }
}
