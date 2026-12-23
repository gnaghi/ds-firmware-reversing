/* nioufw-flags: -opt space -O2 */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_melody_rest.c

  Builds a melody made of rests only.

  Original functions: 0x02360E34 .. 0x02360E63 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O2 -opt space, NitroSDK 2.0 headers. This function is the
            only one of the area built without the level-3 loop transformations: its first loop
            (constant bounds) still jumps to its test before the first iteration, which -O4 removes,
            while the neighbouring functions of gui_melody.c need -O4.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_melody_rest.c --asm
 *---------------------------------------------------------------------------*/

#include "gui_melody.h"

#define MELODY_TYPE_REST    10          /* type byte of a melody of rests */
#define MELODY_REST         28          /* note value of a rest */

/*---------------------------------------------------------------------------*
  Name:         melody_make_rests

  Description:  empty melody of count rests (16 at most).

  Original:     0x02360E34
 *---------------------------------------------------------------------------*/
void melody_make_rests(Melody *melody, int count)
{
    int     note;

    melody->type = MELODY_TYPE_REST;
    {
        u8     *bytes = (u8 *)melody;
        u32     offset;

        /* clear the header after the type byte */
        for (offset = 1; offset < (u32)&((Melody *)0)->note; offset++)
        {
            bytes[offset] = 0;
        }
    }
    if (count > 16)
    {
        count = 16;
    }
    for (note = 0; note < count; note++)
    {
        melody->note[note] = MELODY_REST;
    }
}
