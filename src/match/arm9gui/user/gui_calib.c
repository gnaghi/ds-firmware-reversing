/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_calib.c

  Screen 6: touch screen calibration. A target slides to 3 points; the two
  first raw samples give the calibration, the third one checks it. Then
  four buttons slide in to test the result; A saves it to the NVRAM, X
  restarts, B restores the saved calibration.

  Also the callbacks common to all screens (the bar is drawn by
  gui_pre_dispatch except on this screen, which draws it itself).

  Original functions: 0x0235B9F0 .. 0x0235C467 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_calib.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

typedef struct CalibRaw
{
    u16         x;
    u16         y;
}
CalibRaw;

typedef struct CalibBtn
{
    u16         x;
    u16         y;
}
CalibBtn;

/* title label sliding in from the top, with its "retry" touch area */
typedef struct CalibTitle
{
    int         mode;                   /* +0x00: 0 hidden, 1 shown */
    FWLabel     label;                  /* +0x04 */
    FWTouch     touch;                  /* +0x30 */
    s16         y;                      /* +0x3C */
}
CalibTitle;

typedef struct CalibWork
{
    s16         x;                      /* +0x00: target position */
    s16         y;                      /* +0x02 */
    s16         slide;                  /* +0x04: test buttons */
    u16         lastX;                  /* +0x06: previous raw sample */
    u16         lastY;                  /* +0x08 */
    CalibRaw    raw[2];                 /* +0x0A: the third sample overwrites +0x12..+0x15 */
    u16         pad12;
    int         state;                  /* +0x14 */
    int         samples;                /* +0x18 */
    int         touched;                /* +0x1C */
    int         counter;                /* +0x20: fade */
    int         count;                  /* +0x24: points done */
    CalibTitle  title;                  /* +0x28 */
    int         buttons;                /* +0x68: test buttons shown */
    int         pressed[4];             /* +0x6C */
    CalibBtn    btn[4];                 /* +0x7C */
    int         fade;                   /* +0x8C: 0 in, 1 done, 2 out */
    FWLabel     label[2];               /* +0x90 */
}
CalibWork;


extern const GUIPoint gui_calib_points[3];      /* 0x02373324: targets (dots) */
extern const s16 gui_calib_btn[8];              /* 0x02373330: test buttons */

/* GUI data (Part 5) */
extern FWCellData gui_obj_cells;        /* 0x023C0ED8 */
extern u8 gui_obj_pltt[];               /* 0x023BC320 */
extern u8 gui_obj_pltt_end[];
extern u8 gui_color_pltt[];             /* 0x023BC720 */
extern FWRectTable gui_calib_rects;     /* 0x023A4938 */
extern FWCellTbl gui_calib_cell_tbl;    /* 0x023A508C */
extern FWTextTable gui_calib_texts;     /* 0x023A5F30 */

int             screen6_touch_calib_leave(void);
int             screen6_touch_calib_run(void);
int             screen6_touch_calib_enter(void);
void            screen6_touch_calib_init(void);
void            calib_draw(void);
void            calib_state_retry(void);
int             calib_state_test(int *key);
void            calib_state_show_test(void);
int             calib_state_wait_message(void);
int             calib_state_next_point(void);
int             calib_state_sample(int *key);
void            calib_state_move_target(void);
BOOL            calib_sample_raw(CalibRaw *raw);
void            calib_slide_title(CalibTitle *title);
void            calib_start_cross_fade(void);
void            calib_cross_fade(void);
void            calib_apply_saved(void);
void            calib_save(void);
void            calib_reset(void);
void            gui_set_bar_drawn(int bar);
void            gui_pre_dispatch(void);
void            gui_screen_common_leave(void);
void            gui_screen_common_run(void);
void            gui_screen_common_enter(void);
void            gui_screen_common_init(void);

static CalibWork sCalib;                /* 0x02373E64 */
static int      sBar;                   /* 0x02373F4C: bar drawn by gui_pre_dispatch */

/*---------------------------------------------------------------------------*
  Name:         screen6_touch_calib_leave

  Description:  screen 6 (touch screen calibration): leave animation, TRUE
                when done.

  Original:     0x0235B9F0
 *---------------------------------------------------------------------------*/
int screen6_touch_calib_leave(void)
{
    BOOL    done = FALSE;

    if (sCalib.counter < 15)
    {
        int     alpha;

        sCalib.counter++;
        alpha = sCalib.counter * 16 / 15;
        G2S_ChangeBlendAlpha(16 - alpha, alpha);
    }
    if (sCalib.slide > 0)
    {
        sCalib.slide -= 8;
    }
    else if (sCalib.y < 208)
    {
        sCalib.y += 8;
    }
    else if (sCalib.y > 208)
    {
        sCalib.y -= 8;
    }
    else if (sCalib.x < -16)
    {
        sCalib.x += 8;
    }
    else if (sCalib.x > -16)
    {
        sCalib.x -= 8;
    }
    else
    {
        gui_set_bar_drawn(1);
        input_enable_touch();
        bar_enable();
        done = TRUE;
    }
    calib_slide_title(&sCalib.title);
    calib_draw();
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen6_touch_calib_run

  Description:  screen 6 (touch screen calibration): main step, returns the
                next screen (0: stay).

  Original:     0x0235BA88
 *---------------------------------------------------------------------------*/
int screen6_touch_calib_run(void)
{
    int     next = 0;
    int     rect = -1;
    int     key;
    int     i;

    calib_cross_fade();
    touch_update(&sCalib.title.touch, &gui_calib_rects);
    if (bar_button_pushed(0))
    {
        key = 0;
    }
    else if (bar_button_pushed(1) || input_key_triggered(PAD_BUTTON_B))
    {
        key = 1;
    }
    else if (sCalib.title.mode == 1 && sCalib.title.y == 0 &&
             (touch_clicked(&sCalib.title.touch, 0) || input_key_triggered(PAD_BUTTON_X)))
    {
        key = 2;
    }
    else
    {
        key = -1;
    }
    for (i = 0; i < 4; i++)
    {
        sCalib.pressed[i] = 0;
    }
    if (input_is_touching())
    {
        rect = rect_table_hit_test(&gui_calib_rects, input_get_touch_x(), input_get_touch_y());
    }
    if (rect == 1)
    {
        sCalib.pressed[0] = 1;
    }
    else if (rect == 2)
    {
        sCalib.pressed[1] = 1;
    }
    else if (rect == 4)
    {
        sCalib.pressed[2] = 1;
    }
    else if (rect == 3)
    {
        sCalib.pressed[3] = 1;
    }
    sCalib.btn[0].x = (u16)(gui_calib_btn[0] + sCalib.slide);
    sCalib.btn[0].y = (u16)gui_calib_btn[1];
    sCalib.btn[1].x = (u16)gui_calib_btn[2];
    sCalib.btn[1].y = (u16)(gui_calib_btn[3] + sCalib.slide);
    sCalib.btn[2].x = (u16)(gui_calib_btn[4] - sCalib.slide);
    sCalib.btn[2].y = (u16)gui_calib_btn[5];
    sCalib.btn[3].x = (u16)gui_calib_btn[6];
    sCalib.btn[3].y = (u16)(gui_calib_btn[7] - sCalib.slide);
    switch (sCalib.state)
    {
    case 0:
        calib_state_move_target();
        break;
    case 1:
        next = calib_state_sample(&key);
        break;
    case 2:
        next = calib_state_next_point();
        break;
    case 3:
        calib_state_show_test();
        break;
    case 4:
        next = calib_state_test(&key);
        break;
    case 5:
        calib_state_retry();
        break;
    case 6:
        next = calib_state_wait_message();
        break;
    }
    calib_slide_title(&sCalib.title);
    calib_draw();
    if (next)
    {
        sCalib.counter = 0;
        if (boot_info_get()->needsSetup)
        {
            guide_go_to_step(2);
        }
        bar_disable();
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         screen6_touch_calib_enter

  Description:  screen 6 (touch screen calibration): enter animation, TRUE
                when done.

  Original:     0x0235BC48
 *---------------------------------------------------------------------------*/
int screen6_touch_calib_enter(void)
{
    calib_draw();
    return 1;
}

/*---------------------------------------------------------------------------*
  Name:         screen6_touch_calib_init

  Description:  screen 6 (touch screen calibration): init callback.

  Original:     0x0235BC58
 *---------------------------------------------------------------------------*/
void screen6_touch_calib_init(void)
{
    calib_reset();
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG0, 0, 16);
    gui_set_bar_drawn(0);
    bar_hide_ok();
    bar_hide_back();
    touch_reset(&sCalib.title.touch);
    sCalib.title.y = -48;
    sCalib.title.mode = 0;
    input_clear();
    input_disable_touch();
    bar_disable();
    label_add_text(label_get_sub_list(), &sCalib.title.label, &gui_calib_texts, 2);
    label_add_text(label_get_sub_list(), &sCalib.label[0], &gui_calib_texts, 0);
    label_add_text(label_get_sub_list(), &sCalib.label[1], &gui_calib_texts, 1);
}

/*---------------------------------------------------------------------------*
  Name:         calib_draw

  Original:     0x0235BD08
 *---------------------------------------------------------------------------*/
void calib_draw(void)
{
    int     touch;
    int     i;

    (void)obj_get_sub_mgr();
    touch = touch_button_frame(&sCalib.title.touch, 0);
    label_draw(&sCalib.title.label, 0, sCalib.title.y, 0, 0);
    (void)obj_draw_cell_pltt(obj_get_sub_mgr(), &gui_obj_cells, &gui_calib_cell_tbl, 1, 0, sCalib.title.y, touch);
    bar_draw();
    popup_draw();
    (void)obj_draw_cell(obj_get_sub_mgr(), &gui_obj_cells, &gui_calib_cell_tbl, 0, sCalib.x, sCalib.y);
    (void)obj_draw_cell(obj_get_sub_mgr(), &gui_obj_cells, &gui_calib_cell_tbl, 3, 0, sCalib.y);
    (void)obj_draw_cell(obj_get_sub_mgr(), &gui_obj_cells, &gui_calib_cell_tbl, 4, sCalib.x, 0);
    if (!boot_info_get()->settingsLost)
    {
        if (sCalib.buttons)
        {
            for (i = 0; i < 4; i++)
            {
                if (sCalib.pressed[i])
                {
                    (void)obj_draw_cell(obj_get_sub_mgr(), &gui_obj_cells, &gui_calib_cell_tbl, 6,
                                           sCalib.btn[i].x, sCalib.btn[i].y);
                }
                (void)obj_draw_cell(obj_get_sub_mgr(), &gui_obj_cells, &gui_calib_cell_tbl, 0,
                                       sCalib.btn[i].x, sCalib.btn[i].y);
            }
            label_draw(&sCalib.label[0], 0, 0, 0, 1);
            (void)obj_draw_cell_origin_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_calib_cell_tbl, 2, 1);
        }
        else
        {
            label_draw(&sCalib.label[1], 0, 0, 0, 1);
            (void)obj_draw_cell_origin_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_calib_cell_tbl, 5, 1);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         calib_state_retry

  Description:  state 5 (retry): hides the test buttons.

  Original:     0x0235BE70
 *---------------------------------------------------------------------------*/
void calib_state_retry(void)
{
    if (sCalib.slide > 0)
    {
        sCalib.slide -= 8;
    }
    else
    {
        calib_start_cross_fade();
        bar_hide_ok();
        sCalib.title.mode = 0;
        sCalib.state = 0;
    }
}

/*---------------------------------------------------------------------------*
  Name:         calib_state_test

  Description:  state 4: test; A saves, B cancels, X retries.

  Original:     0x0235BEA0
 *---------------------------------------------------------------------------*/
int calib_state_test(int *key)
{
    BOOL    cancel = FALSE;

    if (*key == 0)
    {
        snd_play_se(27);
        calib_save();
        popup_open(89, 0);
        sCalib.state = 6;
        bar_hide_ok();
        bar_hide_back();
        sCalib.title.mode = 0;
    }
    else if (*key == 1)
    {
        snd_play_se(32);
        calib_apply_saved();
        cancel = TRUE;
        bar_hide_ok();
        bar_hide_back();
        sCalib.title.mode = 0;
    }
    if (*key == 2)
    {
        snd_play_se(26);
        sCalib.count = 0;
        sCalib.state = 5;
        input_clear();
        input_disable_touch();
        bar_disable();
        bar_hide_ok();
        bar_hide_back();
        sCalib.title.mode = 0;
    }
    return cancel;
}

/*---------------------------------------------------------------------------*
  Name:         calib_state_show_test

  Description:  state 3: target out, test buttons in.

  Original:     0x0235BF34
 *---------------------------------------------------------------------------*/
void calib_state_show_test(void)
{
    if (sCalib.y < 208)
    {
        sCalib.y += 8;
    }
    else if (sCalib.y > 208)
    {
        sCalib.y -= 8;
    }
    else if (sCalib.x < -16)
    {
        sCalib.x += 8;
    }
    else if (sCalib.x > -16)
    {
        sCalib.x -= 8;
    }
    else if (sCalib.slide < 64)
    {
        sCalib.slide += 8;
    }
    else
    {
        bar_enable();
        bar_show_ok();
        bar_show_back();
        bar_set_button_text(31, 0);
        bar_set_button_text(39, 1);
        sCalib.title.mode = 1;
        sCalib.state = 4;
    }
}

/*---------------------------------------------------------------------------*
  Name:         calib_state_wait_message

  Description:  state 6: leaves once the message is closed.

  Original:     0x0235BFAC
 *---------------------------------------------------------------------------*/
int calib_state_wait_message(void)
{
    if (!popup_is_open())
    {
        return boot_info_get()->settingsLost ? 4 : 1;
    }
    return 0;
}

/*---------------------------------------------------------------------------*
  Name:         calib_state_next_point

  Description:  state 2: next point, or end of the sampling.

  Original:     0x0235BFD8
 *---------------------------------------------------------------------------*/
int calib_state_next_point(void)
{
    if (sCalib.count >= 3)
    {
        if (boot_info_get()->settingsLost)
        {
            calib_save();
            sCalib.state = 6;
        }
        else
        {
            calib_start_cross_fade();
            sCalib.state = 3;
        }
    }
    else
    {
        sCalib.state = 0;
    }
    return 0;
}

/*---------------------------------------------------------------------------*
  Name:         calib_state_sample

  Description:  state 1: samples the touched point.

  Original:     0x0235C01C
 *---------------------------------------------------------------------------*/
int calib_state_sample(int *key)
{
    BOOL    cancel = FALSE;

    if (sCalib.count < 2)
    {
        if (calib_sample_raw(&sCalib.raw[sCalib.count]))
        {
            snd_play_se(40);
            sCalib.state = 2;
            sCalib.count++;
        }
    }
    else if (sCalib.count == 2)
    {
        if (calib_sample_raw(&sCalib.raw[sCalib.count]))
        {
            if (input_get_touch_x() < gui_calib_points[2].x - 4 || input_get_touch_x() > gui_calib_points[2].x + 4 ||
                input_get_touch_y() < gui_calib_points[2].y - 4 || input_get_touch_y() > gui_calib_points[2].y + 4)
            {
                sCalib.count = 0;
                snd_play_se(40);
            }
            else
            {
                sCalib.count++;
                snd_play_se(26);
            }
            sCalib.state = 2;
        }
    }
    if (!boot_info_get()->settingsLost && *key == 1)
    {
        snd_play_se(32);
        calib_apply_saved();
        cancel = TRUE;
    }
    return cancel;
}

/*---------------------------------------------------------------------------*
  Name:         calib_state_move_target

  Description:  state 0: moves the target to the next point, waits for
                the pen up; computes the calibration before the check.

  Original:     0x0235C0E8
 *---------------------------------------------------------------------------*/
void calib_state_move_target(void)
{
    TPData  raw;
    TPCalibrateParam param;

    do
    {
        TP_RequestSamplingAsync();
    }
    while (TP_WaitRawResult(&raw));
    if (sCalib.y < gui_calib_points[sCalib.count].y)
    {
        sCalib.y += 8;
    }
    else if (sCalib.y > gui_calib_points[sCalib.count].y)
    {
        sCalib.y -= 8;
    }
    else if (sCalib.x < gui_calib_points[sCalib.count].x)
    {
        sCalib.x += 8;
    }
    else if (sCalib.x > gui_calib_points[sCalib.count].x)
    {
        sCalib.x -= 8;
    }
    else if (raw.touch == 0)
    {
        sCalib.touched = 0;
        sCalib.state = 1;
        if (sCalib.count == 2)
        {
            (void)TP_CalcCalibrateParam(&param, sCalib.raw[0].x, sCalib.raw[0].y,
                                        (u16)gui_calib_points[0].x, (u16)gui_calib_points[0].y,
                                        sCalib.raw[1].x, sCalib.raw[1].y,
                                        (u16)gui_calib_points[1].x, (u16)gui_calib_points[1].y);
            TP_SetCalibrateParam(&param);
            input_enable_touch();
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         calib_sample_raw

  Description:  averages a stable raw sample (5 samples within 50).

  Returns:      TRUE once raw is set

  Original:     0x0235C18C
 *---------------------------------------------------------------------------*/
BOOL calib_sample_raw(CalibRaw *raw)
{
    BOOL    done = FALSE;
    TPData  sample;

    do
    {
        TP_RequestSamplingAsync();
    }
    while (TP_WaitRawResult(&sample));
    if (sample.touch == 0 || sample.validity != 0)
    {
        sCalib.samples = 0;
    }
    else if (sCalib.samples == 0 || sCalib.lastX - sample.x < -50 || sCalib.lastX - sample.x > 50 ||
             sCalib.lastY - sample.y < -50 || sCalib.lastY - sample.y > 50)
    {
        sCalib.samples = 1;
        sCalib.lastX = sample.x;
        sCalib.lastY = sample.y;
    }
    else if (sCalib.samples == 4)
    {
        raw->x = (u16)((sCalib.lastX + sample.x) / 2);
        raw->y = (u16)((sCalib.lastY + sample.y) / 2);
        sCalib.samples = 0;
        done = TRUE;
    }
    else
    {
        sCalib.lastX = sample.x;
        sCalib.lastY = sample.y;
        sCalib.samples++;
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         calib_slide_title

  Description:  slides the title in / out.

  Original:     0x0235C238
 *---------------------------------------------------------------------------*/
void calib_slide_title(CalibTitle *title)
{
    switch (title->mode)
    {
    case 1:
        if (title->y < 0)
        {
            title->y += 2;
        }
        break;
    case 0:
        if (title->y > -48)
        {
            title->y -= 2;
        }
        break;
    }
}

/*---------------------------------------------------------------------------*
  Name:         calib_start_cross_fade

  Description:  starts the cross-fade of the help texts / test buttons.

  Original:     0x0235C264
 *---------------------------------------------------------------------------*/
void calib_start_cross_fade(void)
{
    sCalib.counter = 0;
    sCalib.fade = 2;
}

/*---------------------------------------------------------------------------*
  Name:         calib_cross_fade

  Description:  cross-fades the help texts / test buttons.

  Original:     0x0235C27C
 *---------------------------------------------------------------------------*/
void calib_cross_fade(void)
{
    if (sCalib.counter < 15)
    {
        int     alpha;

        sCalib.counter++;
        alpha = sCalib.counter * 16 / 15;
        if (sCalib.fade == 2)
        {
            alpha = 16 - alpha;
        }
        G2S_ChangeBlendAlpha(alpha, 16 - alpha);
    }
    else if (sCalib.fade == 2)
    {
        sCalib.counter = 0;
        sCalib.fade = 0;
        sCalib.buttons = !sCalib.buttons;
    }
    else if (sCalib.fade == 0)
    {
        sCalib.fade = 1;
    }
}

/*---------------------------------------------------------------------------*
  Name:         calib_apply_saved

  Description:  calibration of the NVRAM settings.

  Original:     0x0235C2E4
 *---------------------------------------------------------------------------*/
void calib_apply_saved(void)
{
    TPCalibrateParam param;
    NVRAMConfigTpCalibData *calib = &FW_CONFIG->ncd.tp;

    (void)TP_CalcCalibrateParam(&param, calib->raw_x1, calib->raw_y1, calib->dx1, calib->dy1,
                                calib->raw_x2, calib->raw_y2, calib->dx2, calib->dy2);
    TP_SetCalibrateParam(&param);
    input_enable_touch();
}

/*---------------------------------------------------------------------------*
  Name:         calib_save

  Description:  saves the new calibration to the NVRAM settings.

  Original:     0x0235C320
 *---------------------------------------------------------------------------*/
void calib_save(void)
{
    NVRAMConfigTpCalibData calib;

    calib.raw_x1 = sCalib.raw[0].x;
    calib.raw_y1 = sCalib.raw[0].y;
    calib.dx1 = (u8)gui_calib_points[0].x;
    calib.dy1 = (u8)gui_calib_points[0].y;
    calib.raw_x2 = sCalib.raw[1].x;
    calib.raw_y2 = sCalib.raw[1].y;
    calib.dx2 = (u8)gui_calib_points[1].x;
    calib.dy2 = (u8)gui_calib_points[1].y;
    FW_BOOT_SETTINGS_BAD = 0;
    SVC_CpuCopy(&calib, &FW_CONFIG->ncd.tp, sizeof(calib), 16);
    settings_write(FW_CONFIG);
}

/*---------------------------------------------------------------------------*
  Name:         calib_reset

  Description:  resets the calibration work.

  Original:     0x0235C380
 *---------------------------------------------------------------------------*/
void calib_reset(void)
{
    MI_CpuClearFast(&sCalib, sizeof(sCalib));
    sCalib.x = -16;
    sCalib.y = 208;
}

/*---------------------------------------------------------------------------*
  Name:         gui_set_bar_drawn

  Description:  sets whether gui_pre_dispatch draws the button bar.

  Original:     0x0235C3A8
 *---------------------------------------------------------------------------*/
void gui_set_bar_drawn(int bar)
{
    sBar = bar;
}

/*---------------------------------------------------------------------------*
  Name:         gui_pre_dispatch

  Description:  per frame, before the screen callback.

  Original:     0x0235C3B4
 *---------------------------------------------------------------------------*/
void gui_pre_dispatch(void)
{
    if (sBar)
    {
        bar_draw();
        popup_draw();
    }
    bar_update();
    popup_update();
}

/*---------------------------------------------------------------------------*
  Name:         gui_screen_common_leave .. gui_screen_common_enter

  Original:     0x0235C3DC, 0x0235C3E0, 0x0235C3E4
 *---------------------------------------------------------------------------*/
void gui_screen_common_leave(void)
{
}

void gui_screen_common_run(void)
{
}

void gui_screen_common_enter(void)
{
}

/*---------------------------------------------------------------------------*
  Name:         gui_screen_common_init

  Description:  common setup before the init callback of a screen.

  Original:     0x0235C3E8
 *---------------------------------------------------------------------------*/
void gui_screen_common_init(void)
{
    FWLabelList *list;

    sBar = 1;
    GXS_LoadOBJPltt(gui_obj_pltt, 0, (u32)(gui_obj_pltt_end - gui_obj_pltt));
    GXS_LoadOBJPltt(gui_color_pltt + FW_CONFIG->ncd.owner.favoriteColor * 32, 0x1E0, 32);
    G2S_BlendNone();
    gui_clear_vblank_funcs();
    popup_reset();
    list = label_get_sub_list();
    label_list_init(list, cell_data_chr_size(&gui_obj_cells));
    bar_init_labels(list);
    popup_init_labels(list);
}
