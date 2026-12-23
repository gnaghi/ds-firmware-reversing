/*
 * wifi_rxtx.c  --  WiFi: TX/RX/MP interrupt handlers (Mitsumi WL driver), ARM7
 *
 * Behaviour reference: kameware/docs/spec/09_wifi.md sections 9.4.4 (MAC work-arounds),
 * 9.5.3 (RX ring), 9.8 (interrupt handling) and 9.13.3 (corrections).
 *
 * Function names follow the Ghidra export: the previous names of this file
 * were shifted by one entry (spec 09 section 9.13.3). Calls formerly named
 * arm9_ipc_* are linker veneers to Part 4 WL driver code (fw_wifi.h).
 *
 * Several handlers still read their registers and work-area offsets through
 * DAT_ pool externs (decompiler-shaped bodies); they are kept as-is where
 * the spec gives no more detail.
 */

#include "fw_os.h"
#include "fw_hw.h"
#include "fw_wifi.h"

/* MAC registers (offsets from 0x04808000, spec 09 section 9.2.2). */
#define MREG(offset)          (*(vu16 *)(0x04808000 + (offset)))
#define MREG_MDP_CONFIG       0x030
#define MREG_WEP_CONFIG       0x032
#define MREG_RXBUF_STR        0x050
#define MREG_RXBUF_END        0x052
#define MREG_RXBUF_CUR        0x054
#define MREG_RXBUF_WCUR       0x056
#define MREG_RXBUF_BNR        0x05A
#define MREG_TSF0             0x0F8
#define MREG_TSF1             0x0FA

#define MAC_RAM_BASE_LOW16    0x4000      /* low 16 bits of 0x04804000      */
#define MDP_CONFIG_RUNNING    0x8001
#define WEP_CONFIG_ON         0x8000

/* MAC work-around flags (calibration 0x3E, spec 09 section 9.4.4). */
#define WL_MACBUG_DIFF_CURR          0x01
#define WL_MACBUG_WEP                0x08
#define WL_MACBUG_TXMP_AFTER_MPEND   0x10
#define WL_MACBUG_RESPONSE_COUNTER   0x40

/* Station state used by the carrier-suppression test mode. */
#define WL_STA_TEST_SIGNAL    0x12

/* WL task IDs and priorities (spec 09 section 9.9). */
#define TASK_PRIORITY_CRITICAL  0
#define TASK_ID_BEACON_SENT     0x08
#define TASK_ID_TX_END          0x0E
#define TASK_ID_RX_END          0x0F
#define TASK_ID_MP_END          0x10
#define TASK_ID_PARENT_TBTT_TXQ 0x14

/* Fatal error raised when a key was sent but no MP was received. */
#define WL_FATAL_KEY_WITHOUT_MP 0x20

/* MP-end call origin (WlIntrMpEnd argument). */
#define MPEND_FROM_TIMER   0
#define MPEND_FROM_IRQ     1
#define MPEND_FROM_TXEND   2

/* ================================================================== */
/* WlIntrTxErr  --  Original @ 0x037fc384 (named WlIntrTxEnd before)   */
/* TXERR (ISR bit 3): acknowledges, toggles the antenna when diversity */
/* applies, then for each TX queue whose frame is complete clears it   */
/* and re-arms the WEP engine (MREG_WEP_CONFIG written 0 then 0x8000). */
/* ================================================================== */
extern int   *g_wlManPtr_txerr;  /* DAT_037fc438 : &wlMan                                */
extern u32    g_txStatusOfs;     /* DAT_037fc43c : offset MREG_TXSTATUS                  */
extern vu16  *g_diversityFlag;   /* DAT_037fc440 : diversity config flag (bit0)          */
extern vu16  *g_antennaSel;      /* DAT_037fc444 : antenna select (toggle bit0)          */
extern u32    g_macBugFlagsOfs;  /* DAT_037fc448 : work-around flags offset (WEP: bit3)  */
extern u32    g_txCountersOfs;   /* DAT_037fc44c : TxCtrl counters offset                */
extern u32    g_txqEntryBase;    /* DAT_037fc450 : TXQ entry table offset (3 x 0x14)     */
extern u16    g_txqEntryMask;    /* DAT_037fc458 : TXQ entry state mask                  */

void WlIntrTxErr(void)
{
    int  wlMan;
    int  counters;
    int  txqTable;
    u32  queue;

    MREG(0x010) = 8;                          /* ISR: TXERR */
    if (((*(u16 *)(*g_wlManPtr_txerr + g_txStatusOfs) & 0x1f) >> 4 != 0) &&
        ((*g_diversityFlag & 1) == 0)) {
        *g_antennaSel ^= 1;                   /* change antenna */
    }

    wlMan = *g_wlManPtr_txerr;
    if ((*(u16 *)(wlMan + g_macBugFlagsOfs) & WL_MACBUG_WEP) == 0)
        return;

    counters = wlMan + g_txCountersOfs;
    txqTable = wlMan + g_txqEntryBase;
    for (queue = 0; queue < 3; queue++) {
        int    entry = txqTable + queue * 0x14;
        int    frame;
        short *trailer;

        if (*(short *)entry == 0)
            continue;
        frame = *(int *)(entry + 8);
        if ((*(u16 *)(frame + 0xc) & g_txqEntryMask) == 0)
            continue;
        if ((*(u16 *)(frame + 4) & 0xff) == 0)
            continue;
        trailer = (short *)((frame + (u32)*(u16 *)(frame + 10) + 5) & 0xfffffffe);
        if (trailer[0] != 0 || trailer[1] != 0)
            continue;

        *(u16 *)(frame + 4) = 0;
        MREG(MREG_WEP_CONFIG) = 0;
        MREG(MREG_WEP_CONFIG) = WEP_CONFIG_ON;
        *(short *)(counters + 0xba) += 1;
    }
}

/* ================================================================== */
/* WlIntrRxCntup  --  Original @ 0x037fc460 (named WlIntrMpEnd before) */
/* RXCNTUP (ISR bit 2): counter-up events.                             */
/*  - WEP work-around: ICV-OK event while a TX frame is pending; resets */
/*    the TX queues when no polled reply is outstanding, else counts   */
/*    retries (reset after 0xC).                                       */
/*  - DIFF_CURR work-around: on counter bits 0x60, if RXBUF_CUR lies   */
/*    outside the RX ring, reload RXBUF_WCUR from RXBUF_BNR and set    */
/*    MDP_CONFIG = 0x8001; then check the TX buffers.                  */
/* ================================================================== */
extern int   *g_wlManPtr_cntup;  /* DAT_037fc55c : &wlMan                                 */
extern u32    g_cntupCtrlOfs;    /* DAT_037fc560 : retry counter block offset             */
extern u32    g_cntupFrameOfs;   /* DAT_037fc564 : pending TX frame state offset          */
extern vu16  *g_cntupIsrReg;     /* DAT_037fc56c : counter-up status (MREG_CNTUP_ISR, inferred) */
extern vu16  *g_pollMapReg;      /* DAT_037fc574 : poll map register                      */
extern vu16  *g_mpResetFlag;     /* DAT_037fc578 : reset-inhibit flag (bit0)              */
extern vu16  *g_txqResetReg;     /* DAT_037fc57c : MREG_TXQ_RESET                         */
extern u16    g_txqResetVal;     /* DAT_037fc580 : reset value                            */
extern u32    g_mpRstCntOfs;     /* DAT_037fc584 : reset counter offset                   */

#define CNTUP_DIFF_CURR_EVENTS  0x60

void WlIntrRxCntup(void)
{
    int    wlMan       = *g_wlManPtr_cntup;
    int    retryBlock  = wlMan + g_cntupCtrlOfs;
    short *frameState  = (short *)(wlMan + g_cntupFrameOfs);
    u16    macBugFlags = *(u16 *)(wlMan + g_macBugFlagsOfs);
    u16    events;

    MREG(0x010) = 4;                          /* ISR: RXCNTUP */
    events = *g_cntupIsrReg;

    if ((macBugFlags & WL_MACBUG_WEP) && (events & g_cntupFrameOfs)) {
        u16 pollMap = *g_pollMapReg;

        if (((pollMap & 1) == 0 || frameState[0] == 0) &&
            ((pollMap & 4) == 0 || frameState[10] == 0) &&
            ((pollMap & 8) == 0 || frameState[0x14] == 0) &&
            (*g_mpResetFlag & 1) == 0) {
            *g_txqResetReg = 0;
            *g_txqResetReg = g_txqResetVal;
            *(u16 *)(retryBlock + 2) = 0;
        } else {
            u16 retries = *(u16 *)(retryBlock + 2);

            *(u16 *)(retryBlock + 2) = retries + 1;
            if (retries > 0xc) {
                *(u16 *)(retryBlock + 2) = 0;
                *g_txqResetReg = 0;
                *g_txqResetReg = g_txqResetVal;
                *(short *)(wlMan + g_mpRstCntOfs) += 1;
            }
        }
    }

    if ((macBugFlags & WL_MACBUG_DIFF_CURR) && (events & CNTUP_DIFF_CURR_EVENTS)) {
        u16 ringFirst = (u16)((MREG(MREG_RXBUF_STR) - MAC_RAM_BASE_LOW16) / 2);
        u16 ringLimit = (u16)((MREG(MREG_RXBUF_END) - MAC_RAM_BASE_LOW16) / 2);
        u16 writePointer = MREG(MREG_RXBUF_CUR);

        if (writePointer < ringFirst || writePointer >= ringLimit) {
            MREG(MREG_RXBUF_WCUR) = MREG(MREG_RXBUF_BNR);
            MREG(MREG_MDP_CONFIG) = MDP_CONFIG_RUNNING;
        }
        WCheckTxBuf();
    }
}

/* ================================================================== */
/* WlIntrTxEnd  --  Original @ 0x037fc5d0 (named WlIntrRxEnd before)   */
/* TXEND (ISR bit 1): classifies what was sent (beacon / MP / data),   */
/* handles diversity and the MP reset, then posts the TX-end task.     */
/* ================================================================== */
extern int   *g_wlManPtr_txend;  /* DAT_037fc748 : &wlMan                                  */
extern u32    g_txendWorkOfs;    /* DAT_037fc74c : Work/TxCtrl offset                      */
extern u32    g_staStateOfs;     /* DAT_037fc754 : station state offset                    */
extern vu16  *g_txCurrReg;       /* DAT_037fc758 : MREG_TXQ_CURR (queue being sent)        */
extern u32    g_txCurrMask;      /* DAT_037fc75c : sent-queue mask                         */
extern u32    g_txCurrBeacon;    /* DAT_037fc760 : "beacon" code                           */
extern u32    g_txCurrMp;        /* DAT_037fc764 : "MP" code                               */
extern u32    g_txCurrData;      /* DAT_037fc768 : "data" code                             */
extern u32    g_beaconSentCntOfs;/* DAT_037fc76c : beacon-sent counter offset              */
extern vu16  *g_mpAckReg;        /* DAT_037fc770 : MP register (writes 2)                  */
extern u32    g_txStatusOfs2;    /* DAT_037fc774 : MREG_TXSTATUS offset (data diversity)   */
extern vu16  *g_diversityFlag_tx;/* DAT_037fc778 : diversity flag (bit0)                   */
extern vu16  *g_antennaSel_tx;   /* DAT_037fc77c : antenna select (toggle)                 */
extern vu16  *g_txModeFlag;      /* DAT_037fc784 : mode flag (bit1)                        */
extern vu16  *g_mpResetReg0;     /* DAT_037fc788 : MP reset register                       */
extern vu16  *g_mpResetReg1;     /* DAT_037fc78c : MP reset register (=0)                  */
extern u32    g_mpEndIsrMask;    /* DAT_037fc790 : ISR mask (MPEND pending)                */
extern vu16  *g_txFinalReg;      /* DAT_037fc794 : final register (=2)                     */

void WlIntrTxEnd(void)
{
    int wlMan = *g_wlManPtr_txend;
    int work  = wlMan + g_txendWorkOfs;
    u32 sentQueue;

    MREG(0x010) = 2;                          /* ISR: TXEND */
    if (*(short *)(wlMan + g_staStateOfs) == WL_STA_TEST_SIGNAL) {
        IntrCarrierSuppresionSignal();
        return;
    }

    sentQueue = *g_txCurrReg & g_txCurrMask;
    if (sentQueue == g_txCurrBeacon) {
        if ((*(u32 *)(work + 0x8c) & 2) != 0)
            SetParentTbttTxq();
        *(int *)(wlMan + g_beaconSentCntOfs) += 1;
        AddTask(TASK_PRIORITY_CRITICAL, TASK_ID_BEACON_SENT);
    } else if (sentQueue == g_txCurrMp) {
        if (*(u16 *)(work + 0x9e) <= (*(u16 *)(*(int *)(work + 0x44) + 4) & 0xff)) {
            *g_mpAckReg = 2;
            *(short *)(work + 0xaa) += 1;
        }
        *(short *)(*(int *)(work + 0x90) + 0x18) += 1;
    } else if (sentQueue == g_txCurrData) {
        u32 retryBits = (u32)*(u16 *)(*(int *)(work + 0x44) + 2);
        u32 childMap  = (u32)*(u16 *)(work + 0x98);
        int counter   = *(int *)(work + 0x90) + 0x1a;

        if (retryBits > 1 && ((*(u16 *)(wlMan + g_txStatusOfs2) & 0x1f) >> 4 != 0) &&
            (*g_diversityFlag_tx & 1) == 0) {
            *g_antennaSel_tx ^= 1;
        }
        if ((*(u16 *)(wlMan + g_macBugFlagsOfs) & WL_MACBUG_RESPONSE_COUNTER) != 0) {
            while (retryBits > 1) {
                retryBits >>= 1;
                if (retryBits & 1)
                    *(short *)(counter + 6) += 1;
                childMap >>= 1;
                if (childMap & 1)
                    counter += (u32)*(u16 *)(*(int *)(work + 0x90) + 0x16);
            }
        }
    }

    if (sentQueue != g_txCurrMp && (*g_txModeFlag & 2) == 0) {
        if (*(short *)(work + 0x3c) != 0) {
            /* MP reset, then the MP-end processing with its work-around. */
            *g_mpResetReg0 = 2;
            *g_mpResetReg1 = 0;
            if ((MREG(0x010) & g_mpEndIsrMask) == 0)
                WlIntrMpEnd(MPEND_FROM_TXEND);
            else
                *(short *)(work + 0xae) += 1;
            *(short *)(work + 0xac) += 1;
        }
        *g_txFinalReg = 2;
    }
    AddTask(TASK_PRIORITY_CRITICAL, TASK_ID_TX_END);
}

/* ================================================================== */
/* WlIntrRxEnd  --  Original @ 0x037fc7a8 (named WlIntrRxEndTask       */
/* before). RXEND (ISR bit 0), spec 09 section 9.5.3: for each new     */
/* frame between the software pointer and RXBUF_CUR, stamp the receive */
/* time (TSF bits 4..19, TSF read twice to avoid a carry race), merge  */
/* the ICV error bit, reject lengths above the maximum, write the next */
/* boundary into the frame header; then post the RX-end task.          */
/* ================================================================== */
extern int   *g_wlManPtr_rx;     /* DAT_037fc944 : &wlMan                                  */
extern u32    g_rxWorkOfs;       /* DAT_037fc948 : Work offset                             */
extern u32    g_rxCtrlOfs;       /* DAT_037fc94c : RxCtrl offset                           */
extern vu16  *g_rxBusyReg;       /* DAT_037fc954 : handler state register (=1)             */
extern u32    g_macRxBase;       /* DAT_037fc964 : RX frame RAM base (bytes)               */
extern u16    g_icvErrMask;      /* DAT_037fc968 : RXSTS_ICV_ERR mask                      */
extern u32    g_rxBufEndHalf;    /* DAT_037fc96c : ring end, halfword index                */
extern u32    g_maxFrameLen;     /* DAT_037fc970 : maximum MPDU length (2348)              */
extern u16    g_rxStatusErr;     /* DAT_037fc974 : error status (0xFFFF)                   */
extern u32    g_rxBufEndByte;    /* DAT_037fc978 : RX buffer end (bytes)                   */
extern u16    g_rxStatusErrMask; /* DAT_037fc97c : 0x7C00 mask (invalid status)            */
extern u32    g_rxLengthLimit;   /* DAT_037fc980 : 0x0FFF limit on the next length         */
extern u32    g_rxMpCountOfs;    /* DAT_037fc984 : received-MP counter offset              */
extern vu16  *g_rxTaskTailReg;   /* DAT_037fc988 : task tail (compared to RXBUF_CUR)       */

#define RX_TYPE_MP        0xC
#define RX_RATE_1MBPS     0x0A
#define RX_RATE_2MBPS     0x14

/* Receive time = TSF bits 4..19 from a consistent (TSF0, TSF1) pair. */
static u16 WlReadRxTimeStamp(void)
{
    u16 low1  = MREG(MREG_TSF0);
    u16 high1 = MREG(MREG_TSF1);
    u16 low2  = MREG(MREG_TSF0);
    u16 high2 = MREG(MREG_TSF1);

    if (low2 < low1)                   /* low word wrapped between the reads */
        return (u16)((low2 >> 4) | (high2 << 12));
    return (u16)((low1 >> 4) | (high1 << 12));
}

void WlIntrRxEnd(void)
{
    int wlMan   = *g_wlManPtr_rx;
    int work    = wlMan + g_rxWorkOfs;
    int rxCtrl  = wlMan + g_rxCtrlOfs;
    u16 macBugFlags = *(u16 *)(wlMan + g_macBugFlagsOfs);

    *g_rxBusyReg = 1;
    for (;;) {
        u32  readPointer  = (u32)*(u16 *)(rxCtrl + 4);
        u16  writePointer = MREG(MREG_RXBUF_CUR);
        u16 *status, *nextBoundary, *timeStamp, *length;
        u32  frameLength, next;

        if (readPointer == writePointer)
            break;

        status       = (u16 *)(readPointer * 2 + g_macRxBase);
        nextBoundary = (u16 *)AdjustRingPointer((u32)(status + 1));
        timeStamp    = (u16 *)AdjustRingPointer((u32)(nextBoundary + 1));
        length       = (u16 *)AdjustRingPointer((u32)(timeStamp + 2));

        *status |= (u16)((*nextBoundary << 1) & g_icvErrMask);
        *timeStamp = WlReadRxTimeStamp();
        frameLength = *length;
        next = ((frameLength + readPointer * 2 + 0xf) >> 2) * 2;
        if (next >= g_rxBufEndHalf)
            next -= *(u16 *)(work + 0x9a) >> 1;

        if (frameLength > g_maxFrameLen) {
            *status = g_rxStatusErr;
            *(short *)(work + 0xb4) += 1;
            next = writePointer;
        } else if ((macBugFlags & WL_MACBUG_DIFF_CURR) && next != writePointer) {
            /* Validate the next frame header before advancing. */
            u32 nextAddress = next * 2 + g_macRxBase;
            u16 nextRate;

            if (nextAddress < g_rxBufEndByte)
                nextRate = *(u16 *)(nextAddress + 6) & 0xff;
            else
                nextRate = *(u16 *)((nextAddress - *(u16 *)(work + 0x9a)) + 6);
            if ((*(u16 *)nextAddress & g_rxStatusErrMask) != 0 ||
                (nextRate != RX_RATE_1MBPS && nextRate != RX_RATE_2MBPS) ||
                frameLength > g_rxLengthLimit) {
                *(short *)(work + 0xb4) += 1;
                *status = g_rxStatusErr;
                *(u16 *)(rxCtrl + 4) = writePointer;     /* resynchronise */
                *nextBoundary = writePointer;
                break;
            }
        }
        if ((*status & 0xf) == RX_TYPE_MP && CheckKeyTxEnd() == 0)
            *(int *)(wlMan + g_rxMpCountOfs) += 1;
        *(u16 *)(rxCtrl + 4) = (u16)next;
        *nextBoundary = (u16)next;
    }

    if (macBugFlags & WL_MACBUG_DIFF_CURR) {
        /* Key sent but no MP received: fatal error. */
        u16 writePointer = MREG(MREG_RXBUF_CUR);

        if (CheckKeyTxEnd() != 0 && writePointer == MREG(MREG_RXBUF_CUR))
            SetFatalErr(WL_FATAL_KEY_WITHOUT_MP);
    }
    if (*g_rxTaskTailReg != MREG(MREG_RXBUF_CUR))
        AddTask(TASK_PRIORITY_CRITICAL, TASK_ID_RX_END);
}

/* ================================================================== */
/* WlIntrMpEnd  --  Original @ 0x037fc99c (named Wl_SendMpReply)       */
/* MP-end processing; flag: 0 from the work-around timer (MacBugTxMp), */
/* 1 from the MPEND interrupt, 2 from WlIntrTxEnd. With the            */
/* TXMP_AFTER_MPEND work-around and the MAC still busy (flag != 0),    */
/* the end processing is retried after the computed MP time;           */
/* otherwise the MP-end task is posted (critical priority).            */
/* ================================================================== */
extern int   *g_wlManPtr_mpend;  /* DAT_037fca28 : &wlMan                                  */
extern u32    g_mpendWorkOfs;    /* DAT_037fca2c : Work offset                             */
extern u16    g_mpendRegVal;     /* DAT_037fca30 : value written on entry                  */
extern vu16  *g_mpendReg;        /* DAT_037fca34 : register written on entry               */
extern vu16  *g_mpendNullKeyRes; /* DAT_037fca3c : Config.NullKeyRes (==0)                 */
extern vu16  *g_mpendMacState;   /* DAT_037fca40 : MAC state (3 = TX, 5 = wait)            */
extern u32    g_mpendRetryCntOfs;/* DAT_037fca48 : work-around counter offset              */

#define MAC_STATE_TX     3
#define MAC_STATE_WAIT   5

void WlIntrMpEnd(u32 flag)
{
    int wlMan = *g_wlManPtr_mpend;
    int work  = wlMan + g_mpendWorkOfs;

    *g_mpendReg = g_mpendRegVal;
    if (*(short *)(work + 0x3c) == 0)
        return;

    if ((*(u16 *)(wlMan + g_macBugFlagsOfs) & WL_MACBUG_TXMP_AFTER_MPEND) != 0 &&
        flag != MPEND_FROM_TIMER &&
        (*g_mpendMacState == MAC_STATE_TX || *g_mpendMacState == MAC_STATE_WAIT) &&
        *g_mpendNullKeyRes == 0) {
        int mpFrame = *(int *)(work + 0x44);
        u32 polledChildren = 0;
        u32 pollMap;
        u32 mpTime;

        for (pollMap = (u32)*(u16 *)(mpFrame + 2); pollMap != 0; pollMap >>= 1)
            polledChildren += pollMap & 1;
        mpTime = ((u32)*(u16 *)(mpFrame + 10) * 4 +
                  (*(u16 *)(mpFrame + 0x24) + 10) * polledChildren + 0xc0) & 0xffff;
        SetupUsTimeOut(mpTime, MacBugTxMp);
        *(short *)(wlMan + g_mpendRetryCntOfs) += 1;
        return;
    }
    AddTask(TASK_PRIORITY_CRITICAL, TASK_ID_MP_END);
}

/* ================================================================== */
/* SetParentTbttTxq  --  Original @ 0x037fccc0 (named Wl_FlushTxQueues)*/
/* Resets the priority of TX queues 1 and 0, clears the heads of empty */
/* queues, posts the TX-end task if one is still busy, then the parent */
/* TBTT TX-queue task.                                                 */
/* ================================================================== */
extern int   *g_wlManPtr_tbttq;  /* DAT_037fcd18 : &wlMan                                  */
extern u32    g_tbttqTxOfs;      /* DAT_037fcd1c : TX structures offset                    */

void SetParentTbttTxq(void)
{
    u16  *txCtrl = (u16 *)(*g_wlManPtr_tbttq + g_tbttqTxOfs);
    short queue1Busy, queue0Busy;

    ResetTxqPri(1);
    ResetTxqPri(0);
    queue1Busy = **(short **)(txCtrl + 0xe);
    if (queue1Busy == 0)
        txCtrl[10] = 0;
    queue0Busy = **(short **)(txCtrl + 4);
    if (queue0Busy == 0)
        txCtrl[0] = 0;
    if (queue0Busy != 0 || queue1Busy != 0)
        AddTask(TASK_PRIORITY_CRITICAL, TASK_ID_TX_END);
    AddTask(TASK_PRIORITY_CRITICAL, TASK_ID_PARENT_TBTT_TXQ);
}

/* ================================================================== */
/* MacBugTxMp  --  Original @ 0x037fcd30 (named Wl_PollAndSendMpReply) */
/* TXMP_AFTER_MPEND timer callback: with the wireless IRQ masked,      */
/* pulses a MAC register and waits (100 polls max) for a state change, */
/* then runs the MP-end processing (flag 0).                           */
/* ================================================================== */
extern u32    g_mpBugIrqMask;    /* DAT_037fcd6c : IRQ mask (OS_DisableIrqMask)            */
extern short *g_mpBugStateReg;   /* DAT_037fcd70 : watched state register                  */
extern u16    g_mpBugArmVal;     /* DAT_037fcd74 : value to write (arming)                 */
extern vu16  *g_mpBugArmReg;     /* DAT_037fcd78 : armed register (then reset to 0)        */

void MacBugTxMp(void)
{
    u32   savedIrq = OS_DisableIrqMask(g_mpBugIrqMask);
    short initialState = *g_mpBugStateReg;
    int   polls = 100;

    *g_mpBugArmReg = g_mpBugArmVal;
    while (polls != 0 && initialState == *g_mpBugStateReg)
        polls--;
    *g_mpBugArmReg = 0;
    WlIntrMpEnd(MPEND_FROM_TIMER);
    OS_EnableIrqMask(savedIrq);
}

/* ================================================================== */
/* AdjustRingPointer  --  Original @ 0x037fcd7c                        */
/* Wraps an address within the RX ring (subtracts the ring size when   */
/* past the end).                                                      */
/* ================================================================== */
extern u32    g_ringWrapLimit;   /* DAT_037fcd90 : wrap threshold (ring end, bytes)        */
extern int   *g_wlManPtr_ring;   /* DAT_037fcd94 : &wlMan                                  */
extern u32    g_ringSizeOfs;     /* DAT_037fcd98 : Ofst.RxBuf.Size offset                  */

u32 AdjustRingPointer(u32 offset)
{
    if (offset >= g_ringWrapLimit)
        offset -= *(u16 *)(*g_wlManPtr_ring + g_ringSizeOfs);
    return offset;
}

/* ================================================================== */
/* CheckKeyTxEnd  --  Original @ 0x037fcd9c (named Wl_RxCheckPending)  */
/* Returns 1 when either child key (reply) frame is still pending.     */
/* ================================================================== */
extern int   *g_wlManPtr_key;    /* DAT_037fcdd0 : &wlMan                                  */
extern u32    g_keyQueuesOfs;    /* DAT_037fcdd4 : key queues base offset                  */

u32 CheckKeyTxEnd(void)
{
    int keyQueues = *g_wlManPtr_key + g_keyQueuesOfs;

    if (CheckKeyTxEndMain(keyQueues + 0x50) != 0)
        return 1;
    if (CheckKeyTxEndMain(keyQueues + 100) != 0)
        return 1;
    return 0;
}

/* ================================================================== */
/* WlIntrTxBeaconTask  --  Original @ 0x037fcde8 (named Wl_RxNotifyArm9)*/
/* Beacon-sent task: refreshes the game-info element when requested,   */
/* and issues the beacon-sent indication when enabled.                 */
/* ================================================================== */
extern int   *g_wlManPtr_bcn;    /* DAT_037fce18 : &wlMan                                  */
extern u32    g_gameInfoDirtyOfs;/* DAT_037fce1c : game-info update flag offset            */
extern u32    g_beaconIndOfs;    /* DAT_037fce20 : beacon indication flags offset (bit 6)  */

void WlIntrTxBeaconTask(void)
{
    int wlMan = *g_wlManPtr_bcn;

    if (*(short *)(wlMan + g_gameInfoDirtyOfs) != 0)
        UpdateGameInfoElement();
    if ((*(u16 *)(wlMan + g_beaconIndOfs) & 0x7f) >> 6 != 0)
        MLME_IssueBeaconSendIndication();
}
