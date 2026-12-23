/*
 * gui_sys_b.c  --  "sys" glue (block B) of the ARM7 GUI/WiFi firmware (Part 4)
 *
 * FUNCTIONAL RECONSTRUCTION (firmware "user" code, class USER?).
 * Rewritten from the Ghidra decompilation (arm7gui_decomp.c, base
 * 0x037F8000). This module groups the last 27 functions of the
 * "sys" component (addresses >= 0x037FB194, from thunk_OS_SetVAlarm @0x037FB194 to
 * WmspMakePortPacket @0x037FBC9C). It is mainly the real-time management
 * logic for the WiFi radio/contention states (modes 9 and 10), the
 * sequencing of message slots (IPC command queue) and the
 * collection/emission of descriptors of frames to transmit.
 *
 * IMPORTANT (faithfulness / honesty):
 *  - SDK/WM calls went through Thumb `thunk_*` veneers. Here each
 *    veneer is replaced by a direct call to an extern named after the
 *    real TARGET ADDRESS (original comment), e.g. OS_DisableInterrupts.
 *    The SDK name is NOT guessed when it is not certain: we keep
 *    sub_037Fxxxx + a `/ * ? probable role * /` comment.
 *  - The original generic names (WmspChildAdjustVSync1, WMSP_ParsePortPacket, ...) are
 *    kept for traceability with arm7gui.sym.txt.
 *  - No SDK function is reimplemented: they are only called.
 *  - Structures accessed via raw offsets (*piVar+0xd8, psVar[0x45],
 *    iVar+DAT_037fbxxx, ...) are left as pointer arithmetic
 *    faithful to the decompilation, since no struct layout is known. The
 *    many field offsets come from DAT_ (constants patched at
 *    link time): kept as typed `extern`s, to be disambiguated in Ghidra.
 *  - Functions with an unrecovered indirect jump ("UNRECOVERED_JUMPTABLE",
 *    veneer tail calls) are veneers/tail-calls: reproduced as a
 *    call through the target pointer when the address is known, otherwise
 *    flagged `/ * ? * /`.
 */

#include <nitro.h>
#include "fw_hw.h"

/* ================================================================== */
/* Externs: real targets of the thunk_* veneers (address in comment).   */
/* Roles inferred from the call context; uncertainties marked `?`.        */
/* ================================================================== */

/* thunk_OS_SetVAlarm / thunk_OS_SetVAlarm -> 0x037FEF9D (Thumb).
 * Heavily used: posts/fills a command-queue slot (id, ttl, ...).
 * Apparently variadic signature (4 or 5 args depending on the call). */
extern void OS_SetVAlarm();                       /* ARM7 boot 0x037FEF9C, through a veneer */

/* thunk_OS_CreateVAlarm / thunk_OS_CreateVAlarm -> 0x037FEFFD (Thumb). */
extern void OS_CreateVAlarm(int field);              /* ARM7 boot 0x037FEFFC, through a veneer */

/* thunk__s32_div_f / thunk__s32_div_f -> 0x03804BA4.
 * Shared "math" target (see other modules): 64-bit division/scale ? */
extern u32  _s32_div_f(int num, int den);       /* ARM7 boot 0x03804BA4, through a veneer */

/* thunk_OS_DisableInterrupts -> 0x037FF104 : save/lock state (IRQ off ?). */
extern u32  OS_DisableInterrupts(void);                   /* ARM7 boot 0x037FF104, through a veneer */
/* thunk_OS_RestoreInterrupts -> 0x037FF118 : restore/unlock state. */
extern void OS_RestoreInterrupts(u32 saved);              /* ARM7 boot 0x037FF118, through a veneer */

/* thunk_OS_LockMutex -> 0x037FE425 (Thumb) : enter critical section on ctx. */
extern void OS_LockMutex(int ctx);                /* ARM7 boot 0x037FE424, through a veneer */
/* thunk_OS_UnlockMutex -> 0x037FE3E1 (Thumb) : leave critical section. */
extern void OS_UnlockMutex(int ctx);                /* ARM7 boot 0x037FE3E0, through a veneer */

/* thunk_MI_DmaCopy16 -> 0x037FF244 : buffer copy/transform (see gui_boot.c). */
extern void MI_DmaCopy16(u32 a, void *src, void *dst, u32 len); /* ARM7 boot 0x037FF244, through a veneer */

/* ================================================================== */
/* Functions from other modules (boot/wifi) referenced here.          */
/* ================================================================== */
extern int   boot_get(void);                 /* 0x037f86fc : global context ptr */
extern void *boot_helper(void);              /* allocates a message slot (u16 buffer) */
extern void  WMSP_SetAllParams_part_3C(void *slot);        /* posts the filled message */

extern void  wifi_util(u32 a);               /* 0x037fc02c */
extern void  wifi_handler(u32 a);            /* 0x037fc074 */
extern void  wifi_proc(void);                /* 0x037fc1a0 */

/* Functions internal to this module, declared for use before definition. */
void WmspParentAdjustVSync(void);
void WmspChildAdjustVSync2(void);
void WmspChildAdjustVSync1(void);
void WmspExpendVRemain(void);
void WmspCalcVRemain(void);
void WmspSetVTSF(void);
/* WmspVAlarmHook / WmspFromVAlarmToWmspThread / WmspParentVAlarmMP : sys component (block A), external. */
extern void WmspVAlarmHook(void);                 /* 0x037fb138 */
extern void WmspFromVAlarmToWmspThread(void);               /* 0x037fb13c */
extern void WmspParentVAlarmMP(void);               /* 0x037fb15c */

/* ================================================================== */
/* DAT_ globals (field offsets / HW registers / patched constants).      */
/* Typed as well as possible; address in comment. To disambiguate in Ghidra. */
/* ================================================================== */

/* "Context ptr" offsets read from the global context (boot_get()).     */
extern int   g_sys_ctxOff_b1f8;   /* DAT_037fb1f8 */
extern int   g_sys_ctxOff_b234;   /* DAT_037fb234 */
extern int   g_sys_ctxOff_b278;   /* DAT_037fb278 */
extern int   g_sys_ctxOff_b2f0;   /* DAT_037fb2f0 */
extern int   g_sys_ctxOff_b39c;   /* DAT_037fb39c */
extern int   g_sys_ctxOff_b45c;   /* DAT_037fb45c */
extern int   g_sys_ctxOff_b56c;   /* DAT_037fb56c */
extern int   g_sys_ctxOff_b58c;   /* DAT_037fb58c */
extern int   g_sys_ctxOff_b5c4;   /* DAT_037fb5c4 */
extern int   g_sys_ctxOff_b5e8;   /* DAT_037fb5e8 */
extern int   g_sys_ctxOff_b610;   /* DAT_037fb610 */
extern int   g_sys_ctxOff_b6d4;   /* DAT_037fb6d4 */
extern int   g_sys_ctxOff_b918;   /* DAT_037fb918 */
extern int   g_sys_ctxOff_bb4c;   /* DAT_037fbb4c */
extern int   g_sys_ctxOff_bc7c;   /* DAT_037fbc7c */
extern int   g_sys_ctxOff_bff8;   /* DAT_037fbff8 */

/* WmspParentAdjustVSync : HW register + message constants. */
extern vu16 *g_hwReg_b1fc;        /* DAT_037fb1fc : HW 0x04000006 (VCOUNT) */
extern u32   g_sys_b200;          /* DAT_037fb200 */
extern u32   g_sys_b204;          /* DAT_037fb204 */

/* WmspChildVAlarmMP. */
extern u32   g_sys_b238;          /* DAT_037fb238 */

/* WmspChildAdjustVSync2. */
extern u32   g_sys_b27c;          /* DAT_037fb27c : threshold */
extern u32   g_sys_b280;          /* DAT_037fb280 */

/* WmspChildAdjustVSync1. */
extern vu32 *g_hwReg_b2f4;        /* DAT_037fb2f4 : 0x0380FFF0 */
extern u32   g_sys_b2f8;          /* DAT_037fb2f8 */

/* WmspExpendVRemain : classification thresholds + command register. */
extern u32   g_sys_b3a0;          /* DAT_037fb3a0 : low threshold */
extern vu16 *g_hwReg_b3a4;        /* DAT_037fb3a4 : HW 0x04000006 */
extern u32   g_sys_b3a8;          /* DAT_037fb3a8 : threshold */
extern u32   g_sys_b3ac;          /* DAT_037fb3ac : threshold */
extern u32   g_sys_b3b0;          /* DAT_037fb3b0 : threshold */
extern u32   g_sys_b3b4;          /* DAT_037fb3b4 : offset */

/* WmspCalcVRemain / WmspCalcVRemain_part_C : timer registers + masks. */
extern vu16 *g_hwTimerLo_b460;    /* DAT_037fb460 : HW 0x048080F8 */
extern vu16 *g_hwTimerHi_b464;    /* DAT_037fb464 : HW 0x048080FA */
extern vu16 *g_hwReg_b468;        /* DAT_037fb468 : HW 0x04000006 */
extern u32   g_sys_b46c;          /* DAT_037fb46c : mask */
extern u32   g_sys_b470;          /* DAT_037fb470 : base */
extern int   g_sys_b474;          /* DAT_037fb474 : step */
extern u32   g_sys_b478;          /* DAT_037fb478 : ceiling */

/* WmspSetVTSF. */
extern vu16 *g_hwReg_b4ac;        /* DAT_037fb4ac : HW 0x04000006 */
extern vu16 *g_hwTimerLo_b4b0;    /* DAT_037fb4b0 : HW 0x048080F8 */
extern vu16 *g_hwTimerHi_b4b4;    /* DAT_037fb4b4 : HW 0x048080FA */
extern vs16 *g_hwReg_b4b8;        /* DAT_037fb4b8 : 0x0380FFF0 */

/* WMSP_VAlarmIntr. */
extern u32   g_sys_b514;          /* DAT_037fb514 : command id */

/* WMSP_SetVAlarm. */
extern u32   g_sys_b570;          /* DAT_037fb570 */

/* WMSP_VAlarmSetMPData / WMSP_VAlarmSetMPData_part_34. */
extern u32   g_sys_b6d8;          /* DAT_037fb6d8 : counter ceiling */
extern u32   g_sys_b6dc;          /* DAT_037fb6dc : wifi_handler argument */
extern int   g_sys_b6e0;          /* DAT_037fb6e0 : field offset */

/* WmspGetTmptt / WmspGetTmptt_part_40. */
extern int   g_sys_b77c;          /* DAT_037fb77c : cost base */
extern vu16 *g_hwReg_b780;        /* DAT_037fb780 : HW 0x04000006 */
extern u32   g_sys_b784;          /* DAT_037fb784 : base */
extern int   g_sys_b788;          /* DAT_037fb788 : modulo/wrap */

/* WMSP_ParsePortPacket : scan table offsets + bit masks. */
extern int   g_sys_b91c;          /* DAT_037fb91c */
extern int   g_sys_b920;          /* DAT_037fb920 */
extern int   g_sys_b924;          /* DAT_037fb924 */
extern u32   g_sys_b928;          /* DAT_037fb928 */
extern u32   g_sys_b92c;          /* DAT_037fb92c : bit mask */
extern u32   g_sys_b930;          /* DAT_037fb930 : bit mask */
extern u32   g_sys_b934;          /* DAT_037fb934 : mask */

/* WMSP_FlushSendQueue : descriptor queue layout. */
extern int   g_sys_bb4c_dup;      /* (see g_sys_ctxOff_bb4c) */
extern int   g_sys_bb50;          /* DAT_037fbb50 : table step/stride */
extern int   g_sys_bb54;          /* DAT_037fbb54 : critical ctx offset */
extern int   g_sys_bb58;          /* DAT_037fbb58 : flag/counter */
extern u32   g_sys_bb5c;          /* DAT_037fbb5c : list head offset */
extern u32   g_sys_bb60;          /* DAT_037fbb60 : sentinel (null index) */
extern int   g_sys_bb64;          /* DAT_037fbb64 : tail offset */
extern int   g_sys_bb68;          /* DAT_037fbb68 */
extern int   g_sys_bb6c;          /* DAT_037fbb6c */
extern int   g_sys_bb70;          /* DAT_037fbb70 */

/* WMSP_PutSendQueue. */
extern int   g_sys_bc80;          /* DAT_037fbc80 : slot array base */
extern int   g_sys_bc84;          /* DAT_037fbc84 : per-queue index base */
extern int   g_sys_bc88;          /* DAT_037fbc88 : available size */
extern int   g_sys_bc8c;          /* DAT_037fbc8c : critical ctx offset */
extern int   g_sys_bc90;          /* DAT_037fbc90 : free list head */
extern u32   g_sys_bc94;          /* DAT_037fbc94 : sentinel (null index) */
extern int   g_sys_bc98;          /* DAT_037fbc98 : free list tail */

/* WmspMakePortPacket. */
extern int   g_sys_bffc;          /* DAT_037fbffc : critical ctx offset */
extern int   g_sys_c000;          /* DAT_037fc000 : "in progress" flag */
extern int   g_sys_c004;          /* DAT_037fc004 : table step/stride */
extern int   g_sys_c008;          /* DAT_037fc008 : per-queue heads offset */
extern int   g_sys_c00c;          /* DAT_037fc00c : per-queue tails offset */
extern u32   g_sys_c010;          /* DAT_037fc010 : sentinel (null index) */
extern u32   g_sys_c014;          /* DAT_037fc014 : mask */
extern int   g_sys_c018;          /* DAT_037fc018 : copy ctx offset */
extern int   g_sys_c01c;          /* DAT_037fc01c : seq counter offset */
extern int   g_sys_c020;          /* DAT_037fc020 : seq table base */
extern u32   g_sys_c024;          /* DAT_037fc024 : seq mask */
extern u32   g_sys_c028;          /* DAT_037fc028 : bit flag */

/* ================================================================== */
/* thunk_OS_SetVAlarm  --  Original: sys_helper @ 0x02303394                  */
/* Veneer/tail-call to 0x037FEF9D (posts/fills a command-queue slot).   */
/* The firmware calls the target with variable arguments                */
/* (see uses in WmspParentAdjustVSync/13/14/16); here tail-call without args.     */
/* ================================================================== */
void thunk_OS_SetVAlarm(void)
{
    OS_SetVAlarm();   /* ? post/fill cmd-queue slot (tail-call) */
}

/* ================================================================== */
/* WmspParentAdjustVSync  --  Original: sys_util @ 0x023033A0                     */
/* Increments a tick counter (+0xdc) capped at 0x3c; on overflow,       */
/* rewrites the command register then resets it. Posts a command.       */
/* ================================================================== */
void WmspParentAdjustVSync(void)
{
    int   ctx;
    int  *pslot;
    int   st;

    ctx   = boot_get();
    pslot = *(int **)(ctx + g_sys_ctxOff_b1f8);
    st    = *pslot;

    if (*(u16 *)(st + 0xdc) < 0x3c) {
        *(s16 *)(st + 0xdc) = *(s16 *)(st + 0xdc) + 1;
    } else {
        if (*g_hwReg_b1fc == 0xd3) {        /* HW 0x04000006 */
            *g_hwReg_b1fc = 0xd3;
        }
        *(u16 *)(*pslot + 0xdc) = 0;
    }

    WmspSetVTSF();
    OS_SetVAlarm(pslot + 0x34, g_sys_b200, 10, g_sys_b204, g_sys_b200);  /* ? post cmd */
}

/* ================================================================== */
/* WmspChildVAlarmMP  --  Original: WmspIndicateMlmeBeaconSend @ 0x02303408                   */
/* If the slot is in state 1 (+0x10), posts a command (200) and         */
/* restarts WmspFromVAlarmToWmspThread.                                                 */
/* ================================================================== */
void WmspChildVAlarmMP(void)
{
    int ctx;

    ctx = boot_get();
    if (*(int *)(**(int **)(ctx + g_sys_ctxOff_b234) + 0x10) == 1) {
        OS_SetVAlarm(*(int **)(ctx + g_sys_ctxOff_b234) + 0x34, 200, 10, g_sys_b238, 200); /* ? */
        WmspFromVAlarmToWmspThread();
    }
}

/* ================================================================== */
/* WmspChildAdjustVSync2  --  Original: WmspFreeBufOfWL @ 0x0230343C                   */
/* If the measurement (+0xd8) exceeds a threshold, resets the state     */
/* (+0x24) to 0, runs the classification (WmspExpendVRemain) then posts 0xf0. */
/* ================================================================== */
void WmspChildAdjustVSync2(void)
{
    int   ctx;
    int  *pslot;
    int   st;

    ctx   = boot_get();
    pslot = *(int **)(ctx + g_sys_ctxOff_b278);
    st    = *pslot;

    if (g_sys_b27c < *(u32 *)(st + 0xd8)) {
        *(u32 *)(st + 0x24) = 0;
    }

    WmspExpendVRemain();
    OS_SetVAlarm(pslot + 0x34, 0xf0, 10, g_sys_b280, 0xf0);  /* ? post cmd */
}

/* ================================================================== */
/* WmspChildAdjustVSync1  --  Original: sys_proc @ 0x02303484                     */
/* Reads a HW value (0x0380FFF0) into +0xd0; if it changes, updates     */
/* +0xd4 and recalibrates (WmspCalcVRemain). Depending on +0xd8, posts 0xf0 or */
/* 0xd2.                                                                 */
/* ================================================================== */
void WmspChildAdjustVSync1(void)
{
    int   ctx;
    int  *pslot;
    int   st;

    ctx   = boot_get();
    pslot = *(int **)(ctx + g_sys_ctxOff_b2f0);

    *(u32 *)(*pslot + 0xd0) = (u32)*g_hwReg_b2f4;   /* 0x0380FFF0 */
    st = *pslot;
    if (*(int *)(st + 0xd4) != *(int *)(st + 0xd0)) {
        *(int *)(st + 0xd4) = *(int *)(st + 0xd0);
        WmspCalcVRemain();
    }

    if (*(u32 *)(*pslot + 0xd8) < 0x8d) {
        *(u32 *)(*pslot + 0x24) = 1;
        OS_SetVAlarm(pslot + 0x34, 0xf0, 10, g_sys_b2f8, 0xf0);  /* ? post cmd */
    } else {
        OS_SetVAlarm(pslot + 0x34, 0xd2, 10, g_sys_b2f8, 0xd2);  /* ? post cmd */
    }
}

/* ================================================================== */
/* WmspExpendVRemain  --  Original: WmspIndicateMlmeBeaconRecv @ 0x023034FC                   */
/* Classifies the measurement +0xd8 into ranges: writes a code (0xd2/   */
/* 0xd1/0xd0/0xca) to the HW register 0x04000006 and adjusts +0xd8.     */
/* ================================================================== */
void WmspExpendVRemain(void)
{
    int   ctx;
    u32   meas;
    int  *pslot;

    ctx   = boot_get();
    pslot = *(int **)(ctx + g_sys_ctxOff_b39c);
    meas  = *(u32 *)(*pslot + 0xd8);

    if ((meas < 0x8d) || (g_sys_b3a0 < meas)) {
        if ((g_sys_b3a0 < meas) && (meas <= g_sys_b3a8)) {
            *g_hwReg_b3a4 = 0xd1;
            *(int *)(*pslot + 0xd8) = *(int *)(*pslot + 0xd8) - 0x82;
        } else if ((g_sys_b3a8 < meas) && (meas <= g_sys_b3ac)) {
            *g_hwReg_b3a4 = 0xd0;
            *(int *)(*pslot + 0xd8) = *(int *)(*pslot + 0xd8) - 0xc3;
        } else if ((g_sys_b3ac < meas) && (meas <= g_sys_b3b0)) {
            *g_hwReg_b3a4 = 0xca;
            *(int *)(*pslot + 0xd8) = *(int *)(*pslot + 0xd8) - g_sys_b3b4;
        }
    } else {
        *g_hwReg_b3a4 = 0xd2;
        *(int *)(*pslot + 0xd8) = *(int *)(*pslot + 0xd8) - 0x41;
    }
}

/* ================================================================== */
/* WmspCalcVRemain  --  Original: WMSP_RequestThread @ 0x023035B8                   */
/* Recomputes a threshold/phase from the timers (0x048080F8/FA) and the */
/* register 0x04000006, looking up the range in a table (+0xd0).        */
/* Ends with an unrecovered indirect jump (tail-call ? veneer).         */
/* NOTE: the guard `*timerLo < *timerLo` (HW re-read) is kept            */
/* faithfully -- side effect of reading volatile registers.              */
/* ================================================================== */
void WmspCalcVRemain(void)
{
    u16   hi;
    int   ctx;
    int   st;
    u32   val;
    int  *pslot;
    int   i;
    int   step;

    ctx   = boot_get();
    pslot = *(int **)(ctx + g_sys_ctxOff_b45c);

    *(int *)(*pslot + 0xd0) = *(int *)(*pslot + 0xd0) << 6;
    step = g_sys_b474;

    hi = *g_hwTimerHi_b464;
    if (*g_hwTimerLo_b460 < *g_hwTimerLo_b460) {   /* volatile HW re-read */
        hi = *g_hwTimerHi_b464;
    }
    val = ((((u32)((hi << 16) | *g_hwTimerLo_b460) & g_sys_b46c) * 2
            + (g_sys_b470 - (u32)*g_hwReg_b468) * 0x7f) >> 1) & g_sys_b46c;

    if (val < *(u32 *)(*pslot + 0xd0)) {
        *(u32 *)(*pslot + 0xd8) = 0;
    } else {
        for (i = 1; i < 0x1e; i++) {
            st = *pslot;
            if (val < *(u32 *)(st + 0xd0)) {
                *(u32 *)(st + 0xd8) = *(u32 *)(st + 0xd0) - val;
                if (g_sys_b478 < *(u32 *)(*pslot + 0xd8)) {
                    *(u32 *)(*pslot + 0xd8) = 0;
                }
                break;
            }
            *(int *)(st + 0xd0) = *(int *)(st + 0xd0) + step;
        }
    }

    /* WARNING (Ghidra): jumptable @0x037fb458 not recovered, treated as
     * an indirect jump -> tail-call to a state-dependent handler.
     * Unknown target: not reproduced (nothing fabricated). */
    /* ? (*UNRECOVERED_JUMPTABLE)(); */
}

/* ================================================================== */
/* WmspCalcVRemain_part_C  --  Original: WMSP_WL_ParamSetGameInfo @ 0x023035C4                   */
/* Variant of WmspCalcVRemain operating on a slot passed as parameter       */
/* (param_3) instead of the global context. Same range computation.    */
/* ================================================================== */
void WmspCalcVRemain_part_C(u32 param_1, u32 param_2, int *param_3)
{
    u16 hi;
    int st;
    u32 val;
    int i;
    int step;

    (void)param_1; (void)param_2;

    *(int *)(*param_3 + 0xd0) = *(int *)(*param_3 + 0xd0) << 6;
    step = g_sys_b474;

    hi = *g_hwTimerHi_b464;
    if (*g_hwTimerLo_b460 < *g_hwTimerLo_b460) {   /* volatile HW re-read */
        hi = *g_hwTimerHi_b464;
    }
    val = ((((u32)((hi << 16) | *g_hwTimerLo_b460) & g_sys_b46c) * 2
            + (g_sys_b470 - (u32)*g_hwReg_b468) * 0x7f) >> 1) & g_sys_b46c;

    if (val < *(u32 *)(*param_3 + 0xd0)) {
        *(u32 *)(*param_3 + 0xd8) = 0;
    } else {
        for (i = 1; i < 0x1e; i++) {
            st = *param_3;
            if (val < *(u32 *)(st + 0xd0)) {
                *(u32 *)(st + 0xd8) = *(u32 *)(st + 0xd0) - val;
                if (g_sys_b478 < *(u32 *)(*param_3 + 0xd8)) {
                    *(u32 *)(*param_3 + 0xd8) = 0;
                }
                break;
            }
            *(int *)(st + 0xd0) = *(int *)(st + 0xd0) + step;
        }
    }

    /* WARNING (Ghidra): jumptable @0x037fb458 not recovered -> tail-call,
     * unknown target, not reproduced. */
    /* ? (*UNRECOVERED_JUMPTABLE)(); */
}

/* ================================================================== */
/* WmspSetVTSF  --  Original: WMSP_IndicateThread @ 0x0230367C                   */
/* Samples the timers (0x048080F8/FA) and the register 0x04000006       */
/* to write a derived value into 0x0380FFF0.                            */
/* ================================================================== */
void WmspSetVTSF(void)
{
    u16 hi;

    hi = *g_hwTimerHi_b4b4;
    if (*g_hwTimerLo_b4b0 < *g_hwTimerLo_b4b0) {   /* volatile HW re-read */
        hi = *g_hwTimerHi_b4b4;
    }
    *g_hwReg_b4b8 = (s16)(((u32)((hi << 16) | *g_hwTimerLo_b4b0) * 2
                           + (u32)*g_hwReg_b4ac * (u32)-0x7f) >> 7);
}

/* ================================================================== */
/* WMSP_VAlarmIntr  --  Original: WMSP_WL_MaMp @ 0x023036BC                   */
/* Dispatches on a command code (200/0xd2/0xd3/0xf0/...) to the          */
/* corresponding handlers.                                              */
/* ================================================================== */
void WMSP_VAlarmIntr(u32 param_1)
{
    if (param_1 < 0xd4) {
        if (param_1 < 0xd2) {
            if (param_1 == 200) {
                WmspVAlarmHook();
                WmspChildAdjustVSync1();
            }
        } else if (param_1 == 0xd2) {
            WmspChildAdjustVSync2();
        } else if (param_1 == 0xd3) {
            WmspVAlarmHook();
            WmspParentAdjustVSync();
        }
    } else if (param_1 < 0xf1) {
        if (param_1 == 0xf0) {
            WmspChildVAlarmMP();
        }
    } else if (param_1 == g_sys_b514) {
        WmspParentVAlarmMP();
    }
}

/* ================================================================== */
/* WMSP_SetVAlarm  --  Original: WMSP_WL_ParamSetAll @ 0x02303718 (NB: distinct from */
/*                  WMSP_WL_ParamSetAll @0x037f98ac of block A)                   */
/* Depending on the sub-state (+0xe6: 1 or 2), posts command 0xd3 or 200 */
/* and resets the state (+0x24) and the measurement (+0xd8).             */
/* ================================================================== */
void WMSP_SetVAlarm(void)
{
    s16   sub;
    int   ctx;
    int  *pslot;

    ctx   = boot_get();
    pslot = *(int **)(ctx + g_sys_ctxOff_b56c);
    sub   = *(s16 *)(*pslot + 0xe6);

    if (sub == 1) {
        OS_SetVAlarm(pslot + 0x34, 0xd3, 10, g_sys_b570, 0xd3);  /* ? post cmd */
    } else if (sub == 2) {
        *(u32 *)(*pslot + 0x24) = 0;
        OS_SetVAlarm(pslot + 0x34, 200, 10, g_sys_b570, 200);    /* ? post cmd */
        *(u32 *)(*pslot + 0xd8) = 0;
    }
}

/* ================================================================== */
/* WMSP_SetVAlarm_part_38  --  Original: thunk__s32_div_f @ 0x02303750               */
/* Tail-call fragment (Ghidra does not recover the full prologue:       */
/* `unaff_r4` is an uninitialized register in the decomp). Posts a      */
/* command on (param_1+0xd0) then clears the current slot's measurement. */
/* UNCERTAIN: the origin of `unaff_r4` (current slot) is not            */
/* visible in the decompilation -- kept as is, to be checked in ASM.    */
/* ================================================================== */
void WMSP_SetVAlarm_part_38(int param_1, u32 param_2)
{
    int *cur_slot;   /* unaff_r4 : current slot inherited from the caller (?) */

    cur_slot = (int *)0;   /* ? real value = register R4 on entry (not recovered) */
    OS_SetVAlarm(param_1 + 0xd0, param_2, 10, g_sys_b570);   /* ? post cmd */
    if (cur_slot != 0) {
        *(u32 *)(*cur_slot + 0xd8) = 0;
    }
}

/* ================================================================== */
/* WMSP_InitVAlarm  --  Original: thunk_OS_SetAlarm @ 0x02303774               */
/* Calls the target 0x037FEFFD on field +0xd0 of the slot.             */
/* ================================================================== */
void WMSP_InitVAlarm(void)
{
    int ctx;

    ctx = boot_get();
    OS_CreateVAlarm(*(int *)(ctx + g_sys_ctxOff_b58c) + 0xd0);   /* ? update field */
}

/* ================================================================== */
/* thunk_OS_CreateVAlarm  --  Original: thunk__s32_div_f @ 0x02303794               */
/* Veneer/tail-call to 0x037FEFFD (see WMSP_InitVAlarm).                 */
/* ================================================================== */
void thunk_OS_CreateVAlarm(void)
{
    OS_CreateVAlarm(0);   /* tail-call; argument inherited from the caller */
}

/* ================================================================== */
/* WMSP_KickNextMP_Resume  --  Original: WMSP_WL_MlmeDeAuthenticate @ 0x023037A0                  */
/* In state 9, forwards an event (low word of param_1+4) to wifi_util. */
/* ================================================================== */
void WMSP_KickNextMP_Resume(int param_1)
{
    int ctx;

    ctx = boot_get();
    if (*(s16 *)**(int **)(ctx + g_sys_ctxOff_b5c4) == 9) {
        wifi_util(*(u32 *)(param_1 + 4) & 0xffff);
    }
}

/* ================================================================== */
/* WMSP_KickNextMP_Child  --  Original: WMSP_WL_MlmeJoin @ 0x023037C8                  */
/* In state 10, triggers wifi_proc.                                    */
/* ================================================================== */
void WMSP_KickNextMP_Child(void)
{
    int ctx;

    ctx = boot_get();
    if (*(s16 *)**(int **)(ctx + g_sys_ctxOff_b5e8) == 10) {
        wifi_proc();
    }
}

/* ================================================================== */
/* WMSP_KickNextMP_Child_part_14  --  Original: sys_get @ 0x023037DC                       */
/* Unconditional wrapper around wifi_proc.                             */
/* ================================================================== */
void WMSP_KickNextMP_Child_part_14(void)
{
    wifi_proc();
}

/* ================================================================== */
/* WMSP_KickNextMP_Parent  --  Original: WmspError @ 0x023037EC                  */
/* In state 9, forwards an event to wifi_handler.                      */
/* ================================================================== */
void WMSP_KickNextMP_Parent(int param_1)
{
    int ctx;

    ctx = boot_get();
    if (*(s16 *)**(int **)(ctx + g_sys_ctxOff_b610) == 9) {
        wifi_handler(*(u32 *)(param_1 + 4) & 0xffff);
    }
}

/* ================================================================== */
/* WMSP_VAlarmSetMPData  --  Original: WMSP_WL_MaKeyData @ 0x02303814                  */
/* Periodic tick in a critical section (0x037FF104/0x037FF118).        */
/* State 9: increments a capped credit (psVar4[0x1f]), and on a         */
/* 0 -> non-zero transition triggers wifi_handler; manages a delay      */
/* counter (psVar4[0x50]). State 10: on transition triggers wifi_proc.  */
/* ================================================================== */
void WMSP_VAlarmSetMPData(void)
{
    s16    prev;
    int    fire;
    int    ctx;
    s16   *st;
    u32    saved;

    ctx = boot_get();
    st  = (s16 *)**(int **)(ctx + g_sys_ctxOff_b6d4);

    st[0x46] = 1;
    if (*st == 9) {
        saved = OS_DisableInterrupts();              /* lock */
        prev = st[0x1f];
        st[0x1f] = st[0x1f] + st[0x1e];
        if (g_sys_b6d8 < (u16)st[0x1f]) {
            st[0x1f] = (s16)g_sys_b6d8;
        }
        fire = ((prev == 0) && (st[0x1f] != 0));
        OS_RestoreInterrupts(saved);                 /* unlock */

        if (fire) {
            wifi_handler(g_sys_b6dc);
        }
        if ((st[0x4b] == 1) && (st[0x50] = st[0x50] - 1, st[0x50] == 0)) {
            st[0x4f] = 1;
            st[0x50] = 0x3c;
        }
    } else if (*st == 10) {
        fire = 0;
        saved = OS_DisableInterrupts();              /* lock */
        if ((st[0x1d] == 1) && (*(int *)((int)st + g_sys_b6e0) != 1)) {
            fire = 1;
            st[0x1d] = 0;
        }
        OS_RestoreInterrupts(saved);                 /* unlock */

        if (fire) {
            wifi_proc();
        }
    }
}

/* ================================================================== */
/* WMSP_VAlarmSetMPData_part_34  --  Original: WMSP_WL_MlmeMeasureChannel @ 0x02303848                  */
/* Fragment of WMSP_VAlarmSetMPData (state 9 case) that Ghidra only recovered    */
/* partially: the slot (`unaff_r5`) and the saved state (passed to      */
/* 0x037FF118) are inherited from the caller and not visible in the decomp.*/
/* UNCERTAIN: prologue not recovered -- kept faithful, to check in ASM.  */
/* ================================================================== */
void WMSP_VAlarmSetMPData_part_34(u32 param_1, int param_2)
{
    int fire;
    int slot;     /* unaff_r5 : current slot inherited from the caller (?) */

    (void)param_1;

    slot = 0;     /* ? real value = register R5 on entry (not recovered) */

    if (g_sys_b6d8 < *(u16 *)(slot + 0x3e)) {
        *(s16 *)(slot + 0x3e) = (s16)g_sys_b6d8;
    }
    fire = ((param_2 != 0) && (*(s16 *)(slot + 0x3e) != 0));

    OS_RestoreInterrupts(0);   /* unlock; saved state inherited from the caller (?) */
    if (fire) {
        wifi_handler(g_sys_b6dc);
    }

    if ((*(s16 *)(slot + 0x96) == 1) &&
        (*(s16 *)(slot + 0xa0) = *(s16 *)(slot + 0xa0) - 1,
         *(s16 *)(slot + 0xa0) == 0)) {
        *(s16 *)(slot + 0x9e) = 1;
        *(s16 *)(slot + 0xa0) = 0x3c;
    }
}

/* ================================================================== */
/* WmspGetTmptt  --  Original: WMSP_WL_MlmeStart @ 0x02303914                  */
/* Computes an estimated duration/cost (popcount of a channel mask *    */
/* param_2, + base), samples 0x04000006 to derive a time budget         */
/* via the math target 0x03804BA4; if it is insufficient, forces 0.     */
/* Ends with an unrecovered indirect jump (tail-call).                  */
/* NOTE: the popcount loop includes an unconditional `i = i + 1`         */
/* (in addition to the conditional increment) -- reproduced faithfully.  */
/* ================================================================== */
void WmspGetTmptt(int param_1, int param_2, u32 param_3)
{
    int cost;
    int delta;
    u32 budget;
    u32 i;
    u32 bit;

    i   = 0;
    bit = 0;
    do {
        if ((param_3 & (1u << (bit & 0xff))) != 0) {
            i = (i + 1) & 0xffff;
        }
        i = i + 1;
    } while ((int)i < 0x10);

    cost  = i * param_2 + g_sys_b77c;
    delta = g_sys_b784 - (u32)*g_hwReg_b780;
    if (delta < 0) {
        delta = delta + g_sys_b788;
    }

    budget = _s32_div_f(delta * 0x7f, 0x14);   /* ? scale/division */
    if (budget * 10 < (u32)((param_1 + 0x22) * 4 + 0x60 + cost)) {
        budget = 0;
    }

    /* WARNING (Ghidra): jumptable @0x037fb77a not recovered -> tail-call
     * to a handler with (budget & 0xffff). Unknown target: not
     * reproduced. */
    /* ? (*UNRECOVERED_JUMPTABLE)(budget & 0xffff); */
    (void)budget;
}

/* ================================================================== */
/* WmspGetTmptt_part_40  --  Original: WMSP_EndMP_part_20 @ 0x02303954 (NB: distinct from */
/*                  WMSP_EndMP_part_20 @0x037fad40 of block A)                   */
/* Fragment of WmspGetTmptt (budget computation only) with an unrecovered */
/* prologue: `unaff_r4` (the cost) and the NG/OV flags come from          */
/* the caller. UNCERTAIN -- kept faithful, to be checked in ASM.         */
/* ================================================================== */
void WmspGetTmptt_part_40(int param_1)
{
    u32 budget;
    u32 cost;     /* unaff_r4 : inherited from the caller (?) */
    int wrap;     /* (in_NG != in_OV) : inherited flags -> wrap branch (?) */

    cost = 0;     /* ? real value = register R4 on entry */
    wrap = 0;     /* ? real condition = flag comparison on entry */

    if (wrap) {
        param_1 = param_1 + g_sys_b788;
    }
    budget = _s32_div_f(param_1 * 0x7f, 0x14);   /* ? scale/division */
    if (budget * 10 < cost) {
        budget = 0;
    }

    /* WARNING (Ghidra): jumptable @0x037fb77a not recovered -> tail-call
     * (budget & 0xffff). Unknown target: not reproduced. */
    /* ? (*UNRECOVERED_JUMPTABLE)(budget & 0xffff); */
    (void)budget;
}

/* ================================================================== */
/* thunk__s32_div_f  --  Original: thunk__s32_div_f @ 0x02303990              */
/* Veneer/tail-call to the math target 0x03804BA4.                    */
/* ================================================================== */
void thunk__s32_div_f(void)
{
    _s32_div_f(0, 0);   /* tail-call; arguments inherited from the caller */
}

/* ================================================================== */
/* WMSP_ParsePortPacket  --  Original: sys_handler @ 0x02303998               */
/* Walks a compact descriptor (param_3/param_4 = buffer/length)         */
/* of entries indexed by `param_1`, updates a bitmap table               */
/* (at iVar+DAT_..924) and, for the selected entries, allocates a        */
/* message slot (boot_helper) of type 0x82 then posts it (WMSP_SetAllParams_part_3C).  */
/* Queue/bitmap parsing logic faithful to the decomp.                    */
/* ================================================================== */
void WMSP_ParsePortPacket(u32 param_1, u32 param_2, u16 *param_3, u32 param_4, u32 param_5)
{
    u16    val0;
    u16    cell;
    int    first;
    int    ctx;
    int    base;
    int    extra;
    u16   *puVar7;
    u32    word;
    u32    cnt;
    int    consumed;
    u16    tag;
    int    payload;
    int    hasA;
    int    hasB;
    u16   *cursor;

    u32    local_c;     /* receives param_2 (first word read) */
    u16   *src;

    local_c = param_2;
    ctx = boot_get();
    ctx = **(int **)(ctx + g_sys_ctxOff_b918);

    if (((((param_4 != 0) && (param_4 <= *(u16 *)(ctx + g_sys_b91c))) &&
          (param_1 != *(u16 *)(ctx + g_sys_b920))) &&
         ((param_1 < 0x10 && (first = 1, (param_4 & 1) == 0)))) && (0 < (int)param_4)) {

        base   = ctx + g_sys_b924 + param_1 * 0x10;
        cursor = param_3;
        do {
            tag = (u16)g_sys_b928;
            if (first) {
                first = 0;
                src = (u16 *)&local_c;
            } else {
                param_4 = param_4 - 2;
                src = cursor;
                cursor = cursor + 1;
            }

            val0    = *src;
            word    = (u32)val0;
            payload = (word & 0xff) * 2;
            hasA    = (word & g_sys_b92c) == 0;
            hasB    = (word & g_sys_b930) == 0;

            extra = (hasA ? 0 : 2) + (hasB ? 0 : 2);
            consumed = payload + extra;
            param_4 = param_4 - consumed;
            if ((int)param_4 < 0) {
                return;
            }

            cnt = word & g_sys_b934;
            src = cursor + (word & 0xff);
            if (hasB) {
LAB_emit:
                if (((hasA) || (((u32)*src & (1 << (*(u16 *)(ctx + g_sys_b920) & 0xff))) != 0))
                    && ((val0 & 0xff) != 0)) {
                    puVar7 = (u16 *)boot_helper();
                    puVar7[0] = 0x82;
                    puVar7[1] = 0;
                    puVar7[2] = 0x15;
                    puVar7[3] = (s16)(cnt >> 8);
                    *(u32 *)(puVar7 + 4) = param_5;
                    *(u16 **)(puVar7 + 6) = cursor;
                    puVar7[8]   = (s16)payload;
                    puVar7[9]   = (s16)param_1;
                    puVar7[0x10] = *(u16 *)(ctx + g_sys_b920);
                    puVar7[0xd]  = tag;
                    WMSP_SetAllParams_part_3C(puVar7);
                }
            } else {
                int      off = ((cnt << 8) >> 0x10 & 7) * 2;
                u16     *pcell = (u16 *)(base + off);
                cell = *(u16 *)(base + off);
                tag = *src;
                word = (u32)tag;
                src = src + 1;
                if ((cell & 1) != 0) {
                    *pcell = tag << 1;
                    goto LAB_emit;
                }
                tag = (u16)((word << 0x11) >> 0x10);
                if (0x7f < (((u32)cell - ((word << 0x11) >> 0x10)) & 0xffff)) {
                    *pcell = tag;
                    goto LAB_emit;
                }
            }

            cursor = (u16 *)((int)cursor + consumed);
        } while (0 < (int)param_4);
    }
}

/* ================================================================== */
/* WMSP_FlushSendQueue  --  Original: WMSP_ParsePortPacket @ 0x02303B38             */
/* In a critical section (0x037FE425 / 0x037FE3E1), scans 4 queues       */
/* of 0x18-byte entries: for each non-eligible entry, allocates          */
/* a 0x81 slot (boot_helper/WMSP_SetAllParams_part_3C) and moves it to the free list,  */
/* otherwise decrements its TTL. Returns 1 if at least one entry remains.*/
/* (param_1 == 0: filtering mode by param_2.)                           */
/* ================================================================== */
u32 WMSP_FlushSendQueue(int param_1, u16 param_2)
{
    u16    val1;
    int    keep;
    int    stride;
    int    ctx;
    short *base;
    u16   *head;
    u16   *cur;
    u16    sentinel16;
    u32    sentinel;
    u32    idx;
    u32    prevIdx;
    u32    prevIdx2;
    short *file;
    u16   *slot;
    u32    ret;
    int    fileNo;

    ctx    = boot_get();
    stride = g_sys_bb50;
    base   = (short *)**(int **)(ctx + g_sys_ctxOff_bb4c);
    ret    = 0;

    if (*base == 9) {
        keep = 1;
    } else {
        if (*base != 10) {
            return 0;
        }
        keep = 0;
    }

    OS_LockMutex((int)base + g_sys_bb54);   /* enter critical */
    sentinel = g_sys_bb60;

    if (*(int *)((int)base + g_sys_bb58) == 0) {
        OS_UnlockMutex((int)base + g_sys_bb54);   /* leave critical */
        return 0;
    }

    {
        u16 mask = keep ? (u16)base[0x45] : 1;

        fileNo = 0;
        head = (u16 *)((int)base + g_sys_bb5c);
        file = base;
        do {
            sentinel16 = (u16)sentinel;
            val1 = *head;
            prevIdx  = sentinel;
            prevIdx2 = sentinel;

            while (idx = (u32)val1, idx != sentinel) {
                cur = (u16 *)((int)base + idx * 0x18 + stride);

                if ((((cur[2] & mask) == 0) || ((param_1 == 0 && ((param_2 & cur[2]) == 0)))) ||
                    (((cur[1] & 8) == 0) && (cur[5] == 0))) {
                    slot = (u16 *)boot_helper();
                    slot[0] = 0x81;
                    if ((cur[2] & mask) == 0) {
                        slot[1] = 0;
                        cur[2]  = 0;
                    } else if ((param_1 == 0) && ((param_2 & cur[2]) == 0)) {
                        slot[1] = 0;
                    } else {
                        if (param_1 == 0) {
                            cur[2] = cur[2] & param_2 & mask;
                        }
                        slot[1] = 0xf;
                    }
                    slot[4] = 0x14;
                    slot[5] = cur[1];
                    slot[6] = cur[2];
                    slot[7] = cur[3];
                    *(u32 *)(slot + 8)  = *(u32 *)(cur + 6);
                    *(u32 *)(slot + 10) = *(u32 *)(cur + 8);
                    *(u32 *)(slot + 0xc) = *(u32 *)(cur + 10);
                    slot[0xe] = cur[4];
                    WMSP_SetAllParams_part_3C(slot);

                    if (*cur == sentinel) {
                        head[1] = sentinel16;
                    }
                    *head = *cur;
                    *cur  = sentinel16;
                    if (*(u16 *)((int)base + g_sys_bb64) == sentinel) {
                        *(u16 *)((int)base + g_sys_bb68) = val1;
                    } else {
                        *(u16 *)((int)base + (u32)*(u16 *)((int)base + g_sys_bb64) * 0x18 + stride) =
                            val1;
                    }
                    *(u16 *)((int)base + g_sys_bb64) = val1;
                    idx      = prevIdx;
                    sentinel = prevIdx2;
                } else {
                    ret = 1;
                    if (cur[5] != 0) {
                        cur[5] = cur[5] - 1;
                    }
                    if (param_1 == 0) {
                        cur[2] = cur[2] & param_2;
                    }
                    if (*cur == sentinel) {
                        head[1] = sentinel16;
                    }
                    *head = *cur;
                    *cur  = sentinel16;
                    sentinel = idx;
                    if (prevIdx != g_sys_bb60) {
                        *(u16 *)((int)base + prevIdx * 0x18 + stride) = val1;
                        sentinel = prevIdx2;
                    }
                }
                prevIdx  = idx;
                prevIdx2 = sentinel;
                val1 = *head;
            }

            if (prevIdx != g_sys_bb60) {
                *(u16 *)((int)base + prevIdx * 0x18 + stride) =
                    *(u16 *)((int)file + g_sys_bb6c);
                if (*(u16 *)((int)file + g_sys_bb70) == g_sys_bb60) {
                    *(s16 *)((int)file + g_sys_bb70) = (s16)prevIdx;
                }
                *(u16 *)((int)file + g_sys_bb6c) = (u16)prevIdx2;
            }

            head = head + 2;
            file = file + 2;
            fileNo = fileNo + 1;
        } while (fileNo < 4);
    }

    *(u32 *)((int)base + g_sys_bb58) = 0;
    OS_UnlockMutex((int)base + g_sys_bb54);   /* leave critical */
    return ret;
}

/* ================================================================== */
/* WMSP_PutSendQueue  --  Original: WMSP_FlushSendQueue @ 0x02303D94             */
/* Inserts a descriptor of a frame to transmit into the list of queue   */
/* `param_1` (allocated from the free list, +0x18 per entry). Returns   */
/* 6 (rejected/full), 10 (free list empty) or 2 (success).              */
/* ================================================================== */
u32 WMSP_PutSendQueue(int param_1, u16 param_2, u16 param_3, u32 param_4, u16 param_5,
                  u32 param_6, u32 param_7)
{
    u16  idx;
    u16  sentinel16;
    int  ctx;
    u32  freeIdx;
    int  extra;
    u16 *slot;
    u16 *fileHead;
    int  slotBase;

    ctx = boot_get();
    ctx = **(int **)(ctx + g_sys_ctxOff_bc7c);
    slotBase = ctx + g_sys_bc80;
    fileHead = (u16 *)(ctx + g_sys_bc84 + param_1 * 4);

    if (param_5 == 0) {
        return 6;
    }
    extra = ((param_2 & 8) == 0) ? 0 : 2;
    if ((u32)*(u16 *)(ctx + g_sys_bc88) < (u32)param_5 + extra) {
        return 6;
    }

    OS_LockMutex(ctx + g_sys_bc8c);   /* enter critical */

    idx     = *(u16 *)(ctx + g_sys_bc90);
    freeIdx = (u32)idx;
    if (freeIdx == g_sys_bc94) {
        OS_UnlockMutex(ctx + g_sys_bc8c);   /* leave critical (free list empty) */
        return 10;
    }

    slot = (u16 *)(slotBase + freeIdx * 0x18);
    *(u16 *)(ctx + g_sys_bc90) = *(u16 *)(slotBase + freeIdx * 0x18);
    if (*(u16 *)(ctx + g_sys_bc98) == freeIdx) {
        *(u16 *)(ctx + g_sys_bc98) = (u16)g_sys_bc94;
    }

    slot[1] = param_2;
    slot[2] = param_3;
    *(u32 *)(slot + 6) = param_4;
    slot[3] = param_5;
    *(u32 *)(slot + 8)  = param_6;
    *(u32 *)(slot + 10) = param_7;

    sentinel16 = (u16)g_sys_bc94;
    slot[0] = sentinel16;
    slot[4] = sentinel16;
    slot[5] = *(u16 *)(ctx + 0x9c);

    if (fileHead[1] == g_sys_bc94) {
        *fileHead = idx;
    } else {
        *(u16 *)(slotBase + (u32)fileHead[1] * 0x18) = idx;
    }
    fileHead[1] = idx;

    OS_UnlockMutex(ctx + g_sys_bc8c);   /* leave critical */
    return 2;
}

/* ================================================================== */
/* WmspMakePortPacket  --  Original: WMSP_PutSendQueue @ 0x02303E9C             */
/* Collects (in a critical section) up to 4 queues of descriptors of     */
/* eligible frames into the output buffer (param_3..param_6),            */
/* serializing header/payload/sequence via 0x037FF244. Builds the        */
/* control fields (mode 9/10, masks, sequence number) and returns        */
/* the selected entries to the queues. Returns 1 (nothing/idle) or 0 (ok).*/
/* Queue and serialization logic reproduced faithfully.                  */
/* ================================================================== */
u32 WmspMakePortPacket(u32 param_1, int param_2, u16 *param_3, u16 *param_4, u16 *param_5,
                  u16 *param_6)
{
    u16    seqVal;
    int    isMode9;
    int    firstHdr;
    int    needTaIdx;
    int    ctx;
    u16    accCtrl;
    int    stride;
    short *base;
    u32    mask;
    u32    idx;
    int    fileBaseOff;
    u16   *file;
    u16   *fileTail;
    u32    masked;
    u32    prevIdx;
    u16   *cur;
    u32    seen;

    u16   *outCtrl;    /* local_80 : ptr to the current control word in the buffer */
    u32    totalLen;   /* local_58 */
    u32    fileNo;     /* local_50 */
    u16   *cells;      /* local_44 */
    u32    sentinel;   /* local_40 */

    ctx  = boot_get();
    base = (short *)**(int **)(ctx + g_sys_ctxOff_bff8);

    if (*base == 9) {
        isMode9 = 1;
    } else {
        if (*base != 10) {
            return 1;
        }
        isMode9 = 0;
    }

    accCtrl  = 0;
    *param_3 = 0;
    *param_5 = 0;
    *param_6 = 0;
    totalLen = 0;
    mask = isMode9 ? (u32)(u16)base[0x45] : 1;

    if (param_2 < 0) {
        return 1;
    }

    seen     = 0;
    firstHdr = 1;
    OS_LockMutex((int)base + g_sys_bffc);   /* enter critical */

    if (*(int *)((int)base + g_sys_c000) == 1) {
        OS_UnlockMutex((int)base + g_sys_bffc);   /* leave critical (already in progress) */
        return 1;
    }
    *(int *)((int)base + g_sys_c000) = 1;

    stride   = g_sys_c004;
    fileNo   = 0;
    needTaIdx = 0;   /* local_28 */
    /* local_24, local_20 : cost state flags, init 0 (see decomp). */
    outCtrl = param_3;

    while ((fileNo < 4) && (2 < param_2)) {
        fileBaseOff = fileNo * 4;
        file     = (u16 *)((int)base + fileBaseOff + g_sys_c008);
        fileTail = (u16 *)((int)base + fileBaseOff + g_sys_c00c);
        sentinel = g_sys_c010;
        idx      = (u32)*(u16 *)((int)base + fileBaseOff + g_sys_c008);
        cells    = file;

        while ((prevIdx = idx, prevIdx != g_sys_c010) && (2 < param_2)) {
            cur  = (u16 *)((int)base + prevIdx * 0x18 + stride);
            idx  = (1 << (cur[1] & 0xff)) & 0xffff;

            if ((seen & idx) == 0) {
                seen   = seen | idx;
                masked = cur[2] & mask;

                if ((!isMode9) || ((masked & ~(mask & param_1) & 0xfffffffe) == 0)) {
                    int hasTa  = (cur[1] & 8) != 0;
                    int hasMsk = (isMode9 && ((cur[2] | 1) != g_sys_c010));
                    int hdrLen;
                    int taLen;
                    int mskLen;

                    if ((cur[3] & 1) == 1) {
                        cur[3] = cur[3] + 1;
                    }

                    hdrLen = hasTa ? 2 : needTaIdx;   /* needTaIdx stands in for local_28 (0) */
                    taLen  = firstHdr ? 0 : 2;        /* local_24 -> 2 when !firstHdr */
                    mskLen = hasMsk ? 2 : 0;          /* local_20 -> 2 when bVar4 */

                    if ((int)(mskLen + (u32)cur[3] + taLen + hdrLen) <= param_2) {
                        u16 *payloadOut = param_4;

                        if (!firstHdr) {
                            *param_4 = 0;
                            payloadOut = param_4 + 1;
                            totalLen = (totalLen + 2) & 0xffff;
                            param_2 = param_2 - 2;
                            outCtrl = param_4;
                        }
                        *outCtrl = *outCtrl
                                 | (cur[1] << 8 & (u16)g_sys_c014)
                                 | (cur[3] >> 1 & 0xff);

                        MI_DmaCopy16(*(u32 *)(ctx + g_sys_c018),
                                     *(void **)(cur + 6), payloadOut, cur[3]);  /* ? copie charge */

                        {
                            u32 plen = (u32)cur[3];
                            param_4  = (u16 *)((int)payloadOut + (plen & 0xfffffffe));
                            totalLen = (totalLen + plen) & 0xffff;
                            param_2  = param_2 - plen;
                        }

                        if (hasTa) {
                            if ((cur[4] & 1) == 0) {
                                seqVal = (u16)((int)(u32)cur[4] >> 1) & (u16)g_sys_c024;
                            } else {
                                int so = (cur[1] & 7) * 2
                                       + (u32)*(u16 *)((int)base + g_sys_c01c) * 0x10;
                                seqVal = *(u16 *)((int)base + g_sys_c020 + so);
                                *(u16 *)((int)base + g_sys_c020 + so) = seqVal + 1;
                                cur[4] = seqVal << 1;
                            }
                            *param_4 = seqVal;
                            param_4  = param_4 + 1;
                            totalLen = (totalLen + 2) & 0xffff;
                            param_2  = param_2 - 2;
                        }

                        if (hasMsk) {
                            *outCtrl = *outCtrl | (u16)g_sys_c028;
                            *param_4 = (u16)masked;
                            param_4  = param_4 + 1;
                            totalLen = (totalLen + 2) & 0xffff;
                            param_2  = param_2 - 2;
                        }

                        if (firstHdr) {
                            firstHdr = 0;
                        }

                        if (cells[1] == prevIdx) {
                            cells[1] = (u16)sentinel;
                        }
                        *file = *cur;
                        *cur  = (u16)g_sys_c010;

                        {
                            u16 idx16 = (u16)prevIdx;
                            if ((u16)fileTail[1] == g_sys_c010) {
                                *fileTail = idx16;
                            } else {
                                *(u16 *)((int)base + (u32)(u16)fileTail[1] * 0x18 + stride) = idx16;
                            }
                            fileTail[1] = idx16;
                        }

                        seen    = seen & ~idx;
                        accCtrl = accCtrl | cur[2];
                        prevIdx = sentinel;

                        if (base[0x4c] == 1) {
                            goto LAB_done;
                        }
                    }
                }
            }

            sentinel = prevIdx;
            if (prevIdx == g_sys_c010) {
                idx   = (u32)*file;
                cells = file;
            } else {
                idx   = (u32)*(u16 *)((int)base + prevIdx * 0x18 + stride);
                cells = (u16 *)((int)base + prevIdx * 0x18 + stride);
            }
        }

        fileNo = (fileNo + 1) & 0xffff;
    }

LAB_done:
    *param_5 = accCtrl;
    *param_6 = (u16)totalLen;
    OS_UnlockMutex((int)base + g_sys_bffc);   /* leave critical */
    return 0;
}
