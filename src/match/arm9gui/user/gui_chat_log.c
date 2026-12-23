/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_chat_log.c

  PictoChat message log on the main screen: a ring of 1024 rows (8 dots
  high, 0x400 bytes of characters and 64 bytes of screen each); a message
  takes 2 * lines + 1 rows (frame top, lines, frame bottom). Scrolling by
  the scroll bar / pad, drawing of the visible rows into main BG1/BG2,
  frames and name labels (OBJ), system messages (join, leave, busy room).

  Original functions: 0x02363C98 .. 0x023652EB (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_chat_log.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

#define LOG_ROWS            1024
#define LOG_ROW_CHR         0x400       /* characters of one row */
#define LOG_ROW_SCR         64          /* screen of one row */
#define LOG_FULL            0x380       /* rows kept */
#define LOG_VISIBLE         25          /* rows shown */
#define LOG_NAME_CHARS      10

/* one row, 28 bytes */
typedef struct LogEntry
{
    u8         *chr;                    /* +0x00: characters of the message (NULL: empty row) */
    u16         name[LOG_NAME_CHARS + 1];   /* +0x04: sender (only on the first line) */
    u8          color;                  /* +0x1A: sender color, 16+ system message */
    u8          lines;                  /* +0x1B: lines of the message */
}
LogEntry;

/* scroll bar knob */
typedef struct LogBar
{
    int         pos;                    /* +0x00 */
    int         target;                 /* +0x04 */
}
LogBar;

extern void    *memset(void *dst, int c, u32 n);



/* GUI data (Part 5) */
extern FWCellTbl gui_chat_log_cell_tbl; /* 0x023A51DC: cells of the frames */
extern FWCellData gui_chat_obj_cells;   /* 0x023BD258: OBJ */
extern u16      gui_log_scr_top[];      /* 0x023BB320: screen row of a frame top */
extern u16      gui_log_scr_mid[];      /* 0x023BB360 */
extern u16      gui_log_scr_bottom[];   /* 0x023BB3A0 */
extern u8 gui_bg_chr[];                 /* 0x023AE3A0: BG0 characters */
extern u8 gui_chat_bg_chr[];            /* 0x023AFFA0: BG2 characters */
extern u8 gui_chat_bg_chr_end[];        /* 0x023B03A0 */
extern u8 gui_bg_scr[];                 /* 0x023B6B20: BG0 screen */
extern u8 gui_color_scr[];              /* 0x023B7320 */
extern u8 gui_chat_bg_pltt[];           /* 0x023BBD20: BG palettes */
extern u8 gui_chat_obj_pltt[];          /* 0x023BBF20: OBJ palettes */
extern u8 gui_chat_obj_pltt_high[];     /* 0x023BC020 */
extern u8 gui_chat_bg_pltt_end[];       /* 0x023BBF20 (end of the BG palettes) */
extern u8 gui_bg_chr_end[];             /* 0x023AFFA0 (end of the BG0 characters) */

void            log_view_newest(void);
void            log_alloc(void);
void            log_transfer_rows(void);
BOOL            log_view_step(int dir, BOOL move);
void            log_update(void);
void            log_draw_names(void);
void            log_draw_frames(int unused);
void            log_first_last_rows(int *first, int *last);
void            log_draw_frame_row(int row, int i, int unused, int name);
void            log_view_rows(int *top, int *bottom);
BOOL            log_message_visible(int i, int lines);
void            log_add_message(const u8 *chr, u32 size, int color, const u16 *name);
void            log_advance_head(int lines);
int             log_rows_since_oldest(int i);
void            log_erase_message(int i);
int             log_message_rows(int i);
void            log_set_entries(int lines, int color, const u16 *name);
void            log_set_screen_rows(int lines, int color);
void            log_copy_chars(const u8 *chr, int lines);
int             log_prev_row(int i);
int             log_next_row(int i);
int             log_wrap_row(int i);
int             log_unwrap_row(int i);
void            log_free_oldest(int lines);
int             log_bar_pos(void);
void            log_bar_update(void);
void            log_bar_reset(void);
void            log_bar_out(void);
void            log_keep_tail_visible(void);
BOOL            log_tail_rows(int *first, int *last);
BOOL            log_copy_top_message(u8 *dst);
void            log_bar_in(void);
void            log_init_screen(void);

static u8      *sWork;                  /* 0x0237D05C */
static int      sCount;                 /* 0x0237D060: rows used */
static LogEntry *sLog;                  /* 0x0237D064 */
static u8      *sChr;                   /* 0x0237D068 */
static u16     *sScr;                   /* 0x0237D06C */
static int      sScroll;                /* 0x0237D070: first row shown * 8 + dots */
static int      sView;                  /* 0x0237D074 */
static int      sTail;                  /* 0x0237D078 */
static int      sHead;                  /* 0x0237D07C: next free row */
static LogBar   sBar;                   /* 0x0237D080 */

const u16       gui_chat_backdrop = 0x741B; /* 0x023739A8 */

/*---------------------------------------------------------------------------*
  Name:         log_view_newest

  Description:  view on the newest message.

  Original:     0x02363C98
 *---------------------------------------------------------------------------*/
void log_view_newest(void)
{
    sTail = sView = sHead;
}

/*---------------------------------------------------------------------------*
  Name:         log_alloc

  Description:  buffers of the log.

  Original:     0x02363CB4
 *---------------------------------------------------------------------------*/
void log_alloc(void)
{
    if (sChr == NULL)
    {
        sChr = gui_heap_alloc(LOG_ROWS * LOG_ROW_CHR);
    }
    if (sWork == NULL)
    {
        sWork = gui_heap_alloc(0x1000);
    }
    if (sScr == NULL)
    {
        sScr = gui_heap_alloc((LOG_ROWS + 2) * LOG_ROW_SCR);
    }
    if (sLog == NULL)
    {
        sLog = gui_heap_alloc(LOG_ROWS * sizeof(LogEntry));
    }
}

/*---------------------------------------------------------------------------*
  Name:         log_transfer_rows

  Description:  transfers the visible rows to main BG1/BG2.

  Original:     0x02363D28
 *---------------------------------------------------------------------------*/
void log_transfer_rows(void)
{
    u8     *chr = sChr;
    u16    *scr = sScr;
    int     dots = sScroll & 7;
    int     row = sScroll >> 3;
    int     rowsLeft = log_rows_since_oldest(row);
    int     i;

    for (i = 0; i < LOG_VISIBLE; i++)
    {
        if (rowsLeft >= 0)
        {
            u8     *rowChr = chr + row * LOG_ROW_CHR;
            u16    *rowScr;

            DC_StoreRange(rowChr, LOG_ROW_CHR);
            GX_LoadBG1Char(rowChr, (u32)((24 - i) * LOG_ROW_CHR), LOG_ROW_CHR);
            rowScr = scr + row * 32;
            DC_StoreRange(rowScr, LOG_ROW_SCR);
            GX_LoadBG2Scr(rowScr, (u32)((24 - i) * LOG_ROW_SCR), LOG_ROW_SCR);
        }
        else
        {
            MI_CpuClearFast((u8 *)G2_GetBG1CharPtr() + (24 - i) * LOG_ROW_CHR, LOG_ROW_CHR);
            MI_CpuClearFast((u8 *)G2_GetBG2ScrPtr() + (24 - i) * LOG_ROW_SCR, LOG_ROW_SCR);
        }
        row = log_prev_row(row);
        rowsLeft--;
    }
    G2_SetBG1Offset(0, dots + 4);
    G2_SetBG2Offset(0, dots);
}

/*---------------------------------------------------------------------------*
  Name:         log_view_step

  Description:  view on the next (dir > 0) or previous (dir < 0) message.

  Returns:      FALSE at the end of the log

  Original:     0x02363E08
 *---------------------------------------------------------------------------*/
BOOL log_view_step(int dir, BOOL move)
{
    BOOL    shown = FALSE;
    int     view = sView;
    int     i = view;

    if (sScroll == view * 8)
    {
        shown = TRUE;
    }
    if (dir > 0)
    {
        LogEntry entry;

        if (sHead == view)
        {
            return FALSE;
        }
        entry = sLog[view];
        while (entry.chr == sLog[i].chr)
        {
            i = log_next_row(i);
            sView = i;
            if (i == log_next_row(sHead))
            {
                sView = view;
                break;
            }
        }
    }
    else if (dir < 0)
    {
        LogEntry entry;
        int     j = log_prev_row(view);

        sView = j;
        entry = sLog[j];
        while (entry.chr == sLog[j].chr)
        {
            j = log_prev_row(j);
            sView = j;
            if (j == sHead)
            {
                sView = view;
                break;
            }
        }
        {
            int     v = sView;

            if (sLog[v].chr == NULL)
            {
                sView = view;
                return FALSE;
            }
            if (v != view)
            {
                sView = log_next_row(v);
            }
        }
    }
    if (shown && move)
    {
        sScroll = sView * 8;
    }
    else if (move)
    {
        sView = view;
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         log_update

  Description:  per frame: smooth scroll to the view, scroll bar, frames.

  Original:     0x02363F40
 *---------------------------------------------------------------------------*/
void log_update(void)
{
    int     first;
    int     last;

    if (sScroll != sView * 8)
    {
        int     target;
        int     scrollDots;
        int     targetDots;

        log_first_last_rows(&first, &last);
        target = log_unwrap_row(sView);
        if (target == first)
        {
            target += LOG_ROWS;
        }
        scrollDots = (sScroll & 7) + log_unwrap_row(sScroll >> 3) * 8;
        if (scrollDots >> 3 <= first && sCount == LOG_FULL)
        {
            scrollDots += LOG_ROWS * 8;
        }
        targetDots = target * 8;
        if (targetDots > scrollDots)
        {
            int     step = (targetDots - scrollDots) >> 3;

            if (step < 6)
            {
                step = 6;
            }
            scrollDots += step;
            if (targetDots < scrollDots)
            {
                scrollDots = targetDots;
            }
        }
        else if (targetDots < scrollDots)
        {
            int     step = (scrollDots - targetDots) >> 3;

            if (step < 6)
            {
                step = 6;
            }
            scrollDots -= step;
            if (targetDots > scrollDots)
            {
                scrollDots = targetDots;
            }
        }
        while (scrollDots >= LOG_ROWS * 8)
        {
            scrollDots -= LOG_ROWS * 8;
        }
        sScroll = scrollDots;
    }
    (void)obj_draw_cell_origin_prio(obj_get_main_mgr(), &gui_chat_obj_cells, &gui_chat_log_cell_tbl, 20, 1);
    (void)obj_draw_cell_origin_prio(obj_get_main_mgr(), &gui_chat_obj_cells, &gui_chat_log_cell_tbl, 21, 1);
    {
        int     cell[4] = { 16, 17, 18, 19 };

        (void)obj_draw_cell_prio(obj_get_main_mgr(), &gui_chat_obj_cells, &gui_chat_log_cell_tbl,
                           cell[*chat_get_room()], 0, log_bar_pos(), 1);
    }
    {
        int     cell[4] = { 12, 13, 14, 15 };

        (void)obj_draw_cell_prio(obj_get_main_mgr(), &gui_chat_obj_cells, &gui_chat_log_cell_tbl,
                           cell[net_link_icon(wm_get_link_level())], 0, -log_bar_pos(), 1);
    }
    log_bar_update();
    log_draw_frames(0);
    log_draw_names();
    log_keep_tail_visible();
}

/*---------------------------------------------------------------------------*
  Name:         log_draw_names

  Description:  name labels and frames of the visible messages.

  Note:         not byte-identical to the original (code generation only:
                register allocation: the original spills the label pointer and keeps j in r7); same behaviour, checked by emulation with
                tools/match/emucheck.py (tools/match/emucheck_suite.txt).

  Original:     0x023640B4
 *---------------------------------------------------------------------------*/
void log_draw_names(void)
{
    int     dots = sScroll & 7;
    int     row = sScroll >> 3;
    int     i;

    (void)log_rows_since_oldest(row);
    name_cache_begin_frame();
    for (i = 0; i < LOG_VISIBLE; i++)
    {
        const u16 *name = sLog[row].name;

        if (name[0] != 0)
        {
            FWLabel *label = name_cache_get_label(name);
            int     y;
            int     cell[3];
            u32     j;

            label->pltt = sLog[row].color;
            if (label->pltt == 16)
            {
                label->pltt = 0;
            }
            y = (23 - i) * 8 - dots;
            label_draw(label, 0, y, 1, 0);
            if (sLog[row].lines == 1)
            {
                cell[0] = 9;
                cell[1] = 10;
                cell[2] = 11;
            }
            else
            {
                cell[0] = 6;
                cell[1] = 7;
                cell[2] = 8;
            }
            for (j = 0; j < 3; j++)
            {
                int     x;

                if ((int)label->w <= 50)
                {
                    x = 0;
                }
                else
                {
                    x = (int)j * (label->w - 50) / 2;
                }
                (void)obj_draw_cell_pltt_prio(obj_get_main_mgr(), &gui_chat_obj_cells, &gui_chat_log_cell_tbl, cell[j], x,
                                   y, sLog[row].color, 1);
            }
        }
        row = log_prev_row(row);
    }
    name_cache_release_unused();
}

/*---------------------------------------------------------------------------*
  Name:         log_first_last_rows

  Description:  oldest and newest rows.

  Original:     0x023641C8
 *---------------------------------------------------------------------------*/
void log_first_last_rows(int *first, int *last)
{
    if (sCount == LOG_FULL)
    {
        *first = sHead;
        *last = log_unwrap_row(log_prev_row(sHead));
    }
    else
    {
        *first = 0;
        *last = sHead;
    }
}

/*---------------------------------------------------------------------------*
  Name:         log_draw_frames

  Description:  frames of the 34 messages before the tail (and the 2 after
                it).

  Original:     0x02364208
 *---------------------------------------------------------------------------*/
void log_draw_frames(int unused)
{
    int     messages = 0;
    int     i;
    LogEntry entry;
    LogEntry newer;
    LogEntry older;

    if (sCount > 0)
    {
        i = log_prev_row(sTail);
        for (; messages < 34; messages++)
        {
            entry = sLog[i];
            log_draw_frame_row(messages, i, unused, log_message_visible(i, entry.lines * 2 + 1));
            for (; entry.chr == sLog[i].chr; i = log_prev_row(i))
            {
            }
            if (sLog[i].chr == NULL || sHead == log_next_row(i))
            {
                break;
            }
        }
        if (messages == 34)
        {
            for (messages = 0; messages < 2; messages++)
            {
                older = sLog[i];
                log_draw_frame_row(messages + 34, i, unused, 0);
                for (; older.chr == sLog[i].chr; i = log_prev_row(i))
                {
                }
                if (sLog[i].chr == NULL || sHead == log_next_row(i))
                {
                    break;
                }
            }
        }
        {
            int     newerCount;
            int     tailRow = sTail;

            if (tailRow != sHead)
            {
                for (newerCount = 0; newerCount < 2; newerCount++)
                {
                    newer = sLog[tailRow];
                    if (newer.chr == NULL)
                    {
                        return;
                    }
                    log_draw_frame_row(-1 - newerCount, tailRow, unused, 0);
                    for (; newer.chr == sLog[tailRow].chr; tailRow = log_next_row(tailRow))
                    {
                    }
                    if (tailRow == sHead)
                    {
                        return;
                    }
                }
            }
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         log_draw_frame_row

  Description:  frame cell of a row (name label on the first line).

  Original:     0x02364384
 *---------------------------------------------------------------------------*/
void log_draw_frame_row(int row, int i, int unused, int name)
{
#pragma unused(unused)
    LogEntry *entry = &sLog[i];
    int     cell = 1;
    int     pltt;

    if (row == -2 || row == 35)
    {
        cell = 5;
        pltt = 0;
    }
    else
    {
        pltt = 0;
        if (row == -1 || row == 34)
        {
            cell = 3;
            pltt = 0;
        }
        else if (name)
        {
            cell = 0;
            pltt = entry->color;
        }
    }
    (void)obj_draw_cell_pltt_prio(obj_get_main_mgr(), &gui_chat_obj_cells, &gui_chat_log_cell_tbl, cell, 0, -(row * 4),
                       pltt, 1);
}

/*---------------------------------------------------------------------------*
  Name:         log_keep_tail_visible

  Description:  keeps the newest message visible.

  Original:     0x023643F4
 *---------------------------------------------------------------------------*/
void log_keep_tail_visible(void)
{
    int     top;
    int     bottom;
    int     first;
    int     last;

    if (sCount > 0)
    {
        log_view_rows(&top, &bottom);
        top = log_unwrap_row(top);
        bottom = log_unwrap_row(bottom);
        do
        {
            if (!log_tail_rows(&first, &last))
            {
                return;
            }
            first = log_unwrap_row(first);
            last = log_unwrap_row(last);
            if (first > top)
            {
                sTail = log_prev_row(sTail);
            }
            if (last < bottom)
            {
                sTail = log_next_row(sTail);
            }
        }
        while (first > top || last < bottom);
    }
}

/*---------------------------------------------------------------------------*
  Name:         log_tail_rows

  Description:  rows of the 34 messages before the tail.

  Original:     0x0236447C
 *---------------------------------------------------------------------------*/
BOOL log_tail_rows(int *first, int *last)
{
    if (sCount > 0)
    {
        int     i = log_prev_row(sTail);
        int     messages;

        for (messages = 0; messages < 34; messages++)
        {
            LogEntry entry = sLog[i];

            for (; entry.chr == sLog[i].chr; i = log_prev_row(i))
            {
            }
            if (sLog[i].chr == NULL || sHead == log_next_row(i))
            {
                break;
            }
        }
        *first = log_next_row(i);
        *last = log_prev_row(sTail);
        return TRUE;
    }
    *first = 0;
    *last = 0;
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         log_view_rows

  Description:  rows at the top and bottom of the view.

  Original:     0x02364524
 *---------------------------------------------------------------------------*/
void log_view_rows(int *top, int *bottom)
{
    int     rowsLeft;
    int     i;
    int     row;

    row = sScroll >> 3;
    if (sScroll & 3)
    {
        rowsLeft = 24;
    }
    else
    {
        row = log_prev_row(row);
        rowsLeft = 23;
    }
    for (i = row; rowsLeft > 0; rowsLeft--)
    {
        i = log_prev_row(i);
        if (sLog[i].chr == NULL || sHead == log_next_row(i))
        {
            i = log_next_row(i);
            break;
        }
    }
    *top = i;
    *bottom = row;
}

/*---------------------------------------------------------------------------*
  Name:         log_message_visible

  Description:  TRUE if a message of the given lines ending at row i is
                visible.

  Original:     0x0236459C
 *---------------------------------------------------------------------------*/
BOOL log_message_visible(int i, int lines)
{
    int     row = sScroll >> 3;
    int     rowsLeft;
    int     firstRow;

    if (sScroll & 3)
    {
        rowsLeft = 25;
    }
    else
    {
        row = log_prev_row(row);
        rowsLeft = 24;
    }
    for (firstRow = i; lines > 0; lines--)
    {
        firstRow = log_prev_row(firstRow);
    }
    firstRow = log_next_row(firstRow);
    for (; rowsLeft > 0; rowsLeft--)
    {
        if (row == firstRow || row == i)
        {
            return TRUE;
        }
        row = log_prev_row(row);
        if (row == sHead)
        {
            break;
        }
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         log_copy_top_message

  Description:  adds the characters of the message at the top of the view
                to dst (copy of a message into the drawing).

  Original:     0x0236460C
 *---------------------------------------------------------------------------*/
BOOL log_copy_top_message(u8 *dst)
{
    int     row = sScroll >> 3;
    LogEntry entry;

    if ((sScroll & 3) == 0)
    {
        row = log_prev_row(row);
    }
    entry = sLog[row];
    if (entry.chr && entry.color != 16)
    {
        int     i;
        u32     chrRow = (u32)(entry.chr - sChr) >> 10;

        for (i = 0; i < entry.lines * 2; i++)
        {
            buffer_or((u32 *)(dst + i * LOG_ROW_CHR), (u32 *)(sChr + chrRow * LOG_ROW_CHR), LOG_ROW_CHR);
            chrRow = (u32)log_next_row((int)chrRow);
        }
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         log_add_message

  Description:  adds a message (characters 256 x 16 * lines dots).

  Original:     0x0236469C
 *---------------------------------------------------------------------------*/
void log_add_message(const u8 *chr, u32 size, int color, const u16 *name)
{
    int     lines = (int)(size >> 11);

    if (chr)
    {
        log_copy_chars(chr, lines);
        log_set_screen_rows(lines, color);
        log_set_entries(lines, color, name);
        log_advance_head(lines);
        log_free_oldest(lines);
    }
}

/*---------------------------------------------------------------------------*
  Name:         log_advance_head

  Description:  moves the head after a new message.

  Original:     0x023646D4
 *---------------------------------------------------------------------------*/
void log_advance_head(int lines)
{
    BOOL    follow = FALSE;
    int     head;

    if (sHead == sView)
    {
        follow = TRUE;
    }
    head = log_wrap_row(sHead + lines * 2 + 1);
    sHead = head;
    if (follow == TRUE)
    {
        sView = head;
        sTail = head;
    }
    sCount += lines * 2 + 1;
    if (sCount > LOG_FULL)
    {
        sCount = LOG_FULL;
    }
}

/*---------------------------------------------------------------------------*
  Name:         log_rows_since_oldest

  Description:  rows from row i to the oldest row (negative: before it).

  Original:     0x02364730
 *---------------------------------------------------------------------------*/
int log_rows_since_oldest(int i)
{
    int     distance = sHead - i;

    if (distance < 0)
    {
        distance += LOG_ROWS;
    }
    return sCount - distance;
}

/*---------------------------------------------------------------------------*
  Name:         log_free_oldest

  Description:  frees the oldest 128 rows when the log is full.

  Original:     0x02364754
 *---------------------------------------------------------------------------*/
void log_free_oldest(int lines)
{
    if (sCount + lines * 2 + 1 > LOG_FULL)
    {
        LogEntry zero;
        LogEntry entry;
        int     i;
        int     end;

        (void)memset(&zero, 0, sizeof(zero));
        i = sHead;
        end = log_wrap_row(i + 128);
        for (; i != end; i = log_next_row(i))
        {
            if (sLog[i].chr)
            {
                MI_CpuClearFast(sChr + i * LOG_ROW_CHR, LOG_ROW_CHR);
                MI_CpuClearFast(sScr + i * 32, LOG_ROW_SCR);
                sLog[i] = zero;
            }
        }
        {
            int rows = log_message_rows(end);
            if (rows != sLog[end].lines * 2 + 1)
            {
                log_erase_message(end);
            }
        }
        if (sLog[log_prev_row(sView)].chr == NULL && sCount + lines * 2 + 1 > LOG_FULL)
        {
            while (sLog[sView].chr == NULL)
            {
                sView = log_next_row(sView);
            }
            entry = sLog[sView];
            while (entry.chr == sLog[sView].chr)
            {
                sView = log_next_row(sView);
            }
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         log_erase_message

  Description:  erases the message at row i.

  Original:     0x023648A0
 *---------------------------------------------------------------------------*/
void log_erase_message(int i)
{
    LogEntry zero;
    LogEntry entry;

    (void)memset(&zero, 0, sizeof(zero));
    for (entry = sLog[i]; entry.chr == sLog[i].chr; i = log_next_row(i))
    {
        MI_CpuClearFast(sChr + i * LOG_ROW_CHR, LOG_ROW_CHR);
        MI_CpuClearFast(sScr + i * 32, LOG_ROW_SCR);
        sLog[i] = zero;
    }
}

/*---------------------------------------------------------------------------*
  Name:         log_message_rows

  Description:  rows of the message at row i.

  Original:     0x02364940
 *---------------------------------------------------------------------------*/
int log_message_rows(int i)
{
    int     rows = 0;
    LogEntry entry = sLog[i];

    if (entry.chr)
    {
        for (; entry.chr == sLog[i].chr; i = log_next_row(i))
        {
            rows++;
        }
    }
    return rows;
}

/*---------------------------------------------------------------------------*
  Name:         log_set_entries

  Description:  rows of a new message after the head.

  Original:     0x02364998
 *---------------------------------------------------------------------------*/
void log_set_entries(int lines, int color, const u16 *name)
{
    int     i;
    u8     *chr;
    int     j;

    chr = sChr + log_next_row(sHead) * LOG_ROW_CHR;
    i = sHead;

    for (j = 0; j < lines * 2 + 1; j++)
    {
        if (name && j == 1)
        {
            MI_CpuCopy16(name, sLog[i].name, 20);
        }
        else
        {
            sLog[i].name[0] = 0;
        }
        if (color < 16)
        {
            sLog[i].color = (u8)color;
        }
        else
        {
            sLog[i].color = 16;
        }
        sLog[i].chr = chr;
        sLog[i].lines = (u8)lines;
        i = log_next_row(i);
    }
}

/*---------------------------------------------------------------------------*
  Name:         log_set_screen_rows

  Description:  screen rows of a new message (frame, sender palette).

  Original:     0x02364A40
 *---------------------------------------------------------------------------*/
void log_set_screen_rows(int lines, int color)
{
    int     i = sHead;
    int     j;
    int     middleRows;
    int     pltt;
    int     charOffset;

    MI_CpuCopyFast(gui_log_scr_top, sScr + i * 32, LOG_ROW_SCR);
    i = log_next_row(i);
    middleRows = (lines - 1) * 2 + 1;
    for (j = 0; j < middleRows; j++)
    {
        MI_CpuCopyFast(gui_log_scr_mid, sScr + i * 32, LOG_ROW_SCR);
        i = log_next_row(i);
    }
    MI_CpuCopyFast(gui_log_scr_bottom, sScr + i * 32, LOG_ROW_SCR);
    i = log_next_row(i);
    if (color < 16)
    {
        pltt = color / 2 + 8;
        charOffset = color % 2 << 5;
    }
    else
    {
        switch (color)
        {
        case 16:
            charOffset = 0;
            pltt = 3;
            break;
        case 17:
            charOffset = 0;
            pltt = 3;
            break;
        case 18:
            charOffset = 0;
            pltt = 4;
            break;
        case 19:
            charOffset = 32;
            pltt = 4;
            break;
        }
    }
    {
        int     line;
        int     x;
        int     row;
        u16    *rowScr;
        u16     entryValue;

        row = sHead;
        for (line = 0; line < lines * 2 + 1; line++)
        {
            for (x = 0; x < 32; x++)
            {
                rowScr = (u16 *)((row << 6) + (u32)sScr);
                entryValue = rowScr[x];
                rowScr[x] = (u16)(pltt << 12 | (entryValue & 0x800 | (entryValue & 0x400 | (entryValue & 0x3FF) + charOffset)));
            }
            row = log_next_row(row);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         log_copy_chars

  Description:  copies the characters of a new message after the head.

  Original:     0x02364B88
 *---------------------------------------------------------------------------*/
void log_copy_chars(const u8 *chr, int lines)
{
    int     j;
    int     i = sHead;

    MI_CpuClearFast(sChr + i * LOG_ROW_CHR, LOG_ROW_CHR);
    i = log_next_row(i);
    for (j = 0; j < lines * 2; j++)
    {
        MI_CpuCopyFast(chr + j * LOG_ROW_CHR, sChr + i * LOG_ROW_CHR, LOG_ROW_CHR);
        i = log_next_row(i);
    }
}

/*---------------------------------------------------------------------------*
  Name:         log_prev_row .. log_unwrap_row

  Description:  row arithmetic in the ring.

  Original:     0x02364BEC, 0x02364BFC, 0x02364C0C, 0x02364C2C
 *---------------------------------------------------------------------------*/
int log_prev_row(int i)
{
    i--;
    if (i < 0)
    {
        i += LOG_ROWS;
    }
    return i;
}

int log_next_row(int i)
{
    i++;
    if (i >= LOG_ROWS)
    {
        i -= LOG_ROWS;
    }
    return i;
}

int log_wrap_row(int i)
{
    while (i < 0 || i >= LOG_ROWS)
    {
        if (i >= LOG_ROWS)
        {
            i -= LOG_ROWS;
        }
        else if (i < 0)
        {
            i += LOG_ROWS;
        }
    }
    return i;
}

int log_unwrap_row(int i)
{
    int     first = 0;

    if (sCount == LOG_FULL)
    {
        first = sHead;
    }
    if (i < first)
    {
        i += LOG_ROWS;
    }
    return i;
}

/*---------------------------------------------------------------------------*
  Name:         log_bar_pos .. log_bar_reset, log_bar_out, log_bar_in

  Description:  scroll bar knob.

  Original:     0x02364C58, 0x02364C64, 0x02364C84, 0x02364F44, 0x02364F50
 *---------------------------------------------------------------------------*/
int log_bar_pos(void)
{
    return sBar.pos;
}

void log_bar_update(void)
{
    if (sBar.pos < sBar.target)
    {
        sBar.pos++;
    }
    else if (sBar.pos > sBar.target)
    {
        sBar.pos--;
    }
}

void log_bar_reset(void)
{
    sBar.pos = sBar.target = 20;
}

void log_bar_out(void)
{
    sBar.target = 20;
}

void log_bar_in(void)
{
    sBar.target = 0;
}

/*---------------------------------------------------------------------------*
  Name:         log_init_screen

  Description:  main screen of the chat room: BGs, palettes, highlighted
                copy of the BG2 characters, screens, empty log.

  Note:         not byte-identical to the original (code generation only:
                stack slots of the MI_CpuClearFast temporaries and the entry jump of one loop); same behaviour, checked by emulation with
                tools/match/emucheck.py (tools/match/emucheck_suite.txt).

  Original:     0x02364F5C
 *---------------------------------------------------------------------------*/
void log_init_screen(void)
{
    log_alloc();
    GX_SetVisiblePlane(GX_PLANEMASK_BG0);
    G2_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x7800, GX_BG_CHARBASE_0x10000,
                     GX_BG_EXTPLTT_01);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x08000,
                     GX_BG_EXTPLTT_01);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x512, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x2000,
                         GX_BG_CHARBASE_0x04000);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_512x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x3000,
                         GX_BG_CHARBASE_0x04000);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(1);
    G2_SetBG2Priority(2);
    G2_SetBG3Priority(2);
    MI_CpuClearFast((void *)HW_OBJ_VRAM, 0x20000);
    G2_SetBG3Offset(5, 0);
    GX_LoadOBJPltt(gui_chat_obj_pltt, 0, 192);
    {
        int     i;

        for (i = 0; i < 16; i++)
        {
            GX_LoadOBJPltt(gui_chat_obj_pltt_high + i * 16, (u32)(i * 32 + 16), 16);
        }
    }
    GX_LoadBGPltt(gui_chat_bg_pltt, 0, (u32)(gui_chat_bg_pltt_end - gui_chat_bg_pltt));
    GX_LoadBGPltt(&gui_chat_backdrop, 0, 2);
    GX_LoadBG2Char(gui_chat_bg_chr, 0, (u32)(gui_chat_bg_chr_end - gui_chat_bg_chr));
    {
        int     tile;
        u32    *src;
        u32     wordIndex;
        u32    *dst;

        src = G2_GetBG2CharPtr();
        dst = src + 0x100;
        for (tile = 0; tile < 32; tile++)
        {
            for (wordIndex = 0; wordIndex < 8; wordIndex++)
            {
                u32     add = 0;
                u32     pixels = src[wordIndex];
                u32     colorBits = pixels & 0x77777777;

                if (colorBits & 0xF0000000)
                {
                    add |= 0x80000000;
                }
                if (colorBits & 0x0F000000)
                {
                    add |= 0x08000000;
                }
                if (colorBits & 0x00F00000)
                {
                    add |= 0x00800000;
                }
                if (colorBits & 0x000F0000)
                {
                    add |= 0x00080000;
                }
                if (colorBits & 0x0000F000)
                {
                    add |= 0x00008000;
                }
                if (colorBits & 0x00000F00)
                {
                    add |= 0x00000800;
                }
                if (colorBits & 0x000000F0)
                {
                    add |= 0x00000080;
                }
                if (colorBits & 0x0000000F)
                {
                    add |= 0x00000008;
                }
                dst[wordIndex] = add + pixels;
            }
            src += 8;
            dst += 8;
        }
    }
    {
        u16    *scr = G2_GetBG3ScrPtr();
        int     y;

        for (y = 0; y < 24; y++)
        {
            u16    *row = scr + y * 32;
            int     x;

            for (x = 0; x < 3; x++)
            {
                row[x] = 0x701A;
            }
            for (x = 3; x < 32; x++)
            {
                row[x] = 0x7019;
            }
        }
    }
    {
        u16    *scr = (u16 *)G2_GetBG3ScrPtr() + 0x400;
        int     y;

        for (y = 0; y < 24; y++)
        {
            scr[y * 32] = 0x7019;
        }
    }
    MI_CpuClearFast(sChr, LOG_ROWS * LOG_ROW_CHR);
    MI_CpuClearFast(sWork, 64);
    {
        int     x;
        int     y;

        for (y = 0; y < 32; y++)
        {
            for (x = 0; x < 32; x++)
            {
                ((u16 *)((y << 6) + (u32)sWork))[x] = (u16)(x + y * 32);
            }
        }
    }
    DC_FlushRange(sWork, 0x1000);
    GX_LoadBG1Scr(sWork, 0, 0x1000);
    GX_LoadBG0Char(gui_bg_chr, 0, (u32)(gui_bg_chr_end - gui_bg_chr));
    GX_LoadBG0Scr(gui_bg_scr, 0, (u32)(gui_color_scr - gui_bg_scr));
    MI_CpuClearFast(sScr, (LOG_ROWS + 2) * LOG_ROW_SCR);
    MI_CpuClearFast(sLog, LOG_ROWS * sizeof(LogEntry));
    sHead = 0;
    sCount = 0;
    sScroll = 0;
    sView = 0;
    sTail = 0;
    obj_reset_mgr(obj_get_main_mgr());
    obj_load_cell_chars(obj_get_main_mgr(), &gui_chat_obj_cells);
    label_list_init(label_get_main_list(), obj_get_main_mgr()->chrOffset);
    name_cache_init();
    log_bar_reset();
}
