/*
 * gui_wifi.h  --  Types & structures of the WiFi connection manager
 *                 of the ARM7 GUI (Part 4) of the DS firmware.
 *
 * ⚠️ HONESTY / RELIABILITY OF THE STRUCTURES
 * These structures are FIRMWARE-SPECIFIC (connection layer of the GUI). They
 * do NOT correspond to the public SDK structs: checked against
 *   - Marionea WL `WlRxFrame` (rssi@0x0f, dest@0x18, src@0x1e)  -> no match,
 *   - the public WM structs.
 * The offsets/fields below are therefore INFERRED from cross-usage among the
 * 37 functions of the `boot` module (see gui_boot.c). Convention:
 *   - NAMED field  = unambiguous meaning (MAC, rssi, quality, active flag, BSSID…),
 *   - `rsv_XX[]`   = unanalyzed bytes (placement only),
 *   - `field_XX`   = read/written but meaning uncertain (commented `?`).
 * To be reconfirmed in Ghidra. Do NOT treat as a definitive spec.
 */
#ifndef GUI_WIFI_H
#define GUI_WIFI_H

#include <nitro.h>
#include "fw_hw.h"

/* MAC address stored as 3 16-bit words (bytes swapped vs network order). */
typedef struct { u16 w[3]; } MacAddr;

/* ------------------------------------------------------------------ *
 * Message posted to the GUI queue (slot allocated by wm_allocMsgSlot,
 * sent by wm_postMsg). Consistently observed format: sequence of u16,
 * msg[0]=type, msg[1]=subtype/length, then payload depending on the type.
 * Accessed in practice by u16 index; struct provided for the fixed fields.   */
typedef struct {
    u16 type;        /* +0x00: message code (0x08, 0x0c, 0x0e, 0x11, 0x80…)    */
    u16 sub;         /* +0x02: subtype / length depending on the type          */
    u16 arg2;        /* +0x04 */
    u16 arg3;        /* +0x06 */
    u16 body[28];    /* +0x08…: payload (MAC, ids, IE…) depending on the type  */
} GuiWmMsg;

/* ------------------------------------------------------------------ *
 * Received management frame (param_1 of the handlers). Firmware format: a header
 * followed by the 802.11 frame body. Offsets confirmed by cross-usage.       */
typedef struct {
    u8      rsv00[0x10];
    MacAddr addr1;        /* +0x10: MAC (source station depending on context)   */
    u16     aid;          /* +0x16: association index/AID                       */
    u16     capInfo;      /* +0x18: capabilities/flags (bits tested)            */
    u16     rsv1a;        /* +0x1a */
    u16     field1c;      /* +0x1c: ? (copied as-is into msg)                   */
    u8      field1e;      /* +0x1e: ? (low byte)                                */
    u8      rssi;         /* +0x1f: raw RSSI (-> wifi_decodeRssiByte)           */
    u8      rsv20[2];
    u8      ie[4];        /* +0x22: start of IE/extra (0x18 bytes copied)       */
    u8      rsv26[2];
    MacAddr addr2;        /* +0x28: MAC                                         */
    MacAddr addr3;        /* +0x2e: MAC (typically the BSSID)                   */
    u8      rsv34[6];
    u16     beaconF3a;    /* +0x3a: ? beacon field                              */
    u16     beaconF3c;    /* +0x3c: ?                                           */
    u16     beaconF3e;    /* +0x3e: bitmap (tested bit by bit)                  */
} GuiRxFrame;

/* ------------------------------------------------------------------ *
 * Connection context offsets (internal struct, base = *(*(ctx_root))).
 * Too many uncertain fields for a reliable struct -> the CONFIRMED offsets
 * are documented as macros (each individually verified by usage; no risk
 * of layout shift).                                                          */
#define CONN_ENABLED     0x10   /* s32: 0 = connection inactive                */
#define CONN_RETRY_REQ   0x38   /* u16                                         */
#define CONN_RETRY_PH    0x3a   /* u16                                         */
#define CONN_RXBUF_TGL   0x46   /* u16: RX double-buffer toggle                */
#define CONN_RXBUF_LEN   0x4a   /* u16: copy length                            */
#define CONN_RXBUF_PTR   0x4c   /* int[2]: pointers to the 2 RX buffers        */
#define CONN_TS_REF      0x5a   /* u16: reference timestamp                    */
#define CONN_TIMER       0x5c   /* struct timer (OS_CancelAlarm / OS_SetAlarm)  */
#define CONN_F88         0x88   /* u16: "beacon seen" flag                     */
#define CONN_F8C         0x8c   /* u16                                         */
#define CONN_F8E         0x8e   /* u16                                         */
#define CONN_F90         0x90   /* u16: flag (TBTT/conn)                       */
#define CONN_F92         0x92   /* u16: flag                                   */
#define CONN_F94         0x94   /* u16: flag (previous link state)             */
#define CONN_QUALITY     0xbc   /* u16: current link quality                   */
#define CONN_MODE_DE     0xde   /* s16: current mode                           */
#define CONN_BSSID       0xe0   /* MacAddr (3 u16): current BSSID/AP           */
#define CONN_MODE_E6     0xe6   /* u16: current mode/type (1 = ?)              */
#define CONN_CONNECTED   0xf4   /* s16: already connected?                     */
#define CONN_WMCMD       0x64   /* WM command context (ctx + 100)              */

/* ------------------------------------------------------------------ *
 * API of the WiFi connection module (gui_boot.c). Behavioral names;
 * the generic original name (boot_*) is recalled in an `Original:` comment.
 * Names followed by `?` remain uncertain (behavior not settled).             */
int   wifi_calcChannelParam(void);          /* boot_util     ? RF param channel 8 */
void  wifiGui_startup(void);                /* boot_proc      : init + ARM9 handshake */
void  wm_postMsg3(u16 type, u16 p2, u16 p3);/* WmspError                      */
void *wm_allocMsgSlot(void);                /* boot_helper                      */
u32   wifi_rssiToBars(u32 v);               /* WMSP_GetLinkLevel                      */
int   wifi_avgLinkQuality(void);            /* WMSP_GetAverageLinkLevel                      */
void  wifi_pushQualitySample(u8 b);         /* WMSP_AddRssiToList                    */
u32   wifi_decodeRssiByte(u32 v);           /* WMSP_GetRssi8                    */
u32   wifi_pickScanChannels(u32 mask);      /* WMSP_GetAllowedChannel                      */
BOOL  wm_buildBeacon(u16 type, GuiRxFrame *desc);  /* WMSP_SetAllParams              */
BOOL  wm_buildBeacon_alt(u16 type, GuiRxFrame *desc); /* WMSP_SetAllParams_part_4 (alias)   */
void  wm_postMsg(void);                     /* WMSP_SetAllParams_part_3C  : posts the current slot */
void  wm_serializeBss(GuiWmMsg *out, u32 *bss); /* WMSP_CopyParentParam                  */
u32   wifi_isOwnBssid(MacAddr *mac);        /* WMSP_CheckMacAddress                      */
void  mac_byteSwapCopy(MacAddr *dst, const MacAddr *src); /* WMSP_CopyMacAddressSwap        */
int   wm_sendCmdCheckResp(u32 arg);         /* WMSP_WlRequest                      */
int   wifi_ctxRoot(void);                   /* boot_get                         */
void  wifi_initTxEngine(int conn, u32 *param); /* WM_sp_init                   */
void  wm_postAbort(void);                   /* WmspIndicateMlmeAuthenticate  (0x80/0/0x13)       */
void  wifiAdhoc_onLeave(GuiRxFrame *frame); /* boot_handler                     */
void  wifiAdhoc_onJoin(GuiRxFrame *frame);  /* WmspIndicateMlmeAssociate                      */
void  wm_postMsg_0x12(void);                /* WmspIndicateMlmeReAssociate                      */
void  wm_postMsg_0x11(void);                /* WmspIndicateMlmeDisAssociate                     */
void  wm_sendModeCmd(void);                 /* WmspIndicateMaFatalErr   ? mode change      */
void  wifi_onDataFrame(GuiRxFrame *frame);  /* WmspIndicateMaData                     */
void  wifi_onSupervision(GuiRxFrame *frame);/* WmspIndicateMaMultiPollAck : keep-alive      */
void  wifi_onBeaconReceived(GuiRxFrame *frame); /* WmspIndicateMaMultiPoll               */

#endif /* GUI_WIFI_H */
