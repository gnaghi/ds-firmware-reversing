/*
 * fw_settings.h - Nintendo DS Firmware User Settings Structure
 * From GBATEK, verified against Ghidra decompilation of arm9gui.bin
 *
 * In RAM at 0x027FFC80 (NDS) or 0x02FFFC80 (DSi)
 * In firmware SPI flash at 0x3FE00 and 0x3FF00 (dual copies)
 */

#ifndef FW_SETTINGS_H
#define FW_SETTINGS_H

#include "nds_hw.h"

#define FW_SETTINGS_RAM_ADDR  0x027FFC80

/* User Settings structure (112 bytes + CRC, 256 bytes total with extended) */
typedef struct {
    /* 0x00 */ u16 version;             /* Always 5 */
    /* 0x02 */ u8  favorite_color;      /* 0-15 (theme index) */
    /* 0x03 */ u8  birthday_month;      /* 1-12 */
    /* 0x04 */ u8  birthday_day;        /* 1-31 */
    /* 0x05 */ u8  _pad05;
    /* 0x06 */ u16 nickname[10];        /* UTF-16 */
    /* 0x1A */ u16 nickname_length;     /* 0-10 */
    /* 0x1C */ u16 message[26];         /* UTF-16 */
    /* 0x50 */ u16 message_length;      /* 0-26 */
    /* 0x52 */ u8  alarm_hour;          /* 0-23 */
    /* 0x53 */ u8  alarm_minute;        /* 0-59 */
    /* 0x54 */ u16 _pad54;
    /* 0x56 */ u8  alarm_enable;        /* bit 7 = enable */
    /* 0x57 */ u8  _pad57;
    /* 0x58 */ u16 touch_cal_adc1_x;    /* 12-bit ADC value */
    /* 0x5A */ u16 touch_cal_adc1_y;
    /* 0x5C */ u8  touch_cal_scr1_x;    /* 8-bit pixel position */
    /* 0x5D */ u8  touch_cal_scr1_y;
    /* 0x5E */ u16 touch_cal_adc2_x;
    /* 0x60 */ u16 touch_cal_adc2_y;
    /* 0x62 */ u8  touch_cal_scr2_x;
    /* 0x63 */ u8  touch_cal_scr2_y;
    /* 0x64 */ u16 lang_flags;          /* see LANG_FLAG_* below */
    /* 0x66 */ u8  year;                /* 0-255, added to 2000 */
    /* 0x67 */ u8  _pad67;
    /* 0x68 */ u32 rtc_offset;          /* seconds difference */
    /* 0x6C */ u32 _pad6C;
    /* 0x70 */ u16 update_counter;      /* 0x0000-0x007F, newer = (old+1)&0x7F */
    /* 0x72 */ u16 crc16;               /* CRC16 over bytes 0x00-0x6F */
} FwUserSettings;

/* lang_flags bit definitions (offset 0x64) */
#define LANG_FLAG_LANGUAGE_MASK   0x0007  /* bits 0-2: language (0-5) */
#define LANG_FLAG_GBA_SCREEN      0x0008  /* bit 3: 0=upper, 1=lower */
#define LANG_FLAG_BACKLIGHT_MASK  0x0030  /* bits 4-5: backlight level 0-3 (DS Lite only) */
#define LANG_FLAG_BACKLIGHT_SHIFT 4
#define LANG_FLAG_AUTOSTART       0x0040  /* bit 6: 0=manual, 1=autostart */
#define LANG_FLAG_SETTINGS_LOST   0x0200  /* bit 9: prompt user */
#define LANG_FLAG_SETTINGS_OK_10  0x0400  /* bit 10 */
#define LANG_FLAG_SETTINGS_OK_11  0x0800  /* bit 11 */

/* Language values */
#define LANG_JAPANESE   0
#define LANG_ENGLISH    1
#define LANG_FRENCH     2
#define LANG_GERMAN     3
#define LANG_ITALIAN    4
#define LANG_SPANISH    5

/* Theme color names (favorite_color values) */
#define THEME_GRAY        0
#define THEME_BROWN       1
#define THEME_RED         2
#define THEME_PINK        3
#define THEME_ORANGE      4
#define THEME_YELLOW      5
#define THEME_LIME        6
#define THEME_GREEN       7   /* DS Lite default */
#define THEME_DARK_GREEN  8
#define THEME_TURQUOISE   9
#define THEME_LIGHT_BLUE  10
#define THEME_BLUE        11
#define THEME_DARK_BLUE   12
#define THEME_PURPLE      13
#define THEME_VIOLET      14
#define THEME_MAGENTA     15

/* Access the settings in RAM */
#define FW_SETTINGS  ((volatile FwUserSettings*)FW_SETTINGS_RAM_ADDR)

/* Helper macros */
#define FW_GET_LANGUAGE()     (FW_SETTINGS->lang_flags & LANG_FLAG_LANGUAGE_MASK)
#define FW_GET_GBA_SCREEN()   ((FW_SETTINGS->lang_flags & LANG_FLAG_GBA_SCREEN) >> 3)
#define FW_GET_BACKLIGHT()    ((FW_SETTINGS->lang_flags & LANG_FLAG_BACKLIGHT_MASK) >> LANG_FLAG_BACKLIGHT_SHIFT)
#define FW_GET_AUTOSTART()    ((FW_SETTINGS->lang_flags & LANG_FLAG_AUTOSTART) >> 6)
#define FW_GET_THEME()        (FW_SETTINGS->favorite_color & 0xF)

#endif /* FW_SETTINGS_H */
