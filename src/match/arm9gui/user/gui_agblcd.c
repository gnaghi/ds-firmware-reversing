/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_agblcd.c

  Screen 2: screen used by GBA mode (top / bottom, NVRAM option agbLcd).
  Two screen pictures on sub BG2 / BG3, a frame on the selected one, the
  choice is saved to the NVRAM with the A button.

  Original functions: 0x0235A504 .. 0x0235AADF (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_agblcd.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

typedef struct AgbLcdWork
{
    int         counter;                /* +0x00 */
    int         sel;                    /* +0x04: 0 top, 1 bottom */
    int         phase;                  /* +0x08: 0 input, 1 leaving */
    int         fade;                   /* +0x0C: 0 in, 1 slide, 2 out, 3 out done */
    fx32        y;                      /* +0x10: picture slide */
    fx32        x;                      /* +0x14 */
    int         frameY;                 /* +0x18: frame position */
    int         bg2Y;                   /* +0x1C: sub BG2 scroll */
    int         visible;                /* +0x20 */
    int         labels;                 /* +0x24: labels and frame in 2 colors */
    int         sides;                  /* +0x28: side pictures shown */
    FWLabel     label[2];               /* +0x2C */
}
AgbLcdWork;


extern const int gui_agblcd_frame_y[2];         /* 0x023730FC */
extern const int gui_agblcd_msg[2];             /* 0x02373104 */
extern const int gui_agblcd_text[2];            /* 0x0237310C */

/* GUI data (Part 5) */
extern FWCellData gui_obj_cells;        /* 0x023C0ED8 */
extern FWRectTable gui_agblcd_rects;    /* 0x023A4A9C */
extern FWCellTbl gui_agblcd_cell_tbl;   /* 0x023A548C */
extern FWTextTable gui_agblcd_texts;    /* 0x023A610C */

int             screen2_agb_lcd_leave(void);
int             screen2_agb_lcd_run(void);
int             screen2_agb_lcd_enter(void);
void            screen2_agb_lcd_init(void);
BOOL            agblcd_leave_slide(void);
void            agblcd_leave_fade(void);
BOOL            agblcd_wait_message(void);
void            agblcd_input(void);
BOOL            agblcd_enter_slide(void);
void            agblcd_enter_fade(void);
void            agblcd_draw(void);

static AgbLcdWork sAgbLcd;              /* 0x02373C24 */

/*---------------------------------------------------------------------------*
  Name:         screen2_agb_lcd_leave

  Description:  screen 2 (GBA screen choice): leave animation, TRUE when
                done.

  Original:     0x0235A504
 *---------------------------------------------------------------------------*/
int screen2_agb_lcd_leave(void)
{
    BOOL    done = FALSE;

    switch (sAgbLcd.fade)
    {
    case 2:
        agblcd_leave_fade();
        break;
    case 3:
        done = agblcd_leave_slide();
        break;
    }
    agblcd_draw();
    if (done)
    {
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen2_agb_lcd_run

  Description:  screen 2 (GBA screen choice): main step, returns the next
                screen (0: stay).

  Original:     0x0235A550
 *---------------------------------------------------------------------------*/
int screen2_agb_lcd_run(void)
{
    int     next = 0;
    int     y = gui_agblcd_frame_y[sAgbLcd.sel];

    if (sAgbLcd.frameY < y)
    {
        sAgbLcd.frameY += 16;
    }
    else if (sAgbLcd.frameY > y)
    {
        sAgbLcd.frameY -= 16;
    }
    switch (sAgbLcd.phase)
    {
    case 0:
        agblcd_input();
        break;
    case 1:
        next = agblcd_wait_message();
        break;
    }
    agblcd_draw();
    if (next)
    {
        bar_disable();
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         screen2_agb_lcd_enter

  Description:  screen 2 (GBA screen choice): enter animation, TRUE when
                done.

  Original:     0x0235A5A8
 *---------------------------------------------------------------------------*/
int screen2_agb_lcd_enter(void)
{
    BOOL    done = FALSE;

    switch (sAgbLcd.fade)
    {
    case 0:
        agblcd_enter_fade();
        break;
    case 1:
        done = agblcd_enter_slide();
        break;
    }
    agblcd_draw();
    if (done)
    {
        bar_enable();
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen2_agb_lcd_init

  Description:  screen 2 (GBA screen choice): init callback.

  Original:     0x0235A5E0
 *---------------------------------------------------------------------------*/
void screen2_agb_lcd_init(void)
{
    int     i;
    FWLabelList *list;

    MI_CpuClearFast(&sAgbLcd, sizeof(sAgbLcd));
    sAgbLcd.sel = FW_CONFIG_OPTION.agbLcd;
    sAgbLcd.y = FX32_CONST(48);
    sAgbLcd.x = FX32_CONST(48);
    sAgbLcd.frameY = gui_agblcd_frame_y[sAgbLcd.sel];
    if (sAgbLcd.sel == 0)
    {
        sAgbLcd.bg2Y = 0;
    }
    else
    {
        sAgbLcd.bg2Y = 56;
    }
    sAgbLcd.labels = 1;
    sAgbLcd.sides = 1;
    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x3000,
                          GX_BG_CHARBASE_0x10000);
    G2S_SetBG2Priority(1);
    G2S_SetBG2Offset(0, 0);
    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x3800,
                          GX_BG_CHARBASE_0x10000);
    G2S_SetBG3Priority(1);
    G2S_SetBG3Offset(0, 0);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG3, GX_BLEND_PLANEMASK_BG0, 0, 16);
    list = label_get_sub_list();
    for (i = 0; i < 2; i++)
    {
        label_add_text(list, &sAgbLcd.label[i], &gui_agblcd_texts, gui_agblcd_text[i]);
    }
    bar_set_button_text(31, 0);
    bar_set_button_text(39, 1);
}

/*---------------------------------------------------------------------------*
  Name:         agblcd_leave_slide

  Description:  fades and slides the GBA screen choice out.

  Original:     0x0235A6F4
 *---------------------------------------------------------------------------*/
BOOL agblcd_leave_slide(void)
{
    BOOL    done = FALSE;

    if (++sAgbLcd.counter <= 15)
    {
        int     alpha = sAgbLcd.counter * 16 / 15;

        G2S_ChangeBlendAlpha(16 - alpha, alpha);
        sAgbLcd.y += FX32_CONST(4);
    }
    else
    {
        done = TRUE;
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         agblcd_leave_fade

  Description:  cross-fades the GBA screen choice before it slides out.

  Original:     0x0235A73C
 *---------------------------------------------------------------------------*/
void agblcd_leave_fade(void)
{
    if (++sAgbLcd.counter <= 15)
    {
        int     alpha = sAgbLcd.counter * 16 / 15;

        G2S_ChangeBlendAlpha(16 - alpha, alpha);
    }
    else
    {
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG3, GX_BLEND_PLANEMASK_BG0, 16, 0);
        sAgbLcd.labels = 1;
        sAgbLcd.sides = 0;
        sAgbLcd.counter = 0;
        sAgbLcd.fade = 3;
    }
}

/*---------------------------------------------------------------------------*
  Name:         agblcd_wait_message

  Description:  TRUE once the message window is closed.

  Original:     0x0235A7B0
 *---------------------------------------------------------------------------*/
BOOL agblcd_wait_message(void)
{
    BOOL    done = FALSE;

    if (!popup_is_open())
    {
        done = TRUE;
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         agblcd_input

  Description:  input: choice with the pad / touch screen, A saves it.

  Original:     0x0235A7C8
 *---------------------------------------------------------------------------*/
void agblcd_input(void)
{
    int     rect = -1;
    int     prevSel = sAgbLcd.sel;

    if (input_get_touch_state() == 1)
    {
        rect = rect_table_hit_test(&gui_agblcd_rects, input_get_touch_x(), input_get_touch_y());
    }
    if (input_key_triggered(PAD_KEY_UP) || rect == 0 || rect == 3)
    {
        sAgbLcd.bg2Y = 0;
        sAgbLcd.sel = 0;
    }
    else if (input_key_triggered(PAD_KEY_DOWN) || rect == 1 || rect == 2)
    {
        sAgbLcd.bg2Y = 56;
        sAgbLcd.sel = 1;
    }
    if (prevSel != sAgbLcd.sel)
    {
        snd_play_se(29);
    }
    if (bar_button_pushed(0))
    {
        FW_BOOT_SETTINGS_BAD = 0;
        FW_CONFIG_OPTION.agbLcd = (u16)sAgbLcd.sel;
        settings_write(FW_CONFIG);
        popup_open(gui_agblcd_msg[sAgbLcd.sel], 0);
        sAgbLcd.phase = 1;
        snd_play_se(27);
        bar_hide_ok();
        bar_hide_back();
    }
    else if (bar_button_pushed(1))
    {
        snd_play_se(32);
        sAgbLcd.phase = 1;
    }
}

/*---------------------------------------------------------------------------*
  Name:         agblcd_enter_slide

  Description:  slides the GBA screen pictures in.

  Original:     0x0235A8C4
 *---------------------------------------------------------------------------*/
BOOL agblcd_enter_slide(void)
{
    BOOL    done = FALSE;

    if (++sAgbLcd.counter <= 15 || sAgbLcd.x > 500)
    {
        if (sAgbLcd.counter <= 15)
        {
            int     alpha = sAgbLcd.counter * 16 / 15;

            G2S_ChangeBlendAlpha(alpha, 16 - alpha);
        }
        sAgbLcd.x = sAgbLcd.x * 2500 >> FX32_SHIFT;
    }
    else
    {
        sAgbLcd.labels = 0;
        sAgbLcd.x = 0;
        sAgbLcd.counter = 0;
        sAgbLcd.fade = 2;
        done = TRUE;
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         agblcd_enter_fade

  Description:  fades the GBA screen choice in.

  Original:     0x0235A928
 *---------------------------------------------------------------------------*/
void agblcd_enter_fade(void)
{
    if (++sAgbLcd.counter <= 15 || sAgbLcd.y > 500)
    {
        if (sAgbLcd.counter <= 15)
        {
            int     alpha = sAgbLcd.counter * 16 / 15;

            G2S_ChangeBlendAlpha(alpha, 16 - alpha);
        }
        sAgbLcd.y = sAgbLcd.y * 2500 >> FX32_SHIFT;
    }
    else
    {
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG3, 0, 16);
        sAgbLcd.visible = 1;
        sAgbLcd.y = 0;
        sAgbLcd.counter = 0;
        sAgbLcd.fade = 1;
    }
}

/*---------------------------------------------------------------------------*
  Name:         agblcd_draw

  Description:  draws the frame, the labels and the screen pictures.

  Original:     0x0235A9B8
 *---------------------------------------------------------------------------*/
void agblcd_draw(void)
{
    int     x = sAgbLcd.x >> FX32_SHIFT;
    int     y = sAgbLcd.y >> FX32_SHIFT;
    int     objMode;
    int     top;
    int     bottom;
    int     i;

    if (sAgbLcd.labels)
    {
        objMode = 1;
    }
    else
    {
        objMode = 0;
    }
    if (sAgbLcd.sel == 0)
    {
        top = 15;
        bottom = 2;
    }
    else
    {
        top = 2;
        bottom = 15;
    }
    if (sAgbLcd.visible)
    {
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_agblcd_cell_tbl, 4, x, y + sAgbLcd.frameY,
                           -1, objMode);
        for (i = 0; i < 2; i++)
        {
            label_draw(&sAgbLcd.label[i], x, y, 0, objMode);
        }
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_agblcd_cell_tbl, 0, x, y, top, objMode);
        (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_agblcd_cell_tbl, 1, x, y, bottom, objMode);
        if (sAgbLcd.sides)
        {
            (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_agblcd_cell_tbl, 2, 0, y, top, objMode);
            (void)obj_draw_cell_pltt_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_agblcd_cell_tbl, 3, 0, y, bottom, objMode);
        }
    }
    G2S_SetBG2Offset(0, -sAgbLcd.bg2Y);
    G2S_SetBG3Offset(0, -y);
}
