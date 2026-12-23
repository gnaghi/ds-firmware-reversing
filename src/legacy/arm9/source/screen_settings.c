/*
 * screen_settings.c - Settings List screen (State 2)
 * Decompiled from arm9gui.bin
 *
 * The settings hub: shows a scrollable list of settings categories.
 * Each item navigates to a sub-screen (nickname, theme, birthday, etc.)
 * or toggles a setting directly (GBA screen, autoboot).
 */

#include "gui.h"
#include "gui_structs.h"

/* RAM context */
#define SETTINGS_CTX  ((SettingsListCtx*)0x02373C24)

/* --- Lifecycle callbacks --- */

/* screen2_agb_lcd_init @ 0x0235A5E0 (47L) */
void screen2_settings_list_init(void)
{
    SettingsListCtx *ctx = SETTINGS_CTX;
    bios_memset_struct(0, ctx, 0x84);

    /* Read GBA screen setting (bit 3 of lang_flags) */
    int gba_screen = (FW_SETTINGS->lang_flags >> 3) & 1;
    ctx->selected_index = -gba_screen;

    /* Configure sub-engine BG layers */
    REG_SUB_BG1CNT = (REG_SUB_BG1CNT & 0x43) | 0x0310;  /* screen base, 16-color */
    REG_SUB_BG1CNT = (REG_SUB_BG1CNT & 0xFFFC) | 1;      /* priority 1 */
    *(vu32*)0x04001014 = 0;  /* BG1 scroll = 0 */

    REG_SUB_BG2CNT = (REG_SUB_BG2CNT & 0x43) | 0x0310;
    REG_SUB_BG2CNT = (REG_SUB_BG2CNT & 0xFFFC) | 1;
    *(vu32*)0x04001018 = 0;

    REG_SUB_DISPCNT = (REG_SUB_DISPCNT & 0xFFFFE0FF) | 0x00001600;

    /* Load palette and BG */
    bios_dma_setup(0x04001050, 8, 1, 0, 0x10);

    /* Setup sprites for arrows/icons */
    /* ... */
}

/* screen2_agb_lcd_enter @ 0x0235A5A8 (16L) */
int screen2_settings_list_update(void)
{
    SettingsListCtx *ctx = SETTINGS_CTX;
    int done = 0;

    if (ctx->sub_phase == 0) {
        /* Phase 0: handle scrolling/navigation input */
        /* agblcd_leave_slide @ 0x0235A6F4 */
    } else if (ctx->sub_phase == 1) {
        /* Phase 1: transition animation */
        /* done = agblcd_leave_fade @ 0x0235A73C */
    }

    /* agblcd_draw @ 0x0235A9B8 — update sprite display */
    return done;
}

/* screen2_agb_lcd_run @ 0x0235A550 (26L) */
int screen2_settings_list_get_next(void)
{
    SettingsListCtx *ctx = SETTINGS_CTX;
    int next_screen = 0;

    /* Smooth scroll: move current Y toward target by ±16 per frame */
    int *transition_table = (int*)0x02373104;  /* loaded at runtime */
    int target_y = transition_table[ctx->selected_index];

    if (ctx->scroll_y < target_y) {
        ctx->scroll_y += 0x10;
    } else if (target_y < ctx->scroll_y) {
        ctx->scroll_y -= 0x10;
    }

    if (ctx->sub_phase == 0) {
        /* agblcd_input @ 0x0235A7C8 — handle selection */
        /* On confirm: writes GBA screen bit to lang_flags, calls bios_fw_save */
    } else if (ctx->sub_phase == 1) {
        /* Check if transition animation done */
    }

    return next_screen;
}

/* screen2_agb_lcd_leave @ 0x0235A504 (16L) */
int screen2_settings_list_teardown(void)
{
    /* Standard fade-out teardown */
    return 1;
}
