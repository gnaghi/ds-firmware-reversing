/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_popup.c

  Message window of the lower screen: slides in, shows a message (type 0:
  for 2 seconds, 1: until closed, 2: with Yes / No buttons), slides out.

  Original functions: 0x02324E4C .. 0x023252A3 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_popup.c --asm
 *---------------------------------------------------------------------------*/

#include "boot_label.h"

/* window types */
#define FW_POPUP_TIMED      0
#define FW_POPUP_WAIT       1
#define FW_POPUP_YESNO      2

/* window states */
#define FW_POPUP_OPENING    0
#define FW_POPUP_OPEN       1
#define FW_POPUP_CLOSING    2

#define FW_POPUP_HEIGHT     120
#define FW_POPUP_SLIDE      15             /* frames to slide in / out */

/* message window at 0x02354890 */
typedef struct FWPopup
{
    int     y;                          /* +0x00: slide offset */
    int     textDy;                     /* +0x04 */
    int     frameDy;                    /* +0x08 */
    int     cursorX;                    /* +0x0C */
    int     timer;                      /* +0x10 */
    int     textId;                     /* +0x14: -1: no window */
    int     type;                       /* +0x18 */
    int     state;                      /* +0x1C */
    int     select;                     /* +0x20: 1 Yes, 0 No */
    BOOL    close;                      /* +0x24: close request */
    FWTouch touch;                      /* +0x28 */
    FWLabel text;                       /* +0x34 */
    FWLabel yes;                        /* +0x60 */
    FWLabel no;                         /* +0x8C */
}
FWPopup;

extern FWCellData gui_obj_cells;        /* 0x023C0ED8 */
extern FWCellTbl gui_popup_cell_tbl;    /* 0x023A4DBC */
extern FWTextTable gui_popup_texts;     /* 0x023A58E4 */
extern FWRectTable gui_popup_rects;     /* 0x023A487C */
extern const u16 fwPopupCursorX[2];     /* 0x02330164: 0, 96 */


int             popup_get_state(void);
void            popup_redraw_yes_no(void);
int             popup_get_answer(void);
void            popup_update(void);
BOOL            popup_is_open(void);
BOOL            popup_close_requested(void);
void            popup_close(void);
void            popup_open_string(int textId, int type, const u16 *str);
void            popup_open(int textId, int type);
void            popup_prepare(int textId, int type);
void            popup_draw(void);
void            popup_init_labels(FWLabelList *list);
void            popup_reset(void);
void            popup_init_bg(void);
void            popup_move_cursor(void);

static FWPopup  sPopup;                 /* 0x02354890 */

/*---------------------------------------------------------------------------*
  Name:         popup_get_state

  Description:  state of the message window.

  Original:     0x02324E4C
 *---------------------------------------------------------------------------*/
int popup_get_state(void)
{
    return sPopup.state;
}

/*---------------------------------------------------------------------------*
  Name:         popup_redraw_yes_no

  Description:  redraws the Yes / No labels (language change).

  Original:     0x02324E58
 *---------------------------------------------------------------------------*/
void popup_redraw_yes_no(void)
{
    label_set_text(&sPopup.yes, &gui_popup_texts, 53);
    label_set_text(&sPopup.no, &gui_popup_texts, 54);
}

/*---------------------------------------------------------------------------*
  Name:         popup_get_answer

  Description:  Yes / No input.

  Returns:      1 Yes, 0 No, -1 no answer yet

  Original:     0x02324E84
 *---------------------------------------------------------------------------*/
int popup_get_answer(void)
{
    int     answer = -1;
    BOOL    yes = FALSE;

    if (sPopup.type == FW_POPUP_YESNO && sPopup.state == FW_POPUP_OPEN)
    {
        BOOL    no = FALSE;

        touch_update(&sPopup.touch, &gui_popup_rects);
        if (touch_clicked(&sPopup.touch, 1))
        {
            yes = TRUE;
            sPopup.select = 1;
        }
        else if (touch_clicked(&sPopup.touch, 0))
        {
            sPopup.select = 0;
            no = TRUE;
        }
        if (input_key_triggered(PAD_KEY_LEFT))
        {
            sPopup.select = 0;
            snd_play_se(29);
        }
        else if (input_key_triggered(PAD_KEY_RIGHT))
        {
            sPopup.select = 1;
            snd_play_se(29);
        }
        else if (input_key_triggered(PAD_BUTTON_A) || yes)
        {
            answer = sPopup.select;
        }
        else if (input_key_triggered(PAD_BUTTON_B) || no)
        {
            answer = 0;
        }
    }
    return answer;
}

/*---------------------------------------------------------------------------*
  Name:         popup_update

  Description:  per-frame update of the window.

  Original:     0x02324F34
 *---------------------------------------------------------------------------*/
void popup_update(void)
{
    popup_move_cursor();
    if (sPopup.textId < 0)
    {
        return;
    }
    switch (sPopup.state)
    {
    case FW_POPUP_OPENING:
        if (++sPopup.timer <= FW_POPUP_SLIDE)
        {
            sPopup.y = (FW_POPUP_SLIDE - sPopup.timer) * FW_POPUP_HEIGHT / FW_POPUP_SLIDE;
        }
        else
        {
            if (sPopup.type == FW_POPUP_WAIT)
            {
                bar_enable();
            }
            sPopup.timer = 0;
            sPopup.state = FW_POPUP_OPEN;
        }
        break;
    case FW_POPUP_OPEN:
        if (sPopup.type == FW_POPUP_TIMED)
        {
            if (++sPopup.timer > 120)
            {
                sPopup.timer = 0;
                sPopup.state = FW_POPUP_CLOSING;
            }
        }
        else if (sPopup.type == FW_POPUP_WAIT)
        {
            sPopup.timer++;
            if (sPopup.close)
            {
                bar_disable();
                if (sPopup.timer > 30)
                {
                    sPopup.timer = 0;
                    sPopup.state = FW_POPUP_CLOSING;
                }
            }
        }
        else if (sPopup.type == FW_POPUP_YESNO)
        {
            if (++sPopup.timer > 30 && sPopup.close)
            {
                sPopup.timer = 0;
                sPopup.state = FW_POPUP_CLOSING;
            }
        }
        break;
    case FW_POPUP_CLOSING:
        if (++sPopup.timer <= FW_POPUP_SLIDE)
        {
            sPopup.y = FW_POPUP_HEIGHT - (FW_POPUP_SLIDE - sPopup.timer) * FW_POPUP_HEIGHT / FW_POPUP_SLIDE;
        }
        else
        {
            bar_enable();
            popup_reset();
        }
        break;
    }
}

/*---------------------------------------------------------------------------*
  Name:         popup_is_open .. popup_close

  Original:     0x02325018, 0x0232502C, 0x02325038
 *---------------------------------------------------------------------------*/
BOOL popup_is_open(void)
{
    return sPopup.textId != -1;
}

BOOL popup_close_requested(void)
{
    return sPopup.close;
}

void popup_close(void)
{
    sPopup.close = TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         popup_open_string / popup_open

  Description:  opens the window with a string / with message textId.

  Original:     0x02325044, 0x02325060
 *---------------------------------------------------------------------------*/
void popup_open_string(int textId, int type, const u16 *str)
{
    popup_prepare(textId, type);
    label_set_string(&sPopup.text, str);
}

void popup_open(int textId, int type)
{
    popup_prepare(textId, type);
    label_set_text(&sPopup.text, &gui_popup_texts, sPopup.textId);
}

/*---------------------------------------------------------------------------*
  Name:         popup_prepare

  Description:  resets the message window for a new message of a type.

  Original:     0x02325088
 *---------------------------------------------------------------------------*/
void popup_prepare(int textId, int type)
{
    bar_disable();
    popup_reset();
    sPopup.textId = textId;
    sPopup.type = type;
    if (type == FW_POPUP_YESNO)
    {
        sPopup.textDy = -14;
        sPopup.frameDy = 8;
    }
}

/*---------------------------------------------------------------------------*
  Name:         popup_draw

  Description:  draws the window.

  Original:     0x023250B8
 *---------------------------------------------------------------------------*/
void popup_draw(void)
{
    if (sPopup.textId < 0)
    {
        return;
    }
    if (sPopup.type == FW_POPUP_YESNO)
    {
        int     frame;

        obj_draw_cell(obj_get_sub_mgr(), &gui_obj_cells, &gui_popup_cell_tbl, 4,
                         sPopup.cursorX, sPopup.y);
        label_draw(&sPopup.yes, 0, sPopup.y, 0, 0);
        label_draw(&sPopup.no, 0, sPopup.y, 0, 0);
        frame = touch_button_frame(&sPopup.touch, 1);
        obj_draw_cell_pltt(obj_get_sub_mgr(), &gui_obj_cells, &gui_popup_cell_tbl, 2, 0, sPopup.y, frame);
        frame = touch_button_frame(&sPopup.touch, 0);
        obj_draw_cell_pltt(obj_get_sub_mgr(), &gui_obj_cells, &gui_popup_cell_tbl, 3, 0, sPopup.y, frame);
    }
    label_draw(&sPopup.text, 0, sPopup.y + sPopup.textDy, 0, 0);
    obj_draw_cell(obj_get_sub_mgr(), &gui_obj_cells, &gui_popup_cell_tbl, 1, 0,
                     sPopup.y + sPopup.frameDy);
    obj_draw_cell(obj_get_sub_mgr(), &gui_obj_cells, &gui_popup_cell_tbl, 0, 0,
                     sPopup.y + sPopup.textDy);
}

/*---------------------------------------------------------------------------*
  Name:         popup_init_labels

  Description:  sets up the labels of the window.

  Original:     0x023251B8
 *---------------------------------------------------------------------------*/
void popup_init_labels(FWLabelList *list)
{
    label_add_text(list, &sPopup.text, &gui_popup_texts, 93);
    label_add_item(list, &sPopup.yes, &gui_popup_texts, 1);
    label_add_item(list, &sPopup.no, &gui_popup_texts, 2);
    label_set_text(&sPopup.yes, &gui_popup_texts, 53);
    label_set_text(&sPopup.no, &gui_popup_texts, 54);
}

/*---------------------------------------------------------------------------*
  Name:         popup_reset

  Description:  closes the window.

  Original:     0x02325208
 *---------------------------------------------------------------------------*/
void popup_reset(void)
{
    sPopup.y = FW_POPUP_HEIGHT;
    sPopup.textId = -1;
    sPopup.textDy = 0;
    sPopup.frameDy = 0;
    sPopup.cursorX = 0;
    sPopup.timer = 0;
    sPopup.type = 0;
    sPopup.state = 0;
    sPopup.select = 0;
    sPopup.close = FALSE;
    touch_reset(&sPopup.touch);
}

/*---------------------------------------------------------------------------*
  Name:         popup_init_bg

  Description:  sets up the sub BG3 of the window, filled with character 0x5F.

  Original:     0x02325238
 *---------------------------------------------------------------------------*/
void popup_init_bg(void)
{
    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16,
                          GX_BG_SCRBASE_0x4000, GX_BG_CHARBASE_0x10000);
    MI_CpuFillFast(screen_get_buffer(), 0x005F005F, 0x600);
    DC_StoreRange(screen_get_buffer(), 0x600);
    screen_load(GX_PLANEMASK_BG3);
}

/*---------------------------------------------------------------------------*
  Name:         popup_move_cursor

  Description:  moves the Yes / No cursor toward the selection.

  Original:     0x02325284
 *---------------------------------------------------------------------------*/
void popup_move_cursor(void)
{
    if (sPopup.cursorX < fwPopupCursorX[sPopup.select])
    {
        sPopup.cursorX += 16;
    }
    else if (sPopup.cursorX > fwPopupCursorX[sPopup.select])
    {
        sPopup.cursorX -= 16;
    }
}
