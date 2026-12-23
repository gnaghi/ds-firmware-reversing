/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_bar.c

  Button bar of the lower screen: two buttons (A, B) with a label each,
  sliding in and out, relabelled while hidden; text page drawn into a sub
  engine BG.

  Original functions: 0x023252AC .. 0x02325727 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_bar.c --asm
 *---------------------------------------------------------------------------*/

#include "boot_label.h"

#define FW_BAR_HIDDEN       0x0001          /* FWBar.flags: bar slid out */
#define FW_BAR_HEIGHT       24

/* button definition */
typedef struct FWBarButtonDef
{
    u16     cell;                       /* cell of the button graphics */
    u16     textId;                     /* default text */
    u16     touchId;                    /* touch rectangle */
    u16     key;                        /* key of the button */
}
FWBarButtonDef;

typedef struct FWBarButton
{
    int     textId;                     /* +0x00 */
    int     nextTextId;                 /* +0x04: -1: none */
    int     y;                          /* +0x08: slide offset */
    BOOL    visible;                    /* +0x0C */
    BOOL    change;                     /* +0x10: slide out to change */
    FWLabel label;                      /* +0x14 */
}
FWBarButton;

/* button bar at 0x02354948 */
typedef struct FWBar
{
    u32     flags;                      /* +0x00: FW_BAR_HIDDEN, fwBarMask[i]: button i shown */
    int     y;                          /* +0x04 */
    BOOL    enabled;                    /* +0x08 */
    FWTouch touch;                      /* +0x0C */
    FWBarButton button[2];              /* +0x18 */
}
FWBar;

extern FWCellData gui_obj_cells;        /* 0x023C0ED8 */
extern FWCellTbl gui_bar_cell_tbl;      /* 0x023A4D1C */
extern FWTextTable gui_bar_texts;       /* 0x023A582C */
extern FWRectTable gui_bar_rects;       /* 0x023A4834 */
extern const u32 fwBarMask[2];          /* 0x02330168: 2, 4 */
extern const FWBarButtonDef fwBarButton[2];     /* 0x02330170 */


void            bar_disable(void);
void            bar_enable(void);
BOOL            bar_is_shown(void);
BOOL            bar_ok_is_shown(void);
void            bar_hide_back(void);
void            bar_show_back(void);
void            bar_hide_ok(void);
void            bar_show_ok(void);
void            bar_show(void);
void            bar_hide(void);
BOOL            bar_button_pushed(int i);
void            bar_set_button_text(int textId, int i);
void            bar_update(void);
void            bar_draw(void);
void            bar_init_labels(FWLabelList *list);
void            bar_setup(int textA, int textB, u32 flags);
void            bg_draw_text_page(void *textTable, int plane);

static FWBar    sBar;                   /* 0x02354948 */
static FWCanvas sCanvas;                /* 0x023549E0 */

/*---------------------------------------------------------------------------*
  Name:         bar_disable .. bar_hide

  Description:  button bar state.

  Original:     0x023252AC .. 0x023253AB
 *---------------------------------------------------------------------------*/
void bar_disable(void)
{
    sBar.enabled = FALSE;
}

void bar_enable(void)
{
    sBar.enabled = TRUE;
}

BOOL bar_is_shown(void)
{
    if (!(sBar.flags & FW_BAR_HIDDEN) && sBar.y == FW_BAR_HEIGHT)
    {
        return TRUE;
    }
    return FALSE;
}

BOOL bar_ok_is_shown(void)
{
    if ((sBar.flags & 2) && sBar.button[0].y == 0)
    {
        return TRUE;
    }
    return FALSE;
}

void bar_hide_back(void)
{
    if (sBar.flags & fwBarMask[1])
    {
        sBar.flags &= ~4;
        sBar.button[1].change = TRUE;
    }
}

void bar_show_back(void)
{
    if (!(sBar.flags & fwBarMask[1]))
    {
        sBar.flags |= 4;
        sBar.button[1].change = TRUE;
    }
}

void bar_hide_ok(void)
{
    if (sBar.flags & fwBarMask[0])
    {
        sBar.flags &= ~2;
        sBar.button[0].change = TRUE;
    }
}

void bar_show_ok(void)
{
    if (!(sBar.flags & fwBarMask[0]))
    {
        sBar.flags |= 2;
        sBar.button[0].change = TRUE;
    }
}

void bar_show(void)
{
    sBar.flags &= ~FW_BAR_HIDDEN;
}

void bar_hide(void)
{
    sBar.flags |= FW_BAR_HIDDEN;
}

/*---------------------------------------------------------------------------*
  Name:         bar_button_pushed

  Description:  TRUE when button i is pushed (touched or its key).

  Original:     0x023253B0
 *---------------------------------------------------------------------------*/
BOOL bar_button_pushed(int i)
{
    FWBarButton *button = &sBar.button[i];
    u32     mask = fwBarMask[i];
    BOOL    active;
    BOOL    touched;
    int     key;

    if (sBar.enabled && (sBar.flags & mask) && button->y == 0)
    {
        active = TRUE;
    }
    else
    {
        active = FALSE;
    }
    touched = touch_clicked(&sBar.touch, fwBarButton[i].touchId);
    key = input_key_triggered(fwBarButton[i].key);
    if (active && (touched || key))
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         bar_set_button_text

  Description:  changes the text of button i (slides it out and in).

  Original:     0x02325420
 *---------------------------------------------------------------------------*/
void bar_set_button_text(int textId, int i)
{
    if (textId != sBar.button[i].textId)
    {
        sBar.button[i].nextTextId = textId;
        sBar.button[i].change = TRUE;
    }
}

/*---------------------------------------------------------------------------*
  Name:         bar_update

  Description:  per-frame update of the button bar.

  Original:     0x02325444
 *---------------------------------------------------------------------------*/
void bar_update(void)
{
    int     i;

    if (sBar.flags & FW_BAR_HIDDEN)
    {
        if (sBar.y != 0)
        {
            sBar.y -= 2;
        }
    }
    else if (sBar.y != FW_BAR_HEIGHT)
    {
        sBar.y += 2;
    }
    for (i = 0; i < 2; i++)
    {
        FWBarButton *button = &sBar.button[i];

        if (button->change)
        {
            if (button->y != FW_BAR_HEIGHT)
            {
                button->y += 2;
            }
            else
            {
                if (sBar.flags & fwBarMask[i])
                {
                    button->visible = TRUE;
                }
                else
                {
                    button->visible = FALSE;
                }
                if (button->nextTextId != -1)
                {
                    button->textId = button->nextTextId;
                    label_set_text(&button->label, &gui_bar_texts, button->textId);
                    button->nextTextId = -1;
                }
                button->change = FALSE;
            }
        }
        else if (button->y != 0)
        {
            button->y -= 2;
        }
    }
    touch_update(&sBar.touch, &gui_bar_rects);
}

/*---------------------------------------------------------------------------*
  Name:         bar_draw

  Description:  draws the button bar.

  Original:     0x023254FC
 *---------------------------------------------------------------------------*/
void bar_draw(void)
{
    FWOamMgr *mgr = obj_get_sub_mgr();
    int     i;

    for (i = 0; i < 2; i++)
    {
        FWBarButton *button = &sBar.button[i];

        if (button->visible && button->y != FW_BAR_HEIGHT)
        {
            int     y = sBar.y + button->y;
            int     frame;

            if (sBar.enabled)
            {
                frame = touch_button_frame(&sBar.touch, fwBarButton[i].touchId);
            }
            else
            {
                frame = 2;
            }
            label_draw(&button->label, 0, y, 0, 0);
            obj_draw_cell_pltt(mgr, &gui_obj_cells, &gui_bar_cell_tbl, fwBarButton[i].cell, 0, y, frame);
        }
    }
    obj_draw_cell(mgr, &gui_obj_cells, &gui_bar_cell_tbl, 0, 0, -sBar.y);
    obj_draw_cell(mgr, &gui_obj_cells, &gui_bar_cell_tbl, 1, 0, sBar.y);
}

/*---------------------------------------------------------------------------*
  Name:         bar_init_labels

  Description:  sets up the labels of the buttons.

  Original:     0x023255C0
 *---------------------------------------------------------------------------*/
void bar_init_labels(FWLabelList *list)
{
    int     i;

    for (i = 0; i < 2; i++)
    {
        FWBarButton *button = sBar.button + i;

        label_add_text(list, &button->label, &gui_bar_texts, fwBarButton[i].textId);
        label_set_text(&button->label, &gui_bar_texts, button->textId);
    }
}

/*---------------------------------------------------------------------------*
  Name:         bar_setup

  Description:  sets up the button bar: texts of the buttons, flags.

  Original:     0x0232560C
 *---------------------------------------------------------------------------*/
void bar_setup(int textA, int textB, u32 flags)
{
    int     i;

    for (i = 0; i < 2; i++)
    {
        FWBarButton *button = &sBar.button[i];

        button->nextTextId = -1;
        button->change = FALSE;
        if (flags & fwBarMask[i])
        {
            button->visible = TRUE;
            button->y = 0;
        }
        else
        {
            button->visible = FALSE;
            button->y = FW_BAR_HEIGHT;
        }
    }
    sBar.button[0].textId = textA;
    sBar.button[1].textId = textB;
    sBar.flags = flags;
    if (flags & FW_BAR_HIDDEN)
    {
        sBar.y = 0;
    }
    else
    {
        sBar.y = FW_BAR_HEIGHT;
    }
    sBar.enabled = TRUE;
    touch_reset(&sBar.touch);
}

/*---------------------------------------------------------------------------*
  Name:         bg_draw_text_page

  Description:  draws a text page into a sub engine BG (bitmap-like screen).

  Original:     0x0232568C
 *---------------------------------------------------------------------------*/
void bg_draw_text_page(void *textTable, int plane)
{
    u16    *screen = NULL;
    void   *chr = NULL;
    u16     i;

    switch (plane)
    {
    case GX_PLANEMASK_BG0:
        screen = G2S_GetBG0ScrPtr();
        chr = G2S_GetBG0CharPtr();
        break;
    case GX_PLANEMASK_BG1:
        screen = G2S_GetBG1ScrPtr();
        chr = G2S_GetBG1CharPtr();
        break;
    case GX_PLANEMASK_BG2:
        screen = G2S_GetBG2ScrPtr();
        chr = G2S_GetBG2CharPtr();
        break;
    case GX_PLANEMASK_BG3:
        screen = G2S_GetBG3ScrPtr();
        chr = G2S_GetBG3CharPtr();
        break;
    }
    for (i = 0; i < 0x300; i++)
    {
        screen[i] = i;
    }
    canvas_init(&sCanvas, chr, 256, 192, 0, font_get_label());
    text_table_draw_all(&sCanvas, textTable);
}
