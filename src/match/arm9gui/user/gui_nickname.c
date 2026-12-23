/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_nickname.c

  Screen 7: user name. Software keyboard (gui_keyboard.c / text input) on
  sub BG3, ten character labels for the name, OK / cancel buttons and the
  keyboard tabs; the name is saved to the NVRAM settings.

  Original functions: 0x0235C468 .. 0x0235CD6F (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_nickname.c --asm
 *---------------------------------------------------------------------------*/

#include "gui_kbd.h"


/* GUI data (Part 5) */
extern FWCellData gui_obj_cells;        /* 0x023C0ED8 */
extern FWRectTable gui_nick_rects;      /* 0x023A4AE8 */
extern FWCellTbl gui_nick_cell_tbl;     /* 0x023A5644 */
extern FWTextTable gui_nick_texts;      /* 0x023A6250 */

BOOL            nickname_cancel_pushed(void);
BOOL            nickname_ok_pushed(void);
u16             nickname_fade_out_coef(int counter, int count);
u16             nickname_fade_in_coef(int counter, int count);
void            nickname_draw_keyboard(int offsetY);
void            nickname_update_labels(void);
void            nickname_setup(void);
int             nickname_next_screen(void);
int             screen7_nickname_leave(void);
int             screen7_nickname_enter(void);
int             screen7_nickname_run(void);
void            screen7_nickname_init(void);

static int      sCounter;               /* 0x02373F50 */
static int      sChr;                   /* 0x02373F54: keyboard characters (offset) */
static FWTouch  sTouch;                 /* 0x02373F58 */
static FWLabel  sLabelOk;               /* 0x02373F64 */
static FWLabel  sLabelCancel;           /* 0x02373F90 */
static FWLabel  sLabelChar[10];         /* 0x02373FBC */
static u16      sScr[0x400];            /* 0x02374174: keyboard screen */

/*---------------------------------------------------------------------------*
  Name:         nickname_cancel_pushed

  Description:  cancel: touch or A on the cancel key.

  Original:     0x0235C468
 *---------------------------------------------------------------------------*/
BOOL nickname_cancel_pushed(void)
{
    GUIPoint cursor[4];

    kbd_get_cursor_corners(cursor);
    if (touch_clicked(&sTouch, 6))
    {
        return TRUE;
    }
    if ((repeat_get_keys() & 1) && cursor[0].x == 44 && cursor[0].y == 145)
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         nickname_ok_pushed

  Description:  OK: touch or A on the OK key, refused for an empty name.

  Original:     0x0235C4B0
 *---------------------------------------------------------------------------*/
BOOL nickname_ok_pushed(void)
{
    GUIPoint cursor[4];

    kbd_get_cursor_corners(cursor);
    if (touch_clicked(&sTouch, 5) || ((repeat_get_keys() & 1) && cursor[0].x == 144 && cursor[0].y == 145))
    {
        if (text_has_visible_char())
        {
            snd_play_se(27);
            return TRUE;
        }
        snd_play_se(15);
        return FALSE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         nickname_fade_out_coef, nickname_fade_in_coef

  Description:  blending coefficients of a fade.

  Original:     0x0235C50C, 0x0235C524
 *---------------------------------------------------------------------------*/
u16 nickname_fade_out_coef(int counter, int count)
{
    return (u16)((count - counter) * 16 / count);
}

u16 nickname_fade_in_coef(int counter, int count)
{
    return (u16)(counter * 16 / count);
}

/*---------------------------------------------------------------------------*
  Name:         nickname_draw_keyboard

  Description:  draws the keyboard OBJ (cursor, labels, keys, tabs).

  Original:     0x0235C538
 *---------------------------------------------------------------------------*/
void nickname_draw_keyboard(int offsetY)
{
    GUIPoint cursor[4];
    int     i;
    FWOamMgr *mgr;
    int     color;

    mgr = obj_get_sub_mgr();
    kbd_get_cursor_corners(cursor);
    (void)obj_draw_cell_mode_prio(obj_get_sub_mgr(), &gui_obj_cells, &gui_nick_cell_tbl, 16, cursor[0].x, cursor[0].y + offsetY, 1, 0);
    (void)obj_draw_cell_mode_prio(obj_get_sub_mgr(), &gui_obj_cells, &gui_nick_cell_tbl, 17, cursor[1].x, cursor[1].y + offsetY, 1, 0);
    (void)obj_draw_cell_mode_prio(obj_get_sub_mgr(), &gui_obj_cells, &gui_nick_cell_tbl, 18, cursor[2].x, cursor[2].y + offsetY, 1, 0);
    (void)obj_draw_cell_mode_prio(obj_get_sub_mgr(), &gui_obj_cells, &gui_nick_cell_tbl, 19, cursor[3].x, cursor[3].y + offsetY, 1, 0);
    if (kbd_get_page() == 0)
    {
        (void)obj_draw_cell_mode_prio(obj_get_sub_mgr(), &gui_obj_cells, &gui_nick_cell_tbl, 24, 0, offsetY, 1, 0);
    }
    else
    {
        (void)obj_draw_cell_mode_prio(obj_get_sub_mgr(), &gui_obj_cells, &gui_nick_cell_tbl, 25, 0, offsetY, 1, 0);
    }
    for (i = 0; i < 10; i++)
    {
        label_draw(&sLabelChar[i], i * 16, offsetY, 0, 1);
    }
    if (text_has_visible_char())
    {
        label_draw(&sLabelOk, 0, offsetY, 0, 1);
    }
    if (!boot_info_get()->needsSetup)
    {
        label_draw(&sLabelCancel, 0, offsetY, 0, 1);
    }
    if (!text_has_visible_char())
    {
        color = 10;
    }
    else if (touch_get_state(&sTouch, 5) == 1)
    {
        color = 15;
    }
    else
    {
        color = 10;
    }
    (void)obj_draw_cell_pltt_mode(mgr, &gui_obj_cells, &gui_nick_cell_tbl, 23, 0, offsetY, color, 1);
    if (boot_info_get()->needsSetup)
    {
        color = 10;
    }
    else if (touch_get_state(&sTouch, 6) == 1)
    {
        color = 15;
    }
    else
    {
        color = 10;
    }
    (void)obj_draw_cell_pltt_mode(mgr, &gui_obj_cells, &gui_nick_cell_tbl, 22, 0, offsetY, color, 1);
    {
        /* the 3 first tabs move in Japanese (hiragana / katakana) */
        int     tabJ[3] = { 16, 16, -32 };
        int     tab0[3] = { 0, 0, 0 };
        int    *tab;

        if (FW_CONFIG_OPTION.language == 0)
        {
            tab = tabJ;
        }
        else
        {
            tab = tab0;
        }
        (void)obj_draw_cell_pltt_mode(mgr, &gui_obj_cells, &gui_nick_cell_tbl, 11, 0, tab[0] + offsetY,
                           kbd_get_page() == 0 ? 15 : 2, 1);
        (void)obj_draw_cell_pltt_mode(mgr, &gui_obj_cells, &gui_nick_cell_tbl, 12, 0, tab[1] + offsetY,
                           kbd_get_page() == 2 ? 15 : 2, 1);
        (void)obj_draw_cell_pltt_mode(mgr, &gui_obj_cells, &gui_nick_cell_tbl, 13, 0, tab[2] + offsetY,
                           kbd_get_page() == 1 ? 15 : 2, 1);
    }
    (void)obj_draw_cell_pltt_mode(mgr, &gui_obj_cells, &gui_nick_cell_tbl, 14, 0, offsetY, kbd_get_page() == 3 ? 15 : 2, 1);
    (void)obj_draw_cell_pltt_mode(mgr, &gui_obj_cells, &gui_nick_cell_tbl, 15, 0, offsetY, kbd_get_page() == 4 ? 15 : 2, 1);
    for (i = 0; i < 10; i++)
    {
        int     cell = text_is_cursor_at(i) ? 10 : i;

        (void)obj_draw_cell_mode(mgr, &gui_obj_cells, &gui_nick_cell_tbl, cell, cell == 10 ? i * 16 : 0, offsetY, 1);
    }
    (void)obj_draw_cell_mode(mgr, &gui_obj_cells, &gui_nick_cell_tbl, 21, 0, offsetY, 1);
    (void)obj_draw_cell_mode(mgr, &gui_obj_cells, &gui_nick_cell_tbl, 20, 0, offsetY, 1);
}

/*---------------------------------------------------------------------------*
  Name:         nickname_update_labels

  Description:  one character of the name per label (space after the end).

  Original:     0x0235C864
 *---------------------------------------------------------------------------*/
void nickname_update_labels(void)
{
    int     i;
    u16     str[2];

    for (i = 0; i < 10; i++)
    {
        if (i < text_get_length())
        {
            str[0] = text_get_chars()[i];
            str[1] = 0;
            label_set_string(&sLabelChar[i], str);
        }
        else
        {
            str[0] = ' ';
            str[1] = 0;
            label_set_string(&sLabelChar[i], str);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         nickname_setup

  Description:  labels and keyboard setup.

  Original:     0x0235C8C0
 *---------------------------------------------------------------------------*/
void nickname_setup(void)
{
    int     i;
    u16     str[2];

    text_edit_nickname();
    for (i = 0; i < 10; i++)
    {
        FWLabel *label = &sLabelChar[i];

        label_add_item(label_get_sub_list(), label, &gui_nick_texts, 0);
        str[0] = ' ';
        str[1] = 0;
        label_set_string(label, str);
    }
    label_add_text(label_get_sub_list(), &sLabelOk, &gui_nick_texts, 161);
    label_add_text(label_get_sub_list(), &sLabelCancel, &gui_nick_texts, 160);
    repeat_set_keys(0x3F3);
    touch_reset(&sTouch);
    kbd_load_palette();
}

/*---------------------------------------------------------------------------*
  Name:         nickname_next_screen

  Description:  next screen.

  Original:     0x0235C948
 *---------------------------------------------------------------------------*/
int nickname_next_screen(void)
{
    return boot_info_get()->needsSetup ? 5 : 1;
}

/*---------------------------------------------------------------------------*
  Name:         screen7_nickname_leave

  Description:  screen 7 (user name entry): leave animation, TRUE when done.

  Original:     0x0235C968
 *---------------------------------------------------------------------------*/
int screen7_nickname_leave(void)
{
    if (!popup_is_open() && sCounter < 16)
    {
        sCounter++;
    }
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG3, GX_BLEND_PLANEMASK_BG0, nickname_fade_out_coef(sCounter, 16),
                      nickname_fade_in_coef(sCounter, 16));
    G2S_SetBG3Offset(472, -56 - sCounter);
    nickname_draw_keyboard(sCounter);
    if (sCounter == 16)
    {
        sCounter = 0;
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
        G2S_SetBG3Offset(0, 0);
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         screen7_nickname_enter

  Description:  screen 7 (user name entry): enter animation, TRUE when done.

  Original:     0x0235CA10
 *---------------------------------------------------------------------------*/
int screen7_nickname_enter(void)
{
    if (sCounter < 16)
    {
        sCounter++;
    }
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG3, GX_BLEND_PLANEMASK_BG0, nickname_fade_in_coef(sCounter, 16),
                      nickname_fade_out_coef(sCounter, 16));
    G2S_SetBG3Offset(472, sCounter - 72);
    nickname_draw_keyboard(-(sCounter - 16));
    bar_enable();
    if (sCounter == 16)
    {
        sCounter = 0;
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         screen7_nickname_run

  Description:  screen 7 (user name entry): main step, returns the next
                screen (0: stay).

  Original:     0x0235CAB0
 *---------------------------------------------------------------------------*/
int screen7_nickname_run(void)
{
    int     next = 0;

    {
        void   *chr = kbd_get_chr();
        u32     size = kbd_chr_size();

        GXS_LoadBG3Char(chr, (u32)(sChr * 32), size);
    }
    touch_update(&sTouch, &gui_nick_rects);
    repeat_update();
    if (bar_button_pushed(0) || (repeat_get_keys() & 1))
    {
        kbd_press_cursor_key();
    }
    else if (bar_button_pushed(1) && repeat_get_keys() == 0)
    {
        if (text_get_length() > 0)
        {
            snd_play_se(8);
        }
        text_backspace();
    }
    if (input_key_triggered(PAD_BUTTON_Y))
    {
        kbd_next_page();
    }
    else if (repeat_get_keys() & PAD_BUTTON_X)
    {
        text_cycle_kana();
    }
    kbd_update();
    text_apply_key();
    if (nickname_ok_pushed())
    {
        FW_BOOT_SETTINGS_BAD = 0;
        MI_CpuFill16(FW_CONFIG->ncd.owner.nickname.str, 0, sizeof(FW_CONFIG->ncd.owner.nickname.str));
        MI_CpuCopy16(text_get_chars(), FW_CONFIG->ncd.owner.nickname.str, (u32)(text_get_length() * 2));
        FW_CONFIG->ncd.owner.nickname.length = (u8)text_get_length();
        settings_write(FW_CONFIG);
        if (boot_info_get()->needsSetup)
        {
            guide_complete_step(6);
        }
        if (boot_info_get()->needsSetup)
        {
            guide_complete_step(4);
        }
        else
        {
            status_bar_set_name();
        }
        popup_open(88, 0);
        bar_hide_ok();
        bar_hide_back();
        next = nickname_next_screen();
    }
    else if (nickname_cancel_pushed())
    {
        if (boot_info_get()->needsSetup)
        {
            snd_play_se(15);
        }
        else
        {
            snd_play_se(32);
            next = nickname_next_screen();
        }
    }
    if (touch_clicked(&sTouch, 0))
    {
        kbd_select_tab(0);
    }
    else if (touch_clicked(&sTouch, 1))
    {
        kbd_select_tab(1);
    }
    else if (touch_clicked(&sTouch, 2))
    {
        kbd_select_tab(2);
    }
    else if (touch_clicked(&sTouch, 3))
    {
        kbd_select_tab(3);
    }
    else if (touch_clicked(&sTouch, 4))
    {
        kbd_select_tab(4);
    }
    nickname_update_labels();
    nickname_draw_keyboard(0);
    if (next)
    {
        bar_disable();
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         screen7_nickname_init

  Description:  screen 7 (user name entry): init callback.

  Original:     0x0235CC90
 *---------------------------------------------------------------------------*/
void screen7_nickname_init(void)
{
    FWBootInfo *bootInfo = boot_info_get();

    kbd_build_screen(sScr, 10, sChr);
    kbd_setup(40, 56, 1);
    G2S_SetBG0Offset(0, 0);
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000,
                      GX_BG_CHARBASE_0x10000, GX_BG_EXTPLTT_01);
    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x5000,
                          GX_BG_CHARBASE_0x18000);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
    GXS_LoadBG3Scr(sScr, 0, sizeof(sScr));
    {
        void   *chr = kbd_get_chr();
        u32     size = kbd_chr_size();

        GXS_LoadBG3Char(chr, (u32)(sChr * 32), size);
    }
    if (boot_info_get()->needsSetup)
    {
        guide_go_to_step(4);
    }
    nickname_setup();
    if (bootInfo->needsSetup)
    {
        bar_show_ok();
        bar_show_back();
    }
    sCounter = 0;
    bar_set_button_text(32, 0);
    bar_set_button_text(40, 1);
}
