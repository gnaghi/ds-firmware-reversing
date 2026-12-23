/* nioufw-cc: 2004/b56 */
/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_label_text.c

  Labels: text layout and drawing of one OBJ of a label. These functions pass
  a 2-byte coordinate by value through [sp-4] without moving sp, which only
  mwccarm 2004/b56 does (see boot_screen_cell.c).

  Original functions: 0x02324740, 0x02324868 (Thumb).
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_label_text.c --asm
 *---------------------------------------------------------------------------*/

#include "boot_label.h"

/*---------------------------------------------------------------------------*
  Name:         label_draw_text_part

  Description:  draws the part (ox, oy, cw x ch) of the text of a label into
                its characters from chr.

  Returns:      number of characters used (in units of 4)

  Original:     0x02324740
 *---------------------------------------------------------------------------*/
int label_draw_text_part(FWLabelList *list, void *textTable, u16 itemIndex, int partX, int partY, int partWidth, int partHeight,
                 u32 charName, int x, int y, const u16 *text, int color)
{
    int     charCount = (partWidth / 8) * (partHeight / 8);
    u32     bufOffset = (charName - list->chrBase) << 7;
    FWFont *font = font_get_label();
    FWTextItem *item;
    FWTextPos pos;
    FWCanvas canvas;

    (void)text_table_get_item(textTable, itemIndex);
    MI_CpuClearFast(list->chrBuf + bufOffset, (u32)(partWidth * partHeight / 2));
    canvas_init(&canvas, list->chrBuf + bufOffset, (u16)partWidth, (u16)partHeight, 0, font);
    item = text_table_get_item(textTable, itemIndex);
    pos.x = item->pos.x;
    pos.x.v -= x + partX;
    pos.y = item->pos.y;
    pos.y.v -= y + partY;
    font_draw_text(font + item->font, &canvas, pos.x, pos.y, item->dx, item->dy, text,
                 color == -1 ? item->color : color);
    return charCount / 4;
}

/*---------------------------------------------------------------------------*
  Name:         text_item_get_bounds

  Description:  position and size of the text of item index of a text table.

  Original:     0x02324868
 *---------------------------------------------------------------------------*/
void text_item_get_bounds(void *textTable, u16 itemIndex, int *x, int *y, int *width, int *height, const u16 *text)
{
    FWTextItem *item = text_table_get_item(textTable, itemIndex);

    *width = font_text_width(font_get_label() + item->font, text, item->dx);
    *height = font_text_height(font_get_label() + item->font, text, item->dy);
    *x = coord_align_x(item->pos.x, *width);
    *y = coord_align_y(item->pos.y, *height);
}
