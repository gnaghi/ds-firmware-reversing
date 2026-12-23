/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_label.c

  Labels: texts of the text tables (or given strings) drawn into OBJ
  characters, one label list per engine, characters transferred once.

  Original functions: 0x023245EC .. 0x02324C6B (Thumb), except
                      label_draw_text_part / text_item_get_bounds (boot_label_text.c).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_label.c --asm
 *---------------------------------------------------------------------------*/

#include "boot_obj.h"
#include "boot_label.h"

static FWLabelList sLabelList[2];       /* 0x023343AC: main, sub */
static u8       sLabelChr[2][0x10000] ATTRIBUTE_ALIGN(32);  /* 0x023343DC */
extern FWFont   fwFont[4];              /* 0x023543DC (boot_text.c) */

/*---------------------------------------------------------------------------*
  Name:         label_setup

  Description:  sets up a label from item index of a text table: text
                (textId, the item text or str), position, size; with alloc,
                appends it to the list and allocates its characters. Draws
                the text into the characters.

  Original:     0x023245EC
 *---------------------------------------------------------------------------*/
void label_setup(FWLabelList *list, FWLabel *label, void *textTable, u16 itemIndex, int textId,
                  const u16 *string, BOOL allocate, int color)
{
    int     i;
    const u16 *labelText;
    int     partY;
    u32     charName;
    int     objWidth;
    int     objHeight;
    int     x;
    int     y;
    int     width;
    int     height;
    u16     placeholder[2] = { 'X', 0 };

    if (textId == 0xFFFF)
    {
        FWTextItem *item = text_table_get_item(textTable, itemIndex);

        if (item->text)
        {
            labelText = (const u16 *)((u8 *)textTable + item->text);
        }
        else
        {
            labelText = placeholder;
        }
    }
    else
    {
        labelText = msg_get(textId);
        if (*labelText == 0)
        {
            labelText = placeholder;
        }
    }
    if (string)
    {
        labelText = string;
    }
    text_item_get_bounds(textTable, itemIndex, &x, &y, &width, &height, labelText);
    label->owner = list;
    label->data = textTable;
    label->textId = (u16)textId;
    label->index = itemIndex;
    label->loaded = FALSE;
    label->pltt = text_table_get_item(textTable, itemIndex)->pltt;
    label->x = (s16)x;
    label->y = (s16)y;
    label->w = (u8)width;
    label->h = (u8)height;
    if (allocate)
    {
        NNS_FndAppendListObject(&list->list, label);
        label->charName = list->chrNext;
        label->shape = label_shape_for_size(width, height);
        obj_shape_size(label->shape, &objWidth, &objHeight);
        label->count = (u16)((width - 1) / objWidth + 1);
    }
    else
    {
        obj_shape_size(label->shape, &objWidth, &objHeight);
    }
    charName = label->charName;
    for (i = 0, partY = 0; i < label->count; i++)
    {
        charName += label_draw_text_part(list, textTable, itemIndex, objWidth * i, partY, objWidth, objHeight, charName, x, y, labelText, color);
    }
    if (allocate)
    {
        list->chrNext = (u16)charName;
    }
}

/*---------------------------------------------------------------------------*
  Name:         label_shape_for_size

  Description:  OBJ shape for a w x h text: 16x16, 32x16, 32x32, 64x32 or
                64x64.

  Original:     0x023248DC
 *---------------------------------------------------------------------------*/
GXOamShape label_shape_for_size(int width, int height)
{
    int     charsWide = (width - 1) / 8 + 1;
    int     charsHigh = (height - 1) / 8 + 1;

    if (charsWide <= 2)
    {
        if (charsHigh <= 2)
        {
            return GX_OAM_SHAPE_16x16;
        }
        return GX_OAM_SHAPE_32x32;
    }
    if (charsWide <= 4)
    {
        if (charsHigh <= 2)
        {
            return GX_OAM_SHAPE_32x16;
        }
        if (charsHigh <= 4)
        {
            return GX_OAM_SHAPE_32x32;
        }
        return GX_OAM_SHAPE_64x64;
    }
    if (charsHigh <= 2)
    {
        return GX_OAM_SHAPE_32x16;
    }
    if (charsHigh <= 4)
    {
        return GX_OAM_SHAPE_64x32;
    }
    return GX_OAM_SHAPE_64x64;
}

/*---------------------------------------------------------------------------*
  Name:         obj_shape_size

  Description:  size in dots of an OBJ shape.

  Original:     0x0232494C
 *---------------------------------------------------------------------------*/
void obj_shape_size(GXOamShape shape, int *width, int *height)
{
    int     shapeWidth;
    int     shapeHeight;

    switch (shape)
    {
    case GX_OAM_SHAPE_8x8:
        shapeHeight = shapeWidth = 8;
        break;
    case GX_OAM_SHAPE_16x16:
        shapeHeight = shapeWidth = 16;
        break;
    case GX_OAM_SHAPE_32x32:
        shapeHeight = shapeWidth = 32;
        break;
    case GX_OAM_SHAPE_64x64:
        shapeHeight = shapeWidth = 64;
        break;
    case GX_OAM_SHAPE_16x8:
        shapeWidth = 16;
        shapeHeight = 8;
        break;
    case GX_OAM_SHAPE_32x8:
        shapeWidth = 32;
        shapeHeight = 8;
        break;
    case GX_OAM_SHAPE_32x16:
        shapeWidth = 32;
        shapeHeight = 16;
        break;
    case GX_OAM_SHAPE_64x32:
        shapeWidth = 64;
        shapeHeight = 32;
        break;
    case GX_OAM_SHAPE_8x16:
        shapeWidth = 8;
        shapeHeight = 16;
        break;
    case GX_OAM_SHAPE_8x32:
        shapeWidth = 8;
        shapeHeight = 32;
        break;
    case GX_OAM_SHAPE_16x32:
        shapeWidth = 16;
        shapeHeight = 32;
        break;
    case GX_OAM_SHAPE_32x64:
        shapeWidth = 32;
        shapeHeight = 64;
        break;
    }
    *width = shapeWidth;
    *height = shapeHeight;
}

/*---------------------------------------------------------------------------*
  Name:         label_list_transfer

  Description:  transfers the characters of the labels not yet transferred.

  Original:     0x02324A3C
 *---------------------------------------------------------------------------*/
void label_list_transfer(FWLabelList *list)
{
    FWLabel *label = NULL;

    while ((label = NNS_FndGetNextListObject(&list->list, label)) != NULL)
    {
        if (!label->loaded)
        {
            label_transfer(label);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         label_transfer

  Description:  transfers the characters of a label to the OBJ VRAM.

  Original:     0x02324A6C
 *---------------------------------------------------------------------------*/
void label_transfer(FWLabel *label)
{
    u32     bufOffset = (u32)(label->charName - label->owner->chrBase) << 7;
    u32     vramOffset = (u32)label->charName << 7;
    int     objWidth;
    int     objHeight;
    u32     size;

    obj_shape_size(label->shape, &objWidth, &objHeight);
    size = (u32)(label->count * (objWidth * objHeight) / 2);
    DC_StoreRange(label->owner->chrBuf + bufOffset, size);
    if (label->owner->main)
    {
        GX_LoadOBJ(label->owner->chrBuf + bufOffset, vramOffset, size);
    }
    else
    {
        GXS_LoadOBJ(label->owner->chrBuf + bufOffset, vramOffset, size);
    }
    label->loaded = TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         label_set_string_color .. label_add_text

  Description:  label_setup with defaults: redraw a label with a string, a
                text table item or a text id; set up a new label.

  Original:     0x02324AD8 .. 0x02324BE7
 *---------------------------------------------------------------------------*/
void label_set_string_color(FWLabel *label, const u16 *string, int color)
{
    label_setup(label->owner, label, label->data, label->index, 0xFFFF, string, FALSE, color);
}

void label_set_string(FWLabel *label, const u16 *string)
{
    label_setup(label->owner, label, label->data, label->index, 0xFFFF, string, FALSE, -1);
}

void label_set_item(FWLabel *label, void *textTable, u16 itemIndex)
{
    label_setup(label->owner, label, textTable, itemIndex, 0xFFFF, NULL, FALSE, -1);
}

void label_set_text(FWLabel *label, void *textTable, int textId)
{
    int     itemIndex = text_get_item_index(textId);

    label_setup(label->owner, label, textTable, (u16)itemIndex, textId, NULL, FALSE, -1);
}

void label_add_item(FWLabelList *list, FWLabel *label, void *textTable, u16 itemIndex)
{
    label_setup(list, label, textTable, itemIndex, 0xFFFF, NULL, TRUE, -1);
}

void label_add_text(FWLabelList *list, FWLabel *label, void *textTable, int textId)
{
    label_setup(list, label, textTable, text_get_item_index(textId), textId, NULL, TRUE, -1);
}

/*---------------------------------------------------------------------------*
  Name:         label_list_init

  Description:  initializes a label list whose characters start at byte
                offset chrOffset of the OBJ VRAM.

  Original:     0x02324BE8
 *---------------------------------------------------------------------------*/
void label_list_init(FWLabelList *list, int chrOffset)
{
    NNS_FndInitList(&list->list, 0);
    msg_set_language(FW_CONFIG_OPTION.language);
    list->chrBase = (u16)(chrOffset >> 7);
    list->chrNext = (u16)(chrOffset >> 7);
    MI_CpuClearFast(list->chrBuf, sizeof(sLabelChr[0]));
}

/*---------------------------------------------------------------------------*
  Name:         label_get_sub_list / label_get_main_list

  Description:  label list of the sub / main engine.

  Original:     0x02324C28, 0x02324C44
 *---------------------------------------------------------------------------*/
FWLabelList *label_get_sub_list(void)
{
    sLabelList[1].main = FALSE;
    sLabelList[1].chrBuf = sLabelChr[1];
    return &sLabelList[1];
}

FWLabelList *label_get_main_list(void)
{
    sLabelList[0].main = TRUE;
    sLabelList[0].chrBuf = sLabelChr[0];
    return &sLabelList[0];
}

/*---------------------------------------------------------------------------*
  Name:         font_get_alt .. font_get_label

  Description:  fonts 1, 0, 0.

  Original:     0x02324C58, 0x02324C60, 0x02324C68
 *---------------------------------------------------------------------------*/
FWFont *font_get_alt(void)
{
    return &fwFont[1];
}

FWFont *font_get_main(void)
{
    return &fwFont[0];
}

FWFont *font_get_label(void)
{
    return &fwFont[0];
}
