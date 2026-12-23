/* nioufw-cc: 2004/b56 */
/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_screen_cell.c

  logo_anim_draw_scaled of the boot screen, kept apart from boot_screen.c only for
  the compiler (2-byte structures passed by value without moving sp:
  mwccarm 2.0 build 56, see boot_calendar.c).

  Original functions: 0x02321ABC (Thumb).
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_screen_cell.c --asm
 *---------------------------------------------------------------------------*/

#include "boot_obj.h"



/* declared as bytes here: as a structure object, the compiler folds the +8 of the first entry into
   the literal pool (the original adds it to the loaded address) */
extern u8 gui_logo_cell_tbl[];          /* 0x023A54FC */
extern FWCellData gui_logo_cells;       /* 0x023D3970 */

void            logo_anim_draw_scaled(int cell, int x, int y, int pltt, fx32 scale);

/*---------------------------------------------------------------------------*
  Name:         logo_anim_draw_scaled

  Description:  draws one cell as affine OBJ (double size), scaled by scale.

  Note:         not byte-identical to the original (code generation only,
                4 bytes, mwccarm 2004/b56: in the OR building attr01 the
                registers of `shape` and of the position word are swapped;
                every association / named-operand / declaration form gives
                the same). Reading both offsets through `ent` gives the
                original ent/oam registers. Same behaviour, checked by
                emulation with tools/match/emucheck.py
                (tools/match/emucheck_suite.txt).

  Original:     0x02321ABC
 *---------------------------------------------------------------------------*/
void logo_anim_draw_scaled(int cell, int x, int y, int pltt, fx32 scale)
{
    FWCellTbl *cellTable = (FWCellTbl *)gui_logo_cell_tbl;
    FWCellEntry *entry = &cellTable->entry[cell];
    FWCellOam *oam = cell_data_get_oams(&gui_logo_cells, entry->index);
    FWCellDef *cellSize = cell_data_get_cell(&gui_logo_cells, entry->index);
    int     oamCount = cell_data_oam_count(&gui_logo_cells, entry->index);

    x += coord_align_x(entry->ox, cellSize->width);
    y += coord_align_y(entry->oy, cellSize->height);
    if (scale)
    {
        MtxFx22 mtx;
        int     i;
        int     plttBits;

        mtx._11 = scale;
        mtx._00 = scale;
        mtx._10 = 0;
        mtx._01 = 0;
        plttBits = pltt << 12;
        for (i = 0; i < oamCount; i++, oam++)
        {
            GXOamAttr attr;
            u16     attr2 = oam->charName;
            u32     shape = (u32)(oam->oam.shape << 14 | oam->oam.size << 30);

            attr.attr01 = (shape | (((x + oam->oam.x - ((u32)cellSize->width >> 1)) & 0x1FF) << 16 | ((y + oam->oam.y - ((u32)cellSize->height >> 1)) & 0xFF))) | 0x300;
            attr.attr2 = (u16)(plttBits | attr2);
            (void)obj_append_oam(obj_get_main_mgr(), &attr, &mtx);
        }
    }
}
