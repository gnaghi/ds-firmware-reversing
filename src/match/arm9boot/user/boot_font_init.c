/* nioufw-flags: -opt space -O2 */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_font_init.c

  Initialization of the four fonts of the ARM9 boot (used by boot_text.c).

  Original functions: 0x02324C70 .. 0x02324CEB (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O2 -opt space, NitroSDK 2.0 headers. Built without the
            level-3 loop transformations: the font loop jumps to its test before the first
            iteration, which -O4 removes when the bounds are constant (the neighbouring
            boot_text.c needs -O4). CodeWarrior generates the code of a unit at its end, so
            `#pragma optimization_level` cannot change the level of a single function.
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_font_init.c --asm
 *---------------------------------------------------------------------------*/

#include "fw_boot9.h"

#define FW_FONT_COUNT       4

extern u8 gui_font0_glyphs[];           /* 0x023A7E2C */
extern u8 gui_font0_codes[];            /* 0x023A74A4 */
extern u8 gui_font1_glyphs[];           /* 0x023AA278 */
extern u8 gui_font1_codes[];            /* 0x023A7680 */
extern u8 gui_font2_glyphs[];           /* 0x023A7D1C */
extern u8 gui_font2_codes[];            /* 0x023A7458 */
extern u8 gui_font3_glyphs[];           /* 0x023A7788 */
extern u8 gui_font3_codes[];            /* 0x023A73E4 */
extern u16      fwFontDefaultChar;      /* 0x0233048C: '@' */
extern FWFont   fwFont[FW_FONT_COUNT];  /* 0x023543DC (boot_text.c) */

void            font_init_all(void);

/*---------------------------------------------------------------------------*
  Name:         font_init_all

  Description:  initializes the four fonts.

  Original:     0x02324C70
 *---------------------------------------------------------------------------*/
void font_init_all(void)
{
    u32     fontIndex;

    font_init(&fwFont[0], gui_font0_glyphs, gui_font0_codes);
    font_init(&fwFont[1], gui_font1_glyphs, gui_font1_codes);
    font_init(&fwFont[2], gui_font2_glyphs, gui_font2_codes);
    font_init(&fwFont[3], gui_font3_glyphs, gui_font3_codes);
    for (fontIndex = 0; fontIndex < FW_FONT_COUNT; fontIndex++)
    {
        font_set_default_glyph(&fwFont[fontIndex], fwFontDefaultChar);
    }
}
