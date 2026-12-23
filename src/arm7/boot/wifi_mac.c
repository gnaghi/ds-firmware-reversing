/*
 * wifi_mac.c  --  WiFi MAC: start-up, power states and
 *                 MAC interrupt dispatch (ARM7, Part 2)
 *
 * FUNCTIONAL RECONSTRUCTION ("user" code). Rewritten from the Ghidra
 * decompilation (src/arm7/boot/user/wireless.c), base 0x037FA800. Matches the
 * Mitsumi WL driver (Marionea, src/WlNic.c / WlIntr.c + local_inc/MAC.h, Param.h).
 *
 * Function names follow the Ghidra export and kameware/docs/spec/09_wifi.md section
 * 9.13.3 (the previous names were shifted by one entry). Calls formerly
 * named thunk_arm9_* are linker veneers to Part 4 WL driver code
 * (declared in fw_wifi.h), not ARM9 calls.
 *
 * MAC registers are memory windows pointed to by DAT_ globals
 * (WL area @ 0x037FBxxx). The MAC state structure (field +8 = power state,
 * +0xc = mode) is accessed by offset, faithful to the decomp -- to be typed
 * properly once struct WlMac is defined in fw_wifi.h.
 */

#include "fw_os.h"
#include "fw_hw.h"
#include "fw_wifi.h"

/* ------------------------------------------------------------------ */
/* SDK / other modules (to be linked).                                */
/* ------------------------------------------------------------------ */
extern void MIi_CpuClear32(u32 data, void *dst, u32 size);

/* Part 4 veneer targets and the other WL units: declared in fw_wifi.h. */

/* MAC register access (offsets from 0x04808000, spec 09 section 9.2.2). */
#define MREG(offset)        (*(vu16 *)(0x04808000 + (offset)))
#define MREG_KEYOUT_ADRS    0x098

/* MREG_SET_POWER request: 2 = active. */
#define WL_POWER_ACTIVE  2

#define INTERVAL_TIMER_PERIOD_MS  100

/* ================================================================== */
/* WStart  --  Original @ 0x037fb9c8 (spec 09 section 9.7.2)           */
/* Starts the MAC: stops it, seeds the random generator, sets up TX/RX */
/* (InitTxCtrl/InitRxCtrl) and the per-mode filters and interrupts     */
/* (mode field +0xc: 0 test, 1 parent, 2 child, 3 measure channel).    */
/* TODO (spec 9.7.2): the per-mode IMR/BUF_SELECT/DS_MASK values are   */
/* still hidden behind DAT_ pool externs.                              */
/* ================================================================== */
extern int   *g_wlMacBase;       /* DAT_037fbc68 : WL struct base (*ptr) */
extern u32    g_wlMacStateOfs;   /* DAT_037fbc6c : MAC state offset      */
extern u32    g_wlMacCfgOfs;     /* DAT_037fbc70 : config block offset   */
extern vu16  *g_wlReg_bc74;      /* DAT_037fbc74 : MREG_MSEQ16 (random)  */
extern vu16  *g_wlReg_bc7c;      /* DAT_037fbc7c */
extern u16    g_wlVal_bc78;      /* DAT_037fbc78 */
extern vu16  *g_wlReg_bc84;      /* DAT_037fbc84 */
extern u16    g_wlVal_bc80;      /* DAT_037fbc80 */
extern vu16  *g_wlReg_bc88;      /* DAT_037fbc88 */
extern vu16  *g_wlReg_bc8c;      /* DAT_037fbc8c */
extern vu16  *g_wlReg_bc90;      /* DAT_037fbc90 */
extern vu16  *g_wlReg_bc94;      /* DAT_037fbc94 */
extern vu16  *g_wlReg_bc98;      /* DAT_037fbc98 */
extern vu16  *g_wlReg_bca0;      /* DAT_037fbca0 */
extern u16    g_wlVal_bc9c;      /* DAT_037fbc9c */
extern u32    g_wlMacCapOfs;     /* DAT_037fbca4 : capabilities offset   */
extern vu16  *g_wlReg_bcac;      /* DAT_037fbcac */
extern u16    g_wlVal_bca8;      /* DAT_037fbca8 */
extern vu16  *g_wlReg_bcb0;      /* DAT_037fbcb0 */
extern vu16  *g_wlReg_bcb4;      /* DAT_037fbcb4 */
extern vu16  *g_wlReg_bcb8;      /* DAT_037fbcb8 : NAV enable            */
extern vu16  *g_wlReg_bcbc;      /* DAT_037fbcbc */
extern vu16  *g_wlReg_bcc0;      /* DAT_037fbcc0 */
extern vu16  *g_wlReg_bcc4;      /* DAT_037fbcc4 */
extern vu16  *g_wlReg_bcc8;      /* DAT_037fbcc8 */
extern u16    g_wlVal_bccc;      /* DAT_037fbccc */
extern u16    g_wlVal_bcd0;      /* DAT_037fbcd0 */
extern u16    g_wlVal_bcd4;      /* DAT_037fbcd4 */
extern vu16  *g_wlReg_bcd8;      /* DAT_037fbcd8 */
extern vu16  *g_wlReg_bcdc;      /* DAT_037fbcdc */
extern vu16  *g_wlReg_bce0;      /* DAT_037fbce0 */
extern vu16  *g_wlReg_bce4;      /* DAT_037fbce4 */
extern vu16  *g_wlReg_bce8;      /* DAT_037fbce8 */
extern vu16  *g_wlReg_bcec;      /* DAT_037fbcec */
extern vu16  *g_wlReg_bcf0;      /* DAT_037fbcf0 */
extern vu16  *g_wlReg_bcf4;      /* DAT_037fbcf4 */
extern vu16  *g_wlReg_bcf8;      /* DAT_037fbcf8 */
extern vu16  *g_wlReg_bcfc;      /* DAT_037fbcfc */
extern u16    g_wlVal_bd00;      /* DAT_037fbd00 */
extern u16    g_wlVal_bd04;      /* DAT_037fbd04 */
extern u16    g_wlVal_bd08;      /* DAT_037fbd08 */
extern u16    g_wlVal_bd0c;      /* DAT_037fbd0c */
extern u16    g_wlVal_bd10;      /* DAT_037fbd10 */
extern vu16  *g_wlReg_bd14;      /* DAT_037fbd14 */

void WStart(void)
{
    int statep;   /* base + MAC state offset */
    int cfgp;     /* base + config block offset */

    statep = *g_wlMacBase + g_wlMacStateOfs;
    cfgp   = *g_wlMacBase + g_wlMacCfgOfs;

    WStop();
    /* Seed the random generator from three reads of MREG_MSEQ16. */
    RND_init((u32)*g_wlReg_bc74 + (u32)*g_wlReg_bc74 * 0x100, (u32)*g_wlReg_bc74);

    *(vu16 *)(statep + 0x7c) = 1;
    if (((*(vu16 *)(cfgp + 0x1e) & 7) >> 2) == 1)
        *(vu16 *)(statep + 0x7c) |= 0x20;
    if (*(vs16 *)(cfgp + 0x18) != 0)
        *(vu16 *)(statep + 0x7c) |= 0x10;
    *(vu16 *)(statep + 0x12) = 0;

    *g_wlReg_bc7c = g_wlVal_bc78;
    *g_wlReg_bc84 = g_wlVal_bc80;
    *g_wlReg_bc88 = 0;
    *g_wlReg_bc8c = 0;
    *g_wlReg_bc90 = 0xf;

    InitCAM();
    InitApList();
    InitTxCtrl();
    InitRxCtrl();

    *g_wlReg_bc94 = g_wlVal_bc78;
    *g_wlReg_bc98 = g_wlVal_bc80;
    *g_wlReg_bca0 = g_wlVal_bc9c;

    if ((*(vu16 *)(*g_wlMacBase + g_wlMacCapOfs) & 8) == 0)
        *g_wlReg_bcac = 0;
    else
        *g_wlReg_bcac = g_wlVal_bca8;

    *g_wlReg_bcb0 = 0;
    *g_wlReg_bcb4 = 0;

    switch (*(vu16 *)(statep + 0xc)) {   /* mode MAC */
    case 0:   /* TEST mode */
        *g_wlReg_bcb8 = 0x3f;
        *g_wlReg_bcbc = g_wlVal_bc80;
        *g_wlReg_bcc0 = 8;
        *g_wlReg_bcb0 = 0;
        *g_wlReg_bcb4 = 0;
        *g_wlReg_bcc4 = 0;
        *g_wlReg_bcc8 = 1;
        WSetStaState(0x40);
        break;

    case 1: {
        u64 num;
        u64 prod;
        u32 den;

        *g_wlReg_bcb8 = g_wlVal_bccc;
        *g_wlReg_bca0 = g_wlVal_bc9c;
        *g_wlReg_bcbc = g_wlVal_bcd0;
        *g_wlReg_bcc0 = 0xd;
        *g_wlReg_bcb0 = g_wlVal_bcd4;
        *g_wlReg_bcc8 = 1;

        /* round up a beacon counter: ((num + den-1)/den)*den.
         * num = 64-bit word built from regs bcd8/bcdc/bce0/bce4;
         * den = field +0x6e (*0x400). Faithful to the 64-bit decomp. */
        num = ((u64)*g_wlReg_bce4 << 48) | ((u64)*g_wlReg_bce0 << 32)
            | ((u64)*g_wlReg_bcdc << 16) | (u64)*g_wlReg_bcd8;
        den  = (u32)*(vu16 *)(statep + 0x6e) * 0x400;
        prod = ((num / den) + 1) * (u64)den;

        *g_wlReg_bce8 = (u16)(prod >> 48);
        *g_wlReg_bcec = (u16)(prod >> 32);
        *g_wlReg_bcf0 = (u16)(prod >> 16);
        *g_wlReg_bcf4 = (u16)prod | 1;

        *g_wlReg_bcc4 = 1;
        *g_wlReg_bcf8 = 1;
        WSetStaState(0x40);
        StartBeaconFrame();
        *g_wlReg_bcfc = 2;
        break;
    }

    case 2:   /* MP child ? */
        *g_wlReg_bcb8 = g_wlVal_bd00;
        if ((*(vu16 *)(*g_wlMacBase + g_wlMacCapOfs) & 0x20) != 0)
            *g_wlReg_bcb8 |= 0xc0;
        if ((*(vu16 *)(*g_wlMacBase + g_wlMacCapOfs) & 0x20) != 0)
            *g_wlReg_bcac |= 0x68;
        if ((*(vu16 *)(statep + 100) & 1) == 0)
            *g_wlReg_bcbc = g_wlVal_bd08;
        else
            *g_wlReg_bcbc = g_wlVal_bd04;
        *g_wlReg_bcc0 = 0xb;
        *g_wlReg_bcc8 = 1;
        *g_wlReg_bcc4 = 1;
        *g_wlReg_bcf8 = 1;
        WSetStaState(0x20);
        break;

    case 3:
        *g_wlReg_bc98 = g_wlVal_bc80;
        *g_wlReg_bcb8 = g_wlVal_bd0c;
        if ((*(vu16 *)(statep + 100) & 1) == 0)
            *g_wlReg_bcbc = 1;
        else
            *g_wlReg_bcbc = g_wlVal_bd10;
        *g_wlReg_bcc0 = 0xb;
        *g_wlReg_bcc8 = 1;
        *g_wlReg_bcc4 = 1;
        *g_wlReg_bcf8 = 1;
        *g_wlReg_bd14 = 0;
        WSetStaState(0x20);
        break;

    case 4:
        *g_wlReg_bcb8 = 0;
        *g_wlReg_bca0 = 0;
        *g_wlReg_bcc8 = 1;
        WSetStaState(0x20);
        break;
    }

    *g_wlReg_bd14 = 0;
    WDisableTmpttPowerSave();
    *g_wlReg_bcfc = 2;
    if (*(vs16 *)(statep + 0xe) == 1)
        WSetPowerState(WL_POWER_ACTIVE);   /* power-save mode: go active */
    WaitLoop_Rxpe();
}

/* ================================================================== */
/* WStop  --  Original @ 0x037fbda0 (named WSetDefaultParameters       */
/* before; the real default-parameter routine is in Part 4). Cancels   */
/* the timers, CLASS1, MAC stopped, beacon stopped (parent), queues    */
/* reset, pending TX frames and buffers freed (spec 09 section 9.7.2). */
/* ================================================================== */
extern int   *g_wlBase_be;       /* DAT_037fbdfc : WL struct base (*ptr) */
extern u32    g_wlStateOfs_be;   /* DAT_037fbe00 : MAC state offset      */
extern vu16  *g_wlReg_be04;      /* DAT_037fbe04 */
extern vu16  *g_wlReg_be08;      /* DAT_037fbe08 */
extern vu16  *g_wlReg_be0c;      /* DAT_037fbe0c */
extern vu16  *g_wlReg_be10;      /* DAT_037fbe10 */
extern vu16  *g_wlReg_be14;      /* DAT_037fbe14 */
extern vu16  *g_wlReg_be18;      /* DAT_037fbe18 */
extern u16    g_wlVal_be1c;      /* DAT_037fbe1c */
extern vu16  *g_wlReg_be20;      /* DAT_037fbe20 */
extern vu16  *g_wlReg_be24;      /* DAT_037fbe24 */

void WStop(void)
{
    int statep = *g_wlBase_be + g_wlStateOfs_be;
    u16 v;

    ClearPeriodicTimeOut();
    ClearTimeOut();
    WSetStaState(0x20);

    *(vu16 *)(statep + 0xa4) = 0;
    *(vu16 *)(statep + 0x12) = 0;
    *g_wlReg_be04 = 0;
    *g_wlReg_be08 = 0;
    *g_wlReg_be0c = 0;
    *g_wlReg_be10 = 0;
    *g_wlReg_be14 = 0;
    *g_wlReg_be18 = 0;

    if (*(vs16 *)(statep + 0xc) == 1)
        StopBeaconFrame();

    v = g_wlVal_be1c;
    *g_wlReg_be20 = v;
    *g_wlReg_be24 = v;

    DeleteAllTxFrames();
    ReleaseAllWlHeapBuf();
}

/* ================================================================== */
/* WSetStaState  --  Original @ 0x037fbe78 (named WSetPowerState       */
/* before). Station state transition (field +8 = current state, spec   */
/* 09 section 9.4.5): 0 SHUTDOWN, 0x10 IDLE, 0x20 CLASS1, 0x30 CLASS2, */
/* 0x40 CLASS3. Leaving CLASS3 cancels the pending one-shot timeout.   */
/* ================================================================== */
extern int   *g_wlBase_bed;      /* DAT_037fbed4 : WL struct base (*ptr) */
extern u32    g_wlStateOfs_bed;  /* DAT_037fbed8 : MAC state offset      */

void WSetStaState(u32 state)
{
    int statep = *g_wlBase_bed + g_wlStateOfs_bed;

    if (*(vu16 *)(statep + 8) != state) {
        if (*(vu16 *)(statep + 8) == 0x40)
            ClearTimeOut();

        if (state == 0) {
            WShutdown();
        } else if (state == 0x10) {
            WSetForcePowerState(0);
            WStop();
            WWakeUp();
        } else if (state == 0x40) {
            if (*(vs16 *)(statep + 0xc) == 2)
                WEnableTmpttPowerSave();
            SetupPeriodicTimeOut(INTERVAL_TIMER_PERIOD_MS, WIntervalTimer);
        }
        *(vs16 *)(statep + 8) = (s16)state;
    }
}

/* ================================================================== */
/* WlIntr  --  Original @ 0x037fbf30 (spec 09 section 9.8)            */
/* MAC interrupt dispatch loop: while ISR & IMR is non-zero, calls the */
/* handlers in the order START_TX, START_RX, PRE_TBTT, TBTT, ACTEND,   */
/* RF_WAKEUP, TXERR, RXCNTUP, RXEND, CNT_OVF, TXEND, MPEND.            */
/* ================================================================== */
extern vu16  *g_wlIsrReg;        /* DAT_037fc000 : ISR register          */
extern vu16  *g_wlImrReg;        /* DAT_037fc004 : IMR register (mask)   */
extern u32    g_wlIntrBitBeacon; /* DAT_037fc008 */
extern u32    g_wlIntrBitTbtt;   /* DAT_037fc00c */
extern u32    g_wlIntrBitConn;   /* DAT_037fc010 */
extern u32    g_wlIntrBit_c014;  /* DAT_037fc014 */
extern u32    g_wlIntrBitMpReply;/* DAT_037fc018 */
extern vu16  *g_wlReg_c01c;      /* DAT_037fc01c : acknowledge reg        */
extern u16    g_wlVal_c020;      /* DAT_037fc020 */

void WlIntr(void)
{
    u16 pending;
    u32 p;

    for (;;) {
        pending = *g_wlIsrReg & *g_wlImrReg;
        p = (u32)pending;
        if (p == 0)
            break;

        if ((pending & 0x80) != 0)
            WlIntrStartTx();
        if ((pending & 0x40) != 0)
            WlIntrStartRx();
        if ((p & g_wlIntrBitBeacon) != 0)
            WlIntrPreTbtt();
        if ((p & g_wlIntrBitTbtt) != 0)
            WlIntrTbtt();
        if ((p & g_wlIntrBitConn) != 0)
            WlIntrActEnd();
        if ((p & g_wlIntrBit_c014) != 0)
            WlIntrRfWakeup();
        if ((pending & 8) != 0)
            WlIntrTxErr();
        if ((pending & 4) != 0)
            WlIntrRxCntup();
        if ((pending & 1) != 0)
            WlIntrRxEnd();
        if ((pending & 0x30) != 0)
            WlIntrCntOvf();
        if ((pending & 2) != 0)
            WlIntrTxEnd();
        if ((p & g_wlIntrBitMpReply) != 0)
            WlIntrMpEnd(1);
    }
    *g_wlReg_c01c |= g_wlVal_c020;
}

/* ================================================================== */
/* WlIntrPreTbtt  --  Original @ 0x037fc034 (named                    */
/* Wl_HandleBeaconInterrupt before). Beacon-lost counting: posts the   */
/* beacon-lost task after N missed beacons (field +0x7e) in CLASS3,    */
/* then power state = active.                                          */
/* ================================================================== */
extern int   *g_wlBase_c09c;     /* DAT_037fc09c : WL struct base (*ptr) */
extern u32    g_wlStateOfs_c0a0; /* DAT_037fc0a0 : MAC state offset      */
extern vu16  *g_wlReg_c0a8;      /* DAT_037fc0a8 : acknowledge           */
extern u16    g_wlVal_c0a4;      /* DAT_037fc0a4 */

void WlIntrPreTbtt(void)
{
    int statep = *g_wlBase_c09c + g_wlStateOfs_c0a0;

    *g_wlReg_c0a8 = g_wlVal_c0a4;

    if (*(vs16 *)(statep + 8) == 0x40 &&
        *(vs16 *)(statep + 0x7e) != 0 &&
        *(vs16 *)(statep + 0x72) == *(vs16 *)(statep + 0x70)) {
        *(vs16 *)(statep + 0x80) = *(vs16 *)(statep + 0x80) + 1;
        if (*(vu16 *)(statep + 0x7e) < *(vu16 *)(statep + 0x80)) {
            *(vu16 *)(statep + 0x80) = 0;
            AddTask(1, 0xd);
        }
    }
    *(vu16 *)(statep + 0x10) = 1;
}

/* ================================================================== */
/* WlIntrTbtt  --  Original: Wl_HandleTbttInterrupt @ 0x037fc0ac       */
/*                 (SDK: Wl_HandleTbttInterrupt in WlIntr.c:238)       */
/* Handles the TBTT (Target Beacon Transmission Time) interrupt:       */
/* updates timestamp/beacon period, DTIM handling and slot wake-up.    */
/* ================================================================== */
extern int   *g_wlBase_c2a0;     /* DAT_037fc2a0 : WL struct base (*ptr) */
extern u32    g_wlOfs_c2a4;      /* DAT_037fc2a4 : MAC state offset      */
extern u32    g_wlOfs_c2a8;      /* DAT_037fc2a8 */
extern u32    g_wlOfs_c2ac;      /* DAT_037fc2ac : slot block offset     */
extern vu16  *g_wlReg_c2b4;      /* DAT_037fc2b4 : acknowledge           */
extern u16    g_wlVal_c2b0;      /* DAT_037fc2b0 */
extern vu16  *g_wlReg_c2b8;      /* DAT_037fc2b8 */
extern vs16  *g_wlReg_c2bc;      /* DAT_037fc2bc */
extern u32    g_wlOfs_c2c0;      /* DAT_037fc2c0 */
extern u32    g_wlOfs_c2c4;      /* DAT_037fc2c4 */
extern u32    g_wlOfs_c2c8;      /* DAT_037fc2c8 */
extern vu16  *g_wlReg_c2cc;      /* DAT_037fc2cc */
extern u16    g_wlVal_c2d0;      /* DAT_037fc2d0 */
extern vu16  *g_wlReg_c2d4;      /* DAT_037fc2d4 */
extern vs16  *g_wlReg_c2d8;      /* DAT_037fc2d8 */
extern vu16  *g_wlReg_c2dc;      /* DAT_037fc2dc */
extern vu16  *g_wlReg_c2e0;      /* DAT_037fc2e0 */

void WlIntrTbtt(void)
{
    s16 sv;
    u16 ts;
    int base;
    int statep, blkp, slotp;
    u32 i;
    int smac;
    BOOL doSet;

    base   = *g_wlBase_c2a0;
    statep = base + g_wlOfs_c2a4;
    blkp   = base + g_wlOfs_c2a8;
    slotp  = base + g_wlOfs_c2ac;

    *g_wlReg_c2b4 = g_wlVal_c2b0;

    sv = *(vs16 *)(statep + 0xc);   /* mode */
    if (sv == 1) {
        int bcn = *(int *)(slotp + 0x80) + (u32)*(vu16 *)(statep + 0x96);
        ts = *g_wlReg_c2b8;
        WL_WriteByte(bcn + 0x2c, ts & 0xff);
        WL_WriteByte(bcn + 0x2d, ts >> 8);
        if (*(vs16 *)(statep + 0xe) == 1)
            *g_wlReg_c2bc = *(vs16 *)(blkp + 0x20) + *g_wlReg_c2bc + 1;

        smac = *g_wlBase_c2a0;
        *(vu16 *)(smac + g_wlOfs_c2c8) =
            ~*(vu16 *)(smac + g_wlOfs_c2c0) | *(vu16 *)(smac + g_wlOfs_c2c4);

        if ((*g_wlReg_c2cc & 0x18) == 0 && (*g_wlReg_c2cc & 6) != 2) {
            *(u32 *)(slotp + 0x8c) |= 2;
        } else {
            *(u32 *)(slotp + 0x8c) &= ~2u;
            SetParentTbttTxq();
        }
        return;
    }

    if (sv == 2) {
        if (*(vs16 *)(statep + 0x12) == 0)
            *g_wlReg_c2bc = g_wlVal_c2d0;
        else
            *g_wlReg_c2bc = *(vs16 *)(blkp + 0x20) + *g_wlReg_c2bc + 1;
        if (*(vs16 *)(statep + 0x1a) == 2)
            WSetPowerState(2);
    } else if (sv != 3) {
        return;
    }

    /* common to modes 2 and 3 */
    if (*(vs16 *)(statep + 8) == 0x40) {
        doSet = (*(vs16 *)(statep + 0x72) == 1);
        if (*(vs16 *)(statep + 0x14) != 0 &&
            (*(vs16 *)(statep + 0x76) == 1 ||
             (*(vs16 *)(statep + 0x76) == 0 && *(vs16 *)(statep + 0x74) == 1)))
            doSet = TRUE;
    } else {
        doSet = TRUE;
    }

    if (doSet)
        *g_wlReg_c2d4 |= 1;
    else
        *g_wlReg_c2d4 &= 0xfffe;

    if (*g_wlReg_c2d8 > 10)
        *g_wlReg_c2dc = 0;

    *(vs16 *)(statep + 0x72) = *(vs16 *)(statep + 0x72) - 1;
    if (*(vs16 *)(statep + 0x72) == 0)
        *(vu16 *)(statep + 0x72) = *(vu16 *)(statep + 0x70);

    sv = *(vs16 *)(statep + 0x76);
    *(vs16 *)(statep + 0x76) = *(vs16 *)(statep + 0x76) - 1;
    if (sv == 0)
        *(vs16 *)(statep + 0x76) = *(vs16 *)(statep + 0x74) - 1;

    for (i = 0; i < 2; i++) {
        int sl = slotp + i * 0x14;
        if (*(vs16 *)(slotp + i * 0x14) != 0) {
            int desc = *(int *)(sl + 0xc);
            if (*(vs16 *)(desc + 8) == 0 &&
                (u32)*(vu16 *)(statep + 0x8c) <
                ((*(int *)(statep + 0xa8) - (u32)*(vu16 *)(desc + 4)) & 0xffff)) {
                ResetTxqPri(i);
                **(vu16 **)(sl + 8) = 2;
                AddTask(0, 0xe);
                *(vs16 *)(slotp + 0xb0) = *(vs16 *)(slotp + 0xb0) + 1;
            }
        }
    }
    *g_wlReg_c2e0 = 0xd;
}

/* ================================================================== */
/* WlIntrActEnd  --  Original: Wl_HandleConnPhaseInterrupt @ 0x037fc2f4*/
/*                   (SDK: Wl_HandleConnPhaseInterrupt, WlIntr.c:455)  */
/* End of connection phase: advances the small state machine +0x1a.    */
/* ================================================================== */
extern int   *g_wlBase_c334;     /* DAT_037fc334 : WL struct base (*ptr) */
extern u32    g_wlOfs_c338;      /* DAT_037fc338 : MAC state offset      */
extern vu16  *g_wlReg_c340;      /* DAT_037fc340 : acknowledge           */
extern u16    g_wlVal_c33c;      /* DAT_037fc33c */
extern vu16  *g_wlReg_c344;      /* DAT_037fc344 */
extern vu16  *g_wlReg_c348;      /* DAT_037fc348 */

void WlIntrActEnd(void)
{
    int statep = *g_wlBase_c334 + g_wlOfs_c338;

    *g_wlReg_c340 = g_wlVal_c33c;
    *g_wlReg_c344 = 0xd;

    if (*(vs16 *)(statep + 0x1a) == 1) {
        *(vu16 *)(statep + 0x1a) = 2;
        return;
    }
    if (*(vs16 *)(statep + 0x1a) == 2) {
        *(vu16 *)(statep + 0x1a) = 0;
        return;
    }
    if (*(vs16 *)(statep + 0xc) == 2 && *(vs16 *)(statep + 8) != 0x40)
        *g_wlReg_c348 = 0;
}

/* ================================================================== */
/* WlIntrCntOvf  --  Original @ 0x037fc34c (named WlIntrPreTbtt       */
/* before). Counter overflow: updates the software counters, clears    */
/* CNTOVF_ISR (0xFFFF) and acknowledges ISR bits 0x30.                 */
/* ================================================================== */
extern vu16  *g_wlReg_c36c;      /* DAT_037fc36c : acknowledge           */
extern u16    g_wlVal_c368;      /* DAT_037fc368 */
extern vu16  *g_wlReg_c370;      /* DAT_037fc370 */

void WlIntrCntOvf(void)
{
    WUpdateCounter();
    *g_wlReg_c36c = g_wlVal_c368;
    *g_wlReg_c370 = 0x30;
}

/* ================================================================== */
/* WlIntrStartTx  --  Original @ 0x037fca5c (named WlIntrRfWakeup      */
/* before, spec 09 section 9.13.3). TXBUG_RXNOTPOLL work-around (spec  */
/* 09 section 9.4.4): when the MAC state is 3..5 and the current write */
/* address lies within the child key/queue buffers, toggle bit 7 of    */
/* register 0x244.                                                     */
/* ================================================================== */
extern int   *g_wlBase_cabc;     /* DAT_037fcabc : WL struct base (*ptr) */
extern u32    g_wlOfs_cac0;      /* DAT_037fcac0 : MAC state offset      */
extern vu16  *g_wlReg_cac4;      /* DAT_037fcac4 : acknowledge           */
extern u32    g_wlOfs_cac8;      /* DAT_037fcac8 : capabilities offset   */
extern vu16  *g_wlReg_cacc;      /* DAT_037fcacc : phase state           */
extern vs16  *g_wlReg_cad0;      /* DAT_037fcad0 : current value         */
extern u32    g_wlMask_cad4;     /* DAT_037fcad4 : mask (>>1)            */
extern vu16  *g_wlReg_cad8;      /* DAT_037fcad8 : RF wake-up reg        */

void WlIntrStartTx(void)
{
    int statep = *g_wlBase_cabc + g_wlOfs_cac0;

    *g_wlReg_cac4 = 0x80;

    if ((*(vu16 *)(*g_wlBase_cabc + g_wlOfs_cac8) & 0x20) != 0) {
        if ((*g_wlReg_cacc & 0xff) > 2 && (*g_wlReg_cacc & 0xff) < 6 &&
            ((*(u32 *)(statep + 0x58) >> 1) & g_wlMask_cad4) <= (u32)*g_wlReg_cad0 &&
            (u32)*g_wlReg_cad0 <= ((*(u32 *)(statep + 0x30) >> 1) & g_wlMask_cad4)) {
            *g_wlReg_cad8 |= 0x80;
            *g_wlReg_cad8 &= 0xff7f;
        }
    }
}

/* ================================================================== */
/* WlIntrStartRx  --  Original @ 0x037fcadc (named                    */
/* Wl_HandleBeaconMatchInterrupt before). TXBUG_RXNOTPOLL work-around  */
/* (spec 09 section 9.4.4), child receiving an MP not addressed to it: */
/* wait, reset queue 0x40 (TXQ_RESET), count, wait for CCA/TRRDY,      */
/* toggle bit 6 of 0x244, write 8 then 0 to 0x228, clear the MP        */
/* sequence state, restore the key-out pointer from MREG_KEYOUT_ADRS.  */
/* ================================================================== */
extern int   *g_wlBase_cc5c;     /* DAT_037fcc5c : WL struct base (*ptr) */
extern u32    g_wlOfs_cc60;      /* DAT_037fcc60 : MAC state offset      */
extern u32    g_wlOfs_cc64;      /* DAT_037fcc64 : match block offset    */
extern vu16  *g_wlReg_cc68;      /* DAT_037fcc68 : acknowledge           */
extern u32    g_wlOfs_cc6c;      /* DAT_037fcc6c : capabilities offset   */
extern u16    g_wlVal_cc70;      /* DAT_037fcc70 */
extern vu16  *g_wlReg_cc74;      /* DAT_037fcc74 : RX access state       */
extern vs16  *g_wlReg_cc78;      /* DAT_037fcc78 : RX write pointer      */
extern vu16  *g_wlReg_cc7c;      /* DAT_037fcc7c */
extern u32    g_wlMask_cc80;     /* DAT_037fcc80 */
extern vu16  *g_wlReg_cc84;      /* DAT_037fcc84 : RX read pointer       */
extern u32    g_wlOfs_cc88;      /* DAT_037fcc88 */
extern u16    g_wlMask_cc8c;     /* DAT_037fcc8c */
extern u16    g_wlVal_cc90;      /* DAT_037fcc90 */
extern vu16  *g_wlReg_cc94;      /* DAT_037fcc94 : time counter          */
extern u32    g_wlVal_cc98;      /* DAT_037fcc98 */
extern u32    g_wlMask_cc9c;     /* DAT_037fcc9c */
extern vu16  *g_wlReg_cca4;      /* DAT_037fcca4 */
extern vu16  *g_wlReg_cca8;      /* DAT_037fcca8 : RF wake-up reg        */
extern vu16  *g_wlReg_ccac;      /* DAT_037fccac */

void WlIntrStartRx(void)
{
    int base;
    int statep;       /* base + MAC state offset */
    int matchp;       /* base + match block offset */
    u32 rdptr;
    int off;
    vu16 *pw;
    vs16 *ph;
    u32 diff;
    int tstart;

    base    = *g_wlBase_cc5c;
    statep  = base + g_wlOfs_cc60;
    matchp  = base + g_wlOfs_cc64;
    *g_wlReg_cc68 = 0x40;

    if ((*(vu16 *)(*g_wlBase_cc5c + g_wlOfs_cc6c) & 0x20) == 0)
        return;
    if (*(vu16 *)(matchp + 0xa6) != g_wlVal_cc70)
        return;
    if ((*g_wlReg_cc74 & 3) != 3)
        return;
    if ((u32)*g_wlReg_cc78 < ((*g_wlReg_cc7c >> 1) & g_wlMask_cc80))
        return;

    rdptr = (u32)*g_wlReg_cc84;
    off = (int)AdjustRingPointer((u32)(rdptr * 2 + g_wlOfs_cc88 + 8));
    pw  = (vu16 *)(int)AdjustRingPointer((u32)(off + 4));
    if ((*pw & g_wlMask_cc8c) != g_wlVal_cc90)
        return;

    off = (int)AdjustRingPointer((u32)((int)(pw + 1)));
    tstart = (u32)*g_wlReg_cc94 - g_wlVal_cc98;

    /* wait until >0xe halfwords are available in the RX buffer */
    for (;;) {
        diff = (*g_wlReg_cc78 - rdptr) & 0xffff;
        if ((diff & g_wlMask_cc9c) != 0)
            diff = (diff + (*(vu16 *)(statep + 0x9a) >> 1)) & 0xffff;
        if (diff > 0xe)
            break;
        if ((((u32)*g_wlReg_cc94 - tstart) & 0xffff) > 0x40)
            return;   /* timeout */
    }

    ph = (vs16 *)(off + 8);
    {
        u32 k = 0;
        for (;;) {
            if (k > 2) {
                pw = (vu16 *)(int)AdjustRingPointer((u32)((int)(ph + 5)));
                /* wait until >0x14 halfwords are available */
                for (;;) {
                    diff = (*g_wlReg_cc78 - rdptr) & 0xffff;
                    if ((diff & g_wlMask_cc9c) != 0)
                        diff = (diff + (*(vu16 *)(statep + 0x9a) >> 1)) & 0xffff;
                    if (diff > 0x14)
                        break;
                    if ((((u32)*g_wlReg_cc94 - tstart) & 0xffff) > 0x70)
                        return;   /* timeout */
                }
                if ((*pw & *(vu16 *)(matchp + 0xa2)) != 0)
                    return;

                *g_wlReg_cca4 = 0x40;
                *(vs16 *)(statep + 0xbe) = *(vs16 *)(statep + 0xbe) + 1;

                do { } while ((*g_wlReg_cc74 & 3) == 3);
                *g_wlReg_cca8 |= 0x40;
                *g_wlReg_cca8 &= 0xffbf;
                *g_wlReg_ccac = 8;
                *g_wlReg_ccac = 0;
                MultiPollRevicedClearSeq();
                /* Saved key-out value reloaded from the register itself. */
                *(vu16 *)(matchp + 0xa6) = MREG(MREG_KEYOUT_ADRS);
                return;
            }
            ph = (vs16 *)(int)AdjustRingPointer((u32)((int)ph));
            {
                vs16 *cur = ph;
                ph = ph + 1;
                if (*cur != *(vs16 *)(statep + k * 2 + 100))
                    break;   /* no match */
            }
            k++;
        }
    }
}

/* ================================================================== */
/* InitTxCtrl  --  Original @ 0x037fd448 (named Wl_ConfigMacPhyByMode) */
/* TX queues and DESTROY_TXBUF markers (spec 09 section 9.5.1).       */
/* Firmware-local: programs the MAC/PHY register block according to    */
/* the current mode (macInitRegs table on the SDK side, WlNic.c:64).   */
/* The firmware does this with a switch on the mode + DAT_ value set.  */
/* ================================================================== */
extern int   *g_wlBase_d608;     /* DAT_037fd608 : WL struct base (*ptr) */
extern u32    g_wlCfgDstOfs;     /* DAT_037fd60c : dest block offset     */
extern u32    g_wlCfgStateOfs;   /* DAT_037fd610 : MAC state offset      */
extern u32    g_wlCfgFlagsOfs;   /* DAT_037fd614 */
extern u16    g_wlCfgVal_d618;   /* DAT_037fd618 */
extern u32    g_wlCfgVal_d61c;   /* DAT_037fd61c */
extern u32    g_wlCfgVal_d620;   /* DAT_037fd620 */
extern u32    g_wlCfgVal_d624;   /* DAT_037fd624 */
extern u32    g_wlCfgVal_d628;   /* DAT_037fd628 */
extern u32    g_wlCfgVal_d62c;   /* DAT_037fd62c */
extern u32    g_wlCfgVal_d630;   /* DAT_037fd630 */
extern u16    g_wlCfgVal_d634;   /* DAT_037fd634 */
extern vu16  *g_wlCfgReg_d638;   /* DAT_037fd638 */
extern u16    g_wlCfgVal_d63c;   /* DAT_037fd63c */
extern vu16  *g_wlCfgReg_d640;   /* DAT_037fd640 */
extern vu16  *g_wlCfgReg_d644;   /* DAT_037fd644 */
extern vu16  *g_wlCfgReg_d648;   /* DAT_037fd648 */
extern vu16  *g_wlCfgReg_d64c;   /* DAT_037fd64c */
extern vu16  *g_wlCfgReg_d650;   /* DAT_037fd650 */
extern vu16  *g_wlCfgReg_d654;   /* DAT_037fd654 */
extern u32    g_wlCfgVal_d658;   /* DAT_037fd658 */
extern u32    g_wlCfgVal_d65c;   /* DAT_037fd65c */
extern u32    g_wlCfgVal_d660;   /* DAT_037fd660 */
extern u32    g_wlCfgVal_d664;   /* DAT_037fd664 */
extern u32    g_wlCfgVal_d668;   /* DAT_037fd668 */
extern vu16  *g_wlCfgReg_d66c;   /* DAT_037fd66c */
extern vu16  *g_wlCfgReg_d670;   /* DAT_037fd670 */
extern vu16  *g_wlCfgReg_d674;   /* DAT_037fd674 */
extern vu16  *g_wlCfgReg_d678;   /* DAT_037fd678 */
extern vu16  *g_wlCfgReg_d67c;   /* DAT_037fd67c */
extern vu16  *g_wlCfgReg_d680;   /* DAT_037fd680 */
extern vu16  *g_wlCfgReg_d684;   /* DAT_037fd684 */
extern vu16  *g_wlCfgReg_d688;   /* DAT_037fd688 */
extern vu16  *g_wlCfgReg_d68c;   /* DAT_037fd68c */
extern vu16  *g_wlCfgReg_d690;   /* DAT_037fd690 */
extern u16    g_wlCfgVal_d694;   /* DAT_037fd694 */
extern u32    g_wlCfgVal_d698;   /* DAT_037fd698 */
extern u32    g_wlCfgVal_d69c;   /* DAT_037fd69c */
extern u32    g_wlCfgVal_d6a0;   /* DAT_037fd6a0 */
extern vu16  *g_wlCfgReg_d6a4;   /* DAT_037fd6a4 */
extern vu16  *g_wlCfgReg_d6a8;   /* DAT_037fd6a8 */
extern vu16  *g_wlCfgReg_d6ac;   /* DAT_037fd6ac */
extern vu16  *g_wlCfgReg_d6b0;   /* DAT_037fd6b0 */
extern vu16  *g_wlCfgReg_d6b4;   /* DAT_037fd6b4 */
extern vu16  *g_wlCfgReg_d6b8;   /* DAT_037fd6b8 */
extern vu16  *g_wlCfgReg_d6bc;   /* DAT_037fd6bc */
extern vu16  *g_wlCfgReg_d6c0;   /* DAT_037fd6c0 */
extern vu16  *g_wlCfgReg_d6c4;   /* DAT_037fd6c4 */
extern vu16  *g_wlCfgReg_d6c8;   /* DAT_037fd6c8 */
extern u16    g_wlCfgVal_d6cc;   /* DAT_037fd6cc */
extern u16    g_wlCfgVal_d6d0;   /* DAT_037fd6d0 */

void InitTxCtrl(void)
{
    int   base = *g_wlBase_d608;
    void *dst  = (void *)(base + g_wlCfgDstOfs);
    int   statep = base + g_wlCfgStateOfs;
    int   flagsp = base + g_wlCfgFlagsOfs;
    u16   v;

    MIi_CpuClear32(0, dst, 0xb4);
    *(vu16 *)(base + g_wlCfgDstOfs) = 0;
    *(u32 *)((char *)dst + 0xc) = 0;
    *(u16 *)((char *)dst + 0x14) = 0;
    *(u32 *)((char *)dst + 0x20) = 0;
    *(u16 *)((char *)dst + 0x28) = 0;
    *(u32 *)((char *)dst + 0x34) = 0;

    v = g_wlCfgVal_d618;
    *(u16 *)((char *)dst + 0xa4) = v;
    *(u16 *)((char *)dst + 0xa6) = v;

    switch (*(vu16 *)(statep + 0xc)) {   /* mode */
    case 0:
        *(u32 *)((char *)dst + 8)    = g_wlCfgVal_d61c;
        *(u32 *)((char *)dst + 0x1c) = g_wlCfgVal_d620;
        *(u32 *)((char *)dst + 0x30) = g_wlCfgVal_d624;
        *(u32 *)((char *)dst + 0x10) = g_wlCfgVal_d628;
        *(u32 *)((char *)dst + 0x24) = g_wlCfgVal_d62c;
        *(u32 *)((char *)dst + 0x38) = g_wlCfgVal_d630;
        *g_wlCfgReg_d638 = g_wlCfgVal_d634;
        *g_wlCfgReg_d640 = g_wlCfgVal_d63c;
        *g_wlCfgReg_d644 = g_wlCfgVal_d634;
        *g_wlCfgReg_d648 = g_wlCfgVal_d63c;
        *g_wlCfgReg_d64c = g_wlCfgVal_d634;
        *g_wlCfgReg_d650 = g_wlCfgVal_d63c;
        *(vu16 *)(statep + 0x8a) = 8;
        *g_wlCfgReg_d654 = 1;
        break;

    case 1:
        *(u32 *)((char *)dst + 8)    = g_wlCfgVal_d658;
        *(u32 *)((char *)dst + 0x1c) = g_wlCfgVal_d65c;
        *(u32 *)((char *)dst + 0x30) = g_wlCfgVal_d660;
        *(u32 *)((char *)dst + 0x10) = g_wlCfgVal_d628;
        *(u32 *)((char *)dst + 0x24) = g_wlCfgVal_d62c;
        *(u32 *)((char *)dst + 0x38) = g_wlCfgVal_d664;
        *(u32 *)((char *)dst + 0x80) = g_wlCfgVal_d668;
        *(u32 *)((char *)dst + 0x44) = g_wlCfgVal_d624;
        *g_wlCfgReg_d66c = g_wlCfgVal_d634;
        *g_wlCfgReg_d670 = g_wlCfgVal_d63c;
        *g_wlCfgReg_d674 = g_wlCfgVal_d634;
        *g_wlCfgReg_d678 = g_wlCfgVal_d63c;
        *g_wlCfgReg_d67c = g_wlCfgVal_d634;
        *g_wlCfgReg_d680 = g_wlCfgVal_d63c;
        *g_wlCfgReg_d684 = g_wlCfgVal_d634;
        *g_wlCfgReg_d688 = g_wlCfgVal_d63c;
        *g_wlCfgReg_d68c = g_wlCfgVal_d634;
        *g_wlCfgReg_d690 = g_wlCfgVal_d63c;
        *(vs16 *)(statep + 0x8a) = (s16)g_wlCfgVal_d694;
        *(u32 *)((char *)dst + 0x80) = g_wlCfgVal_d668;  /* reassigned (see decomp) */
        MakeBeaconFrame();
        break;

    case 2:
        *(u32 *)((char *)dst + 8)    = g_wlCfgVal_d698;
        *(u32 *)((char *)dst + 0x1c) = g_wlCfgVal_d69c;
        *(u32 *)((char *)dst + 0x30) = g_wlCfgVal_d6a0;
        *(u32 *)((char *)dst + 0x10) = g_wlCfgVal_d628;
        *(u32 *)((char *)dst + 0x24) = g_wlCfgVal_d62c;
        *(u32 *)((char *)dst + 0x38) = g_wlCfgVal_d630;
        *(u32 *)((char *)dst + 0x58) = g_wlCfgVal_d624;
        *(vu16 **)((char *)dst + 0x6c) = g_wlCfgReg_d66c;
        *g_wlCfgReg_d6a4 = g_wlCfgVal_d634;
        *g_wlCfgReg_d6a8 = g_wlCfgVal_d63c;
        *g_wlCfgReg_d6ac = g_wlCfgVal_d634;
        *g_wlCfgReg_d6b0 = g_wlCfgVal_d63c;
        *g_wlCfgReg_d6b4 = g_wlCfgVal_d634;
        *g_wlCfgReg_d6b8 = g_wlCfgVal_d63c;
        *g_wlCfgReg_d6bc = g_wlCfgVal_d634;
        *g_wlCfgReg_d6c0 = g_wlCfgVal_d63c;
        *g_wlCfgReg_d6c4 = g_wlCfgVal_d634;
        *g_wlCfgReg_d6c8 = g_wlCfgVal_d63c;
        *(vs16 *)(statep + 0x8a) = (s16)g_wlCfgVal_d6cc;
        *g_wlCfgReg_d654 = 0xd;
        break;

    case 3:
        *(u32 *)((char *)dst + 8)    = g_wlCfgVal_d61c;
        *(u32 *)((char *)dst + 0x1c) = g_wlCfgVal_d620;
        *(u32 *)((char *)dst + 0x30) = g_wlCfgVal_d624;
        *(u32 *)((char *)dst + 0x10) = g_wlCfgVal_d628;
        *(u32 *)((char *)dst + 0x24) = g_wlCfgVal_d62c;
        *(u32 *)((char *)dst + 0x38) = g_wlCfgVal_d630;
        *g_wlCfgReg_d638 = g_wlCfgVal_d634;
        *g_wlCfgReg_d640 = g_wlCfgVal_d63c;
        *g_wlCfgReg_d644 = g_wlCfgVal_d634;
        *g_wlCfgReg_d648 = g_wlCfgVal_d63c;
        *g_wlCfgReg_d64c = g_wlCfgVal_d634;
        *g_wlCfgReg_d650 = g_wlCfgVal_d63c;
        *(vs16 *)(statep + 0x8a) = (s16)g_wlCfgVal_d6cc;
        *g_wlCfgReg_d654 = 0xd;
        break;
    }

    if (*(vs16 *)(flagsp + 0x18) != 0)
        *(vu16 *)(statep + 0x8a) |= g_wlCfgVal_d6d0;
}

/* ================================================================== */
/* InitRxCtrl  --  Original @ 0x037fd6f0 (named Wl_ConfigTimingByMode) */
/* RX ring registers (spec 09 section 9.5.1).                          */
/* Firmware-local: programs the MAC timing registers according to the  */
/* mode (macTimingRegs table on the SDK side, WlNic.c:103). A base     */
/* "period" is selected per mode then derived into several regs.       */
/* ================================================================== */
extern int   *g_wlBase_d780;     /* DAT_037fd780 : WL struct base (*ptr) */
extern u32    g_wlTimStateOfs;   /* DAT_037fd784 : MAC state offset      */
extern u32    g_wlTimDstOfs;     /* DAT_037fd788 : dest block offset     */
extern u16    g_wlTimVal_d78c;   /* DAT_037fd78c */
extern vu16  *g_wlTimReg_d790;   /* DAT_037fd790 */
extern u32    g_wlTimModeOfs;    /* DAT_037fd794 : mode offset           */
extern u32    g_wlTimVal_d798;   /* DAT_037fd798 : mode 0/3 period       */
extern u32    g_wlTimVal_d79c;   /* DAT_037fd79c : mode 1 period         */
extern u32    g_wlTimVal_d7a0;   /* DAT_037fd7a0 : mode 2 period         */
extern u16    g_wlTimVal_d7a4;   /* DAT_037fd7a4 */
extern vs16  *g_wlTimReg_d7a8;   /* DAT_037fd7a8 */
extern vu16  *g_wlTimReg_d7ac;   /* DAT_037fd7ac */
extern u16    g_wlTimVal_d7b0;   /* DAT_037fd7b0 */
extern vu16  *g_wlTimReg_d7b4;   /* DAT_037fd7b4 */
extern vu16  *g_wlTimReg_d7b8;   /* DAT_037fd7b8 */
extern u16    g_wlTimVal_d7bc;   /* DAT_037fd7bc */
extern u16    g_wlTimVal_d7c0;   /* DAT_037fd7c0 */
extern u16    g_wlTimVal_d7c4;   /* DAT_037fd7c4 */
extern vs16  *g_wlTimReg_d7c8;   /* DAT_037fd7c8 */
extern u16    g_wlTimVal_d7cc;   /* DAT_037fd7cc */

void InitRxCtrl(void)
{
    int   base   = *g_wlBase_d780;
    int   statep = base + g_wlTimStateOfs;
    vu16 *dst    = (vu16 *)(base + g_wlTimDstOfs);
    u32   period = 0;
    u16   half;

    MIi_CpuClear32(0, (void *)dst, 0x50);
    *g_wlTimReg_d790 = g_wlTimVal_d78c;

    switch (*(vu16 *)(*g_wlBase_d780 + g_wlTimModeOfs)) {   /* mode */
    case 0: period = g_wlTimVal_d798; break;
    case 1: period = g_wlTimVal_d79c; break;
    case 2: period = g_wlTimVal_d7a0; break;
    case 3: period = g_wlTimVal_d798; break;
    }

    *g_wlTimReg_d7a8 = (s16)period + (s16)g_wlTimVal_d7a4;
    half = (u16)((period & 0x1ffff) >> 1);
    *g_wlTimReg_d7ac = half;
    *g_wlTimReg_d7b4 = g_wlTimVal_d7b0;
    *g_wlTimReg_d7b8 = half;
    dst[2] = half;
    *dst = (s16)g_wlTimVal_d7bc;
    *(vs16 *)(statep + 0x9a) = (s16)g_wlTimVal_d7c0 - (s16)period;
    *g_wlTimReg_d7c8 = (s16)g_wlTimVal_d7c4;
    *g_wlTimReg_d790 = g_wlTimVal_d7cc;
}
