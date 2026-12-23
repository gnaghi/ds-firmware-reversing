/* nioufw-flags: -opt speed */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_gx_arm.c

  Screen base getters of the main engine BG2 / BG3 (text BGs only), compiled
  as ARM code (see boot_gx.c).

  Original functions: 0x02326C3C, 0x02326C90 (ARM).
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_gx_arm.c --asm
 *---------------------------------------------------------------------------*/

#include <nitro/code32.h>
#include <nitro.h>

/*---------------------------------------------------------------------------*
  Name:         G2_GetBG3ScrPtr / G2_GetBG2ScrPtr

  Original:     0x02326C3C, 0x02326C90
 *---------------------------------------------------------------------------*/
void *G2_GetBG3ScrPtr(void)
{
    u32     bg = reg_G2_BG3CNT;
    u32     base = HW_BG_VRAM + (((reg_GX_DISPCNT & REG_GX_DISPCNT_BGSCREENOFFSET_MASK)
                                  >> REG_GX_DISPCNT_BGSCREENOFFSET_SHIFT) << 16);

    return (void *)(base + (((bg & REG_G2_BG3CNT_SCREENBASE_MASK) >> REG_G2_BG3CNT_SCREENBASE_SHIFT) << 11));
}

void *G2_GetBG2ScrPtr(void)
{
    u32     bg = reg_G2_BG2CNT;
    u32     base = HW_BG_VRAM + (((reg_GX_DISPCNT & REG_GX_DISPCNT_BGSCREENOFFSET_MASK)
                                  >> REG_GX_DISPCNT_BGSCREENOFFSET_SHIFT) << 16);

    return (void *)(base + (((bg & REG_G2_BG2CNT_SCREENBASE_MASK) >> REG_G2_BG2CNT_SCREENBASE_SHIFT) << 11));
}

#include <nitro/codereset.h>
