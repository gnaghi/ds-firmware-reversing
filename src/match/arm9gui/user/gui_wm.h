/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_wm.h

  PictoChat wireless layer: room beacons and the parents found by the scan,
  used by gui_wm.c.
 *---------------------------------------------------------------------------*/

#ifndef NIOUFW_GUI_WM_H_
#define NIOUFW_GUI_WM_H_

#include "gui9.h"

#define GUI_WM_PARENT_ALARM_TAG 0x80    /* + WMParentList.index */

typedef void   *(*GUIWmAllocFunc) (u32 size, u32 align);
typedef void    (*GUIWmFreeFunc) (void *ptr);

/* beginning of the user game info of a PictoChat room beacon */
typedef struct WMRoomInfo
{
    u16         kind;                   /* GUI_WM_KIND_xxx */
    u16         id;                     /* random */
    u8          room;                   /* room 0-3 (A-D) */
    u8          players;
    u16         version;
}
WMRoomInfo;

/* parent found by the scan, 0xE0 bytes */
typedef struct WMParent
{
    u16         used;                   /* +0x00 */
    u16         mac[3];                 /* +0x02 */
    u16         kind;                   /* +0x08 */
    u8          level;                  /* +0x0A: average of levels[] */
    u8          levelIndex;             /* +0x0B */
    u8          levels[6];              /* +0x0C: last link levels */
    u8          rsv12[2];
    struct WMParentList *list;          /* +0x14 */
    u8          rsv18[8];
    WMBssDesc   bss;                    /* +0x20 */
}
WMParent;

typedef void    (*WMParentCallback) (WMParent *parent);

/* parents of a room, 16 bytes */
typedef struct WMParentList
{
    u8          index;                  /* +0x00: alarm tag - 0x80 */
    u8          count;                  /* +0x01 */
    volatile u8 size;                   /* +0x02 */
    WMParent   *parents;                /* +0x04 */
    OSAlarm    *alarms;                 /* +0x08: timeout of each parent */
    WMParentCallback callback;          /* +0x0C */
}
WMParentList;

/* parents of a room */
void            wm_parents_restart_timeouts(WMParentList *list, int timeMs);
void            wm_parents_clear(WMParentList *list);
void            wm_parents_cancel_timeouts(WMParentList *list);
WMParent       *wm_parents_get(WMParentList *list, u32 slot);
int             wm_parents_count(WMParentList *list);
BOOL            wm_parents_add(WMParentList *list, int timeMs, const u16 *mac, u16 kind, u16 linkLevel,
                               const WMBssDesc *bss);
void            wm_parents_free(WMParentList *list);
void            wm_parents_init(WMParentList *list, u8 index, int size);

#endif
