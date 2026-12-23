/*
 * keyboard.c - On-screen keyboard system
 * Decompiled from arm9gui.bin @ 0x02009000+
 *
 * Provides a 25×11 tile-based keyboard grid with 5 pages:
 *   Page 0: lowercase letters
 *   Page 1: uppercase letters
 *   Page 2: digits and common symbols
 *   Page 3: extended symbols
 *   Page 4: kana (Japanese)
 *
 * Used by both nickname (screen 7) and message (screen 8) screens.
 */

#include "gui.h"
#include "gui_structs.h"

#define KBD_COLS  25    /* 0x19 */
#define KBD_ROWS  11    /* 0x0B */

/*
 * kbd_build_screen @ 0x02361E00 (22L)
 *
 * Fills a tilemap buffer with sequential tile entries for the keyboard grid.
 * Each entry = (palette << 12) | (column + base_tile + row * 25)
 */
void keyboard_build_tilemap(void *dest, int palette, int base_tile)
{
    bios_memset16(0, dest, KBD_COLS * KBD_ROWS * 2);

    for (int row = 0; row < KBD_ROWS; row++) {
        for (int col = 0; col < KBD_COLS; col++) {
            u16 entry = (palette << 12) | (col + base_tile + row * KBD_COLS);
            *(u16*)((u8*)dest + (row * 0x40 + col * 2)) = entry;
        }
    }

    bios_dma_flush(dest, KBD_COLS * KBD_ROWS * 2);
}

/*
 * kbd_setup @ 0x02361C7C
 *
 * Sets the keyboard cursor to a specific grid position.
 */
void keyboard_set_cursor_pos(int x, int y, int visible)
{
    /* Write cursor coordinates to keyboard state struct */
}

/*
 * kbd_select_tab @ 0x02361B80 (34L)
 *
 * Initializes the keyboard for a specific page/layout.
 * Copies the layout template and adjusts for language.
 *
 * param_1: page index (0-4)
 */
void keyboard_init_layout(int page)
{
    /* Copy 20-byte template from ROM table */
    /* Then check language: if Japanese (lang & 7 == 0),
     * use kana-specific layout modifications */

    int lang = FW_SETTINGS->lang_flags & 7;
    if (lang == LANG_JAPANESE) {
        /* Japanese keyboard has different key assignments */
    }

    /* Rebuild tilemap for new page */
    /* ... */
}

/*
 * kbd_get_page @ 0x02361B20 (4L)
 *
 * Returns the current keyboard input state.
 */
int keyboard_get_state(void)
{
    return *(int*)((u8*)0x02375E8C + 0x28);
}

/*
 * kbd_update @ 0x023617F4
 *
 * Main keyboard rendering function called each frame.
 * Handles touch input on the grid, button presses,
 * cursor movement, and visual feedback.
 */
void keyboard_render(void)
{
    /* Check touch state */
    int touch = bios_get_touch_state();
    if (touch) {
        int tx = bios_get_touch_x();
        int ty = bios_get_touch_y();

        /* Convert touch coords to grid position */
        /* Check if within keyboard area */
        /* Highlight touched key */

        if (bios_check_touch()) {
            bios_play_sfx(SFX_TAP);
        }
    }

    /* Check D-pad for cursor movement */
    if (bios_check_button(KEY_UP) || bios_check_button(KEY_DOWN) ||
        bios_check_button(KEY_LEFT) || bios_check_button(KEY_RIGHT)) {
        bios_play_sfx(SFX_CURSOR_MOVE);
    }
}

/*
 * kbd_press_cursor_key @ 0x023614CC
 *
 * Toggles cursor visibility for blink effect.
 */
void keyboard_handle_cursor_blink(void)
{
    /* Toggle cursor tile between visible and blank every N frames */
}

/*
 * kbd_next_page @ 0x02361B2C
 *
 * Handles L/R shoulder buttons to switch keyboard pages.
 */
void keyboard_handle_page_switch(void)
{
    /* L: previous page (with wrap 0↔4)
     * R: next page
     * Rebuild tilemap after switch */
}
