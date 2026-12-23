/*
 * screen_theme.c - Theme/Color selection screen (State 5)
 * Decompiled from arm9gui.bin
 *
 * Lets the user pick one of 16 color themes.
 * Writes favorite_color to FW user settings via SPI.
 */

#include "gui.h"
#include "gui_structs.h"

/* Screen context in RAM */
#define THEME_CTX        ((ThemeSelectCtx*)0x02373E10)
#define THEME_ANIM       ((void*)0x02373E64)
#define THEME_COLOR_TBL  ((void*)0x02373224)

/*
 * screen5_color_init @ 0x0235B4F4
 *
 * Reads current theme from FW settings, sets up BG layers
 * and sprites for the color grid display.
 */
void screen5_theme_select_init(void)
{
    ThemeSelectCtx *ctx = THEME_CTX;
    u8 theme = FW_SETTINGS->favorite_color & 0xF;

    bios_memset_struct(0, ctx, sizeof(ThemeSelectCtx));
    ctx->current_theme = theme;

    /* Load theme palette entry for initial display */
    int pal_offset = theme * 0x10;
    /* ... (coordinates from palette table) ... */

    /* Configure sub-engine BG layers */
    REG_SUB_BG1CNT = (REG_SUB_BG1CNT & 0x43) | 0x0310;
    *(vu32*)0x04001014 = 0;  /* BG1 scroll = 0,0 */

    REG_SUB_BG2CNT = (REG_SUB_BG2CNT & 0x43) | 0x0910;
    *(vu32*)0x04001018 = 0;  /* BG2 scroll = 0,0 */

    /* Init touch input */
    bios_init_rtc();
    bios_set_rtc_mode(2);
    /* ... theme color grid drawing ... */

    /* Enable BG1+BG2+OBJ on sub DISPCNT */
    REG_SUB_DISPCNT = (REG_SUB_DISPCNT & 0xFFFFE0FF) | 0x00001600;

    /* Load palette for theme preview */
    bios_dma_setup(0x04001050, 4, 1, 0, 0x10);  /* SUB_BLDCNT */

    /* Setup sprites (crosshair, arrows) */
    void *sys = bios_get_sprite_sys();
    /* ... (sprite creation) ... */

    bios_play_sfx(SFX_SCREEN_OPEN);
}

/*
 * screen5_color_enter @ 0x0235B288
 *
 * Phase 0: fade in (blend + scroll deceleration)
 * Phase 1: fade out when done
 */
int screen5_theme_select_update(void)
{
    ThemeSelectCtx *ctx = THEME_CTX;
    int done = 0;

    if (ctx->phase == 0) {
        /* Phase 0: entry animation */
        int blend_done = theme_blend_anim_step();
        int scroll_done = theme_scroll_decel();
        if (blend_done && scroll_done) {
            /* Animation complete — enable interaction */
            REG_SUB_DISPCNT = (REG_SUB_DISPCNT & 0xFFFFE0FF) | 0x00001600;
            bios_dma_setup(0x04001050, 0, 4, 0, 0x10);
            ctx->field_00 = 0;
            ctx->scroll_pos = 1;  /* mark as interactive */
            ctx->phase = 1;
        }
    } else if (ctx->phase == 1) {
        /* Phase 1: exit animation */
        int blend_done = theme_blend_anim_step();
        int cycle_done = theme_palette_cycle_anim();
        if (blend_done && cycle_done) {
            bios_disable_blend();
            ctx->field_00 = 0;
            ctx->phase = 0;
            ctx->field_04 = 0;
            done = 1;
        }
    }

    theme_render_preview();
    return done;
}

/*
 * screen5_color_run @ 0x0235B24C
 *
 * Handles user input: D-pad to cycle themes, A to confirm, B to cancel.
 * On confirm: writes new theme to FW settings and saves via SPI.
 */
int screen5_theme_select_get_next(void)
{
    ThemeSelectCtx *ctx = THEME_CTX;
    int next = 0;

    theme_update_display();

    if (ctx->phase == 0) {
        theme_handle_input();
    } else if (ctx->phase == 1) {
        next = theme_confirm_save();
    }

    theme_render_preview();

    if (next) {
        bios_hide_sprites();
    }
    return next;
}

/*
 * screen5_color_leave @ 0x0235B19C
 */
int screen5_theme_select_teardown(void)
{
    /* Standard teardown: check transition animation complete */
    /* Returns 1 when done */
    return 1;  /* TODO: implement from decompilation */
}

/*
 * color_input @ 0x0235B674
 *
 * The core input loop for theme selection.
 * Touch: hit-test on the 16-color grid
 * D-pad: cycle through themes
 * A: confirm and save
 * B: cancel (restore original theme)
 */
void theme_handle_input(void)
{
    ThemeSelectCtx *ctx = THEME_CTX;
    int touch_hit = -1;

    /* Check touch input */
    int touch_state = bios_get_touch_state();
    if (touch_state == 1) {
        int tx = bios_get_touch_x();
        int ty = bios_get_touch_y();
        touch_hit = bios_touch_hit_test(THEME_COLOR_TBL, tx, ty);
    }

    /* D-pad navigation */
    if (touch_hit < 0) {
        if (bios_check_button(KEY_A)) {
            /* A pressed — confirm selection */
            bios_play_sfx(SFX_CONFIRM);
            /* Save theme to firmware */
            u8 *fw_fav = &FW_SETTINGS->favorite_color;
            *fw_fav = (*fw_fav & 0xF0) | (ctx->current_theme & 0xF);
            bios_fw_save((void*)FW_SETTINGS);
            ctx->phase = 1;
        } else if (bios_check_button(KEY_B)) {
            /* B pressed — cancel, restore original */
            bios_play_sfx(SFX_CANCEL);
            /* Restore original theme (was saved at init) */
            ctx->phase = 1;
        }
        /* ... (D-pad left/right/up/down to cycle themes) ... */
    } else {
        /* Touch hit on a theme color */
        if (touch_hit != ctx->current_theme) {
            ctx->current_theme = touch_hit;
            bios_play_sfx(SFX_CURSOR_MOVE);
            /* Update palette preview */
        }
    }
}

/*
 * color_fade_in @ 0x0235B4BC
 * 16-frame alpha blend animation (BLDALPHA 0→16)
 */
int theme_blend_anim_step(void)
{
    static int counter = 0;  /* DAT_020029cc */
    counter++;
    if (counter <= 15) {
        u16 alpha = bios_div(counter * 16, 15);
        REG_SUB_BLDALPHA = alpha | ((16 - alpha) << 8);
    }
    return counter > 15;
}

/*
 * color_scroll_in @ 0x0235B45C
 * Decelerating scroll (multiply by friction factor, fixed-point)
 */
int theme_scroll_decel(void)
{
    ThemeSelectCtx *ctx = THEME_CTX;
    if (ctx->scroll_pos > 0) {
        /* Fixed-point multiplication for deceleration */
        ctx->scroll_pos = (0xE00 * ctx->scroll_pos) >> 12;  /* ~0.875 friction */
        return 0;
    }
    ctx->scroll_pos = 0;
    return 1;
}
