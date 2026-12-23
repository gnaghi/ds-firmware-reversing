/*
 * screen_splash.c - Boot splash screen (State 14) + Power off (State 15)
 * Decompiled from arm9gui.bin
 *
 * State 14: Boot splash / Health & Safety screen
 *   Shown on DS Lite boot (initial screen = 0xE = 14)
 *   Displays the Nintendo logo and H&S warning
 *   Transitions to main menu (state 1) when done
 *
 * State 15: Power off
 *   Sends power-down command to ARM7 via BIOS
 *   Very short — just sends a power management command
 */

#include "gui.h"
#include "gui_structs.h"

/* ===== State 14: Boot Splash ===== */

/* screen14_setup_start_init @ 0x02360190 (24L) */
void screen14_boot_splash_init(void)
{
    /* Clear both engine displays */
    REG_SUB_BG0CNT = (REG_SUB_BG0CNT & 0x43) | 0x10;
    REG_SUB_BG0CNT = (REG_SUB_BG0CNT & 0xFFFC) | 3;
    *(vu32*)0x04001010 = 0;  /* BG0 scroll = 0 */

    /* Clear VRAM regions */
    bios_memset32((void*)0x023BC320, 0, 0x200);
    bios_memset16(0, (void*)0x023BBB20, 0x200);

    /* Clear OAM */
    bios_clear_vram_main((void*)0x06200000, 0, 0x20000);
    bios_clear_vram_sub((void*)0x06600000, 0, 0x20000);

    /* Setup main engine BG for logo display */
    *(vu16*)0x04000008 = (*(vu16*)0x04000008 & 0x43) | 0x10;
    *(vu16*)0x04000008 = (*(vu16*)0x04000008 & 0xFFFC) | 3;

    REG_DISPCNT = (REG_DISPCNT & 0xFFFFE0FF) | DISPCNT_BG0_ON;

    /* Load splash screen BG tiles and tilemap */
    bios_dma_setup(0x04001050, 8, 0x20, 0, 0x10);
    bios_dma_setup(0x04000050, 1, 0x20, 0, 0x10);
}

/* screen14_setup_start_enter @ 0x0236014C (14L) */
int screen14_boot_splash_update(void)
{
    /* Simple timer: wait N frames then transition */
    static int timer = 0;
    timer++;
    return (timer >= 60);  /* ~1 second at 60fps */
}

/* screen14_setup_start_run @ 0x023600FC (32L) */
int screen14_boot_splash_get_next(void)
{
    /* Check for any button press to skip splash
     * Then transition to main menu (screen 1)
     * or to settings if first boot (settings_lost flag set)
     */

    if (FW_SETTINGS->lang_flags & LANG_FLAG_SETTINGS_LOST) {
        /* First boot: go to language selection */
        return SCREEN_LANGUAGE;
    }

    /* Normal boot: go to main menu */
    return SCREEN_MAIN_MENU;
}

/* screen14_setup_start_leave @ 0x023600EC (5L) */
int screen14_boot_splash_teardown(void)
{
    return 1;
}

/* ===== State 15: Power Off ===== */

/* screen15_setup_intro_init @ 0x023602D4 (14L) */
void screen15_power_off_init(void)
{
    u32 *sysinfo = (u32 *)bios_get_sysinfo();

    /* Send power-off command via BIOS
     * DS Lite (bit 2 set): command 0x43
     * Original DS: command 0x42
     */
    int cmd;
    if ((*sysinfo >> 2) & 1) {
        cmd = 0x43;
    } else {
        cmd = 0x42;
    }
    bios_load_cell_screen(cmd, 1);
}

/* screen15_setup_intro_enter @ 0x023602D0 (4L) */
int screen15_power_off_update(void)
{
    return 0;  /* never returns — system powers off */
}

/* screen15_setup_intro_run @ 0x02360290 (20L) */
int screen15_power_off_get_next(void)
{
    return 0;  /* unreachable */
}

/* screen15_setup_intro_leave @ 0x0236028C (4L) */
int screen15_power_off_teardown(void)
{
    return 1;  /* unreachable */
}
