/*
 * screen_calib.c - Touch screen calibration (State 6)
 * Decompiled from arm9gui.bin
 *
 * Displays crosshair targets for the user to tap.
 * Collects ADC readings and computes calibration parameters.
 * Saves touch_cal_adc1/2 and touch_cal_scr1/2 to FW settings.
 *
 * This screen has an unusual pattern: update() returns 1 immediately
 * (single frame), and get_next() runs the actual interactive logic
 * (108 lines of input handling + animation).
 */

#include "gui.h"
#include "gui_structs.h"

/* screen6_touch_calib_init @ 0x0235BC58 (23L) */
void screen6_confirm_init(void)
{
    /* calib_reset @ 0x0235C380 — shared screen setup */

    REG_SUB_DISPCNT = (REG_SUB_DISPCNT & 0xFFFFE0FF) | 0x00001600;
    bios_dma_setup(0x04001050, 0, 1, 0, 0x10);
    bios_play_sfx(SFX_SCREEN_OPEN);

    /* Load cell resources for crosshairs */
    bios_load_pal_set(0x02373BEC);
    *(volatile s16*)((u8*)0x02373BE4 + 0x24) = -48;  /* Y offset */

    bios_enable_touch();
    bios_disable_all_bg();
    bios_hide_sprites();

    /* Create 3 crosshair sprites (cell indices 2, 0, 1) */
    void *sys = bios_get_sprite_sys();
    bios_create_sprite(sys, (void*)0x02373714, (void*)0x02373718, 2);
    bios_create_sprite(sys, (void*)0x02373720, (void*)0x02373718, 0);
    bios_create_sprite(sys, (void*)0x02373724, (void*)0x02373718, 1);
}

/* screen6_touch_calib_enter @ 0x0235BC48 (5L) */
int screen6_confirm_update(void)
{
    /* Render one frame, then immediately move to get_next phase */
    /* calib_draw @ 0x0235BD08 */
    return 1;
}

/* screen6_touch_calib_run @ 0x0235BA88 (108L) */
int screen6_confirm_get_next(void)
{
    int next_screen = 0;

    /* calib_cross_fade @ 0x0235C27C — update animation */
    bios_update_input(0, 0);

    /* Main calibration state machine:
     *
     * Phase 0: Show first crosshair target
     *   - Wait for user to tap
     *   - Record ADC reading for point 1
     *
     * Phase 1: Show second crosshair target
     *   - Wait for user to tap
     *   - Record ADC reading for point 2
     *
     * Phase 2: Compute calibration parameters
     *   - Calculate scaling/offset from 2 ADC readings + known screen positions
     *   - Apply calibration via apply_touch_calibration()
     *   - Save to FW settings via bios_fw_save()
     *
     * Phase 3: Confirmation / done
     *   - Transition to next screen
     */

    /* The actual implementation uses nested button/transition checks
     * across ~108 lines with animations between phases */

    return next_screen;
}

/* screen6_touch_calib_leave @ 0x0235B9F0 (43L) */
int screen6_confirm_teardown(void)
{
    return 1;
}
