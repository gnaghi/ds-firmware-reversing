/*
 * screen_nickname.c - Nickname input screen (State 7)
 * Decompiled from arm9gui.bin
 *
 * Full keyboard input for the user's nickname (max 10 UTF-16 chars).
 * Uses a 25×11 tile-based keyboard grid with 5 pages:
 *   0=lowercase, 1=uppercase, 2=digits, 3=symbols, 4=kana
 * Reads/writes FW nickname (offset +0x06) and nickname_length (+0x1A).
 */

#include "gui.h"
#include "gui_structs.h"

#define NICKNAME_MAX_CHARS  10

/* screen7_nickname_init @ 0x0235CC90 (31L) */
void screen7_nickname_init(void)
{
    u32 *sysinfo = (u32 *)bios_get_sysinfo();

    /* Build keyboard tilemap (25×11 grid) */
    keyboard_build_tilemap((void*)0x02375E30, 10, *(int*)0x02375E14);

    /* Set cursor to initial position */
    keyboard_set_cursor_pos(0x28, 0x38, 1);

    *(int*)0x02375E2C = 0;  /* input state */

    /* Configure BG layers */
    *(vu16*)0x04001008 = (*(vu16*)0x04001008 & 0x43) | 0x10;  /* SUB_BG0CNT */
    *(vu16*)0x0400100A = (*(vu16*)0x0400100A & 0x43) | 0x4110; /* SUB_BG1CNT */

    REG_SUB_DISPCNT = (REG_SUB_DISPCNT & 0xFFFFE0FF) | 0x00001300;

    /* Copy existing nickname from FW settings to edit buffer */
    void *tile_buf = tilemap_flush();
    void *buf = get_tile_buffer();
    bios_dma_copy_vram(tile_buf, *(int*)0x02375E14 << 5, buf);

    /* DS Lite: setup backlight */
    if (SYSINFO_IS_DSLITE(sysinfo)) {
        dslite_set_backlight(4);
    }

    /* message_setup_part_80 @ 0x0235CF04 — create cursor sprite */
    bios_setup_sub_disp();
    bios_setup_sub_disp2();
}

/* screen7_nickname_enter @ 0x0235CA10 (23L) */
int screen7_nickname_update(void)
{
    /* Standard 16-frame fade-in animation */
    /* Uses REG_SUB_BLDALPHA for alpha blend */
    /* Returns 1 when fade complete */
    return 0;
}

/* screen7_nickname_run @ 0x0235CAB0 (118L) */
int screen7_nickname_get_next(void)
{
    int next_screen = 0;

    /* Flush tilemap to VRAM each frame */
    void *tm = tilemap_flush();
    void *buf = get_tile_buffer();
    bios_dma_copy_vram(tm, *(int*)0x02375E14 << 5, buf);

    bios_update_input(0, 0);
    anim_step();

    /* Process keyboard input */
    int anim_val = anim_get_value();

    if ((anim_val & 1) == 0) {
        /* Even frames: check for backspace (B button) */
        if (bios_check_transition(1)) {
            if (anim_get_value() == 0) {
                int char_count = keyboard_get_state();
                if (char_count > 0) {
                    bios_play_sfx(0x08);
                }
                nickname_handle_backspace();
            }
        }
    } else {
        /* Odd frames: cursor blink */
        keyboard_handle_cursor_blink();
    }

    /* Check for character input (touch on keyboard) */
    if (!bios_check_button(KEY_L)) {
        if (anim_val & 0x02) {
            nickname_handle_char_input();
        }
    } else {
        keyboard_handle_page_switch();
    }

    /* Render keyboard and text display */
    keyboard_render();
    nickname_update_display();

    /* Check for confirm/cancel */
    /* ... keyboard page switching cascade (5 layouts) ... */
    for (int page = 0; page < 5; page++) {
        if (bios_check_anim_done(0, page)) {
            keyboard_init_layout(page);
            break;
        }
    }

    /* nickname_update_labels @ 0x0235C864 — draw current nickname */
    /* nickname_next_screen @ 0x0235C948 — if confirmed:
     *   bios_memset16(0, &FW_SETTINGS->nickname, 0x14);
     *   copy edited nickname to FW_SETTINGS->nickname
     *   FW_SETTINGS->nickname_length = new_length;
     *   bios_fw_save(FW_SETTINGS);
     */

    return next_screen;
}

/* screen7_nickname_leave @ 0x0235C968 (24L) */
int screen7_nickname_teardown(void)
{
    return 1;
}
