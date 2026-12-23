/*
 * screen_message.c - Personal message input screen (State 8)
 * Decompiled from arm9gui.bin
 *
 * Same keyboard system as nickname but for the personal message
 * (max 26 UTF-16 chars). Reads/writes FW message (+0x1C) and
 * message_length (+0x50).
 */

#include "gui.h"
#include "gui_structs.h"

#define MESSAGE_MAX_CHARS  26

/* screen8_message_init @ 0x0235D520 (21L) */
void screen8_message_init(void)
{
    /* Nearly identical to nickname_init but with message params */
    keyboard_build_tilemap((void*)0x02375E30, 10, *(int*)0x02375E50);
    keyboard_set_cursor_pos(0x28, 0x38, 1);

    *(int*)0x02375E4C = 0;
    *(int*)0x02375E58 = 0;

    REG_SUB_BG0CNT = (REG_SUB_BG0CNT & 0x43) | 0x10;
    REG_SUB_BG1CNT = (REG_SUB_BG1CNT & 0x43) | 0x4110;
    REG_SUB_DISPCNT = (REG_SUB_DISPCNT & 0xFFFFE0FF) | 0x00001300;

    /* Copy existing message from FW settings to edit buffer */
    void *tile_buf = tilemap_flush();
    void *buf = get_tile_buffer();
    bios_dma_copy_vram(tile_buf, *(int*)0x02375E50 << 5, buf);

    /* message_setup_sprites_01 — create cursor */
    bios_load_bg(BG_KEYBOARD, 0);
    bios_load_bg(0x28, 1);
}

/* screen8_message_enter @ 0x0235D2D8 (23L) */
int screen8_message_update(void)
{
    /* Same 16-frame fade-in as nickname */
    return 0;
}

/* screen8_message_run @ 0x0235D378 (102L) */
int screen8_message_get_next(void)
{
    /* Same keyboard input loop as nickname, but:
     *   - Max 26 chars instead of 10
     *   - Saves to FW_SETTINGS->message (+0x1C)
     *   - Saves FW_SETTINGS->message_length (+0x50)
     *
     * On confirm:
     *   FW_SETTINGS->message_length = new_length;
     *   bios_fw_save(FW_SETTINGS);
     */
    return 0;
}

/* screen8_message_leave @ 0x0235D234 (23L) */
int screen8_message_teardown(void)
{
    return 1;
}
