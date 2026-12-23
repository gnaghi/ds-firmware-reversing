/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include: NITRO SDK v2.0RC3/build/libraries/gx/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_gx.c

  VRAM bank setters of the firmware: GX_SetBankForBG / OBJ / SubBG /
  SubOBJ (NitroSDK gx_vramcnt.c) reduced to the one bank each is used with
  (A, B, C, D), sharing the SDK VRAM state.

  Also the BG2 / BG3 character and screen base getters (text BGs only,
  no BG mode test), linked instead of the gx_bgcnt.c ones.

  Original functions: 0x02326B84 .. 0x02326D6F (Thumb; the two main engine
                      screen getters are ARM, boot_gx_arm.c).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_gx.c --asm
 *---------------------------------------------------------------------------*/

#include <nitro.h>
#include "gxstate.h"

extern void     GX_VRAMCNT_SetLCDC_(int lcdc);  /* gx_vramcnt.c */

void            gx_set_bank_sub_obj(GXVRamSubOBJ obj);
void            gx_set_bank_sub_bg(GXVRamSubBG bg);
void            gx_set_bank_obj(GXVRamOBJ obj);
void            gx_set_bank_bg(GXVRamBG bg);

/*---------------------------------------------------------------------------*
  Name:         G2S_GetBG3CharPtr .. G2S_GetBG2ScrPtr

  Description:  character / screen base of BG2 and BG3 (text BGs).

  Original:     0x02326B84 .. 0x02326C81
 *---------------------------------------------------------------------------*/
void *G2S_GetBG3CharPtr(void)
{
    return (void *)(HW_DB_BG_VRAM + ((((u32)reg_G2S_DB_BG3CNT & REG_G2S_DB_BG3CNT_CHARBASE_MASK)
                                       >> REG_G2S_DB_BG3CNT_CHARBASE_SHIFT) << 14));
}

void *G2_GetBG3CharPtr(void)
{
    u32     bg = reg_G2_BG3CNT;
    u32     base = HW_BG_VRAM + (((reg_GX_DISPCNT & REG_GX_DISPCNT_BGCHAROFFSET_MASK)
                                  >> REG_GX_DISPCNT_BGCHAROFFSET_SHIFT) << 16);

    return (void *)(base + (((bg & REG_G2_BG3CNT_CHARBASE_MASK) >> REG_G2_BG3CNT_CHARBASE_SHIFT) << 14));
}

void *G2S_GetBG2CharPtr(void)
{
    return (void *)(HW_DB_BG_VRAM + ((((u32)reg_G2S_DB_BG2CNT & REG_G2S_DB_BG2CNT_CHARBASE_MASK)
                                       >> REG_G2S_DB_BG2CNT_CHARBASE_SHIFT) << 14));
}

void *G2_GetBG2CharPtr(void)
{
    u32     bg = reg_G2_BG2CNT;
    u32     base = HW_BG_VRAM + (((reg_GX_DISPCNT & REG_GX_DISPCNT_BGCHAROFFSET_MASK)
                                  >> REG_GX_DISPCNT_BGCHAROFFSET_SHIFT) << 16);

    return (void *)(base + (((bg & REG_G2_BG2CNT_CHARBASE_MASK) >> REG_G2_BG2CNT_CHARBASE_SHIFT) << 14));
}

void *G2S_GetBG3ScrPtr(void)
{
    return (void *)(HW_DB_BG_VRAM + ((((u32)reg_G2S_DB_BG3CNT & REG_G2S_DB_BG3CNT_SCREENBASE_MASK)
                                       >> REG_G2S_DB_BG3CNT_SCREENBASE_SHIFT) << 11));
}

void *G2S_GetBG2ScrPtr(void)
{
    return (void *)(HW_DB_BG_VRAM + ((((u32)reg_G2S_DB_BG2CNT & REG_G2S_DB_BG2CNT_SCREENBASE_MASK)
                                       >> REG_G2S_DB_BG2CNT_SCREENBASE_SHIFT) << 11));
}

/*---------------------------------------------------------------------------*
  Name:         gx_set_bank_sub_obj

  Description:  GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_128_D).

  Original:     0x02326CC4
 *---------------------------------------------------------------------------*/
void gx_set_bank_sub_obj(GXVRamSubOBJ obj)
{
    gGXState.vramCnt.lcdc = (u16)((gGXState.vramCnt.lcdc | gGXState.vramCnt.sub_obj) & ~obj);
    gGXState.vramCnt.sub_obj = (u16)obj;
    reg_GX_VRAMCNT_D = 0x84;            /* enabled, MST 4: sub OBJ */
    GX_VRAMCNT_SetLCDC_(gGXState.vramCnt.lcdc);
}

/*---------------------------------------------------------------------------*
  Name:         gx_set_bank_sub_bg

  Description:  GX_SetBankForSubBG(GX_VRAM_SUB_BG_128_C).

  Original:     0x02326CF0
 *---------------------------------------------------------------------------*/
void gx_set_bank_sub_bg(GXVRamSubBG bg)
{
    gGXState.vramCnt.lcdc = (u16)((gGXState.vramCnt.lcdc | gGXState.vramCnt.sub_bg) & ~bg);
    gGXState.vramCnt.sub_bg = (u16)bg;
    reg_GX_VRAMCNT_C = 0x84;            /* enabled, MST 4: sub BG */
    GX_VRAMCNT_SetLCDC_(gGXState.vramCnt.lcdc);
}

/*---------------------------------------------------------------------------*
  Name:         gx_set_bank_obj

  Description:  GX_SetBankForOBJ(GX_VRAM_OBJ_128_B).

  Original:     0x02326D1C
 *---------------------------------------------------------------------------*/
void gx_set_bank_obj(GXVRamOBJ obj)
{
    gGXState.vramCnt.lcdc = (u16)((gGXState.vramCnt.lcdc | gGXState.vramCnt.obj) & ~obj);
    gGXState.vramCnt.obj = (u16)obj;
    reg_GX_VRAMCNT_B = 0x82;            /* enabled, MST 2: OBJ */
    GX_VRAMCNT_SetLCDC_(gGXState.vramCnt.lcdc);
}

/*---------------------------------------------------------------------------*
  Name:         gx_set_bank_bg

  Description:  GX_SetBankForBG(GX_VRAM_BG_128_A).

  Original:     0x02326D48
 *---------------------------------------------------------------------------*/
void gx_set_bank_bg(GXVRamBG bg)
{
    gGXState.vramCnt.lcdc = (u16)((gGXState.vramCnt.lcdc | gGXState.vramCnt.bg) & ~bg);
    gGXState.vramCnt.bg = (u16)bg;
    reg_GX_VRAMCNT_A = 0x81;            /* enabled, MST 1: BG */
    GX_VRAMCNT_SetLCDC_(gGXState.vramCnt.lcdc);
}
