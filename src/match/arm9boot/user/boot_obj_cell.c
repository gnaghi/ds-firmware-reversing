/* nioufw-cc: 2004/b56 */
/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_obj_cell.c

  obj_draw_cell_entry of the OBJ layer, kept apart from boot_obj.c only for the
  compiler: it passes 2-byte structures by value through [sp-4] without
  moving sp (mwccarm 2.0 build 56), while the rest of the unit needs
  mwccarm 1.2 (see boot_calendar.c and docs/method/partial_matches.md).

  Original functions: 0x02323CA8 (Thumb).
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_obj_cell.c --asm
 *---------------------------------------------------------------------------*/

#include "boot_obj.h"

/*---------------------------------------------------------------------------*
  Name:         obj_draw_cell_entry

  Description:  draws one cell of a cell table at (x, y), anchored by the
                entry offsets.

  Original:     0x02323CA8
 *---------------------------------------------------------------------------*/
BOOL obj_draw_cell_entry(void *cellData, FWCellTbl *cellTable, FWOamMgr *mgr, int cell, int x, int y, int pltt, int objMode, int priority)
{
    FWCellEntry *entry = &cellTable->entry[cell];
    FWCellDef *cellSize = cell_data_get_cell(cellData, entry->index);

    x += coord_align_x(cellTable->entry[cell].ox, cellSize->width);
    y += coord_align_y(entry->oy, cellSize->height);
    return obj_append_cell(cellData, mgr, x, y, pltt, objMode, priority, entry->index);
}
