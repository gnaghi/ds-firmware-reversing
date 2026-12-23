/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_theme.c

  Screen 5: favorite color. A 4x4 grid of colors on sub BG2 (the 2x2
  tiles of the grid appear / disappear one by one), a cursor on the
  selected color; the palettes follow the selection, A saves it.

  Original functions: 0x0235B19C .. 0x0235B9EF (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_theme.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

/* color of the grid (0x02373224, 16 entries) */
typedef struct ColorItem
{
    GUIPoint    pos;                    /* +0x00: cursor position */
    int         rect;                   /* +0x04: touch rectangle */
    int         pltt;                   /* +0x08: palette of the grid tile */
    int         chr;                    /* +0x0C: character of the grid tile */
}
ColorItem;

typedef struct ColorWork
{
    int         counter;                /* +0x00 */
    int         tile;                   /* +0x04: grid tiles shown / hidden */
    int         step;                   /* +0x08 */
    int         visible;                /* +0x0C */
    int         saved;                  /* +0x10 */
    int         color;                  /* +0x14 */
    int         changed;                /* +0x18: palettes to reload */
    fx32        scroll;                 /* +0x1C */
    GUIPoint    cur;                    /* +0x20 */
    int         phase;                  /* +0x24: 0 input, 1 leaving */
    FWLabel     label;                  /* +0x28 */
}
ColorWork;


extern const s16 gui_color_order[16];   /* 0x02373204: order of the grid tiles */
extern const ColorItem gui_color_items[16]; /* 0x02373224 */

/* GUI data (Part 5) */
extern FWCellData gui_obj_cells;        /* 0x023C0ED8 */
extern u16 gui_color_scr[];             /* 0x023B7320: sub BG2 screen */
extern u16 gui_color_scr_end[];
extern u8 gui_color_pltt[];             /* 0x023BC720 */
extern FWRectTable gui_color_rects;     /* 0x023A4A00 */
extern FWCellTbl gui_color_cell_tbl;    /* 0x023A5304 */
extern FWTextTable gui_color_texts;     /* 0x023A60CC */

int             screen5_color_leave(void);
int             screen5_color_run(void);
int             screen5_color_enter(void);
BOOL            color_hide_tile(void);
BOOL            color_show_tile(void);
BOOL            color_scroll_in(void);
BOOL            color_fade_out(void);
BOOL            color_fade_in(void);
void            screen5_color_init(void);
int             color_wait_message(void);
void            color_input(void);
void            color_draw_sample(void);
void            color_draw(void);
void            color_move_cursor(void);
void            color_vblank(void);
int             color_next_screen_cancel(void);
int             color_next_screen_saved(void);

static ColorWork sColor;                /* 0x02373E10 */

/*---------------------------------------------------------------------------*
  Name:         screen5_color_leave

  Description:  screen 5 (favorite color choice): leave animation, TRUE when
                done.

  Original:     0x0235B19C
 *---------------------------------------------------------------------------*/
int screen5_color_leave(void)
{
    BOOL    done = FALSE;

    switch (sColor.step)
    {
    case 0:
        {
            BOOL    faded = color_fade_out();
            BOOL    hidden = color_hide_tile();

            if (faded && hidden)
            {
                GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
                sColor.step++;
                sColor.counter = 0;
                sColor.visible = 0;
            }
        }
        break;
    case 1:
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG0, 16, 0);
        sColor.step++;
        break;
    case 2:
        if (color_fade_out())
        {
            done = TRUE;
        }
        sColor.scroll += FX32_CONST(4);
        break;
    }
    color_draw();
    if (done)
    {
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_OBJ);
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen5_color_run

  Description:  screen 5 (favorite color choice): main step, returns the
                next screen (0: stay).

  Original:     0x0235B24C
 *---------------------------------------------------------------------------*/
int screen5_color_run(void)
{
    int     next = 0;

    color_move_cursor();
    switch (sColor.phase)
    {
    case 0:
        color_input();
        break;
    case 1:
        next = color_wait_message();
        break;
    }
    color_draw();
    if (next)
    {
        bar_disable();
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         screen5_color_enter

  Description:  screen 5 (favorite color choice): enter animation, TRUE when
                done.

  Original:     0x0235B288
 *---------------------------------------------------------------------------*/
int screen5_color_enter(void)
{
    BOOL    done = FALSE;

    switch (sColor.step)
    {
    case 0:
        {
            BOOL    faded = color_fade_in();
            BOOL    stopped = color_scroll_in();

            if (faded && stopped)
            {
                GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
                G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG2, 0, 16);
                sColor.step++;
                sColor.counter = 0;
                sColor.visible = 1;
            }
        }
        break;
    case 1:
        {
            BOOL    faded = color_fade_in();
            BOOL    shown = color_show_tile();

            if (faded && shown)
            {
                bar_enable();
                sColor.counter = 0;
                sColor.step = 0;
                sColor.tile = 0;
                done = TRUE;
            }
        }
        break;
    }
    color_draw();
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         color_hide_tile

  Description:  hides one tile of the grid (in reverse order).

  Returns:      TRUE when all are hidden

  Original:     0x0235B324
 *---------------------------------------------------------------------------*/
BOOL color_hide_tile(void)
{
    u16    *scr = screen_get_buffer();
    int     item;
    int     x;
    int     y;

    if (sColor.tile == 16)
    {
        return TRUE;
    }
    item = gui_color_order[15 - sColor.tile];
    x = (gui_color_items[item].pos.x >> 3) + 4;
    y = (gui_color_items[item].pos.y >> 3) + 6;
    scr[x + y * 32] = 0;
    scr[x + y * 32 + 1] = 0;
    scr[x + (y + 1) * 32] = 0;
    scr[x + (y + 1) * 32 + 1] = 0;
    DC_StoreRange(scr + y * 32 + x, 4);
    DC_StoreRange(scr + (y + 1) * 32 + x, 4);
    sColor.tile++;
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         color_show_tile

  Description:  shows one tile of the grid.

  Returns:      TRUE when all are shown

  Original:     0x0235B3B0
 *---------------------------------------------------------------------------*/
BOOL color_show_tile(void)
{
    u16    *scr = screen_get_buffer();
    int     item;
    int     x;
    int     y;
    int     tileEntry;

    if (sColor.tile == 16)
    {
        return TRUE;
    }
    item = gui_color_order[sColor.tile];
    x = (gui_color_items[item].pos.x >> 3) + 4;
    y = (gui_color_items[item].pos.y >> 3) + 6;
    tileEntry = gui_color_items[item].pltt << 12 | gui_color_items[item].chr;
    scr[x + y * 32] |= tileEntry;
    scr[x + y * 32 + 1] |= tileEntry;
    scr[x + (y + 1) * 32] |= tileEntry;
    scr[x + (y + 1) * 32 + 1] |= tileEntry;
    DC_StoreRange(scr + y * 32 + x, 4);
    DC_StoreRange(scr + (y + 1) * 32 + x, 4);
    sColor.tile++;
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         color_scroll_in

  Description:  scrolls the color screen in (decelerating).

  Original:     0x0235B45C
 *---------------------------------------------------------------------------*/
BOOL color_scroll_in(void)
{
    BOOL    done = FALSE;

    if (sColor.scroll > 500)
    {
        sColor.scroll = sColor.scroll * 2500 >> FX32_SHIFT;
    }
    else
    {
        sColor.scroll = 0;
        done = TRUE;
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         color_fade_out

  Description:  fade out step of the color screen.

  Original:     0x0235B484
 *---------------------------------------------------------------------------*/
BOOL color_fade_out(void)
{
    BOOL    done = FALSE;

    if (++sColor.counter <= 15)
    {
        int     alpha = sColor.counter * 16 / 15;

        G2S_ChangeBlendAlpha(16 - alpha, alpha);
    }
    else
    {
        done = TRUE;
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         color_fade_in

  Description:  fade in step of the color screen.

  Original:     0x0235B4BC
 *---------------------------------------------------------------------------*/
BOOL color_fade_in(void)
{
    BOOL    done = FALSE;

    if (++sColor.counter <= 15)
    {
        int     alpha = sColor.counter * 16 / 15;

        G2S_ChangeBlendAlpha(alpha, 16 - alpha);
    }
    else
    {
        done = TRUE;
    }
    return done;
}

/*---------------------------------------------------------------------------*
  Name:         screen5_color_init

  Description:  screen 5 (favorite color choice): init callback.

  Original:     0x0235B4F4
 *---------------------------------------------------------------------------*/
void screen5_color_init(void)
{
    MI_CpuClearFast(&sColor, sizeof(sColor));
    sColor.color = FW_CONFIG->ncd.owner.favoriteColor;
    sColor.cur = gui_color_items[sColor.color].pos;
    sColor.scroll = FX32_CONST(48);
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1800,
                      GX_BG_CHARBASE_0x10000, GX_BG_EXTPLTT_01);
    G2S_SetBG1Priority(1);
    G2S_SetBG1Offset(0, 8);
    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x4800,
                          GX_BG_CHARBASE_0x10000);
    G2S_SetBG2Priority(2);
    G2S_SetBG2Offset(0, 0);
    screen_clear();
    screen_load(2);
    color_draw_sample();
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG0, 0, 16);
    gui_add_vblank_func(color_vblank);
    label_add_text(label_get_sub_list(), &sColor.label, &gui_color_texts, 16);
    if (boot_info_get()->needsSetup)
    {
        bar_show_ok();
        bar_show_back();
        bar_set_button_text(31, 0);
        bar_set_button_text(38, 1);
        guide_go_to_step(5);
    }
    else
    {
        bar_set_button_text(31, 0);
        bar_set_button_text(39, 1);
    }
}

/*---------------------------------------------------------------------------*
  Name:         color_wait_message

  Description:  waits for the message window, then gives the next screen.

  Original:     0x0235B630
 *---------------------------------------------------------------------------*/
int color_wait_message(void)
{
    int     next = 0;

    if (!popup_is_open())
    {
        if (sColor.saved)
        {
            next = color_next_screen_saved();
        }
        else
        {
            next = color_next_screen_cancel();
        }
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_BG2, 16, 0);
    }
    return next;
}

/*---------------------------------------------------------------------------*
  Name:         color_input

  Description:  input: color with the pad / touch screen, A saves it.

  Original:     0x0235B674
 *---------------------------------------------------------------------------*/
void color_input(void)
{
    int     rect = -1;
    int     i;

    if (input_get_touch_state() == 1)
    {
        rect = rect_table_hit_test(&gui_color_rects, input_get_touch_x(), input_get_touch_y());
    }
    if (rect >= 0)
    {
        for (i = 0; i < 16; i++)
        {
            if (rect == gui_color_items[i].rect)
            {
                sColor.color = i;
                sColor.changed = 1;
            }
        }
    }
    else if (input_key_triggered(PAD_KEY_UP))
    {
        if (sColor.color >= 4)
        {
            sColor.color -= 4;
            sColor.changed = 1;
        }
    }
    else if (input_key_triggered(PAD_KEY_DOWN))
    {
        if (sColor.color < 12)
        {
            sColor.color += 4;
            sColor.changed = 1;
        }
    }
    else if (input_key_triggered(PAD_KEY_LEFT))
    {
        if (sColor.color % 4 != 0)
        {
            sColor.color--;
            sColor.changed = 1;
        }
    }
    else if (input_key_triggered(PAD_KEY_RIGHT))
    {
        if (sColor.color % 4 != 3)
        {
            sColor.color++;
            sColor.changed = 1;
        }
    }
    if (sColor.changed)
    {
        snd_play_se(29);
        color_draw_sample();
    }
    if (bar_button_pushed(0))
    {
        snd_play_se(27);
        FW_BOOT_SETTINGS_BAD = 0;
        FW_CONFIG->ncd.owner.favoriteColor = (u8)sColor.color;
        settings_write(FW_CONFIG);
        popup_open(79, 0);
        if (boot_info_get()->needsSetup)
        {
            guide_complete_step(6);
        }
        sColor.saved = 1;
        sColor.phase = 1;
        bar_hide_ok();
        bar_hide_back();
    }
    else if (bar_button_pushed(1))
    {
        snd_play_se(32);
        if (boot_info_get()->needsSetup)
        {
            guide_complete_step(4);
        }
        sColor.color = FW_CONFIG->ncd.owner.favoriteColor;
        sColor.changed = 1;
        sColor.saved = 0;
        sColor.phase = 1;
    }
}

/*---------------------------------------------------------------------------*
  Name:         color_draw_sample

  Description:  big color sample (4x4 characters) of the selected color.

  Original:     0x0235B80C
 *---------------------------------------------------------------------------*/
void color_draw_sample(void)
{
    int     y;
    int     x;
    u16    *scr = gui_color_scr;

    for (y = 12; y < 16; y++)
    {
        for (x = 24; x < 28; x++)
        {
            scr[x + y * 32] &= 0x0C00;
            scr[x + y * 32] |= gui_color_items[sColor.color].pltt << 12;
            scr[x + y * 32] |= gui_color_items[sColor.color].chr;
        }
        DC_StoreRange(scr + y * 32 + 24, 8);
    }
}

/*---------------------------------------------------------------------------*
  Name:         color_draw

  Description:  draws the color screen label and cursor.

  Original:     0x0235B878
 *---------------------------------------------------------------------------*/
void color_draw(void)
{
    if (sColor.visible)
    {
        label_draw(&sColor.label, 0, 0, 0, 1);
        (void)obj_draw_cell_mode(obj_get_sub_mgr(), &gui_obj_cells, &gui_color_cell_tbl, 0, sColor.cur.x, sColor.cur.y,
                           1);
    }
    G2S_SetBG2Offset(0, -(sColor.scroll >> FX32_SHIFT));
}

/*---------------------------------------------------------------------------*
  Name:         color_move_cursor

  Description:  moves the cursor towards the selected color.

  Original:     0x0235B8E4
 *---------------------------------------------------------------------------*/
void color_move_cursor(void)
{
    const GUIPoint *pos = &gui_color_items[sColor.color].pos;

    if (sColor.cur.x < pos->x)
    {
        sColor.cur.x += 8;
    }
    else if (sColor.cur.x > pos->x)
    {
        sColor.cur.x -= 8;
    }
    else if (sColor.cur.y < pos->y)
    {
        sColor.cur.y += 8;
    }
    else if (sColor.cur.y > pos->y)
    {
        sColor.cur.y -= 8;
    }
}

/*---------------------------------------------------------------------------*
  Name:         color_vblank

  Description:  V-blank: screen of the grid and palettes of the selection.

  Original:     0x0235B92C
 *---------------------------------------------------------------------------*/
void color_vblank(void)
{
    screen_load(2);
    GXS_LoadBG2Scr(gui_color_scr, 0, (u32)((u8 *)gui_color_scr_end - (u8 *)gui_color_scr));
    if (sColor.changed)
    {
        GX_LoadBGPltt(gui_color_pltt + sColor.color * 32, 0x1E0, 32);
        GXS_LoadBGPltt(gui_color_pltt + sColor.color * 32, 0x1E0, 32);
        GX_LoadOBJPltt(gui_color_pltt + sColor.color * 32, 0x1E0, 32);
        GXS_LoadOBJPltt(gui_color_pltt + sColor.color * 32, 0x1E0, 32);
        sColor.changed = 0;
    }
}

/*---------------------------------------------------------------------------*
  Name:         color_next_screen_cancel

  Description:  next screen when leaving without saving.

  Original:     0x0235B9B0
 *---------------------------------------------------------------------------*/
int color_next_screen_cancel(void)
{
    return boot_info_get()->needsSetup ? 7 : 1;
}

/*---------------------------------------------------------------------------*
  Name:         color_next_screen_saved

  Description:  next screen once the color is saved.

  Original:     0x0235B9D0
 *---------------------------------------------------------------------------*/
int color_next_screen_saved(void)
{
    return boot_info_get()->needsSetup ? 11 : 1;
}
