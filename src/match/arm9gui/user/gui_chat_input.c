/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_chat_input.c

  PictoChat message being written: 5 lines of text typed with the
  keyboard (or dropped on the drawing area), drawn with the boot font into
  the drawing characters, backspace and kana conversions of the last
  character, search of the used part of the drawing, idle timer of the pen.

  Original functions: 0x02362F70 .. 0x023635C3 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_chat_input.c --asm
 *---------------------------------------------------------------------------*/

#include "gui_chat.h"

#define CHAT_LINE_WIDTH     225
#define CHAT_TEXT_X         24
#define CHAT_LINE_HEIGHT    16
#define CHAT_IDLE_FRAMES    60
#define CHAT_PAGE_SIZE      0x800


void            board_update_idle(ChatBoard *board);
u16             board_last_char(ChatBoard *board);
u32             point_distance(int x0, int y0, int x1, int y1);
int             chat_abs_diff(int a, int b);
BOOL            board_in_draw_area(int x, int y);
BOOL            board_in_text_area(int x, int y);
BOOL            buffer_is_empty(const u32 *word, int size);
u8             *board_used_pages(u8 *chr, int *count, BOOL clear);
void            board_drop_char(ChatBoard *board, u16 character, int x, int y);
void            board_type_char(ChatBoard *board, int key);
void            board_toggle_small(ChatBoard *board);
void            board_toggle_semi_voiced(ChatBoard *board);
void            board_toggle_voiced(ChatBoard *board);
void            board_add_char(ChatBoard *board, u16 character);
BOOL            board_new_line(ChatBoard *board);
void            board_start_message(ChatBoard *board, int x, int y);
void            board_erase_char(ChatBoard *board, BOOL join);
void            board_cycle_kana(ChatBoard *board);
void            buffer_or(u32 *dst, const u32 *src, int size);
void            board_init_screen(void);

static u16      sScr[32][32];          /* 0x0237C84C */

/*---------------------------------------------------------------------------*
  Name:         board_update_idle

  Description:  idle timer of the pen on the drawing area.

  Original:     0x02362F70
 *---------------------------------------------------------------------------*/
void board_update_idle(ChatBoard *board)
{
    if (!board->penOn || board_in_draw_area(input_get_touch_x(), input_get_touch_y()))
    {
        board->idle = 0;
    }
    else if (board->idle < CHAT_IDLE_FRAMES)
    {
        board->idle++;
        if (board->idle == CHAT_IDLE_FRAMES)
        {
            input_init();
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         board_last_char

  Description:  last character of the line being written (0 if none).

  Original:     0x02362FC4
 *---------------------------------------------------------------------------*/
u16 board_last_char(ChatBoard *board)
{
    if (board->line[board->cur].count == 0)
    {
        return 0;
    }
    return board->line[board->cur].chars[board->line[board->cur].count - 1];
}

/*---------------------------------------------------------------------------*
  Name:         point_distance

  Description:  distance between two points.

  Original:     0x02362FF4
 *---------------------------------------------------------------------------*/
u32 point_distance(int x0, int y0, int x1, int y1)
{
    int     deltaX = x1 - x0;
    int     deltaY = y1 - y0;

    CP_SetSqrtImm32((u32)(deltaX * deltaX + deltaY * deltaY));
    return CP_GetSqrtResult32();
}

/*---------------------------------------------------------------------------*
  Name:         chat_abs_diff

  Description:  |a - b|.

  Original:     0x02363044
 *---------------------------------------------------------------------------*/
int chat_abs_diff(int a, int b)
{
    if (a > b)
    {
        return a - b;
    }
    return b - a;
}

/*---------------------------------------------------------------------------*
  Name:         board_in_draw_area, board_in_text_area

  Description:  point in the drawing area (outside the name box).

  Original:     0x02363050, 0x02363084
 *---------------------------------------------------------------------------*/
BOOL board_in_draw_area(int x, int y)
{
    if (x >= 24 && x < 252 && y >= 18 && y < 98)
    {
        if (y < 34 && x < room_own_name_width() + 24)
        {
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

BOOL board_in_text_area(int x, int y)
{
    if (x >= 24 && x < 238 && y >= 18 && y < 84)
    {
        if (y < 34 && x < room_own_name_width() + 24)
        {
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         buffer_is_empty

  Description:  TRUE if the buffer is empty (all zero).

  Original:     0x023630B8
 *---------------------------------------------------------------------------*/
BOOL buffer_is_empty(const u32 *word, int size)
{
    size = (size + 3) >> 2;
    while (size--)
    {
        if (*word)
        {
            return FALSE;
        }
        word++;
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         board_used_pages

  Description:  used part of a drawing: skips the empty pages at the start
                and at the end (5 pages of CHAT_PAGE_SIZE bytes).

  Returns:      first used page (NULL if none), *count = pages used

  Original:     0x023630D8
 *---------------------------------------------------------------------------*/
u8 *board_used_pages(u8 *chr, int *count, BOOL clear)
{
    int     size = ((room_own_name_width() & ~7) + 24) / 8 * 32;

    if (clear)
    {
        MI_CpuClearFast(chr, (u32)size);
        MI_CpuClearFast(chr + 0x400, (u32)size);
    }
    *count = CHAT_LINES;
    while (buffer_is_empty((u32 *)chr, CHAT_PAGE_SIZE) && *count != 0)
    {
        chr += CHAT_PAGE_SIZE;
        (*count)--;
    }
    if (*count == 0)
    {
        return NULL;
    }
    if (*count >= 1)
    {
        while (buffer_is_empty((u32 *)(chr + (*count - 1) * CHAT_PAGE_SIZE), CHAT_PAGE_SIZE))
        {
            (*count)--;
        }
        if (clear && (!buffer_is_empty((u32 *)chr, size) || !buffer_is_empty((u32 *)(chr + 0x400), size)))
        {
            (*count)++;
            chr -= CHAT_PAGE_SIZE;
        }
    }
    return chr;
}

/*---------------------------------------------------------------------------*
  Name:         board_drop_char

  Description:  character dropped from the keyboard: starts a new message
                at that place.

  Original:     0x0236319C
 *---------------------------------------------------------------------------*/
void board_drop_char(ChatBoard *board, u16 character, int x, int y)
{
    int     dropX = x - font_glyph_advance(font_get_main(), character) / 2 - 1;
    int     dropY = y - 8;

    if (board_in_text_area(dropX, dropY))
    {
        buffer_or(board->penChr, board->textChr, board->size);
        board_start_message(board, dropX - CHAT_TEXT_X, dropY - CHAT_LINE_HEIGHT);
        board_add_char(board, character);
        snd_play_se(25);
    }
}

/*---------------------------------------------------------------------------*
  Name:         board_type_char

  Description:  character typed (7, 9, 11: kana conversions, 8 backspace,
                10 new line).

  Original:     0x023631F8
 *---------------------------------------------------------------------------*/
void board_type_char(ChatBoard *board, int key)
{
    if (key > 0)
    {
        switch (key)
        {
        case 10:
            (void)board_new_line(board);
            break;
        case 8:
            board_erase_char(board, TRUE);
            break;
        case 7:
            board_toggle_voiced(board);
            break;
        case 9:
            board_toggle_semi_voiced(board);
            break;
        case 11:
            board_toggle_small(board);
            break;
        default:
            board_add_char(board, (u16)key);
            break;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         board_toggle_small, board_toggle_semi_voiced, board_toggle_voiced

  Description:  conversions of the last character.

  Original:     0x0236324C, 0x0236327C, 0x023632AC
 *---------------------------------------------------------------------------*/
void board_toggle_small(ChatBoard *board)
{
    u16     last = board_last_char(board);

    if (last)
    {
        u16     converted = kbd_toggle_small(last);

        if (converted != last)
        {
            board_erase_char(board, FALSE);
            board_add_char(board, converted);
        }
    }
}

void board_toggle_semi_voiced(ChatBoard *board)
{
    u16     last = board_last_char(board);

    if (last)
    {
        u16     converted = kbd_toggle_semi_voiced(last);

        if (converted != last)
        {
            board_erase_char(board, FALSE);
            board_add_char(board, converted);
        }
    }
}

void board_toggle_voiced(ChatBoard *board)
{
    u16     last = board_last_char(board);

    if (last)
    {
        u16     converted = kbd_toggle_voiced(last);

        if (converted != last)
        {
            board_erase_char(board, FALSE);
            board_add_char(board, converted);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         board_add_char

  Description:  adds a character (next line if the line is full).

  Original:     0x023632DC
 *---------------------------------------------------------------------------*/
void board_add_char(ChatBoard *board, u16 character)
{
    u16     advance = (u16)font_glyph_advance(font_get_main(), character);
    u16     leftOffset = (u16)font_glyph_left(font_get_main(), character);

    if (advance + board->line[board->cur].width > CHAT_LINE_WIDTH && !board_new_line(board))
    {
        return;
    }
    board->line[board->cur].chars[board->line[board->cur].count++] = character;
    font_draw_char(font_get_main(), &board->text, board->line[board->cur].width + CHAT_TEXT_X - leftOffset,
                 board->y + board->cur * CHAT_LINE_HEIGHT, character, 1);
    board->line[board->cur].width += advance + 1;
}

/*---------------------------------------------------------------------------*
  Name:         board_new_line

  Description:  new line.

  Original:     0x023633A4
 *---------------------------------------------------------------------------*/
BOOL board_new_line(ChatBoard *board)
{
    if (board->cur == CHAT_LINES - 1)
    {
        return FALSE;
    }
    board->cur++;
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         board_start_message

  Description:  new message at (x, y).

  Original:     0x023633C0
 *---------------------------------------------------------------------------*/
void board_start_message(ChatBoard *board, int x, int y)
{
    int     i;

    MI_CpuClearFast(board->line, sizeof(board->line));
    MI_CpuClearFast(board->textChr, (u32)board->size);
    board->line[0].width = (u16)x;
    for (i = 1; i < CHAT_LINES; i++)
    {
        board->line[i].width = 3;
    }
    board->cur = 0;
    board->y = (u16)y;
}

/*---------------------------------------------------------------------------*
  Name:         board_erase_char

  Description:  erases the last character (join: back to the previous line
                when the line is empty).

  Original:     0x02363428
 *---------------------------------------------------------------------------*/
void board_erase_char(ChatBoard *board, BOOL join)
{
    if (board->cur != 0 || board->line[board->cur].count != 0)
    {
        if (board->line[board->cur].count != 0)
        {
            u16     character;
            int     advance;

            board->line[board->cur].count--;
            character = board->line[board->cur].chars[board->line[board->cur].count];
            advance = font_glyph_advance(font_get_main(), character);
            board->line[board->cur].width -= advance + 1;
            {
                u16     cur = board->cur;
                int     x = board->line[cur].width + CHAT_TEXT_X;
                int     y = cur * CHAT_LINE_HEIGHT;

                canvas_fill_rect(&board->text, x, board->y + y, x + font_glyph_advance(font_get_main(), character),
                             board->y + y + CHAT_LINE_HEIGHT, 0);
            }
        }
        if (join && board->line[board->cur].count == 0 && board->cur != 0)
        {
            board->cur--;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         board_cycle_kana

  Description:  next form of the last kana.

  Original:     0x0236350C
 *---------------------------------------------------------------------------*/
void board_cycle_kana(ChatBoard *board)
{
    u16     last = board_last_char(board);

    if (kbd_get_page() == 1 && last)
    {
        board_erase_char(board, FALSE);
        board_add_char(board, kbd_next_kana_form(last));
    }
}

/*---------------------------------------------------------------------------*
  Name:         buffer_or

  Description:  dst |= src, then flushed.

  Original:     0x02363544
 *---------------------------------------------------------------------------*/
void buffer_or(u32 *dst, const u32 *src, int size)
{
    int     i;
    u32    *word = dst;

    for (i = 0; i < size >> 2; i++)
    {
        *word++ |= *src++;
    }
    DC_FlushRange(dst, (u32)size);
}

/*---------------------------------------------------------------------------*
  Name:         board_init_screen

  Description:  screen of sub BG1 (10 rows of characters in order).

  Original:     0x0236357C
 *---------------------------------------------------------------------------*/
void board_init_screen(void)
{
    int     y;
    int     x;

    for (y = 0; y < 10; y++)
    {
        for (x = 0; x < 32; x++)
        {
            sScr[y][x] = (u16)(x + y * 32);
        }
    }
    DC_StoreRange(sScr, sizeof(sScr));
    GXS_LoadBG1Scr(sScr, 0, sizeof(sScr));
}
