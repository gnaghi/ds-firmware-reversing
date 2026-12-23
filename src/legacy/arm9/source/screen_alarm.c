/*
 * screen_alarm.c - Alarm settings screen (State 9) + Alarm display (State 10)
 * Decompiled from arm9gui.bin
 *
 * State 9: Set alarm hour/minute/enable
 *   Reads FW alarm_hour (+0x52), alarm_minute (+0x53), alarm_enable (+0x56)
 *
 * State 10: Alarm ringing display / notification
 *   Shows alarm animation with arrows and sound
 */

#include "gui.h"
#include "gui_structs.h"

/* ===== State 9: Alarm Settings ===== */

/* screen9_alarm_init @ 0x0235D9D8 (39L) */
void screen9_alarm_init(void)
{
    AlarmCtx *ctx = (AlarmCtx*)0x0237569C;
    bios_memset_struct(0, ctx, sizeof(AlarmCtx));

    /* Copy alarm settings from firmware */
    ctx->hour   = FW_SETTINGS->alarm_hour;
    ctx->minute = FW_SETTINGS->alarm_minute;
    ctx->enable = FW_SETTINGS->alarm_enable;

    /* Setup alarm display */
    bios_setup_alarm_disp((void*)0x023756D4, 0x11, 2);

    /* Initialize 4 stages */
    ctx->stage_0 = 2;
    ctx->stage_1 = 2;
    ctx->stage_2 = 2;
    ctx->stage_3 = 2;

    /* Setup display and sprites */
    /* ... BG config, cell loading, sprite creation ... */
    bios_play_sfx(SFX_SCREEN_OPEN);
}

/* screen9_alarm_enter @ 0x0235D980 (23L) */
int screen9_alarm_update(void)
{
    AlarmCtx *ctx = (AlarmCtx*)0x0237569C;
    int done = 0;

    if (ctx->stage_0 == 0) {  /* offset mapped from DAT analysis */
        int fade_done = birthday_fade_in((void*)0x023756A8);
        if (fade_done) {
            /* Transition to interactive phase */
            done = 0;
        }
    } else if (ctx->stage_0 == 1) {
        int fade_done = birthday_fade_out((void*)0x023756A8);
        if (fade_done) {
            bios_disable_blend();
            done = 1;
        }
    }

    /* alarm_draw_screen @ 0x0235DE00 — render alarm display */
    return done;
}

/* screen9_alarm_run @ 0x0235D87C (59L) */
int screen9_alarm_get_next(void)
{
    /* alarm_message_closed @ 0x0235DB0C handles the main interaction:
     *
     * Touch/D-pad to adjust hour (0-23) and minute (0-59)
     * Toggle alarm enable
     * A: confirm → save to firmware
     * B: cancel → restore original values
     *
     * On confirm:
     *   bios_alarm_set_hour(alarm_struct, new_hour);
     *   bios_alarm_set_min(alarm_struct, new_minute);
     *   bios_alarm_toggle(alarm_struct);
     *   bios_alarm_save(alarm_check_struct, alarm_struct);
     *   bios_fw_save(FW_SETTINGS);
     */
    return 0;
}

/* screen9_alarm_leave @ 0x0235D84C (11L) */
int screen9_alarm_teardown(void)
{
    return 1;
}

/* ===== State 10: Alarm Display ===== */

/* screen10_time_init @ 0x0235E234 (35L) */
void screen10_alarm_init(void)
{
    bios_memset_struct(0, (void*)0x023757D0, 0x9C);
    bios_init_alarm((void*)0x023757D8);

    /* Initialize 4 display stages */
    *(int*)0x023757FC = 2;
    *(int*)0x02375800 = 2;
    *(int*)0x02375804 = 2;
    *(int*)0x02375808 = 2;

    /* Setup display similar to alarm settings */
    /* ... */
}

/* screen10_time_enter @ 0x0235E1E4 (22L) */
int screen10_alarm_update(void)
{
    /* Same phase structure as alarm settings */
    return 0;
}

/* screen10_time_run @ 0x0235E198 (17L) */
int screen10_alarm_get_next(void)
{
    /* time_draw @ 0x0235E57C (122L):
     *   Handles alarm notification interaction
     *   Updates RTC offset if time was changed
     *   FW_SETTINGS->rtc_offset = new_offset;
     *   bios_fw_save(FW_SETTINGS);
     */
    return 0;
}

/* screen10_time_leave @ 0x0235E178 (7L) */
int screen10_alarm_teardown(void)
{
    return 1;
}
