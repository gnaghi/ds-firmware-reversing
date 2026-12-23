/* nioufw-flags: -opt space */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_chat_net.c

  PictoChat room data exchange: members of the room (join, leave, birthday
  greeting), packets received and sent (member info, drawings with their
  melody), system message texts.

  Original functions: 0x02366CC8 .. 0x02367527 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_chat_net.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

#define NET_MEMBERS         16
#define NET_BUF_SIZE        0x4000
#define NET_TYPE_CHAT       3

/* packet kinds */
#define NET_JOIN            0
#define NET_INFO            1
#define NET_MESSAGE         2

/* member states */
#define MEMBER_FREE         0
#define MEMBER_JOINING      1           /* our info still to send */
#define MEMBER_IN           2

#define CHAR_ROOM           0xE029      /* room letter A */
#define CHAR_NAME_MARK      0x2229      /* replaced by a name */
#define CHAR_ROOM_MARK      0x22BF      /* replaced by the room letter */

/* MAC address (halfword aligned) */
typedef struct ChatMac
{
    u16         v[3];
}
ChatMac;

/* member info sent when joining, 76 bytes */
typedef struct ChatInfo
{
    u16         name[10];               /* +0x00 */
    u16         msg[26];                /* +0x14 */
    u16         color;                  /* +0x48 */
    u8          month;                  /* +0x4A: birthday */
    u8          day;                    /* +0x4B */
}
ChatInfo;

/* member of the room, 88 bytes */
typedef struct ChatPeer
{
    ChatMac     mac;                    /* +0x00 */
    ChatInfo    info;                   /* +0x06 */
    u16         pad52;
    int         state;                  /* +0x54 */
}
ChatPeer;

/* packet */
typedef struct ChatPacket
{
    u8          type;                   /* +0x00: NET_TYPE_CHAT */
    u8          kind;                   /* +0x01 */
    ChatMac     mac;                    /* +0x02: sender */
    ChatInfo    info;                   /* +0x08 (NET_MESSAGE: melody then characters at +0x24) */
}
ChatPacket;


extern void    *memset(void *dst, int c, u32 n);
extern int      memcmp(const void *a, const void *b, u32 n);
extern u16     *wcschr(const u16 *s, u16 c);
extern u16     *wcscpy(u16 *dst, const u16 *src);
extern u16     *wcscat(u16 *dst, const u16 *src);
extern u16     *wcsncpy(u16 *dst, const u16 *src, int n);
extern void     chat_play_melody(const void *melody);
extern void     wm_init(int a, void *(*alloc) (u32 size, int alignment), void (*free) (void *block));
extern const ChatMac *wm_get_mac_table(void);
typedef void    (*XferRecvCallback) (u16 aid, u8 *data, u32 size);
extern void     xfer_set_recv_callback(XferRecvCallback callback);

/* melodies (gui_melody.c), 26 bytes each */
extern const u8 gui_melody_default[];   /* 0x02373638 */
extern const u8 gui_melody_up[];        /* 0x02373654 */
extern const u8 gui_melody_left[];      /* 0x0237366E */
extern const u8 gui_melody_down[];      /* 0x02373688 */
extern const u8 gui_melody_right[];     /* 0x023736A2 */

void            net_update_join(void);
BOOL            net_in_room(void);
ChatPeer       *net_find_peer(const ChatMac *mac);
ChatPeer       *net_free_peer(void);
void            net_remove_lost_peers(void);
void            net_send_info_to_new(void);
void            net_send_join(void);
void            net_peer_info(const ChatMac *mac, const ChatInfo *info, BOOL notify);
void            net_peer_left(ChatPeer *peer);
BOOL            net_same_mac(const void *mac1, const void *mac2);
void            net_packet_header(ChatPacket *packet);
void            net_recv_callback(int unused, const void *received, int size);
BOOL            net_send_info(BOOL join);
void            net_handle_packet(void);
void            net_recv_message(const ChatMac *mac, const u8 *message, int size);
void            net_recv_info(const ChatMac *mac, const ChatInfo *info);
void            net_recv_join(const ChatMac *mac, const ChatInfo *info);
void            net_own_entry_message(void);
const ChatInfo *net_peer_info_of(ChatPeer *peer);
ChatPeer       *net_get_peer(int i);
int             net_link_icon(int level);
void            net_request_join(void);
BOOL            net_can_send(void);
void            net_send_drawing(const u8 *chr, int size);
int             net_error(void);
int             net_update(void);
void            net_reset(BOOL leave);
void            net_init(void);
void            net_format_text(u16 *dst, int room, const u16 *name, int textId);
void            net_text_room_full(u16 *dst, int room);
void            net_text_birthday(u16 *dst, const u16 *name);
void            net_text_left(u16 *dst, int room, const u16 *name);
void            net_text_entered(u16 *dst, int room, const u16 *name);

static volatile int sRecvSize;          /* 0x023811D4: set by the receive callback */
static int      sJoin;                  /* 0x023811D8 */
static ChatMac  sMacs[NET_MEMBERS];     /* 0x023811DC */
static ChatPeer sPeers[NET_MEMBERS];    /* 0x0238123C */
static u8       sRecv[NET_BUF_SIZE];    /* 0x023817BC */
static u8       sSend[NET_BUF_SIZE];    /* 0x023857BC */

/*---------------------------------------------------------------------------*
  Name:         net_update_join, net_in_room

  Description:  own join state.

  Original:     0x02366CC8, 0x02366D04
 *---------------------------------------------------------------------------*/
void net_update_join(void)
{
    switch (sJoin)
    {
    case 0:
        if (net_in_room())
        {
            net_request_join();
        }
        break;
    case 1:
    case 2:
        if (!net_in_room())
        {
            sJoin = 0;
        }
        break;
    }
}

BOOL net_in_room(void)
{
    if (wm_get_state() == 6 || wm_get_state() == 7)
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         net_find_peer, net_free_peer

  Description:  member with a MAC address; free entry.

  Original:     0x02366D24, 0x02366D64
 *---------------------------------------------------------------------------*/
ChatPeer *net_find_peer(const ChatMac *mac)
{
    int     i;

    for (i = 0; i < NET_MEMBERS; i++)
    {
        ChatPeer *peer = &sPeers[i];

        if (peer->state && net_same_mac(mac, peer))
        {
            return peer;
        }
    }
    return NULL;
}

ChatPeer *net_free_peer(void)
{
    int     i;

    for (i = 0; i < NET_MEMBERS; i++)
    {
        ChatPeer *peer = &sPeers[i];

        if (peer->state == MEMBER_FREE)
        {
            return peer;
        }
    }
    return NULL;
}

/*---------------------------------------------------------------------------*
  Name:         net_remove_lost_peers

  Description:  removes the members no longer connected.

  Original:     0x02366D8C
 *---------------------------------------------------------------------------*/
void net_remove_lost_peers(void)
{
    if ((u32)(wm_get_state() - 8) > 2)
    {
        OSIntrMode enabled = OS_DisableInterrupts();
        int     i;

        MI_CpuCopy8(wm_get_mac_table(), sMacs, sizeof(sMacs));
        (void)OS_RestoreInterrupts(enabled);
        for (i = 0; i < NET_MEMBERS; i++)
        {
            ChatPeer *peer = &sPeers[i];

            if (peer->state == MEMBER_IN)
            {
                BOOL    found = FALSE;
                int     j;

                for (j = 0; j < NET_MEMBERS; j++)
                {
                    if (net_same_mac(peer, &sMacs[j]))
                    {
                        found = TRUE;
                    }
                }
                if (!found)
                {
                    net_peer_left(peer);
                }
            }
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         net_send_info_to_new, net_send_join

  Description:  sends our info to the new members; join packet.

  Original:     0x02366E08, 0x02366E40
 *---------------------------------------------------------------------------*/
void net_send_info_to_new(void)
{
    int     i;

    for (i = 0; i < NET_MEMBERS; i++)
    {
        ChatPeer *peer = &sPeers[i];

        if (peer->state == MEMBER_JOINING && net_send_info(FALSE))
        {
            peer->state = MEMBER_IN;
        }
    }
}

void net_send_join(void)
{
    if (sJoin == 1 && net_send_info(TRUE))
    {
        sJoin = 2;
    }
}

/*---------------------------------------------------------------------------*
  Name:         net_peer_info

  Description:  member info received: new member ("... entered", birthday
                greeting).

  Original:     0x02366E68
 *---------------------------------------------------------------------------*/
void net_peer_info(const ChatMac *mac, const ChatInfo *info, BOOL notify)
{
    u16     name[12];
    RTCDate date;
    u16     text[128];
    ChatPeer *peer = net_find_peer(mac);

    if (peer == NULL)
    {
        (void)wcsncpy(name, info->name, 10);
        name[10] = 0;
        net_text_entered(text, *chat_get_room(), name);
        if (notify && !net_same_mac(wm_get_mac_address(), mac))
        {
            log_add_system_message(text, 16);
            rtc_get_date(&date);
            if (info->month == date.month && info->day == date.day)
            {
                net_text_birthday(text, name);
                log_add_system_message(text, 18);
            }
        }
        peer = net_free_peer();
    }
    if (peer)
    {
        peer->mac = *mac;
        peer->info = *info;
        peer->state = notify ? MEMBER_JOINING : MEMBER_IN;
        if (peer->state == MEMBER_IN)
        {
            members_refresh();
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         net_peer_left

  Description:  member left ("... left").

  Original:     0x02366F28
 *---------------------------------------------------------------------------*/
void net_peer_left(ChatPeer *peer)
{
    u16     name[32];
    u16     text[130];

    (void)wcsncpy(name, peer->info.name, 10);
    name[10] = 0;
    net_text_left(text, *chat_get_room(), name);
    MI_CpuClearFast(peer, sizeof(ChatPeer));
    peer->state = MEMBER_FREE;
    log_add_system_message(text, 17);
    members_refresh();
}

/*---------------------------------------------------------------------------*
  Name:         net_same_mac, net_packet_header

  Description:  same MAC address; header of a packet.

  Original:     0x02366F74, 0x02366F90
 *---------------------------------------------------------------------------*/
BOOL net_same_mac(const void *mac1, const void *mac2)
{
    if (memcmp(mac1, mac2, sizeof(ChatMac)) == 0)
    {
        return TRUE;
    }
    return FALSE;
}

void net_packet_header(ChatPacket *packet)
{
    MI_CpuCopy8(wm_get_mac_address(), &packet->mac, sizeof(ChatMac));
    packet->type = NET_TYPE_CHAT;
}

/*---------------------------------------------------------------------------*
  Name:         net_recv_callback

  Description:  data received.

  Original:     0x02366FAC
 *---------------------------------------------------------------------------*/
void net_recv_callback(int unused, const void *received, int size)
{
#pragma unused(unused)
    MI_CpuClearFast(sRecv, NET_BUF_SIZE);
    MI_CpuCopyFast(received, sRecv, (u32)size);
    sRecvSize = size;
}

/*---------------------------------------------------------------------------*
  Name:         net_send_info

  Description:  sends our info (join or answer).

  Original:     0x02366FE4
 *---------------------------------------------------------------------------*/
BOOL net_send_info(BOOL join)
{
    if (xfer_can_send())
    {
        ChatPacket *packet = (ChatPacket *)sSend;
        u8      kind;

        MI_CpuClearFast(packet, NET_BUF_SIZE);
        net_packet_header(packet);
        /* a switch keeps the block order of the original (`join ? NET_JOIN : NET_INFO`
           would be canonicalised into `!join` with the blocks swapped) */
        switch (join)
        {
        default:
            kind = NET_JOIN;
            break;
        case FALSE:
            kind = NET_INFO;
            break;
        }
        packet->kind = kind;
        (void)wcsncpy(packet->info.name, settings_get_nickname(), 10);
        (void)wcsncpy(packet->info.msg, settings_copy_message(), 26);
        packet->info.color = (u16)settings_get_color();
        {
            const NVRAMConfigDate *bday = &FW_CONFIG->ncd.owner.birthday;

            packet->info.month = bday->month;
            packet->info.day = bday->day;
        }
        DC_StoreRange(sSend, NET_BUF_SIZE);
        if (xfer_send(sSend, sizeof(ChatPacket)))
        {
            return TRUE;
        }
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         net_handle_packet

  Description:  handles the packet received.

  Original:     0x0236707C
 *---------------------------------------------------------------------------*/
void net_handle_packet(void)
{
    ChatPacket *packet = (ChatPacket *)sRecv;

    if (sRecvSize)
    {
        if (packet->type == NET_TYPE_CHAT)
        {
            switch (packet->kind)
            {
            case NET_JOIN:
                net_recv_join(&packet->mac, &packet->info);
                break;
            case NET_INFO:
                net_recv_info(&packet->mac, &packet->info);
                break;
            case NET_MESSAGE:
                net_recv_message(&packet->mac, (const u8 *)&packet->info, sRecvSize - 8);
                break;
            }
        }
        sRecvSize = 0;
    }
}

/*---------------------------------------------------------------------------*
  Name:         net_recv_message

  Description:  message received: melody, then the drawing into the log.

  Original:     0x023670D4
 *---------------------------------------------------------------------------*/
void net_recv_message(const ChatMac *mac, const u8 *message, int size)
{
    int     drawingSize = size - 28;

    if (!net_same_mac(mac, wm_get_mac_address()))
    {
        ChatPeer *peer = net_find_peer(mac);

        if (peer)
        {
            chat_play_melody(message);
            log_add_message(message + 28, (u32)drawingSize, peer->info.color, peer->info.name);
            rumble_pattern_start(1, 1);
        }
    }
    MI_CpuClearFast(sRecv, NET_BUF_SIZE);
}

/*---------------------------------------------------------------------------*
  Name:         net_recv_info, net_recv_join

  Description:  info of a member already there; join of a member.

  Original:     0x0236713C, 0x02367164
 *---------------------------------------------------------------------------*/
void net_recv_info(const ChatMac *mac, const ChatInfo *info)
{
    net_peer_info(mac, info, FALSE);
    MI_CpuClearFast(sRecv, NET_BUF_SIZE);
}

void net_recv_join(const ChatMac *mac, const ChatInfo *info)
{
    net_peer_info(mac, info, TRUE);
    MI_CpuClearFast(sRecv, NET_BUF_SIZE);
}

/*---------------------------------------------------------------------------*
  Name:         net_own_entry_message

  Description:  own entry message (and own birthday greeting).

  Original:     0x0236718C
 *---------------------------------------------------------------------------*/
void net_own_entry_message(void)
{
    RTCDate date;
    u16     text[128];
    const NVRAMConfigDate *bday;

    net_text_entered(text, *chat_get_room(), settings_get_nickname());
    log_add_system_message(text, 16);
    rtc_get_date(&date);
    bday = &FW_CONFIG->ncd.owner.birthday;
    if (date.month == bday->month && date.day == bday->day)
    {
        net_text_birthday(text, settings_get_nickname());
        log_add_system_message(text, 18);
    }
}

/*---------------------------------------------------------------------------*
  Name:         net_peer_info_of, net_get_peer, net_link_icon, net_request_join

  Description:  info of a member (not ours); member i; icon of a substate;
                join request.

  Original:     0x023671E4, 0x02367208, 0x02367218, 0x02367254
 *---------------------------------------------------------------------------*/
const ChatInfo *net_peer_info_of(ChatPeer *peer)
{
    if (peer->state == MEMBER_IN && !net_same_mac(wm_get_mac_address(), peer))
    {
        return &peer->info;
    }
    return NULL;
}

ChatPeer *net_get_peer(int i)
{
    return &sPeers[i];
}

int net_link_icon(int level)
{
    switch (level)
    {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 3;
    case 5:
        return 0;
    }
    return 0;
}

void net_request_join(void)
{
    sJoin = 1;
}

/*---------------------------------------------------------------------------*
  Name:         net_can_send

  Description:  TRUE if a message can be sent.

  Original:     0x02367260
 *---------------------------------------------------------------------------*/
BOOL net_can_send(void)
{
    if (wm_get_state() == 6 || wm_get_state() == 7)
    {
        return xfer_can_send();
    }
    if (wm_get_state() == 3 || wm_get_state() == 4 || wm_get_state() == 5 || wm_get_state() == 8 ||
        wm_get_state() == 2)
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         net_send_drawing

  Description:  sends a drawing (melody chosen with L + pad).

  Original:     0x023672B0
 *---------------------------------------------------------------------------*/
void net_send_drawing(const u8 *chr, int size)
{
    if (xfer_can_send())
    {
        ChatPacket *packet = (ChatPacket *)sSend;

        MI_CpuClearFast(packet, NET_BUF_SIZE);
        net_packet_header(packet);
        packet->kind = NET_MESSAGE;
        MI_CpuCopy8(gui_melody_default, &packet->info, 26);
        if (input_key_held(PAD_BUTTON_L))
        {
            if (input_key_held(PAD_KEY_UP))
            {
                MI_CpuCopy8(gui_melody_up, &packet->info, 26);
            }
            else if (input_key_held(PAD_KEY_LEFT))
            {
                MI_CpuCopy8(gui_melody_left, &packet->info, 26);
            }
            else if (input_key_held(PAD_KEY_DOWN))
            {
                MI_CpuCopy8(gui_melody_down, &packet->info, 26);
            }
            else if (input_key_held(PAD_KEY_RIGHT))
            {
                MI_CpuCopy8(gui_melody_right, &packet->info, 26);
            }
        }
        MI_CpuCopy8(chr, (u8 *)packet + 36, (u32)size);
        DC_StoreRange(sSend, NET_BUF_SIZE);
        (void)xfer_send(sSend, size + 36);
    }
}

/*---------------------------------------------------------------------------*
  Name:         net_error

  Description:  error of the wireless state (1 room error, 2 fatal).

  Original:     0x02367394
 *---------------------------------------------------------------------------*/
int net_error(void)
{
    switch (wm_get_state())
    {
    case 12:
    case 13:
        return 1;
    case 14:
        return 2;
    }
    return 0;
}

/*---------------------------------------------------------------------------*
  Name:         net_update, net_reset, net_init

  Description:  per frame; leave; creation.

  Original:     0x023673BC, 0x023673E0, 0x0236741C
 *---------------------------------------------------------------------------*/
int net_update(void)
{
    net_handle_packet();
    net_update_join();
    net_send_join();
    net_remove_lost_peers();
    net_send_info_to_new();
    return wm_get_state();
}

void net_reset(BOOL leave)
{
    sRecvSize = 0;
    sJoin = 0;
    if (leave)
    {
        wm_stop();
    }
    MI_CpuClearFast(sPeers, sizeof(sPeers));
}

void net_init(void)
{
    wm_init(2, gui_heap_alloc_aligned, gui_heap_free);
    xfer_set_recv_callback((XferRecvCallback)net_recv_callback);
    sRecvSize = 0;
    sJoin = 0;
    MI_CpuClearFast(sPeers, sizeof(sPeers));
}

/*---------------------------------------------------------------------------*
  Name:         net_format_text .. net_text_entered

  Description:  system message texts (name and room letter inserted).

  Original:     0x02367468, 0x023674E0, 0x023674F4, 0x02367508, 0x02367518
 *---------------------------------------------------------------------------*/
void net_format_text(u16 *dst, int room, const u16 *name, int textId)
{
    const u16 *fmt = msg_get(textId);
    const u16 *tail = wcschr(fmt, CHAR_NAME_MARK);
    u16    *mark;
    u16     roomChar;

    (void)wcscpy(dst, fmt);
    if (name)
    {
        mark = wcschr(dst, CHAR_NAME_MARK);
        if (mark)
        {
            (void)wcscpy(mark, name);
        }
        (void)wcscat(dst, tail + 1);
    }
    mark = wcschr(dst, CHAR_ROOM_MARK);
    roomChar = (u16)(room + CHAR_ROOM);
    while (mark)
    {
        *mark = roomChar;
        mark = wcschr(mark + 1, CHAR_ROOM_MARK);
    }
}

void net_text_room_full(u16 *dst, int room)
{
    net_format_text(dst, room, NULL, 60);
}

void net_text_birthday(u16 *dst, const u16 *name)
{
    net_format_text(dst, 0, name, 6);
}

void net_text_left(u16 *dst, int room, const u16 *name)
{
    net_format_text(dst, room, name, 9);
}

void net_text_entered(u16 *dst, int room, const u16 *name)
{
    net_format_text(dst, room, name, 8);
}
