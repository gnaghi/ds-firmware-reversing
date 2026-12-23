/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_date.c

  Screen 11: date. Year (2000-2099) / month / day with arrows, in the
  order of the language (Japanese Y/M/D, English M/D/Y, others D/M/Y);
  A stores the offset between the RTC and the new date in the NVRAM.

  Original functions: 0x0235E7C4 .. 0x0235F257 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_date.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

typedef struct DateWork
{
    int         counter;                /* +0x00 */
    RTCDate     date;                   /* +0x04: full year */
    int         phase;                  /* +0x14: 0 input, 1 leaving */
    int         rsv18;                  /* +0x18: cleared on leaving, never read */
    FWTouch     touch;                  /* +0x1C */
    GUISlide    slide;                  /* +0x28 */
    int         step;                   /* +0x30 */
    int         field;                  /* +0x34: 0 year, 1 month, 2 day */
    int         arrow[6];               /* +0x38: touch state of the arrows */
    int         x[3];                   /* +0x50: x of each field */
    int         labelX[3];              /* +0x5C */
    const s16  *digitX[3];              /* +0x68: x of the digits of each field */
    int         order[3];               /* +0x74: fields from left to right */
    int         arrows;                 /* +0x80: arrows shown */
    FWLabel     label[3];               /* +0x84 */
}
DateWork;


extern const s16 gui_date_label_x[6];   /* 0x023733A0 */
extern const s16 gui_date_x[6];         /* 0x023733AC */
extern const s16 gui_date_year_x_jp[4]; /* 0x023733B8 */
extern const s16 gui_date_year_x[4];    /* 0x023733C0 */
extern const s16 gui_date_month_x_jp[2];        /* 0x023733C8 */
extern const s16 gui_date_two_x_a[2];   /* 0x023733CC */
extern const s16 gui_date_day_x_jp[2];  /* 0x023733D0 */
extern const s16 gui_date_two_x_b[2];   /* 0x023733D4 */
extern const int gui_date_digit[10];    /* 0x023733D8: cell of each digit */

/* GUI data (Part 5) */
extern FWCellData gui_obj_cells;        /* 0x023C0ED8 */
extern FWRectTable gui_date_rects;      /* 0x023A47F4 */
extern FWCellTbl gui_date_cell_tbl;     /* 0x023A4C7C */
extern FWTextTable gui_date_texts;      /* 0x023A5800 */

int             screen11_date_leave(void);
int             screen11_date_run(void);
int             screen11_date_enter(void);
void            screen11_date_init(void);
int             date_wait_message(void);
int             date_input(FWTouch *touch);
void            date_draw(void);
int             date_next_screen_cancel(void);
int             date_next_screen_saved(void);

static DateWork sDate;                  /* 0x0237586C */

/*---------------------------------------------------------------------------*
  Name:         screen11_date_leave

  Description:  screen 11 (date setting): leave animation, TRUE when done.

  Original:     0x0235E7C4
 *---------------------------------------------------------------------------*/
int screen11_date_leave(void)
{
    BOOL    done = slide_leave(&sDate.slide, &sDate.counter);

    date_draw();
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen11_date_run

  Description:  screen 11 (date setting): main step, returns the next screen
                (0: stay).

  Original:     0x0235E7E4
 *---------------------------------------------------------------------------*/
int screen11_date_run(void)
{
    int     next = 0;

    touch_update(&sDate.touch, &gui_date_rects);
    switch (sDate.phase)
    {
    case 0:
        next = date_input(&sDate.touch);
        break;
    case 1:
        next = date_wait_message();
        break;
    }
    date_draw();
    if (next)
    {
        bar_disable();
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         screen11_date_enter

  Description:  screen 11 (date setting): enter animation, TRUE when done.

  Original:     0x0235E830
 *---------------------------------------------------------------------------*/
int screen11_date_enter(void)
{
    BOOL    done = FALSE;

    switch (sDate.step)
    {
    case 0:
        if (slide_enter(&sDate.slide, &sDate.counter))
        {
            sDate.counter = 0;
            sDate.arrows = 1;
            sDate.step = 1;
        }
        break;
    case 1:
        if (slide_arrows_in(&sDate.slide))
        {
            bar_enable();
            done = TRUE;
        }
        break;
    }
    date_draw();
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen11_date_init

  Description:  screen 11 (date setting): init callback.

  Original:     0x0235E884
 *---------------------------------------------------------------------------*/
void screen11_date_init(void)
{
    RTCDate date;
    FWLabelList *list;
    int     i;

    rtc_get_date(&date);
    MI_CpuClearFast(&sDate, sizeof(sDate));
    sDate.date = date;
    sDate.date.year += 2000;
    if (FW_CONFIG_OPTION.language == 0)
    {
        sDate.x[0] = gui_date_x[0];
        sDate.x[1] = gui_date_x[1];
        sDate.x[2] = gui_date_x[2];
        sDate.digitX[0] = gui_date_year_x_jp;
        sDate.digitX[1] = gui_date_month_x_jp;
        sDate.digitX[2] = gui_date_day_x_jp;
        sDate.labelX[0] = gui_date_label_x[0];
        sDate.labelX[1] = gui_date_label_x[1];
        sDate.labelX[2] = gui_date_label_x[2];
        sDate.order[0] = 0;
        sDate.order[1] = 1;
        sDate.order[2] = 2;
    }
    else if (FW_CONFIG_OPTION.language == 1)
    {
        sDate.x[0] = gui_date_x[3];
        sDate.x[1] = gui_date_x[4];
        sDate.x[2] = gui_date_x[5];
        sDate.digitX[0] = gui_date_year_x;
        sDate.digitX[1] = gui_date_two_x_b;
        sDate.digitX[2] = gui_date_two_x_a;
        sDate.labelX[0] = gui_date_label_x[3];
        sDate.labelX[1] = gui_date_label_x[4];
        sDate.labelX[2] = gui_date_label_x[5];
        sDate.order[0] = 1;
        sDate.order[1] = 2;
        sDate.order[2] = 0;
    }
    else
    {
        sDate.x[0] = gui_date_x[3];
        sDate.x[1] = gui_date_x[5];
        sDate.x[2] = gui_date_x[4];
        sDate.digitX[0] = gui_date_year_x;
        sDate.digitX[1] = gui_date_two_x_a;
        sDate.digitX[2] = gui_date_two_x_b;
        sDate.labelX[0] = gui_date_label_x[3];
        sDate.labelX[1] = gui_date_label_x[5];
        sDate.labelX[2] = gui_date_label_x[4];
        sDate.order[0] = 2;
        sDate.order[1] = 1;
        sDate.order[2] = 0;
    }
    sDate.field = sDate.order[0];
    for (i = 0; i < 6; i++)
    {
        sDate.arrow[i] = 2;
    }
    slide_init(&sDate.slide);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG0, 0, 16);
    touch_reset(&sDate.touch);
    input_set_repeat_mask(PAD_KEY_UP | PAD_KEY_DOWN);
    list = label_get_sub_list();
    label_add_text(list, &sDate.label[0], &gui_date_texts, 30);
    label_add_text(list, &sDate.label[1], &gui_date_texts, 29);
    label_add_text(list, &sDate.label[2], &gui_date_texts, 28);
    rect_table_get(&gui_date_rects, 4)->x.v = (s16)sDate.x[0];
    rect_table_get(&gui_date_rects, 5)->x.v = (s16)sDate.x[0];
    rect_table_get(&gui_date_rects, 8)->x.v = (s16)sDate.x[0];
    rect_table_get(&gui_date_rects, 2)->x.v = (s16)sDate.x[1];
    rect_table_get(&gui_date_rects, 3)->x.v = (s16)sDate.x[1];
    rect_table_get(&gui_date_rects, 7)->x.v = (s16)sDate.x[1];
    rect_table_get(&gui_date_rects, 1)->x.v = (s16)sDate.x[2];
    rect_table_get(&gui_date_rects, 0)->x.v = (s16)sDate.x[2];
    rect_table_get(&gui_date_rects, 6)->x.v = (s16)sDate.x[2];
    if (boot_info_get()->needsSetup)
    {
        guide_go_to_step(6);
        bar_show_ok();
        bar_show_back();
        bar_set_button_text(31, 0);
        bar_set_button_text(38, 1);
    }
    else
    {
        bar_set_button_text(31, 0);
        bar_set_button_text(39, 1);
    }
}

/*---------------------------------------------------------------------------*
  Name:         date_wait_message

  Description:  leaves once the message is closed.

  Original:     0x0235EBAC
 *---------------------------------------------------------------------------*/
int date_wait_message(void)
{
    if (popup_is_open())
    {
        return 0;
    }
    return date_next_screen_saved();
}

/*---------------------------------------------------------------------------*
  Name:         date_input

  Description:  input: date setting, A stores the new RTC offset.

  Original:     0x0235EBC8
 *---------------------------------------------------------------------------*/
int date_input(FWTouch *touch)
{
    int     next = 0;
    u16     yearKeys = 0;
    u16     monthKeys = 0;
    u16     dayKeys = 0;
    u16     days = date_days_in_month(sDate.date.year, (int)sDate.date.month, 0);
    int     prevField = sDate.field;

    switch (prevField)
    {
    case 0:
        yearKeys = 0xFFFF;
        break;
    case 1:
        monthKeys = 0xFFFF;
        break;
    case 2:
        dayKeys = 0xFFFF;
        break;
    }
    if (arrow_pushed(touch, 4, (u16)(yearKeys & PAD_KEY_UP)))
    {
        if (sDate.date.year == 2099)
        {
            sDate.date.year = 2000;
        }
        else
        {
            sDate.date.year++;
        }
        sDate.field = 0;
        snd_play_se(47);
    }
    else if (arrow_pushed(touch, 5, (u16)(yearKeys & PAD_KEY_DOWN)))
    {
        if (sDate.date.year == 2000)
        {
            sDate.date.year = 2099;
        }
        else
        {
            sDate.date.year--;
        }
        sDate.field = 0;
        snd_play_se(48);
    }
    else if (arrow_pushed(touch, 2, (u16)(monthKeys & PAD_KEY_UP)))
    {
        if (sDate.date.month == 12)
        {
            sDate.date.month = 1;
        }
        else
        {
            sDate.date.month++;
        }
        sDate.field = 1;
        snd_play_se(47);
    }
    else if (arrow_pushed(touch, 3, (u16)(monthKeys & PAD_KEY_DOWN)))
    {
        if (sDate.date.month == 1)
        {
            sDate.date.month = 12;
        }
        else
        {
            sDate.date.month--;
        }
        sDate.field = 1;
        snd_play_se(48);
    }
    else if (arrow_pushed(touch, 1, (u16)(dayKeys & PAD_KEY_UP)))
    {
        if (sDate.date.day == days)
        {
            sDate.date.day = 1;
        }
        else
        {
            sDate.date.day++;
        }
        sDate.field = 2;
        snd_play_se(47);
    }
    else if (arrow_pushed(touch, 0, (u16)(dayKeys & PAD_KEY_DOWN)))
    {
        if (sDate.date.day == 1)
        {
            sDate.date.day = days;
        }
        else
        {
            sDate.date.day--;
        }
        sDate.field = 2;
        snd_play_se(48);
    }
    else if (touch_just_pressed(touch, 8))
    {
        sDate.field = 0;
    }
    else if (touch_just_pressed(touch, 7))
    {
        sDate.field = 1;
    }
    else if (touch_just_pressed(touch, 6))
    {
        sDate.field = 2;
    }
    else if (input_key_triggered(PAD_KEY_LEFT))
    {
        int     field = sDate.field;

        if (field == sDate.order[1])
        {
            sDate.field = sDate.order[0];
        }
        else if (field == sDate.order[2])
        {
            sDate.field = sDate.order[1];
        }
    }
    else if (input_key_triggered(PAD_KEY_RIGHT))
    {
        if (sDate.field == sDate.order[0])
        {
            sDate.field = sDate.order[1];
        }
        else if (sDate.field == sDate.order[1])
        {
            sDate.field = sDate.order[2];
        }
    }
    days = date_days_in_month(sDate.date.year, (int)sDate.date.month, 0);
    if (sDate.date.day > days)
    {
        sDate.date.day = (u8)days;
    }
    if (prevField != sDate.field)
    {
        snd_play_se(29);
    }
    sDate.arrow[0] = arrow_pltt(touch, 4, (u16)(yearKeys & PAD_KEY_UP));
    sDate.arrow[1] = arrow_pltt(touch, 5, (u16)(yearKeys & PAD_KEY_DOWN));
    sDate.arrow[2] = arrow_pltt(touch, 2, (u16)(monthKeys & PAD_KEY_UP));
    sDate.arrow[3] = arrow_pltt(touch, 3, (u16)(monthKeys & PAD_KEY_DOWN));
    sDate.arrow[4] = arrow_pltt(touch, 1, (u16)(dayKeys & PAD_KEY_UP));
    sDate.arrow[5] = arrow_pltt(touch, 0, (u16)(dayKeys & PAD_KEY_DOWN));
    if (bar_button_pushed(0))
    {
        RTCTime time;

        rtc_get_time(&time);
        time.second = 0;
        sDate.date.week = (RTCWeek)date_day_of_week((int)sDate.date.year, (int)sDate.date.month, (int)sDate.date.day);
        sDate.date.year -= 2000;
        FW_CONFIG->ncd.option.rtcOffset = rtc_offset_for(&sDate.date, &time);
        FW_BOOT_SETTINGS_BAD = 0;
        settings_write(FW_CONFIG);
        if (boot_info_get()->needsSetup)
        {
            guide_complete_step(7);
        }
        popup_open(81, 0);
        sDate.date.year += 2000;
        sDate.rsv18 = 0;
        sDate.phase = 1;
        snd_play_se(27);
        bar_hide_ok();
        bar_hide_back();
    }
    else if (bar_button_pushed(1))
    {
        if (boot_info_get()->needsSetup)
        {
            guide_complete_step(5);
        }
        sDate.rsv18 = 0;
        next = date_next_screen_cancel();
        snd_play_se(32);
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         date_draw

  Description:  draws the date, arrows and labels.

  Original:     0x0235EF60
 *---------------------------------------------------------------------------*/
void date_draw(void)
{
    int     y = sDate.slide.y >> FX32_SHIFT;
    u32     month[2];
    u32     day[2];
    u32     year[4];
    int     color;
    int     i;

    year[0] = sDate.date.year / 1000 % 10;
    year[1] = sDate.date.year / 100 % 10;
    year[2] = sDate.date.year / 10 % 10;
    year[3] = sDate.date.year % 10;
    month[0] = sDate.date.month / 10;
    month[1] = sDate.date.month % 10;
    day[0] = sDate.date.day / 10;
    day[1] = sDate.date.day % 10;
    color = sDate.field == 0 ? 15 : 2;
    for (i = 0; i < 4; i++)
    {
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_date_cell_tbl, gui_date_digit[year[i]],
                           sDate.digitX[0][i], y, color, 1);
    }
    (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_date_cell_tbl, 8, sDate.x[0], y, color, 1);
    color = sDate.field == 1 ? 15 : 2;
    for (i = 0; i < 2; i++)
    {
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_date_cell_tbl, gui_date_digit[month[i]],
                           sDate.digitX[1][i], y, color, 1);
    }
    (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_date_cell_tbl, 7, sDate.x[1], y, color, 1);
    color = sDate.field == 2 ? 15 : 2;
    for (i = 0; i < 2; i++)
    {
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_date_cell_tbl, gui_date_digit[day[i]],
                           sDate.digitX[2][i], y, color, 1);
    }
    (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_date_cell_tbl, 6, sDate.x[2], y, color, 1);
    if (sDate.arrows)
    {
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_date_cell_tbl, 4, sDate.x[0], y + sDate.slide.x,
                           sDate.arrow[0], 1);
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_date_cell_tbl, 5, sDate.x[0], y - sDate.slide.x,
                           sDate.arrow[1], 1);
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_date_cell_tbl, 2, sDate.x[1], y + sDate.slide.x,
                           sDate.arrow[2], 1);
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_date_cell_tbl, 3, sDate.x[1], y - sDate.slide.x,
                           sDate.arrow[3], 1);
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_date_cell_tbl, 1, sDate.x[2], y + sDate.slide.x,
                           sDate.arrow[4], 1);
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_date_cell_tbl, 0, sDate.x[2], y - sDate.slide.x,
                           sDate.arrow[5], 1);
    }
    label_draw(&sDate.label[0], sDate.labelX[0], y, 1, 1);
    label_draw(&sDate.label[1], sDate.labelX[1], y, 1, 1);
    label_draw(&sDate.label[2], sDate.labelX[2], y, 1, 1);
}

/*---------------------------------------------------------------------------*
  Name:         date_next_screen_cancel

  Description:  next screen when leaving without saving.

  Original:     0x0235F218
 *---------------------------------------------------------------------------*/
int date_next_screen_cancel(void)
{
    return boot_info_get()->needsSetup ? 5 : 1;
}

/*---------------------------------------------------------------------------*
  Name:         date_next_screen_saved

  Description:  next screen once the date is saved.

  Original:     0x0235F238
 *---------------------------------------------------------------------------*/
int date_next_screen_saved(void)
{
    return boot_info_get()->needsSetup ? 10 : 1;
}
