/*
 * screen_clock.c - Clock/Time setting screen (State 11)
 * Decompiled from arm9gui.bin
 *
 * Displays and allows editing of the system clock.
 * The most complex init (125 lines) — handles multiple date/time formats
 * based on the current language setting.
 *
 * Reads FW lang_flags for language-dependent date format:
 *   Japanese (0): YYYY/MM/DD
 *   Other (1-5): DD/MM/YYYY or MM/DD/YYYY
 *
 * Saves RTC offset to FW+0x68 on confirm.
 */

#include "gui.h"
#include "gui_structs.h"

/* screen11_date_init @ 0x0235E884 (125L) */
void screen11_clock_init(void)
{
    /* Read current time from RTC */
    u32 time_data[4];
    bios_read_time(&time_data);

    bios_memset_struct(0, (void*)0x0237586C, 0x100);

    /* Copy time data to context */
    /* ... */

    /* Check language for date format */
    int lang = FW_SETTINGS->lang_flags & 7;

    if (lang == LANG_JAPANESE || lang == LANG_ENGLISH) {
        /* Format: Year, Month, Day (or Month, Day, Year for EN) */
        /* Set coordinate tables for each field */
        /* month_x, month_y, day_x, day_y, year_x, year_y, separator positions */
    } else {
        /* European format: Day/Month/Year */
        /* Swap month and day positions */
    }

    /* Configure display with multiple BG layers for:
     *   - Date digits (BG0)
     *   - Time digits (BG1)
     *   - Separator characters (BG2)
     *   - AM/PM indicator */

    REG_SUB_DISPCNT = (REG_SUB_DISPCNT & 0xFFFFE0FF) | 0x00001700;

    /* Create sprites for:
     *   - Up/down arrows for each field
     *   - AM/PM toggle
     *   - Cursor highlight */

    bios_load_bg(BG_CALENDAR, 1);
    bios_setup_sub_disp();
    bios_setup_sub_disp2();
}

/* screen11_date_enter @ 0x0235E830 (22L) */
int screen11_clock_update(void)
{
    /* Standard 2-phase fade in/out */
    return 0;
}

/* screen11_date_run @ 0x0235E7E4 (17L) */
int screen11_clock_get_next(void)
{
    /* time_draw @ 0x0235E57C (206L!):
     *   The longest settings handler — manages:
     *   - Hour increment/decrement (0-23 with wrap)
     *   - Minute increment/decrement (0-59 with wrap)
     *   - AM/PM toggle
     *   - Year/month/day editing
     *   - Date validation (days in month, leap year)
     *   - Touch hit-test on each digit field
     *   - D-pad navigation between fields
     *
     * On confirm:
     *   Computes new RTC offset = new_time - hardware_rtc_time
     *   FW_SETTINGS->rtc_offset = new_offset;
     *   bios_fw_save(FW_SETTINGS);
     */
    return 0;
}

/* screen11_date_leave @ 0x0235E7C4 (7L) */
int screen11_clock_teardown(void)
{
    return 1;
}
