/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_chat_draw.c

  PictoChat drawing board: buffers, pen and eraser (one dot or a square
  brush, lines between the touch samples), scroll of sub BG1/BG2.

  Original functions: 0x023635C4 .. 0x023639FF (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_chat_draw.c --asm
 *---------------------------------------------------------------------------*/

#include "gui_chat.h"

#define CHAT_AREA_X         24
#define CHAT_AREA_Y         16
#define CHAT_AREA_RIGHT     252
#define CHAT_AREA_HEIGHT    80
#define CHAT_NAME_HEIGHT    16

extern void     board_start_message(ChatBoard *board, int x, int y);

void            board_set_offsets(void);
void            board_clear(ChatBoard *board);
void            board_create(ChatBoard *board);
void            board_transfer(ChatBoard *board);
void            board_pen_update(ChatBoard *board);
void            board_brush_dot(ChatBoard *board, int x, int y);
void            board_brush_line(ChatBoard *board, int x0, int y0, int x1, int y1);
void            board_plot(u16 *chr, int x, int y, int color);

/*---------------------------------------------------------------------------*
  Name:         board_set_offsets

  Description:  position of the board on the sub screen.

  Original:     0x023635C4
 *---------------------------------------------------------------------------*/
void board_set_offsets(void)
{
    G2S_SetBG1Offset(0, -18);
    G2S_SetBG2Offset(-22, -96);
}

/*---------------------------------------------------------------------------*
  Name:         board_clear

  Description:  clears the board.

  Original:     0x023635E4
 *---------------------------------------------------------------------------*/
void board_clear(ChatBoard *board)
{
    MI_CpuClearFast(board->penChr, (u32)board->size);
    MI_CpuClearFast(board->composedChr, (u32)board->size);
    MI_CpuClearFast(board->shown, (u32)board->size);
    MI_CpuClearFast(board->popupChr, (u32)board->size);
    board_start_message(board, room_own_name_width() + 5, 1);
}

/*---------------------------------------------------------------------------*
  Name:         board_create

  Description:  creates the board.

  Original:     0x0236363C
 *---------------------------------------------------------------------------*/
void board_create(ChatBoard *board)
{
    MI_CpuFill8(board, 0, sizeof(ChatBoard));
    board->penChr = gui_heap_alloc(CHAT_CHR_SIZE);
    board->textChr = gui_heap_alloc(CHAT_CHR_SIZE);
    board->popupChr = gui_heap_alloc(CHAT_CHR_SIZE);
    canvas_init(&board->pen, board->penChr, 256, CHAT_AREA_HEIGHT, 0, font_get_main());
    canvas_init(&board->text, board->textChr, 256, CHAT_AREA_HEIGHT, 0, font_get_main());
    canvas_init(&board->popup, board->popupChr, 256, CHAT_AREA_HEIGHT, 0, font_get_main());
    board->composedChr = gui_heap_alloc(CHAT_CHR_SIZE);
    board->shown = gui_heap_alloc(CHAT_CHR_SIZE);
    board->size = CHAT_CHR_SIZE;
    board->penSize = 1;
    board->tool = CHAT_TOOL_PEN;
    board_clear(board);
}

/*---------------------------------------------------------------------------*
  Name:         board_transfer

  Description:  transfers the board to sub BG1.

  Original:     0x02363700
 *---------------------------------------------------------------------------*/
void board_transfer(ChatBoard *board)
{
    DC_StoreRange(board->shown, (u32)board->size);
    GXS_LoadBG1Char(board->shown, 0, (u32)board->size);
}

/*---------------------------------------------------------------------------*
  Name:         board_pen_update

  Description:  pen on the board.

  Original:     0x0236371C
 *---------------------------------------------------------------------------*/
void board_pen_update(ChatBoard *board)
{
    if (input_is_touching())
    {
        if (input_get_touch_state() == 1 && board_in_draw_area(input_get_touch_x(), input_get_touch_y()))
        {
            board->penOn = 1;
            pen_sound_start(board->tool == CHAT_TOOL_PEN ? 13 : 14);
            board_brush_dot(board, input_get_touch_x(), input_get_touch_y());
        }
        else if (board->penOn)
        {
            if (board_in_draw_area(input_get_touch_x(), input_get_touch_y()))
            {
                pen_sound_update(point_distance(board->lastX, board->lastY, input_get_touch_x(), input_get_touch_y()));
            }
            else
            {
                pen_sound_update(point_distance(0, 0, 0, 0));
            }
            board_brush_line(board, board->lastX, board->lastY, input_get_touch_x(), input_get_touch_y());
        }
        board->lastX = input_get_touch_x();
        board->lastY = input_get_touch_y();
        board->touching = input_is_touching();
    }
    else if (board->touching)
    {
        board->penOn = 0;
        pen_sound_stop();
    }
}

/*---------------------------------------------------------------------------*
  Name:         board_brush_dot

  Description:  one brush dot.

  Original:     0x02363848
 *---------------------------------------------------------------------------*/
void board_brush_dot(ChatBoard *board, int x, int y)
{
    int     color = 0;
    int     size = 1;
    int     i;
    int     j;

    switch (board->tool)
    {
    case CHAT_TOOL_ERASER:
        size = 4;
        break;
    case CHAT_TOOL_PEN:
        color = 1;
        size = 2;
        break;
    }
    switch (board->penSize)
    {
    case 0:
        board_plot((u16 *)board->penChr, x, y, color);
        break;
    case 1:
        j = 0;
        {
            int     half = size / 2;
            int     top = y - half;
            int     left = x - half;

            for (; j < size; j++)
            {
                for (i = 0; i < size; i++)
                {
                    board_plot((u16 *)board->penChr, i + left, j + top, color);
                }
            }
        }
        break;
    }
}

/*---------------------------------------------------------------------------*
  Name:         board_brush_line

  Description:  line of brush dots.

  Original:     0x023638D8
 *---------------------------------------------------------------------------*/
void board_brush_line(ChatBoard *board, int x0, int y0, int x1, int y1)
{
    int     swap;
    int     i;
    int     pos;
    int     lengthX;
    int     lengthY;
    int     stepY;
    int     stepX;

    if (chat_abs_diff(x0, x1) > chat_abs_diff(y0, y1))
    {
        if (x0 > x1)
        {
            swap = x0;
            x0 = x1;
            x1 = swap;
            swap = y0;
            y0 = y1;
            y1 = swap;
        }
        lengthX = x1 - x0;
        stepY = ((y1 - y0) << 12) / lengthX;
        for (i = 0, pos = 0; i < lengthX; i++, pos += stepY)
        {
            board_brush_dot(board, x0 + i, y0 + (pos >> 12));
        }
    }
    else
    {
        if (y0 > y1)
        {
            swap = x0;
            x0 = x1;
            x1 = swap;
            swap = y0;
            y0 = y1;
            y1 = swap;
        }
        lengthY = y1 - y0;
        stepX = ((x1 - x0) << 12) / lengthY;
        for (i = 0, pos = 0; i < lengthY; i++, pos += stepX)
        {
            board_brush_dot(board, x0 + (pos >> 12), y0 + i);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         board_plot

  Description:  one dot of the board (not over the name box).

  Original:     0x02363984
 *---------------------------------------------------------------------------*/
void board_plot(u16 *chr, int x, int y, int color)
{
    if (y - CHAT_AREA_Y >= 0 && y - CHAT_AREA_Y < CHAT_NAME_HEIGHT && x >= CHAT_AREA_X &&
        x < room_own_name_width() + CHAT_AREA_X)
    {
        return;
    }
    y -= CHAT_AREA_Y;
    if (y >= 0 && y < CHAT_AREA_HEIGHT && x >= CHAT_AREA_X && x < CHAT_AREA_RIGHT)
    {
        u16    *charRow = chr + ((x >> 3) * 16 + (y >> 3) * 512);

        u16    *pixels = &charRow[((x >> 2) & 1) + (y & 7) * 2];     /* four 4-bit pixels */

        *pixels = (u16)((*pixels & ~(0xF << ((x & 3) * 4))) | (((u8)color & 0xF) << ((x & 3) * 4)));
    }
}
