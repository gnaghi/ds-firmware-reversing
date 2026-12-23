/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_chat_rooms.c

  Mode 1 of the application loop at 0x02363B68: the PictoChat room list
  (rooms A to D with their number of members "n/16", pad / touch cursor,
  L/R buttons, side buttons, power-off and error pop-ups) and its fades.

  Original functions: 0x023623E0 .. 0x02362E47 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_chat_rooms.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

#define ROOM_COUNT          4
#define ROOM_FADE_FRAMES    16
#define ROOM_FADE_HALF      8

/* smoothed cursor (fx32 positions) */
typedef struct RoomCursor
{
    fx32        target;                 /* +0x00 */
    fx32        pos;                    /* +0x04 */
}
RoomCursor;


/* 0x0237C680, 48 bytes */
typedef struct RoomMain
{
    int         count;                  /* +0x00: fade frame */
    int         scroll;                 /* +0x04: y of the title */
    int         selected;               /* +0x08: a room was chosen */
    int         cursor;                 /* +0x0C: room under the cursor */
    int         timer;                  /* +0x10 */
    int         scan;                   /* +0x14: room scanned next */
    int         mode;                   /* +0x18: pop-up (0 none) */
    RoomCursor  cur;                    /* +0x1C */
    FWTouch      touch;                  /* +0x24 */
}
RoomMain;

/* one room, 100 bytes */
typedef struct Room
{
    FWLabel     name;                   /* +0x00 */
    FWLabel     members;                /* +0x2C: "n/16" */
    int         rect;                   /* +0x58: touch rectangle */
    int         cell;                   /* +0x5C: button cell */
    int         icon;                   /* +0x60: cell of the room icon, 0 none */
}
Room;


extern u16     *wcscpy(u16 *dst, const u16 *src);
extern u16     *wcscat(u16 *dst, const u16 *src);
extern void    *wm_find_room_parent(int room);
extern void     wm_enter_room(int room, int b);

/* GUI data (Part 5) */
extern FWRectTable gui_chat_rooms_rects; /* 0x023A49E0: touch rectangles */
extern FWCellTbl gui_chat_rooms_cell_tbl; /* 0x023A5294: cells */
extern FWTextTable gui_chat_rooms_texts; /* 0x023A602C: texts */
extern u8 gui_obj_pltt[];               /* 0x023BC320: OBJ palettes */
extern u8 gui_obj_pltt_menu[];          /* 0x023BC520 */
extern u8 gui_color_pltt[];             /* 0x023BC720: OBJ palettes of the favorite colors */
extern FWCellData gui_obj_cells;        /* 0x023C0ED8: OBJ */

u16             rooms_fade_out_coef(int step, int count);
u16             rooms_fade_in_coef(int step, int count);
void            rooms_draw(void);
void            rooms_update_bar(void);
void            rooms_input(void);
void            rooms_bar_join_texts(void);
void            rooms_bar_yes_no_texts(void);
void            rooms_bar_end_texts(void);
void            rooms_list_input(void);
void            rooms_check_errors(void);
void            rooms_update_members(void);
int             rooms_cursor_y(RoomCursor *cur);
void            rooms_cursor_step(RoomCursor *cur);
void            rooms_cursor_set(RoomCursor *cur, int index);
void            rooms_cursor_reset(RoomCursor *cur);
int             chat_rooms_run(void);
BOOL            chat_rooms_leave(void);
BOOL            chat_rooms_enter(void);
void            rooms_ask_end(void);
void            chat_rooms_init(void);

static u32      sHold;                  /* 0x0237C648: L/R hold state */
static int      sRepeat;                /* 0x0237C64C */
static int      sFade;                  /* 0x0237C650 */
static FWLabel  sTitle;                 /* 0x0237C654 */
static RoomMain sMain;                  /* 0x0237C680 */
static Room     sRooms[ROOM_COUNT];     /* 0x0237C6B0 */

static const u16 sMembersMax[] = { '/', '1', '6', 0 };          /* 0x02373994 */
static const u16 sMembersNone[] = { '0', '/', '1', '6', 0 };    /* 0x0237399C */

/*---------------------------------------------------------------------------*
  Name:         rooms_fade_out_coef, rooms_fade_in_coef

  Description:  blend coefficients at step t of n (decreasing, increasing).

  Original:     0x023623E0, 0x023623F8
 *---------------------------------------------------------------------------*/
u16 rooms_fade_out_coef(int step, int count)
{
    return (u16)((count - step) * 16 / count);
}

u16 rooms_fade_in_coef(int step, int count)
{
    return (u16)(step * 16 / count);
}

/*---------------------------------------------------------------------------*
  Name:         rooms_draw

  Description:  draws the room list.

  Original:     0x0236240C
 *---------------------------------------------------------------------------*/
void rooms_draw(void)
{
    int     i;

    log_transfer_rows();
    label_draw(&sTitle, 0, sMain.scroll, 0, 0);
    bar_draw();
    popup_draw();
    obj_draw_cell(obj_get_sub_mgr(), &gui_obj_cells, &gui_chat_rooms_cell_tbl, 12, 0,
                     rooms_cursor_y(&sMain.cur));
    for (i = 0; i < ROOM_COUNT; i++)
    {
        Room   *room = &sRooms[i];
        int     roomOffset = i * (int)sizeof(Room);
        int     pltt;

        switch (touch_get_state(&sMain.touch, room->rect))
        {
        case -1:
            pltt = 2;
            break;
        case 1:
            pltt = 3;
            break;
        case 2:
            pltt = 4;
            break;
        default:
            pltt = 2;
            break;
        }
        label_draw(&((Room *)((u8 *)sRooms + roomOffset))->name, 0, 0, 0, 0);
        if (room->icon)
        {
            obj_draw_cell(obj_get_sub_mgr(), &gui_obj_cells, &gui_chat_rooms_cell_tbl, room->icon,
                             0, i * 32);
        }
        label_draw(&room->members, 0, 0, 0, 0);
        obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_obj_cells, &gui_chat_rooms_cell_tbl, room->cell, pltt);
        obj_draw_cell_pltt(obj_get_sub_mgr(), &gui_obj_cells, &gui_chat_rooms_cell_tbl, 0, 0, i * 32, pltt);
    }
    log_update();
}

/*---------------------------------------------------------------------------*
  Name:         rooms_update_bar

  Description:  updates the button bar and the message window.

  Original:     0x02362520
 *---------------------------------------------------------------------------*/
void rooms_update_bar(void)
{
    bar_update();
    popup_update();
}

/*---------------------------------------------------------------------------*
  Name:         rooms_input

  Description:  input of the list or of the pop-up shown.

  Original:     0x02362534
 *---------------------------------------------------------------------------*/
void rooms_input(void)
{
    switch (sMain.mode)
    {
    case 0:
        rooms_list_input();
        break;
    case 1:
        if (bar_button_pushed(0))
        {
            PM_ForceToPowerOff();
        }
        else if (bar_button_pushed(1))
        {
            snd_play_se(32);
            sMain.mode = 0;
            popup_close();
            rooms_bar_join_texts();
        }
        break;
    case 2:
    case 4:
        if (bar_button_pushed(0))
        {
            snd_play_se(26);
            sMain.mode = 0;
            popup_close();
            rooms_bar_join_texts();
            wm_stop();
        }
        break;
    case 3:
        if (bar_button_pushed(0))
        {
            PM_ForceToPowerOff();
        }
        break;
    case 5:
        if (!popup_is_open())
        {
            popup_open(70, 1);
            rooms_bar_end_texts();
        }
        if (bar_button_pushed(0))
        {
            wm_restart();
            sMain.mode = 0;
            popup_close();
            snd_play_se(26);
            rooms_bar_join_texts();
            snd_play_se(26);
        }
        else if (bar_button_pushed(1))
        {
            sMain.mode = 6;
            popup_close();
            bar_hide_ok();
            bar_hide_back();
            snd_play_se(26);
        }
        break;
    case 6:
        if (!popup_is_open())
        {
            popup_open(72, 1);
            rooms_bar_yes_no_texts();
        }
        if (bar_button_pushed(0))
        {
            snd_play_se(27);
            PM_ForceToPowerOff();
        }
        else if (bar_button_pushed(1))
        {
            sMain.mode = 5;
            popup_close();
            bar_hide_ok();
            bar_hide_back();
            snd_play_se(26);
        }
        break;
    }
}

/*---------------------------------------------------------------------------*
  Name:         rooms_bar_join_texts, rooms_bar_yes_no_texts, rooms_bar_end_texts

  Description:  texts of the side buttons.

  Original:     0x02362680, 0x023626A4, 0x023626C8
 *---------------------------------------------------------------------------*/
void rooms_bar_join_texts(void)
{
    bar_set_button_text(33, 0);
    bar_set_button_text(42, 1);
    bar_show_ok();
    bar_show_back();
}

void rooms_bar_yes_no_texts(void)
{
    bar_set_button_text(37, 0);
    bar_set_button_text(39, 1);
    bar_show_ok();
    bar_show_back();
}

void rooms_bar_end_texts(void)
{
    bar_set_button_text(37, 0);
    bar_set_button_text(41, 1);
    bar_show_ok();
    bar_show_back();
}

/*---------------------------------------------------------------------------*
  Name:         rooms_list_input

  Description:  input of the room list: pad up/down, L/R (held: repeat),
                touch, side buttons.

  Original:     0x023626EC
 *---------------------------------------------------------------------------*/
void rooms_list_input(void)
{
    u16     hold;
    int     keys;
    int     i;

    keys = repeat_get_keys();
    hold = (u16)input_key_held(PAD_BUTTON_L | PAD_BUTTON_R);

    if (keys & PAD_KEY_UP)
    {
        if (sMain.cursor > 0)
        {
            sMain.cursor--;
            rooms_cursor_set(&sMain.cur, sMain.cursor);
        }
    }
    else if (keys & PAD_KEY_DOWN)
    {
        if (sMain.cursor < ROOM_COUNT - 1)
        {
            sMain.cursor++;
            rooms_cursor_set(&sMain.cur, sMain.cursor);
        }
    }
    else if (hold)
    {
        if (sHold == 0)
        {
            if ((hold & PAD_BUTTON_L) && !(hold & PAD_BUTTON_R))
            {
                sHold = 1;
            }
            else if ((hold & PAD_BUTTON_R) && !(hold & PAD_BUTTON_L))
            {
                sHold = 2;
            }
        }
        else if (sHold == 1 || sHold == 3)
        {
            if (hold & PAD_BUTTON_R)
            {
                sHold = 3;
                sRepeat = (sRepeat + 1) % 10;
                if (sRepeat == 0)
                {
                    room_scroll_down_jump();
                }
            }
            if (!(hold & PAD_BUTTON_L))
            {
                sHold = 0;
            }
        }
        else if (sHold == 2 || sHold == 4)
        {
            if (hold & PAD_BUTTON_L)
            {
                sHold = 4;
                sRepeat = (sRepeat + 1) % 10;
                if (sRepeat == 0)
                {
                    room_scroll_up_jump();
                }
            }
            if (!(hold & PAD_BUTTON_R))
            {
                sHold = 0;
            }
        }
        if (sHold <= 2)
        {
            if (keys & PAD_BUTTON_L)
            {
                room_scroll_down();
            }
            else if (keys & PAD_BUTTON_R)
            {
                room_scroll_up();
            }
        }
    }
    else if (hold == 0)
    {
        sHold = 0;
        sRepeat = 0;
    }
    for (i = 0; i < ROOM_COUNT; i++)
    {
        if (touch_clicked(&sMain.touch, sRooms[i].rect))
        {
            sMain.selected = 1;
            sMain.cursor = i;
        }
    }
    if (bar_button_pushed(0))
    {
        sMain.selected = 1;
    }
    else if (bar_button_pushed(1))
    {
        snd_play_se(26);
        sMain.mode = 1;
        popup_open(72, 1);
        bar_set_button_text(37, 0);
        bar_set_button_text(39, 1);
    }
}

/*---------------------------------------------------------------------------*
  Name:         rooms_check_errors

  Description:  error pop-ups of the wireless state.

  Original:     0x023628BC
 *---------------------------------------------------------------------------*/
void rooms_check_errors(void)
{
    u16     text[128];

    if (sMain.mode != 2 && sMain.mode != 4 && sMain.mode != 3)
    {
        switch (wm_get_state())
        {
        case 12:
            sMain.mode = 2;
            popup_open(59, 1);
            bar_set_button_text(34, 0);
            bar_hide_back();
            break;
        case 13:
            sMain.mode = 4;
            {
                int    *room = chat_get_room();

                net_text_room_full(text, *room);
            }
            popup_open_string(60, 1, text);
            bar_set_button_text(34, 0);
            bar_hide_back();
            break;
        case 14:
            sMain.mode = 3;
            popup_open(61, 1);
            bar_set_button_text(34, 0);
            bar_hide_back();
            break;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         rooms_update_members

  Description:  members of the rooms.

  Original:     0x02362950
 *---------------------------------------------------------------------------*/
void rooms_update_members(void)
{
    u16     text[8];
    int     i;

    if (wm_get_state() == 1)
    {
        sMain.timer++;
        sMain.timer = 0;
        wm_start_search(sMain.scan, 0, 0, 1000);
        sMain.scan++;
        sMain.scan %= ROOM_COUNT;
        for (i = 0; i < ROOM_COUNT; i++)
        {
            void   *info = wm_find_room_parent(i);

            if (info)
            {
                Room   *room = &sRooms[i];

                room->icon = net_link_icon(wm_room_signal_level(info)) + 8;
                str_put_number(text, wm_room_member_count(info));
                wcscat(text, sMembersMax);
                label_set_string(&room->members, text);
            }
            else
            {
                Room   *room = &sRooms[i];

                room->icon = 0;
                wcscpy(text, sMembersNone);
                label_set_string(&room->members, text);
            }
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         rooms_cursor_y, rooms_cursor_step, rooms_cursor_set, rooms_cursor_reset

  Description:  smoothed cursor (position, step, target, reset).

  Original:     0x02362A0C, 0x02362A14, 0x02362A30, 0x02362A40
 *---------------------------------------------------------------------------*/
int rooms_cursor_y(RoomCursor *cur)
{
    return cur->pos >> FX32_SHIFT;
}

void rooms_cursor_step(RoomCursor *cur)
{
    cur->pos = (cur->pos * 8 + cur->target * 2) / 10;
}

void rooms_cursor_set(RoomCursor *cur, int index)
{
    cur->target = index << 17;
    snd_play_se(29);
}

void rooms_cursor_reset(RoomCursor *cur)
{
    MI_CpuFill8(cur, 0, sizeof(RoomCursor));
}

/*---------------------------------------------------------------------------*
  Name:         chat_rooms_run

  Description:  per frame.

  Returns:      2 when a room was entered, else 0

  Original:     0x02362A4C
 *---------------------------------------------------------------------------*/
int chat_rooms_run(void)
{
    rooms_check_errors();
    rooms_update_members();
    rooms_input();
    rooms_update_bar();
    rooms_draw();
    if (sMain.mode == 0)
    {
        touch_update(&sMain.touch, &gui_chat_rooms_rects);
    }
    rooms_cursor_step(&sMain.cur);
    if (sMain.selected && wm_get_state() >= 1)
    {
        snd_play_se(27);
        *chat_get_room() = sMain.cursor;
        wm_stop_scan();
        wm_enter_room(sMain.cursor, 0);
        sMain.count = 0;
        return 2;
    }
    return 0;
}

/*---------------------------------------------------------------------------*
  Name:         chat_rooms_leave

  Description:  fade out of the list.

  Original:     0x02362ACC
 *---------------------------------------------------------------------------*/
BOOL chat_rooms_leave(void)
{
    if (sMain.count < ROOM_FADE_FRAMES)
    {
        sMain.count++;
    }
    G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_OBJ,
                      GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 |
                      GX_BLEND_PLANEMASK_BG3, rooms_fade_out_coef(sMain.count, ROOM_FADE_FRAMES),
                      rooms_fade_in_coef(sMain.count, ROOM_FADE_FRAMES));
    rooms_update_bar();
    rooms_draw();
    if (sMain.count == ROOM_FADE_FRAMES)
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         chat_rooms_enter

  Description:  fade in of the list (title slides down).

  Original:     0x02362B28
 *---------------------------------------------------------------------------*/
BOOL chat_rooms_enter(void)
{
    int     y = (++sMain.count + 6) * 3 / 2 - 24;

    if (y > 0)
    {
        y = 0;
    }
    sMain.scroll = y;
    if (sFade < ROOM_FADE_FRAMES)
    {
        if (++sFade < ROOM_FADE_HALF)
        {
            GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3);
            GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG3);
            G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3,
                             GX_BLEND_PLANEMASK_BG0, rooms_fade_in_coef(sFade, ROOM_FADE_HALF),
                             rooms_fade_out_coef(sFade, ROOM_FADE_HALF));
            G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_BG3, GX_BLEND_PLANEMASK_BG0, rooms_fade_in_coef(sFade, ROOM_FADE_HALF),
                              rooms_fade_out_coef(sFade, ROOM_FADE_HALF));
        }
        else
        {
            int     step = sFade - ROOM_FADE_HALF;

            GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 |
                               GX_PLANEMASK_OBJ);
            GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
            G2_SetBlendAlpha(GX_BLEND_PLANEMASK_OBJ,
                             GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3,
                             rooms_fade_in_coef(step, ROOM_FADE_HALF), rooms_fade_out_coef(step, ROOM_FADE_HALF));
            G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_OBJ, GX_BLEND_PLANEMASK_BG3, rooms_fade_in_coef(step, ROOM_FADE_HALF),
                              rooms_fade_out_coef(step, ROOM_FADE_HALF));
        }
        if (sFade == ROOM_FADE_FRAMES)
        {
            snd_restart_capture();
        }
    }
    else
    {
        GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 |
                           GX_PLANEMASK_OBJ);
        GXS_SetVisiblePlane(GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
        G2S_SetBlendAlpha(GX_BLEND_PLANEMASK_OBJ,
                          GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 |
                          GX_BLEND_PLANEMASK_BG3, rooms_fade_in_coef(sMain.count, ROOM_FADE_FRAMES),
                          rooms_fade_out_coef(sMain.count, ROOM_FADE_FRAMES));
    }
    rooms_update_bar();
    rooms_draw();
    if (sFade == ROOM_FADE_FRAMES && sMain.count == ROOM_FADE_FRAMES)
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         rooms_ask_end

  Description:  "end PictoChat?" pop-up.

  Original:     0x02362CBC
 *---------------------------------------------------------------------------*/
void rooms_ask_end(void)
{
    sMain.mode = 5;
    popup_close();
}

/*---------------------------------------------------------------------------*
  Name:         chat_rooms_init

  Description:  entry of mode 1.

  Original:     0x02362CD0
 *---------------------------------------------------------------------------*/
void chat_rooms_init(void)
{
    GXS_LoadOBJPltt(gui_obj_pltt, 0, (u32)(gui_obj_pltt_menu - gui_obj_pltt));
    GXS_LoadOBJPltt(gui_color_pltt + FW_CONFIG->ncd.owner.favoriteColor * 32, 0x1E0, 32);
    popup_reset();
    bar_setup(33, 42, 6);
    bar_hide();
    obj_reset_mgr(obj_get_sub_mgr());
    obj_load_cell_chars(obj_get_sub_mgr(), &gui_obj_cells);
    label_list_init(label_get_sub_list(), obj_get_sub_mgr()->chrOffset);
    bar_init_labels(label_get_sub_list());
    popup_init_labels(label_get_sub_list());
    label_add_text(label_get_sub_list(), &sTitle, &gui_chat_rooms_texts, 15);
    {
        int     textId[ROOM_COUNT] = { 11, 12, 13, 14 };
        int     index[ROOM_COUNT] = { 1, 3, 5, 7 };
        int     rect[ROOM_COUNT] = { 0, 1, 2, 3 };
        int     cell[ROOM_COUNT] = { 1, 3, 5, 7 };
        int     i;

        MI_CpuFill8(sRooms, 0, sizeof(sRooms));
        for (i = 0; i < ROOM_COUNT; i++)
        {
            label_add_text(label_get_sub_list(), &sRooms[i].name, &gui_chat_rooms_texts, textId[i]);
            label_add_item(label_get_sub_list(), &sRooms[i].members, &gui_chat_rooms_texts, index[i]);
            label_set_string(&sRooms[i].members, sMembersNone);
            sRooms[i].rect = rect[i];
            sRooms[i].cell = cell[i];
            sRooms[i].icon = 0;
        }
    }
    MI_CpuFill8(&sMain, 0, sizeof(sMain));
    touch_reset(&sMain.touch);
    rooms_cursor_reset(&sMain.cur);
    sMain.mode = 0;
}

