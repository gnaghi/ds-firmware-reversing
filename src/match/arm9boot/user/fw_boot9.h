/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     fw_boot9.h

  Private declarations shared by the firmware-specific units of the ARM9 boot
  (src/match/arm9boot/user). Work areas are named after their address until
  their role is known; field offsets are the ones the original code uses.
 *---------------------------------------------------------------------------*/
#ifndef FW_BOOT9_H_
#define FW_BOOT9_H_

#include <nitro.h>

/*---------------------------------------------------------------------------*
    User settings (NVRAMConfig at HW_NVRAM_USER_INFO = 0x027FFC80), option
    halfword at +0x64 in the DS Lite layout: the SDK userInfo headers have
    no backlight field.
 *---------------------------------------------------------------------------*/
typedef struct FWConfigOption
{
    u16     language:3;
    u16     agbLcd:1;                   /* GBA mode screen: 0 top, 1 bottom */
    u16     backLight:2;                /* DS Lite backlight level 0..3 */
    u16     autoBoot:1;
    u16     rsv7:2;
    u16     settingsLost:1;             /* bit 9 */
    u16     input_birthday:1;           /* bit 10 */
    u16     input_favoriteColor:1;      /* bits 11-15: as NitroSDK NVRAMConfigOption */
    u16     input_tp:1;
    u16     input_language:1;
    u16     input_rtc:1;
    u16     input_nickname:1;
}
FWConfigOption;

#define FW_CONFIG_OPTION            (*(FWConfigOption *)(HW_NVRAM_USER_INFO + 0x64))
#define FW_CONFIG                   ((NVRAMConfig *)HW_NVRAM_USER_INFO)

/* status word shared with the ARM7 boot (see src/match/arm7boot/user/boot_main.c) */
#define FW_BOOT_STATUS              (*(vu32 *)(HW_RED_RESERVED + 0x90))

/* bits of FW_BOOT_STATUS (set with boot_set_status, some by the ARM7) */
#define FW_STATUS_AGB               0x00000001  /* GBA cartridge with a valid logo */
#define FW_STATUS_CARD              0x00000002  /* DS card with a valid header */
#define FW_STATUS_CARD_BAD_LOGO     0x00000004  /* DS card logo different from the BIOS one */
#define FW_STATUS_GUI_BAD_CRC       0x00000008  /* CRC error of the decompressed GUI parts */
#define FW_STATUS_BOOT_AGB          0x00000010  /* selected: GBA cartridge */
#define FW_STATUS_BOOT_CARD         0x00000020  /* selected: DS card */
#define FW_STATUS_BOOT_SETTINGS     0x00000040  /* selected: settings (gui_main) */
#define FW_STATUS_BOOT_PICTOCHAT    0x00000080  /* selected: PictoChat */
#define FW_STATUS_BOOT_DOWNLOAD     0x00000100  /* selected: DS Download Play */
#define FW_STATUS_BOOT_GUI          (FW_STATUS_BOOT_SETTINGS | FW_STATUS_BOOT_PICTOCHAT | FW_STATUS_BOOT_DOWNLOAD)
#define FW_STATUS_CARD_LOADED       0x00000200  /* ARM7: card program loaded */
#define FW_STATUS_GUI_CHECKED       0x00000400  /* GUI parts decompressed and checked */
#define FW_STATUS_DATA_CHECKED      0x00000800  /* GUI data part checked */
#define FW_STATUS_GUI_LOADED        0x00001000  /* ARM7: GUI parts loaded */
#define FW_STATUS_DATA_LOADED       0x00002000  /* ARM7: GUI data part loaded */
#define FW_STATUS_GUI_READY         0x08000000  /* GUI parts checked without error */
#define FW_STATUS_DATA_CRC_OK       0x10000000  /* CRC of the GUI data part right */
#define FW_STATUS_ARM9_GO           0x20000000  /* cartridge information sent to the ARM7 */
#define FW_STATUS_ARM7_GUI_STARTED        0x40000000  /* ARM7: the ARM7 GUI (part 4) is running (gui_Startup) */
#define FW_STATUS_SELECTED          0x80000000  /* a program is selected */

/*---------------------------------------------------------------------------*
    Flags of the boot menu (FWBootWork.flags, 0x02331AE0 + 0x68).
 *---------------------------------------------------------------------------*/
typedef struct FWMenuFlags
{
    u32     warningShown:1;             /* start-up warning text drawn */
    u32     menuShown:1;                /* menu items drawn */
    u32     topOn:1;                    /* upper screen running */
    u32     reloadPltt:1;               /* V-blank: load the menu palettes once */
    u32     cardInserted:1;             /* valid DS card */
    u32     agbInserted:1;              /* GBA cartridge with a valid logo */
    u32     otherCtrdg:1;               /* another Game Pak (no GBA logo) */
    u32     alarmOpen:1;                /* menu scrolled down to the alarm */
    u32     pulse:1;                    /* touch-to-continue color pulse running */
    u32     logoShown:1;                /* start-up logo drawn */
    u32     birthday:1;                 /* today is the owner's birthday */
    u32     topFading:1;                /* upper screen fading out */
    u32     rsv:20;
}
FWMenuFlags;

/* flags of the menu sub-mode (alarm, questions): FWModeWork.flags */
typedef struct FWModeFlags
{
    u32     alarmOn:1;                  /* answer of the alarm on / off question */
    u32     messageShown:1;             /* sub-mode message drawn */
    u32     ringing:1;                  /* the alarm rings */
    u32     sounding:1;                 /* ring sound on (off while snoozing) */
    u32     minuteDone:1;               /* elapsed text already updated this minute */
    u32     quit:1;                     /* the sub-mode is left */
    u32     rsv:26;
}
FWModeFlags;

/*---------------------------------------------------------------------------*
    Boot sequence area shared with the ARM7 (HW_RED_RESERVED + 0x60), a
    linker-placed object: the code reads it through base + offset literals.
 *---------------------------------------------------------------------------*/
typedef struct FWBootParts
{
    u32         arm7Entry;              /* +0x00: ARM7 load address moved away */
    u32         settingsBad;            /* +0x04 */
    u32         rsv8;
    void       *part4Dst;               /* +0x0C: run address of part 4 (ARM7 GUI, decompressed there) */
    void       *part4Src;               /* +0x10: packed part 4, loaded after part 3 */
    u16         crcData;                /* +0x14: CRC of part 5 (GUI data) */
    u16         crcGui;                 /* +0x16: CRC of parts 3 and 4 (GUI code) */
    u32         pad18[2];
    u32         state;                  /* +0x20: boot state (also FW_BOOT_STATE) */
    u32         arm7State;              /* +0x24 */
}
FWBootParts;

extern FWBootParts fwBootParts;

#define FW_BOOT_STATE               (*(vu32 *)(HW_RED_RESERVED + 0x80))

/*---------------------------------------------------------------------------*
    Fonts (boot_font.c): 1-bit glyphs, code ranges then a sorted code list
 *---------------------------------------------------------------------------*/
typedef struct FWFontRange
{
    u16         first;
    u16         last;
}
FWFontRange;

typedef struct FWFontSize
{
    u16         width:5;                /* glyph width in dots */
    u16         height:5;               /* glyph height in dots */
    u16         rsv:6;
}
FWFontSize;

typedef struct FWFont
{
    const u16  *glyphs;                 /* +0x00 */
    const u16  *codes;                  /* +0x04: codes after the ranges, sorted */
    const FWFontRange *ranges;          /* +0x08 */
    const u8   *widths;                 /* +0x0C: left offset, advance per glyph */
    u16         glyphCount;             /* +0x10 */
    u16         defaultGlyph;           /* +0x12 */
    s16         glyphWords;             /* +0x14: u16 per glyph */
    FWFontSize  size;                   /* +0x16 */
    u16         codeCount;              /* +0x18 */
    u16         rangeCount;             /* +0x1A */
    u32         loaded:1;               /* +0x1C */
    u32         enabled:1;
    u32         rsv:30;
}
FWFont;

/* canvas of canvas_init: characters seen as a bitmap */
typedef struct FWCanvas
{
    u16        *chr;                    /* +0x00 */
    u16         width;                  /* +0x04 */
    u16         height;                 /* +0x06 */
    u16         noDraw;                 /* +0x08 */
    u16         pad0A;
    FWFont     *fonts;                  /* +0x0C */
}
FWCanvas;

/* NitroSystem sound handle (nnsys/snd/player.h) */
typedef struct FWSndHandle
{
    void       *player;
}
FWSndHandle;

/* NitroSystem foundation lists (nnsys/fnd/list.h) */
typedef struct NNSFndLink
{
    void       *prevObject;
    void       *nextObject;
}
NNSFndLink;

typedef struct NNSFndList
{
    void       *headObject;
    void       *tailObject;
    u16         numObjects;
    u16         offset;
}
NNSFndList;

extern void     NNS_FndInitList(NNSFndList *list, u16 offset);
extern void     NNS_FndAppendListObject(NNSFndList *list, void *object);
extern void    *NNS_FndGetNextListObject(NNSFndList *list, void *object);

/* label list: labels drawn into characters of one engine (0x023343AC main, 0x023343C4 sub) */
typedef struct FWLabelList
{
    NNSFndList  list;                   /* +0x00: FWLabel, link at +0 */
    u16         chrBase;                /* +0x0C: first OBJ character name of chrBuf */
    u16         chrNext;                /* +0x0E: next free OBJ character name */
    u16         main;                   /* +0x10: main engine */
    u16         pad12;
    u8         *chrBuf;                 /* +0x14: character buffer */
}
FWLabelList;

/* label: a text drawn into a row of OBJ of one shape */
typedef struct FWLabel
{
    NNSFndLink  link;                   /* +0x00 */
    s16         x;                      /* +0x08 */
    s16         y;                      /* +0x0A */
    u8          w;                      /* +0x0C: text size in dots */
    u8          h;                      /* +0x0D */
    u16         padE;
    GXOamShape  shape;                  /* +0x10 */
    u16         charName;               /* +0x14 */
    u16         pltt;                   /* +0x16 */
    u16         count;                  /* +0x18: number of OBJ */
    u16         textId;                 /* +0x1A: 0xFFFF: text of the text table */
    u16         index;                  /* +0x1C: item of the text table */
    u16         pad1E;
    void       *data;                   /* +0x20: text table */
    FWLabelList *owner;                 /* +0x24 */
    u8          loaded;                 /* +0x28: characters transferred */
    u8          pad29[3];
}
FWLabel;

/*---------------------------------------------------------------------------*
    Sub-mode work of the main screen: FWBootWork + 0xA9C (modeWork .. modeLabel),
    passed by pointer to the sub-mode handlers (alarm, confirmations).
 *---------------------------------------------------------------------------*/
typedef struct FWModeWork
{
    int         timer;                  /* +0x00 */
    int         idleFrames;             /* +0x04: frames without input (backlight dim after 300) */
    int         plane;                  /* +0x08: sub engine planes shown */
    int         blendPlane;             /* +0x0C: sub engine planes blended */
    NVRAMConfigAlarm *alarm;            /* +0x10 */
    RTCTime     time;                   /* +0x14: current time */
    RTCTime     snooze;                 /* +0x20: time the alarm rings again */
    FWSndHandle sound;                  /* +0x2C: alarm sound handle */
    int         state;                  /* +0x30: sub-mode state (menu_update) */
    int         next;                   /* +0x34 */
    FWModeFlags flags;                  /* +0x38 */
    FWLabel     label;                  /* +0x3C */
}
FWModeWork;

/* menu item, 60 bytes; the first 16 bytes come from a constant table */
typedef struct FWItemParam
{
    s16         x;                      /* +0x00 */
    s16         y;                      /* +0x02 */
    int         cell;                   /* +0x04: cell of the item graphics */
    int         textId;                 /* +0x08: text of the label (-1: none) */
    int         touchId;                /* +0x0C: touch rectangle */
}
FWItemParam;

typedef struct FWItem
{
    FWItemParam param;                  /* +0x00 */
    FWLabel     label;                  /* +0x10 */
}
FWItem;

/* touch input object: rectangles from +0x10 */
typedef struct FWTouchRect
{
    fx32        x;
    fx32        y;
    int         id;
}
FWTouchRect;

/* key/touch cursor: 4 rectangles moving towards the positions of the current cursor */
typedef struct FWCursor
{
    FWTouchRect rect[4];                /* +0x00 */
    int         position;               /* +0x30: cursor position (0..6) */
    int         column;                 /* +0x34: column of the upper items, 2 right or 3 left */
}
FWCursor;

/* text position: 12-bit signed coordinate, passed by value */
typedef struct FWCoord
{
    s16     v:12;
    u16     align:2;                    /* 0: from v, 1: centred on v, 2: ending at v */
    u16     lineAlign:2;                /* lines of a text: 0 left, 1 centred, 2 right */
}
FWCoord;

typedef struct FWTextPos
{
    FWCoord x;
    FWCoord y;
}
FWTextPos;

/* text item of a text table */
typedef struct FWTextItem
{
    FWTextPos pos;                      /* +0x00 */
    s8      dx;                         /* +0x04 */
    s8      dy;                         /* +0x05 */
    u16     color:8;                    /* +0x06 */
    u16     pltt:4;                     /* OBJ palette */
    u16     font:4;                     /* font of font_get_label */
    u32     text;                       /* +0x08: offset of the text in the table, 0: none */
}
FWTextItem;

/* software OAM of one engine */
typedef struct FWOamChar
{
    void       *data;                   /* cell data */
    u32         offset;                 /* character offset of its characters (bytes) */
}
FWOamChar;

typedef struct FWOamMgr
{
    GXOamAttr   oam[128];               /* +0x000 */
    MtxFx22     affine[32];             /* +0x400 */
    int         count;                  /* +0x600 */
    int         affineCount;            /* +0x604 */
    FWOamChar   chr[4];                 /* +0x608 */
    int         chrCount;               /* +0x628 */
    u32         chrOffset;              /* +0x62C: next free character offset (bytes) */
}
FWOamMgr;

/* 0x02333120: OAM work, main then sub engine */
typedef struct FWOamWork
{
    FWOamMgr    mgr[2];                 /* +0x000 */
    int         load;                   /* +0xC60: OAM transfer enabled */
}
FWOamWork;

/* OBJ of a cell, 12 bytes */
typedef struct FWCellOam
{
    GXOamAttr   oam;                    /* +0x00 */
    u16         charName;               /* +0x08 */
    u16         pad;
}
FWCellOam;

/* cell table: 8-byte header (count at +6), then 8-byte entries */
typedef FWCoord FWCellOfs;           /* cell offset: 12-bit signed coordinate */

typedef struct FWCellEntry
{
    FWCellOfs   ox;
    FWCellOfs   oy;
    u32         index;
}
FWCellEntry;

typedef struct FWCellTbl
{
    u8          pad0[6];
    u16         count;                  /* +0x06 */
    FWCellEntry entry[1];               /* +0x08 */
}
FWCellTbl;

/* text table: 8-byte header (count at +6), then 12-byte items */
typedef struct FWTextTable
{
    u8          pad0[6];
    u16         count;                  /* +0x06 */
    FWTextItem  item[1];                /* +0x08 */
}
FWTextTable;

/* cell data: offsets of its blocks */
typedef struct FWCellData
{
    u8          pad0[8];
    u32         cells;                  /* +0x08: 6-byte cells */
    u32         oam;                    /* +0x0C: 12-byte OBJ */
    u32         chr;                    /* +0x10: characters */
    u32         chrSize;                /* +0x14 */
}
FWCellData;

typedef struct FWCellDef
{
    u8          width;                  /* +0x00: dots */
    u8          height;                 /* +0x01 */
    u16         firstOam;               /* +0x02 */
    u16         oamCount;               /* +0x04 */
}
FWCellDef;

/* touch rectangle table (boot_font.c): 8-byte header (count at +6), then 6-byte rectangles */
typedef struct FWRect
{
    FWCoord     x;                      /* +0x00 */
    FWCoord     y;                      /* +0x02 */
    u8          w;                      /* +0x04 */
    u8          h;                      /* +0x05 */
}
FWRect;

typedef struct FWRectTable
{
    u8          pad0[6];
    u16         count;                  /* +0x06 */
    FWRect      rect[1];                /* +0x08 */
}
FWRectTable;


/* touch tracking over rectangles (boot_input.c): first fields of FWTouchObj */
#define FW_TOUCH_DOWN       0U          /* the pen has just touched pressedRect */
#define FW_TOUCH_HELD_IN    1U          /* held inside pressedRect */
#define FW_TOUCH_HELD_OUT   2U          /* held, moved out of pressedRect */
#define FW_TOUCH_CLICKED    3U          /* released inside pressedRect */
#define FW_TOUCH_NONE       ((u32)-1)
typedef struct FWTouch
{
    u32         pressedRect;            /* rectangle touched first (-1: none) */
    u32         currentRect;            /* rectangle under the pen */
    u32         state;                  /* FW_TOUCH_* state */
}
FWTouch;

typedef struct FWTouchObj
{
    FWTouch     touch;                  /* +0x00 */
    int         barButton;              /* +0x0C: bar button pushed (0 OK, 1 Back) or -1 */
    FWCursor    cursor;                 /* +0x10: key cursor */
}
FWTouchObj;

/* animation element: up to 4 keys of 24 bytes */
typedef struct FWAnimKey
{
    u32         frame;                  /* +0x00 */
    fx32        val[4];                 /* +0x04: x, y, alpha, scale */
    fx32        ease;                   /* +0x14 */
}
FWAnimKey;

typedef struct FWAnimElem
{
    FWAnimKey   key[4];                 /* +0x00 */
    fx32        cur[4];                 /* +0x60: interpolated x, y, alpha, scale */
    u32         count;                  /* +0x70 */
}
FWAnimElem;

typedef struct FWAnim
{
    int         frame;                  /* +0x00 */
    int         fade;                   /* +0x04 */
    int         fadeOn;                 /* +0x08 */
    FWAnimElem  elem[20];               /* +0x0C */
}
FWAnim;

/* 0x023549F0: boot information returned by boot_info_get (BSS) */
typedef struct FWBootInfo
{
    u32         settingsIncomplete:1;   /* some settings were never entered */
    u32         languageSet:1;          /* the language was entered */
    u32         settingsLost:1;         /* the settings were reset to defaults */
    u32         startHeld:1;            /* START held at power-on: no auto-start */
    u32         startAgb:1;             /* start the GBA cartridge without the menu */
    u32         autoStart:1;            /* auto-start of the DS card (auto mode) */
    u32         startCard:1;            /* start the DS card without the menu */
    u32         rsv7:1;
    u32         needsSetup:1;           /* settings to enter first (incomplete or lost) */
    u32         lidBacklight:1;         /* the lid switches the backlight */
    u32         backlightOn:1;
    u32         rsv:21;
    u32         frameCount;             /* +0x04: frames since the start (system_update) */
}
FWBootInfo;

/* +0xB38 of the boot work: OBJ characters, palette and one text per language */
typedef struct FWNameWork
{
    u8          chr[0x200];             /* +0x000 */
    u8          pltt[0x20];             /* +0x200 */
    u16         text[6][128];           /* +0x220 */
}
FWNameWork;

/*---------------------------------------------------------------------------*
    0x023307E0: boot work area (BSS), one object of 0x136C bytes cleared by
    menu_init. The literals of the original code (0x023308E0,
    0x02331260, 0x023312E0, 0x02331AE0...) are the compiler's split of the
    member offsets for the Thumb load ranges, not separate objects.
 *---------------------------------------------------------------------------*/
typedef struct FWBootWork
{
    FWItem      item[5];                /* +0x000 */
    int         state;                  /* +0x12C */
    int         nextState;              /* +0x130 */
    FWTouchObj  touch;                  /* +0x134 (0x02330914) */
    u32         pad17C;
    FWAnim      anim;                   /* +0x180 (0x02330960) */
    FWModeWork  mode;                   /* +0xA9C (0x0233127C): sub-mode work (alarm, questions) */
    int         selected;               /* +0xB04: selected item (-1: none) */
    int         frameCount;             /* +0xB08: frames of the current state */
    u32         padB0C;
    int         scrollY;                /* +0xB10: vertical scroll towards the alarm */
    void       *warningCells;           /* +0xB14: cell table of the warning of the language */
    u8          banner[0x20];           /* +0xB18 (0x023312F8): card banner (FWNameWork follows) */
    FWNameWork  name;                   /* +0xB38 (0x02331318) */
    int         language;               /* +0x1358: language of the menu */
    int         pulseLevelA;            /* +0x135C: gray level of the pulse color A */
    int         pulseLevelB;            /* +0x1360: gray level of the pulse color B */
    u32         pulseColors;            /* +0x1364: the two pulse colors (BG palette 14) */
    FWMenuFlags flags;                  /* +0x1368 */
}
FWBootWork;


extern FWBootWork       fwBootWork;


/* callbacks of the power management (boot_power.c) */
typedef void (*FWPowerCallback)(void);

#include "fw_boot_api.h"       /* real prototypes of the public functions of the boot */

#endif /* FW_BOOT9_H_ */
