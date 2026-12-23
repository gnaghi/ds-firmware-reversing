/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_obj.c

  OBJ layer of the ARM9 boot: software OAM buffers (one per engine, with
  affine parameters), labels, cells of cell tables drawn as OBJ.

  Original functions: 0x0232373C .. (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_obj.c --asm
 *---------------------------------------------------------------------------*/

#include "boot_obj.h"

static FWOamWork sOamWork;              /* 0x02333120 */

/*---------------------------------------------------------------------------*
  Name:         label_draw

  Description:  draws a label at (x, y) with an OBJ priority and an OBJ mode.

  Original:     0x0232373C
 *---------------------------------------------------------------------------*/
void label_draw(FWLabel *label, int x, int y, int priority, int objMode)
{
    FWOamMgr *mgr;
    int     charsPerObj;
    int     i;
    int     charName;
    int     objY;
    int     palette;
    GXOamShape shape;

    if (label->owner->main)
    {
        mgr = obj_get_main_mgr();
    }
    else
    {
        mgr = obj_get_sub_mgr();
    }
    charsPerObj = obj_shape_char_count(label->shape) / 4;
    for (i = 0; i < label->count; i++)
    {
        GXOamAttr oam;
        int     objX;

        palette = label->pltt;
        charName = label->charName + charsPerObj * i;
        shape = label->shape;
        objY = label->y + y;
        objX = (label->x + x + i * obj_shape_width(shape)) & 0x1FF;

        oam.attr01 = (u32)(objX << 16 | (shape | ((objY & 0xFF) | (objMode << 10))));
        oam.attr2 = (u16)((palette << 12) | (charName | (priority << 10)));
        (void)obj_append_oam(mgr, &oam, NULL);
    }
}

/*---------------------------------------------------------------------------*
  Name:         obj_shape_width

  Description:  width in dots of an OBJ shape.

  Original:     0x023237EC
 *---------------------------------------------------------------------------*/
int obj_shape_width(GXOamShape shape)
{
    switch (shape)
    {
    case GX_OAM_SHAPE_8x8:
    case GX_OAM_SHAPE_8x16:
    case GX_OAM_SHAPE_8x32:
        return 8;
    case GX_OAM_SHAPE_16x16:
    case GX_OAM_SHAPE_16x8:
    case GX_OAM_SHAPE_16x32:
        return 16;
    case GX_OAM_SHAPE_32x32:
    case GX_OAM_SHAPE_32x8:
    case GX_OAM_SHAPE_32x16:
    case GX_OAM_SHAPE_32x64:
        return 32;
    case GX_OAM_SHAPE_64x64:
    case GX_OAM_SHAPE_64x32:
        return 64;
    }
    return 0;
}

/*---------------------------------------------------------------------------*
  Name:         obj_shape_char_count

  Description:  number of 8x8 characters of an OBJ shape.

  Original:     0x0232389C
 *---------------------------------------------------------------------------*/
int obj_shape_char_count(GXOamShape shape)
{
    switch (shape)
    {
    case GX_OAM_SHAPE_8x8:
        return 1;
    case GX_OAM_SHAPE_16x8:
    case GX_OAM_SHAPE_8x16:
        return 2;
    case GX_OAM_SHAPE_16x16:
    case GX_OAM_SHAPE_32x8:
    case GX_OAM_SHAPE_8x32:
        return 4;
    case GX_OAM_SHAPE_32x16:
    case GX_OAM_SHAPE_16x32:
        return 8;
    case GX_OAM_SHAPE_32x32:
        return 16;
    case GX_OAM_SHAPE_64x32:
    case GX_OAM_SHAPE_32x64:
        return 32;
    case GX_OAM_SHAPE_64x64:
        return 64;
    }
    return 0;
}

/*---------------------------------------------------------------------------*
  Name:         obj_append_oam

  Description:  appends an OBJ (and its affine parameters when mtx is given).

  Returns:      FALSE when the buffer is full

  Original:     0x0232395C
 *---------------------------------------------------------------------------*/
BOOL obj_append_oam(FWOamMgr *mgr, const GXOamAttr *oam, const MtxFx22 *mtx)
{
    int     oamIndex = mgr->count;

    if (oamIndex == 127)
    {
        return FALSE;
    }
    if (mtx && mgr->affineCount == 31)
    {
        return FALSE;
    }
    mgr->oam[oamIndex] = *oam;
    mgr->oam[mgr->count].rsParam = (u32)(mtx ? mgr->affineCount : 0);
    if (mtx)
    {
        mgr->affine[mgr->affineCount] = *mtx;
        mgr->affineCount++;
    }
    mgr->count++;
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         obj_draw_cell_all .. obj_draw_cell_origin

  Description:  obj_draw_cell_entry with some arguments defaulted to -1 (or 0).

  Original:     0x023239F0 .. 0x02323C4D
 *---------------------------------------------------------------------------*/
BOOL obj_draw_cell_all(FWOamMgr *mgr, void *cellData, FWCellTbl *cellTable, int cell, int x, int y, int pltt, int objMode, int priority)
{
    return obj_draw_cell_entry(cellData, cellTable, mgr, cell, x, y, pltt, objMode, priority);
}

BOOL obj_draw_cell_mode_prio(FWOamMgr *mgr, void *cellData, FWCellTbl *cellTable, int cell, int x, int y, int objMode, int priority)
{
    return obj_draw_cell_entry(cellData, cellTable, mgr, cell, x, y, -1, objMode, priority);
}

BOOL obj_draw_cell_pltt_prio(FWOamMgr *mgr, void *cellData, FWCellTbl *cellTable, int cell, int x, int y, int pltt, int priority)
{
    return obj_draw_cell_entry(cellData, cellTable, mgr, cell, x, y, pltt, -1, priority);
}

BOOL obj_draw_cell_origin_pltt_prio(FWOamMgr *mgr, void *cellData, FWCellTbl *cellTable, int cell, int pltt, int priority)
{
    return obj_draw_cell_entry(cellData, cellTable, mgr, cell, 0, 0, pltt, -1, priority);
}

BOOL obj_draw_cell_prio(FWOamMgr *mgr, void *cellData, FWCellTbl *cellTable, int cell, int x, int y, int priority)
{
    return obj_draw_cell_entry(cellData, cellTable, mgr, cell, x, y, -1, -1, priority);
}

BOOL obj_draw_cell_origin_prio(FWOamMgr *mgr, void *cellData, FWCellTbl *cellTable, int cell, int priority)
{
    return obj_draw_cell_entry(cellData, cellTable, mgr, cell, 0, 0, -1, -1, priority);
}

BOOL obj_draw_cell_pltt_mode(FWOamMgr *mgr, void *cellData, FWCellTbl *cellTable, int cell, int x, int y, int pltt, int objMode)
{
    return obj_draw_cell_entry(cellData, cellTable, mgr, cell, x, y, pltt, objMode, -1);
}

BOOL obj_draw_cell_mode(FWOamMgr *mgr, void *cellData, FWCellTbl *cellTable, int cell, int x, int y, int objMode)
{
    return obj_draw_cell_entry(cellData, cellTable, mgr, cell, x, y, -1, objMode, -1);
}

BOOL obj_draw_cell_origin_mode(FWOamMgr *mgr, void *cellData, FWCellTbl *cellTable, int cell, int objMode)
{
    return obj_draw_cell_entry(cellData, cellTable, mgr, cell, 0, 0, -1, objMode, -1);
}

BOOL obj_draw_all_cells_mode(FWOamMgr *mgr, void *cellData, FWCellTbl *cellTable, int objMode)
{
    return obj_draw_cell_table(cellData, cellTable, mgr, 0, 0, -1, objMode, -1);
}

BOOL obj_draw_cell_pltt(FWOamMgr *mgr, void *cellData, FWCellTbl *cellTable, int cell, int x, int y, int pltt)
{
    return obj_draw_cell_entry(cellData, cellTable, mgr, cell, x, y, pltt, -1, -1);
}

BOOL obj_draw_cell_origin_pltt(FWOamMgr *mgr, void *cellData, FWCellTbl *cellTable, int cell, int pltt)
{
    return obj_draw_cell_entry(cellData, cellTable, mgr, cell, 0, 0, pltt, -1, -1);
}

BOOL obj_draw_cell(FWOamMgr *mgr, void *cellData, FWCellTbl *cellTable, int cell, int x, int y)
{
    return obj_draw_cell_entry(cellData, cellTable, mgr, cell, x, y, -1, -1, -1);
}

BOOL obj_draw_cell_origin(FWOamMgr *mgr, void *cellData, FWCellTbl *cellTable, int cell)
{
    return obj_draw_cell_entry(cellData, cellTable, mgr, cell, 0, 0, -1, -1, -1);
}

/*---------------------------------------------------------------------------*
  Name:         obj_draw_cell_table

  Description:  draws every cell of a cell table.

  Original:     0x02323C50
 *---------------------------------------------------------------------------*/
BOOL obj_draw_cell_table(void *cellData, FWCellTbl *cellTable, FWOamMgr *mgr, int x, int y, int pltt, int objMode, int priority)
{
    int     cellCount = cellTable->count;
    int     i;

    for (i = 0; i < cellCount; i++)
    {
        if (!obj_draw_cell_entry(cellData, cellTable, mgr, i, x, y, pltt, objMode, priority))
        {
            return FALSE;
        }
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         obj_append_cell

  Description:  appends the OBJ of a cell, moved to (x, y), with the
                character offset of its data and optional palette, OBJ mode
                and priority (-1: keep the cell value).

  Original:     0x02323D10
 *---------------------------------------------------------------------------*/
BOOL obj_append_cell(void *cellData, FWOamMgr *mgr, int x, int y, int pltt, int objMode, int priority, u32 cell)
{
    int     oamCount = cell_data_oam_count(cellData, cell);
    FWCellOam *cellOam = cell_data_get_oams(cellData, cell);
    u32     charOffset;
    int     i;

    (void)cell_data_get_cell(cellData, cell);
    charOffset = 0;
    for (i = 0; i < mgr->chrCount; i++)
    {
        if (mgr->chr[i].data == cellData)
        {
            charOffset = mgr->chr[i].offset >> 7;
        }
    }
    for (i = 0; i < oamCount; i++, cellOam++)
    {
        GXOamAttr *oam = &mgr->oam[mgr->count];

        *oam = cellOam->oam;
        oam->attr2 = (u16)((oam->attr2 & ~GX_OAM_ATTR2_NAME_MASK) | (cellOam->charName + charOffset));
        oam->x = oam->x + x;
        oam->y = oam->y + y;
        if (pltt >= 0)
        {
            oam->cParam = pltt;
        }
        if (objMode >= 0)
        {
            oam->objMode = objMode;
        }
        if (priority >= 0)
        {
            oam->priority = priority;
        }
        mgr->count++;
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         obj_get_sub_mgr

  Description:  OAM manager of the sub engine.

  Original:     0x02323E38
 *---------------------------------------------------------------------------*/
FWOamMgr *obj_get_sub_mgr(void)
{
    return &sOamWork.mgr[1];
}

/*---------------------------------------------------------------------------*
  Name:         obj_get_main_mgr

  Description:  OAM manager of the main engine.

  Original:     0x02323E40
 *---------------------------------------------------------------------------*/
FWOamMgr *obj_get_main_mgr(void)
{
    return &sOamWork.mgr[0];
}

/*---------------------------------------------------------------------------*
  Name:         obj_vblank_transfer

  Description:  transfers both OAM buffers (VBlank).

  Original:     0x02323E48
 *---------------------------------------------------------------------------*/
void obj_vblank_transfer(void)
{
    if (sOamWork.load)
    {
        GX_LoadOAM(sOamWork.mgr[0].oam, 0, sizeof(sOamWork.mgr[0].oam));
        GXS_LoadOAM(sOamWork.mgr[1].oam, 0, sizeof(sOamWork.mgr[1].oam));
    }
}

/*---------------------------------------------------------------------------*
  Name:         obj_end_frame

  Description:  closes the frame: hides the unused OBJ, writes the affine
                parameters, flushes both buffers and enables their transfer.

  Original:     0x02323E80
 *---------------------------------------------------------------------------*/
void obj_end_frame(void)
{
    int     i;

    MI_CpuFillFast(&sOamWork.mgr[0].oam[sOamWork.mgr[0].count], 192,
                   (128 - sOamWork.mgr[0].count) * sizeof(GXOamAttr));
    MI_CpuFillFast(&sOamWork.mgr[1].oam[sOamWork.mgr[1].count], 192,
                   (128 - sOamWork.mgr[1].count) * sizeof(GXOamAttr));
    for (i = 0; i < 32; i++)
    {
        G2_SetOBJAffine((GXOamAffine *)sOamWork.mgr[0].oam + i, &sOamWork.mgr[0].affine[i]);
        G2_SetOBJAffine((GXOamAffine *)sOamWork.mgr[1].oam + i, &sOamWork.mgr[1].affine[i]);
    }
    DC_StoreRange(sOamWork.mgr[0].oam, sizeof(sOamWork.mgr[0].oam));
    DC_StoreRange(sOamWork.mgr[1].oam, sizeof(sOamWork.mgr[1].oam));
    sOamWork.load = 1;
    SVC_WaitVBlankIntr();
}

/*---------------------------------------------------------------------------*
  Name:         obj_begin_frame

  Description:  starts a frame: empties both buffers, stops their transfer.

  Original:     0x02323F60
 *---------------------------------------------------------------------------*/
void obj_begin_frame(void)
{
    sOamWork.mgr[0].count = sOamWork.mgr[1].count = 0;
    sOamWork.mgr[0].affineCount = sOamWork.mgr[1].affineCount = 0;
    sOamWork.load = 0;
}

/*---------------------------------------------------------------------------*
  Name:         obj_load_cell_chars

  Description:  loads the characters of cell data after those already loaded
                and records their offset.

  Original:     0x02323F7C
 *---------------------------------------------------------------------------*/
void obj_load_cell_chars(FWOamMgr *mgr, void *cellData)
{
    mgr->chr[mgr->chrCount].data = cellData;
    mgr->chr[mgr->chrCount].offset = mgr->chrOffset;
    if (mgr == &sOamWork.mgr[0])
    {
        GX_LoadOBJ(cell_data_get_chr(cellData), mgr->chrOffset, (u32)cell_data_chr_size(cellData));
    }
    else
    {
        GXS_LoadOBJ(cell_data_get_chr(cellData), mgr->chrOffset, (u32)cell_data_chr_size(cellData));
    }
    mgr->chrOffset += cell_data_chr_size(cellData);
    mgr->chrCount++;
}

/*---------------------------------------------------------------------------*
  Name:         obj_reset_mgr

  Description:  resets an OAM manager.

  Original:     0x02324010
 *---------------------------------------------------------------------------*/
void obj_reset_mgr(FWOamMgr *mgr)
{
    int     i;

    for (i = 0; i < 4; i++)
    {
        mgr->chr[i].data = NULL;
        mgr->chr[i].offset = 0;
    }
    mgr->chrCount = 0;
    mgr->chrOffset = 0;
    mgr->count = 0;
    mgr->affineCount = 0;
}
