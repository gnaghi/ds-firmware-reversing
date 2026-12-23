/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_main.c

  Entry of the ARM9 GUI: hardware setup, frame loop and the screen state
  machine (init / update / get next / teardown callbacks of each screen),
  plus the list of functions called from the V-blank interrupt.

  Original functions: 0x02358B20 .. 0x02358FDF (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_main.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

/* screen callbacks */


/* GUI data (Part 5) */
extern u8 gui_bg_pltt[];                /* 0x023BBB20: BG palettes */
extern u8 gui_chat_bg_pltt[];           /* 0x023BBD20 */
extern u8 gui_obj_pltt[];               /* 0x023BC320: OBJ palettes */
extern u8 gui_obj_pltt_end[];
extern u8 gui_color_pltt[];             /* 0x023BC720: one 16-color palette per favorite color */
extern FWCellData gui_obj_cells;        /* 0x023C0ED8: OBJ characters */
extern const u16 gui_backdrop_color;    /* 0x02372EC0: sub screen backdrop color */

void            gui_main(void);
void            gui_screen_dispatch(GUIState *screenState);
void            gui_hw_init(void);
void            gui_vblank_intr(void);
void            gui_add_vblank_func(void (*func) (void));
void            gui_clear_vblank_funcs(void);

/* functions called from the V-blank interrupt (0x02373AA0) */
static struct
{
    void        (*func[8]) (void);
    int         count;
}
sVBlankFuncs;

/*---------------------------------------------------------------------------*
  Name:         gui_main

  Description:  GUI entry: never returns.

  Original:     0x02358B20
 *---------------------------------------------------------------------------*/
void gui_main(void)
{
    FWBootInfo *bootInfo = boot_info_get();
    GUIState screenState;

    obj_end_frame();
    screenState.cur = 0;
    screenState.phase = 0;
    gui_hw_init();
    if (bootInfo->needsSetup)
    {
        screenState.next = 14;
    }
    else
    {
        screenState.next = 1;
        top_start_pages();
    }
    menu_first_init();
    input_init();
    for (;;)
    {
        obj_end_frame();
        label_list_transfer(label_get_main_list());
        label_list_transfer(label_get_sub_list());
        system_update();
        input_update();
        obj_begin_frame();
        if (bootInfo->needsSetup)
        {
            guide_update();
        }
        else
        {
            top_update();
        }
        gui_pre_dispatch();
        gui_screen_dispatch(&screenState);
        snd_main();
    }
}

/*---------------------------------------------------------------------------*
  Name:         gui_screen_dispatch

  Description:  one step of the screen state machine.

  Original:     0x02358BA0
 *---------------------------------------------------------------------------*/
void gui_screen_dispatch(GUIState *screenState)
{
    int     finished;

    if (screenState->next != 0 && screenState->phase == 0)
    {
        screenState->cur = screenState->next;
        obj_end_frame();
        gui_screen_common_init();
        switch (screenState->cur)
        {
        case 1:
            screen1_menu_init();
            break;
        case 2:
            screen2_agb_lcd_init();
            break;
        case 4:
            screen4_language_init();
            break;
        case 5:
            screen5_color_init();
            break;
        case 6:
            screen6_touch_calib_init();
            break;
        case 7:
            screen7_nickname_init();
            break;
        case 8:
            screen8_message_init();
            break;
        case 9:
            screen9_alarm_init();
            break;
        case 10:
            screen10_time_init();
            break;
        case 11:
            screen11_date_init();
            break;
        case 12:
            screen12_birthday_init();
            break;
        case 13:
            screen13_startup_mode_init();
            break;
        case 14:
            screen14_setup_start_init();
            break;
        case 15:
            screen15_setup_intro_init();
            break;
        }
        screenState->next = 0;
        screenState->phase = 1;
    }
    switch (screenState->phase)
    {
    case 1:
        finished = 0;
        gui_screen_common_enter();
        switch (screenState->cur)
        {
        case 1:
            finished = screen1_menu_enter();
            break;
        case 2:
            finished = screen2_agb_lcd_enter();
            break;
        case 4:
            finished = screen4_language_enter();
            break;
        case 5:
            finished = screen5_color_enter();
            break;
        case 6:
            finished = screen6_touch_calib_enter();
            break;
        case 7:
            finished = screen7_nickname_enter();
            break;
        case 8:
            finished = screen8_message_enter();
            break;
        case 9:
            finished = screen9_alarm_enter();
            break;
        case 10:
            finished = screen10_time_enter();
            break;
        case 11:
            finished = screen11_date_enter();
            break;
        case 12:
            finished = screen12_birthday_enter();
            break;
        case 13:
            finished = screen13_startup_mode_enter();
            break;
        case 14:
            finished = screen14_setup_start_enter();
            break;
        case 15:
            finished = screen15_setup_intro_enter();
            break;
        }
        if (finished)
        {
            screenState->phase = 2;
        }
        break;
    case 2:
        gui_screen_common_run();
        switch (screenState->cur)
        {
        case 1:
            screenState->next = screen1_menu_run();
            break;
        case 2:
            screenState->next = screen2_agb_lcd_run();
            break;
        case 4:
            screenState->next = screen4_language_run();
            break;
        case 5:
            screenState->next = screen5_color_run();
            break;
        case 6:
            screenState->next = screen6_touch_calib_run();
            break;
        case 7:
            screenState->next = screen7_nickname_run();
            break;
        case 8:
            screenState->next = screen8_message_run();
            break;
        case 9:
            screenState->next = screen9_alarm_run();
            break;
        case 10:
            screenState->next = screen10_time_run();
            break;
        case 11:
            screenState->next = screen11_date_run();
            break;
        case 12:
            screenState->next = screen12_birthday_run();
            break;
        case 13:
            screenState->next = screen13_startup_mode_run();
            break;
        case 14:
            screenState->next = screen14_setup_start_run();
            break;
        case 15:
            screenState->next = screen15_setup_intro_run();
            break;
        }
        if (screenState->next != 0)
        {
            screenState->phase = 3;
        }
        break;
    case 3:
        finished = 0;
        gui_screen_common_leave();
        switch (screenState->cur)
        {
        case 1:
            finished = screen1_menu_leave();
            break;
        case 2:
            finished = screen2_agb_lcd_leave();
            break;
        case 4:
            finished = screen4_language_leave();
            break;
        case 5:
            finished = screen5_color_leave();
            break;
        case 6:
            finished = screen6_touch_calib_leave();
            break;
        case 7:
            finished = screen7_nickname_leave();
            break;
        case 8:
            finished = screen8_message_leave();
            break;
        case 9:
            finished = screen9_alarm_leave();
            break;
        case 10:
            finished = screen10_time_leave();
            break;
        case 11:
            finished = screen11_date_leave();
            break;
        case 12:
            finished = screen12_birthday_leave();
            break;
        case 13:
            finished = screen13_startup_mode_leave();
            break;
        case 14:
            finished = screen14_setup_start_leave();
            break;
        case 15:
            finished = screen15_setup_intro_leave();
            break;
        }
        if (finished)
        {
            screenState->phase = 0;
        }
        break;
    }
}

/*---------------------------------------------------------------------------*
  Name:         gui_hw_init

  Description:  sub screen BG / palettes / OBJ setup of the GUI.

  Original:     0x02358E7C
 *---------------------------------------------------------------------------*/
void gui_hw_init(void)
{
    int     favoriteColor = FW_CONFIG->ncd.owner.favoriteColor;
    FWBootInfo *bootInfo = boot_info_get();
    u8     *colorPltt;

    OS_SetIrqFunction(OS_IE_V_BLANK, gui_vblank_intr);
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000,
                      GX_BG_CHARBASE_0x10000, GX_BG_EXTPLTT_01);
    G2S_SetBG0Offset(0, 0);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Offset(17, 25);
    obj_reset_mgr(obj_get_sub_mgr());
    obj_load_cell_chars(obj_get_sub_mgr(), &gui_obj_cells);
    GXS_LoadOBJPltt(gui_obj_pltt, 0, (u32)(gui_obj_pltt_end - gui_obj_pltt));
    GXS_LoadBGPltt(gui_bg_pltt, 0, (u32)(gui_chat_bg_pltt - gui_bg_pltt));
    GXS_LoadBGPltt(&gui_backdrop_color, 0, 2);
    colorPltt = gui_color_pltt + favoriteColor * 32;
    GXS_LoadOBJPltt(colorPltt, 0x1E0, 32);
    GXS_LoadBGPltt(colorPltt, 0x1E0, 32);
    gui_clear_vblank_funcs();
    if (bootInfo->needsSetup)
    {
        bar_setup(37, 41, 2);
        settings_clear_owner();
    }
    else
    {
        bar_setup(37, 41, 6);
        bar_hide();
    }
}

/*---------------------------------------------------------------------------*
  Name:         gui_vblank_intr

  Description:  V-blank interrupt handler of the GUI.

  Original:     0x02358F74
 *---------------------------------------------------------------------------*/
void gui_vblank_intr(void)
{
    int     i;

    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
    obj_vblank_transfer();
    top_vblank();
    for (i = 0; i < sVBlankFuncs.count; i++)
    {
        sVBlankFuncs.func[i] ();
    }
}

/*---------------------------------------------------------------------------*
  Name:         gui_add_vblank_func

  Description:  adds a function to call from the V-blank interrupt.

  Original:     0x02358FB8
 *---------------------------------------------------------------------------*/
void gui_add_vblank_func(void (*func) (void))
{
    sVBlankFuncs.func[sVBlankFuncs.count++] = func;
}

/*---------------------------------------------------------------------------*
  Name:         gui_clear_vblank_funcs

  Description:  empties the V-blank function list.

  Original:     0x02358FCC
 *---------------------------------------------------------------------------*/
void gui_clear_vblank_funcs(void)
{
    int     i;

    for (i = 0; i < 8; i++)
    {
        sVBlankFuncs.func[i] = NULL;
    }
    sVBlankFuncs.count = 0;
}
