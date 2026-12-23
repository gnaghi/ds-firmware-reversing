/*
 * gui_hw.c - Hardware initialization for DS firmware GUI
 * Decompiled from gui_hw_init @ 0x02358E7C
 */

#include "gui.h"
#include "gui_structs.h"

/* RAM work area addresses (from literal pool resolution) */
#define PALETTE_SHADOW_MAIN   ((void*)0x023BC320)
#define PALETTE_SHADOW_SUB    ((void*)0x023BBB20)
#define PALETTE_SHADOW_SIZE   0x200
#define THEME_PALETTE_TABLE   ((u8*)0x023BC720)  /* 16 themes × 32 bytes */
#define PALETTE_SLOT15_OFFSET 0x1E0              /* 15 × 32 */

#define GUI_DATA_PTR          ((void*)0x023C0ED8)

/*
 * gui_hw_init - Initialize display hardware for GUI
 * Original: 0x0200035c
 *
 * Sets up sub-engine BG0, clears palette RAM shadows,
 * loads theme palette into slot 15, initializes sprites.
 */
void gui_hw_init(void)
{
    u8 theme = FW_SETTINGS->favorite_color & 0xF;
    u32 *sysinfo = (u32 *)bios_get_sysinfo();

    bios_hw_init_display(1, 0x02358F75);  /* unknown param */

    /* Configure sub-engine BG0 */
    REG_SUB_BG0CNT = (REG_SUB_BG0CNT & 0x43) | 0x10;  /* screen base, priority */
    REG_SUB_BG0HOFS = 0;
    REG_SUB_BG0CNT = (REG_SUB_BG0CNT & 0xFFFC) | 3;   /* priority 3 (lowest) */

    /* Set BG1 scroll offset */
    *(vu32*)0x04001014 = 0x00190011;  /* BG1HOFS=17, BG1VOFS=25 */

    /* Init BG/VRAM systems */
    bios_get_resource();
    bios_init_bg_system();
    void *vram_handle = bios_get_resource();
    bios_setup_bg_data(vram_handle, GUI_DATA_PTR);

    /* Clear palette shadow buffers */
    bios_dma_copy16(PALETTE_SHADOW_MAIN, 0, PALETTE_SHADOW_SIZE);
    bios_dma_copy32(PALETTE_SHADOW_SUB, 0, PALETTE_SHADOW_SIZE);
    bios_dma_copy32((void*)0x02372EC0, 0, 2);

    /* Load theme palette → slot 15 */
    u8 *theme_pal = THEME_PALETTE_TABLE + theme * 0x20;
    bios_dma_copy16(theme_pal, PALETTE_SLOT15_OFFSET, 0x20);
    bios_dma_copy32(theme_pal, PALETTE_SLOT15_OFFSET, 0x20);

    /* Init sprite system */
    clear_sprite_slots();

    /* DS Lite vs original DS brightness setup */
    if (SYSINFO_IS_DSLITE(sysinfo)) {
        bios_set_brightness(0x25, 0x29, 2);
        dslite_settings_factory_reset();
    } else {
        bios_set_brightness(0x25, 0x29, 6);
        bios_ds_phat_display();
    }
}

/*
 * gui_state_common_init - Called on every screen transition
 * Original: 0x020038c8
 *
 * Reloads theme palette, clears blend, resets sprite system.
 */
void gui_state_common_init(void)
{
    *(vu32*)0x02373F4C = 1;  /* init flag */

    /* Clear palette shadow and reload theme palette */
    bios_dma_copy16(PALETTE_SHADOW_MAIN, 0, PALETTE_SHADOW_SIZE);
    u8 theme = FW_SETTINGS->favorite_color & 0xF;
    u8 *theme_pal = THEME_PALETTE_TABLE + theme * 0x20;
    bios_dma_copy16(theme_pal, PALETTE_SLOT15_OFFSET, 0x20);

    /* Reset sub-engine blend */
    REG_SUB_BLDCNT = 0;

    /* Reset sprite/cell system */
    clear_sprite_slots();
    bios_clear_cells();
    void *sprite_sys = bios_get_sprite_sys();
    void *gui_data = bios_load_gui_data(GUI_DATA_PTR);
    bios_setup_cell_sys(sprite_sys, gui_data);
    bios_init_cell_anims(sprite_sys);
    bios_reset_cell_sys(sprite_sys);
}

/* Common update/exit/teardown are all NOPs */
void gui_state_common_update(void) {}
void gui_state_common_exit(void) {}
void gui_state_common_teardown(void) {}

/*
 * gui_pre_dispatch - Per-frame update before state dispatch
 * Original: 0x02003894
 */
void gui_pre_dispatch(void)
{
    if (*(vu32*)0x023907B4 != 0) {
        bios_update_sprites();
        bios_render_sprites();
    }
    bios_process_cells();
    bios_update_cells();
}

/*
 * clear_sprite_slots - Reset 8-entry sprite array
 * Original: 0x020004ac
 */
void clear_sprite_slots(void)
{
    u32 *slots = (u32*)0x023739C4;  /* 8 sprite slot pointers */
    for (int i = 0; i < 8; i++)
        slots[i] = 0;
    slots[8] = 0;  /* count = 0 */
}

/*
 * apply_touch_calibration - Load touch cal data from FW settings
 * Original: 0x020037c4
 */
void apply_touch_calibration(void)
{
    volatile FwUserSettings *fw = FW_SETTINGS;
    u8 cal_buf[12];

    bios_init_touch_cal(cal_buf,
        *(u32*)&fw->touch_cal_adc1_x,       /* ADC point 1 */
        *(u32*)&fw->touch_cal_adc2_x,       /* ADC point 2 (wrong field?) */
        fw->touch_cal_scr1_x,
        fw->touch_cal_scr2_x,
        *(u32*)&fw->touch_cal_adc2_x,
        *(u32*)&fw->touch_cal_scr2_x,
        fw->touch_cal_scr1_y,
        fw->touch_cal_scr2_y);
    bios_apply_touch_cal(cal_buf);
    bios_init_touch();
}
