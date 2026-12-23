/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_autoboot.c

  Screen 13: start-up mode (NVRAM option autoBoot: manual / automatic),
  two choices sliding in one after the other, A saves it. Also the slide /
  fade helpers and the arrow input helpers shared by the date, time,
  alarm and birthday screens.

  Original functions: 0x0235FB54 .. 0x023600EB (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_autoboot.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

typedef struct AutoStartWork
{
    int         counter;                /* +0x00 */
    int         sel;                    /* +0x04: 0 manual, 1 automatic */
    int         step;                   /* +0x08: choice sliding in */
    int         y;                      /* +0x0C */
    int         frameY;                 /* +0x10: frame position */
    fx32        ofs[2];                 /* +0x14: slide of each choice */
    int         phase;                  /* +0x1C: 0 input, 1 leaving */
    int         mode;                   /* +0x20: OBJ mode of the first choice */
    int         second;                 /* +0x24: second choice shown */
    FWLabel     label[4];               /* +0x28 */
}
AutoStartWork;


extern const int gui_auto_frame_y[2];   /* 0x0237343C */
extern const int gui_auto_color[2];     /* 0x02373444 */
extern const int gui_auto_text[4];      /* 0x0237344C */

/* GUI data (Part 5) */
extern FWCellData gui_obj_cells;        /* 0x023C0ED8 */
extern FWRectTable gui_auto_rects;      /* 0x023A47E0 */
extern FWCellTbl gui_auto_cell_tbl;     /* 0x023A4C4C */
extern FWTextTable gui_auto_texts;      /* 0x023A57C8 */

int             screen13_startup_mode_leave(void);
int             screen13_startup_mode_run(void);
int             screen13_startup_mode_enter(void);
void            screen13_startup_mode_init(void);
BOOL            autostart_wait_message(void);
void            autostart_input(void);
void            autostart_draw(void);

static AutoStartWork sAutoStart;              /* 0x02375A28 */

/*---------------------------------------------------------------------------*
  Name:         screen13_startup_mode_leave

  Description:  screen 13 (start-up mode choice): leave animation, TRUE when
                done.

  Original:     0x0235FB54
 *---------------------------------------------------------------------------*/
int screen13_startup_mode_leave(void)
{
    BOOL    done = FALSE;

    if (++sAutoStart.counter <= 15)
    {
        int     alpha = sAutoStart.counter * 16 / 15;

        G2S_ChangeBlendAlpha(16 - alpha, alpha);
        sAutoStart.y += 4;
    }
    else
    {
        done = TRUE;
    }
    autostart_draw();
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen13_startup_mode_run

  Description:  screen 13 (start-up mode choice): main step, returns the
                next screen (0: stay).

  Original:     0x0235FB98
 *---------------------------------------------------------------------------*/
int screen13_startup_mode_run(void)
{
    int     next = 0;
    int     y = gui_auto_frame_y[sAutoStart.sel];

    if (sAutoStart.frameY < y)
    {
        sAutoStart.frameY += 16;
    }
    else if (sAutoStart.frameY > y)
    {
        sAutoStart.frameY -= 16;
    }
    switch (sAutoStart.phase)
    {
    case 0:
        autostart_input();
        break;
    case 1:
        next = autostart_wait_message();
        break;
    }
    autostart_draw();
    if (next)
    {
        bar_disable();
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         screen13_startup_mode_enter

  Description:  screen 13 (start-up mode choice): enter animation, TRUE when
                done.

  Original:     0x0235FBF0
 *---------------------------------------------------------------------------*/
int screen13_startup_mode_enter(void)
{
    BOOL    done = FALSE;

    if (++sAutoStart.counter <= 15 || sAutoStart.ofs[sAutoStart.step] > 500)
    {
        if (sAutoStart.counter <= 15)
        {
            int     alpha = sAutoStart.counter * 16 / 15;

            G2S_ChangeBlendAlpha(alpha, 16 - alpha);
        }
        sAutoStart.ofs[sAutoStart.step] = sAutoStart.ofs[sAutoStart.step] * 2500 >> FX32_SHIFT;
    }
    else if (sAutoStart.step == 0)
    {
        sAutoStart.mode = 0;
        sAutoStart.ofs[0] = 0;
        sAutoStart.second = 1;
        sAutoStart.counter = 0;
        sAutoStart.step++;
    }
    else
    {
        bar_enable();
        done = TRUE;
        sAutoStart.mode = 1;
        sAutoStart.ofs[1] = 0;
        sAutoStart.counter = 0;
    }
    autostart_draw();
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen13_startup_mode_init

  Description:  screen 13 (start-up mode choice): init callback.

  Original:     0x0235FC84
 *---------------------------------------------------------------------------*/
void screen13_startup_mode_init(void)
{
    int     i;
    FWLabelList *list;

    MI_CpuClearFast(&sAutoStart, sizeof(sAutoStart));
    sAutoStart.sel = FW_CONFIG_OPTION.autoBoot;
    sAutoStart.ofs[1] = FX32_CONST(48);
    sAutoStart.ofs[0] = FX32_CONST(48);
    sAutoStart.frameY = gui_auto_frame_y[sAutoStart.sel];
    sAutoStart.mode = 1;
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG0, 0, 16);
    list = label_get_sub_list();
    for (i = 0; i < 4; i++)
    {
        label_add_text(list, &sAutoStart.label[i], &gui_auto_texts, gui_auto_text[i]);
    }
    bar_set_button_text(31, 0);
    bar_set_button_text(39, 1);
}

/*---------------------------------------------------------------------------*
  Name:         autostart_wait_message

  Description:  TRUE once the message window is closed.

  Original:     0x0235FD3C
 *---------------------------------------------------------------------------*/
BOOL autostart_wait_message(void)
{
    BOOL    done = FALSE;

    if (!popup_is_open())
    {
        done = TRUE;
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         autostart_input

  Description:  input: choice with the pad / touch screen, A saves it.

  Original:     0x0235FD54
 *---------------------------------------------------------------------------*/
void autostart_input(void)
{
    int     rect = -1;
    int     prevSel = sAutoStart.sel;

    if (input_get_touch_state() == 1)
    {
        rect = rect_table_hit_test(&gui_auto_rects, input_get_touch_x(), input_get_touch_y());
    }
    if (sAutoStart.sel != 0 && (input_key_triggered(PAD_KEY_UP) || rect == 1))
    {
        sAutoStart.sel = 0;
    }
    else if (sAutoStart.sel == 0 && (input_key_triggered(PAD_KEY_DOWN) || rect == 0))
    {
        sAutoStart.sel = 1;
    }
    if (prevSel != sAutoStart.sel)
    {
        snd_play_se(29);
    }
    if (bar_button_pushed(0))
    {
        FW_BOOT_SETTINGS_BAD = 0;
        FW_CONFIG_OPTION.autoBoot = (u16)sAutoStart.sel;
        settings_write(FW_CONFIG);
        if (sAutoStart.sel)
        {
            popup_open(76, 0);
        }
        else
        {
            popup_open(87, 0);
        }
        sAutoStart.phase = 1;
        snd_play_se(27);
        bar_hide_ok();
        bar_hide_back();
    }
    else if (bar_button_pushed(1))
    {
        snd_play_se(32);
        sAutoStart.phase = 1;
    }
}

/*---------------------------------------------------------------------------*
  Name:         autostart_draw

  Description:  draws the frame and the two choices.

  Original:     0x0235FE58
 *---------------------------------------------------------------------------*/
void autostart_draw(void)
{
    int     ofs;

    if (sAutoStart.second)
    {
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_auto_cell_tbl, 4, 0, sAutoStart.y + sAutoStart.frameY, -1, 1);
    }
    ofs = sAutoStart.ofs[0] >> FX32_SHIFT;
    label_draw(&sAutoStart.label[0], 0, sAutoStart.y, 0, sAutoStart.mode);
    label_draw(&sAutoStart.label[1], 0, sAutoStart.y + ofs, 0, sAutoStart.mode);
    (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_auto_cell_tbl, 2, 0, sAutoStart.y + ofs,
                       gui_auto_color[sAutoStart.sel], sAutoStart.mode);
    (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_auto_cell_tbl, 1, 0, sAutoStart.y,
                       gui_auto_color[sAutoStart.sel], sAutoStart.mode);
    if (sAutoStart.second)
    {
        ofs = sAutoStart.ofs[1] >> FX32_SHIFT;
        label_draw(&sAutoStart.label[2], 0, sAutoStart.y, 0, 1);
        label_draw(&sAutoStart.label[3], 0, sAutoStart.y + ofs, 0, 1);
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_auto_cell_tbl, 3, 0, sAutoStart.y + ofs,
                           gui_auto_color[!sAutoStart.sel], 1);
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_auto_cell_tbl, 0, 0, sAutoStart.y,
                           gui_auto_color[!sAutoStart.sel], 1);
    }
}

/*---------------------------------------------------------------------------*
  Name:         slide_leave

  Description:  fades out and slides a screen part down.

  Returns:      TRUE when done

  Original:     0x0235FFBC
 *---------------------------------------------------------------------------*/
BOOL slide_leave(GUISlide *slide, int *counter)
{
    BOOL    done = FALSE;
    int     frame = *counter;

    if (frame < 15)
    {
        int     alpha;

        frame++;
        alpha = frame * 16 / 15;
        G2S_ChangeBlendAlpha(16 - alpha, alpha);
        slide->y += FX32_CONST(4);
    }
    else
    {
        done = TRUE;
    }
    *counter = frame;
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         slide_arrows_in

  Description:  slides the arrows in.

  Original:     0x02360004
 *---------------------------------------------------------------------------*/
BOOL slide_arrows_in(GUISlide *slide)
{
    BOOL    done = FALSE;

    if (slide->x != 0)
    {
        slide->x -= 4;
    }
    else
    {
        done = TRUE;
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         slide_enter

  Description:  fades in and slides a screen part up.

  Returns:      TRUE when done

  Original:     0x02360018
 *---------------------------------------------------------------------------*/
BOOL slide_enter(GUISlide *slide, int *counter)
{
    BOOL    done = FALSE;
    int     frame = *counter;

    if (frame + 1 <= 15 || slide->y > 500)
    {
        if (frame + 1 <= 15)
        {
            int     alpha = (frame + 1) * 16 / 15;

            G2S_ChangeBlendAlpha(alpha, 16 - alpha);
        }
        slide->y = slide->y * 2500 >> FX32_SHIFT;
    }
    else
    {
        slide->y = 0;
        done = TRUE;
    }
    *counter = frame + 1;
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         slide_init

  Description:  initial position of a sliding screen part.

  Original:     0x02360078
 *---------------------------------------------------------------------------*/
void slide_init(GUISlide *slide)
{
    slide->x = 32;
    slide->y = FX32_CONST(32);
}

/*---------------------------------------------------------------------------*
  Name:         arrow_pltt

  Description:  OBJ palette of an arrow (2 idle, 3 pressed, 15 pen in).

  Original:     0x02360088
 *---------------------------------------------------------------------------*/
int arrow_pltt(FWTouch *touch, int id, u16 keys)
{
    int     color = 2;

    if (input_key_held(keys))
    {
        color = 3;
    }
    switch (touch_get_state(touch, id))
    {
    case 0:
    case 1:
        color = 3;
        break;
    case 2:
        color = 15;
        break;
    }
    return color;
}

/*---------------------------------------------------------------------------*
  Name:         arrow_pushed

  Description:  key repeat or click on an arrow.

  Original:     0x023600C0
 *---------------------------------------------------------------------------*/
BOOL arrow_pushed(FWTouch *touch, int id, u16 keys)
{
    if (input_key_repeat(keys) || touch_repeat(touch, id))
    {
        return TRUE;
    }
    return FALSE;
}
