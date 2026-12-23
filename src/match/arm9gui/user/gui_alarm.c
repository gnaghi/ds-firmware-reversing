/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_alarm.c

  Screen 9: alarm time. Hours / minutes with arrows (pad or touch), the
  alarm on / off switch and the alarm test run by the alarm mode of the
  ARM9 boot (FWModeWork, boot_mode.c); A saves the alarm to the NVRAM.

  Original functions: 0x0235D84C .. 0x0235E177 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_alarm.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

typedef struct AlarmWork
{
    int         counter;                /* +0x00 */
    int         phase;                  /* +0x04: 0 input, 1 leaving */
    int         field;                  /* +0x08: 0 hour, 1 minute */
    GUISlide    slide;                  /* +0x0C */
    int         step;                   /* +0x14 */
    int         arrow[4];               /* +0x18: touch state of the arrows */
    int         titleY;                 /* +0x28 */
    int         titleMode;              /* +0x2C: 0 shown, 1 hidden */
    NVRAMConfigAlarm alarm;             /* +0x30 */
    FWModeWork  modeWork;               /* +0x38: sub-mode work of the alarm test (boot_mode.c) */
    FWTouch     touch;                  /* +0xA0 */
    int         arrows;                 /* +0xAC: arrows shown */
    FWLabel     label[3];               /* +0xB0 */
}
AlarmWork;


/* alarm mode (ARM9 boot, boot_mode.c) */

extern const s16 gui_alarm_min_x[2];    /* 0x02373340 */
extern const s16 gui_alarm_hour_x[2];   /* 0x02373344 */
extern const int gui_alarm_digit[10];   /* 0x02373348: cell of each digit */

/* GUI data (Part 5) */
extern FWCellData gui_obj_cells;        /* 0x023C0ED8 */
extern FWRectTable gui_alarm_rects;     /* 0x023A4780 */
extern FWCellTbl gui_alarm_cell_tbl;    /* 0x023A4B1C */
extern FWCellTbl gui_alarm_on_tbl;      /* 0x023A4DEC */
extern FWTextTable gui_alarm_texts;     /* 0x023A577C */
extern FWTextTable gui_alarm_mode_texts; /* 0x023A5924 */

int             screen9_alarm_leave(void);
int             screen9_alarm_run(void);
int             screen9_alarm_enter(void);
void            screen9_alarm_init(void);
int             alarm_message_closed(void);
int             alarm_input(FWTouch *touch);
void            alarm_draw_screen(void);
void            alarm_slide_title(void);
void            alarm_test_end(void);
void            alarm_save(NVRAMConfigAlarm *alarm);
void            alarm_lid_opened(void);

static AlarmWork sAlarm;                /* 0x0237569C */

/*---------------------------------------------------------------------------*
  Name:         screen9_alarm_leave

  Description:  screen 9 (alarm setting): leave animation, TRUE when done.

  Original:     0x0235D84C
 *---------------------------------------------------------------------------*/
int screen9_alarm_leave(void)
{
    BOOL    done = slide_leave(&sAlarm.slide, &sAlarm.counter);

    alarm_slide_title();
    alarm_draw_screen();
    if (done)
    {
        gui_set_bar_drawn(1);
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen9_alarm_run

  Description:  screen 9 (alarm setting): main step, returns the next screen
                (0: stay).

  Original:     0x0235D87C
 *---------------------------------------------------------------------------*/
int screen9_alarm_run(void)
{
    int     next = 0;

    touch_update(&sAlarm.touch, &gui_alarm_rects);
    rtc_get_time(&sAlarm.modeWork.time);
    switch (sAlarm.modeWork.state)
    {
    case 0:
        switch (sAlarm.phase)
        {
        case 0:
            next = alarm_input(&sAlarm.touch);
            break;
        case 1:
            next = alarm_message_closed();
            break;
        }
        break;
    case 1:
        if (mode_ask_confirm(&sAlarm.touch, &sAlarm.modeWork))
        {
            alarm_test_end();
        }
        break;
    case 2:
        alarm_ask_on_off(&sAlarm.touch, &sAlarm.modeWork);
        break;
    case 3:
        alarm_fade_in_planes(&sAlarm.modeWork);
        break;
    case 4:
        alarm_fade_in_message(&sAlarm.modeWork);
        break;
    case 5:
        alarm_waiting(&sAlarm.modeWork);
        break;
    case 6:
        alarm_ringing(&sAlarm.modeWork);
        break;
    case 7:
        alarm_fade_to_message(&sAlarm.modeWork);
        break;
    case 9:
        mode_fade_out(&sAlarm.modeWork);
        break;
    case 8:
        if (alarm_ring_input(&sAlarm.touch, &sAlarm.modeWork))
        {
            alarm_test_end();
        }
        break;
    }
    if (next)
    {
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG0, 16, 0);
        bar_disable();
        sAlarm.titleMode = 1;
    }
    alarm_update_elapsed(&sAlarm.modeWork);
    alarm_slide_title();
    alarm_draw_screen();
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         screen9_alarm_enter

  Description:  screen 9 (alarm setting): enter animation, TRUE when done.

  Original:     0x0235D980
 *---------------------------------------------------------------------------*/
int screen9_alarm_enter(void)
{
    BOOL    done = FALSE;

    switch (sAlarm.step)
    {
    case 0:
        if (slide_enter(&sAlarm.slide, &sAlarm.counter))
        {
            sAlarm.counter = 0;
            sAlarm.arrows = 1;
            sAlarm.step = 1;
        }
        break;
    case 1:
        if (slide_arrows_in(&sAlarm.slide))
        {
            bar_enable();
            done = TRUE;
        }
        break;
    }
    alarm_slide_title();
    alarm_draw_screen();
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen9_alarm_init

  Description:  screen 9 (alarm setting): init callback.

  Original:     0x0235D9D8
 *---------------------------------------------------------------------------*/
void screen9_alarm_init(void)
{
    FWLabelList *list;

    MI_CpuClearFast(&sAlarm, sizeof(sAlarm));
    sAlarm.alarm = FW_CONFIG->ncd.alarm;
    mode_init(&sAlarm.modeWork, 17, 2);
    sAlarm.arrow[0] = 2;
    sAlarm.arrow[1] = 2;
    sAlarm.arrow[2] = 2;
    sAlarm.arrow[3] = 2;
    slide_init(&sAlarm.slide);
    sAlarm.titleY = -48;
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x4000,
                      GX_BG_CHARBASE_0x10000, GX_BG_EXTPLTT_01);
    G2S_SetBG1Offset(0, 0);
    G2S_SetBG1Priority(0);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG0, 0, 16);
    list = label_get_sub_list();
    label_add_text(list, &sAlarm.modeWork.label, &gui_alarm_mode_texts, 97);
    label_add_text(list, &sAlarm.label[0], &gui_alarm_texts, 20);
    label_add_text(list, &sAlarm.label[1], &gui_alarm_texts, 21);
    label_add_text(list, &sAlarm.label[2], &gui_alarm_texts, 19);
    gui_set_bar_drawn(0);
    touch_reset(&sAlarm.touch);
    input_set_repeat_mask(PAD_KEY_UP | PAD_KEY_DOWN);
    power_set_lid_callback(alarm_lid_opened);
    bar_set_button_text(31, 0);
    bar_set_button_text(39, 1);
}

/*---------------------------------------------------------------------------*
  Name:         alarm_message_closed

  Description:  1 when popup_is_open() reports FALSE, 0 otherwise.
                Written as a switch with the default block first: CW lays the
                blocks out in source order, whereas `x ? 0 : 1` is canonicalised
                into `!x` (blocks swapped).

  Original:     0x0235DB0C
 *---------------------------------------------------------------------------*/
int alarm_message_closed(void)
{
    switch (popup_is_open())
    {
    default:
        return 0;
    case FALSE:
        return 1;
    }
}

/*---------------------------------------------------------------------------*
  Name:         alarm_input

  Description:  input: alarm test requests of the bar, time setting.

  Original:     0x0235DB24
 *---------------------------------------------------------------------------*/
int alarm_input(FWTouch *touch)
{
    int     next = 0;
    u16     hourKeys = 0;
    u16     minKeys = 0;
    int     prevField = sAlarm.field;

    if (sAlarm.modeWork.next == 2)
    {
        sAlarm.modeWork.next = 0;
        sAlarm.modeWork.state = 2;
        popup_open(58, 1);
    }
    else if (sAlarm.modeWork.next == 3)
    {
        bar_show();
        sAlarm.titleMode = 1;
        alarm_view_show(TRUE);
        sAlarm.modeWork.next = 0;
        sAlarm.modeWork.state = 3;
    }
    else if (sAlarm.modeWork.next == 4)
    {
        bar_show();
        sAlarm.titleMode = 1;
        sAlarm.modeWork.next = 0;
        sAlarm.modeWork.state = 4;
    }
    else if (sAlarm.modeWork.next == 9)
    {
        sAlarm.modeWork.next = 0;
        sAlarm.modeWork.state = 9;
    }
    else if (sAlarm.modeWork.next == 6)
    {
        bar_show();
        sAlarm.titleMode = 1;
        sAlarm.modeWork.next = 0;
        sAlarm.modeWork.state = 6;
    }
    else if ((sAlarm.modeWork.next == 1 || touch_clicked(&sAlarm.touch, 6) || input_key_triggered(PAD_BUTTON_X)) &&
             sAlarm.titleMode == 0 && sAlarm.titleY == 0)
    {
        alarm_save(&sAlarm.alarm);
        sAlarm.titleMode = 1;
        sAlarm.modeWork.flags.quit = 0;
        sAlarm.modeWork.next = 0;
        sAlarm.modeWork.state = 1;
        alarm_show_message(&sAlarm.modeWork);
        bar_set_button_text(37, 0);
        bar_set_button_text(41, 1);
        snd_play_se(38);
    }
    switch (sAlarm.field)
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
        if (sAlarm.alarm.hour == 23)
        {
            sAlarm.alarm.hour = 0;
        }
        else
        {
            sAlarm.alarm.hour++;
        }
        sAlarm.field = 0;
        snd_play_se(47);
    }
    else if (arrow_pushed(touch, 3, (u16)(hourKeys & PAD_KEY_DOWN)))
    {
        if (sAlarm.alarm.hour == 0)
        {
            sAlarm.alarm.hour = 23;
        }
        else
        {
            sAlarm.alarm.hour--;
        }
        sAlarm.field = 0;
        snd_play_se(48);
    }
    else if (arrow_pushed(touch, 0, (u16)(minKeys & PAD_KEY_UP)))
    {
        if (sAlarm.alarm.minute == 59)
        {
            sAlarm.alarm.minute = 0;
        }
        else
        {
            sAlarm.alarm.minute++;
        }
        sAlarm.field = 1;
        snd_play_se(47);
    }
    else if (arrow_pushed(touch, 1, (u16)(minKeys & PAD_KEY_DOWN)))
    {
        if (sAlarm.alarm.minute == 0)
        {
            sAlarm.alarm.minute = 59;
        }
        else
        {
            sAlarm.alarm.minute--;
        }
        sAlarm.field = 1;
        snd_play_se(48);
    }
    else if (touch_just_pressed(touch, 4) || input_key_triggered(PAD_KEY_LEFT))
    {
        sAlarm.field = 0;
    }
    else if (touch_just_pressed(touch, 5) || input_key_triggered(PAD_KEY_RIGHT))
    {
        sAlarm.field = 1;
    }
    if (prevField != sAlarm.field)
    {
        snd_play_se(29);
    }
    sAlarm.arrow[0] = arrow_pltt(touch, 2, (u16)(hourKeys & PAD_KEY_UP));
    sAlarm.arrow[1] = arrow_pltt(touch, 3, (u16)(hourKeys & PAD_KEY_DOWN));
    sAlarm.arrow[2] = arrow_pltt(touch, 0, (u16)(minKeys & PAD_KEY_UP));
    sAlarm.arrow[3] = arrow_pltt(touch, 1, (u16)(minKeys & PAD_KEY_DOWN));
    if (sAlarm.modeWork.state == 0)
    {
        if (bar_button_pushed(0))
        {
            alarm_save(&sAlarm.alarm);
            popup_open(75, 0);
            sAlarm.phase = 1;
            sAlarm.titleMode = 1;
            snd_play_se(27);
            bar_hide_ok();
            bar_hide_back();
        }
        else if (bar_button_pushed(1))
        {
            snd_play_se(32);
            next = 1;
        }
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         alarm_draw_screen

  Description:  draws the alarm time, arrows and labels.

  Original:     0x0235DE00
 *---------------------------------------------------------------------------*/
void alarm_draw_screen(void)
{
    FWOamMgr *mgr = obj_get_sub_mgr();
    int     y = sAlarm.slide.y >> FX32_SHIFT;
    int     touch = touch_button_frame(&sAlarm.touch, 6);
    int     hour[2];
    int     minute[2];
    int     color;
    int     i;

    label_draw(&sAlarm.label[2], 0, sAlarm.titleY, 0, 0);
    (void)obj_draw_cell_pltt(mgr, &gui_obj_cells, &gui_alarm_cell_tbl, 19, 0, sAlarm.titleY, touch);
    bar_draw();
    popup_draw();
    hour[0] = sAlarm.alarm.hour / 10;
    hour[1] = sAlarm.alarm.hour % 10;
    minute[0] = sAlarm.alarm.minute / 10;
    minute[1] = sAlarm.alarm.minute % 10;
    if (sAlarm.modeWork.flags.messageShown)
    {
        label_draw(&sAlarm.modeWork.label, 0, 0, 0, 1);
        (void)obj_draw_cell_origin(mgr, &gui_obj_cells, &gui_alarm_on_tbl, 0);
    }
    color = sAlarm.field == 0 ? 15 : 2;
    for (i = 0; i < 2; i++)
    {
        (void)obj_draw_cell_all(obj_get_sub_mgr(), &gui_obj_cells, &gui_alarm_cell_tbl, gui_alarm_digit[hour[i]],
                           gui_alarm_hour_x[i], y, color, 1, 3);
    }
    (void)obj_draw_cell_all(obj_get_sub_mgr(), &gui_obj_cells, &gui_alarm_cell_tbl, 15, 0, y, color, 1, 3);
    color = sAlarm.field == 1 ? 15 : 2;
    for (i = 0; i < 2; i++)
    {
        (void)obj_draw_cell_all(obj_get_sub_mgr(), &gui_obj_cells, &gui_alarm_cell_tbl, gui_alarm_digit[minute[i]],
                           gui_alarm_min_x[i], y, color, 1, 3);
    }
    (void)obj_draw_cell_all(obj_get_sub_mgr(), &gui_obj_cells, &gui_alarm_cell_tbl, 16, 0, y, color, 1, 3);
    if (sAlarm.arrows)
    {
        (void)obj_draw_cell_all(obj_get_sub_mgr(), &gui_obj_cells, &gui_alarm_cell_tbl, 13, 0, y + sAlarm.slide.x,
                           sAlarm.arrow[0], 1, 3);
        (void)obj_draw_cell_all(obj_get_sub_mgr(), &gui_obj_cells, &gui_alarm_cell_tbl, 14, 0, y - sAlarm.slide.x,
                           sAlarm.arrow[1], 1, 3);
        (void)obj_draw_cell_all(obj_get_sub_mgr(), &gui_obj_cells, &gui_alarm_cell_tbl, 11, 0, y + sAlarm.slide.x,
                           sAlarm.arrow[2], 1, 3);
        (void)obj_draw_cell_all(obj_get_sub_mgr(), &gui_obj_cells, &gui_alarm_cell_tbl, 12, 0, y - sAlarm.slide.x,
                           sAlarm.arrow[3], 1, 3);
    }
    (void)obj_draw_cell_mode_prio(obj_get_sub_mgr(), &gui_obj_cells, &gui_alarm_cell_tbl, 17, 0, y, 1, 3);
    (void)obj_draw_cell_mode_prio(obj_get_sub_mgr(), &gui_obj_cells, &gui_alarm_cell_tbl, 18, 0, y, 1, 3);
    (void)obj_draw_cell_mode_prio(obj_get_sub_mgr(), &gui_obj_cells, &gui_alarm_cell_tbl, 0, 0, y, 1, 3);
    label_draw(&sAlarm.label[0], 0, y, 3, 1);
    label_draw(&sAlarm.label[1], 0, y, 3, 1);
}

/*---------------------------------------------------------------------------*
  Name:         alarm_slide_title

  Description:  slides the title in / out.

  Original:     0x0235E0B4
 *---------------------------------------------------------------------------*/
void alarm_slide_title(void)
{
    switch (sAlarm.titleMode)
    {
    case 0:
        if (sAlarm.titleY < 0)
        {
            sAlarm.titleY += 2;
        }
        break;
    case 1:
        if (sAlarm.titleY > -48)
        {
            sAlarm.titleY -= 2;
        }
        break;
    }
}

/*---------------------------------------------------------------------------*
  Name:         alarm_test_end

  Description:  end of the alarm test.

  Original:     0x0235E0E4
 *---------------------------------------------------------------------------*/
void alarm_test_end(void)
{
    bar_set_button_text(31, 0);
    bar_set_button_text(39, 1);
    sAlarm.titleMode = 0;
}

/*---------------------------------------------------------------------------*
  Name:         alarm_save

  Description:  saves the alarm to the NVRAM settings.

  Original:     0x0235E108
 *---------------------------------------------------------------------------*/
void alarm_save(NVRAMConfigAlarm *alarm)
{
    FW_BOOT_SETTINGS_BAD = 0;
    SVC_CpuCopy(alarm, &FW_CONFIG->ncd.alarm, sizeof(NVRAMConfigAlarm), 16);
    settings_write(FW_CONFIG);
}

/*---------------------------------------------------------------------------*
  Name:         alarm_lid_opened

  Description:  callback of the power button (power_set_lid_callback).

  Original:     0x0235E134
 *---------------------------------------------------------------------------*/
void alarm_lid_opened(void)
{
    sAlarm.modeWork.idleFrames = 0;
    if (boot_info_get()->lidBacklight)
    {
        if (!boot_info_get()->backlightOn)
        {
            backlight_on();
        }
        boot_info_get()->backlightOn = 1;
    }
}
