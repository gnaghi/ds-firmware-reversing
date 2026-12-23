/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_chat_members.c

  PictoChat room: bar of the members on the top screen (name labels with
  the member colors, shortened with an ellipsis when the bar is full).

  Original functions: 0x02365444 .. 0x0236580B (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_chat_members.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

#define MEMBERS_MAX         16
#define MEMBERS_WIDTH       224
#define MEMBER_NAME_CHARS   10
#define MEMBER_MSG_CHARS    26
#define CHAR_ELLIPSIS       0x2026

/* 128 bytes */
typedef struct Member
{
    u16         name[MEMBER_NAME_CHARS + 1];    /* +0x00 */
    u16         msg[MEMBER_MSG_CHARS + 1];      /* +0x16 */
    u16         color;                  /* +0x4C */
    u16         pad4E;
    FWLabel     label;                  /* +0x50 */
    u16         x;                      /* +0x7C */
    u16         pad7E;
}
Member;

extern u16     *wcsncpy(u16 *dst, const u16 *src, int n);
extern int      wcslen(const u16 *s);
extern const u16 *net_peer_info_of(int a);
extern int      net_get_peer(int i);

/* GUI data (Part 5) */
extern FWCellTbl gui_chat_room_cell_tbl; /* 0x023A50CC: cells */
extern FWTextTable gui_chat_room_texts; /* 0x023A5F5C: text items */
extern FWCellData gui_chat_obj_cells;   /* 0x023BD258: OBJ */

void            members_layout_shortened(void);
void            members_layout_full(int x);
void            members_layout(void);
Member         *members_at(int x);
void            members_draw(void);
void            members_refresh(void);
void            members_init(void);

static int      sCount;                 /* 0x0237FB58 */
static Member   sMembers[MEMBERS_MAX];  /* 0x0237FB5C */

/*---------------------------------------------------------------------------*
  Name:         members_layout_shortened

  Description:  equal places, names shortened to fit.

  Original:     0x02365444
 *---------------------------------------------------------------------------*/
void members_layout_shortened(void)
{
    u16     name[MEMBER_NAME_CHARS + 1];
    int     slotWidth;
    int     maxWidth;
    int     i;

    name[MEMBER_NAME_CHARS] = 0;
    slotWidth = MEMBERS_WIDTH / sCount;
    maxWidth = slotWidth - 16;
    for (i = 0; i < sCount; i++)
    {
        (void)wcsncpy(name, sMembers[i].name, MEMBER_NAME_CHARS);
        while (name[0] != 0)
        {
            if (font_text_width(font_get_alt(), name, 1) < maxWidth)
            {
                break;
            }
            *(name + wcslen(name) - 1) = 0;
            if (wcslen(name) != 0)
            {
                *(name + wcslen(name) - 1) = CHAR_ELLIPSIS;
            }
        }
        label_set_item(&sMembers[i].label, &gui_chat_room_texts, sMembers[i].color % 2 ? 2 : 1);
        label_set_string(&sMembers[i].label, name);
        sMembers[i].label.pltt = (u16)(sMembers[i].color / 2 + 8);
        sMembers[i].x = (u16)(slotWidth * i);
    }
}

/*---------------------------------------------------------------------------*
  Name:         members_layout_full

  Description:  full names from x.

  Original:     0x02365520
 *---------------------------------------------------------------------------*/
void members_layout_full(int x)
{
    int     i;

    for (i = 0; i < sCount; i++)
    {
        label_set_item(&sMembers[i].label, &gui_chat_room_texts, sMembers[i].color % 2 ? 2 : 1);
        label_set_string(&sMembers[i].label, sMembers[i].name);
        sMembers[i].label.pltt = (u16)(sMembers[i].color / 2 + 8);
        sMembers[i].x = (u16)x;
        x += sMembers[i].label.w + 16;
    }
}

/*---------------------------------------------------------------------------*
  Name:         members_layout

  Description:  lays out the bar.

  Original:     0x0236559C
 *---------------------------------------------------------------------------*/
void members_layout(void)
{
    int     available = MEMBERS_WIDTH - sCount * 14;
    int     i;
    int     total = 0;

    for (i = 0; i < sCount; i++)
    {
        total += font_text_width(font_get_alt(), sMembers[i].name, 1) + 2;
    }
    if (total <= available)
    {
        members_layout_full(available - total);
    }
    else
    {
        members_layout_shortened();
    }
}

/*---------------------------------------------------------------------------*
  Name:         members_at

  Description:  member at x.

  Original:     0x023655F0
 *---------------------------------------------------------------------------*/
Member *members_at(int x)
{
    int     i = 0;
    int     count = sCount;

    for (; i < count; i++)
    {
        Member *member = &sMembers[i];
        int     left = member->x + 21;
        int     right = left + member->label.w + 16;

        if (left < x && x < right)
        {
            return member;
        }
    }
    return NULL;
}

/*---------------------------------------------------------------------------*
  Name:         members_draw

  Description:  draws the bar.

  Original:     0x02365634
 *---------------------------------------------------------------------------*/
void members_draw(void)
{
    int     i;

    for (i = 0; i < sCount; i++)
    {
        int     cell;
        u16     color;
        int     j;
        Member *member;
        int     nameWidth;
        int     parts;
        int     small;

        member = &sMembers[i];
        if (sMembers[i].label.w)
        {
            label_draw(&sMembers[i].label, sMembers[i].x - 1, 0, 0, 0);
        }
        color = sMembers[i].color;
        if (color % 2)
        {
            cell = 24;
        }
        else
        {
            cell = 23;
        }
        (void)obj_draw_cell_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, cell, sMembers[i].x, 0, color / 2 + 8);
        nameWidth = sMembers[i].label.w;
        parts = ((nameWidth + 2) & ~7) / 8;
        if (((nameWidth + 7) & ~7) - parts * 8 < 4)
        {
            small = 1;
        }
        else
        {
            small = 0;
        }
        for (j = 0; j < parts + 1; j++)
        {
            (void)obj_draw_cell_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 21, sMembers[i].x + j * 8, 0, 0);
        }
        (void)obj_draw_cell_pltt(obj_get_sub_mgr(), &gui_chat_obj_cells, &gui_chat_room_cell_tbl, 22, sMembers[i].x + j * 8 - small * 8 / 2, 0,
                     0);
    }
}

/*---------------------------------------------------------------------------*
  Name:         members_refresh

  Description:  members of the room.

  Original:     0x02365754
 *---------------------------------------------------------------------------*/
void members_refresh(void)
{
    int     i;

    sCount = 0;
    for (i = 0; i < MEMBERS_MAX; i++)
    {
        const u16 *info = net_peer_info_of(net_get_peer(i));

        if (info)
        {
            (void)wcsncpy(sMembers[sCount].name, info, MEMBER_NAME_CHARS);
            (void)wcsncpy(sMembers[sCount].msg, info + 10, MEMBER_MSG_CHARS);
            sMembers[sCount].color = info[36];
            sCount++;
        }
    }
    members_layout();
}

/*---------------------------------------------------------------------------*
  Name:         members_init

  Description:  creation.

  Original:     0x023657BC
 *---------------------------------------------------------------------------*/
void members_init(void)
{
    int     i;

    MI_CpuClearFast(sMembers, sizeof(sMembers));
    sCount = 0;
    for (i = 0; i < MEMBERS_MAX; i++)
    {
        label_add_item(label_get_sub_list(), &sMembers[i].label, &gui_chat_room_texts, 1);
    }
}
