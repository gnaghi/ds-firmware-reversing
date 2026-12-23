/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_dialog.h

  Private declarations of the dialog layer (boot_dialog.c, boot_calendar.c).
 *---------------------------------------------------------------------------*/
#ifndef BOOT_DIALOG_H_
#define BOOT_DIALOG_H_

#include "boot_label.h"

/* page: labels of the two columns, then the pages reachable from it */
typedef struct FWPage
{
    u16     count;
    u16     textA;
    u16     textB;
    u16     item[4];
}
FWPage;

typedef struct FWPageState
{
    int     index;                      /* +0x00 */
    s16     dir;                        /* +0x04 */
    s16     step;                       /* +0x06 */
    int     active;                     /* +0x08: page layer running */
}
FWPageState;

/* alarm view at 0x02331B68: replaces the upper screen while the alarm is set (6 fade states) */
typedef struct FWAlarmView
{
    int     state;                      /* +0x00 */
    int     mode;                       /* +0x04: 0 time until the alarm, 1 time since */
    FWLabel label[2];                   /* +0x08 */
    FWLabel labelMode;                  /* +0x60 */
    FWLabel labelTime;                  /* +0x8C */
    int     step;                       /* +0xB8: fade step (0..16) */
}
FWAlarmView;



/* calendar: text ids of the day names (Sunday first) and colors of the day numbers */
#define FW_DAY_NAME_TEXTS   { 131, 128, 150, 151, 132, 110, 130 }
#define FW_DAY_COLORS       { 13, 14, 14, 14, 14, 14, 12 }

/* calendar widget */
typedef struct FWCalendar
{
    int     day;                        /* +0x00 */
    int     month;                      /* +0x04 */
    int     year;                       /* +0x08 */
    u16     x;                          /* +0x0C */
    u16     y;                          /* +0x0E */
}
FWCalendar;

/* status bar state */
typedef struct FWStatus
{
    int     rsv0;
    int     slide;                      /* +0x04 */
    int     on;                         /* +0x08 */
}
FWStatus;



/* user record: favorite color, name */
typedef struct FWUserRecord
{
    u8      color:4;
    u8      rsv:4;
    u8      nameLength;
    u16     name[10];
}
FWUserRecord;

/* game information shown by the dialog (DS Download Play): icon, titles, users */
typedef struct FWGameInfo
{
    u16     pltt[16];                   /* +0x000 */
    u8      chr[0x200];                 /* +0x020 */
    u8      pad220[0x18];
    u16     title1[48];                 /* +0x238 */
    u16     title2[96];                 /* +0x298 */
    u8      count;                      /* +0x358 */
    u8      pad359;
    u16     mask;                       /* +0x35A: bit i + 1 = user record i present */
    u16     pad35c;
    FWUserRecord user[15];              /* +0x35E */
}
FWGameInfo;

/* user list at 0x02331DE8 (cleared as one object) */
typedef struct FWUserList
{
    int     state;                      /* +0x000 */
    s16     pos;                        /* +0x004 */
    s16     max;                        /* +0x006 */
    FWGameInfo *data;                  /* +0x008 */
    FWLabel item[15];                   /* +0x00C */
    int     count;                      /* +0x2A0 */
}
FWUserList;



#define FW_DIALOG_PLANES    (GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ)

extern const FWPage fwPageTbl[];        /* 0x02330068 */
extern FWTextTable gui_top_item_texts;  /* 0x023A5ED4 */

extern u8 gui_bg_chr[];                 /* 0x023AE3A0 */
extern u8 gui_bg_chr_end[];
extern u8 gui_bg_scr[];                 /* 0x023B6B20 */
extern u8 gui_bg_scr_end[];
extern u8 gui_top_scr[];                /* 0x023B8320 */
extern u8 gui_top_scr_end[];
extern u8 gui_bg_pltt[];                /* 0x023BBB20 */
extern u8 gui_bg_pltt_end[];
extern u8 gui_color_pltt[];             /* 0x023BC720 */
extern FWCellData gui_obj_cells;        /* 0x023C0ED8 */

extern u16     *wcsncpy(u16 *dst, const u16 *src, u32 n);     /* MSL (wchar_t is unsigned short) */
extern u8 gui_obj_pltt_menu[];          /* 0x023BC520 */
extern u8 gui_obj_pltt_menu_end[];
extern int      dl_signal_level(void);       /* outside the image: code loaded at run time */
extern FWRectTable gui_top_item_rects;  /* 0x023A4928 */
extern FWCellTbl gui_top_item_cell_tbl; /* 0x023A4FCC */
extern FWCellTbl gui_alarm_digit_cell_tbl; /* 0x023A55E4 */
extern FWTextTable gui_alarm_view_texts; /* 0x023A6218 */
extern const int fwDigitCell[10];         /* 0x02330040 */
extern FWCellTbl gui_top_cell_tbl;      /* 0x023A556C */
extern const s16 fwClockSin[60];          /* 0x02330320 */
extern const s16 fwClockCos[60];          /* 0x02330398 */
extern FWTextTable gui_top_texts;       /* 0x023A617C */
extern const u16 fwCalTitleJ[];           /* 0x02330448 "20YY/MM" */
extern const u16 fwCalTitleD[];           /* 0x02330458 "MM.20YY" */
extern const u16 fwCalTitle[];            /* 0x02330468 "MM/20YY" */
extern u16     *wcscpy(u16 *dst, const u16 *src);
extern u16     *wcschr(const u16 *s, u16 c);
extern int      fwBatteryHigh;            /* 0x02330478 (data, initially TRUE?) */

void            alarm_view_init(FWAlarmView *view);
void            top_show_banner(FWGameInfo *banner);
void            alarm_view_apply_planes(FWAlarmView *view);
void            alarm_view_update(FWAlarmView *view);
void            calendar_update(FWCalendar *cal);
void            calendar_build(FWCalendar *cal);
void            user_list_show(FWGameInfo *group);
void            user_list_set_entry(int entry, const FWUserRecord *user);

#endif /* BOOT_DIALOG_H_ */
