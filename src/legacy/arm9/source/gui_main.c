/*
 * gui_main.c - ARM9 GUI firmware entry point and main loop
 * Decompiled from arm9gui.bin @ 0x02000000
 */

#include "gui.h"

/* Screen callback table (indexed by screen ID) */
static const ScreenCallbacks screen_table[SCREEN_COUNT] = {
    [SCREEN_NONE]          = { NULL, NULL, NULL, NULL },
    [SCREEN_MAIN_MENU]     = { screen1_main_menu_init,  screen1_main_menu_update,
                               screen1_main_menu_get_next, screen1_main_menu_teardown },
    /* TODO: fill in other screens as they are decompiled */
};

/*
 * gui_main - Firmware GUI entry point
 * Original: gui_main @ 0x02358B20
 *
 * Called by arm9boot after decompressing GUI code to 0x02000000.
 * Initializes hardware, then runs the main loop forever.
 */
void gui_main(void)
{
    u32 *sysinfo = (u32 *)bios_get_sysinfo();
    bios_vblank_wait();

    GuiState state = { 0, 0, 0 };

    gui_hw_init();

    /* DS Lite starts at boot splash (screen 14), original DS at main menu (1) */
    if (SYSINFO_IS_DSLITE(sysinfo)) {
        state.next_screen = SCREEN_BOOT_SPLASH;
    } else {
        state.next_screen = SCREEN_MAIN_MENU;
        /* func_0x01fc9ef4() - original DS specific init */
    }

    gui_post_init();
    /* func_0x01fcb6f8() - IRQ/VBlank setup */

    /* Main loop - runs forever */
    for (;;) {
        bios_vblank_wait();

        /* Per-frame system calls */
        /* func_0x01fcc124() - read input */
        /* func_0x01fcbf1c() - display sync */
        /* func_0x01fcc108() - sprite system tick */
        /* func_0x01fcbf1c() - display sync (again) */
        /* func_0x01fcddcc() - RTC update? */
        /* func_0x01fcb5f8() - unknown */
        /* func_0x01fcb440() - unknown */

        if (SYSINFO_IS_DSLITE(sysinfo)) {
            /* dslite_per_frame_handler() - backlight/brightness management */
        } else {
            /* func_0x01fc9e24() - original DS per-frame */
        }

        gui_pre_dispatch();
        gui_state_dispatch(&state);
        /* func_0x01fcabd4() - post-frame cleanup */
    }
}

/*
 * gui_state_dispatch - Main state machine
 * Original: gui_screen_dispatch @ 0x02358BA0
 *
 * 4-phase lifecycle:
 *   Phase 0 (ready)     : if next_screen != 0, transition to it
 *   Phase 1 (running)   : call screen update each frame
 *   Phase 2 (exit check): call get_next, determine next screen
 *   Phase 3 (teardown)  : clean up, reset to phase 0
 */
void gui_state_dispatch(GuiState *state)
{
    const ScreenCallbacks *cb;

    /* Phase 0: Transition to new screen */
    if (state->next_screen != 0 && state->phase == PHASE_READY) {
        state->current_screen = state->next_screen;
        bios_vblank_wait();
        gui_state_common_init();

        cb = &screen_table[state->current_screen];
        if (cb->init)
            cb->init();

        state->next_screen = 0;
        state->phase = PHASE_RUNNING;
    }

    /* Phase 1: Running - call update each frame */
    if (state->phase == PHASE_RUNNING) {
        gui_state_common_update();

        cb = &screen_table[state->current_screen];
        int done = cb->update ? cb->update() : 0;

        if (done)
            state->phase = PHASE_EXIT_CHECK;
    }
    /* Phase 2: Exit check - determine next screen */
    else if (state->phase == PHASE_EXIT_CHECK) {
        gui_state_common_exit();

        cb = &screen_table[state->current_screen];
        int next = cb->get_next ? cb->get_next() : 0;

        if (next) {
            state->next_screen = next;
            state->phase = PHASE_TEARDOWN;
        }
    }
    /* Phase 3: Teardown */
    else if (state->phase == PHASE_TEARDOWN) {
        gui_state_common_teardown();

        cb = &screen_table[state->current_screen];
        int done = cb->teardown ? cb->teardown() : 1;

        if (done)
            state->phase = PHASE_READY;
    }
}

/*
 * gui_state_common_init - Called on every screen transition
 * Original: gui_screen_common_init @ 0x0235C3E8
 *
 * Clears palette shadow buffer, reloads theme palette to slot 15,
 * resets blend registers, initializes sprite system.
 */
void gui_state_common_init(void)
{
    /* TODO: implement from decompilation */
    /* Key operations:
     *   1. Set flag at 0x02373F4C = 1
     *   2. Clear palette shadow buffer 0x023BC320 (512 bytes)
     *   3. Load theme palette: table[FW_GET_THEME() * 32] → slot 15 (offset 0x1E0)
     *   4. REG_SUB_BLDCNT = 0
     *   5. clear_sprite_slots()
     *   6. Init sprite/cell system
     */
}

/* Common update/exit/teardown are NOPs in the original firmware */
void gui_state_common_update(void) {}
void gui_state_common_exit(void) {}
void gui_state_common_teardown(void) {}
