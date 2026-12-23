/*
 * gui_structs.h - GUI data structures derived from decompilation
 * Field offsets verified against arm9gui.bin Ghidra analysis
 */

#ifndef GUI_STRUCTS_H
#define GUI_STRUCTS_H

#include "nds_hw.h"

/* ---- Menu item descriptor (loaded from gui_data) ---- */
typedef struct {
    u32  field_00;
    u32  field_04;
    s16  pos_x;           /* +0x08 */
    s16  pos_y;           /* +0x0A */
    s16  target_x;        /* +0x0C */
    s16  target_y;        /* +0x0E */
    /* ... up to 0x24 bytes */
} MenuItemDesc;

/* ---- Menu item (14 entries array, stride 0x14 = 20 bytes) ---- */
typedef struct {
    MenuItemDesc *desc;   /* +0x00: pointer to descriptor */
    s16  current_x;       /* +0x04 */
    s16  current_y;       /* +0x06 */
    s16  scroll_x;        /* +0x08 */
    s16  scroll_y;        /* +0x0A */
    int  active;          /* +0x0C: 0=inactive, 1=active */
    int  field_10;        /* +0x10 */
    int  field_14;        /* +0x14 */
} MenuItem;  /* sizeof = 0x14 */

#define MENU_ITEM_COUNT  14

/* ---- Menu state ---- */
typedef struct {
    int  field_00;
    int  field_04;
    int  field_08;
    int  field_0C;
    int  field_10;
    int  field_14;
    int  field_18;        /* +0x18: animation counter */
    int  field_1C;
    int  mode;            /* +0x20: 1=boot_slide_in, other=normal */
    int  field_24;        /* +0x24: -1 = no selection */
    u8   pad_28[0x30];
    int  is_active;       /* +0x58: 0=fading in, 1=interactive */
    int  field_5C;        /* +0x5C */
} MenuState;

/* ---- Theme select context (sizeof <= 0x54) ---- */
typedef struct {
    int  field_00;
    u8   field_01;
    u8   pad_02[2];
    int  field_04;
    u8   pad_08[4];
    int  field_0C;
    int  field_10;
    int  current_theme;   /* +0x14: selected theme index 0-15 */
    int  field_18;        /* scroll animation state */
    int  scroll_pos;      /* +0x1C: scroll position (fixed-point 20.12) */
    s16  preview_x;       /* +0x20 */
    s16  preview_y;       /* +0x22 */
    int  phase;           /* +0x24: 0=input, 1=confirming */
} ThemeSelectCtx;

/* ---- Settings list context ---- */
typedef struct {
    int  field_00;
    int  selected_index;  /* +0x04: currently highlighted setting */
    int  sub_phase;       /* +0x08: 0=handling input, 1=transitioning */
    int  field_0C;
    u8   pad_10[8];
    int  scroll_y;        /* +0x18: current scroll position */
    int  field_1C;        /* +0x1C: target scroll offset */
} SettingsListCtx;

/* ---- Birthday context ---- */
typedef struct {
    int  field_00;
    u8   pad_01[3];
    u8   month;           /* +0x04: 1-12 (copied from FW settings) */
    u8   day;             /* +0x05: 1-31 */
    u8   pad_06[2];
    int  field_08;
    int  field_0C;
    u8   pad_10[0x28];
    int  month_x;         /* +0x38: month display X position */
    int  month_y;         /* +0x3C: month display Y position */
    int  day_x;           /* +0x40 */
    int  day_y;           /* +0x44 */
    int  sep_x;           /* +0x48: separator position */
    int  sep_y;           /* +0x4C */
    int  cursor_x;        /* +0x50 */
    int  cursor_y;        /* +0x54 */
} BirthdayCtx;

/* ---- Alarm context ---- */
typedef struct {
    u8   pad_00[0x18];
    int  stage_0;         /* +0x18 */
    int  stage_1;         /* +0x1C */
    int  stage_2;         /* +0x20 */
    int  stage_3;         /* +0x24 */
    int  scroll_y;        /* +0x28 */
    u8   pad_2C[4];
    u16  hour;            /* +0x30: from FW settings */
    u16  minute;          /* +0x32 */
    u16  enable;          /* +0x34: alarm enable flag */
} AlarmCtx;

/* ---- Keyboard state ---- */
typedef struct {
    u8   pad_00[0x22];
    s16  cursor_x;        /* +0x22 */
    u8   pad_24[4];
    int  field_28;        /* +0x28: current char index */
    u8   pad_2C[4];
    int  page;            /* +0x30: keyboard page (0-4) */
    u8   pad_34[0];
} KeyboardState;

/* ---- Fade animation state ---- */
typedef struct {
    int  counter;         /* +0x00: 0 to 16 */
    int  field_04;
    int  phase;           /* +0x08: sub-phase */
} FadeState;

/* ---- Animation frame counter ---- */
typedef struct {
    u16  current;         /* +0x00: current frame */
    u16  target_a;        /* +0x02: first target */
    u16  target_b;        /* +0x04: second target (wrap) */
    u16  done;            /* +0x06: 1 when reached target */
} AnimCounter;

/* ---- Palette animation entry (4 slots, stride 0x2B4 = 692 bytes) ---- */
typedef struct {
    void *source;         /* +0x00: source palette data ptr (NULL = disabled) */
    int   slot_index;     /* +0x04: destination palette slot (slot * 32 = byte offset) */
    int   field_08;
    int   enabled;        /* +0x0C: non-zero = active */
    u8    buffer[512];    /* +0x10: full 256-color palette copy */
    u8    output[32];     /* +0x210: processed 16-color sub-palette for DMA */
} PaletteAnimEntry;

#define PAL_ANIM_SLOT_COUNT  4

/* ---- Event queue (circular, 4 slots) ---- */
typedef struct {
    int  count;           /* +0x00: entries in queue (max 4) */
    int  read_idx;        /* +0x04: next read position */
    int  write_idx;       /* +0x08: next write position */
    int  events[4];       /* +0x0C: event IDs (-1 = empty) */
} EventQueue;

/* ---- Screen resource IDs (used by master_screen_resource_loader) ---- */
/* BG resource IDs (passed to bios_load_bg) */
#define BG_MAIN_MENU_TOP     0x23
#define BG_MAIN_MENU_BOT     0x26
#define BG_SETTINGS           0x1F
#define BG_BOOT_SPLASH        0x22
#define BG_KEYBOARD           0x20
#define BG_CALENDAR           0x27
#define BG_ALARM              0x28
#define BG_BOOT_SLIDE         0x2A

/* Cell resource IDs (passed to bios_load_cell_screen) */
#define CELL_MENU_ICONS       0x3A
#define CELL_SETTINGS_ICONS   0x3E
#define CELL_BOOT_ANIM        0x44
#define CELL_KEYBOARD         0x45
#define CELL_ALARM             0x48
#define CELL_CALENDAR          0x49

/* SFX IDs (passed to bios_play_sfx) */
#define SFX_CURSOR_MOVE       0x1A
#define SFX_CONFIRM           0x1B
#define SFX_CANCEL            0x1C
#define SFX_SETTING_CHANGE    0x1D
#define SFX_SCREEN_OPEN       0x20
#define SFX_TAP               0x24
#define SFX_ERROR             0x25
#define SFX_POWER_OFF         0x2C

#endif /* GUI_STRUCTS_H */
