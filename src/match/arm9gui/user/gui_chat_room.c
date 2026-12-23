/* nioufw-flags: -opt space -O2 */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_chat_room.c

  PictoChat chat room (mode 2): input of the drawing board, the keyboard and
  the buttons (send, copy, clear, pen / eraser, pen size, log scroll), the
  member message and error pop-ups. The pop-up texts drawn with a
  coordinate passed by value are in gui_chat_room_text.c (mwccarm b56).

  Original functions: 0x02365A04 .. 0x02366CC7 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O2 -opt space, NitroSDK 2.0 headers (-O2: room_draw_own_name
            needs the code of a unit built without the level-3 loop transformations).
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_chat_room.c --asm
 *---------------------------------------------------------------------------*/

#include "gui_chat.h"

/* pop-up states */
#define ROOM_IDLE           0
#define ROOM_MEMBER_OPEN    2           /* member message requested */
#define ROOM_MEMBER         3
#define ROOM_MEMBER_CLOSE   4
#define ROOM_ERROR_OPEN     5
#define ROOM_ERROR          6
#define ROOM_ERROR_CLOSE    7

#define BUTTON_NONE         (-1)
#define BUTTON_OK           17

/* member of the member bar (gui_chat_members.c) */
typedef struct ChatMember
{
    u16         name[11];               /* +0x00 */
    u16         msg[27];                /* +0x16 */
    u16         color;                  /* +0x4C */
}
ChatMember;

extern void     board_update_idle(ChatBoard *board);
extern void     board_type_char(ChatBoard *board, int key);
extern void     board_clear(ChatBoard *board);
extern void     board_transfer(ChatBoard *board);
extern void     board_pen_update(ChatBoard *board, int unused);
extern ChatMember *members_at(int x);
extern BOOL     repeat_counter_is_firing(GUIRepeat *rep);
extern void     repeat_counter_reset(GUIRepeat *rep);
extern void     repeat_counter_step(GUIRepeat *rep);
extern void     board_cycle_kana(ChatBoard *board);
extern void     repeat_counter_init_default(GUIRepeat *rep);
extern void     board_drop_char(ChatBoard *board, u16 character, int x, int y);
extern void     board_create(ChatBoard *board);
extern const u16 gui_chat_backdrop;     /* 0x023739A8 (gui_chat_log.c) */

/* GUI data (Part 5) */
extern FWRectTable gui_chat_room_rects; /* 0x023A4960: touch rectangles of the buttons */
extern FWCellTbl gui_chat_room_cell_tbl; /* 0x023A50CC: cells */
extern FWCellData gui_chat_obj_cells;   /* 0x023BD258: OBJ */
extern FWTextTable gui_chat_room_texts; /* 0x023A5F5C: text items */
extern u8 gui_chat_bg_chr[];            /* 0x023AFFA0: sub BG3 characters */
extern u8 gui_chat_bg_chr_end[];        /* 0x023B03A0 */
extern u8 gui_chat_room_scr[];          /* 0x023B8B20: sub BG0 screen */
extern u8 gui_chat_room_scr_end[];      /* 0x023B9320 */
extern u8 gui_chat_bg_pltt[];           /* 0x023BBD20: BG palettes */
extern u8 gui_chat_obj_pltt[];          /* 0x023BBF20: OBJ palettes */
extern u8       gui_kbd_pltt[];         /* 0x023BC120 */
extern u8 gui_chat_bg_pltt_end[];       /* 0x023BBF20 (end of the BG palettes) */
extern u8 gui_chat_obj_pltt_end[];      /* 0x023BC120 (end of the OBJ palettes) */

void            room_open_member_message(void);
void            room_update_popups(ChatRoom *room);
void            room_close_error(void);
void            room_error_input(void);
void            room_close_member(void);
void            room_member_input(void);
void            room_transfer_chars(void);
void            room_update(void);
void            room_draw_buttons(void);
int             room_button_cell(int id, BOOL dark);
void            room_draw_own_name(void);
void            room_input(ChatBoard *board);
void            room_scroll_down_jump(void);
void            room_scroll_down(void);
void            room_scroll_up_jump(void);
void            room_scroll_up(void);
void            room_pen_big(ChatBoard *board);
void            room_pen_small(ChatBoard *board);
void            room_tool_eraser(ChatBoard *board);
void            room_tool_pen(ChatBoard *board);
void            room_clear(ChatBoard *board);
void            room_copy(ChatBoard *board);
void            room_send(ChatBoard *board);
void            room_init_board(void);
void            room_init(void);
int             room_own_name_width(void);
BOOL            room_exit_requested(void);

static int      sSelect;                /* 0x0238038C: frames SELECT held */
static int      sRepeat;                /* 0x02380390 */
static u32      sHold;                  /* 0x02380394: L/R hold state */
ChatRoom        sRoom;                  /* 0x02380398 */
ChatBoard       sBoard;                 /* 0x023803B4 */
FWLabel         sOwnName;               /* 0x02380924 */
FWLabel         sErrorLabel;            /* 0x02380950 */
FWLabel         sMemberLabel;           /* 0x0238097C */
FWLabel         sLabel9a8;              /* 0x023809A8 */
static u16      sKbdScr[0x400];         /* 0x023809D4 */

/*---------------------------------------------------------------------------*
  Name:         room_open_member_message

  Description:  member touched in the member bar: shows its message.

  Original:     0x02365A04
 *---------------------------------------------------------------------------*/
void room_open_member_message(void)
{
    ChatMember *member = members_at(input_get_touch_x());

    if (member)
    {
        sRoom.member = member;
        sRoom.msg = member->msg;
        sRoom.color = member->color;
        sRoom.state = ROOM_MEMBER_OPEN;
    }
}

/*---------------------------------------------------------------------------*
  Name:         room_update_popups

  Description:  opens / closes the pop-ups.

  Original:     0x02365A34
 *---------------------------------------------------------------------------*/
void room_update_popups(ChatRoom *room)
{
    switch (room->state)
    {
    case ROOM_MEMBER_OPEN:
        room_open_member();
        room->state = ROOM_MEMBER;
        break;
    case ROOM_MEMBER_CLOSE:
        room_close_member();
        room->state = ROOM_IDLE;
        break;
    case ROOM_ERROR_OPEN:
        room_open_error();
        room->state = ROOM_ERROR;
        break;
    case ROOM_ERROR_CLOSE:
        room_close_error();
        room->state = 1;
        break;
    }
}

/*---------------------------------------------------------------------------*
  Name:         room_close_error

  Description:  closes the error pop-up.

  Original:     0x02365A88
 *---------------------------------------------------------------------------*/
void room_close_error(void)
{
    sRoom.button = BUTTON_NONE;
    MI_CpuClearFast(sBoard.popupChr, (u32)sBoard.size);
    chat_dim_outside_window(FALSE);
}

/*---------------------------------------------------------------------------*
  Name:         room_error_input

  Description:  error pop-up: OK button (power off in some errors).

  Original:     0x02365AB8
 *---------------------------------------------------------------------------*/
void room_error_input(void)
{
    int     hit = rect_table_hit_test(&gui_chat_room_rects, input_get_touch_x(), input_get_touch_y());

    switch (input_get_touch_state())
    {
    case 1:
        if (hit == BUTTON_OK)
        {
            sRoom.button = hit;
        }
        break;
    case 3:
        if (hit == sRoom.button && hit == BUTTON_OK)
        {
            if (net_error() == 2)
            {
                (void)PM_ForceToPowerOff();
            }
            else
            {
                sRoom.state = ROOM_ERROR_CLOSE;
            }
        }
        sRoom.button = BUTTON_NONE;
        break;
    }
    if (input_key_triggered(PAD_BUTTON_A))
    {
        if (net_error() == 2)
        {
            (void)PM_ForceToPowerOff();
        }
        else
        {
            sRoom.state = ROOM_ERROR_CLOSE;
        }
    }
    label_draw(&sErrorLabel, 0, 0, 0, 0);
    (void)obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 25,
                       room_button_cell(BUTTON_OK, TRUE));
    if (sRoom.state == ROOM_ERROR_CLOSE)
    {
        net_reset(1);
    }
}

/*---------------------------------------------------------------------------*
  Name:         room_close_member

  Description:  closes the member pop-up.

  Original:     0x02365CA8
 *---------------------------------------------------------------------------*/
void room_close_member(void)
{
    snd_play_se(40);
    member_load_pltt(settings_get_color());
    label_set_string(&sOwnName, settings_get_nickname());
    MI_CpuClearFast(sBoard.popupChr, (u32)sBoard.size);
    sRoom.button = BUTTON_NONE;
    chat_dim_outside_window(FALSE);
}

/*---------------------------------------------------------------------------*
  Name:         room_member_input

  Description:  member pop-up: OK button.

  Original:     0x02365CF4
 *---------------------------------------------------------------------------*/
void room_member_input(void)
{
    int     hit = rect_table_hit_test(&gui_chat_room_rects, input_get_touch_x(), input_get_touch_y());

    switch (input_get_touch_state())
    {
    case 1:
        if (hit == BUTTON_OK)
        {
            sRoom.button = hit;
        }
        break;
    case 3:
        if (hit == sRoom.button && hit == BUTTON_OK)
        {
            sRoom.state = ROOM_MEMBER_CLOSE;
        }
        sRoom.button = BUTTON_NONE;
        break;
    }
    if (input_key_triggered(PAD_BUTTON_A))
    {
        sRoom.state = ROOM_MEMBER_CLOSE;
    }
    label_draw(&sMemberLabel, 0, 0, 0, 0);
    (void)obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 25,
                       room_button_cell(BUTTON_OK, TRUE));
    room_draw_own_name();
}

/*---------------------------------------------------------------------------*
  Name:         room_transfer_chars

  Description:  transfers the board and the keyboard characters.

  Original:     0x02365EE8
 *---------------------------------------------------------------------------*/
void room_transfer_chars(void)
{
    board_transfer(&sBoard);
    GXS_LoadBG2Char(kbd_get_chr(), 0, (u32)kbd_chr_size());
}

/*---------------------------------------------------------------------------*
  Name:         room_update

  Description:  per frame (update of mode 2).

  Original:     0x02365F10
 *---------------------------------------------------------------------------*/
void room_update(void)
{
    ChatBoard *board = &sBoard;

    room_update_popups(&sRoom);
    if (chat_is_running() && sRoom.state == ROOM_IDLE && net_error())
    {
        sRoom.state = ROOM_ERROR_OPEN;
    }
    switch (sRoom.state)
    {
    case ROOM_IDLE:
        board_update_idle(board);
        room_input(board);
        kbd_update();
        board_type_char(board, kbd_get_char());
        break;
    case ROOM_MEMBER:
        room_member_input();
        break;
    case ROOM_ERROR:
        room_error_input();
        break;
    }
    if (sRoom.state == ROOM_IDLE)
    {
        room_draw_own_name();
    }
    members_draw();
    room_draw_buttons();
    if (sRoom.state == ROOM_IDLE && sRoom.button == BUTTON_NONE && !kbd_is_key_touched())
    {
        board_pen_update(board, 0);
    }
    if (sRoom.state == ROOM_IDLE)
    {
        MI_CpuCopyFast(board->penChr, board->composedChr, (u32)board->size);
        buffer_or(board->composedChr, board->textChr, board->size);
        MI_CpuCopyFast(board->composedChr, board->shown, (u32)board->size);
    }
    else
    {
        MI_CpuCopyFast(board->popupChr, board->shown, (u32)board->size);
    }
}

/*---------------------------------------------------------------------------*
  Name:         room_draw_buttons

  Description:  draws the cursor of the keyboard, the character being
                dragged and the buttons.

  Original:     0x02365FE8
 *---------------------------------------------------------------------------*/
void room_draw_buttons(void)
{
    u16     str[2];
    GUIPoint corner[4];
    int     pltt;

    kbd_get_cursor_corners(corner);
    if (kbd_get_pending())
    {
        str[0] = kbd_get_pending();
        str[1] = 0;
        label_set_string(&sLabel9a8, str);
        label_draw(&sLabel9a8, input_get_touch_x(), input_get_touch_y(), 0, 0);
    }
    (void)obj_draw_cell(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 29, corner[0].x,
                           corner[0].y);
    (void)obj_draw_cell(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 30, corner[1].x,
                           corner[1].y);
    (void)obj_draw_cell(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 31, corner[2].x,
                           corner[2].y);
    (void)obj_draw_cell(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 32, corner[3].x,
                           corner[3].y);
    if (net_can_send())
    {
        (void)obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 1,
                           room_button_cell(0, FALSE));
        (void)obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 2,
                           room_button_cell(0, FALSE));
    }
    (void)obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 0, room_button_cell(0, FALSE));
    (void)obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 3, room_button_cell(1, FALSE));
    (void)obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 4, room_button_cell(2, FALSE));
    (void)obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 17,
                       room_button_cell(14, FALSE));
    (void)obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 5, room_button_cell(3, FALSE));
    (void)obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 6, room_button_cell(4, FALSE));
    if (sBoard.tool == CHAT_TOOL_PEN)
    {
        pltt = 6;
    }
    else
    {
        pltt = 0;
    }
    (void)obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 7, pltt);
    if (sBoard.tool == CHAT_TOOL_ERASER)
    {
        pltt = 6;
    }
    else
    {
        pltt = 0;
    }
    (void)obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 8, pltt);
    if (sBoard.penSize == 0)
    {
        pltt = 6;
    }
    else
    {
        pltt = 0;
    }
    (void)obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 10, pltt);
    if (sBoard.penSize == 1)
    {
        pltt = 6;
    }
    else
    {
        pltt = 0;
    }
    (void)obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 9, pltt);
    {
        int     shiftedY[3] = { 17, 17, -34 };
        int     noShift[3] = { 0, 0, 0 };
        int    *tabY;
        int     tabPltt;

        if (FW_CONFIG_OPTION.language == 0)
        {
            tabY = shiftedY;
        }
        else
        {
            tabY = noShift;
        }
        if (kbd_get_page() == 0)
        {
            tabPltt = 6;
        }
        else
        {
            tabPltt = 0;
        }
        (void)obj_draw_cell_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 11, 0, tabY[0], tabPltt);
        if (kbd_get_page() == 2)
        {
            tabPltt = 6;
        }
        else
        {
            tabPltt = 0;
        }
        (void)obj_draw_cell_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 12, 0, tabY[1], tabPltt);
        if (kbd_get_page() == 1)
        {
            tabPltt = 6;
        }
        else
        {
            tabPltt = 0;
        }
        (void)obj_draw_cell_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 13, 0, tabY[2], tabPltt);
    }
    if (kbd_get_page() == 3)
    {
        pltt = 6;
    }
    else
    {
        pltt = 0;
    }
    (void)obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 14, pltt);
    if (kbd_get_page() == 4)
    {
        pltt = 6;
    }
    else
    {
        pltt = 0;
    }
    (void)obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 15, pltt);
    (void)obj_draw_cell_origin_pltt_prio(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 16, 6, 3);
    (void)obj_draw_cell_origin_mode(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 16, 2);
    (void)obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 27, 0);
    (void)obj_draw_cell_origin_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 28, 0);
}

/*---------------------------------------------------------------------------*
  Name:         room_button_cell

  Description:  cell variant of a button (normal, pressed, pen out).

  Original:     0x02366348
 *---------------------------------------------------------------------------*/
int room_button_cell(int id, BOOL dark)
{
    int     normal;
    int     pressed;
    int     out;

    if (dark)
    {
        normal = 6;
        pressed = 7;
        out = 0;
    }
    else
    {
        normal = 0;
        pressed = 6;
        out = 7;
    }
    if (input_is_touching() && sRoom.button != BUTTON_NONE)
    {
        if (id == rect_table_hit_test(&gui_chat_room_rects, input_get_touch_x(), input_get_touch_y()))
        {
            return pressed;
        }
        if (sRoom.button == id)
        {
            return out;
        }
    }
    return normal;
}

/*---------------------------------------------------------------------------*
  Name:         room_draw_own_name

  Description:  own name box.

  Original:     0x023663B0
 *---------------------------------------------------------------------------*/
void room_draw_own_name(void)
{
    int     cell[3] = { 19, 20, 18 };
    u32     i;

    sOwnName.pltt = 6;
    label_draw(&sOwnName, 0, 0, 0, 0);
    for (i = 0; i < 3; i++)
    {
        int     x;

        if ((int)sOwnName.w <= 50)
        {
            x = 0;
        }
        else
        {
            x = (int)i * (sOwnName.w - 50) / 2;
        }
        (void)obj_draw_cell_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, cell[i], x, 0,
                           room_button_cell(15, TRUE));
    }
}

/*---------------------------------------------------------------------------*
  Name:         room_input

  Description:  input of the chat room: buttons (touch, repeat of the scroll
                buttons), pad, L/R, SELECT (hold: clear, press: copy), START
                (send).

  Original:     0x02366438
 *---------------------------------------------------------------------------*/
void room_input(ChatBoard *board)
{
    int     hit = rect_table_hit_test(&gui_chat_room_rects, input_get_touch_x(), input_get_touch_y());

    if (input_get_touch_state() == 1)
    {
        switch (hit)
        {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            sRoom.button = hit;
            break;
        case 15:
            if (input_get_touch_x() <= room_own_name_width() + 23)
            {
                sRoom.button = hit;
            }
            break;
        }
        switch (hit)
        {
        case 5:
            room_tool_pen(board);
            break;
        case 6:
            room_tool_eraser(board);
            break;
        case 8:
            room_pen_small(board);
            break;
        case 7:
            room_pen_big(board);
            break;
        case 3:
            room_scroll_up();
            break;
        case 4:
            room_scroll_down();
            break;
        case 19:
            room_open_member_message();
            break;
        }
    }
    else if (repeat_counter_is_firing(&sRoom.rep) && hit == sRoom.button)
    {
        switch (hit)
        {
        case 3:
            room_scroll_up();
            break;
        case 4:
            room_scroll_down();
            break;
        }
        repeat_counter_step(&sRoom.rep);
    }
    else if (input_is_touching() && hit != sRoom.button)
    {
        repeat_counter_reset(&sRoom.rep);
    }
    else if (input_is_touching() && hit == sRoom.button)
    {
        repeat_counter_step(&sRoom.rep);
    }
    else if (input_get_touch_state() == 3 && hit == sRoom.button)
    {
        switch (hit)
        {
        case 0:
            room_send(board);
            break;
        case 1:
            room_copy(board);
            break;
        case 2:
            room_clear(board);
            break;
        case 9:
            kbd_select_tab(0);
            break;
        case 10:
            kbd_select_tab(1);
            break;
        case 11:
            kbd_select_tab(2);
            break;
        case 12:
            kbd_select_tab(3);
            break;
        case 13:
            kbd_select_tab(4);
            break;
        case 14:
            sRoom.state = 1;
            break;
        case 15:
            sRoom.member = (void *)settings_get_nickname();
            sRoom.msg = settings_copy_message();
            sRoom.color = settings_get_color();
            sRoom.state = ROOM_MEMBER_OPEN;
            break;
        }
    }
    if (input_get_touch_state() == 3)
    {
        sRoom.button = BUTTON_NONE;
        repeat_counter_reset(&sRoom.rep);
    }
    {
        u16     hold;
        int     trg;

        trg = repeat_get_keys();
        hold = (u16)input_key_held(PAD_BUTTON_L | PAD_BUTTON_R);

        if (trg & PAD_BUTTON_A)
        {
            kbd_press_cursor_key();
        }
        else if (trg & PAD_BUTTON_X)
        {
            if (kbd_get_page() == 1)
            {
                board_cycle_kana(&sBoard);
            }
        }
        else if (trg & PAD_BUTTON_Y)
        {
            kbd_next_page();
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
                if (trg & PAD_BUTTON_L)
                {
                    room_scroll_down();
                }
                else if (trg & PAD_BUTTON_R)
                {
                    room_scroll_up();
                }
            }
        }
        else if (trg & PAD_BUTTON_START)
        {
            room_send(&sBoard);
        }
        else if (hold == 0)
        {
            sHold = 0;
            sRepeat = 0;
        }
    }
    if (input_key_triggered(PAD_BUTTON_SELECT))
    {
        sSelect = 0;
    }
    else if (input_key_held(PAD_BUTTON_SELECT))
    {
        if (sSelect < 30)
        {
            if (++sSelect == 30)
            {
                room_clear(&sBoard);
            }
        }
    }
    else if (input_key_released(PAD_BUTTON_SELECT))
    {
        if (sSelect < 30)
        {
            room_copy(&sBoard);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         room_scroll_down_jump .. room_scroll_up

  Description:  log scroll buttons (up / down, one message or all).

  Original:     0x02366800, 0x02366850, 0x023668A0, 0x023668F0
 *---------------------------------------------------------------------------*/
void room_scroll_down_jump(void)
{
    if (log_view_step(8, TRUE))
    {
        snd_play_se(12);
        rumble_pattern_start(0, 1);
    }
    else if (input_get_touch_state() == 1 && rect_table_hit_test(&gui_chat_room_rects, input_get_touch_x(), input_get_touch_y()) == 4)
    {
        snd_play_se(15);
    }
}

void room_scroll_down(void)
{
    if (log_view_step(8, FALSE))
    {
        snd_play_se(12);
        rumble_pattern_start(0, 1);
    }
    else if (input_get_touch_state() == 1 && rect_table_hit_test(&gui_chat_room_rects, input_get_touch_x(), input_get_touch_y()) == 4)
    {
        snd_play_se(15);
    }
}

void room_scroll_up_jump(void)
{
    if (log_view_step(-8, TRUE))
    {
        snd_play_se(12);
        rumble_pattern_start(0, 1);
    }
    else if (input_get_touch_state() == 1 && rect_table_hit_test(&gui_chat_room_rects, input_get_touch_x(), input_get_touch_y()) == 3)
    {
        snd_play_se(15);
    }
}

void room_scroll_up(void)
{
    if (log_view_step(-8, FALSE))
    {
        snd_play_se(12);
        rumble_pattern_start(0, 1);
    }
    else if (input_get_touch_state() == 1 && rect_table_hit_test(&gui_chat_room_rects, input_get_touch_x(), input_get_touch_y()) == 3)
    {
        snd_play_se(15);
    }
}

/*---------------------------------------------------------------------------*
  Name:         room_pen_big .. room_tool_pen

  Description:  pen size (big / small) and tool (eraser / pen) buttons.

  Original:     0x02366940, 0x0236695C, 0x02366974, 0x02366990
 *---------------------------------------------------------------------------*/
void room_pen_big(ChatBoard *board)
{
    board->penSize = 1;
    snd_play_se(19);
}

void room_pen_small(ChatBoard *board)
{
    board->penSize = 0;
    snd_play_se(18);
}

void room_tool_eraser(ChatBoard *board)
{
    board->tool = CHAT_TOOL_ERASER;
    snd_play_se(17);
}

void room_tool_pen(ChatBoard *board)
{
    board->tool = CHAT_TOOL_PEN;
    snd_play_se(16);
}

/*---------------------------------------------------------------------------*
  Name:         room_clear, room_copy, room_send

  Description:  clear, copy (message at the top of the log), send buttons.

  Original:     0x023669AC, 0x023669E4, 0x02366A10
 *---------------------------------------------------------------------------*/
void room_clear(ChatBoard *board)
{
    int     pages;

    if (board_used_pages((u8 *)board->composedChr, &pages, TRUE))
    {
        snd_play_se(4);
        rumble_pattern_start(3, 1);
    }
    else
    {
        snd_play_se(15);
    }
    board_clear(board);
}

void room_copy(ChatBoard *board)
{
    if (log_copy_top_message((u8 *)board->penChr))
    {
        snd_play_se(5);
        rumble_pattern_start(1, 1);
    }
    else
    {
        snd_play_se(15);
    }
}

void room_send(ChatBoard *board)
{
    int     pages;
    u8     *chr = board_used_pages((u8 *)board->composedChr, &pages, TRUE);

    if (net_can_send() && chr)
    {
        int     size = pages << 11;

        log_add_message(chr, (u32)size, settings_get_color(), settings_get_nickname());
        log_view_newest();
        net_send_drawing(chr, size);
        board_clear(board);
        snd_play_se(3);
        rumble_pattern_start(1, 1);
    }
    else
    {
        snd_play_se(15);
    }
}

/*---------------------------------------------------------------------------*
  Name:         room_init_board

  Description:  entry of the chat room (board, keyboard, sub BG2/BG3).

  Original:     0x02366A78
 *---------------------------------------------------------------------------*/
void room_init_board(void)
{
    board_create(&sBoard);
    board_init_screen();
    board_transfer(&sBoard);
    kbd_setup(22, 96, 0);
    kbd_set_release_callback((KbdReleaseCallback)board_drop_char, &sBoard);
    GXS_LoadBG2Char(kbd_get_chr(), 0, (u32)kbd_chr_size());
    kbd_build_screen(sKbdScr, 10, 0);
    GXS_LoadBG2Scr(sKbdScr, 0, sizeof(sKbdScr));
    GXS_LoadBG3Char(gui_chat_bg_chr, 0, (u32)(gui_chat_bg_chr_end - gui_chat_bg_chr));
    MI_CpuFill16(G2S_GetBG3ScrPtr(), 0x7019, 0x800);
    GXS_LoadBGPltt(gui_chat_bg_pltt, 0, (u32)(gui_chat_bg_pltt_end - gui_chat_bg_pltt));
    GXS_LoadBGPltt(&gui_chat_backdrop, 0, 2);
}

/*---------------------------------------------------------------------------*
  Name:         room_init

  Description:  creation of mode 2 (sub screen, labels, member bar).

  Original:     0x02366B2C
 *---------------------------------------------------------------------------*/
void room_init(void)
{
    MI_CpuClearFast(&sRoom, sizeof(sRoom));
    sRoom.button = BUTTON_NONE;
    repeat_counter_init_default(&sRoom.rep);
    GXS_LoadOBJPltt(gui_chat_obj_pltt, 0, (u32)(gui_chat_obj_pltt_end - gui_chat_obj_pltt));
    member_load_pltt(settings_get_color());
    GXS_LoadBGPltt(gui_chat_bg_pltt, 0, (u32)(gui_chat_bg_pltt_end - gui_chat_bg_pltt));
    GXS_LoadBGPltt(&gui_chat_backdrop, 0, 2);
    GXS_LoadBGPltt(gui_kbd_pltt + settings_get_color() * 32, 0x140, 32);
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000,
                      GX_BG_CHARBASE_0x04000, GX_BG_EXTPLTT_01);
    GXS_LoadBG0Scr(gui_chat_room_scr, 0, (u32)(gui_chat_room_scr_end - gui_chat_room_scr));
    G2S_SetBG0Offset(0, 0);
    obj_reset_mgr(obj_get_sub_mgr());
    obj_load_cell_chars(obj_get_sub_mgr(), &gui_chat_obj_cells);
    label_list_init(label_get_sub_list(), obj_get_sub_mgr()->chrOffset);
    label_add_item(label_get_sub_list(), &sOwnName, &gui_chat_room_texts, 0);
    label_set_string(&sOwnName, settings_get_nickname());
    label_add_text(label_get_sub_list(), &sErrorLabel, &gui_chat_room_texts, 3);
    label_set_string(&sErrorLabel, msg_get(34));
    label_add_text(label_get_sub_list(), &sMemberLabel, &gui_chat_room_texts, 3);
    label_add_item(label_get_sub_list(), &sLabel9a8, &gui_chat_room_texts, 5);
    members_init();
    board_set_offsets();
    board_clear(&sBoard);
}

/*---------------------------------------------------------------------------*
  Name:         room_own_name_width

  Description:  width of the own name box.

  Original:     0x02366C8C
 *---------------------------------------------------------------------------*/
int room_own_name_width(void)
{
    int     x;

    if ((int)sOwnName.w <= 50)
    {
        x = 0;
    }
    else
    {
        x = (sOwnName.w - 50) * 2 / 2;
    }
    return x + 55;
}

/*---------------------------------------------------------------------------*
  Name:         room_exit_requested

  Description:  TRUE when the user left the room.

  Original:     0x02366CB4
 *---------------------------------------------------------------------------*/
BOOL room_exit_requested(void)
{
    if (sRoom.state == 1)
    {
        return TRUE;
    }
    return FALSE;
}
