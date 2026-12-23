/* nioufw-cc: 2004/b56 */
/* nioufw-flags: -opt speed */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_font_text.c

  Text drawing (boot_font.c): these functions pass 2-byte coordinates by
  value through [sp-4] without moving sp, which only mwccarm 2004/b56 does.

  Original functions: 0x02328C5C, 0x023290AC, 0x02329184 (Thumb).
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_font_text.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"


void            font_draw_text(const FWFont *font, FWCanvas *canvas, FWCoord x, FWCoord y, int dx, int dy,
                             const u16 *text, int color);
void            text_item_draw(FWCanvas *canvas, const FWTextItem *item, const u16 *text);
int             rect_table_hit_test(FWRectTable *table, int x, int y);

/*---------------------------------------------------------------------------*
  Name:         font_draw_text

  Description:  draws a text (lines separated by '\n') aligned on (x, y).

  Original:     0x02328C5C
 *---------------------------------------------------------------------------*/
void font_draw_text(const FWFont *font, FWCanvas *canvas, FWCoord x, FWCoord y, int dx, int dy,
                  const u16 *text, int color)
{
    int     lineLeft;
    int     textWidth = font_text_width(font, text, dx);
    int     textHeight = font_text_height(font, text, dy);
    int     left = coord_align_x(x, textWidth);
    int     top = coord_align_y(y, textHeight);
    int     penX = left + text_line_align_offset(x, textWidth);
    int     lineWidth;

    lineLeft = penX;

    (void)font_measure_line(font, text, &lineWidth, dx);
    penX -= text_line_align_offset(x, lineWidth);
    for (; *text; text++)
    {
        if (*text == '\n')
        {
            (void)font_measure_line(font, text + 1, &lineWidth, dx);
            penX = lineLeft - text_line_align_offset(x, lineWidth);
            top += font->size.height + dy;
        }
        else if (*text != '\r')
        {
            u16     glyph = (u16)font_find_glyph(font, *text);

            font_draw_glyph(font, canvas, penX - font->widths[glyph * 2], top, glyph, color);
            penX += dx + (font->widths + glyph * 2)[1];
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         text_item_draw

  Description:  draws the text of a text table item.

  Original:     0x023290AC
 *---------------------------------------------------------------------------*/
void text_item_draw(FWCanvas *canvas, const FWTextItem *item, const u16 *text)
{
    font_draw_text(&canvas->fonts[item->font], canvas, item->pos.x, item->pos.y, item->dx, item->dy, text,
                 item->color);
}

/*---------------------------------------------------------------------------*
  Name:         rect_table_hit_test

  Description:  rectangle of a table containing (x, y).

  Returns:      its index, -1 for none

  Original:     0x02329184
 *---------------------------------------------------------------------------*/
int rect_table_hit_test(FWRectTable *table, int x, int y)
{
    int     i;
    FWRect *rect = table->rect;

    for (i = 0; i < rect_table_count(table); i++, rect++)
    {
        int     left = coord_align_x(rect->x, rect->w);
        int     top = coord_align_y(rect->y, rect->h);
        int     right = left + rect->w;
        int     bottom = top + rect->h;

        if (left <= x && x <= right && top <= y && y <= bottom)
        {
            return i;
        }
    }
    return -1;
}
