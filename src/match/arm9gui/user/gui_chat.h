/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_chat.h

  PictoChat drawing board: the message being written (pen drawing and typed
  text, 256x80 dots, 4 bits per dot), shared by gui_chat_input.c and
  gui_chat_draw.c.
 *---------------------------------------------------------------------------*/

#ifndef NIOUFW_GUI_CHAT_H_
#define NIOUFW_GUI_CHAT_H_

#include "gui9.h"

#define CHAT_LINES          5
#define CHAT_LINE_CHARS     128
#define CHAT_CHR_SIZE       0x2800      /* 256 x 80 dots */

/* tools */
#define CHAT_TOOL_PEN       2
#define CHAT_TOOL_ERASER    3

/* one line of text, 0x104 bytes */
typedef struct ChatLine
{
    u16         chars[CHAT_LINE_CHARS]; /* +0x000 */
    u16         count;                  /* +0x100 */
    u16         width;                  /* +0x102: x of the next character */
}
ChatLine;

/* 0x570 bytes */
typedef struct ChatBoard
{
    FWCanvas    pen;                    /* +0x000: canvas of penChr */
    u32        *penChr;                 /* +0x010: drawing */
    FWCanvas    text;                   /* +0x014: canvas of textChr */
    u32        *textChr;                /* +0x024: typed text */
    FWCanvas    popup;                  /* +0x028: canvas of popupChr */
    u32        *popupChr;               /* +0x038: pop-up shown over the board */
    u32        *composedChr;            /* +0x03C: drawing with the typed text */
    u32        *shown;                  /* +0x040: characters of sub BG1 */
    int         size;                   /* +0x044: size of each buffer */
    u16         penSize:4;              /* +0x048: 0 one dot, 1 square */
    u16         tool:4;
    u16         penOn:1;
    u16         rsv48:7;
    u16         pad4A;
    u16         lastX;                  /* +0x04C */
    u16         lastY;                  /* +0x04E */
    u16         touching;               /* +0x050 */
    u8          pad52[4];
    ChatLine    line[CHAT_LINES];       /* +0x056 */
    u16         cur;                    /* +0x56A: line being written */
    u16         y;                      /* +0x56C: y of the first line */
    u16         idle;                   /* +0x56E: frames the pen stayed */
}
ChatBoard;

/* key repeat (gui_repeat.c) */
typedef struct GUIRepeat
{
    u16         frame;
    u16         delay;
    u16         end;
    u16         fire;
}
GUIRepeat;

/* 0x02380398, 28 bytes */
typedef struct ChatRoom
{
    int         state;                  /* +0x00 */
    GUIRepeat   rep;                    /* +0x04: repeat of the scroll buttons */
    int         button;                 /* +0x0C: button touched, -1 none */
    void       *member;                 /* +0x10: member shown */
    const u16  *msg;                    /* +0x14: its message */
    int         color;                  /* +0x18: its color */
}
ChatRoom;

extern ChatRoom sRoom;
extern ChatBoard sBoard;
extern FWLabel sOwnName;

#endif
