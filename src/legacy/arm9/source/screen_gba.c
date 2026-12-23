/*
 * screen_gba.c - GBA screen selection (State 13) + shared fade helpers
 * Decompiled from arm9gui.bin
 *
 * Lets the user choose which screen shows GBA games (upper/lower).
 * Reads bit 3 of FW lang_flags.
 * Also contains the shared fade_in/fade_out helpers used by
 * birthday, alarm, and other screens.
 */

#include "gui.h"
#include "gui_structs.h"

/* screen13_startup_mode_init @ 0x0235FC84 (29L) */
void screen13_gba_screen_init(void)
{
    bios_memset_struct(0, (void*)0x02375A28, 0xD8);

    /* Read GBA screen bit (bit 6 of settings byte, mapped to bit 3 of lang_flags) */
    int gba_lower = (*(u8*)0x027FFCE4 >> 6) & 1;
    /* Note: decompilation shows bit extraction as (val << 0x19) >> 0x1f = bit 6 */

    *(int*)((u8*)0x02375A28 + 0x04) = -gba_lower;

    /* Setup 4 display items (top/bottom selection indicators) */
    REG_SUB_DISPCNT = (REG_SUB_DISPCNT & 0xFFFFE0FF) | 0x00001300;
    bios_dma_setup(0x04001050, 0, 1, 0, 0x10);

    void *sys = bios_get_sprite_sys();
    for (int i = 0; i < 4; i++) {
        /* Create sprites for selection indicators */
    }

    bios_load_bg(BG_SETTINGS, 0);
    bios_load_bg(BG_CALENDAR, 1);
}

/* screen13_startup_mode_enter @ 0x0235FBF0 (40L) */
int screen13_gba_screen_update(void)
{
    /* 2-phase fade with toggle animation */
    return 0;
}

/* screen13_startup_mode_run @ 0x0235FB98 (26L) */
int screen13_gba_screen_get_next(void)
{
    /* screen13_startup_mode_init_part_8C @ 0x0235FD10 (53L):
     *   Touch: hit test on upper/lower screen areas
     *   D-pad up/down: toggle selection
     *   A: confirm
     *   B: cancel
     *
     * On confirm:
     *   lang_flags = (lang_flags & ~0x0008) | (selected << 3);
     *   bios_fw_save(FW_SETTINGS);
     */
    return 0;
}

/* screen13_startup_mode_leave @ 0x0235FB54 (14L) */
int screen13_gba_screen_teardown(void)
{
    return 1;
}

/* ===== Shared fade helpers (used by birthday, alarm, gba screens) ===== */

/*
 * slide_enter @ 0x02360018 (21L)
 * Shared 16-frame alpha fade-in used by multiple screens.
 */
int birthday_fade_in(void *fade_ctx)
{
    int *counter = (int*)fade_ctx;
    (*counter)++;

    if (*counter <= 15) {
        u16 alpha = bios_div(*counter << 4, 15);
        REG_SUB_BLDALPHA = alpha | ((16 - alpha) << 8);
        return 0;
    }
    return 1;
}

/*
 * slide_arrows_in @ 0x02360004 (9L)
 * Shared fade-out check.
 */
int birthday_fade_out(void *fade_ctx)
{
    return bios_check_transition(0);
}

/*
 * arrow_pushed @ 0x023600C0 (13L)
 * Combined button + touch check. Returns 1 if any input detected.
 */
int check_input_or_touch(int btn1, int btn2, int touch_area)
{
    if (bios_check_select_btn(touch_area) || bios_check_dpad(btn1, btn2)) {
        return 1;
    }
    return 0;
}

/*
 * arrow_pltt @ 0x02360088 (18L)
 * Returns 2 (no input) or 3 (input detected) for state machine transitions.
 */
int handle_touch_input(int btn1, int btn2, int touch_area)
{
    int result = 2;

    if (bios_check_timer(touch_area)) {
        result = 3;
    }
    if (bios_check_dpad2(btn1, btn2) == 0 || bios_check_dpad2(btn1, btn2) == 1) {
        result = 3;
    }
    return result;
}
