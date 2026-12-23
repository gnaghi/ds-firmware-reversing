/* nioufw-flags: -opt speed */
/* nioufw-include-local: ../sdk/libwm_old/include */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
#define NIOUFW_WM_OLD   /* WM library of the firmware (sdk/libwm_old): older than the SDK 2.0 headers */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_wm.c

  Wireless layer of PictoChat (over the WM library): start and end of WM,
  resets with retries, state of the layer, link level, scan callbacks.

  Original functions: 0x02369488 .. 0x02369B83 (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt space, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_wm.c --asm
 *---------------------------------------------------------------------------*/

#include "gui_wm.h"

/* states of the layer (sState) */
#define GUI_WM_STOP         0           /* WM not initialised */
#define GUI_WM_IDLE         1
#define GUI_WM_BUSY         2           /* reset in progress */
#define GUI_WM_SCANNING     3
#define GUI_WM_HOSTING      4           /* parent started, alone */
#define GUI_WM_CONNECTING   5
#define GUI_WM_CHILD        6           /* member of the room */
#define GUI_WM_PARENT       7           /* host of the room */
#define GUI_WM_CONNECTED    8           /* MP not started yet */
#define GUI_WM_MP_CHILD     9           /* MP started, waiting for the MAC table */
#define GUI_WM_MP_PARENT    10          /* MP started, waiting for a hello */
#define GUI_WM_ENDED        11          /* WM ended, buffer kept */
#define GUI_WM_ERROR        12          /* states >= 12 are errors */
#define GUI_WM_ROOM_FULL    13
#define GUI_WM_FATAL        14

/* link levels returned by wm_get_link_level (0-3 = WM_LINK_LEVEL_x) */
#define GUI_WM_LEVEL_NO_LINK    4
#define GUI_WM_LEVEL_NONE       5

/* resets asked from a callback (sPendingReset) */
#define GUI_WM_PENDING_IDLE     1
#define GUI_WM_PENDING_END      2
#define GUI_WM_PENDING_STOP     3


#define GUI_WM_RESET_RETRIES    16
#define GUI_WM_IDLE_TIMEOUT     2000    /* ms */


#define GUI_WM_PARENTS_MAX      8       /* parents kept per room */
#define GUI_WM_KIND_HOST        0xBD8A  /* WMRoomInfo.kind */
#define GUI_WM_KIND_MEMBER      0x2348
#define GUI_WM_KIND_KEEP        0xE34D  /* wm_set_room_info: keep the kind */
#define GUI_WM_ROOM_VERSION     4
#define GUI_WM_PARENT_TIMEOUT   4000    /* ms without beacon before a parent is dropped */
#define GUI_WM_JOIN_DELAY       500     /* ms */
#define GUI_WM_REFORM_TIME      5000    /* ms to form the room again after the host left */
#define GUI_WM_REFORM_RANK_TIME 800     /* ms per MAC address rank */
#define GUI_WM_ALONE_TIME       1200    /* ms (+ 0-995) a host stays alone */
#define GUI_WM_ALONE_ALARM      1000    /* ms */

#define GUI_WM_MEMBERS          16
#define GUI_WM_NO_AID           0xFFFF
#define GUI_WM_PORT             12      /* PictoChat MAC table port */
#define GUI_WM_PACKET_SIZE      0x68    /* header + MAC table */
#define GUI_WM_GAME_INFO_SIZE   0x70
#define GUI_WM_RECV_BUF_SIZE    0x1840
#define GUI_WM_SEND_BUF_SIZE    0xE0
#define GUI_WM_PORT_BUF_SIZE    0xC0

/* packets of the port */
#define GUI_WM_PACKET_TABLE     4       /* host -> members: MAC table */
#define GUI_WM_PACKET_CLOSE     5
#define GUI_WM_PACKET_HELLO     6       /* member -> host */

/* message transfer (ports 13 and 14) */
#define XFER_PORT_CTRL          13
#define XFER_PORT_DATA          14
#define XFER_NO_AID             0xFFFF
#define XFER_CHUNK_SIZE         160     /* data bytes per packet */
#define XFER_DATA_MAX           (XFER_CHUNK_SIZE + 12)
#define XFER_PACKET_BUF_SIZE    0xC0
#define XFER_WINDOW             1600    /* bytes sent ahead of the host acknowledgement */

/* control packets */
#define XFER_CTRL_REQUEST       0       /* member -> host: may I send? */
#define XFER_CTRL_GRANT         1       /* host -> all: this member sends */
#define XFER_DATA               2
#define XFER_CTRL_DONE          3       /* member -> host: message sent */

/* sSendState */
#define XFER_SEND_IDLE          0
#define XFER_SEND_REQUESTED     1
#define XFER_SEND_GRANTED       2

/* sGranting (host) */
#define XFER_GRANT_IDLE         0
#define XFER_GRANT_BUSY         2
#define XFER_GRANT_DONE         3       /* waiting for the grant packet to be sent */


#define GUI_WM_RANDOM_MUL       0x5EEDF715
#define GUI_WM_RANDOM_ADD       0x1B0CB173

/* sort key of a MAC address */
#define GUI_WM_MAC_KEY(mac)     ((u32)((mac)->v[1] << 16 | (mac)->v[2]))
#define GUI_WM_MAC_EQUAL(mac, entry)     ((mac)->v[0] == (entry)[0] && (mac)->v[1] == (entry)[1] && (mac)->v[2] == (entry)[2])
#define GUI_WM_MAC(table, i)    (*(volatile GUIWmMac *)(table)[i])     /* entry of a MAC table */
#define GUI_WM_PRINTF(value)    ((void)*(volatile u16 *)&(value))
#define GUI_WM_NEXT_RANDOM()    (sRandom = sRandom * GUI_WM_RANDOM_MUL + GUI_WM_RANDOM_ADD)

/* stop of the scan (sScanStop) */
#define GUI_WM_SCAN_AGAIN       0
#define GUI_WM_SCAN_END         1


typedef BOOL    (*GUIWmParentFilter) (WMStartScanCallback *callback);

/* MAC address (halfword aligned) */
typedef struct GUIWmMac
{
    u16         v[3];
}
GUIWmMac;

/* header of the packets of the port */
typedef struct GUIWmPacketHeader
{
    u16         type;                   /* GUI_WM_PACKET_xxx */
    u16         size;
    u32         random;
}
GUIWmPacketHeader;

/* ring buffer of fixed size items */
typedef struct XferQueue
{
    void       *items;                  /* +0x00 */
    u32         itemSize;               /* +0x04 */
    volatile u16 head;                  /* +0x08: read */
    volatile u16 tail;                  /* +0x0A: write */
    u16         capacity;               /* +0x0C */
    u16         rsvE;
}
XferQueue;

/* control packet, 0x14 bytes */
typedef struct XferCtrlPacket
{
    u16         type;                   /* XFER_CTRL_xxx */
    u16         size;
    u8          aid;                    /* sender of the message */
    u8          rsv5;
    u16         rsv6;
    u32         msgSize;                /* +0x08 */
    u8          sent;                   /* +0x0C: XFER_CTRL_DONE */
    u8          rsv0D[3];
    u32         requestId;              /* +0x10 */
}
XferCtrlPacket;

/* header of a data packet */
typedef struct XferDataHeader
{
    u16         type;                   /* XFER_DATA */
    u16         size;
    u8          aid;
    u8          rsv5;
    u8          length;                 /* +0x06 */
    u8          last;                   /* +0x07 */
    int         offset;                 /* +0x08 */
}
XferDataHeader;

/* request of the MP send queue */
typedef struct MpSendRequest
{
    const void *data;                   /* +0x00 */
    void        (*callback) (void *arg);    /* +0x04 */
    u16         rsv8;
    u16         port;                   /* +0x0A */
    u16         size;                   /* +0x0C */
    u16         destBitmap;             /* +0x0E */
}
MpSendRequest;

/* WMPortSendCallback of the WM library of the firmware */
typedef struct MpPortSendCallback
{
    u16         apiid;
    u16         errcode;
    u16         wlCmdID;
    u16         wlResult;
    u16         state;
    u16         port;                   /* +0x0A */
    u16         destBitmap;
    u16         restBitmap;
    const void *data;                   /* +0x10 */
    u16         size;
    u16         seqNo;
    void       *arg;                    /* +0x18: callback of the request */
}
MpPortSendCallback;

typedef void    (*XferRecvCallback) (u16 aid, u8 *data, u32 size);


BOOL            wm_is_error(void);
void            wm_set_state_unless_fatal(int state);
void            wm_set_state(int state);
void            wm_end_reset(void);
void            wm_reset_callback(void *arg);
void            wm_reset(WMCallbackFunc callback, BOOL force);
void            wm_end_callback(void *arg);
BOOL            wm_end(void);
void            wm_initialize_callback(void *arg);
BOOL            wm_initialize(void);
int             wm_room_member_count(const u8 *room);
int             wm_room_signal_level(const u8 *room);
int             wm_get_link_level(void);
const u16      *wm_get_mac_address(void);
WMStatus       *wm_get_status(void);
int             wm_get_state(void);
void            wm_wait_idle(BOOL stopIsIdle);
void            wm_reset_to_idle(void);
void            wm_release(void);
void            wm_reset_to_stop(void);
void            wm_reset_to_end(void);
BOOL            wm_handle_pending_reset(void);
void            wm_restart(void);
void            wm_shutdown(void);
void            wm_request_reset(void);
BOOL            wm_init(u16 dmaNo, GUIWmAllocFunc alloc, GUIWmFreeFunc free);
void            wm_idle_callback(void *arg);
void            wm_end_scan(void);
void            wm_scan_callback(void *arg);

/* scan */
void            wm_start_scan(void);
WMParent       *wm_find_room_parent(int room);
BOOL            wm_accept_parent(WMStartScanCallback *callback, const WMRoomInfo *info);
BOOL            wm_connect_best_parent(void);
void            wm_join_found_host(void);
void            wm_found_alarm(void *arg);
void            wm_parent_found(WMStartScanCallback *callback);
void            wm_set_scan_param(void);
BOOL            wm_stop_scan(void);
BOOL            wm_scan_next(void);
void            wm_scan_alarm(void *arg);
BOOL            wm_start_search(int room, BOOL join, BOOL rescan, int timeMs);
u8              wm_get_room(void);
void            wm_select_room(int room);
void            wm_set_channel(u16 channel);
void            wm_set_parent_filter(GUIWmParentFilter filter);
void            wm_free_scan(void);
void            wm_alloc_scan(u8 rooms, u8 parentsPerRoom);

/* MP: room hosted or joined */
void            wm_rejoin_callback(void *arg);
void            wm_reform_callback(void *arg);
int             wm_get_mac_rank(void);
void            wm_end_mp_callback(void *arg);
void            wm_end_mp(void);
void            wm_mp_callback(void *arg);
void            wm_start_mp(void);
void            wm_game_info_callback(void *arg);
void            wm_set_game_info(void);
void            wm_disconnect_callback(void *arg);
void            wm_disconnect(u16 aid);
void            wm_connect_callback(void *arg);
void            wm_start_connect(const WMBssDesc *bss);
void            wm_leave_callback(void *arg);
void            wm_end_parent(void);
void            wm_parent_callback(void *arg);
void            wm_start_parent(void);
void            wm_parent_param_callback(void *arg);
void            wm_set_parent_param(void);
BOOL            wm_check_leaving(void);
void            wm_recv_mac_table(const void *data);
void            wm_child_port_recv(WMPortRecvCallback *callback);
void            wm_child_disconnected(WMStartConnectCallback *callback);
void            wm_connect_beacon_lost(WMStartConnectCallback *callback);
void            wm_child_connected(WMStartConnectCallback *callback);
void            wm_connect_started(WMStartConnectCallback *callback);
void            wm_recv_hello(const void *data);
void            wm_parent_port_recv(WMPortRecvCallback *callback);
void            wm_member_left(WMStartParentCallback *callback);
void            wm_member_joined(WMStartParentCallback *callback);
void            wm_beacon_sent(WMStartParentCallback *callback);
void            wm_parent_started(WMStartParentCallback *callback);
void            wm_cancel_alone_alarm(void);
void            wm_alone_alarm(void *arg);
void            wm_port_callback(void *arg);
void            wm_clear_mac_table(void);
void            wm_dump_mac_table(void);
void            wm_reform_alarm(void *arg);
BOOL            wm_is_former_member(WMStartScanCallback *callback);
void            wm_send_close(void);
void            wm_table_sent(void *arg);
void            wm_send_mac_table(void);
void            wm_send_hello(void);
void            wm_set_member_mac(int aid, const GUIWmMac *mac);
void            wm_connect_parent(WMParent *parent, BOOL reconnect);
void            wm_open_room(BOOL autoRestart);
void            wm_init_parent_param(void);
void            wm_set_room_info(u16 kind, u8 players);
void            wm_set_parent_channel(u16 channel);
GUIWmMac       *wm_get_mac_table(void);
u16             wm_get_aid(void);
u32             wm_random(void);
void            wm_leave_room(void);
void            wm_stop(void);
BOOL            wm_enter_room(int room, WMParent *parent);
void            wm_free_mp(void);
void            wm_alloc_mp(void);
void            wm_reset_mp(void);

/* message transfer */
void            xfer_queue_reset(XferQueue *queue);
BOOL            xfer_queue_empty(XferQueue *queue);
BOOL            xfer_queue_get(XferQueue *queue, void *item, u32 size);
BOOL            xfer_queue_put(XferQueue *queue, const void *item, u32 size);
void            xfer_queue_free(XferQueue *queue);
void            xfer_queue_init(XferQueue *queue, u32 itemSize, int capacity);
void            xfer_sent_callback(void *arg);
void            xfer_send_data_chunk(void);
void            xfer_send_done(u8 sent);
void            xfer_grant_next(void);
void            xfer_send_request(void);
void            xfer_data_port_callback(void *arg);
void            xfer_member_left(WMPortRecvCallback *callback);
void            xfer_recv_data(WMPortRecvCallback *callback);
void            xfer_ctrl_port_callback(void *arg);
void            xfer_recv_done(WMPortRecvCallback *callback, XferCtrlPacket *packet);
void            xfer_recv_grant(WMPortRecvCallback *callback, XferCtrlPacket *packet);
void            xfer_recv_request(WMPortRecvCallback *callback, XferCtrlPacket *packet);
void            xfer_reset(void);
void            xfer_set_recv_callback(XferRecvCallback callback);
BOOL            xfer_send(u8 *data, int size);
BOOL            xfer_can_send(void);
void            xfer_free(void);
void            xfer_alloc(u32 recvSize);
void            mp_send_callback(void *arg);
void            mp_send_next(void);
BOOL            mp_send(u16 port, const void *data, u16 size, u16 destBitmap, void (*callback) (void *));
BOOL            mp_send_idle(void);
void            mp_send_reset(void);
void            mp_send_free(void);
void            mp_send_init(void);


static u16      sDmaNo;                 /* 0x02390758 */
static void    *sWmBuf;                 /* 0x0239075C: WM_Initialize system buffer */
static volatile int sResetTarget;           /* 0x02390760: state wanted after the reset */
static GUIWmFreeFunc sFree;             /* 0x02390764 */
static int      sResetting;             /* 0x02390768 */
static volatile int sState;             /* 0x0239076C */
static int      sPendingReset;          /* 0x02390770 */
static GUIWmAllocFunc sAlloc;           /* 0x02390774 */
static volatile int sResetRetries;          /* 0x02390778 */
static u16      sMacAddress[3];         /* 0x0239077C */
static u8       sRoomCount;             /* 0x02390784 */
static u8       sParentsPerRoom;        /* 0x02390788 */
static u8       sRoom;                  /* 0x0239078C */
static u16      sChannel;               /* 0x02390790 */
static int      sRescan;                /* 0x02390794: scan again after a connection failed */
static volatile int sScanStop;              /* 0x02390798 */
static int      sJoinHost;              /* 0x0239079C: a host was found while joining */
static int      sFoundAlarmSet;         /* 0x023907A0 */
static WMScanParam *sScanParam;         /* 0x023907A4 */
static int      sJoining;               /* 0x023907A8 */
static GUIWmParentFilter sParentFilter; /* 0x023907AC */
static WMBssDesc *sBssBuf;              /* 0x023907B0 */
static int      sScanAlarmPending;      /* 0x023907B4 */
static int      sScanTimeMs;            /* 0x023907B8 */
static WMParentList *sRooms;            /* 0x023907BC */
static OSAlarm  sFoundAlarm;            /* 0x023907C0 */
static OSAlarm  sScanAlarm;             /* 0x023907EC */
static volatile u16 sPlayerCount;          /* 0x02390818 */
static volatile u16 sSendBufSize;          /* 0x0239081C */
static volatile u16 sRecvBufSize;          /* 0x02390820 */
static volatile u16 sAid;                   /* 0x02390824: our AID, GUI_WM_NO_AID */
static u16      sGameInfoSize;          /* 0x02390828 */
static u16      sTgid;                  /* 0x0239082C */
static u16      sParentChannel;         /* 0x02390830 */
static void    *sSendBuf;               /* 0x02390834 */
static int      sMpPending;             /* 0x02390838: start MP once the beacon is updated */
static int      sPortSending;           /* 0x0239083C */
static int      sMpStarted;             /* 0x02390840 */
static void    *sRecvBuf;               /* 0x02390844 */
static int      sPortPending;           /* 0x02390848 */
static u32      sRandom;                /* 0x0239084C */
static int      sReconnect;             /* 0x02390850: search again when the connection failed */
static int      sEndingMp;              /* 0x02390854 */
static u8      *sGameInfo;              /* 0x02390858: user game info of the beacon */
static int      sLeaving;               /* 0x0239085C */
static u8      *sPortBuf;               /* 0x02390860 */
static int      sAutoRestart;           /* 0x02390864 */
static int      sMembersChanged;        /* 0x02390868 */
static int      sReforming;             /* 0x0239086C: the room is formed again after the host left */
static WMParentParam *sParentParam;  /* 0x02390870 */
static int      sAloneAlarmSet;         /* 0x02390874 */
static int      sAloneTimeoutMs;        /* 0x02390878 */
static OSTick   sParentStartTick;       /* 0x0239087C */
static OSAlarm  sAloneAlarm;            /* 0x02390884 */
static OSAlarm  sReformAlarm;           /* 0x023908B0 */
static volatile u16 sMembers[GUI_WM_MEMBERS][3];   /* 0x023908DC: MAC by AID, while the room is formed again */
static volatile u16 sMacTable[GUI_WM_MEMBERS][3];  /* 0x0239093C: MAC of the members, host first */
static u16      sSenderAid;             /* 0x0239099C: member sending its message */
static u32      sRequestId;             /* 0x023909A0 */
static u32      sDataItemSize;          /* 0x023909A4 */
static u8      *sCtrlPacket;            /* 0x023909A8: control packet sent by the host */
static u8      *sDataPacket;            /* 0x023909AC */
static volatile int sSendState;            /* 0x023909B0 */
static u32      sSenderSize;            /* 0x023909B4: size of the message received */
static volatile int sSendOffset;           /* 0x023909B8 */
static int      sRecvOffset;            /* 0x023909BC: last offset received (or acknowledged) */
static int      sDataBusy;              /* 0x023909C0 */
static u8      *sSendData;              /* 0x023909C4 */
static volatile int sSendSize;             /* 0x023909C8 */
static int      sGrantActive;           /* 0x023909CC */
static u8      *sMsgBuf;                /* 0x023909D0: message received */
static u8      *sCtrlSendBuf;           /* 0x023909D4: control packet sent by a member */
static int      sGranting;              /* 0x023909D8 */
static XferRecvCallback sRecvCallback;  /* 0x023909DC */
static XferQueue sDataQueue;            /* 0x023909E0: data packets the host forwards */
static XferQueue sCtrlQueue;            /* 0x023909F0: requests the host grants */
static int      sMpSending;             /* 0x02390A00 */
static XferQueue sMpSendQueue;          /* 0x02390A04 */

/*---------------------------------------------------------------------------*
  Name:         wm_is_error

  Original:     0x02369488
 *---------------------------------------------------------------------------*/
BOOL wm_is_error(void)
{
    if (sState >= GUI_WM_ERROR)
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         wm_set_state_unless_fatal, wm_set_state

  Description:  sets the state (wm_set_state keeps an error state).

  Original:     0x0236949C, 0x023694AC
 *---------------------------------------------------------------------------*/
void wm_set_state_unless_fatal(int state)
{
    if (sState != GUI_WM_FATAL)
    {
        sState = state;
    }
}

void wm_set_state(int state)
{
    if (sState < GUI_WM_ERROR)
    {
        sState = state;
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_end_reset

  Original:     0x023694BC
 *---------------------------------------------------------------------------*/
void wm_end_reset(void)
{
    sResetting = 0;
}

/*---------------------------------------------------------------------------*
  Name:         wm_reset_callback

  Description:  WM_Reset done: idle (or ends WM), else retries up to 16 times.

  Original:     0x023694C8
 *---------------------------------------------------------------------------*/
void wm_reset_callback(void *arg)
{
    WMCallback *callback = (WMCallback *)arg;

    sPendingReset = 0;
    wm_end_reset();
    if (callback->errcode == WM_ERRCODE_SUCCESS)
    {
        sResetRetries = 0;
        wm_set_state(GUI_WM_IDLE);
        if (sResetTarget == GUI_WM_STOP || sResetTarget == GUI_WM_ENDED)
        {
            (void)wm_end();
        }
    }
    else
    {
        if (++sResetRetries > GUI_WM_RESET_RETRIES)
        {
            wm_set_state(GUI_WM_FATAL);
            return;
        }
        wm_reset(wm_reset_callback, TRUE);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_reset

  Description:  starts WM_Reset (unless one is running; when not forced,
                not in an error state).

  Original:     0x02369538
 *---------------------------------------------------------------------------*/
void wm_reset(WMCallbackFunc callback, BOOL force)
{
    if (!sResetting)
    {
        WMErrCode result;

        if (force)
        {
            wm_set_state_unless_fatal(GUI_WM_BUSY);
        }
        else if (wm_get_state() >= GUI_WM_ERROR)
        {
            return;
        }
        result = WM_Reset(callback);
        sResetting = 1;
        if (result != WM_ERRCODE_OPERATING)
        {
            wm_set_state(GUI_WM_ERROR);
            sResetting = 0;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_end_callback

  Original:     0x02369580
 *---------------------------------------------------------------------------*/
void wm_end_callback(void *arg)
{
    WMCallback *callback = (WMCallback *)arg;

    if (callback->errcode == WM_ERRCODE_SUCCESS)
    {
        if (sResetTarget == GUI_WM_STOP)
        {
            wm_release();
            wm_set_state(GUI_WM_STOP);
        }
        else if (sResetTarget == GUI_WM_ENDED)
        {
            wm_set_state(GUI_WM_ENDED);
        }
    }
    else
    {
        wm_set_state(GUI_WM_ERROR);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_end

  Original:     0x023695C4
 *---------------------------------------------------------------------------*/
BOOL wm_end(void)
{
    if (WM_End(wm_end_callback) != WM_ERRCODE_OPERATING)
    {
        wm_set_state(GUI_WM_ERROR);
        return FALSE;
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         wm_initialize_callback

  Description:  WM ready: idle, our MAC address is read.

  Original:     0x023695EC
 *---------------------------------------------------------------------------*/
void wm_initialize_callback(void *arg)
{
    WMCallback *callback = (WMCallback *)arg;

    if (callback->errcode == WM_ERRCODE_SUCCESS)
    {
        wm_set_state(GUI_WM_IDLE);
        sMacAddress[0] = ((u16 *)wm_get_status()->MacAddress)[0];
        sMacAddress[1] = ((u16 *)wm_get_status()->MacAddress)[1];
        sMacAddress[2] = ((u16 *)wm_get_status()->MacAddress)[2];
        return;
    }
    wm_set_state(GUI_WM_STOP);
}

/*---------------------------------------------------------------------------*
  Name:         wm_initialize

  Original:     0x02369638
 *---------------------------------------------------------------------------*/
BOOL wm_initialize(void)
{
    WMErrCode result;

    do
    {
        result = WM_Initialize(sWmBuf, wm_initialize_callback, sDmaNo);
    }
    while (result == WM_ERRCODE_WM_DISABLE);
    if (result != WM_ERRCODE_OPERATING)
    {
        wm_set_state(GUI_WM_STOP);
        return FALSE;
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         wm_room_member_count, wm_room_signal_level

  Description:  members of a room found by the scan; its signal (0-3, 5
                unknown).

  Original:     0x02369674, 0x02369698
 *---------------------------------------------------------------------------*/
int wm_room_member_count(const u8 *room)
{
    if (room)
    {
        u8      userInfo[8];

        MI_CpuCopy8(room + 0x70, userInfo, sizeof(userInfo));
        return userInfo[5];
    }
    return 0;
}

int wm_room_signal_level(const u8 *room)
{
    if (room)
    {
        switch (room[10])
        {
        case WM_LINK_LEVEL_0:
            return 0;
        case WM_LINK_LEVEL_1:
            return 1;
        case WM_LINK_LEVEL_2:
            return 2;
        case WM_LINK_LEVEL_3:
            return 3;
        }
    }
    return GUI_WM_LEVEL_NONE;
}

/*---------------------------------------------------------------------------*
  Name:         wm_get_link_level

  Returns:      0-3 when connected, GUI_WM_LEVEL_NO_LINK, GUI_WM_LEVEL_NONE

  Original:     0x023696CC
 *---------------------------------------------------------------------------*/
int wm_get_link_level(void)
{
    if (wm_get_state() == GUI_WM_STOP || wm_get_state() >= GUI_WM_ERROR)
    {
        return GUI_WM_LEVEL_NONE;
    }
    if (wm_get_state() == GUI_WM_PARENT || wm_get_state() == GUI_WM_CHILD)
    {
        switch (WM_GetLinkLevel())
        {
        case WM_LINK_LEVEL_0:
            return 0;
        case WM_LINK_LEVEL_1:
            return 1;
        case WM_LINK_LEVEL_2:
            return 2;
        case WM_LINK_LEVEL_3:
            return 3;
        default:
            return GUI_WM_LEVEL_NONE;
        }
    }
    return GUI_WM_LEVEL_NO_LINK;
}

/*---------------------------------------------------------------------------*
  Name:         wm_get_mac_address, wm_get_status, wm_get_state

  Original:     0x02369748, 0x02369768, 0x0236978C
 *---------------------------------------------------------------------------*/
const u16 *wm_get_mac_address(void)
{
    if (wm_get_state() == GUI_WM_STOP)
    {
        return NULL;
    }
    return sMacAddress;
}

WMStatus *wm_get_status(void)
{
    DC_InvalidateRange(((WMArm9Buf *)sWmBuf)->status, sizeof(WMStatus));
    return ((WMArm9Buf *)sWmBuf)->status;
}

int wm_get_state(void)
{
    return sState;
}

/*---------------------------------------------------------------------------*
  Name:         wm_wait_idle

  Description:  waits for the idle state, resetting WM again after 2 s or
                after an error.

  Arguments:    stopIsIdle  TRUE: GUI_WM_STOP ends the wait too
                            FALSE: GUI_WM_STOP is fatal

  Original:     0x02369798
 *---------------------------------------------------------------------------*/
void wm_wait_idle(BOOL stopIsIdle)
{
    OSTick  start = OS_GetTick();

    while (wm_get_state() != GUI_WM_IDLE && (!stopIsIdle || wm_get_state() != GUI_WM_STOP))
    {
        if (wm_get_state() == GUI_WM_FATAL)
        {
            break;
        }
        if (!stopIsIdle && wm_get_state() == GUI_WM_STOP)
        {
            wm_set_state(GUI_WM_FATAL);
            return;
        }
        if (OS_TicksToMilliSeconds(OS_GetTick() - start) > GUI_WM_IDLE_TIMEOUT
            || wm_get_state() >= GUI_WM_ERROR)
        {
            sResetting = 0;
            wm_reset_to_idle();
            wm_set_state(GUI_WM_BUSY);
            start = OS_GetTick();
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_reset_to_idle

  Original:     0x0236983C
 *---------------------------------------------------------------------------*/
void wm_reset_to_idle(void)
{
    if (wm_get_state() != GUI_WM_STOP)
    {
        wm_reset(wm_reset_callback, TRUE);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_release

  Description:  frees the WM buffer and the scan / parent data.

  Original:     0x0236985C
 *---------------------------------------------------------------------------*/
void wm_release(void)
{
    sFree(sWmBuf);
    wm_free_mp();
    wm_free_scan();
    sAlloc = NULL;
    sFree = NULL;
}

/*---------------------------------------------------------------------------*
  Name:         wm_reset_to_stop, wm_reset_to_end

  Description:  reset then WM_End (keeping the buffer / releasing it).

  Original:     0x02369890, 0x023698B8
 *---------------------------------------------------------------------------*/
void wm_reset_to_stop(void)
{
    if (wm_get_state() != GUI_WM_STOP)
    {
        sResetTarget = GUI_WM_ENDED;
        wm_reset(wm_reset_callback, TRUE);
    }
}

void wm_reset_to_end(void)
{
    if (wm_get_state() != GUI_WM_STOP)
    {
        sResetTarget = GUI_WM_STOP;
        wm_reset(wm_reset_callback, TRUE);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_handle_pending_reset

  Returns:      TRUE when a reset is running or has just been started

  Original:     0x023698E0
 *---------------------------------------------------------------------------*/
BOOL wm_handle_pending_reset(void)
{
    BOOL    handled = FALSE;

    if (sResetting)
    {
        handled = TRUE;
    }
    else
    {
        switch (sPendingReset)
        {
        case GUI_WM_PENDING_IDLE:
            wm_reset_to_idle();
            handled = TRUE;
            break;
        case GUI_WM_PENDING_END:
            wm_reset_to_end();
            handled = TRUE;
            break;
        case GUI_WM_PENDING_STOP:
            wm_reset_to_stop();
            handled = TRUE;
            break;
        }
    }
    return handled;
}

/*---------------------------------------------------------------------------*
  Name:         wm_restart

  Original:     0x02369938
 *---------------------------------------------------------------------------*/
void wm_restart(void)
{
    sResetTarget = GUI_WM_IDLE;
    (void)wm_initialize();
    wm_wait_idle(FALSE);
}

/*---------------------------------------------------------------------------*
  Name:         wm_shutdown

  Description:  stops the scan / connection and ends WM (buffer kept).

  Original:     0x02369958
 *---------------------------------------------------------------------------*/
void wm_shutdown(void)
{
    if (wm_get_state() != GUI_WM_ENDED)
    {
        wm_stop();
        wm_wait_idle(TRUE);
        if (wm_get_state() != GUI_WM_STOP)
        {
            wm_reset_to_stop();
            while (wm_get_state() != GUI_WM_ENDED)
            {
            }
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_request_reset

  Description:  back to idle: at once, or from the next callback when WM is
                busy.

  Original:     0x02369988
 *---------------------------------------------------------------------------*/
void wm_request_reset(void)
{
    sResetTarget = GUI_WM_IDLE;
    if (wm_get_state() == GUI_WM_IDLE || (wm_get_state() >= GUI_WM_ERROR && wm_get_state() != GUI_WM_FATAL))
    {
        wm_reset_to_idle();
        return;
    }
    if (wm_get_state() != GUI_WM_STOP && wm_get_state() < GUI_WM_ERROR)
    {
        sPendingReset = GUI_WM_PENDING_IDLE;
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_init

  Description:  starts the wireless layer.

  Arguments:    dmaNo   DMA channel for WM
                alloc   allocator of the WM buffer
                free    its release

  Returns:      TRUE when WM_Initialize was started

  Original:     0x023699D8
 *---------------------------------------------------------------------------*/
BOOL wm_init(u16 dmaNo, GUIWmAllocFunc alloc, GUIWmFreeFunc free)
{
    OS_InitTick();
    OS_InitAlarm();
    sResetRetries = 0;
    if (wm_get_state() == GUI_WM_STOP)
    {
        sDmaNo = dmaNo;
        sAlloc = alloc;
        sFree = free;
        sResetTarget = GUI_WM_IDLE;
        sWmBuf = alloc(WM_SYSTEM_BUF_SIZE, 32);
        if (wm_initialize())
        {
            wm_alloc_scan(4, 8);
            wm_alloc_mp();
            return TRUE;
        }
        wm_release();
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         wm_idle_callback

  Description:  WM back to idle (end of a scan or of a connection).

  Original:     0x02369A58
 *---------------------------------------------------------------------------*/
void wm_idle_callback(void *arg)
{
    WMCallback *callback = (WMCallback *)arg;

    if (!wm_handle_pending_reset())
    {
        if (callback->errcode == WM_ERRCODE_SUCCESS)
        {
            int     started = 0;

            wm_set_state(GUI_WM_IDLE);
            if (sJoinHost && wm_parents_count(&sRooms[sRoom]) > 0)
            {
                started = wm_connect_best_parent();
            }
            if (sRescan && !started)
            {
                wm_open_room(TRUE);
            }
        }
        else
        {
            wm_set_state(GUI_WM_ERROR);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_end_scan

  Original:     0x02369AC8
 *---------------------------------------------------------------------------*/
void wm_end_scan(void)
{
    if (!wm_is_error() && WM_EndScan(wm_idle_callback) != WM_ERRCODE_OPERATING)
    {
        wm_set_state(GUI_WM_ERROR);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_scan_callback

  Description:  WM_StartScan result (parent found or not), the scan alarm
                is started on the first one.

  Original:     0x02369AF0
 *---------------------------------------------------------------------------*/
void wm_scan_callback(void *arg)
{
    WMStartScanCallback *callback = (WMStartScanCallback *)arg;

    if (!wm_handle_pending_reset())
    {
        if (callback->errcode == WM_ERRCODE_SUCCESS)
        {
            if (sScanAlarmPending && sScanTimeMs > 0)
            {
                sScanAlarmPending = 0;
                OS_CancelAlarm(&sScanAlarm);
                OS_SetAlarm(&sScanAlarm, OS_MilliSecondsToTicks(sScanTimeMs), wm_scan_alarm, NULL);
            }
            switch (callback->state)
            {
            case WM_STATECODE_PARENT_FOUND:
                wm_parent_found(callback);
                break;
            case WM_STATECODE_PARENT_NOT_FOUND:
                wm_scan_next();
                break;
            }
        }
        else
        {
            wm_set_state(GUI_WM_ERROR);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_start_scan

  Original:     0x02369B84
 *---------------------------------------------------------------------------*/
void wm_start_scan(void)
{
    if (!wm_is_error())
    {
        wm_set_scan_param();
        if (WM_StartScan(wm_scan_callback, sScanParam) != WM_ERRCODE_OPERATING)
        {
            wm_set_state(GUI_WM_ERROR);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_find_room_parent

  Description:  parent of a room: its host first, else any parent found.

  Original:     0x02369BB8
 *---------------------------------------------------------------------------*/
WMParent *wm_find_room_parent(int room)
{
    WMParent *parent;
    u8      slot;

    for (slot = 0; slot < GUI_WM_PARENTS_MAX; slot++)
    {
        parent = wm_parents_get(&sRooms[room], slot);
        if (parent->used && parent->kind == GUI_WM_KIND_HOST)
        {
            return parent;
        }
    }
    for (slot = 0; slot < GUI_WM_PARENTS_MAX; slot++)
    {
        parent = wm_parents_get(&sRooms[room], slot);
        if (parent->used)
        {
            return parent;
        }
    }
    return NULL;
}

/*---------------------------------------------------------------------------*
  Name:         wm_accept_parent

  Description:  is the beacon a PictoChat room (GGID 0) of the room scanned?

  Original:     0x02369C14
 *---------------------------------------------------------------------------*/
BOOL wm_accept_parent(WMStartScanCallback *callback, const WMRoomInfo *info)
{
    const u8 *bss = (const u8 *)sBssBuf;

    /* GGID 0 (read by halfwords: the field is not word aligned in the beacon) */
    if (*(u16 *)(bss + 0x44) == 0 && *(u16 *)(bss + 0x46) == 0 && info->room == wm_get_room() && info->version == GUI_WM_ROOM_VERSION)
    {
        if (sParentFilter)
        {
            return sParentFilter(callback);
        }
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         wm_connect_best_parent

  Description:  connects to the host of the room, else to the member with
                the highest MAC address.

  Original:     0x02369C74
 *---------------------------------------------------------------------------*/
BOOL wm_connect_best_parent(void)
{
    u8      slot;
    volatile WMParent *best = NULL;

    for (slot = 0; slot < GUI_WM_PARENTS_MAX; slot++)
    {
        volatile WMParent *parent = wm_parents_get(&sRooms[sRoom], slot);

        if (parent->used)
        {
            if (GUI_WM_KIND_HOST == parent->kind)
            {
                best = parent;
                break;
            }
            else if (GUI_WM_KIND_MEMBER == parent->kind)
            {
                if (best)
                {
                    /* the member with the highest MAC address */
                    if ((u32)(parent->mac[1] << 16 | parent->mac[2]) > (u32)(best->mac[1] << 16 | best->mac[2]))
                    {
                        best = parent;
                    }
                }
                else
                {
                    best = parent;
                }
            }
        }
    }
    if (best)
    {
        wm_connect_parent((WMParent *)best, TRUE);
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         wm_join_found_host, wm_found_alarm

  Description:  stops the scan to join the room found.

  Original:     0x02369D04, 0x02369D28
 *---------------------------------------------------------------------------*/
void wm_join_found_host(void)
{
    sJoinHost = 1;
    OS_CancelAlarm(&sFoundAlarm);
    (void)wm_stop_scan();
}

void wm_found_alarm(void *arg)
{
#pragma unused(arg)
    wm_join_found_host();
}

/*---------------------------------------------------------------------------*
  Name:         wm_parent_found

  Description:  WM_STATECODE_PARENT_FOUND: the parent is kept in the list
                of the room; when joining, its host is joined at once,
                a member after 500 ms.

  Original:     0x02369D30
 *---------------------------------------------------------------------------*/
void wm_parent_found(WMStartScanCallback *callback)
{
    u8      userInfo[8];
    volatile WMRoomInfo *info = (WMRoomInfo *)userInfo;

    DC_InvalidateRange(sBssBuf, sizeof(WMBssDesc));
    if (sBssBuf->gameInfoLength)
    {
        MI_CpuCopy8((u8 *)sBssBuf + 0x50, (void *)info, sizeof(userInfo));
        DC_StoreRange((void *)info, sizeof(userInfo));
        if (wm_accept_parent(callback, (WMRoomInfo *)info))
        {
            (void)wm_parents_add(&sRooms[sRoom], GUI_WM_PARENT_TIMEOUT, (u16 *)callback->macAddress, info->kind,
                                 callback->linkLevel, sBssBuf);
            if (sJoining)
            {
                if (info->kind == GUI_WM_KIND_HOST)
                {
                    wm_join_found_host();
                }
                else if (info->kind == GUI_WM_KIND_MEMBER && !sFoundAlarmSet)
                {
                    OS_CancelAlarm(&sFoundAlarm);
                    OS_SetAlarm(&sFoundAlarm, OS_MilliSecondsToTicks(GUI_WM_JOIN_DELAY), wm_found_alarm, NULL);
                    sFoundAlarmSet = 1;
                }
            }
        }
    }
    (void)wm_scan_next();
}

/*---------------------------------------------------------------------------*
  Name:         wm_set_scan_param

  Original:     0x02369E04
 *---------------------------------------------------------------------------*/
void wm_set_scan_param(void)
{
    sScanParam->scanBuf = sBssBuf;
    sScanParam->channel = sChannel;
    sScanParam->maxChannelTime = 20;
    ((u16 *)sScanParam->bssid)[0] = 0xFFFF;
    ((u16 *)sScanParam->bssid)[1] = 0xFFFF;
    ((u16 *)sScanParam->bssid)[2] = 0xFFFF;
}

/*---------------------------------------------------------------------------*
  Name:         wm_stop_scan

  Original:     0x02369E3C
 *---------------------------------------------------------------------------*/
BOOL wm_stop_scan(void)
{
    sScanStop = GUI_WM_SCAN_END;
    OS_CancelAlarm(&sScanAlarm);
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         wm_scan_next

  Description:  after a scan result: scans again, or ends the scan.

  Original:     0x02369E5C
 *---------------------------------------------------------------------------*/
BOOL wm_scan_next(void)
{
    if (sScanStop == GUI_WM_SCAN_AGAIN)
    {
        wm_start_scan();
        return TRUE;
    }
    if (sScanStop == GUI_WM_SCAN_END)
    {
        wm_parents_cancel_timeouts(&sRooms[sRoom]);
        wm_end_scan();
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         wm_scan_alarm

  Description:  end of the scan time (unless a member is about to be joined).

  Original:     0x02369EAC
 *---------------------------------------------------------------------------*/
void wm_scan_alarm(void *arg)
{
#pragma unused(arg)
    if (!sFoundAlarmSet)
    {
        (void)wm_stop_scan();
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_start_search

  Description:  scans a room.

  Arguments:    room    room 0-3
                join    TRUE: join the room found (else: list the parents)
                rescan  TRUE: scan again when nothing could be joined
                timeMs  scan time

  Original:     0x02369EC8
 *---------------------------------------------------------------------------*/
BOOL wm_start_search(int room, BOOL join, BOOL rescan, int timeMs)
{
    wm_wait_idle(FALSE);
    if (wm_get_state() == GUI_WM_IDLE)
    {
        wm_select_room(room);
        wm_set_state(3);
        if (join)
        {
            wm_parents_clear(&sRooms[sRoom]);
        }
        else
        {
            wm_parents_restart_timeouts(&sRooms[sRoom], GUI_WM_JOIN_DELAY);
            wm_set_parent_filter(NULL);
        }
        sScanStop = GUI_WM_SCAN_AGAIN;
        sJoining = join;
        sFoundAlarmSet = 0;
        OS_CancelAlarm(&sFoundAlarm);
        sJoinHost = 0;
        sRescan = rescan;
        sScanAlarmPending = 1;
        sScanTimeMs = timeMs;
        wm_start_scan();
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         wm_get_room

  Original:     0x02369F80
 *---------------------------------------------------------------------------*/
u8 wm_get_room(void)
{
    return sRoom;
}

/*---------------------------------------------------------------------------*
  Name:         wm_select_room

  Description:  room 0-3 uses the (room+1)th allowed channel (the 4th one
                is skipped for room D).

  Original:     0x02369F8C
 *---------------------------------------------------------------------------*/
void wm_select_room(int room)
{
    if (wm_get_state() == GUI_WM_STOP || wm_get_state() == GUI_WM_IDLE)
    {
        u16     channels = WM_GetAllowedChannel();

        if (channels)
        {
            int     channel;
            int     bit = 0;

            sRoom = (u8)room;
            if (room >= 3)
            {
                room++;
            }
            do
            {
                while (TRUE)
                {
                    if (channels & (1 << bit))
                    {
                        channel = bit + 1;
                        break;
                    }
                    bit = (bit + 1) & 15;
                }
                bit = channel & 15;
            }
            while (--room >= 0);
            wm_set_channel((u16)channel);
            wm_set_parent_channel((u16)channel);
            return;
        }
        wm_set_state(GUI_WM_FATAL);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_set_channel

  Original:     0x0236A000
 *---------------------------------------------------------------------------*/
void wm_set_channel(u16 channel)
{
    if (wm_get_state() == GUI_WM_STOP || wm_get_state() == GUI_WM_IDLE)
    {
        sChannel = channel;
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_set_parent_filter

  Original:     0x0236A024
 *---------------------------------------------------------------------------*/
void wm_set_parent_filter(GUIWmParentFilter filter)
{
    OSIntrMode enabled = OS_DisableInterrupts();

    sParentFilter = filter;
    (void)OS_RestoreInterrupts(enabled);
}

/*---------------------------------------------------------------------------*
  Name:         wm_free_scan

  Original:     0x0236A040
 *---------------------------------------------------------------------------*/
void wm_free_scan(void)
{
    if (sFree)
    {
        u8      room;

        for (room = 0; room < sRoomCount; room++)
        {
            wm_parents_free(&sRooms[room]);
        }
        sFree(sRooms);
        sFree(sScanParam);
        sFree(sBssBuf);
    }
    sParentFilter = NULL;
    sJoining = 0;
    sFoundAlarmSet = 0;
    OS_CancelAlarm(&sFoundAlarm);
    sRescan = 0;
    sScanAlarmPending = 0;
    OS_CancelAlarm(&sScanAlarm);
}

/*---------------------------------------------------------------------------*
  Name:         wm_alloc_scan

  Original:     0x0236A0E4
 *---------------------------------------------------------------------------*/
void wm_alloc_scan(u8 rooms, u8 parentsPerRoom)
{
    sParentsPerRoom = parentsPerRoom;
    sRoomCount = rooms;
    sChannel = 8;
    sRoom = 0;
    if (sAlloc)
    {
        u8      room;

        sScanParam = sAlloc(sizeof(WMScanParam), 32);
        sBssBuf = sAlloc(sizeof(WMBssDesc), 32);
        sRooms = sAlloc(sRoomCount * sizeof(WMParentList), 4);
        for (room = 0; room < sRoomCount; room++)
        {
            wm_parents_init(&sRooms[room], room, sParentsPerRoom);
        }
        OS_CreateAlarm(&sFoundAlarm);
        OS_CreateAlarm(&sScanAlarm);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_rejoin_callback

  Description:  WM_Reset done after the connection failed: searches the
                room again (and, when re-forming it, gives up after 5 s).

  Original:     0x0236A190
 *---------------------------------------------------------------------------*/
void wm_rejoin_callback(void *arg)
{
    WMCallback *callback = (WMCallback *)arg;

    wm_end_reset();
    if (callback->errcode == WM_ERRCODE_SUCCESS)
    {
        wm_set_state(GUI_WM_IDLE);
        if (sReforming)
        {
            OS_CancelAlarm(&sReformAlarm);
            OS_SetAlarm(&sReformAlarm, OS_MilliSecondsToTicks(GUI_WM_REFORM_TIME), wm_reform_alarm, NULL);
        }
        (void)wm_start_search(wm_get_room(), TRUE, TRUE, GUI_WM_PARENT_TIMEOUT);
        return;
    }
    wm_set_state(GUI_WM_ERROR);
}

/*---------------------------------------------------------------------------*
  Name:         wm_reform_callback

  Description:  WM_Reset done after the host left: the former members
                search each other again, the one with the highest MAC
                address first (800 ms per rank).

  Original:     0x0236A1FC
 *---------------------------------------------------------------------------*/
void wm_reform_callback(void *arg)
{
    WMCallback *callback = (WMCallback *)arg;

    wm_end_reset();
    if (callback->errcode == WM_ERRCODE_SUCCESS)
    {
        wm_set_state(GUI_WM_IDLE);
        if (sReforming)
        {
            int     rank = wm_get_mac_rank();

            wm_set_parent_filter(wm_is_former_member);
            (void)wm_start_search(wm_get_room(), TRUE, TRUE, GUI_WM_REFORM_RANK_TIME * rank);
            OS_CancelAlarm(&sReformAlarm);
            OS_SetAlarm(&sReformAlarm, OS_MilliSecondsToTicks(GUI_WM_REFORM_TIME), wm_reform_alarm, NULL);
            return;
        }
        (void)wm_start_search(wm_get_room(), TRUE, TRUE, (int)(GUI_WM_NEXT_RANDOM() % 200) * 2 + GUI_WM_JOIN_DELAY);
        return;
    }
    wm_set_state(GUI_WM_ERROR);
}

/*---------------------------------------------------------------------------*
  Name:         wm_get_mac_rank

  Returns:      1 + number of members with a higher MAC address than ours

  Original:     0x0236A2C4
 *---------------------------------------------------------------------------*/
int wm_get_mac_rank(void)
{
    int     rank = 1;
    u32     ownKey = (u32)(sMacTable[sAid][1] << 16 | sMacTable[sAid][2]);
    int     i;

    for (i = 0; i < GUI_WM_MEMBERS; i++)
    {
        if ((u32)(sMacTable[i][1] << 16 | sMacTable[i][2]) > ownKey)
        {
            rank++;
        }
    }
    return rank;
}

/*---------------------------------------------------------------------------*
  Name:         wm_end_mp_callback

  Description:  WM_EndMP done while leaving: the host ends the parent, a
                member disconnects.

  Original:     0x0236A310
 *---------------------------------------------------------------------------*/
void wm_end_mp_callback(void *arg)
{
    WMCallback *callback = (WMCallback *)arg;

    if (!wm_handle_pending_reset())
    {
        if (callback->errcode == WM_ERRCODE_SUCCESS)
        {
            if (sLeaving)
            {
                if (sAid == 0)
                {
                    wm_end_parent();
                    return;
                }
                if (sAid != 0)
                {
                    wm_disconnect(0);
                    return;
                }
            }
        }
        else
        {
            wm_set_state(GUI_WM_ERROR);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_end_mp

  Original:     0x0236A364
 *---------------------------------------------------------------------------*/
void wm_end_mp(void)
{
    if (!wm_is_error() && WM_EndMP(wm_end_mp_callback) != WM_ERRCODE_OPERATING)
    {
        wm_set_state(GUI_WM_ERROR);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_mp_callback

  Description:  WM_StartMPEx: MP started (a member says hello, the host
                registers itself), MP sequences.

  Original:     0x0236A38C
 *---------------------------------------------------------------------------*/
void wm_mp_callback(void *arg)
{
    WMStartMPCallback *callback = (WMStartMPCallback *)arg;

    if (!wm_handle_pending_reset())
    {
        if (callback->errcode == WM_ERRCODE_SUCCESS)
        {
            switch (callback->state)
            {
            case WM_STATECODE_MP_START:
                sMpPending = 0;
                sMpStarted = 1;
                if (sAid == 0)
                {
                    /* host: first entry of the MAC table */
                    wm_set_member_mac(0, (GUIWmMac *)wm_get_status()->MacAddress);
                    if (wm_get_state() == GUI_WM_CONNECTED)
                    {
                        wm_set_state(GUI_WM_MP_PARENT);
                    }
                }
                else
                {
                    if (wm_get_state() == GUI_WM_CONNECTED)
                    {
                        wm_set_state(GUI_WM_MP_CHILD);
                    }
                    wm_send_hello();
                }
                break;
            case WM_STATECODE_MPEND_IND:
                (void)wm_check_leaving();
                if (mp_send_idle())
                {
                    wm_send_close();
                }
                break;
            case WM_STATECODE_MP_IND:
                (void)wm_check_leaving();
                break;
            case WM_STATECODE_MPACK_IND:
                break;
            }
        }
        else if (callback->errcode != WM_ERRCODE_TIMEOUT && callback->errcode != WM_ERRCODE_INVALID_POLLBITMAP
                 && callback->errcode != WM_ERRCODE_SEND_FAILED)
        {
            wm_set_state(GUI_WM_ERROR);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_start_mp

  Original:     0x0236A450
 *---------------------------------------------------------------------------*/
void wm_start_mp(void)
{
    if (!wm_is_error())
    {
        xfer_reset();
        mp_send_reset();
        sPortSending = 0;
        sPortPending = 0;
        if (WM_StartMPEx(wm_mp_callback, sRecvBuf, sRecvBufSize, sSendBuf, sSendBufSize, 4, 4, TRUE, TRUE, TRUE,
                         FALSE) != WM_ERRCODE_OPERATING)
        {
            wm_set_state(GUI_WM_ERROR);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_game_info_callback

  Description:  beacon updated: MP is started when it was waiting for it.

  Original:     0x0236A4C4
 *---------------------------------------------------------------------------*/
void wm_game_info_callback(void *arg)
{
    WMCallback *callback = (WMCallback *)arg;

    if (!wm_handle_pending_reset())
    {
        if (callback->errcode == WM_ERRCODE_SUCCESS)
        {
            if (sMpPending)
            {
                wm_start_mp();
                return;
            }
        }
        else if (sMpPending)
        {
            wm_set_state(GUI_WM_ERROR);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_set_game_info

  Description:  updates the beacon (room info).

  Original:     0x0236A500
 *---------------------------------------------------------------------------*/
void wm_set_game_info(void)
{
    if (!wm_is_error()
        && WM_SetGameInfo(wm_game_info_callback, (u16 *)sGameInfo, sGameInfoSize, 0, 0, sTgid, 1) != WM_ERRCODE_OPERATING)
    {
        wm_set_state(GUI_WM_ERROR);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_disconnect_callback, wm_disconnect

  Original:     0x0236A548, 0x0236A588
 *---------------------------------------------------------------------------*/
void wm_disconnect_callback(void *arg)
{
    WMCallback *callback = (WMCallback *)arg;

    if (!wm_handle_pending_reset())
    {
        if (callback->errcode == WM_ERRCODE_SUCCESS)
        {
            wm_set_state(GUI_WM_IDLE);
            sLeaving = 0;
            sEndingMp = 0;
            wm_reset_mp();
            return;
        }
        wm_set_state(GUI_WM_ERROR);
    }
}

void wm_disconnect(u16 aid)
{
    if (!wm_is_error() && WM_Disconnect(wm_disconnect_callback, aid) != WM_ERRCODE_OPERATING)
    {
        wm_set_state(GUI_WM_ERROR);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_connect_callback

  Description:  WM_StartConnect results.

  Original:     0x0236A5B0
 *---------------------------------------------------------------------------*/
void wm_connect_callback(void *arg)
{
    WMStartConnectCallback *callback = (WMStartConnectCallback *)arg;

    if (!wm_handle_pending_reset())
    {
        u16     errcode = callback->errcode;

        if (errcode == WM_ERRCODE_SUCCESS && callback->state == WM_STATECODE_DISCONNECTED && sLeaving)
        {
            wm_request_reset();
            return;
        }
        if (errcode == WM_ERRCODE_SUCCESS)
        {
            switch (callback->state)
            {
            case WM_STATECODE_CONNECT_START:
                wm_connect_started(callback);
                break;
            case WM_STATECODE_CONNECTED:
                wm_child_connected(callback);
                break;
            case WM_STATECODE_BEACON_LOST:
                wm_connect_beacon_lost(callback);
                break;
            case WM_STATECODE_DISCONNECTED:
                wm_child_disconnected(callback);
                break;
            default:
                wm_set_state(GUI_WM_ERROR);
                break;
            }
        }
        else if (errcode == WM_ERRCODE_FAILED)
        {
            if (sReconnect)
            {
                wm_reset(wm_rejoin_callback, FALSE);
            }
            else
            {
                wm_set_state(GUI_WM_IDLE);
            }
        }
        else if (errcode == WM_ERRCODE_OVER_MAX_ENTRY)
        {
            wm_set_state(GUI_WM_ROOM_FULL);
        }
        else
        {
            wm_set_state(GUI_WM_ERROR);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_start_connect

  Original:     0x0236A690
 *---------------------------------------------------------------------------*/
void wm_start_connect(const WMBssDesc *bss)
{
    if (!wm_is_error() && WM_StartConnect(wm_connect_callback, bss, NULL) != WM_ERRCODE_OPERATING)
    {
        wm_set_state(GUI_WM_ERROR);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_leave_callback

  Description:  room left (WM_EndParent or WM_Reset done): back to idle,
                searching the room again when asked.

  Original:     0x0236A6BC
 *---------------------------------------------------------------------------*/
void wm_leave_callback(void *arg)
{
    WMCallback *callback = (WMCallback *)arg;

    if (callback->apiid == WM_APIID_RESET)
    {
        wm_end_reset();
    }
    if (!wm_handle_pending_reset())
    {
        if (callback->errcode == WM_ERRCODE_SUCCESS)
        {
            wm_set_state(GUI_WM_IDLE);
            sAid = GUI_WM_NO_AID;
            sLeaving = 0;
            sEndingMp = 0;
            if (sAutoRestart)
            {
                (void)wm_start_search(wm_get_room(), TRUE, TRUE, (int)(GUI_WM_NEXT_RANDOM() % 200) * 2 + GUI_WM_JOIN_DELAY);
                return;
            }
            wm_reset_mp();
            return;
        }
        wm_set_state(GUI_WM_ERROR);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_end_parent

  Original:     0x0236A768
 *---------------------------------------------------------------------------*/
void wm_end_parent(void)
{
    if (WM_EndParent(wm_leave_callback) != WM_ERRCODE_OPERATING)
    {
        wm_set_state(GUI_WM_ERROR);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_parent_callback

  Description:  WM_StartParent results (we host the room).

  Original:     0x0236A788
 *---------------------------------------------------------------------------*/
void wm_parent_callback(void *arg)
{
    WMStartParentCallback *callback = (WMStartParentCallback *)arg;

    if (wm_handle_pending_reset())
    {
        wm_cancel_alone_alarm();
        return;
    }
    if (callback->errcode == WM_ERRCODE_SUCCESS && callback->state == WM_STATECODE_DISCONNECTED && sLeaving)
    {
        return;
    }
    if (callback->errcode == WM_ERRCODE_SUCCESS)
    {
        switch (callback->state)
        {
        case WM_STATECODE_PARENT_START:
            wm_parent_started(callback);
            return;
        case WM_STATECODE_BEACON_SENT:
            wm_beacon_sent(callback);
            return;
        case WM_STATECODE_CHILD_CONNECTED:
            wm_member_joined(callback);
            return;
        case WM_STATECODE_DISCONNECTED:
            wm_member_left(callback);
            return;
        }
    }
    else
    {
        wm_set_state(GUI_WM_ERROR);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_start_parent, wm_parent_param_callback, wm_set_parent_param

  Original:     0x0236A820, 0x0236A850, 0x0236A870
 *---------------------------------------------------------------------------*/
void wm_start_parent(void)
{
    if (!wm_is_error())
    {
        sAloneTimeoutMs = 0;
        if (WM_StartParent(wm_parent_callback) != WM_ERRCODE_OPERATING)
        {
            wm_set_state(GUI_WM_ERROR);
        }
    }
}

void wm_parent_param_callback(void *arg)
{
    WMCallback *callback = (WMCallback *)arg;

    if (callback->errcode == WM_ERRCODE_SUCCESS)
    {
        wm_start_parent();
        return;
    }
    wm_set_state(GUI_WM_ERROR);
}

void wm_set_parent_param(void)
{
    if (!wm_is_error() && WM_SetParentParameter(wm_parent_param_callback, sParentParam) != WM_ERRCODE_OPERATING)
    {
        wm_set_state(GUI_WM_ERROR);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_check_leaving

  Returns:      TRUE while leaving (WM_EndMP is started once)

  Original:     0x0236A8A0
 *---------------------------------------------------------------------------*/
BOOL wm_check_leaving(void)
{
    if (sEndingMp)
    {
        return TRUE;
    }
    if (sLeaving)
    {
        sEndingMp = 1;
        wm_end_mp();
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         wm_recv_mac_table

  Description:  member side: MAC table of the room sent by the host.

  Original:     0x0236A8DC
 *---------------------------------------------------------------------------*/
void wm_recv_mac_table(const void *data)
{
    GUIWmPacketHeader header;

    MI_CpuCopy8(data, &header, sizeof(header));
    MI_CpuCopy8((const u8 *)data + sizeof(header), (void *)sMacTable, sizeof(sMacTable));
    wm_dump_mac_table();
    if (wm_get_state() == GUI_WM_CONNECTED || wm_get_state() == GUI_WM_MP_CHILD)
    {
        wm_set_state(GUI_WM_CHILD);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_child_port_recv

  Original:     0x0236A91C
 *---------------------------------------------------------------------------*/
void wm_child_port_recv(WMPortRecvCallback *callback)
{
    if (callback->length)
    {
        GUIWmPacketHeader header;

        MI_CpuCopy8(callback->data, &header, 4);
        switch (header.type)
        {
        case GUI_WM_PACKET_TABLE:
            wm_recv_mac_table(callback->data);
            break;
        case GUI_WM_PACKET_CLOSE:
        case GUI_WM_PACKET_HELLO:
            break;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_child_disconnected

  Description:  disconnected from the host: when we were in the room, the
                room is formed again with the former members.

  Original:     0x0236A958
 *---------------------------------------------------------------------------*/
void wm_child_disconnected(WMStartConnectCallback *callback)
{
#pragma unused(callback)
    xfer_reset();
    wm_set_member_mac(0, NULL);
    if (!sLeaving)
    {
        if (wm_get_state() == GUI_WM_CHILD)
        {
            sReforming = 1;
        }
        wm_reset(wm_reform_callback, FALSE);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_connect_beacon_lost, wm_child_connected, wm_connect_started

  Original:     0x0236A998, 0x0236A99C, 0x0236A9BC
 *---------------------------------------------------------------------------*/
void wm_connect_beacon_lost(WMStartConnectCallback *callback)
{
#pragma unused(callback)
}

void wm_child_connected(WMStartConnectCallback *callback)
{
    wm_set_state(GUI_WM_CONNECTED);
    sAid = callback->aid;
    wm_start_mp();
}

void wm_connect_started(WMStartConnectCallback *callback)
{
#pragma unused(callback)
}

/*---------------------------------------------------------------------------*
  Name:         wm_recv_hello

  Description:  host side: a member said hello, the MAC table is sent.

  Original:     0x0236A9C0
 *---------------------------------------------------------------------------*/
void wm_recv_hello(const void *data)
{
    GUIWmPacketHeader header;

    MI_CpuCopy8(data, &header, sizeof(header));
    wm_send_mac_table();
    if (wm_get_state() == GUI_WM_MP_PARENT)
    {
        wm_set_state(GUI_WM_PARENT);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_parent_port_recv

  Original:     0x0236A9E4
 *---------------------------------------------------------------------------*/
void wm_parent_port_recv(WMPortRecvCallback *callback)
{
    if (callback->length)
    {
        GUIWmPacketHeader header;

        MI_CpuCopy8(callback->data, &header, 4);
        switch (header.type)
        {
        case GUI_WM_PACKET_TABLE:
        case GUI_WM_PACKET_CLOSE:
            break;
        case GUI_WM_PACKET_HELLO:
            wm_recv_hello(callback->data);
            break;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_member_left

  Description:  host side: a member left; alone, the host leaves the room.

  Original:     0x0236AA18
 *---------------------------------------------------------------------------*/
void wm_member_left(WMStartParentCallback *callback)
{
    wm_set_member_mac(callback->aid, NULL);
    wm_send_mac_table();
    sPlayerCount--;
    sMembersChanged = 1;
    if (sPlayerCount <= 1)
    {
        wm_set_state(GUI_WM_BUSY);
        if (!sLeaving)
        {
            xfer_reset();
            wm_reset(wm_reform_callback, FALSE);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_member_joined

  Description:  host side: a member joined (the first one starts MP).

  Original:     0x0236AA6C
 *---------------------------------------------------------------------------*/
void wm_member_joined(WMStartParentCallback *callback)
{
    sPlayerCount++;
    sMembersChanged = 1;
    if (wm_get_state() == GUI_WM_HOSTING)
    {
        wm_cancel_alone_alarm();
        wm_set_state(GUI_WM_CONNECTED);
        sAid = 0;
        sAutoRestart = 0;
        mp_send_reset();
        wm_clear_mac_table();
        sMpPending = 1;
        wm_set_room_info(GUI_WM_KIND_HOST, (u8)sPlayerCount);
        wm_set_game_info();
    }
    wm_set_member_mac(callback->aid, (GUIWmMac *)callback->macAddress);
}

/*---------------------------------------------------------------------------*
  Name:         wm_beacon_sent

  Description:  host side: alone for too long, the room is left; the beacon
                follows the number of members.

  Original:     0x0236AAE4
 *---------------------------------------------------------------------------*/
void wm_beacon_sent(WMStartParentCallback *callback)
{
#pragma unused(callback)
    if (sAloneTimeoutMs)
    {
        wm_cancel_alone_alarm();
        if (wm_get_state() == GUI_WM_HOSTING
            && OS_TicksToMilliSeconds(OS_GetTick() - sParentStartTick) > sAloneTimeoutMs)
        {
            wm_set_state(GUI_WM_BUSY);
            wm_reset(wm_leave_callback, FALSE);
        }
        if (sMembersChanged)
        {
            wm_set_room_info(GUI_WM_KIND_KEEP, (u8)sPlayerCount);
            wm_set_game_info();
            sMembersChanged = 0;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_parent_started

  Description:  host side: alone, the room is left after 1.2-2.2 s.

  Original:     0x0236AB78
 *---------------------------------------------------------------------------*/
void wm_parent_started(WMStartParentCallback *callback)
{
#pragma unused(callback)
    sParentStartTick = OS_GetTick();
    sAloneTimeoutMs = (int)(GUI_WM_NEXT_RANDOM() % 200) * 5 + GUI_WM_ALONE_TIME;
    sMpPending = 0;
    sMpStarted = 0;
    if (!sAloneAlarmSet)
    {
        sAloneAlarmSet = 1;
        OS_SetAlarm(&sAloneAlarm, OS_MilliSecondsToTicks(GUI_WM_ALONE_ALARM), wm_alone_alarm, NULL);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_cancel_alone_alarm, wm_alone_alarm

  Original:     0x0236AC00, 0x0236AC28
 *---------------------------------------------------------------------------*/
void wm_cancel_alone_alarm(void)
{
    if (sAloneAlarmSet)
    {
        OS_CancelAlarm(&sAloneAlarm);
        sAloneAlarmSet = 0;
    }
}

void wm_alone_alarm(void *arg)
{
#pragma unused(arg)
    if (sAloneTimeoutMs && wm_get_state() == GUI_WM_HOSTING)
    {
        wm_set_state(GUI_WM_BUSY);
        wm_reset(wm_leave_callback, FALSE);
    }
    wm_cancel_alone_alarm();
}

/*---------------------------------------------------------------------------*
  Name:         wm_port_callback

  Description:  data of the PictoChat port (MAC table, hello).

  Original:     0x0236AC5C
 *---------------------------------------------------------------------------*/
void wm_port_callback(void *arg)
{
    WMPortRecvCallback *callback = (WMPortRecvCallback *)arg;
    int     state;

    if (wm_handle_pending_reset() || wm_check_leaving())
    {
        return;
    }
    state = wm_get_state();
    if (state != GUI_WM_PARENT && state != GUI_WM_CHILD && state != GUI_WM_MP_PARENT && state != GUI_WM_MP_CHILD)
    {
        return;
    }
    if (callback->state == WM_STATECODE_PORT_RECV)
    {
        if (sAid != 0 && sAid < GUI_WM_MEMBERS)
        {
            wm_child_port_recv(callback);
            return;
        }
        wm_parent_port_recv(callback);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_clear_mac_table, wm_dump_mac_table

  Original:     0x0236ACB4, 0x0236ACF8
 *---------------------------------------------------------------------------*/
void wm_clear_mac_table(void)
{
    if (sReforming)
    {
        MI_CpuClear16((void *)sMembers, sizeof(sMembers));
        return;
    }
    MI_CpuClear16((void *)sMacTable, sizeof(sMacTable));
}

void wm_dump_mac_table(void)
{
    int     i;

    for (i = 0; i < GUI_WM_MEMBERS; i++)
    {
        GUI_WM_PRINTF(sMacTable[i][0]);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_reform_alarm

  Description:  the room could not be formed again in 5 s.

  Original:     0x0236AD0C
 *---------------------------------------------------------------------------*/
void wm_reform_alarm(void *arg)
{
#pragma unused(arg)
    sReforming = 0;
    wm_set_parent_filter(NULL);
    if (sAid == 0 && wm_get_state() == GUI_WM_PARENT)
    {
        MI_CpuCopy8((void *)sMembers, (void *)sMacTable, sizeof(sMacTable));
        wm_send_mac_table();
        wm_dump_mac_table();
        return;
    }
    if (wm_get_state() != GUI_WM_CHILD)
    {
        sAid = GUI_WM_NO_AID;
        wm_clear_mac_table();
        wm_set_member_mac(0, (GUIWmMac *)wm_get_status()->MacAddress);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_is_former_member

  Description:  parent filter while the room is formed again.

  Original:     0x0236AD7C
 *---------------------------------------------------------------------------*/
BOOL wm_is_former_member(WMStartScanCallback *callback)
{
    int     i;

    for (i = 0; i < GUI_WM_MEMBERS; i++)
    {
        if (*(u16 *)&callback->macAddress[0] == sMacTable[i][0] && *(u16 *)&callback->macAddress[2] == sMacTable[i][1]
            && *(u16 *)&callback->macAddress[4] == sMacTable[i][2])
        {
            return TRUE;
        }
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         wm_send_close, wm_table_sent, wm_send_mac_table, wm_send_hello

  Description:  packets of the PictoChat port (header + MAC table).

  Original:     0x0236ADB4, 0x0236AE1C, 0x0236AE40, 0x0236AED4
 *---------------------------------------------------------------------------*/
void wm_send_close(void)
{
    GUIWmPacketHeader header;

    header.type = GUI_WM_PACKET_CLOSE;
    header.size = GUI_WM_PACKET_SIZE;
    header.random = GUI_WM_NEXT_RANDOM();
    MI_CpuCopy8(&header, sPortBuf, sizeof(header));
    MI_CpuCopy8((void *)sMacTable, sPortBuf + sizeof(header), sizeof(sMacTable));
    (void)mp_send(GUI_WM_PORT, sPortBuf, GUI_WM_PACKET_SIZE, 0xFFFF, NULL);
}

void wm_table_sent(void *arg)
{
#pragma unused(arg)
    sPortSending = 0;
    if (sPortPending)
    {
        wm_send_mac_table();
    }
}

void wm_send_mac_table(void)
{
    if (!sPortSending)
    {
        GUIWmPacketHeader header;

        sPortSending = 1;
        sPortPending = 0;
        header.type = GUI_WM_PACKET_TABLE;
        header.size = GUI_WM_PACKET_SIZE;
        header.random = GUI_WM_NEXT_RANDOM();
        MI_CpuCopy8(&header, sPortBuf, sizeof(header));
        MI_CpuCopy8((void *)sMacTable, sPortBuf + sizeof(header), sizeof(sMacTable));
        (void)mp_send(GUI_WM_PORT, sPortBuf, GUI_WM_PACKET_SIZE, 0xFFFF, wm_table_sent);
        return;
    }
    sPortPending = 1;
}

void wm_send_hello(void)
{
    GUIWmPacketHeader header;

    header.type = GUI_WM_PACKET_HELLO;
    header.size = GUI_WM_PACKET_SIZE;
    header.random = GUI_WM_NEXT_RANDOM();
    MI_CpuCopy8(&header, sPortBuf, sizeof(header));
    MI_CpuCopy8((void *)sMacTable, sPortBuf + sizeof(header), sizeof(sMacTable));
    (void)mp_send(GUI_WM_PORT, sPortBuf, GUI_WM_PACKET_SIZE, 1, NULL);
}

/*---------------------------------------------------------------------------*
  Name:         wm_set_member_mac

  Description:  records the MAC address of a member (NULL: it left).
                While the room is formed again, the new AIDs are kept apart
                and the former table is completed; the host goes first.

  Original:     0x0236AF38
 *---------------------------------------------------------------------------*/
void wm_set_member_mac(int aid, const GUIWmMac *mac)
{
    volatile GUIWmMac entry;
    int     i;

    if (mac)
    {
        entry.v[0] = mac->v[0];
        entry.v[1] = mac->v[1];
        entry.v[2] = mac->v[2];
    }
    else
    {
        entry.v[0] = 0;
        entry.v[1] = 0;
        entry.v[2] = 0;
    }
    if (sReforming)
    {
        if (mac)
        {
            GUI_WM_MAC(sMembers, aid) = entry;
            for (i = 0; i < GUI_WM_MEMBERS; i++)
            {
                if (GUI_WM_MAC_EQUAL(&entry, sMacTable[i]))
                {
                    if (aid == 0)
                    {
                        /* the host goes first */
                        GUIWmMac swap = GUI_WM_MAC(sMacTable, i);

                        GUI_WM_MAC(sMacTable, i) = GUI_WM_MAC(sMacTable, 0);
                        GUI_WM_MAC(sMacTable, 0) = swap;
                    }
                    return;
                }
            }
            for (i = 0; i < GUI_WM_MEMBERS; i++)
            {
                if (sMacTable[i][0] == 0 && sMacTable[i][1] == 0 && sMacTable[i][2] == 0)
                {
                    GUI_WM_MAC(sMacTable, i) = entry;
                    return;
                }
            }
        }
        else
        {
            /* the member MAC is written as an array element in the loop: CW hoists its
               address out of the loop (multiply first, then the literal) */
            for (i = 0; i < GUI_WM_MEMBERS; i++)
            {
                if (sMacTable[i][0] == GUI_WM_MAC(sMembers, aid).v[0]
                    && sMacTable[i][1] == GUI_WM_MAC(sMembers, aid).v[1]
                    && sMacTable[i][2] == GUI_WM_MAC(sMembers, aid).v[2])
                {
                    GUI_WM_MAC(sMacTable, i) = entry;
                    break;
                }
            }
            GUI_WM_MAC(sMembers, aid) = entry;
        }
    }
    else
    {
        GUI_WM_MAC(sMacTable, aid) = entry;
        wm_dump_mac_table();
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_connect_parent

  Description:  connects to a parent found by the scan.

  Original:     0x0236B0A8
 *---------------------------------------------------------------------------*/
void wm_connect_parent(WMParent *parent, BOOL reconnect)
{
    if (wm_get_state() == GUI_WM_IDLE)
    {
        wm_set_state(GUI_WM_CONNECTING);
        sReconnect = reconnect;
        wm_start_connect(&parent->bss);
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_open_room

  Description:  nobody found: we host the room.

  Original:     0x0236B0D8
 *---------------------------------------------------------------------------*/
void wm_open_room(BOOL autoRestart)
{
    if (wm_get_state() == GUI_WM_IDLE)
    {
        wm_cancel_alone_alarm();
        wm_set_state(GUI_WM_HOSTING);
        sAutoRestart = autoRestart;
        wm_init_parent_param();
        wm_set_parent_param();
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_init_parent_param

  Original:     0x0236B104
 *---------------------------------------------------------------------------*/
void wm_init_parent_param(void)
{
    sPlayerCount = 1;
    wm_set_room_info(GUI_WM_KIND_MEMBER, (u8)sPlayerCount);
    sGameInfoSize = sizeof(WMRoomInfo);
    MI_CpuClearFast(sParentParam, sizeof(WMParentParam));
    sParentParam->ggid[0] = 0;
    sParentParam->ggid[1] = 0;
    sParentParam->entryFlag = 1;
    sParentParam->maxEntry = 15;
    sParentParam->beaconPeriod = (u16)(wm_random() % 10 + 100);
    sParentParam->parentMaxSize = 192;
    sParentParam->childMaxSize = 192;
    sTgid++;
    sParentParam->tgid = sTgid;
    sParentParam->channel = sParentChannel;
    sParentParam->userGameInfo = (u16 *)sGameInfo;
    sParentParam->userGameInfoLength = sGameInfoSize;
}

/*---------------------------------------------------------------------------*
  Name:         wm_set_room_info

  Description:  room info of the beacon (GUI_WM_KIND_KEEP keeps the kind).

  Original:     0x0236B1AC
 *---------------------------------------------------------------------------*/
void wm_set_room_info(u16 kind, u8 players)
{
    WMRoomInfo info;

    if (kind == GUI_WM_KIND_KEEP)
    {
        MI_CpuCopy8(sGameInfo, &info, sizeof(info));
    }
    else
    {
        info.kind = kind;
    }
    info.id = (u16)(sRandom = sRandom * GUI_WM_RANDOM_MUL + GUI_WM_RANDOM_ADD);
    info.room = wm_get_room();
    info.players = players;
    info.version = GUI_WM_ROOM_VERSION;
    MI_CpuCopy8(&info, sGameInfo, sizeof(info));
}

/*---------------------------------------------------------------------------*
  Name:         wm_set_parent_channel, wm_get_mac_table, wm_get_aid, wm_random

  Original:     0x0236B214, 0x0236B238, 0x0236B240, 0x0236B24C
 *---------------------------------------------------------------------------*/
void wm_set_parent_channel(u16 channel)
{
    if (wm_get_state() == GUI_WM_STOP || wm_get_state() == GUI_WM_IDLE)
    {
        sParentChannel = channel;
    }
}

GUIWmMac *wm_get_mac_table(void)
{
    return (GUIWmMac *)sMacTable;
}

u16 wm_get_aid(void)
{
    return sAid;
}

u32 wm_random(void)
{
    return sRandom = sRandom * GUI_WM_RANDOM_MUL + GUI_WM_RANDOM_ADD;
}

/*---------------------------------------------------------------------------*
  Name:         wm_leave_room

  Description:  the host leaves its room.

  Original:     0x0236B268
 *---------------------------------------------------------------------------*/
void wm_leave_room(void)
{
    if (wm_get_state() == GUI_WM_PARENT)
    {
        OSIntrMode enabled = OS_DisableInterrupts();

        sReforming = 0;
        OS_CancelAlarm(&sReformAlarm);
        wm_set_parent_filter(NULL);
        sLeaving = 1;
        sAutoRestart = 0;
        (void)OS_RestoreInterrupts(enabled);
        sEndingMp = 1;
        wm_end_mp();
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_stop

  Description:  leaves the room / stops the scan and waits for idle.

  Original:     0x0236B2C0
 *---------------------------------------------------------------------------*/
void wm_stop(void)
{
    OSIntrMode enabled = OS_DisableInterrupts();

    sReforming = 0;
    OS_CancelAlarm(&sReformAlarm);
    wm_set_parent_filter(NULL);
    if (wm_get_state() == GUI_WM_PARENT)
    {
        sLeaving = 1;
        sAutoRestart = 0;
    }
    else if (wm_get_state() != GUI_WM_STOP && wm_get_state() != GUI_WM_IDLE)
    {
        wm_request_reset();
    }
    (void)OS_RestoreInterrupts(enabled);
    wm_wait_idle(FALSE);
}

/*---------------------------------------------------------------------------*
  Name:         wm_enter_room

  Description:  enters a room: connects to the parent given, else searches
                the room (after a random delay).

  Original:     0x0236B328
 *---------------------------------------------------------------------------*/
BOOL wm_enter_room(int room, WMParent *parent)
{
    sReforming = 0;
    OS_CancelAlarm(&sReformAlarm);
    wm_set_parent_filter(NULL);
    sAloneAlarmSet = 0;
    OS_CancelAlarm(&sAloneAlarm);
    sLeaving = 0;
    sEndingMp = 0;
    wm_wait_idle(FALSE);
    if (wm_get_state() == GUI_WM_IDLE)
    {
        sRandom = OS_GetTick();
        (void)WM_SetPortCallback(GUI_WM_PORT, wm_port_callback, NULL);
        wm_select_room(room);
        xfer_reset();
        mp_send_reset();
        sPortSending = 0;
        sPortPending = 0;
        wm_clear_mac_table();
        if (parent == NULL)
        {
            return wm_start_search(room, TRUE, TRUE, (int)(GUI_WM_NEXT_RANDOM() % 200) * 2 + GUI_WM_JOIN_DELAY);
        }
        wm_connect_parent(parent, FALSE);
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         wm_free_mp, wm_alloc_mp

  Original:     0x0236B414, 0x0236B484
 *---------------------------------------------------------------------------*/
void wm_free_mp(void)
{
    if (sFree)
    {
        mp_send_free();
        xfer_free();
        sFree(sPortBuf);
        sFree(sSendBuf);
        sFree(sRecvBuf);
        sFree(sGameInfo);
        sFree(sParentParam);
    }
    (void)WM_SetPortCallback(GUI_WM_PORT, NULL, NULL);
}

void wm_alloc_mp(void)
{
    if (sAlloc)
    {
        sParentParam = sAlloc(sizeof(WMParentParam), 32);
        sGameInfo = sAlloc(GUI_WM_GAME_INFO_SIZE, 32);
        sRecvBufSize = GUI_WM_RECV_BUF_SIZE;
        sRecvBuf = sAlloc(sRecvBufSize, 32);
        sSendBufSize = GUI_WM_SEND_BUF_SIZE;
        sSendBuf = sAlloc(sSendBufSize, 32);
        sPortBuf = sAlloc(GUI_WM_PORT_BUF_SIZE, 32);
        xfer_alloc(0x4000);
        mp_send_init();
    }
    OS_CreateAlarm(&sReformAlarm);
    sAloneAlarmSet = 0;
    OS_CreateAlarm(&sAloneAlarm);
    sRandom = OS_GetTick();
    wm_reset_mp();
}

/*---------------------------------------------------------------------------*
  Name:         wm_reset_mp

  Original:     0x0236B544
 *---------------------------------------------------------------------------*/
void wm_reset_mp(void)
{
    GUIWmMac zero;
    GUIWmMac empty;
    int     i;

    sAid = GUI_WM_NO_AID;
    sMembersChanged = 0;
    sLeaving = 0;
    sEndingMp = 0;
    sAutoRestart = 0;
    sReconnect = 0;
    sReforming = 0;
    sMpPending = 0;
    sMpStarted = 0;
    sPortSending = 0;
    sPortPending = 0;
    sParentChannel = 8;
    sParentStartTick = 0;
    sAloneTimeoutMs = 0;
    MI_CpuFill8(&zero, 0, sizeof(zero));
    i = 0;
    empty = zero;
    for (; i < GUI_WM_MEMBERS; i++)
    {
        GUI_WM_MAC(sMacTable, i) = empty;
        GUI_WM_MAC(sMembers, i) = empty;
    }
    xfer_reset();
    mp_send_reset();
}

/*---------------------------------------------------------------------------*
  Name:         wm_parents_restart_timeouts

  Description:  restarts the timeout of every parent of the list.

  Original:     0x0236B61C
 *---------------------------------------------------------------------------*/
void wm_parents_restart_timeouts(WMParentList *list, int timeMs)
{
    int     i;

    for (i = 0; i < list->size; i++)
    {
        if (list->parents[i].used == 1)
        {
            OS_CancelAlarm(&list->alarms[i]);
            OS_SetAlarm(&list->alarms[i], OS_MilliSecondsToTicks(timeMs), wm_parent_timeout, &list->parents[i]);
            OS_SetAlarmTag(&list->alarms[i], (u32)(list->index + GUI_WM_PARENT_ALARM_TAG));
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_parents_clear, wm_parents_cancel_timeouts, wm_parents_get,
                wm_parents_count

  Original:     0x0236B68C, 0x0236B6C0, 0x0236B6CC, 0x0236B6E0
 *---------------------------------------------------------------------------*/
void wm_parents_clear(WMParentList *list)
{
    wm_parents_cancel_timeouts(list);
    list->count = 0;
    MI_CpuClearFast(list->parents, list->size * sizeof(WMParent));
    DC_StoreRange(list->parents, list->size * sizeof(WMParent));
}

void wm_parents_cancel_timeouts(WMParentList *list)
{
    OS_CancelAlarms((u32)(list->index + GUI_WM_PARENT_ALARM_TAG));
}

WMParent *wm_parents_get(WMParentList *list, u32 slot)
{
    if (slot > list->size)
    {
        return NULL;
    }
    return &list->parents[slot];
}

int wm_parents_count(WMParentList *list)
{
    return list->count;
}

/*---------------------------------------------------------------------------*
  Name:         wm_parent_timeout

  Description:  no beacon of the parent for a while: it is dropped.

  Original:     0x0236B6E4
 *---------------------------------------------------------------------------*/
void wm_parent_timeout(void *arg)
{
    WMParent *parent = (WMParent *)arg;
    WMParentList *list = parent->list;

    if (parent->used == 1)
    {
        list->count--;
        parent->used = 0;
        if (list->callback)
        {
            list->callback(parent);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         wm_parents_add

  Description:  beacon of a parent: updates it (link level averaged over the
                last 6 beacons) or adds it, and restarts its timeout.

  Returns:      FALSE when the list is full

  Original:     0x0236B708
 *---------------------------------------------------------------------------*/
BOOL wm_parents_add(WMParentList *list, int timeMs, const u16 *mac, u16 kind, u16 linkLevel,
                    const WMBssDesc *bss)
{
    u8      level = (u8)(linkLevel > 255 ? 255 : linkLevel);
    int     i;

    if (list->count != 0)
    {
        for (i = 0; i < list->size; i++)
        {
            if (list->parents[i].used == 1 && mac[0] == list->parents[i].mac[0]
                && mac[1] == list->parents[i].mac[1] && mac[2] == list->parents[i].mac[2])
            {
                OSIntrMode enabled;
                int     sum;
                int     k;
                u8      index;

                /* known parent: link level averaged over the last beacons */
                OS_CancelAlarm(&list->alarms[i]);
                enabled = OS_DisableInterrupts();
                list->parents[i].kind = kind;
                sum = 0;
                index = (u8)((u8)(list->parents[i].levelIndex + 1) % 6);
                list->parents[i].levelIndex = index;
                list->parents[i].levels[index] = level;
                for (k = 0; k < 6; k++)
                {
                    sum += list->parents[i].levels[k];
                }
                list->parents[i].level = (u8)(sum / 6);
                MI_CpuCopyFast(bss, &list->parents[i].bss, sizeof(WMBssDesc));
                DC_StoreRange(&list->parents[i].bss, sizeof(WMBssDesc));
                (void)OS_RestoreInterrupts(enabled);
                OS_SetAlarm(&list->alarms[i], OS_MilliSecondsToTicks(timeMs), wm_parent_timeout, &list->parents[i]);
                OS_SetAlarmTag(&list->alarms[i], (u32)(list->index + GUI_WM_PARENT_ALARM_TAG));
                return TRUE;
            }
        }
    }
    for (i = 0; i < list->size; i++)
    {
        if (list->parents[i].used == 0)
        {
            OSIntrMode enabled = OS_DisableInterrupts();
            int     k;

            /* new parent */
            list->count++;
            list->parents[i].used = 1;
            list->parents[i].mac[0] = mac[0];
            list->parents[i].mac[1] = mac[1];
            list->parents[i].mac[2] = mac[2];
            list->parents[i].kind = kind;
            list->parents[i].list = list;
            list->parents[i].levelIndex = 0;
            for (k = 0; k < 6; k++)
            {
                list->parents[i].levels[k] = level;
            }
            list->parents[i].level = level;
            MI_CpuCopyFast(bss, &list->parents[i].bss, sizeof(WMBssDesc));
            DC_StoreRange(&list->parents[i].bss, sizeof(WMBssDesc));
            (void)OS_RestoreInterrupts(enabled);
            OS_CancelAlarm(&list->alarms[i]);
            OS_SetAlarm(&list->alarms[i], OS_MilliSecondsToTicks(timeMs), wm_parent_timeout, &list->parents[i]);
            OS_SetAlarmTag(&list->alarms[i], (u32)(list->index + GUI_WM_PARENT_ALARM_TAG));
            if (list->callback)
            {
                list->callback(&list->parents[i]);
            }
            return TRUE;
        }
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         wm_parents_free, wm_parents_init

  Original:     0x0236B93C, 0x0236B96C
 *---------------------------------------------------------------------------*/
void wm_parents_free(WMParentList *list)
{
    list->count = 0;
    list->size = 0;
    OS_CancelAlarms((u32)(list->index + GUI_WM_PARENT_ALARM_TAG));
    if (sFree)
    {
        sFree(list->parents);
        sFree(list->alarms);
    }
}

void wm_parents_init(WMParentList *list, u8 index, int size)
{
    list->index = index;
    list->count = 0;
    list->size = (u8)size;
    list->callback = NULL;
    if (sAlloc)
    {
        int     i;

        list->parents = sAlloc(size * sizeof(WMParent), 32);
        list->alarms = sAlloc(size * sizeof(OSAlarm), 32);
        MI_CpuClearFast(list->parents, size * sizeof(WMParent));
        DC_StoreRange(list->parents, size * sizeof(WMParent));
        for (i = 0; i < size; i++)
        {
            OS_CreateAlarm(&list->alarms[i]);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         xfer_queue_reset, xfer_queue_empty, xfer_queue_get,
                xfer_queue_put, xfer_queue_free, xfer_queue_init

  Description:  ring buffers of fixed size items (capacity: power of 2,
                one item kept free).

  Original:     0x0236B9E0 .. 0x0236BB17
 *---------------------------------------------------------------------------*/
void xfer_queue_reset(XferQueue *queue)
{
    queue->head = 0;
    queue->tail = 0;
}

BOOL xfer_queue_empty(XferQueue *queue)
{
    OSIntrMode enabled = OS_DisableInterrupts();
    BOOL    empty;

    if (queue->head == queue->tail)
    {
        empty = TRUE;
    }
    else
    {
        empty = FALSE;
    }
    (void)OS_RestoreInterrupts(enabled);
    return empty;
}

BOOL xfer_queue_get(XferQueue *queue, void *item, u32 size)
{
    OSIntrMode enabled = OS_DisableInterrupts();

    if (queue->tail == queue->head)
    {
        (void)OS_RestoreInterrupts(enabled);
        return FALSE;
    }
    MI_CpuCopy8((u8 *)queue->items + queue->itemSize * queue->head, item, size);
    queue->head = (u16)((queue->head + 1) & (queue->capacity - 1));
    (void)OS_RestoreInterrupts(enabled);
    return TRUE;
}

BOOL xfer_queue_put(XferQueue *queue, const void *item, u32 size)
{
    OSIntrMode enabled = OS_DisableInterrupts();
    u16     next = (u16)((queue->tail + 1) & (queue->capacity - 1));

    if (next == queue->head)
    {
        (void)OS_RestoreInterrupts(enabled);
        return FALSE;
    }
    MI_CpuCopy8(item, (u8 *)queue->items + queue->itemSize * queue->tail, size);
    DC_StoreRange((u8 *)queue->items + queue->itemSize * queue->tail, size);
    queue->tail = next;
    (void)OS_RestoreInterrupts(enabled);
    return TRUE;
}

void xfer_queue_free(XferQueue *queue)
{
    if (sFree)
    {
        sFree(queue->items);
    }
    queue->items = NULL;
}

void xfer_queue_init(XferQueue *queue, u32 itemSize, int capacity)
{
    if (sAlloc)
    {
        queue->items = sAlloc(capacity * itemSize, 4);
    }
    queue->head = 0;
    queue->tail = 0;
    queue->itemSize = itemSize;
    queue->capacity = (u16)capacity;
}

/*---------------------------------------------------------------------------*
  Name:         xfer_sent_callback

  Description:  a packet of the message ports was sent: the host forwards
                the next queued data packet (or ends the transfer), a
                control packet ends the grant.

  Original:     0x0236BB18
 *---------------------------------------------------------------------------*/
void xfer_sent_callback(void *arg)
{
    MpPortSendCallback *callback = (MpPortSendCallback *)arg;
    XferDataHeader header;

    if (callback->port == XFER_PORT_DATA)
    {
        if (sDataBusy)
        {
            /* host: next data packet to forward */
            sDataBusy = 0;
            if (!xfer_queue_empty(&sDataQueue))
            {
                sDataBusy = 1;
                (void)xfer_queue_get(&sDataQueue, sDataPacket, XFER_DATA_MAX);
                MI_CpuCopy8(sDataPacket, &header, sizeof(header));
                (void)mp_send(XFER_PORT_DATA, sDataPacket, XFER_DATA_MAX, 0xFFFF, xfer_sent_callback);
            }
        }
        else if (sSendSize == sSendOffset && sSendSize != 0 && wm_get_aid() == 0 && sSendState == XFER_SEND_GRANTED)
        {
            /* host: own message sent */
            if (sRecvCallback)
            {
                sRecvCallback(0, sSendData, (u32)sSendSize);
            }
            if (sGrantActive)
            {
                sGranting = XFER_GRANT_DONE;
            }
            else
            {
                sGranting = XFER_GRANT_IDLE;
            }
            sSendState = XFER_SEND_IDLE;
            sSendSize = 0;
            sSendOffset = 0;
            sRecvOffset = -1;
            xfer_grant_next();
        }
        else
        {
            if (wm_get_aid() == 0)
            {
                MI_CpuCopy8(callback->data, &header, sizeof(header));
                sRecvOffset = header.offset;
            }
            xfer_send_data_chunk();
        }
    }
    else if (callback->port == XFER_PORT_CTRL && callback->data == sCtrlPacket)
    {
        sGrantActive = 0;
        if (sGranting == XFER_GRANT_DONE && wm_get_aid() == 0)
        {
            sGranting = XFER_GRANT_IDLE;
            xfer_grant_next();
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         xfer_send_data_chunk

  Description:  sends the next part (up to 160 bytes) of our message.

  Note:         not byte-identical to the original (code generation only,
                1 byte: the original tests `remaining - length > 0` (ble)
                for the `last` flag with the FALSE block first; every
                `x ? 0 : 1` / if-else form is canonicalised by the optimiser
                with the blocks swapped, and a switch on the difference keeps
                the block order but tests equality (bne). The difference is
                never negative here); same behaviour, checked by emulation
                with tools/match/emucheck.py (tools/match/emucheck_suite.txt).

  Original:     0x0236BC70
 *---------------------------------------------------------------------------*/
void xfer_send_data_chunk(void)
{
    int     remaining = sSendSize - sSendOffset;
    int     length;

    if (remaining > XFER_CHUNK_SIZE)
    {
        length = XFER_CHUNK_SIZE;
    }
    else
    {
        length = remaining;
    }
    if (length > 0)
    {
        XferDataHeader header;
        int     size;
        u8      last;

        header.type = XFER_DATA;
        header.size = (u16)(size = length + (int)sizeof(header));
        header.aid = (u8)wm_get_aid();
        header.length = (u8)length;
        /* last chunk when nothing remains after it (switch: keeps the block order, see Note) */
        switch (remaining - length)
        {
        default:
            last = FALSE;
            break;
        case 0:
            last = TRUE;
            break;
        }
        header.last = last;
        header.offset = sSendOffset;
        MI_CpuCopy8(&header, sDataPacket, sizeof(header));
        MI_CpuCopy8(sSendData + sSendOffset, sDataPacket + sizeof(header), (u32)length);
        if (wm_get_aid() == 0)
        {
            (void)mp_send(XFER_PORT_DATA, sDataPacket, (u16)size, 0xFFFF, xfer_sent_callback);
        }
        else
        {
            (void)mp_send(XFER_PORT_DATA, sDataPacket, (u16)size, 1, xfer_sent_callback);
        }
        /* at most XFER_WINDOW bytes ahead of the last packet seen by the host */
        if (sSendOffset < sRecvOffset + XFER_WINDOW)
        {
            sSendOffset += length;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         xfer_send_done

  Description:  member: tells the host that the message was sent (or that
                the grant came too late).

  Original:     0x0236BD4C
 *---------------------------------------------------------------------------*/
void xfer_send_done(u8 sent)
{
    XferCtrlPacket packet;

    packet.type = XFER_CTRL_DONE;
    packet.size = sizeof(packet);
    packet.aid = (u8)wm_get_aid();
    packet.rsv6 = 0xFFFF;
    packet.sent = sent;
    MI_CpuCopy8(&packet, sCtrlPacket, sizeof(packet));
    (void)mp_send(XFER_PORT_CTRL, sCtrlPacket, sizeof(packet), 1, xfer_sent_callback);
}

/*---------------------------------------------------------------------------*
  Name:         xfer_grant_next

  Description:  host: gives the next queued member (or itself) the right
                to send its message.

  Original:     0x0236BD9C
 *---------------------------------------------------------------------------*/
void xfer_grant_next(void)
{
    OSIntrMode enabled = OS_DisableInterrupts();

    if (!xfer_queue_empty(&sCtrlQueue) && sGranting == XFER_GRANT_IDLE)
    {
        u32     aid;

        sGranting = XFER_GRANT_BUSY;
        sRecvOffset = -1;
        if (sGrantActive)
        {
            OS_Terminate();
        }
        sGrantActive = 1;
        (void)xfer_queue_get(&sCtrlQueue, sCtrlPacket, sizeof(XferCtrlPacket));
        (void)OS_RestoreInterrupts(enabled);
        ((XferCtrlPacket *)sCtrlPacket)->type = XFER_CTRL_GRANT;
        aid = ((XferCtrlPacket *)sCtrlPacket)->aid;
        if (aid != 0)
        {
            u16     bit = (u16)(1 << aid);

            if (bit == (bit & wm_get_status()->mp_readyBitmap))     /* the member is ready for MP */
            {
                sSenderAid = ((XferCtrlPacket *)sCtrlPacket)->aid;
                sSenderSize = ((XferCtrlPacket *)sCtrlPacket)->msgSize;
                (void)mp_send(XFER_PORT_CTRL, sCtrlPacket, sizeof(XferCtrlPacket), 0xFFFF, xfer_sent_callback);
                return;
            }
            /* the member left */
            sGrantActive = 0;
            if (!xfer_queue_empty(&sCtrlQueue))
            {
                sGranting = XFER_GRANT_IDLE;
                xfer_grant_next();
                return;
            }
            sGranting = XFER_GRANT_IDLE;
            sRecvOffset = -1;
            return;
        }
        /* our own request */
        (void)mp_send(XFER_PORT_CTRL, sCtrlPacket, sizeof(XferCtrlPacket), 0xFFFF, xfer_sent_callback);
        if (sSendState == XFER_SEND_REQUESTED)
        {
            sSendState = XFER_SEND_GRANTED;
            sSenderAid = 0;
            xfer_send_data_chunk();
        }
        return;
    }
    (void)OS_RestoreInterrupts(enabled);
}

/*---------------------------------------------------------------------------*
  Name:         xfer_send_request

  Description:  asks the host the right to send our message.

  Original:     0x0236BECC
 *---------------------------------------------------------------------------*/
void xfer_send_request(void)
{
    XferCtrlPacket packet;

    packet.type = XFER_CTRL_REQUEST;
    packet.size = sizeof(packet);
    packet.aid = (u8)wm_get_aid();
    packet.rsv6 = 0xFFFF;
    packet.msgSize = (u32)sSendSize;
    packet.requestId = wm_random();
    sRequestId = packet.requestId;
    if (wm_get_aid() != 0)
    {
        MI_CpuCopy8(&packet, sCtrlSendBuf, sizeof(packet));
        (void)mp_send(XFER_PORT_CTRL, sCtrlSendBuf, sizeof(packet), 1, xfer_sent_callback);
        return;
    }
    if (!xfer_queue_put(&sCtrlQueue, &packet, sizeof(packet)))
    {
        wm_leave_room();
        wm_set_state(GUI_WM_ERROR);
        return;
    }
    if (sGranting == XFER_GRANT_IDLE)
    {
        xfer_grant_next();
    }
}

/*---------------------------------------------------------------------------*
  Name:         xfer_data_port_callback, xfer_member_left

  Original:     0x0236BF70, 0x0236BFA8
 *---------------------------------------------------------------------------*/
void xfer_data_port_callback(void *arg)
{
    WMPortRecvCallback *callback = (WMPortRecvCallback *)arg;

    if (!wm_handle_pending_reset() && callback->errcode == WM_ERRCODE_SUCCESS)
    {
        switch (callback->state)
        {
        case WM_STATECODE_CONNECTED:
            break;
        case WM_STATECODE_PORT_RECV:
            xfer_recv_data(callback);
            break;
        case WM_STATECODE_DISCONNECTED:
            xfer_member_left(callback);
            break;
        }
    }
}

void xfer_member_left(WMPortRecvCallback *callback)
{
    if (sSenderAid == callback->aid)
    {
        /* the member sending its message left */
        sSenderAid = XFER_NO_AID;
        if (sGranting)
        {
            if (sGrantActive)
            {
                sGranting = XFER_GRANT_DONE;
            }
            else
            {
                sGranting = XFER_GRANT_IDLE;
            }
        }
        sRecvOffset = -1;
        xfer_queue_reset(&sDataQueue);
        xfer_grant_next();
    }
}

/*---------------------------------------------------------------------------*
  Name:         xfer_recv_data

  Description:  data packet: the host forwards it to the members; the
                message is delivered on its last packet.

  Original:     0x0236C004
 *---------------------------------------------------------------------------*/
void xfer_recv_data(WMPortRecvCallback *callback)
{
    if (callback->length)
    {
        XferDataHeader header;

        MI_CpuCopy8(callback->data, &header, sizeof(header));
        MI_CpuCopy8((u8 *)callback->data + sizeof(header), sMsgBuf + header.offset, header.length);
        if (wm_get_aid() == 0)
        {
            if (sRecvOffset != header.offset)
            {
                sRecvOffset = header.offset;
                if (!sDataBusy)
                {
                    sDataBusy = 1;
                    MI_CpuCopy8(callback->data, sDataPacket, callback->length);
                    (void)mp_send(XFER_PORT_DATA, sDataPacket, callback->length, 0xFFFF, xfer_sent_callback);
                    return;
                }
                if (!xfer_queue_put(&sDataQueue, callback->data, callback->length))
                {
                    wm_leave_room();
                    wm_set_state(GUI_WM_ERROR);
                    return;
                }
            }
        }
        else
        {
            sRecvOffset = header.offset;
            if (header.last == 1 && sSenderAid != XFER_NO_AID)
            {
                if (header.aid == wm_get_aid())
                {
                    if (sSendState == XFER_SEND_GRANTED)
                    {
                        sSendState = XFER_SEND_IDLE;
                    }
                    xfer_send_done(1);
                }
                if (sRecvCallback)
                {
                    sRecvCallback(sSenderAid, sMsgBuf, sSenderSize);
                }
                sSenderAid = XFER_NO_AID;
                sRecvOffset = -1;
            }
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         xfer_ctrl_port_callback

  Original:     0x0236C124
 *---------------------------------------------------------------------------*/
void xfer_ctrl_port_callback(void *arg)
{
    WMPortRecvCallback *callback = (WMPortRecvCallback *)arg;

    if (!wm_handle_pending_reset())
    {
        XferCtrlPacket unused;
        XferCtrlPacket packet;

        if (callback->errcode == WM_ERRCODE_SUCCESS && callback->length && callback->state == WM_STATECODE_PORT_RECV)
        {
            MI_CpuCopy8(callback->data, &unused, sizeof(unused));
        }
        if (callback->errcode == WM_ERRCODE_SUCCESS && callback->length && callback->state == WM_STATECODE_PORT_RECV)
        {
            MI_CpuCopy8(callback->data, &packet, sizeof(packet));
            switch (packet.type)
            {
            case XFER_CTRL_REQUEST:
                xfer_recv_request(callback, &packet);
                break;
            case XFER_CTRL_GRANT:
                xfer_recv_grant(callback, &packet);
                break;
            case XFER_CTRL_DONE:
                xfer_recv_done(callback, &packet);
                break;
            }
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         xfer_recv_done, xfer_recv_grant, xfer_recv_request

  Original:     0x0236C1B4, 0x0236C23C, 0x0236C29C
 *---------------------------------------------------------------------------*/
void xfer_recv_done(WMPortRecvCallback *callback, XferCtrlPacket *packet)
{
#pragma unused(callback)
    if (sGrantActive)
    {
        sGranting = XFER_GRANT_DONE;
    }
    else
    {
        sGranting = XFER_GRANT_IDLE;
    }
    sRecvOffset = -1;
    if (sRecvCallback && packet->sent)
    {
        sRecvCallback(sSenderAid, sMsgBuf, sSenderSize);
    }
    if (wm_get_aid() == 0 && sSendState == XFER_SEND_GRANTED)
    {
        sSendState = XFER_SEND_IDLE;
        sSenderAid = XFER_NO_AID;
    }
    xfer_grant_next();
}

void xfer_recv_grant(WMPortRecvCallback *callback, XferCtrlPacket *packet)
{
#pragma unused(callback)
    sSenderSize = packet->msgSize;
    sSenderAid = packet->aid;
    if (packet->aid == wm_get_aid())
    {
        if (sSendState == XFER_SEND_REQUESTED && packet->requestId == sRequestId)
        {
            sSendState = XFER_SEND_GRANTED;
            xfer_send_data_chunk();
            return;
        }
        if (sSendState == XFER_SEND_IDLE || sSendState == XFER_SEND_REQUESTED)
        {
            /* the grant came too late */
            xfer_send_done(0);
        }
    }
}

void xfer_recv_request(WMPortRecvCallback *callback, XferCtrlPacket *packet)
{
#pragma unused(packet)
    if (wm_get_aid() == 0)
    {
        if (!xfer_queue_put(&sCtrlQueue, callback->data, callback->length))
        {
            wm_leave_room();
            wm_set_state(GUI_WM_ERROR);
            return;
        }
        if (sGranting == XFER_GRANT_IDLE)
        {
            xfer_grant_next();
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         xfer_reset

  Original:     0x0236C2E0
 *---------------------------------------------------------------------------*/
void xfer_reset(void)
{
    OSIntrMode enabled = OS_DisableInterrupts();

    sSenderAid = XFER_NO_AID;
    sSendState = XFER_SEND_IDLE;
    sGranting = XFER_GRANT_IDLE;
    sRequestId = 0;
    sDataBusy = 0;
    sGrantActive = 0;
    xfer_queue_reset(&sDataQueue);
    xfer_queue_reset(&sCtrlQueue);
    (void)OS_RestoreInterrupts(enabled);
    (void)WM_SetPortCallback(XFER_PORT_CTRL, xfer_ctrl_port_callback, NULL);
    (void)WM_SetPortCallback(XFER_PORT_DATA, xfer_data_port_callback, NULL);
}

/*---------------------------------------------------------------------------*
  Name:         xfer_set_recv_callback

  Original:     0x0236C35C
 *---------------------------------------------------------------------------*/
void xfer_set_recv_callback(XferRecvCallback callback)
{
    OSIntrMode enabled = OS_DisableInterrupts();

    sRecvCallback = callback;
    (void)OS_RestoreInterrupts(enabled);
}

/*---------------------------------------------------------------------------*
  Name:         xfer_send

  Description:  sends a message to the room.

  Returns:      FALSE when not in a room or already sending

  Original:     0x0236C378
 *---------------------------------------------------------------------------*/
BOOL xfer_send(u8 *data, int size)
{
    OSIntrMode enabled = OS_DisableInterrupts();

    if (xfer_can_send())
    {
        sSendState = XFER_SEND_REQUESTED;
        sSendSize = size;
        sSendData = data;
        sSendOffset = 0;
        sRecvOffset = -1;
        xfer_send_request();
        (void)OS_RestoreInterrupts(enabled);
        return TRUE;
    }
    (void)OS_RestoreInterrupts(enabled);
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         xfer_can_send

  Original:     0x0236C3DC
 *---------------------------------------------------------------------------*/
BOOL xfer_can_send(void)
{
    if ((wm_get_state() == GUI_WM_CHILD || wm_get_state() == GUI_WM_PARENT) && sSendState == XFER_SEND_IDLE)
    {
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*
  Name:         xfer_free, xfer_alloc

  Original:     0x0236C40C, 0x0236C480
 *---------------------------------------------------------------------------*/
void xfer_free(void)
{
    (void)WM_SetPortCallback(XFER_PORT_CTRL, NULL, NULL);
    (void)WM_SetPortCallback(XFER_PORT_DATA, NULL, NULL);
    xfer_queue_free(&sDataQueue);
    xfer_queue_free(&sCtrlQueue);
    if (sFree)
    {
        sFree(sDataPacket);
        sFree(sCtrlPacket);
        sFree(sCtrlSendBuf);
        sFree(sMsgBuf);
    }
}

void xfer_alloc(u32 recvSize)
{
    sSendState = XFER_SEND_IDLE;
    sGranting = XFER_GRANT_IDLE;
    sSenderAid = XFER_NO_AID;
    sRequestId = 0;
    sRecvCallback = NULL;
    sRecvOffset = -1;
    if (sAlloc)
    {
        sMsgBuf = sAlloc(recvSize, 32);
        sCtrlSendBuf = sAlloc(XFER_PACKET_BUF_SIZE, 32);
        sCtrlPacket = sAlloc(XFER_PACKET_BUF_SIZE, 32);
        sDataPacket = sAlloc(XFER_PACKET_BUF_SIZE, 32);
    }
    sDataItemSize = XFER_PACKET_BUF_SIZE;
    xfer_queue_init(&sCtrlQueue, sizeof(XferCtrlPacket), 64);
    xfer_queue_init(&sDataQueue, sDataItemSize, 64);
    (void)WM_SetPortCallback(XFER_PORT_CTRL, xfer_ctrl_port_callback, NULL);
    (void)WM_SetPortCallback(XFER_PORT_DATA, xfer_data_port_callback, NULL);
}

/*---------------------------------------------------------------------------*
  Name:         mp_send_callback, mp_send_next, mp_send, mp_send_idle,
                mp_send_reset, mp_send_free, mp_send_init

  Description:  queue of the MP sends (one WM_SetMPDataToPortEx at a time).

  Original:     0x0236C558 .. 0x0236C6EB
 *---------------------------------------------------------------------------*/
void mp_send_callback(void *arg)
{
    MpPortSendCallback *callback = (MpPortSendCallback *)arg;

    if (callback->errcode == WM_ERRCODE_SUCCESS)
    {
        sMpSending = 0;
        if (callback->arg)
        {
            ((WMCallbackFunc)callback->arg) (callback);
        }
        if (!sMpSending)
        {
            mp_send_next();
        }
    }
    else
    {
        wm_set_state(GUI_WM_ERROR);
    }
}

void mp_send_next(void)
{
    if (!xfer_queue_empty(&sMpSendQueue))
    {
        MpSendRequest request;
        WMErrCode result;

        MI_CpuFill8(&request, 0, sizeof(request));
        (void)xfer_queue_get(&sMpSendQueue, &request, sizeof(request));
        result = WM_SetMPDataToPortEx(mp_send_callback, request.callback, request.data, request.size, request.destBitmap,
                            request.port, 2);
        if (result == WM_ERRCODE_OPERATING || result == WM_ERRCODE_NO_CHILD)
        {
            sMpSending = 1;
        }
    }
}

BOOL mp_send(u16 port, const void *data, u16 size, u16 destBitmap, void (*callback) (void *))
{
    MpSendRequest request;
    int     group = 0;

    request.rsv8 = 0;
    request.port = port;
    request.data = data;
    request.size = size;
    request.callback = NULL;
    if (destBitmap != 1)
    {
        /* to the children by groups of 3 AIDs, the callback with the last group */
        for (group = 0; group < 5; group++)
        {
            request.destBitmap = (u16)(7 << (group * 3 + 1));
            if (group == 4)
            {
                request.callback = callback;
            }
            else
            {
                request.callback = NULL;
            }
            if (!xfer_queue_put(&sMpSendQueue, &request, sizeof(request)))
            {
                wm_leave_room();
                wm_set_state(GUI_WM_ERROR);
            }
        }
    }
    else
    {
        request.destBitmap = 1;
        request.callback = callback;
        if (!xfer_queue_put(&sMpSendQueue, &request, sizeof(request)))
        {
            wm_set_state(GUI_WM_ERROR);
        }
    }
    if (!sMpSending)
    {
        mp_send_next();
    }
    return TRUE;
}

BOOL mp_send_idle(void)
{
    if (xfer_queue_empty(&sMpSendQueue) && !sMpSending)
    {
        return TRUE;
    }
    return FALSE;
}

void mp_send_reset(void)
{
    sMpSending = 0;
    xfer_queue_reset(&sMpSendQueue);
}

void mp_send_free(void)
{
    xfer_queue_free(&sMpSendQueue);
}

void mp_send_init(void)
{
    sMpSending = 0;
    xfer_queue_init(&sMpSendQueue, sizeof(MpSendRequest), 64);
}
