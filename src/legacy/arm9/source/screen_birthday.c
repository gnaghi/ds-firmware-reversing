/*
 * screen_birthday.c - Birthday date selection screen (State 12)
 * Decompiled from arm9gui.bin
 *
 * Lets the user set their birthday month (1-12) and day (1-31).
 * Validates day against month (e.g., Feb max 29).
 * Date format depends on language (lang_flags bits 0-2).
 *
 * Reads/writes FW birthday_month (+0x03) and birthday_day (+0x04).
 */

#include "gui.h"
#include "gui_structs.h"

/* screen12_birthday_init @ 0x0235F330 (95L) */
void screen12_birthday_init(void)
{
    BirthdayCtx *ctx = (BirthdayCtx*)0x02375974;
    bios_memset_struct(0, ctx, 0xB4);

    /* Copy current birthday from FW settings */
    ctx->month = FW_SETTINGS->birthday_month;
    ctx->day   = FW_SETTINGS->birthday_day;

    /* Validate month (must be 1-12) */
    if (ctx->month == 0 || ctx->month > 12) {
        ctx->month = 1;
    }

    /* Validate day against month */
    int max_day = bios_days_in_month(0, ctx->month, 1);
    if (ctx->day == 0 || ctx->day > max_day) {
        ctx->day = 1;
    }

    /* Set display positions based on language/date format */
    int lang = FW_SETTINGS->lang_flags & 7;

    if (lang == LANG_JAPANESE || lang == LANG_ENGLISH) {
        /* Month first, then day */
        /* Set coordinate pairs for month digits, day digits, separator */
    } else {
        /* Day first, then month (European format) */
        /* Swap positions */
    }

    /* Configure display */
    /* ... BG layers, cell sprites for up/down arrows ... */

    bios_setup_sub_disp();
    bios_setup_sub_disp2();
    bios_load_bg(BG_SETTINGS, 0);
    bios_load_bg(BG_CALENDAR, 1);
}

/* screen12_birthday_enter @ 0x0235F2E0 (22L) */
int screen12_birthday_update(void)
{
    int done = 0;

    if (*(int*)((u8*)0x02375974 + 0x24) == 0) {
        /* Phase 0: fade in */
        int fade_done = birthday_fade_in((void*)0x023756A8);
        if (fade_done) {
            *(int*)((u8*)0x02375974 + 0x24) = 1;
        }
    } else if (*(int*)((u8*)0x02375974 + 0x24) == 1) {
        /* Phase 1: fade out */
        int fade_done = birthday_fade_out((void*)0x023756A8);
        if (fade_done) {
            bios_disable_blend();
            done = 1;
        }
    }

    birthday_render();
    return done;
}

/* screen12_birthday_run @ 0x0235F278 (24L) */
int screen12_birthday_get_next(void)
{
    /* birthday_draw @ 0x0235F970 (120L):
     *
     * Input handling for month/day selection:
     *   - Touch hit-test on month and day digit areas
     *   - D-pad up/down to increment/decrement
     *   - Left/right to switch between month and day fields
     *   - Day auto-clamps when month changes (e.g., 31→28 for Feb)
     *
     * On confirm (A button):
     *   FW_SETTINGS->birthday_month = ctx->month;
     *   FW_SETTINGS->birthday_day = ctx->day;
     *   bios_fw_save(FW_SETTINGS);
     */
    return 0;
}

/* screen12_birthday_leave @ 0x0235F258 (7L) */
int screen12_birthday_teardown(void)
{
    return 1;
}

/* birthday_draw @ 0x0235F970 (72L) */
void birthday_render(void)
{
    /* Draws month and day numbers using bios_draw_number
     * Updates cursor position sprite
     * Draws separator character ("/" or ".")
     * Handles cursor blink animation
     */
}
