/*
 * anim.c - Animation and tween system
 * Decompiled from arm9gui.bin @ 0x0200A000+
 */

#include "gui.h"
#include "gui_structs.h"

/*
 * repeat_counter_step @ 0x02362F28
 *
 * Increments the frame counter. Sets done flag when reaching either target.
 * Wraps around target_b back to target_a + 1.
 */
void anim_advance_frame(void *p)
{
    AnimCounter *anim = (AnimCounter *)p;
    anim->current++;

    if (anim->current == anim->target_a || anim->current == anim->target_b) {
        anim->done = 1;
    }

    if (anim->current > anim->target_b) {
        anim->current = anim->target_a + 1;
    }
}

/*
 * repeat_counter_reset @ 0x02362F20
 *
 * Resets animation counter to 0 and clears done flag.
 */
void anim_reset(void *p)
{
    AnimCounter *anim = (AnimCounter *)p;
    anim->current = 0;
    anim->done = 0;
}

/*
 * repeat_counter_is_firing @ 0x02362F08
 *
 * Returns 1 if current frame matches either target.
 */
int anim_is_at_target(void *p)
{
    AnimCounter *anim = (AnimCounter *)p;
    if (anim->current != anim->target_a && anim->current != anim->target_b) {
        return 0;
    }
    return 1;
}

/*
 * board_in_draw_area @ 0x02363050
 *
 * Checks if touch coordinates are within the active UI area.
 * Active area: X=[24,251], Y=[18,97]
 */
int touch_in_bounds(int x, int y)
{
    if (x < 0x18 || x > 0xFB || y < 0x12 || y > 0x61) {
        return 0;
    }
    /* Extra check for top area near status bar */
    if (y < 0x22) {
        int status_width = util_div_round();  /* get status bar width */
        if (x < status_width + 0x18) {
            return 0;
        }
    }
    return 1;
}
