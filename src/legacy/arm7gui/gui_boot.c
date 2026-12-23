/*
 * gui_boot.c  --  WiFi connection manager of the ARM7 GUI (Part 4)
 *
 * RECONSTRUCTION (firmware "user" code). Rewritten from the Ghidra
 * decompilation (arm7gui_decomp.c, base 0x037F8000). The 37 functions of the
 * "boot" actually form the **WiFi connection/MAC** layer of the GUI:
 * init, WM message building/serialisation, association handlers
 * (AdHoc), data/beacon frame reception, link supervision.
 *
 * Names: behavioural (generic origin recalled in `Original:`).
 * Structures/offsets: see gui_wifi.h — INFERRED from usage (firmware-specific,
 * no matching SDK struct), uncertain fields marked `?`.
 * `thunk_*` veneers: replaced by externs named after the real target address
 * (`sub_037Fxxxx`), probable role in a comment. No SDK function
 * is reimplemented. DAT_ globals: typed as well as possible, to disambiguate.
 */

#include <nitro.h>
#include "fw_hw.h"
#include "gui_wifi.h"

/* ================================================================== */
/* Real targets of the thunk_* veneers (address in comment, role ?).   */
/* ================================================================== */
extern u32  OS_GetArenaHi(u32 ch);                 /* ARM7 boot 0x037FE55C, through a veneer */
extern u32  OS_GetArenaLo(u32 ch);                 /* ARM7 boot 0x037FE550, through a veneer */
extern u32  OS_InitAlloc(u32 ch, u32 a, u32 b, u32 c); /* ARM7 boot 0x037FE62C, through a veneer */
extern void OS_SetArenaLo(u32 ch, u32 v);          /* ARM7 boot 0x037FE4B0, through a veneer */
extern int  OS_CreateHeap(u32 ch, u32 a, u32 b);   /* ARM7 boot 0x037FE5B8, through a veneer */
extern void OS_Terminate(void);                   /* ARM7 boot 0x037FF1D4, through a veneer */
extern void OS_SetCurrentHeap(u32 ch, int v);          /* ARM7 boot 0x037FE6A8, through a veneer */
extern int  OS_SendMessage(void *ctx, void *buf, u32 mode); /* ARM7 boot 0x037FE300, through a veneer */
extern void OS_ReceiveMessage(void *ctx, void *buf, u32 mode); /* ARM7 boot 0x037FE288, through a veneer */
extern void SND_BeginSleep(void);                   /* ARM7 boot 0x037FF478, through a veneer */
extern void MI_DmaCopy16(u32 a, void *src, void *dst, u32 len); /* ARM7 boot 0x037FF244, through a veneer */
extern void MIi_CpuCopy16(void *src, void *dst, u32 len);       /* ARM7 boot 0x037FF334, through a veneer */
extern void MI_CpuCopy8(void *src, void *dst, u32 len);       /* ARM7 boot 0x037FF3E0, through a veneer */
extern u32  OS_DisableInterrupts(void);                   /* ARM7 boot 0x037FF104, through a veneer */
extern void OS_RestoreInterrupts(u32 saved);              /* ARM7 boot 0x037FF118, through a veneer */
extern void OS_CreateThread(void *a, void *b, u32 c, u32 d, u32 e, u32 f); /* ARM7 boot 0x037FDFCC, through a veneer */
extern void OS_WakeupThreadDirect(void *desc);             /* ARM7 boot 0x037FDEE0, through a veneer */
extern void OS_InitMessageQueue(void *src, void *dst, u32 len);       /* ARM7 boot 0x037FE35C, through a veneer */
extern void OS_InitMutex(u32 v);                  /* ARM7 boot 0x037FE478, through a veneer */
extern void OS_CancelAlarm(void *p);                /* ARM7 boot 0x037FEA5C, through a veneer */
extern void OS_SetAlarm(void *dst, int q, int sign, u32 d, u32 e); /* ARM7 boot 0x037FEB08, through a veneer */
extern void *_s32_div_f();                      /* ARM7 boot 0x03804BA4, through a veneer */
extern void MIi_CpuClear16(u32 v, void *dst, u32 len); /* ARM7 boot 0x037FF31C, through a veneer */
extern void PXI_InitFifo(void);                   /* ARM7 boot 0x03801E50, through a veneer */
extern void PXI_SetFifoRecvCallback(u32 a, u32 b);           /* ARM7 boot 0x03801FB8, through a veneer */
extern void SVC_CpuSetFast(void *a, u32 b, u32 c);  /* ARM7 boot 0x03804918, through a veneer */
extern void boot_SetStatusFlag(u32 mask);               /* ARM7 boot 0x037FAD40, through a veneer */
extern void (*g_arm9Callback)(void *a, void *b);  /* DAT_037f81d4: literal of the veneer thunk_WM_sp_init (0x023003CC), i.e. WM_sp_init @ 0x02300900, not an ARM9 callback */
extern void *WMSP_GetBuffer4Callback2Wm9(void);                  /* ARM7 boot 0x037F8370, through a veneer */

/* Functions of other modules (sys/wifi) referenced here. */
extern u16 *WMSP_WL_ParamSetAll(u16 *cmdbuf);    /* 0x037f98ac: builds/submits a WM command, returns the result block (status at +4 u16) */
extern void WL_InitDriver(void *p);    /* 0x037fc7a4 */
extern int  WMSP_FlushSendQueue(int a, int b);/* 0x037fb938 */
extern void WMSP_ParsePortPacket(int a, u16 b, void *c, int d, void *e); /* 0x037fb798 */

/* ================================================================== */
/* DAT_ globals (RAM/HW). Typed as well as possible; address in comment. */
/* ================================================================== */
/* wifiGui_startup: sound params + "EXT" config block + IRQ enable. */
extern u32   g_bootSndFlag;     /* DAT_037f81a8 */
extern void *g_bootSndBuf;      /* DAT_037f81ac */
extern u32   g_bootSndMask;     /* DAT_037f81b0 */
extern u32   g_bootCfg0;        /* DAT_037f81b4 */
extern u32   g_bootCfg1;        /* DAT_037f81b8 */
extern u32   g_bootCfg2;        /* DAT_037f81bc */
/* wifi_avgLinkQuality: checksum over 16 bytes. */
extern u32   g_bootSumBase;     /* DAT_037f8264 */
extern u32   g_bootSumOff;      /* DAT_037f8268 */
/* wifi_pushQualitySample: ring buffer (index at +0x2c). */
extern int   g_bootRing;        /* DAT_037f82ac */
extern int   g_bootRingData;    /* DAT_037f82b0 */
/* wifi_pickScanChannels: allowed channel mask. */
extern u32   g_bootChanMask;    /* DAT_037f8394 */
/* wm_buildBeacon: field offsets in the context (runtime). */
extern int   g_boot_ctxPtrOff;  /* DAT_037f84c4 */
extern int   g_boot_off_c8;     /* DAT_037f84c8 */
extern int   g_boot_off_cc;     /* DAT_037f84cc */
extern int   g_boot_off_d0;     /* DAT_037f84d0 */
extern int   g_boot_off_d4;     /* DAT_037f84d4 */
extern int   g_boot_off_d8;     /* DAT_037f84d8 */
extern int   g_boot_off_dc;     /* DAT_037f84dc */
extern u32   g_boot_val_e0;     /* DAT_037f84e0 */
extern int   g_boot_off_e4;     /* DAT_037f84e4 */
extern u32   g_boot_msgArg_e8;  /* DAT_037f84e8 */
/* wifi_isOwnBssid: context (ptr at +0x18). */
extern int   g_boot_ctx2;       /* DAT_037f85fc */
/* wm_sendCmdCheckResp: WM command ids. */
extern u32   g_boot_cmdId_c0;   /* DAT_037f86c0 */
extern u32   g_boot_cmdId_c4;   /* DAT_037f86c4 */
/* wifi_ctxRoot: global context pointer. */
extern int   g_bootCtx;         /* DAT_037f86fc */
/* wifi_initTxEngine: command queue descriptors/areas. */
extern int   g_bp7_base;        /* DAT_037f87b8 */
extern void *g_bp7_b8;  extern void *g_bp7_c0;  extern void *g_bp7_c4;  extern void *g_bp7_c8;
extern void *g_bp7_cc;  extern void *g_bp7_d0;  extern void *g_bp7_d4;  extern void *g_bp7_d8;
extern u32   g_bp7_dc;  extern u32   g_bp7_e0;  extern void *g_bp7_e4;  extern void *g_bp7_e8;
extern void *g_bp7_ec;  extern void *g_bp7_f0;  extern void *g_bp7_f4;  extern void *g_bp7_f8;
extern int   g_bp7_fc;  extern u32   g_bp7_800;  /* DAT_037f87bc..037f8800 */
/* wifiAdhoc_onLeave: scan table offsets. */
extern int   g_bh_974,  g_bh_978,  g_bh_97c,  g_bh_980;   /* DAT_037f8974.. */
extern int   g_bh_984,  g_bh_988,  g_bh_98c,  g_bh_990;
/* wifiAdhoc_onJoin: association table + command buffer. */
extern int   g_bp8_a6c;         /* DAT_037f8a6c */
extern u16  *g_bp8_cmd;         /* DAT_037f8a70 */
extern void *g_bp8_a74;         /* DAT_037f8a74 */
extern int   g_bp8_a78, g_bp8_a7c, g_bp8_a80;
/* wm_sendModeCmd. */
extern int   g_bp9_b58;         /* DAT_037f8b58 */
extern u16  *g_bp9_b5c;         /* DAT_037f8b5c */
extern u16   g_bp9_b60;         /* DAT_037f8b60 */
/* wifi_onDataFrame. */
extern int   g_bp10_c04, g_bp10_c08;   /* DAT_037f8c04 / c08 */
/* wifi_onSupervision: HW timer registers. */
extern int   g_bh2_dcc;         /* DAT_037f8dcc */
extern vu16 *g_hwTimerLo;       /* DAT_037f8dd0: HW 0x048080F8 */
extern vu16 *g_hwTimerHi;       /* DAT_037f8dd4: HW 0x048080FA */
extern int   g_bh2_dd8;         /* DAT_037f8dd8 */
extern u16  *g_bh2_ddc;         /* DAT_037f8ddc */
/* wifi_onBeaconReceived. */
extern int   g_bh3_08c, g_bh3_090, g_bh3_094;   /* DAT_037f908c.. */
extern u32   g_bh3_098, g_bh3_09c, g_bh3_0a0;
extern u16   g_bh3_0a4, g_bh3_0a8, g_bh3_0ac;

/* ================================================================== */
/* wifi_calcChannelParam  --  Original: boot_util @ 0x02300200          */
/* Reads two channel params (8), computes/writes a config, re-reads/    */
/* computes a result; if <0 reports an error. ? RF/PHY param computation.*/
/* ================================================================== */
int wifi_calcChannelParam(void)
{
    u32 a, b;
    int r;

    a = OS_GetArenaHi(8);
    b = OS_GetArenaLo(8);
    a = OS_InitAlloc(8, b, a, 1);
    OS_SetArenaLo(8, a);

    a = OS_GetArenaHi(8);
    b = OS_GetArenaLo(8);
    r = OS_CreateHeap(8, b, a);
    if (r < 0)
        OS_Terminate();
    OS_SetCurrentHeap(8, r);
    return r;
}

/* ================================================================== */
/* wifiGui_startup  --  Original: boot_proc @ 0x023002EC                */
/* Warm init: (optional) sound channel config, prepares a param block    */
/* and passes it to the ARM9 through the callback, then enables an IRQ/feature. */
/* ================================================================== */
void wifiGui_startup(void)
{
    u32 params[14];

    if (g_bootSndFlag != 0) {
        u32 sndCtx = 0;
        SVC_CpuSetFast(&sndCtx, (u32)g_bootSndBuf,
                     g_bootSndMask & (g_bootSndFlag >> 2) | 0x1000000);
    }

    params[0]  = g_bootCfg0;
    params[1]  = g_bootCfg1;
    params[2]  = 0x600;
    params[3]  = 10;
    params[5]  = 0;
    params[6]  = 8;
    params[7]  = (u32)wifi_calcChannelParam();
    params[8]  = g_bootCfg2;
    params[9]  = 0x1c0;
    params[10] = 3;
    params[4]  = 0x40;
    params[11] = 9;
    params[12] = 0xb;

    g_arm9Callback(&params[0], &params[10]);
    boot_SetStatusFlag(0x40000000);
}

/* ================================================================== */
/* wm_postMsg3  --  Original: WmspError @ 0x023003E4                  */
/* Builds a short message (type,1,p2,p3) in a slot and posts it.       */
/* ================================================================== */
void wm_postMsg3(u16 type, u16 p2, u16 p3)
{
    GuiWmMsg *m = (GuiWmMsg *)wm_allocMsgSlot();
    m->type = type;
    m->sub  = 1;
    m->arg2 = p2;
    m->arg3 = p3;
    wm_postMsg();
}

/* ================================================================== */
/* wm_allocMsgSlot  --  Original: boot_helper @ 0x02300408             */
/* Internal veneer -> 0x037F8370. ? allocates/returns a message slot.   */
/* ================================================================== */
void *wm_allocMsgSlot(void)
{
    return WMSP_GetBuffer4Callback2Wm9();
}

/* ================================================================== */
/* wifi_rssiToBars  --  Original: WMSP_GetLinkLevel @ 0x02300424              */
/* Quantizes into 4 levels (thresholds 8/0xe/0x14). ? signal bars.     */
/* ================================================================== */
u32 wifi_rssiToBars(u32 v)
{
    if (v < 8)    return 0;
    if (v < 0xe)  return 1;
    if (v < 0x14) return 2;
    return 3;
}

/* ================================================================== */
/* wifi_avgLinkQuality  --  Original: WMSP_GetAverageLinkLevel @ 0x02300440          */
/* Average of 16 bytes (sum>>4) then quantization (wifi_rssiToBars).    */
/* ================================================================== */
int wifi_avgLinkQuality(void)
{
    u32 sum = 0;
    int i;
    for (i = 0; i < 0x10; i++)
        sum += *(u8 *)(g_bootSumBase + i + g_bootSumOff);
    return (int)wifi_rssiToBars(sum >> 4);
}

/* ================================================================== */
/* wifi_pushQualitySample  --  Original: WMSP_AddRssiToList @ 0x02300498    */
/* Pushes one byte into a 16-entry ring buffer (index at +0x2c).        */
/* ================================================================== */
void wifi_pushQualitySample(u8 b)
{
    int ring = g_bootRing;
    *(u8 *)(g_bootRingData + *(int *)(ring + 0x2c)) = b;
    *(u32 *)(ring + 0x2c) = (*(int *)(ring + 0x2c) + 1U) & 0xf;
}

/* ================================================================== */
/* wifi_decodeRssiByte  --  Original: WMSP_GetRssi8 @ 0x023004B4       */
/* Converts a status byte into a signed value (bit1 -> sign-extend,      */
/* else (v>>2)+0x19). NB: return value unused by the callers seen.       */
/* ================================================================== */
u32 wifi_decodeRssiByte(u32 v)
{
    if ((v & 2) != 0)
        return (v << 0x16) >> 0x18;
    return ((int)v >> 2) + 0x19U & 0xff;
}

/* ================================================================== */
/* wifi_pickScanChannels  --  Original: WMSP_GetAllowedChannel @ 0x023004D0       */
/* Reduces a channel mask to at most 3 "spaced" channels. ? scan plan.   */
/* (_s32_div_f = division; r1 cannot be captured cleanly.)            */
/* ================================================================== */
u32 wifi_pickScanChannels(u32 mask)
{
    u32 m, mid, lo, hi;
    int extraout_r1;
    int i;

    m = mask & g_bootChanMask & 0xffff;
    if (m == 0)
        return 0;

    for (lo = 0; (int)lo < 0x10 && (m & (1u << (lo & 0xff))) == 0; lo++)
        ;
    for (hi = 0xf; hi != 0 && (m & (1u << (hi & 0xff))) == 0; hi--)
        ;

    if ((int)(hi - lo) < 5)
        return (1u << (lo & 0xff)) & 0xffff;

    mid = (u32)_s32_div_f(/* hi+lo, 2 */);
    extraout_r1 = 0;       /* ? r1 (remainder) not capturable in C */
    for (i = 0; i < (int)(hi - lo); i++) {
        (void)_s32_div_f(/* i, 2 */);
        mid = mid + (extraout_r1 * 2 - 1) * i;
        if ((m & (1u << (mid & 0xff))) != 0)
            break;
    }

    if ((int)(hi - mid) < 5 || (int)(mid - lo) < 5)
        return ((1u << (lo & 0xff)) | (1u << (hi & 0xff))) & 0xffff;
    return ((1u << (lo & 0xff)) | (1u << (hi & 0xff)) | (1u << (mid & 0xff))) & 0xffff;
}

/* ================================================================== */
/* wm_buildBeacon  --  Original: WMSP_SetAllParams @ 0x023005B0              */
/* Builds a beacon descriptor (desc) from the context:                  */
/* BSSID, type, beacon interval, optional IE… then validates it         */
/* (WMSP_WL_ParamSetAll). On failure posts a message. TRUE when OK (+4 == 0).     */
/* ================================================================== */
BOOL wm_buildBeacon(u16 type, GuiRxFrame *desc)
{
    int p2 = (int)desc;
    int ctx;
    u32 r;
    int *pInfo;
    BOOL ok;

    ctx = wifi_ctxRoot();
    pInfo = *(int **)(ctx + g_boot_ctxPtrOff);

    mac_byteSwapCopy(&desc->addr1, (MacAddr *)(*pInfo + 0xe0));
    *(u16 *)(p2 + 0x16) = 7;
    *(u16 *)(p2 + 0x18) = *(u16 *)(*pInfo + g_boot_off_c8);
    *(u16 *)(p2 + 0x1e) = *(u16 *)(*pInfo + g_boot_off_cc);
    *(u16 *)(p2 + 0x1c) = *(u16 *)(*pInfo + 0xe6);

    if (*(int *)(*pInfo + g_boot_off_d0) == 0) {
        *(u16 *)(p2 + 0x20) = 0;
        *(u16 *)(p2 + 0x22) = 0;
        MIi_CpuClear16(0, (void *)(p2 + 0x24), 0x50);
        *(u16 *)(p2 + 0x9e) = 0;
    } else {
        ctx = wifi_ctxRoot();
        r = *(u32 *)(ctx + g_boot_off_d4);
        *(u16 *)(p2 + 0x20) = *(u16 *)(*pInfo + g_boot_off_d8);
        *(u16 *)(p2 + 0x22) = 0;
        MI_DmaCopy16(r, (void *)(*pInfo + g_boot_off_dc), (void *)(p2 + 0x24), 0x50);
        *(u16 *)(p2 + 0x9e) = 1;
    }

    *(u16 *)(p2 + 0x74) = 1;
    *(u16 *)(p2 + 0x76) = 1;
    *(u16 *)(p2 + 0x78) = (*(s16 *)(*pInfo + 0xe6) == 1) ? 0 : 0x10;
    *(u16 *)(p2 + 0x7a) = 10;

    MIi_CpuClear16(0, (void *)(p2 + 0x7c), 8);
    MIi_CpuClear16(g_boot_val_e0 & 0xffff, (void *)(p2 + 0x84), 0x18);
    *(u16 *)(p2 + 0x9c) = *(u16 *)(*pInfo + g_boot_off_e4);

    ok = (*(s16 *)(WMSP_WL_ParamSetAll((u16 *)p2) + 4) == 0);
    if (!ok)
        wm_postMsg3(type, (u16)g_boot_msgArg_e8, 0);
    return ok;
}

/* ================================================================== */
/* wm_buildBeacon_alt  --  Original: WMSP_SetAllParams_part_4 @ 0x023005B4          */
/* Body identical to WMSP_SetAllParams in the decomp (2nd dispatch entry).    */
/* ================================================================== */
BOOL wm_buildBeacon_alt(u16 type, GuiRxFrame *desc)
{
    return wm_buildBeacon(type, desc);
}

/* ================================================================== */
/* wm_postMsg  --  Original: WMSP_SetAllParams_part_3C @ 0x023005EC                  */
/* Target of veneer thunk_WMSP_ReturnResult2Wm9: posts the message of the current slot.*/
/* ? Body merged with WMSP_SetAllParams/4 in the decomp (unrelated registers)  */
/* -> not reliably reconstructible. To split in Ghidra.                  */
/* ================================================================== */
void wm_postMsg(void)
{
    /* posts/sends the prepared message in the current slot (detail ?) */
}

/* ================================================================== */
/* wm_serializeBss  --  Original: WMSP_CopyParentParam @ 0x02300720            */
/* Serialises a descriptor (bss) into a compact message: channel, interval,*/
/* bit-packed flags, IE length + copy of the optional IE.                */
/* ================================================================== */
void wm_serializeBss(GuiWmMsg *out, u32 *bss)
{
    u16 *o = (u16 *)out;
    u8 b0, b2, b3;

    o[2] = *(u16 *)((int)bss + 6);
    o[3] = *(u16 *)(bss + 2);
    o[4] = *(u16 *)((int)bss + 10);

    b2 = (*(s16 *)(bss + 4) == 0)         ? 0 : 2;
    b3 = (*(s16 *)((int)bss + 0x12) == 0) ? 0 : 4;
    b0 = (*(s16 *)(bss + 5) == 0)         ? 0 : 8;

    *(u8 *)((int)o + 0xb) = b0 | b3 | (*(s16 *)(bss + 3) != 0) | b2;
    *(s8 *)(o + 5) = (s8)*(u16 *)(bss + 1);
    o[0] = 1;
    o[6] = *(u16 *)((int)bss + 0x32);
    o[7] = *(u16 *)(bss + 0xd);

    if (*(u8 *)(o + 5) != 0)
        MI_DmaCopy16(*(u32 *)(g_boot_ctx2 + 0xc), (void *)*bss, (void *)(o + 8),
                     (*(u8 *)(o + 5) + 1) & 0xfffffffe);
}

/* ================================================================== */
/* wifi_isOwnBssid  --  Original: WMSP_CheckMacAddress @ 0x0230079C             */
/* Compares a MAC (reversed bytes) with the context BSSID. 1 when equal. */
/* ================================================================== */
u32 wifi_isOwnBssid(MacAddr *mac)
{
    int ctx = **(int **)(g_boot_ctx2 + 0x18);
    const u16 *bss = (const u16 *)(ctx + 0xe0);

    if ((u32)mac->w[0] == ((u32)bss[0] >> 8 | (bss[0] & 0xff) << 8) &&
        (u32)mac->w[1] == ((u32)bss[1] >> 8 | (bss[1] & 0xff) << 8) &&
        (u32)mac->w[2] == ((u32)bss[2] >> 8 | (bss[2] & 0xff) << 8))
        return 1;
    return 0;
}

/* ================================================================== */
/* mac_byteSwapCopy  --  Original: WMSP_CopyMacAddressSwap @ 0x02300800            */
/* Copies 3 16-bit words swapping the bytes (MAC big<->little).         */
/* ================================================================== */
void mac_byteSwapCopy(MacAddr *dst, const MacAddr *src)
{
    int i;
    for (i = 0; i < 3; i++)
        dst->w[i] = (u16)(src->w[i] >> 8 | src->w[i] << 8);
}

/* ================================================================== */
/* wm_sendCmdCheckResp  --  Original: WMSP_WlRequest @ 0x02300878        */
/* Sends a WM command then reads the reply; if status == 0xe posts       */
/* an error message (0x80/0x13) and stops the WiFi. Returns the reply.   */
/* ================================================================== */
int wm_sendCmdCheckResp(u32 arg)
{
    GuiWmMsg *m;
    int resp[2];

    OS_SendMessage((void *)g_boot_cmdId_c0, (void *)arg, 1);
    OS_ReceiveMessage((void *)g_boot_cmdId_c4, resp, 1);

    if (*(s16 *)(resp[0] + (u32)*(u16 *)(resp[0] + 0xe) * 2 + 0x14) == 0xe) {
        m = (GuiWmMsg *)wm_allocMsgSlot();
        m->type = 0x80;
        m->sub  = 0x13;
        wm_postMsg();
        SND_BeginSleep();
        OS_Terminate();
    }
    return resp[0];
}

/* ================================================================== */
/* wifi_ctxRoot  --  Original: boot_get @ 0x023008F8                   */
/* Accessor of the module's global context pointer.                    */
/* ================================================================== */
int wifi_ctxRoot(void)
{
    return g_bootCtx;
}

/* ================================================================== */
/* wifi_initTxEngine  --  Original: WM_sp_init @ 0x02300900           */
/* Initializes the queue/DMA descriptors, arms two transfers, resets    */
/* SPI + programs the handler, sets the state to 2 and calls WL_InitDriver.*/
/* ================================================================== */
void wifi_initTxEngine(int conn, u32 *param)
{
    int base = g_bp7_base;
    int j, blk, i;

    *(u32 *)(base + 0xc) = *param;
    *(u32 *)(base + 0x10) = *(u32 *)(conn + 0x24);
    *(u32 *)(base + 0x14) = *(u32 *)(conn + 0x28);
    *(u32 *)(base + 0x18) = 0;

    OS_InitMessageQueue(g_bp7_b8, g_bp7_c0, 2);
    OS_InitMessageQueue(g_bp7_c4, g_bp7_c8, 4);
    OS_InitMessageQueue(g_bp7_cc, g_bp7_d0, 4);
    OS_InitMessageQueue(g_bp7_d4, g_bp7_d8, 0x20);

    *(void **)(conn + 0x10) = g_bp7_b8;
    *(void **)(conn + 0x14) = g_bp7_c4;

    OS_InitMutex(g_bp7_dc);
    OS_CreateThread(g_bp7_e4, g_bp7_e8, 0, g_bp7_dc, g_bp7_e0, param[1]);
    OS_WakeupThreadDirect(g_bp7_e4);
    OS_CreateThread(g_bp7_f0, g_bp7_f4, 0, (u32)g_bp7_f8, (u32)g_bp7_ec, param[2]);
    OS_WakeupThreadDirect(g_bp7_f0);

    blk = g_bp7_fc;
    j = (int)g_bp7_b8;
    for (i = 0; i < 0x10; i++)
        *(u8 *)(j + i + blk) = 0;

    *(u32 *)(base + 0x2c) = 0;
    PXI_InitFifo();
    PXI_SetFifoRecvCallback(10, g_bp7_800);
    *(u32 *)(conn + 0x18) = 2;
    WL_InitDriver((void *)conn);
}

/* ================================================================== */
/* wm_postAbort  --  Original: WmspIndicateMlmeAuthenticate @ 0x02300A64               */
/* Posts a short message 0x80/0/0x13. ? "deauth"/abort notification.   */
/* ================================================================== */
void wm_postAbort(void)
{
    GuiWmMsg *m = (GuiWmMsg *)wm_allocMsgSlot();
    m->type = 0x80;
    m->sub  = 0;
    m->arg2 = 0x13;
    wm_postMsg();
}

/* ================================================================== */
/* wifiAdhoc_onLeave  --  Original: boot_handler @ 0x02300A84         */
/* Frame reception (type 7/9): looks the source MAC up in the 15-entry   */
/* table; if found clears it + posts an ACK (type 8), else posts         */
/* a refusal (type 0xc). ? peer-leave handling in AdHoc.                 */
/* ================================================================== */
void wifiAdhoc_onLeave(GuiRxFrame *frame)
{
    u16 bit;
    short *info;
    GuiWmMsg *m;
    u32 found;
    MacAddr src;
    int i, base;

    base = wifi_ctxRoot();
    info = (short *)**(u32 **)(base + g_bh_974);

    if (*info == 7 || *info == 9) {
        mac_byteSwapCopy(&src, &frame->addr1);
        found = 0;
        for (i = 0; i < 0xf; i++) {
            if (src.w[0] == *(short *)((int)info + g_bh_978 + i * 6) &&
                src.w[1] == *(short *)((int)info + g_bh_97c + i * 6) &&
                src.w[2] == *(short *)((int)info + g_bh_980 + i * 6)) {
                found = (i + 1U) & 0xffff;
                bit = (u16)(1 << ((i + 1U) & 0xff));
                *(u16 *)((int)info + g_bh_984) = *(u16 *)((int)info + g_bh_984) & ~bit;
                info[0x45] = info[0x45] & ~bit;
                *(u16 *)((int)info + g_bh_978 + i * 6) = 0;
                *(u16 *)((int)info + g_bh_97c + i * 6) = 0;
                *(u16 *)((int)info + g_bh_980 + i * 6) = 0;
                break;
            }
        }
        if (found != 0) {
            m = (GuiWmMsg *)wm_allocMsgSlot();
            m->type = 8;  m->sub = 0;  m->body[0] = 9;          /* body[0]=msg[4] */
            m->body[5] = frame->aid;                            /* msg[9] */
            m->body[4] = (short)found;                          /* msg[8] */
            mac_byteSwapCopy((MacAddr *)&m->body[1], &frame->addr1); /* msg[5..7] */
            wm_postMsg();
        }
    } else {
        m = (GuiWmMsg *)wm_allocMsgSlot();
        m->type = 0xc;  m->sub = 0;  m->body[0] = 9;            /* msg[4] */
        m->body[2] = frame->aid;                                /* msg[6] */
        m->body[1] = *(u16 *)((int)info + g_bh_988);            /* msg[5] */
        *(u16 *)((int)info + g_bh_98c) = 0;
        *(u16 *)((int)info + g_bh_990) = 0;
        wm_postMsg();
    }
}

/* ================================================================== */
/* wifiAdhoc_onJoin  --  Original: WmspIndicateMlmeAssociate @ 0x02300B94           */
/* Incoming association (index 1..15): if not connected, checks through  */
/* a WM command; otherwise records the peer MAC, updates the assoc mask */
/* and posts a message (type 8).                                        */
/* ================================================================== */
void wifiAdhoc_onJoin(GuiRxFrame *frame)
{
    int p1 = (int)frame;
    u16 idx16 = frame->aid;
    u32 idx = (u32)idx16;
    int ctx;
    GuiWmMsg *m;

    ctx = wifi_ctxRoot();
    ctx = **(int **)(ctx + g_bp8_a6c);

    if (idx != 0 && idx < 0x10) {
        if (*(s16 *)(ctx + 0xf4) == 0) {
            *g_bp8_cmd = 0x22;
            MIi_CpuCopy16((void *)(p1 + 0x10), g_bp8_a74, 6);
            ctx = wifi_ctxRoot();
            if (OS_SendMessage((void *)(ctx + 100), g_bp8_cmd, 0) == 0) {
                m = (GuiWmMsg *)wm_allocMsgSlot();
                m->type = 0x80;  m->sub = 8;  m->arg2 = 0x16;  m->arg3 = 0x22;
                wm_postMsg();
            }
        } else {
            mac_byteSwapCopy((MacAddr *)(ctx + g_bp8_a78 + (idx - 1) * 6), &frame->addr1);
            *(u16 *)(ctx + g_bp8_a7c) |= (u16)(1 << (idx & 0xff));
            MIi_CpuClear16(1, (void *)(ctx + g_bp8_a80 + idx * 0x10), 0x10);

            m = (GuiWmMsg *)wm_allocMsgSlot();
            m->type = 8;  m->sub = 0;  m->body[0] = 7;          /* msg[4] */
            mac_byteSwapCopy((MacAddr *)&m->body[1], &frame->addr1); /* msg[5..7] */
            m->body[4] = idx16;                                 /* msg[8] */
            MI_CpuCopy8((void *)(p1 + 0x22), &m->body[6], 0x18); /* msg[10..] */
            wm_postMsg();
        }
    }
}

/* ================================================================== */
/* wm_postMsg_0x12  --  Original: WmspIndicateMlmeReAssociate @ 0x02300CA8            */
/* ================================================================== */
void wm_postMsg_0x12(void)
{
    GuiWmMsg *m = (GuiWmMsg *)wm_allocMsgSlot();
    m->type = 0x80;  m->sub = 0;  m->arg2 = 0x12;
    wm_postMsg();
}

/* ================================================================== */
/* wm_postMsg_0x11  --  Original: WmspIndicateMlmeDisAssociate @ 0x02300CC8           */
/* ================================================================== */
void wm_postMsg_0x11(void)
{
    GuiWmMsg *m = (GuiWmMsg *)wm_allocMsgSlot();
    m->type = 0x80;  m->sub = 0;  m->arg2 = 0x11;
    wm_postMsg();
}

/* ================================================================== */
/* wm_sendModeCmd  --  Original: WmspIndicateMaFatalErr @ 0x02300CE8             */
/* Sends WM command 0x24 according to the current type (7/8/9/10);      */
/* on failure posts an error message 0x80/8/0x16/0x24. ? mode update.    */
/* ================================================================== */
void wm_sendModeCmd(void)
{
    short type;
    int ctx;
    int *pInfo;
    GuiWmMsg *m;

    ctx = wifi_ctxRoot();
    pInfo = *(int **)(ctx + g_bp9_b58);

    if (*(s16 *)(*pInfo + 0xde) != 1) {
        *g_bp9_b5c = 0x24;
        type = *(short *)*pInfo;
        if (type == 9 || type == 7)
            g_bp9_b5c[1] = g_bp9_b60;
        else if (type == 10 || type == 8)
            g_bp9_b5c[1] = 1;

        ctx = wifi_ctxRoot();
        if (OS_SendMessage((void *)(ctx + 100), g_bp9_b5c, 0) == 0) {
            m = (GuiWmMsg *)wm_allocMsgSlot();
            m->type = 0x80;  m->sub = 8;  m->arg2 = 0x16;  m->arg3 = 0x24;
            wm_postMsg();
        }
    }
}

/* ================================================================== */
/* wifi_onDataFrame  --  Original: WmspIndicateMaData @ 0x02300D64          */
/* Data reception: quality update, and if it is not our own              */
/* address, switches buffer, copies payload + 2 MACs, posts a 0x11 msg.  */
/* ================================================================== */
void wifi_onDataFrame(GuiRxFrame *frame)
{
    int p1 = (int)frame;
    int ctx, buf;
    GuiWmMsg *m;

    ctx = wifi_ctxRoot();
    buf = **(int **)(ctx + g_bp10_c04);
    wifi_ctxRoot();
    wifi_decodeRssiByte(frame->rssi);
    wifi_pushQualitySample(0 /* ? pushed byte not explicit */);
    *(u16 *)(buf + CONN_QUALITY) = (u16)wifi_avgLinkQuality();

    if (wifi_isOwnBssid(&frame->addr3) != 1) {
        *(u16 *)(buf + 0xae) ^= 1;
        buf = *(int *)(buf + (u32)*(u16 *)(buf + 0xae) * 4 + 0xb0);
        ctx = wifi_ctxRoot();
        MI_DmaCopy16(*(u32 *)(ctx + g_bp10_c08), (void *)(p1 + 0x10), (void *)buf,
                     (frame->aid + 0x2d) & 0xfffffffe);
        mac_byteSwapCopy((MacAddr *)(buf + 0x18), &frame->addr2);
        mac_byteSwapCopy((MacAddr *)(buf + 0x1e), &frame->addr3);

        m = (GuiWmMsg *)wm_allocMsgSlot();
        m->type = 0x11;  m->sub = 0;  m->arg2 = 0xf;
        *(int *)&m->body[0] = buf;          /* msg[4..5] = buffer pointer */
        wm_postMsg();
    }
}

/* ================================================================== */
/* wifi_onSupervision  --  Original: WmspIndicateMaMultiPollAck @ 0x02300E0C      */
/* End-of-period handler: time debounce (HW timer), timestamp            */
/* update, posts a connection-state message (type 0xe) and, when         */
/* requested, re-issues a WM command 0x26. ? keep-alive/supervision.     */
/* ================================================================== */
void wifi_onSupervision(GuiRxFrame *frame)
{
    int p1 = (int)frame;
    u16 v16;
    short prev94;
    int ctx;
    u32 saved;
    GuiWmMsg *m;
    u8  flag;
    int i, sysRes = 0;

    ctx = wifi_ctxRoot();
    ctx = **(int **)(ctx + g_bh2_dcc);
    if (*(int *)(ctx + CONN_ENABLED) == 0)
        return;

    if (*(s16 *)(p1 + 0xe) == 0) {
        i = 1;
        v16 = *g_hwTimerHi;
        if ((u32)*g_hwTimerLo < (u32)*g_hwTimerLo)   /* HW double read (see original) */
            v16 = *g_hwTimerHi;
        if ((int)(((((v16 & 0xf) << 0xc | (int)(u32)*g_hwTimerLo >> 4) -
                    (u32)*(u16 *)(ctx + CONN_TS_REF)) * 0x10000)) >> 0x10 < 1)
            return;
    } else {
        i = 0;
    }

    saved = OS_DisableInterrupts();
    if (*(s16 *)(ctx + CONN_F88) == 0) {
        OS_RestoreInterrupts(saved);
        return;
    }

    *(u16 *)(ctx + CONN_F88) = 0;
    prev94 = *(short *)(ctx + CONN_F94);
    OS_CancelAlarm((void *)(ctx + CONN_TIMER));
    OS_RestoreInterrupts(saved);

    flag = 1;
    if (*(s16 *)(ctx + CONN_F90) != 0 &&
        (i != 0 ||
         ((u32)*(u16 *)(p1 + 0x3e) & (1 << (*(u16 *)(ctx + g_bh2_dd8) & 0xff))) == 0))
        flag = 0;
    if (*(s16 *)(ctx + CONN_F90) != 0)
        *(u16 *)(ctx + CONN_F90) = 0;
    if (*(s16 *)(ctx + CONN_F92) != 0) {
        *(u16 *)(ctx + CONN_F92) = 0;
        sysRes = WMSP_FlushSendQueue(i, flag);
    }

    m = (GuiWmMsg *)wm_allocMsgSlot();
    m->type = 0xe;
    if (prev94 == 0)
        m->sub = 0xd;
    else if (i == 0)
        m->sub = (((u32)*(u16 *)(p1 + 0x3e) &
                   (1 << (*(u16 *)(ctx + g_bh2_dd8) & 0xff))) == 0) ? 0 : 0xf;
    else
        m->sub = 9;
    m->arg2 = 0xd;
    *(u32 *)&m->body[0] = 0;            /* msg[4..5] */
    if (i == 0) {
        m->body[2] = *(u16 *)(p1 + 0x1c);     /* msg[6] */
        m->body[3] = *(u16 *)(p1 + 0x1e);     /* msg[7] */
        mac_byteSwapCopy((MacAddr *)&m->body[4], (MacAddr *)(p1 + 0x28)); /* msg[8..a] */
        mac_byteSwapCopy((MacAddr *)&m->body[7], (MacAddr *)(p1 + 0x2e)); /* msg[b..d] */
        m->body[10] = *(u16 *)(p1 + 0x3a);    /* msg[e] */
        m->body[11] = *(u16 *)(p1 + 0x3c);    /* msg[f] */
        m->body[12] = *(u16 *)(p1 + 0x3e);    /* msg[10] */
    }
    wm_postMsg();

    if (prev94 != 0) {
        if (sysRes == 1 || *(s16 *)(ctx + 0x38) == 0) {
            int b = wifi_ctxRoot();
            *g_bh2_ddc = 0x26;
            *(u16 *)(ctx + 0x38) = 0;
            *(u16 *)(ctx + 0x3a) = 0;
            *(u16 *)(ctx + 0x8c) = 0;
            if (OS_SendMessage((void *)(b + 100), 0, 0) == 0 &&
                *(int *)(b + g_bh2_dcc) != 0) {
                m = (GuiWmMsg *)wm_allocMsgSlot();
                m->type = 0x80;  m->sub = 8;  m->arg2 = 0x16;  m->arg3 = 0x26;
                wm_postMsg();
            }
        } else {
            *(u16 *)(ctx + 0x38) = 0;
            *(u16 *)(ctx + 0x3a) = 1;
            *(u16 *)(ctx + 0x8c) = 0;
        }
    }
}

/* ================================================================== */
/* wifi_onBeaconReceived  --  Original: WmspIndicateMaMultiPoll @ 0x02301084   */
/* Beacon received: quality update, buffer switch, frame copy, recompute */
/* timing, updates association/scan flags, posts one or more 0xe msgs,  */
/* and chains the next step (wm_buildBeacon_alt / WMSP_ParsePortPacket).       */
/* ================================================================== */
void wifi_onBeaconReceived(GuiRxFrame *frame)
{
    int p1 = (int)frame;
    short prev92;
    int ctx, ctx2;
    u32 saved, div;
    GuiWmMsg *m;
    int buf;
    BOOL had88, bVar10, bVar11, bVar12;

    ctx = wifi_ctxRoot();
    ctx = **(int **)(ctx + g_bh3_08c);
    wifi_decodeRssiByte(frame->rssi);
    wifi_pushQualitySample(0 /* ? byte not explicit */);
    *(u16 *)(ctx + CONN_QUALITY) = (u16)wifi_avgLinkQuality();

    if (*(int *)(ctx + CONN_ENABLED) == 0)
        return;

    if (*(s16 *)(ctx + CONN_RETRY_PH) == 1)
        *(u16 *)(ctx + CONN_RETRY_PH) = 0;

    prev92 = *(short *)(ctx + CONN_F92);
    *(u16 *)(ctx + CONN_RXBUF_TGL) ^= 1;
    buf = *(int *)(ctx + (u32)*(u16 *)(ctx + CONN_RXBUF_TGL) * 4 + CONN_RXBUF_PTR);
    ctx2 = wifi_ctxRoot();
    MI_DmaCopy16(*(u32 *)(ctx2 + g_bh3_090), (void *)(p1 + 0x10), (void *)buf,
                 *(u16 *)(ctx + CONN_RXBUF_LEN));

    saved = OS_DisableInterrupts();
    had88 = (*(s16 *)(ctx + CONN_F88) == 1);
    if (had88)
        OS_CancelAlarm((void *)(ctx + CONN_TIMER));
    *(u16 *)(ctx + CONN_F88) = 1;
    *(u16 *)(ctx + CONN_TS_REF) = *(u16 *)(buf + 10);

    bVar10 = ((u32)*(u16 *)(buf + 0x2e) & (1 << (*(u16 *)(ctx + g_bh3_094) & 0xff))) != 0;
    *(u16 *)(ctx + CONN_F94) = (u16)bVar10;

    div = (u32)_s32_div_f(/* g_bh3_098 * (...) * 0x10, 0x40 */);
    {
        int r = (int)_s32_div_f(/* div, g_bh3_09c */);
        (void)div;   /* ? exact flow of _s32_div_f not reconstructed */
        OS_SetAlarm((void *)(ctx + CONN_TIMER), r, r >> 0x1f, g_bh3_0a0, 0);
    }

    bVar11 = (*(u16 *)(p1 + 0x18) & g_bh3_0a4) == g_bh3_0a4;
    bVar12 = (*(u16 *)(p1 + 0x18) & g_bh3_0a8) == g_bh3_0a8;
    if (bVar11)
        *(u16 *)(ctx + CONN_F8E) = 0;
    *(u16 *)(ctx + CONN_F92) = (u16)bVar11;
    *(u16 *)(ctx + CONN_F90) = (u16)bVar12;
    OS_RestoreInterrupts(saved);

    if (had88) {
        if (prev92 == 1)
            WMSP_FlushSendQueue(1, 0);
        m = (GuiWmMsg *)wm_allocMsgSlot();
        m->type = 0xe;  m->sub = 9;  m->arg2 = 0xd;
        *(u32 *)&m->body[0] = 0;
        wm_postMsg();
    }

    mac_byteSwapCopy((MacAddr *)(buf + 0x18), &frame->addr2);
    mac_byteSwapCopy((MacAddr *)(buf + 0x18), &frame->addr3);

    if (*(u16 *)(buf + 6) < 2) {
        *(u16 *)(buf + 6) = 0;
        *(u16 *)(ctx + 0x38) = 0;
        m = (GuiWmMsg *)wm_allocMsgSlot();
        m->type = 0xe;  m->sub = bVar10 ? 0xe : 0xd;  m->arg2 = 0xc;
        *(int *)&m->body[0] = buf;
        wm_postMsg();
        wm_buildBeacon_alt(0, 0);
    } else {
        *(u16 *)(buf + 6) -= 2;
        *(u16 *)(ctx + 0x38) = (u16)((*(u16 *)(buf + 0x30) & g_bh3_0ac) != 0);
        m = (GuiWmMsg *)wm_allocMsgSlot();
        m->type = 0xe;  m->sub = bVar10 ? 0 : 0xd;  m->arg2 = 0xc;
        *(int *)&m->body[0] = buf;
        wm_postMsg();
        if (*(s16 *)(buf + 6) != 0) {
            WMSP_ParsePortPacket(0, *(u16 *)(buf + 0x30), (void *)(buf + 0x32),
                          *(s16 *)(buf + 6), (void *)buf);
            wm_buildBeacon_alt(0, 0);
        }
    }
}

/*
 * NOTE: OS_SendMessage (thunk_OS_SendMessage -> 0x037FE300) returns an int status
 * (WM command send). Exact signature to confirm in Ghidra.
 */
