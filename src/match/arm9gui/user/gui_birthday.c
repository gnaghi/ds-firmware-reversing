/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_birthday.c

  Screen 12: birthday. Month / day with arrows (month first in Japanese
  and English); A saves it. In settings mode (first boot) the screen ends
  with the confirmation that sets all the "input done" option bits, or
  powers off.

  Original functions: 0x0235F258 .. 0x0235FB53 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_birthday.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

typedef struct BirthdayWork
{
    int         counter;                /* +0x00 */
    NVRAMConfigDate date;               /* +0x04 */
    int         state;                  /* +0x08 */
    int         field;                  /* +0x0C: 0 month, 1 day */
    FWTouch     touch;                  /* +0x10 */
    GUISlide    slide;                  /* +0x1C */
    int         step;                   /* +0x24 */
    int         arrow[4];               /* +0x28: touch state of the arrows */
    int         x[2];                   /* +0x38: x of each field */
    int         labelX[2];              /* +0x40 */
    const s16  *digitX[2];              /* +0x48: x of the digits of each field */
    int         key[2];                 /* +0x50: pad key selecting each field */
    int         arrows;                 /* +0x58: arrows shown */
    FWLabel     label[2];               /* +0x5C */
}
BirthdayWork;


extern const s16 gui_bday_key[2];       /* 0x02373400 */
extern const s16 gui_bday_label_x[2];   /* 0x02373404 */
extern const s16 gui_bday_x[2];         /* 0x02373408 */
extern const s16 gui_bday_month_x[2];   /* 0x0237340C */
extern const s16 gui_bday_day_x[2];     /* 0x02373410 */
extern const int gui_bday_digit[10];    /* 0x02373414: cell of each digit */

/* GUI data (Part 5) */
extern FWCellData gui_obj_cells;        /* 0x023C0ED8 */
extern FWRectTable gui_bday_rects;      /* 0x023A47B4 */
extern FWCellTbl gui_bday_cell_tbl;     /* 0x023A4BC4 */
extern FWTextTable gui_bday_texts;      /* 0x023A57A8 */

int             screen12_birthday_leave(void);
int             screen12_birthday_run(void);
int             screen12_birthday_enter(void);
void            screen12_birthday_init(void);
void            birthday_power_off_fade(void);
void            birthday_finish_setup_ask(FWTouch *touch);
int             birthday_wait_message(void);
int             birthday_input(FWTouch *touch);
void            birthday_draw(void);
int             birthday_next_screen_cancel(void);

static BirthdayWork sBday;              /* 0x02375974 */

/*---------------------------------------------------------------------------*
  Name:         screen12_birthday_leave

  Description:  screen 12 (birthday entry): leave animation, TRUE when done.

  Original:     0x0235F258
 *---------------------------------------------------------------------------*/
int screen12_birthday_leave(void)
{
    BOOL    done = slide_leave(&sBday.slide, &sBday.counter);

    birthday_draw();
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen12_birthday_run

  Description:  screen 12 (birthday entry): main step, returns the next
                screen (0: stay).

  Original:     0x0235F278
 *---------------------------------------------------------------------------*/
int screen12_birthday_run(void)
{
    int     next = 0;

    touch_update(&sBday.touch, &gui_bday_rects);
    switch (sBday.state)
    {
    case 0:
        next = birthday_input(&sBday.touch);
        break;
    case 1:
        next = birthday_wait_message();
        break;
    case 2:
        birthday_finish_setup_ask(&sBday.touch);
        break;
    case 3:
        birthday_power_off_fade();
        break;
    }
    birthday_draw();
    if (next)
    {
        bar_disable();
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         screen12_birthday_enter

  Description:  screen 12 (birthday entry): enter animation, TRUE when done.

  Original:     0x0235F2E0
 *---------------------------------------------------------------------------*/
int screen12_birthday_enter(void)
{
    BOOL    done = FALSE;

    switch (sBday.step)
    {
    case 0:
        if (slide_enter(&sBday.slide, &sBday.counter))
        {
            sBday.counter = 0;
            sBday.arrows = 1;
            sBday.step = 1;
        }
        break;
    case 1:
        if (slide_arrows_in(&sBday.slide))
        {
            bar_enable();
            done = TRUE;
        }
        break;
    }
    birthday_draw();
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen12_birthday_init

  Description:  screen 12 (birthday entry): init callback.

  Original:     0x0235F330
 *---------------------------------------------------------------------------*/
void screen12_birthday_init(void)
{
    FWLabelList *list;
    int     days;

    MI_CpuClearFast(&sBday, sizeof(sBday));
    sBday.date = FW_CONFIG->ncd.owner.birthday;
    if (sBday.date.month < 1 || sBday.date.month > 12)
    {
        sBday.date.month = 1;
    }
    days = date_days_in_month(0, sBday.date.month, TRUE);
    if (sBday.date.day < 1 || days < sBday.date.day)
    {
        sBday.date.day = 1;
    }
    switch (FW_CONFIG_OPTION.language)
    {
    case 0:
    case 1:
        sBday.x[0] = gui_bday_x[0];
        sBday.x[1] = gui_bday_x[1];
        sBday.digitX[0] = gui_bday_month_x;
        sBday.digitX[1] = gui_bday_day_x;
        sBday.labelX[0] = gui_bday_label_x[0];
        sBday.labelX[1] = gui_bday_label_x[1];
        sBday.key[0] = gui_bday_key[0];
        sBday.key[1] = gui_bday_key[1];
        sBday.field = 0;
        break;
    default:
        sBday.x[0] = gui_bday_x[1];
        sBday.x[1] = gui_bday_x[0];
        sBday.digitX[0] = gui_bday_day_x;
        sBday.digitX[1] = gui_bday_month_x;
        sBday.labelX[0] = gui_bday_label_x[1];
        sBday.labelX[1] = gui_bday_label_x[0];
        sBday.key[0] = gui_bday_key[1];
        sBday.key[1] = gui_bday_key[0];
        sBday.field = 1;
        break;
    }
    sBday.arrow[0] = 2;
    sBday.arrow[1] = 2;
    sBday.arrow[2] = 2;
    sBday.arrow[3] = 2;
    slide_init(&sBday.slide);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG0, 0, 16);
    touch_reset(&sBday.touch);
    input_set_repeat_mask(PAD_KEY_UP | PAD_KEY_DOWN);
    list = label_get_sub_list();
    label_add_text(list, &sBday.label[0], &gui_bday_texts, 23);
    label_add_text(list, &sBday.label[1], &gui_bday_texts, 22);
    rect_table_get(&gui_bday_rects, 3)->x.v = (s16)sBday.x[0];
    rect_table_get(&gui_bday_rects, 2)->x.v = (s16)sBday.x[0];
    rect_table_get(&gui_bday_rects, 4)->x.v = (s16)sBday.x[0];
    rect_table_get(&gui_bday_rects, 1)->x.v = (s16)sBday.x[1];
    rect_table_get(&gui_bday_rects, 0)->x.v = (s16)sBday.x[1];
    rect_table_get(&gui_bday_rects, 5)->x.v = (s16)sBday.x[1];
    if (boot_info_get()->needsSetup)
    {
        bar_show_ok();
        bar_show_back();
        bar_set_button_text(31, 0);
        bar_set_button_text(38, 1);
        guide_go_to_step(8);
    }
    else
    {
        bar_set_button_text(31, 0);
        bar_set_button_text(39, 1);
    }
}

/*---------------------------------------------------------------------------*
  Name:         birthday_power_off_fade

  Description:  state 3: fades both screens out, then powers off.

  Original:     0x0235F598
 *---------------------------------------------------------------------------*/
void birthday_power_off_fade(void)
{
    if (++sBday.counter <= 30)
    {
        int     brightness = -(sBday.counter * 16) / 30;

        GX_SetMasterBrightness(brightness);
        GXS_SetMasterBrightness(brightness);
    }
    else
    {
        PM_ForceToPowerOff();
    }
}

/*---------------------------------------------------------------------------*
  Name:         birthday_finish_setup_ask

  Description:  state 2: end of the settings mode (A: all settings marked
                as entered, then power off).

  Original:     0x0235F5DC
 *---------------------------------------------------------------------------*/
void birthday_finish_setup_ask(FWTouch *touch)
{
#pragma unused(touch)
    if (!popup_is_open())
    {
        sBday.state = 0;
    }
    else if (!popup_close_requested())
    {
        if (bar_button_pushed(0))
        {
            sBday.counter = 0;
            sBday.state = 3;
            if (boot_info_get()->settingsLost)
            {
                FW_CONFIG_OPTION.settingsLost = 0;
                FW_CONFIG_OPTION.input_tp = 1;
            }
            FW_BOOT_SETTINGS_BAD = 0;
            FW_CONFIG_OPTION.input_language = 1;
            FW_CONFIG_OPTION.input_favoriteColor = 1;
            FW_CONFIG_OPTION.input_nickname = 1;
            FW_CONFIG_OPTION.input_rtc = 1;
            FW_CONFIG_OPTION.input_birthday = 1;
            settings_write(FW_CONFIG);
            snd_play_se(28);
        }
        else if (bar_button_pushed(1))
        {
            bar_set_button_text(31, 0);
            bar_set_button_text(38, 1);
            guide_go_to_step(8);
            popup_close();
            snd_play_se(32);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         birthday_wait_message

  Description:  state 1: once the message is closed, leaves (or, in
                settings mode, asks for the end of the settings).

  Original:     0x0235F6C8
 *---------------------------------------------------------------------------*/
int birthday_wait_message(void)
{
    if (!popup_is_open())
    {
        if (boot_info_get()->needsSetup)
        {
            bar_show_ok();
            bar_show_back();
            bar_set_button_text(37, 0);
            bar_set_button_text(39, 1);
            popup_open(73, 1);
            sBday.state = 2;
            guide_go_to_step(9);
        }
        else
        {
            return 1;
        }
    }
    return 0;
}

/*---------------------------------------------------------------------------*
  Name:         birthday_input

  Description:  state 0: input, A saves the birthday.

  Original:     0x0235F720
 *---------------------------------------------------------------------------*/
int birthday_input(FWTouch *touch)
{
    int     next = 0;
    int     days = date_days_in_month(0, sBday.date.month, TRUE);
    u16     monthKeys = 0;
    u16     dayKeys = 0;
    int     prevField = sBday.field;

    switch (prevField)
    {
    case 0:
        monthKeys = 0xFFFF;
        break;
    case 1:
        dayKeys = 0xFFFF;
        break;
    }
    if (arrow_pushed(touch, 3, (u16)(monthKeys & PAD_KEY_UP)))
    {
        sBday.date.month++;
        if (sBday.date.month > 12)
        {
            sBday.date.month = 1;
        }
        sBday.field = 0;
        snd_play_se(47);
    }
    else if (arrow_pushed(touch, 2, (u16)(monthKeys & PAD_KEY_DOWN)))
    {
        sBday.date.month--;
        if (sBday.date.month < 1)
        {
            sBday.date.month = 12;
        }
        sBday.field = 0;
        snd_play_se(48);
    }
    else if (arrow_pushed(touch, 1, (u16)(dayKeys & PAD_KEY_UP)))
    {
        sBday.date.day++;
        if (sBday.date.day > days)
        {
            sBday.date.day = 1;
        }
        sBday.field = 1;
        snd_play_se(47);
    }
    else if (arrow_pushed(touch, 0, (u16)(dayKeys & PAD_KEY_DOWN)))
    {
        sBday.date.day--;
        if (sBday.date.day < 1)
        {
            sBday.date.day = (u8)days;
        }
        sBday.field = 1;
        snd_play_se(48);
    }
    else if (touch_just_pressed(touch, 4) || input_key_triggered(sBday.key[0]))
    {
        sBday.field = 0;
    }
    else if (touch_just_pressed(touch, 5) || input_key_triggered(sBday.key[1]))
    {
        sBday.field = 1;
    }
    days = date_days_in_month(0, sBday.date.month, TRUE);
    if (sBday.date.day > days)
    {
        sBday.date.day = (u8)days;
    }
    if (prevField != sBday.field)
    {
        snd_play_se(29);
    }
    sBday.arrow[0] = arrow_pltt(touch, 3, (u16)(monthKeys & PAD_KEY_UP));
    sBday.arrow[1] = arrow_pltt(touch, 2, (u16)(monthKeys & PAD_KEY_DOWN));
    sBday.arrow[2] = arrow_pltt(touch, 1, (u16)(dayKeys & PAD_KEY_UP));
    sBday.arrow[3] = arrow_pltt(touch, 0, (u16)(dayKeys & PAD_KEY_DOWN));
    if (bar_button_pushed(0))
    {
        FW_BOOT_SETTINGS_BAD = 0;
        FW_CONFIG->ncd.owner.birthday.month = sBday.date.month;
        FW_CONFIG->ncd.owner.birthday.day = sBday.date.day;
        settings_write(FW_CONFIG);
        popup_open(77, 0);
        sBday.state = 1;
        snd_play_se(27);
        if (boot_info_get()->needsSetup)
        {
            guide_complete_step(9);
        }
        bar_hide_ok();
        bar_hide_back();
    }
    else if (bar_button_pushed(1))
    {
        snd_play_se(32);
        next = birthday_next_screen_cancel();
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         birthday_draw

  Description:  draws the birthday, arrows and labels.

  Original:     0x0235F970
 *---------------------------------------------------------------------------*/
void birthday_draw(void)
{
    int     y;
    int     month[2];
    int     day[2];
    int     color;
    int     i;

    (void)obj_get_sub_mgr();
    y = sBday.slide.y >> FX32_SHIFT;
    month[0] = sBday.date.month / 10;
    month[1] = sBday.date.month % 10;
    day[0] = sBday.date.day / 10;
    day[1] = sBday.date.day % 10;
    color = sBday.field == 0 ? 15 : 2;
    for (i = 0; i < 2; i++)
    {
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_bday_cell_tbl, gui_bday_digit[month[i]],
                           sBday.digitX[0][i], y, color, 1);
    }
    (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_bday_cell_tbl, 4, sBday.x[0], y, color, 1);
    color = sBday.field == 1 ? 15 : 2;
    for (i = 0; i < 2; i++)
    {
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_bday_cell_tbl, gui_bday_digit[day[i]],
                           sBday.digitX[1][i], y, color, 1);
    }
    (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_bday_cell_tbl, 5, sBday.x[1], y, color, 1);
    if (sBday.arrows)
    {
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_bday_cell_tbl, 3, sBday.x[0], y + sBday.slide.x,
                           sBday.arrow[0], 1);
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_bday_cell_tbl, 2, sBday.x[0], y - sBday.slide.x,
                           sBday.arrow[1], 1);
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_bday_cell_tbl, 1, sBday.x[1], y + sBday.slide.x,
                           sBday.arrow[2], 1);
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_bday_cell_tbl, 0, sBday.x[1], y - sBday.slide.x,
                           sBday.arrow[3], 1);
    }
    label_draw(&sBday.label[0], sBday.labelX[0], y, 1, 1);
    label_draw(&sBday.label[1], sBday.labelX[1], y, 1, 1);
}

/*---------------------------------------------------------------------------*
  Name:         birthday_next_screen_cancel

  Description:  next screen when leaving without saving.

  Original:     0x0235FB34
 *---------------------------------------------------------------------------*/
int birthday_next_screen_cancel(void)
{
    return boot_info_get()->needsSetup ? 10 : 1;
}
