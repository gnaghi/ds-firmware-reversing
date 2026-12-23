/* nioufw-flags: -opt speed */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_font.c

  Fonts and text of the ARM9 boot: glyph lookup (code ranges, then a binary
  search in a sorted code list), 1-bit glyphs drawn into a 4-bit canvas,
  text measurement, coordinate alignment, text tables and cell data.

  Original functions: 0x02328B58 .. 0x02329183 (Thumb), except font_draw_text
                      and text_item_draw (boot_font_text.c).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt speed (as boot_system.c), NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_font.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

/* FWTextTable, FWCellData, FWCellDef: see fw_boot9.h */

BOOL            font_set_default_glyph(FWFont *font, u16 code);
int             font_glyph_left(const FWFont *font, u16 code);
int             font_text_height(const FWFont *font, const u16 *text, int lineGap);
int             font_text_width(const FWFont *font, const u16 *text, int charGap);
const u16      *font_measure_line(const FWFont *font, const u16 *text, int *width, int charGap);
int             font_glyph_advance(const FWFont *font, u16 code);
int             text_line_align_offset(FWCoord pos, int width);
void            font_draw_glyph(const FWFont *font, FWCanvas *canvas, int x, int y, u16 glyph, int color);
void            font_draw_char(const FWFont *font, FWCanvas *canvas, int x, int y, u16 code, int color);
void            canvas_plot(FWCanvas *canvas, int x, int y, int color);
void            canvas_put_pixel(FWCanvas *canvas, int x, int y, int color);
int             font_find_glyph(const FWFont *font, u16 code);
int             font_search_code(u16 code, int lo, int hi, const u16 *codes, u16 glyphBase, u16 notFound);
void            font_init(FWFont *font, const u8 *glyphData, const u8 *codeData);
int             coord_align_y(FWCoord y, int height);
int             coord_align_x(FWCoord x, int width);
void            text_table_draw_all(FWCanvas *canvas, FWTextTable *table);
FWTextItem     *text_table_get_item(FWTextTable *table, int index);
FWCellDef      *cell_data_get_cell(FWCellData *cellData, u32 index);
u32             cell_data_chr_size(const FWCellData *cellData);
void           *cell_data_get_chr(FWCellData *cellData);
void           *cell_data_get_oams(FWCellData *cellData, u32 index);
int             cell_data_oam_count(FWCellData *cellData, u32 index);
FWRect         *rect_table_get(FWRectTable *table, int index);
int             rect_table_count(const FWRectTable *table);


/*---------------------------------------------------------------------------*
  Name:         font_set_default_glyph

  Description:  sets the glyph drawn for unknown codes.

  Original:     0x02328B58
 *---------------------------------------------------------------------------*/
BOOL font_set_default_glyph(FWFont *font, u16 code)
{
    int     glyph = font_find_glyph(font, code);

    if (glyph != font->defaultGlyph)
    {
        font->defaultGlyph = (u16)glyph;
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         font_glyph_left

  Description:  left offset of the glyph of a code.

  Original:     0x02328B78
 *---------------------------------------------------------------------------*/
int font_glyph_left(const FWFont *font, u16 code)
{
    return font->widths[font_find_glyph(font, code) * 2];
}

/*---------------------------------------------------------------------------*
  Name:         font_text_height

  Description:  height of a text (lines separated by '\n').

  Original:     0x02328B8C
 *---------------------------------------------------------------------------*/
int font_text_height(const FWFont *font, const u16 *text, int lineGap)
{
    int     height = font->size.height;

    for (; *text; text++)
    {
        if (*text == '\n')
        {
            height += lineGap + font->size.height;
        }
    }
    return height;
}

/*---------------------------------------------------------------------------*
  Name:         font_text_width

  Description:  width of the widest line of a text.

  Original:     0x02328BAC
 *---------------------------------------------------------------------------*/
int font_text_width(const FWFont *font, const u16 *text, int charGap)
{
    int     maxWidth = 0;
    int     lineWidth = 0;

    while (text)
    {
        text = font_measure_line(font, text, &lineWidth, charGap);
        if (maxWidth < lineWidth)
        {
            maxWidth = lineWidth;
        }
    }
    return maxWidth;
}

/*---------------------------------------------------------------------------*
  Name:         font_measure_line

  Description:  measures one line of a text.

  Returns:      the next line, NULL at the end of the text

  Original:     0x02328BE0
 *---------------------------------------------------------------------------*/
const u16 *font_measure_line(const FWFont *font, const u16 *text, int *width, int charGap)
{
    int     lineWidth = 0;

    for (; *text; text++)
    {
        if (*text == '\n')
        {
            if (width)
            {
                if (lineWidth > charGap)
                {
                    lineWidth -= charGap;
                }
                *width = lineWidth;
            }
            return text + 1;
        }
        if (*text != '\r')
        {
            lineWidth += charGap + font_glyph_advance(font, *text);
        }
    }
    if (width)
    {
        if (lineWidth > charGap)
        {
            lineWidth -= charGap;
        }
        *width = lineWidth;
    }
    return NULL;
}

/*---------------------------------------------------------------------------*
  Name:         font_glyph_advance

  Description:  advance of the glyph of a code.

  Original:     0x02328C44
 *---------------------------------------------------------------------------*/
int font_glyph_advance(const FWFont *font, u16 code)
{
    return (font->widths + font_find_glyph(font, code) * 2)[1];
}

/*---------------------------------------------------------------------------*
  Name:         text_line_align_offset

  Description:  offset of a line of the given width in a text.

  Original:     0x02328D6C
 *---------------------------------------------------------------------------*/
int text_line_align_offset(FWCoord pos, int width)
{
    if (pos.lineAlign == 1)
    {
        return (width + 1) / 2;
    }
    if (pos.lineAlign != 2)
    {
        width = 0;
    }
    return width;
}

/*---------------------------------------------------------------------------*
  Name:         font_draw_glyph

  Description:  draws a glyph (dots of clear bits) at (x, y).

  Original:     0x02328DA0
 *---------------------------------------------------------------------------*/
void font_draw_glyph(const FWFont *font, FWCanvas *canvas, int x, int y, u16 glyph, int color)
{
    u16     bits = 0;
    u16     bitCount = 0;
    FWFontSize size = font->size;
    const u16 *glyphBits = font->glyphs + font->glyphWords * glyph;
    int     row;

    for (row = 0; row < size.height; row++)
    {
        int     col;

        for (col = 0; col < size.width; col++)
        {
            if (bitCount == 0)
            {
                bits = *glyphBits;
            }
            if (!(bits & 1))
            {
                canvas_plot(canvas, x + col, y + row, color);
            }
            bits >>= 1;
            if (++bitCount > 15)
            {
                bitCount = 0;
                glyphBits++;
            }
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         font_draw_char

  Description:  draws the glyph of a code.

  Original:     0x02328E3C
 *---------------------------------------------------------------------------*/
void font_draw_char(const FWFont *font, FWCanvas *canvas, int x, int y, u16 code, int color)
{
    font_draw_glyph(font, canvas, x, y, (u16)font_find_glyph(font, code), color);
}

/*---------------------------------------------------------------------------*
  Name:         canvas_plot

  Description:  plots a pixel unless the canvas only measures.

  Original:     0x02328E70
 *---------------------------------------------------------------------------*/
void canvas_plot(FWCanvas *canvas, int x, int y, int color)
{
    if (canvas->noDraw == 0)
    {
        canvas_put_pixel(canvas, x, y, color);
    }
}

/*---------------------------------------------------------------------------*
  Name:         canvas_put_pixel

  Description:  plots a pixel into the canvas.

  Original:     0x02328E84
 *---------------------------------------------------------------------------*/
void canvas_put_pixel(FWCanvas *canvas, int x, int y, int color)
{
    int     charX = x >> 3;
    int     charY = y >> 3;
    int     pixelX = x & 3;
    int     half = (x >> 2) & 1;
    int     pixelY = y & 7;
    int     width = canvas->width;
    int     stride = (width << 4) >> 3;
    u16    *chr = canvas->chr;

    if (x >= 0 && x < width && y >= 0 && y < canvas->height)
    {
        chr += charX * 16 + stride * charY;
        {
            u16    *pixels = &chr[half + pixelY * 2];  /* four 4-bit pixels */

            *pixels = (u16)((*pixels & ~(15 << (pixelX * 4))) | (((u8)color & 15) << (pixelX * 4)));
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         font_find_glyph

  Description:  glyph of a code.

  Note:         not byte-identical to the original (code generation only:
                the original keeps font->ranges in a register for the return);
                same behaviour, checked by emulation with tools/match/emucheck.py
                (tools/match/emucheck_suite.txt).

  Original:     0x02328F04
 *---------------------------------------------------------------------------*/
int font_find_glyph(const FWFont *font, u16 code)
{
    int     glyphBase = 0;
    int     i = 0;
    int     rangeCount = font->rangeCount;

    for (; i < rangeCount; i++)
    {
        if (font->ranges[i].first <= code && code <= font->ranges[i].last)
        {
            return glyphBase + code - font->ranges[i].first;
        }
        glyphBase += font->ranges[i].last - font->ranges[i].first + 1;
    }
    return font_search_code(code, 0, font->codeCount - 1, font->codes, (u16)glyphBase, font->defaultGlyph);
}

/*---------------------------------------------------------------------------*
  Name:         font_search_code

  Description:  binary search of a code.

  Original:     0x02328F7C
 *---------------------------------------------------------------------------*/
int font_search_code(u16 code, int lo, int hi, const u16 *codes, u16 glyphBase, u16 notFound)
{
    while (lo <= hi)
    {
        int     mid = lo + ((hi - lo) >> 1);

        if (codes[mid] > code)
        {
            hi = mid - 1;
        }
        else if (codes[mid] < code)
        {
            lo = mid + 1;
        }
        else
        {
            return glyphBase + mid;
        }
    }
    return notFound;
}

/*---------------------------------------------------------------------------*
  Name:         canvas_init

  Description:  initializes a canvas over a character buffer.

  Original:     0x02328FBC
 *---------------------------------------------------------------------------*/
void canvas_init(FWCanvas *canvas, void *chr, u16 width, u16 height, int noDraw, void *fonts)
{
    canvas->chr = chr;
    canvas->width = width;
    canvas->height = height;
    canvas->noDraw = (u16)noDraw;
    canvas->fonts = fonts;
}

/*---------------------------------------------------------------------------*
  Name:         font_init

  Description:  sets up a font from its glyph and code data.

  Original:     0x02328FCC
 *---------------------------------------------------------------------------*/
void font_init(FWFont *font, const u8 *glyphData, const u8 *codeData)
{
    font->glyphCount = *(u16 *)(glyphData + 6);
    font->size = *(FWFontSize *)(glyphData + 8);
    font->widths = glyphData + 10;
    font->glyphs = (const u16 *)(font->widths + font->glyphCount * 2);
    font->glyphWords = (s16)((font->size.width * font->size.height + 15) >> 4);
    font->defaultGlyph = 0;
    font->loaded = 1;
    font->enabled = 1;
    {
        const u32 *block = (const u32 *)(codeData + 8);

        font->codeCount = *(u16 *)(codeData + block[1] + 8);
        font->codes = (const u16 *)(codeData + 12 + block[1]);
    }
    font->rangeCount = *(u16 *)(codeData + *(u32 *)(codeData + 8) + 8);
    font->ranges = (const FWFontRange *)(codeData + 10 + *(u32 *)(codeData + 8));
}

/*---------------------------------------------------------------------------*
  Name:         coord_align_y / coord_align_x

  Description:  position of a box of the given size from an aligned
                coordinate.

  Original:     0x0232903C, 0x02329074
 *---------------------------------------------------------------------------*/
int coord_align_y(FWCoord y, int height)
{
    int     top = y.v;

    switch (y.align)
    {
    case 1:
        top -= (height + 1) / 2;
        break;
    case 2:
        top -= height;
        break;
    }
    return top;
}

int coord_align_x(FWCoord x, int width)
{
    int     left = x.v;

    switch (x.align)
    {
    case 1:
        left -= (width + 1) / 2;
        break;
    case 2:
        left -= width;
        break;
    }
    return left;
}

/*---------------------------------------------------------------------------*
  Name:         text_table_draw_all

  Description:  draws every text of a text table.

  Original:     0x023290F4
 *---------------------------------------------------------------------------*/
void text_table_draw_all(FWCanvas *canvas, FWTextTable *table)
{
    int     itemCount = table->count;
    int     i;
    FWTextItem *item = table->item;

    for (i = 0; i < itemCount; item++, i++)
    {
        if (item->text)
        {
            text_item_draw(canvas, item, (const u16 *)((u8 *)table + item->text));
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         text_table_get_item .. cell_data_oam_count

  Description:  text table and cell data accessors.

  Original:     0x0232912C .. 0x02329181
 *---------------------------------------------------------------------------*/
FWTextItem *text_table_get_item(FWTextTable *table, int index)
{
    int     itemCount = table->count;
    FWTextItem *item = table->item;

    if (index < 0 || index >= itemCount)
    {
        return NULL;
    }
    return &item[index];
}

FWCellDef *cell_data_get_cell(FWCellData *cellData, u32 index)
{
    return (FWCellDef *)((u8 *)cellData + cellData->cells) + index;
}

u32 cell_data_chr_size(const FWCellData *cellData)
{
    return cellData->chrSize;
}

void *cell_data_get_chr(FWCellData *cellData)
{
    return (u8 *)cellData + cellData->chr;
}

void *cell_data_get_oams(FWCellData *cellData, u32 index)
{
    u8     *oams = (u8 *)cellData + cellData->oam;
    FWCellDef *cells = (FWCellDef *)((u8 *)cellData + cellData->cells);

    return oams + cells[index].firstOam * 12;
}

int cell_data_oam_count(FWCellData *cellData, u32 index)
{
    FWCellDef *cells = (FWCellDef *)((u8 *)cellData + cellData->cells);

    return cells[index].oamCount;
}

/*---------------------------------------------------------------------------*
  Name:         rect_table_get / rect_table_count

  Description:  rectangle table accessors.

  Original:     0x02329200, 0x02329230
 *---------------------------------------------------------------------------*/
FWRect *rect_table_get(FWRectTable *table, int index)
{
    FWRect *rect = table->rect;

    if (index < 0 || index >= rect_table_count(table))
    {
        return NULL;
    }
    return &rect[index];
}

int rect_table_count(const FWRectTable *table)
{
    return table->count;
}
