/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_time.c

  Screen 10: time. Hours / minutes with arrows (pad or touch); A stores
  the offset between the RTC and the new time in the NVRAM settings.

  Original functions: 0x0235E178 .. 0x0235E7C3 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_time.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

typedef struct TimeWork
{
    int         counter;                /* +0x00 */
    RTCTime     time;                   /* +0x04 */
    int         phase;                  /* +0x10: 0 input, 1 leaving */
    GUISlide    slide;                  /* +0x14 */
    int         step;                   /* +0x1C */
    FWTouch     touch;                  /* +0x20 */
    int         field;                  /* +0x2C: 0 hour, 1 minute */
    int         arrow[4];               /* +0x30: touch state of the arrows */
    int         arrows;                 /* +0x40: arrows shown */
    FWLabel     label[2];               /* +0x44 */
}
TimeWork;


extern const s16 gui_time_hour_x[2];    /* 0x02373370 */
extern const s16 gui_time_min_x[2];     /* 0x02373374 */
extern const int gui_time_digit[10];    /* 0x02373378: cell of each digit */

/* GUI data (Part 5) */
extern FWCellData gui_obj_cells;        /* 0x023C0ED8 */
extern FWRectTable gui_time_rects;      /* 0x023A48E0 */
extern FWCellTbl gui_time_cell_tbl;     /* 0x023A4E84 */
extern FWTextTable gui_time_texts;      /* 0x023A5938 */

int             screen10_time_leave(void);
int             screen10_time_run(void);
int             screen10_time_enter(void);
void            screen10_time_init(void);
int             time_wait_message(void);
int             time_input(FWTouch *touch);
void            time_draw(void);
int             time_next_screen_cancel(void);
int             time_next_screen_saved(void);

static TimeWork sTime;                  /* 0x023757D0 */

/*---------------------------------------------------------------------------*
  Name:         screen10_time_leave

  Description:  screen 10 (time setting): leave animation, TRUE when done.

  Original:     0x0235E178
 *---------------------------------------------------------------------------*/
int screen10_time_leave(void)
{
    BOOL    done = slide_leave(&sTime.slide, &sTime.counter);

    time_draw();
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen10_time_run

  Description:  screen 10 (time setting): main step, returns the next screen
                (0: stay).

  Original:     0x0235E198
 *---------------------------------------------------------------------------*/
int screen10_time_run(void)
{
    int     next = 0;

    touch_update(&sTime.touch, &gui_time_rects);
    switch (sTime.phase)
    {
    case 0:
        next = time_input(&sTime.touch);
        break;
    case 1:
        next = time_wait_message();
        break;
    }
    time_draw();
    if (next)
    {
        bar_disable();
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         screen10_time_enter

  Description:  screen 10 (time setting): enter animation, TRUE when done.

  Original:     0x0235E1E4
 *---------------------------------------------------------------------------*/
int screen10_time_enter(void)
{
    BOOL    done = FALSE;

    switch (sTime.step)
    {
    case 0:
        if (slide_enter(&sTime.slide, &sTime.counter))
        {
            sTime.counter = 0;
            sTime.arrows = 1;
            sTime.step = 1;
        }
        break;
    case 1:
        if (slide_arrows_in(&sTime.slide))
        {
            bar_enable();
            done = TRUE;
        }
        break;
    }
    time_draw();
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen10_time_init

  Description:  screen 10 (time setting): init callback.

  Original:     0x0235E234
 *---------------------------------------------------------------------------*/
void screen10_time_init(void)
{
    FWLabelList *list;

    MI_CpuClearFast(&sTime, sizeof(sTime));
    rtc_get_time(&sTime.time);
    sTime.time.second = 0;
    sTime.arrow[0] = 2;
    sTime.arrow[1] = 2;
    sTime.arrow[2] = 2;
    sTime.arrow[3] = 2;
    slide_init(&sTime.slide);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG0, 0, 16);
    touch_reset(&sTime.touch);
    input_set_repeat_mask(PAD_KEY_UP | PAD_KEY_DOWN);
    list = label_get_sub_list();
    label_add_text(list, &sTime.label[0], &gui_time_texts, 98);
    label_add_text(list, &sTime.label[1], &gui_time_texts, 99);
    if (boot_info_get()->needsSetup)
    {
        bar_show_ok();
        bar_show_back();
        bar_set_button_text(31, 0);
        bar_set_button_text(38, 1);
        guide_go_to_step(7);
    }
    else
    {
        bar_set_button_text(31, 0);
        bar_set_button_text(39, 1);
    }
}

/*---------------------------------------------------------------------------*
  Name:         time_wait_message

  Description:  leaves once the message is closed.

  Original:     0x0235E31C
 *---------------------------------------------------------------------------*/
int time_wait_message(void)
{
    if (popup_is_open())
    {
        return 0;
    }
    return time_next_screen_saved();
}

/*---------------------------------------------------------------------------*
  Name:         time_input

  Description:  input: time setting, A stores the new RTC offset.

  Original:     0x0235E338
 *---------------------------------------------------------------------------*/
int time_input(FWTouch *touch)
{
    int     next = 0;
    u16     hourKeys = 0;
    u16     minKeys = 0;
    int     prevField = sTime.field;

    switch (prevField)
    {
    case 0:
        hourKeys = 0xFFFF;
        break;
    case 1:
        minKeys = 0xFFFF;
        break;
    }
    if (arrow_pushed(touch, 2, (u16)(hourKeys & PAD_KEY_UP)))
    {
        if (sTime.time.hour == 23)
        {
            sTime.time.hour = 0;
        }
        else
        {
            sTime.time.hour++;
        }
        sTime.field = 0;
        snd_play_se(47);
    }
    else if (arrow_pushed(touch, 3, (u16)(hourKeys & PAD_KEY_DOWN)))
    {
        if (sTime.time.hour == 0)
        {
            sTime.time.hour = 23;
        }
        else
        {
            sTime.time.hour--;
        }
        sTime.field = 0;
        snd_play_se(48);
    }
    else if (arrow_pushed(touch, 0, (u16)(minKeys & PAD_KEY_UP)))
    {
        if (sTime.time.minute == 59)
        {
            sTime.time.minute = 0;
        }
        else
        {
            sTime.time.minute++;
        }
        sTime.field = 1;
        snd_play_se(47);
    }
    else if (arrow_pushed(touch, 1, (u16)(minKeys & PAD_KEY_DOWN)))
    {
        if (sTime.time.minute == 0)
        {
            sTime.time.minute = 59;
        }
        else
        {
            sTime.time.minute--;
        }
        sTime.field = 1;
        snd_play_se(48);
    }
    else if (touch_just_pressed(touch, 4) || input_key_triggered(PAD_KEY_LEFT))
    {
        sTime.field = 0;
    }
    else if (touch_just_pressed(touch, 5) || input_key_triggered(PAD_KEY_RIGHT))
    {
        sTime.field = 1;
    }
    if (prevField != sTime.field)
    {
        snd_play_se(29);
    }
    sTime.arrow[0] = arrow_pltt(touch, 2, (u16)(hourKeys & PAD_KEY_UP));
    sTime.arrow[1] = arrow_pltt(touch, 3, (u16)(hourKeys & PAD_KEY_DOWN));
    sTime.arrow[2] = arrow_pltt(touch, 0, (u16)(minKeys & PAD_KEY_UP));
    sTime.arrow[3] = arrow_pltt(touch, 1, (u16)(minKeys & PAD_KEY_DOWN));
    if (bar_button_pushed(0))
    {
        RTCDate date;

        rtc_get_date(&date);
        sTime.time.second = 0;
        FW_CONFIG->ncd.option.rtcOffset = rtc_offset_for(&date, &sTime.time);
        FW_BOOT_SETTINGS_BAD = 0;
        settings_write(FW_CONFIG);
        if (boot_info_get()->needsSetup)
        {
            guide_complete_step(8);
        }
        popup_open(91, 0);
        sTime.phase = 1;
        snd_play_se(27);
        bar_hide_ok();
        bar_hide_back();
    }
    else if (bar_button_pushed(1))
    {
        if (boot_info_get()->needsSetup)
        {
            guide_complete_step(6);
        }
        next = time_next_screen_cancel();
        snd_play_se(32);
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         time_draw

  Description:  draws the time, arrows and labels.

  Original:     0x0235E57C
 *---------------------------------------------------------------------------*/
void time_draw(void)
{
    int     y;
    u32     hour[2];
    u32     minute[2];
    int     color;
    int     i;

    (void)obj_get_sub_mgr();
    y = sTime.slide.y >> FX32_SHIFT;
    hour[0] = sTime.time.hour / 10;
    hour[1] = sTime.time.hour % 10;
    minute[0] = sTime.time.minute / 10;
    minute[1] = sTime.time.minute % 10;
    color = sTime.field == 0 ? 15 : 2;
    for (i = 0; i < 2; i++)
    {
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_time_cell_tbl, gui_time_digit[hour[i]],
                           gui_time_hour_x[i], y, color, 1);
    }
    (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_time_cell_tbl, 17, 0, y, color, 1);
    color = sTime.field == 1 ? 15 : 2;
    for (i = 0; i < 2; i++)
    {
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_time_cell_tbl, gui_time_digit[minute[i]],
                           gui_time_min_x[i], y, color, 1);
    }
    (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_time_cell_tbl, 18, 0, y, color, 1);
    if (sTime.arrows)
    {
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_time_cell_tbl, 11, 0, y + sTime.slide.x,
                           sTime.arrow[0], 1);
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_time_cell_tbl, 12, 0, y - sTime.slide.x,
                           sTime.arrow[1], 1);
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_time_cell_tbl, 13, 0, y + sTime.slide.x,
                           sTime.arrow[2], 1);
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_time_cell_tbl, 14, 0, y - sTime.slide.x,
                           sTime.arrow[3], 1);
    }
    (void)obj_draw_cell_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_time_cell_tbl, 15, 0, y, 1);
    (void)obj_draw_cell_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_time_cell_tbl, 16, 0, y, 1);
    (void)obj_draw_cell_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_time_cell_tbl, 0, 0, y, 1);
    label_draw(&sTime.label[0], 0, y, 1, 1);
    label_draw(&sTime.label[1], 0, y, 1, 1);
}

/*---------------------------------------------------------------------------*
  Name:         time_next_screen_cancel

  Description:  next screen when leaving without saving.

  Original:     0x0235E784
 *---------------------------------------------------------------------------*/
int time_next_screen_cancel(void)
{
    return boot_info_get()->needsSetup ? 11 : 1;
}

/*---------------------------------------------------------------------------*
  Name:         time_next_screen_saved

  Description:  next screen once the time is saved.

  Original:     0x0235E7A4
 *---------------------------------------------------------------------------*/
int time_next_screen_saved(void)
{
    return boot_info_get()->needsSetup ? 12 : 1;
}
