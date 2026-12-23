/* nioufw-cc: 2004/b56 */
/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_chat_log_text.c

  PictoChat log: system messages (join, leave, busy room, rainbow text),
  drawn with the boot font and added to the log. These functions pass a
  2-byte coordinate by value through [sp-4], which only mwccarm 2004/b56
  does (see src/match/arm9boot/user/boot_label_text.c); the rest of the log
  unit is in gui_chat_log.c.

  Original functions: 0x02364C94 .. 0x02364F43 (Thumb).
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_chat_log_text.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

#define LOG_TEXT_SIZE       0x2800

extern u16     *wcschr(const u16 *s, u16 c);

/* GUI data (Part 5) */
extern FWTextTable gui_chat_log_texts;  /* 0x023A5FF4: text items */

void            log_draw_rainbow_text(FWCanvas *canvas, const FWTextItem *item, const u16 *text, int color);
void            log_add_system_message(u16 *text, int type);

static u8       sText[LOG_TEXT_SIZE];   /* 0x0237D088 */

/*---------------------------------------------------------------------------*
  Name:         log_draw_rainbow_text

  Description:  rainbow first line, then the rest of the text.

  Original:     0x02364C94
 *---------------------------------------------------------------------------*/
void log_draw_rainbow_text(FWCanvas *canvas, const FWTextItem *item, const u16 *text, int color)
{
    int     i = 0;
    int     x = item->pos.x.v;

    for (; text[i] != 10 && text[i] != 0; i++)
    {
        font_draw_char(font_get_main(), canvas, x - font_glyph_left(font_get_main(), text[i]), item->pos.y.v, text[i],
                     i % 13 + 3);
        x += item->dx + font_glyph_advance(font_get_main(), text[i]);
    }
    if (text[i] == 10)
    {
        FWTextItem nextLines = *item;

        nextLines.pos.y.v += 16;
        font_draw_text(font_get_main(), canvas, nextLines.pos.x, nextLines.pos.y, nextLines.dx, nextLines.dy, &text[i + 1], color);
    }
}

/*---------------------------------------------------------------------------*
  Name:         log_add_system_message

  Description:  system message (16 join, 17 leave, 18 rainbow, 19 plain).

  Original:     0x02364D84
 *---------------------------------------------------------------------------*/
void log_add_system_message(u16 *text, int type)
{
    int     color;
    int     pages;
    FWTextItem item;
    FWCanvas canvas;

    switch (type)
    {
    case 16:
        color = 8;
        snd_play_se(22);
        rumble_pattern_start(1, 1);
        break;
    case 17:
        color = 11;
        snd_play_se(21);
        rumble_pattern_start(1, 1);
        break;
    case 18:
        color = 1;
        snd_play_se(23);
        break;
    case 19:
        color = 2;
        break;
    default:
        color = 8;
        break;
    }
    item = *text_table_get_item(&gui_chat_log_texts, 0);
    item.pos.y.v -= 4;
    item.dy = 4;
    MI_CpuClearFast(sText, LOG_TEXT_SIZE);
    canvas_init(&canvas, sText, 256, 80, 0, font_get_label());
    if (type == 18)
    {
        log_draw_rainbow_text(&canvas, &item, text, color);
    }
    else if (type == 19)
    {
        font_draw_text(font_get_main(), &canvas, item.pos.x, item.pos.y, item.dx, item.dy, text, color);
    }
    else
    {
        int     i;

        font_draw_text(font_get_main(), &canvas, item.pos.x, item.pos.y, item.dx, item.dy, text, 2);
        for (i = 0; i < 4; i++)
        {
            u16    *roomMark = wcschr(text, (u16)(i + 0xE029));

            if (roomMark)
            {
                roomMark[1] = 0;
                font_draw_text(font_get_main(), &canvas, item.pos.x, item.pos.y, item.dx, item.dy, text, color);
                break;
            }
        }
    }
    (void)board_used_pages((u8 *)canvas.chr, &pages, FALSE);
    log_add_message((u8 *)canvas.chr, (u32)(pages << 11), type, NULL);
}
