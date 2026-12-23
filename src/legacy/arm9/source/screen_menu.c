/*
 * screen_menu.c - Main menu screen (State 1)
 * Decompiled from arm9gui.bin
 *
 * The main menu shows icons for PictoChat, Download Play, etc.
 * Supports touch and D-pad navigation.
 */

#include "gui.h"
#include "gui_structs.h"

/* RAM work areas */
#define MENU_ITEMS            ((MenuItem*)0x02373AC4)
#define MENU_STATE            ((MenuState*)0x02373BC4)
#define MENU_RENDER           ((void*)0x02373BF8)
#define THEME_PALETTE_TABLE   ((u8*)0x023BC720)
#define PALETTE_SLOT15_OFFSET 0x1E0

/*
 * screen1_menu_init @ 0x023591A4
 *
 * Loads BG resources, sets up display, inits menu items.
 */
void screen1_main_menu_init(void)
{
    MenuState *state = MENU_STATE;
    MenuItem *items = MENU_ITEMS;

    state->field_18 = 0;
    state->field_24 = -1;  /* no selection */
    state->is_active = 0;
    state->field_5C = 0;

    bios_load_pal_set(0x02373BEC);

    /* Copy initial position from descriptor */
    MenuItem *focused = (MenuItem*)state->field_5C;  /* selected_item ptr */
    /* ... position setup ... */

    state->mode = 1;  /* start with slide-in animation */

    /* Load BG tilemaps */
    if (state->mode == 1 || state->mode == 0xB) {
        bios_load_bg(BG_BOOT_SLIDE, 1);  /* 0x2A = boot slide BG */
    } else {
        bios_load_bg(BG_MAIN_MENU_BOT, 1);  /* 0x26 = menu bottom BG */
    }
    bios_load_bg(BG_MAIN_MENU_TOP, 0);  /* 0x23 = menu top BG */

    /* Configure sub-engine BG1 */
    REG_SUB_BG1CNT = (REG_SUB_BG1CNT & 0x43) | 0x4110;
    *(vu32*)0x04001014 = 0x00190011;  /* scroll (17, 25) */
    REG_SUB_BG1CNT = (REG_SUB_BG1CNT & 0xFFFC) | 2;  /* priority 2 */

    /* Enable BG1+OBJ on sub-engine */
    REG_SUB_DISPCNT = (REG_SUB_DISPCNT & 0xFFFFE0FF) | 0x1300;

    /* Clear and reload palette */
    bios_dma_copy16((void*)0x023BC520, 0, 0x200);
    u8 theme = FW_SETTINGS->favorite_color & 0xF;
    bios_dma_copy16(THEME_PALETTE_TABLE + theme * 0x20,
                    PALETTE_SLOT15_OFFSET, 0x20);

    /* ... (more init: set_fade_level, create sprites, etc.) ... */
}

/*
 * screen1_menu_enter @ 0x02359144
 *
 * Three modes:
 *   mode=1 (boot):    menu_slide_in_anim — icons slide to position
 *   is_active=0:      menu_fade_in_anim — alpha blend 0→16
 *   is_active=1:      menu_fade_out_anim — prepare for transition
 */
int screen1_main_menu_update(void)
{
    MenuState *state = MENU_STATE;
    MenuItem *items = MENU_ITEMS;
    int done = 0;

    if (state->mode == 1) {
        done = menu_slide_in_anim(items);
    } else if (state->is_active == 0) {
        menu_fade_in_anim(items);
    } else {
        done = menu_fade_out_anim(items);
    }

    menu_render_items(MENU_RENDER, items, *(void**)((u8*)state + 0x54));
    menu_update_sprites(items);
    menu_update_scroll(items);

    if (done) {
        bios_disable_blend();
    }
    return done;
}

/*
 * menu_enter_slide @ 0x023596B8
 *
 * Boot animation: 4 menu icons slide from off-screen to their target
 * positions at 8 pixels per frame.
 */
int menu_slide_in_anim(void *p)
{
    MenuItem *items = (MenuItem *)p;
    int all_done = 1;

    for (int i = 0; i < 4; i++) {
        MenuItemDesc *desc = items[i].desc;
        if (desc->target_y < items[i].current_y) {
            items[i].current_y -= 8;
            all_done = 0;
        } else if (items[i].current_x < desc->target_x) {
            items[i].current_x += 8;
            all_done = 0;
        }
    }

    if (all_done) {
        /* All icons in place — activate remaining items */
        for (int i = 0; i < 10; i++) {
            items[i].field_14 = 1;  /* +0x5C in total offset */
        }
    }
    return all_done;
}

/*
 * menu_enter_from_screen @ 0x023595F4
 *
 * 16-frame alpha blend fade-in.
 * Also scrolls BG layers into position.
 */
int menu_fade_in_anim(void *p)
{
    MenuItem *items = (MenuItem *)p;
    int *counter = (int*)((u8*)items + 0x118);  /* fade counter */
    int done = 0;

    if (*counter == 0) {
        /* Frame 0: setup blend mode */
        bios_dma_setup(0x04001050, 2, 1, 0, 0x10);  /* REG_SUB_BLDCNT */
        for (int i = 0; i < MENU_ITEM_COUNT; i++)
            items[i].active = 0;
        (*counter)++;
    } else if (*counter < 16) {
        /* Frames 1-15: interpolate alpha */
        u16 alpha = bios_div(*counter << 4, 15);
        REG_SUB_BLDALPHA = alpha | ((16 - alpha) << 8);
        /* Scroll BG layers */
        int scroll = bios_div(*counter << 4, 15);
        REG_SUB_BG0HOFS = (u16)((-scroll + 16) << 16);
        REG_SUB_BG1HOFS = (u16)(((-scroll + 25) << 16) | 0x11);
        (*counter)++;
    } else {
        /* Frame 16: done */
        *counter = 0;
        done = 1;
        *(int*)((u8*)items + 0x158) = 1;  /* mark as fully faded in */
    }

    return done;
}

/*
 * menu_enter_scroll @ 0x02359548
 *
 * Reverse of fade_in: items slide up while alpha fades out.
 */
int menu_fade_out_anim(void *p)
{
    /* Similar structure to fade_in but in reverse */
    /* Uses DMA mode 0, alpha goes 16→0, Y scroll goes to -64 */
    return 0;  /* TODO: complete from decompilation */
}
