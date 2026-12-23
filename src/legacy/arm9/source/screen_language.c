/*
 * screen_language.c - Language selection screen (State 4)
 * Decompiled from arm9gui.bin
 *
 * Displays 6 language options (JP, EN, FR, DE, IT, ES).
 * Uses a vertical list with touch/D-pad navigation.
 * Saves language bits 0-2 of FW lang_flags.
 */

#include "gui.h"
#include "gui_structs.h"

/* screen4_language_init @ 0x0235AC88 (45L) */
void screen4_language_init(void)
{
    bios_memset_struct(0, (void*)0x02373DA8, 0x70);

    /* Read current language (bits 0-2 of lang_flags) */
    int current_lang = FW_SETTINGS->lang_flags & 7;

    /* Setup 6 list items (one per language) in a loop */
    for (int i = 0; i < 6; i++) {
        /* Each item is 0x38 bytes, contains position and label data */
        /* Read coordinates from language position table */
    }

    /* Configure display and load BG resources */
    bios_dma_setup(0x04001050, 0, 1, 0, 0x10);
    REG_SUB_DISPCNT = (REG_SUB_DISPCNT & 0xFFFFE0FF) | 0x00001600;

    /* Create sprites for selection cursor and arrows */
    void *sys = bios_get_sprite_sys();
    /* ... */
}

/* screen4_language_enter @ 0x0235ABEC (39L) */
int screen4_language_update(void)
{
    /* Standard 2-phase update: fade-in then fade-out */
    return 0;
}

/* screen4_language_run @ 0x0235AB3C (45L) */
int screen4_language_get_next(void)
{
    /* language_input @ 0x0235AD84 handles:
     *   - Touch hit test on 6 language buttons
     *   - D-pad up/down to cycle selection
     *   - A to confirm: writes (lang_flags & 0xFFF8) | new_lang to FW
     *   - B to cancel
     *   - Calls bios_fw_save on confirm
     */
    return 0;
}

/* screen4_language_leave @ 0x0235AAE0 (27L) */
int screen4_language_teardown(void)
{
    return 1;
}
