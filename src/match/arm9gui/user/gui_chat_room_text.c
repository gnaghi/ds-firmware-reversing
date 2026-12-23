/* nioufw-cc: 2004/b56 */
/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_chat_room_text.c

  PictoChat chat room: error and member message pop-ups drawn on the board.
  They pass a 2-byte coordinate by value through [sp-4], which only mwccarm
  2004/b56 does (see src/match/arm9boot/user/boot_label_text.c); the rest of
  the chat room is in gui_chat_room.c.

  Original functions: 0x02365B84, 0x02365D98 (Thumb).
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_chat_room_text.c --asm
 *---------------------------------------------------------------------------*/

#include "gui_chat.h"

#define MSG_LINE_CHARS      13

extern u16     *wcscpy(u16 *dst, const u16 *src);
extern u16     *wcsncpy(u16 *dst, const u16 *src, int n);

void            room_open_error(void);
void            room_open_member(void);

/*---------------------------------------------------------------------------*
  Name:         room_open_error

  Description:  opens the error pop-up (text of the wireless error).

  Original:     0x02365B84
 *---------------------------------------------------------------------------*/
void room_open_error(void)
{
    FWTextPos pos;
    u16     text[256];

    pos.x.align = pos.y.align = pos.x.lineAlign = pos.y.lineAlign = 0;
    MI_CpuClearFast(sBoard.popupChr, (u32)sBoard.size);
    pos.x.v = 26;
    pos.y.v = 2;
    switch (wm_get_state())
    {
    case 12:
        (void)wcscpy(text, msg_get(59));
        break;
    case 13:
        net_text_room_full(text, *chat_get_room());
        break;
    case 14:
        (void)wcscpy(text, msg_get(61));
        break;
    default:
        (void)wcscpy(text, msg_get(59));
        break;
    }
    font_draw_text(font_get_main(), &sBoard.popup, pos.x, pos.y, 1, 4, text, 1);
    sRoom.button = -1;
    snd_play_se(35);
    chat_dim_outside_window(TRUE);
}

/*---------------------------------------------------------------------------*
  Name:         room_open_member

  Description:  opens the member pop-up (2 lines of its message).

  Original:     0x02365D98
 *---------------------------------------------------------------------------*/
void room_open_member(void)
{
    FWTextPos pos;
    u16     text[MSG_LINE_CHARS + 1];

    snd_play_se(40);
    member_load_pltt(sRoom.color);
    pos.x.align = pos.y.align = pos.x.lineAlign = pos.y.lineAlign = 0;
    MI_CpuClearFast(sBoard.popupChr, (u32)sBoard.size);
    text[MSG_LINE_CHARS] = 0;
    pos.x.v = 26;
    pos.y.v = 18;
    (void)wcsncpy(text, sRoom.msg, MSG_LINE_CHARS);
    font_draw_text(font_get_main(), &sBoard.popup, pos.x, pos.y, 1, 3, text, 1);
    pos.y.v += 16;
    (void)wcsncpy(text, sRoom.msg + MSG_LINE_CHARS, MSG_LINE_CHARS);
    font_draw_text(font_get_main(), &sBoard.popup, pos.x, pos.y, 1, 3, text, 1);
    label_set_string(&sOwnName, sRoom.member);
    sRoom.button = -1;
    chat_dim_outside_window(TRUE);
}
