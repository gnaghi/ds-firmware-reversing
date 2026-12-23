/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_message.c

  Screen 8: message (comment of the user settings). Same layout as the
  user name screen (gui_nickname.c) with 26 characters on two lines.

  Original functions: 0x0235CD70 .. 0x0235D5DF (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_message.c --asm
 *---------------------------------------------------------------------------*/

#include "gui_kbd.h"


/* GUI data (Part 5) */
extern FWCellData gui_obj_cells;        /* 0x023C0ED8 */
extern FWRectTable gui_msg_rects;       /* 0x023A4A68 */
extern FWCellTbl gui_msg_cell_tbl;      /* 0x023A5334 */
extern FWTextTable gui_msg_texts;       /* 0x023A60E0 */

u16             message_fade_out_coef(int counter, int count);
u16             message_fade_in_coef(int counter, int count);
BOOL            message_cancel_pushed(void);
BOOL            message_ok_pushed(void);
void            message_update_labels(void);
void            message_setup(void);
void            message_draw_keyboard(int offsetY);
int             screen8_message_leave(void);
int             screen8_message_enter(void);
int             screen8_message_run(void);
void            screen8_message_init(void);

static int      sCounter;               /* 0x02374974 */
static int      sChr;                   /* 0x02374978: keyboard characters (offset) */
static FWTouch  sTouch;                 /* 0x0237497C */
static FWLabel  sLabelOk;               /* 0x02374988 */
static FWLabel  sLabelCancel;           /* 0x023749B4 */
static FWLabel  sLabelChar[26];         /* 0x023749E0 */
static u16      sScr[0x400];            /* 0x02374E58: keyboard screen */

/*---------------------------------------------------------------------------*
  Name:         message_fade_out_coef, message_fade_in_coef

  Description:  blending coefficients of a fade.

  Original:     0x0235CD70, 0x0235CD88
 *---------------------------------------------------------------------------*/
u16 message_fade_out_coef(int counter, int count)
{
    return (u16)((count - counter) * 16 / count);
}

u16 message_fade_in_coef(int counter, int count)
{
    return (u16)(counter * 16 / count);
}

/*---------------------------------------------------------------------------*
  Name:         message_cancel_pushed

  Description:  cancel: touch or A on the cancel key.

  Original:     0x0235CD9C
 *---------------------------------------------------------------------------*/
BOOL message_cancel_pushed(void)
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
  Name:         message_ok_pushed

  Description:  OK: touch or A on the OK key.

  Original:     0x0235CDE4
 *---------------------------------------------------------------------------*/
BOOL message_ok_pushed(void)
{
    GUIPoint cursor[4];

    kbd_get_cursor_corners(cursor);
    if (touch_clicked(&sTouch, 5) || ((repeat_get_keys() & 1) && cursor[0].x == 144 && cursor[0].y == 145))
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         message_update_labels

  Description:  one character of the message per label.

  Original:     0x0235CE28
 *---------------------------------------------------------------------------*/
void message_update_labels(void)
{
    int     i;
    u16     str[2];

    for (i = 0; i < 26; i++)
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
  Name:         message_setup

  Description:  labels and keyboard setup.

  Original:     0x0235CE84
 *---------------------------------------------------------------------------*/
void message_setup(void)
{
    int     i;
    u16     str[2];

    text_edit_message();
    for (i = 0; i < 26; i++)
    {
        FWLabel *label = &sLabelChar[i];

        label_add_item(label_get_sub_list(), label, &gui_msg_texts, 0);
        str[0] = ' ';
        str[1] = 0;
        label_set_string(label, str);
    }
    label_add_text(label_get_sub_list(), &sLabelOk, &gui_msg_texts, 18);
    label_add_text(label_get_sub_list(), &sLabelCancel, &gui_msg_texts, 17);
    repeat_set_keys(0x3F3);
    touch_reset(&sTouch);
    kbd_load_palette();
}

/*---------------------------------------------------------------------------*
  Name:         message_draw_keyboard

  Description:  draws the keyboard OBJ (cursor, labels, keys, tabs).

  Original:     0x0235CF0C
 *---------------------------------------------------------------------------*/
void message_draw_keyboard(int offsetY)
{
    GUIPoint cursor[4];
    int     i;
    FWOamMgr *mgr;
    int     color;

    mgr = obj_get_sub_mgr();
    kbd_get_cursor_corners(cursor);
    (void)obj_draw_cell_mode_prio(obj_get_sub_mgr(), &gui_obj_cells, &gui_msg_cell_tbl, 29, cursor[0].x, cursor[0].y + offsetY, 1, 0);
    (void)obj_draw_cell_mode_prio(obj_get_sub_mgr(), &gui_obj_cells, &gui_msg_cell_tbl, 30, cursor[1].x, cursor[1].y + offsetY, 1, 0);
    (void)obj_draw_cell_mode_prio(obj_get_sub_mgr(), &gui_obj_cells, &gui_msg_cell_tbl, 31, cursor[2].x, cursor[2].y + offsetY, 1, 0);
    (void)obj_draw_cell_mode_prio(obj_get_sub_mgr(), &gui_obj_cells, &gui_msg_cell_tbl, 32, cursor[3].x, cursor[3].y + offsetY, 1, 0);
    if (kbd_get_page() == 0)
    {
        (void)obj_draw_cell_mode_prio(obj_get_sub_mgr(), &gui_obj_cells, &gui_msg_cell_tbl, 40, 0, offsetY, 1, 0);
    }
    else
    {
        (void)obj_draw_cell_mode_prio(obj_get_sub_mgr(), &gui_obj_cells, &gui_msg_cell_tbl, 41, 0, offsetY, 1, 0);
    }
    for (i = 0; i < 26; i++)
    {
        label_draw(&sLabelChar[i], i % 13 * 16, offsetY + i / 13 * 16, 0, 1);
    }
    label_draw(&sLabelOk, 0, offsetY, 0, 1);
    if (touch_get_state(&sTouch, 5) == 1)
    {
        color = 15;
    }
    else
    {
        color = 10;
    }
    (void)obj_draw_cell_pltt_mode(mgr, &gui_obj_cells, &gui_msg_cell_tbl, 39, 0, offsetY, color, 1);
    label_draw(&sLabelCancel, 0, offsetY, 0, 1);
    if (touch_get_state(&sTouch, 6) == 1)
    {
        color = 15;
    }
    else
    {
        color = 10;
    }
    (void)obj_draw_cell_pltt_mode(mgr, &gui_obj_cells, &gui_msg_cell_tbl, 38, 0, offsetY, color, 1);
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
        (void)obj_draw_cell_pltt_mode(mgr, &gui_obj_cells, &gui_msg_cell_tbl, 33, 0, tab[0] + offsetY,
                           kbd_get_page() == 0 ? 15 : 2, 1);
        (void)obj_draw_cell_pltt_mode(mgr, &gui_obj_cells, &gui_msg_cell_tbl, 34, 0, tab[1] + offsetY,
                           kbd_get_page() == 2 ? 15 : 2, 1);
        (void)obj_draw_cell_pltt_mode(mgr, &gui_obj_cells, &gui_msg_cell_tbl, 35, 0, tab[2] + offsetY,
                           kbd_get_page() == 1 ? 15 : 2, 1);
    }
    (void)obj_draw_cell_pltt_mode(mgr, &gui_obj_cells, &gui_msg_cell_tbl, 36, 0, offsetY, kbd_get_page() == 3 ? 15 : 2, 1);
    (void)obj_draw_cell_pltt_mode(mgr, &gui_obj_cells, &gui_msg_cell_tbl, 37, 0, offsetY, kbd_get_page() == 4 ? 15 : 2, 1);
    (void)obj_draw_cell_mode(mgr, &gui_obj_cells, &gui_msg_cell_tbl, 26, 0, offsetY, 1);
    (void)obj_draw_cell_mode(mgr, &gui_obj_cells, &gui_msg_cell_tbl, 27, 0, offsetY, 1);
    for (i = 0; i < 26; i++)
    {
        int     cell = text_is_cursor_at(i) ? 28 : i;
        int     x;
        int     y;

        if (cell == 28)
        {
            y = i / 13 * 16;
            x = i % 13 * 16;
        }
        else
        {
            y = 0;
            x = 0;
        }
        (void)obj_draw_cell_mode(mgr, &gui_obj_cells, &gui_msg_cell_tbl, cell, x, y + offsetY, 1);
    }
}

/*---------------------------------------------------------------------------*
  Name:         screen8_message_leave

  Description:  screen 8 (user message entry): leave animation, TRUE when
                done.

  Original:     0x0235D234
 *---------------------------------------------------------------------------*/
int screen8_message_leave(void)
{
    if (!popup_is_open() && sCounter < 16)
    {
        sCounter++;
    }
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG3, GX_BLEND_PLANEMASK_BG0, message_fade_out_coef(sCounter, 16),
                      message_fade_in_coef(sCounter, 16));
    G2S_SetBG3Offset(472, -56 - sCounter);
    message_draw_keyboard(sCounter);
    if (sCounter == 16)
    {
        sCounter = 0;
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         screen8_message_enter

  Description:  screen 8 (user message entry): enter animation, TRUE when
                done.

  Original:     0x0235D2D8
 *---------------------------------------------------------------------------*/
int screen8_message_enter(void)
{
    if (sCounter < 16)
    {
        sCounter++;
    }
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG3, GX_BLEND_PLANEMASK_BG0, message_fade_in_coef(sCounter, 16),
                      message_fade_out_coef(sCounter, 16));
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    G2S_SetBG3Offset(472, sCounter - 73);
    message_draw_keyboard(-(sCounter - 15));
    bar_enable();
    if (sCounter == 16)
    {
        sCounter = 0;
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         screen8_message_run

  Description:  screen 8 (user message entry): main step, returns the next
                screen (0: stay).

  Original:     0x0235D378
 *---------------------------------------------------------------------------*/
int screen8_message_run(void)
{
    int     next = 0;

    G2S_SetBG3Offset(472, -56);
    {
        void   *chr = kbd_get_chr();
        u32     size = kbd_chr_size();

        GXS_LoadBG3Char(chr, (u32)(sChr * 32), size);
    }
    touch_update(&sTouch, &gui_msg_rects);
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
    if (message_ok_pushed())
    {
        FW_BOOT_SETTINGS_BAD = 0;
        MI_CpuFill16(FW_CONFIG->ncd.owner.comment.str, 0, sizeof(FW_CONFIG->ncd.owner.comment.str));
        MI_CpuCopy16(text_get_chars(), FW_CONFIG->ncd.owner.comment.str, (u32)(text_get_length() * 2));
        FW_CONFIG->ncd.owner.comment.length = (u8)text_get_length();
        settings_write(FW_CONFIG);
        popup_open(80, 0);
        snd_play_se(27);
        bar_hide_ok();
        bar_hide_back();
        next = 1;
    }
    else if (message_cancel_pushed())
    {
        snd_play_se(32);
        next = 1;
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
    message_update_labels();
    message_draw_keyboard(0);
    if (next)
    {
        bar_disable();
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         screen8_message_init

  Description:  screen 8 (user message entry): init callback.

  Original:     0x0235D520
 *---------------------------------------------------------------------------*/
void screen8_message_init(void)
{
    kbd_build_screen(sScr, 10, sChr);
    kbd_setup(40, 56, 1);
    G2S_SetBG3Offset(472, -56);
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
    message_setup();
    sCounter = 0;
    bar_set_button_text(32, 0);
    bar_set_button_text(40, 1);
}
