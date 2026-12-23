/*
 * screen_dslite.c - DS Lite specific: backlight/brightness management
 * Decompiled from arm9gui.bin @ 0x02007804+
 *
 * Not a "screen" in the state machine sense — these functions run
 * every frame on DS Lite hardware to manage backlight brightness.
 *
 * The DS Lite has 4 brightness levels (0-3) stored in
 * FW lang_flags bits 4-5.
 */

#include "gui.h"
#include "gui_structs.h"

/* Brightness state struct */
static struct {
    int  mode;            /* +0x00: 1=transition step 1, 2=step 2, 3=setting new level */
    int  field_04;        /* +0x04 */
    int  target_level;    /* +0x08: target brightness 0-3 */
    int  counter;         /* +0x0C: animation frame counter */
} brightness_state;  /* at RAM address resolved from DAT_02007dc4 */

/* Brightness lookup table (8 entries × 0x30 bytes each) */
/* Entries 0-3 = brightness levels, 4-7 = transition steps */

/*
 * guide_update @ 0x023608E8 (46L)
 *
 * Called every frame from gui_main when running on DS Lite.
 * Manages brightness transition state machine.
 */
void dslite_per_frame_handler(void)
{
    if (*(int*)0x02373F40 == 0) {  /* DAT_02007e40 — enable flag */
        return;
    }

    int *state = (int*)0x02373F44;  /* DAT_02007e44 */

    if (state[1] < 4) {
        /* Low counter: direct transition */
        switch (state[0]) {
        case 1:
            /* guide_page_fade_in @ 0x02360884 — brightness ramp step 1 */
            break;
        case 2:
            /* guide_draw_page @ 0x02360818 — brightness ramp step 2 */
            break;
        case 3:
            /* guide_page_fade_out @ 0x023606E8 — apply brightness */
            break;
        }
    } else {
        /* High counter: extended transition with animation */
        switch (state[0]) {
        case 1:
            /* ... */
            break;
        case 2:
            /* ... */
            break;
        }
    }
}

/*
 * guide_go_to_step @ 0x023608D0 (11L)
 *
 * Requests a brightness change. If the new level differs from current,
 * triggers the transition state machine.
 */
void dslite_set_backlight(int level)
{
    int *state = (int*)0x02373F44;

    if (state[2] != level) {
        state[2] = level;         /* set target */
        state[0] = 3;             /* mode = setting new level */
        state[3] = 0;             /* reset counter */
    }
}

/*
 * guide_complete_step @ 0x02360974 (9L)
 *
 * Updates brightness transition entries in the lookup table.
 */
void dslite_brightness_update(int max_entries)
{
    int *state = (int*)0x02373F44;
    int current = state[1];

    if (current > 3 && current < max_entries) {
        /* Process intermediate transition entry */
        /* guide_gauge_start @ 0x02360350 */
        int offset = (current - 4) * 0x30;
        /* ... apply brightness from table entry ... */
    }
}

/*
 * dslite_settings_factory_reset @ 0x02013d3c (16L)
 *
 * Called on first boot: clears all FW user settings to defaults.
 * Sets birthday to January 1st.
 * Clears settings-okay flags in lang_flags.
 */
void dslite_settings_factory_reset(void)
{
    volatile FwUserSettings *fw = FW_SETTINGS;

    /* Clear settings from favorite_color through alarm_enable (80 bytes) */
    bios_memset16(0, (void*)&fw->favorite_color, 0x50);

    /* Set default birthday */
    fw->birthday_month = 1;  /* January */
    fw->birthday_day = 1;    /* 1st */

    /* Clear settings-okay flags (bits 10, 11, 15 of lang_flags) */
    fw->lang_flags &= ~0x0400;  /* bit 10 */
    fw->lang_flags &= ~0x0800;  /* bit 11 */
    fw->lang_flags &= ~0x8000;  /* bit 15 */
}
