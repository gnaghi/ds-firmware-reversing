/*
 * gui_sys_a.c  --  "sys" glue of the ARM7 GUI/WiFi firmware (Part 4), first half.
 *
 * FUNCTIONAL RECONSTRUCTION (firmware "user" code, class USER?).
 * Rewritten from the Ghidra decompilation (arm7gui_decomp.c, base
 * 0x037F8000). This module groups the first 32 functions of the
 * "sys" component (from sys_helper @0x037f90c0 to WmspParentVAlarmMP @0x037fb15c,
 * addresses < 0x037FB194). It is the "system" glue layer of the WiFi GUI
 * state machine: receive/dispatch loop for WM messages (WMSP_IndicateThread,
 * sys_dispatch, sys_handler), builders of command messages pushed
 * into the queue (WMSP_WL_ParamSetGameInfo..WMSP_WL_MlmePowerManagement, WMSP_WL_ParamSetAll/6/7), and a few
 * notification helpers.
 *
 * IMPORTANT (faithfulness/honesty):
 *  - SDK/WM calls went through Thumb `thunk_*` veneers. Here each
 *    veneer is replaced by a direct call to an extern named after the
 *    real TARGET ADDRESS given in the original comment, e.g.
 *    MIi_CpuCopy16. The SDK name is NOT guessed when it is not certain:
 *    we keep sub_037Fxxxx + a `/ * ? probable role * /` comment.
 *    (Target addresses in the decomp comments are given at +1 = Thumb bit;
 *     brought back to the real even address.)
 *  - The original generic names (sys_helper, sys_proc, sys_util, ...) are
 *    kept for traceability with arm7gui.sym.txt.
 *  - No SDK function is reimplemented: they are only called.
 *  - Structures accessed via raw offsets (param+0x14, iVar7+0x46, ...)
 *    are left as pointer arithmetic faithful to the decompilation,
 *    since no struct layout is known. To be typed later.
 *  - Several message builders write the buffer returned by
 *    thunk_boot_helper (allocation of a u16 slot) then chain WMSP_WlRequest.
 */

#include <nitro.h>
#include "fw_hw.h"

/* ================================================================== */
/* Externs: real targets of the thunk_* veneers (address in comment).     */
/* Roles inferred from the call context; uncertainties marked `? `.       */
/* Consistent with the same targets already declared in gui_boot.c.       */
/* ================================================================== */

/* --- Shared copy / division (0x03804BA4): SDK helper? (MI_CpuCopy* /
 *     software division depending on the caller). Common target of the veneers
 *     thunk_sys_helper, thunk__s32_div_f, thunk__s32_div_f,
 *     thunk__s32_div_f. Variadic prototype for lack of a stable signature. */
extern void *_s32_div_f();

/* --- Target of thunk_OS_SetAlarm (0x037FEB08): 64-bit division/scale? */
extern void  OS_SetAlarm(void *dst, int q, int sign, u32 d, u32 e);

/* --- Target of thunk_OS_SetVAlarm (0x037FEF9C): field formatting/copy?
 *     (called from WmspParentVAlarmMP to fill a descriptor). */
extern void  OS_SetVAlarm(void *dst, u32 a, u32 b, u32 c, u32 d);

/* --- WM command queue (block 0x037FExxx/0x037FFxxx, SDK? wifi component). */
extern void  MI_DmaCopy16(u32 a, void *src, void *dst, u32 len); /* ARM7 boot 0x037FF244, through a veneer */
extern int   OS_SendMessage(void *ctx, void *buf, u32 mode);       /* ARM7 boot 0x037FE300, through a veneer */
extern void  OS_ReceiveMessage(void *ctx, void *buf, u32 mode);       /* ARM7 boot 0x037FE288, through a veneer */
extern void  OS_FreeToHeap(u32 a, u32 b, u32 c);                  /* ARM7 boot 0x037FE6D0, through a veneer */
extern void  MIi_CpuCopy16(void *src, void *dst, u32 len);        /* ARM7 boot 0x037FF334, through a veneer */
extern u32   OS_DisableInterrupts(void);                                 /* ARM7 boot 0x037FF104, through a veneer */
extern void  OS_RestoreInterrupts(u32 saved);                            /* ARM7 boot 0x037FF118, through a veneer */

/* --- Target of thunk___call_via_r1 (0x03805089 -> 0x03805088): sound
 *     component? (dispatches a handler by index; see table DAT_037f963c). */
extern void  __call_via_r1(void *msg, void *handler);

/* ================================================================== */
/* Functions from other modules (boot) referenced here.                 */
/* ================================================================== */
extern int   boot_get(void);                 /* 0x037f86f8 : global context ptr */
extern void *thunk_boot_helper(void);        /* 0x037F8208 -> 0x037F8370 ? allocate message slot (u16*) */
extern void  WMSP_SetAllParams_part_3C(void);        /* 0x037F83EC : posts the filled message */
extern void  thunk_WMSP_Wait4Wm9(void);        /* 0x037F90F0 -> 0x037F83B4 ? queue chaining/flush */
extern void  WMSP_AddRssiToList(u8 b);            /* 0x037f8298 : ring buffer push */
extern u32   WMSP_GetRssi8(u32 v);           /* 0x037f82b4 : maps a byte -> quality */
extern u16   WMSP_GetAverageLinkLevel(void);              /* 0x037f8240 : 16-byte checksum */
extern int   WMSP_WlRequest(u32 msg);           /* 0x037f8678 : finalizes/posts WM cmd */

/* sys functions outside this file (second half of the component). */
extern void  WMSP_ParsePortPacket(int a, u16 b, void *c, int d, void *e); /* 0x037fb798 */
extern int   WMSP_FlushSendQueue(int a, int b);                          /* 0x037fb938 */

/* boot component handlers referenced by sys_dispatch (gui_boot.c). */
extern void  WmspIndicateMlmeAuthenticate(int p);
extern void  boot_handler(int p);
extern void  WmspIndicateMlmeAssociate(int p);
extern void  WmspIndicateMlmeReAssociate(int p);
extern void  WmspIndicateMlmeDisAssociate(int p);
extern void  WmspIndicateMaFatalErr(int p);
extern void  WmspIndicateMaData(int p);
extern void  WmspIndicateMaMultiPollAck(int p);
extern void  WmspIndicateMaMultiPoll(int p);

/* ================================================================== */
/* DAT_ globals (RAM/HW). Typed as well as possible; address in comment. */
/* To be disambiguated in the Ghidra program.                           */
/* ================================================================== */

/* sys_handler: context offsets/fields and command buffers. */
extern void *g_sysh_300;        /* DAT_037f9300 : ptr-to-ptr offset of WM context */
extern u16  *g_sysh_304;        /* DAT_037f9304 : WM command buffer */
extern int   g_sysh_308;        /* DAT_037f9308 : CAM_SetPowerMgtMode_part_40 argument offset */
extern u16   g_sysh_30c;        /* DAT_037f930c : sentinel value (aid?) */
extern u32  *g_sysh_310;        /* DAT_037f9310 : WM command buffer (2) */

/* WmspIndicateMlmeBeaconRecv: context + buffers. */
extern int   g_sysp2_3f8;       /* DAT_037f93f8 : context ptr-to-ptr offset */
extern u16  *g_sysp2_3fc;       /* DAT_037f93fc : WM command buffer */
extern int   g_sysp2_400;       /* DAT_037f9400 : CAM_SetPowerMgtMode_part_40 argument offset */

/* WmspFreeBufOfWL: argument offsets for the WSetMode_part_5C notification. */
extern int   g_sysu3_454;       /* DAT_037f9454 */
extern int   g_sysu3_458;       /* DAT_037f9458 */

/* sys_dispatch: table of thresholds/cases (message ids). */
extern int   g_sysd_57c;        /* DAT_037f957c : receive queue ptr offset */
extern int   g_sysd_580;        /* DAT_037f9580 : low threshold */
extern int   g_sysd_584;        /* DAT_037f9584 : id (WmspIndicateMaData) */
extern int   g_sysd_588;        /* DAT_037f9588 : middle threshold */
extern int   g_sysd_58c;        /* DAT_037f958c : id (sys_handler) */
extern int   g_sysd_590;        /* DAT_037f9590 : id (WmspIndicateMaFatalErr) */

/* WMSP_IndicateThread: filter masks for received messages. */
extern u32   g_sysu4_5ec;       /* DAT_037f95ec : main mask */
extern u32   g_sysu4_5f0;       /* DAT_037f95f0 : excluded value */

/* WMSP_RequestThread: sound dispatch tables/offsets. */
extern int   g_sysp3_63c;       /* DAT_037f963c : handler table (indexed by id) */
extern int   g_sysp3_640;       /* DAT_037f9640 : context ptr-to-ptr offset */

/* WMSP_WL_ParamSetGameInfo / WMSP_WL_ParamSetAll: message field init values. */
extern u16   g_sysp4_7d8;       /* DAT_037f97d8 */
extern u16   g_sysu5_8e4;       /* DAT_037f98e4 */

/* WMSP_WL_MaMp / WMSP_WL_MaKeyData: message field init values + stack offset. */
extern u16   g_sysp5_940;       /* DAT_037f9940 */
extern int   g_sysp5_944;       /* DAT_037f9944 : offset used to access stack args */
extern u16   g_sysp6_984;       /* DAT_037f9984 */

/* WmspFromVAlarmToWmspThread: WM command buffer. */
extern u32  *g_sysu10_158;      /* DAT_037fb158 */

/* WmspParentVAlarmMP: context offsets + value passed to thunk_OS_SetVAlarm. */
extern int   g_sysu11_188;      /* DAT_037fb188 : context ptr-to-ptr offset */
extern u32   g_sysu11_18c;      /* DAT_037fb18c : constant argument */

/* ================================================================== */
/* sys_helper / thunk__s32_div_f  --  Original: sys_helper @ 0x023012C0,    */
/*                                          thunk__s32_div_f @ 0x023012CC   */
/* Thumb tail-jumps to the shared helper 0x03804BA4 (copy/division).    */
/* Reproduced as direct calls (the real args travel in registers;       */
/* not visible in the decomp -> call without arguments).                */
/* ================================================================== */
void sys_helper(void)
{
    _s32_div_f();             /* ? shared copy/division helper */
}

void thunk__s32_div_f(void)
{
    _s32_div_f();             /* ? shared copy/division helper */
}

/* ================================================================== */
/* thunk_OS_SetAlarm  --  Original: thunk_OS_SetAlarm @ 0x023012D8                */
/* Tail-jump to 0x037FEB08 (64-bit division/scale ?).                   */
/* ================================================================== */
void thunk_OS_SetAlarm(void)
{
    OS_SetAlarm(0, 0, 0, 0, 0); /* ? real args in registers, not bound */
}

/* ================================================================== */
/* sys_proc  --  Original: sys_proc @ 0x02301300                        */
/* On a beacon/scan frame (param_2==0): walks the entries               */
/* (count at +0x14, stride at +0x16, byte at +0x1d) and keeps the       */
/* minimum quality via WMSP_GetRssi8, then pushes it (WMSP_AddRssiToList).   */
/* For param_2!=0: quality forced to 4. ? radio link evaluation.        */
/* ================================================================== */
void sys_proc(int param_1, int param_2)
{
    u32 best;
    int i;

    boot_get();                 /* side effect (see decomp); result ignored */
    best = 0xff;
    if (param_2 == 0) {
        if (*(short *)(param_1 + 0x14) == 0)
            return;
        for (i = 0; i < (int)(u32)*(u16 *)(param_1 + 0x14); i++) {
            u32 q = WMSP_GetRssi8(*(u8 *)(param_1 + i * (u32)*(u16 *)(param_1 + 0x16) + 0x1d));
            if (q < best)
                best = q;
        }
    } else {
        best = 4;
    }
    WMSP_AddRssiToList(best & 0xff);
}

/* ================================================================== */
/* sys_handler  --  Original: sys_handler @ 0x02301350                  */
/* Core processing of a WM receive frame. Depending on the context      */
/* state: copies the frame (CAM_SetPowerMgtMode_part_40), evaluates the quality        */
/* (sys_proc), updates the entry counters/ages, dispatches the          */
/* sub-frames (WMSP_ParsePortPacket/3), allocates and posts several messages   */
/* (thunk_boot_helper + WMSP_SetAllParams_part_3C), swaps the double buffer     */
/* (field 0x46) in a critical section (CAM_AllocateAID_part_14/10) and, if needed,   */
/* sends back a WM command (WSetMainAntenna_part_48) with a failure notification.  */
/* ? main "data/beacon received" handler.                              */
/* ================================================================== */
void sys_handler(int param_1)
{
    u16   uVar1;
    short sVar2;
    BOOL  bVar3;
    u16  *puVar8;
    int   iVar7;
    int   iVar9;
    short *psVar10;
    u32   uVar11;
    u16  *puVar12;
    int   i;

    iVar7 = boot_get();
    iVar7 = **(int **)(iVar7 + (int)g_sysh_300);
    bVar3 = FALSE;
    if (*(int *)(iVar7 + 0x10) == 0)
        return;

    if (*(short *)(param_1 + 0x12) == 0) {
        psVar10 = *(short **)(iVar7 + (u32)*(u16 *)(iVar7 + 0x46) * 4 + 0x4c);
        iVar9 = boot_get();
        MI_DmaCopy16(*(u32 *)(iVar9 + g_sysh_308), (void *)(param_1 + 0x10), psVar10,
                     *(u16 *)(iVar7 + 0x4a));
        /* decomp: sys_proc(param_1, *psVar10, *(u16*)(iVar7+0x96)); 3rd arg
         * = Ghidra artifact (sys_proc only takes 2). The 2 real ones are kept. */
        sys_proc(param_1, *psVar10);
        *(u16 *)(iVar7 + 0xbc) = WMSP_GetAverageLinkLevel();
        puVar12 = (u16 *)(psVar10 + 5);
        for (i = 0; i < (u16)psVar10[2]; i++) {
            uVar1 = *puVar12;
            if ((1 < uVar1) && (uVar1 != g_sysh_30c)) {
                *puVar12 = uVar1 - 2;
                *(u16 *)(iVar7 + 0x8a) =
                    *(u16 *)(iVar7 + 0x8a) | (u16)(1 << (puVar12[2] & 0xff));
                if (*puVar12 != 0)
                    WMSP_ParsePortPacket(puVar12[2], puVar12[4], puVar12 + 5, *puVar12, psVar10);
            }
            puVar12 = (u16 *)((int)puVar12 + (u32)(u16)psVar10[3]);
        }
        WMSP_FlushSendQueue(0, *psVar10);
        if ((*psVar10 != 0) && (*(short *)(iVar7 + 0x9a) == 0) && (*(short *)(iVar7 + 0x3c) != 0))
            bVar3 = TRUE;

        puVar8 = (u16 *)thunk_boot_helper();
        puVar8[0] = 0xe;
        puVar8[1] = 0;
        puVar8[2] = 0xb;
        *(short **)(puVar8 + 4) = psVar10;
        WMSP_SetAllParams_part_3C();
        thunk_WMSP_Wait4Wm9();
        *(u16 *)(iVar7 + 0x46) = *(u16 *)(iVar7 + 0x46) ^ 1;

        OS_DisableInterrupts();             /* CAM_AllocateAID_part_14 : enter critical section ? */
        if (!bVar3)
            *(short *)(iVar7 + 0x3e) = *(short *)(iVar7 + 0x3e) + -1;
        sVar2 = *(short *)(iVar7 + 0x3e);
        OS_RestoreInterrupts(0);            /* CAM_AllocateAID_part_28 : leave critical section ? */

        if (sVar2 != 0) {
            uVar11 = g_sysh_30c;
            if (bVar3)
                uVar11 = (u32)*(u16 *)(param_1 + 0x10);
            iVar7 = boot_get();
            g_sysh_310[0] = 0x25;
            g_sysh_310[1] = uVar11;
            iVar9 = OS_SendMessage((void *)(iVar7 + 100), g_sysh_310, 0); /* WSetMainAntenna_part_48 */
            if ((iVar9 == 0) && (*(int *)(iVar7 + (int)g_sysh_300) != 0)) {
                puVar8 = (u16 *)thunk_boot_helper();
                puVar8[0] = 0x80;
                puVar8[1] = 8;
                puVar8[2] = 0x16;
                puVar8[3] = 0x25;
                WMSP_SetAllParams_part_3C();
            }
        }
    } else {
        g_sysh_304[0] = 0x27;
        g_sysh_304[1] = (u16)*(u16 *)(iVar7 + 0x42);
        iVar7 = boot_get();
        iVar7 = OS_SendMessage((void *)(iVar7 + 100), g_sysh_304, 0); /* WSetMainAntenna_part_48 */
        if (iVar7 == 0) {
            puVar8 = (u16 *)thunk_boot_helper();
            puVar8[0] = 0x80;
            puVar8[1] = 8;
            puVar8[2] = 0x16;
            puVar8[3] = 0x27;
            WMSP_SetAllParams_part_3C();
        }
    }
}

/* ================================================================== */
/* sys_util  --  Original: sys_util @ 0x0230152C                        */
/* Posts a short message (type 0xc, field +8 = 8). ? notification.      */
/* ================================================================== */
void sys_util(void)
{
    u16 *m = (u16 *)thunk_boot_helper();
    m[0] = 0xc;
    m[1] = 0;
    m[4] = 8;
    WMSP_SetAllParams_part_3C();
}

/* ================================================================== */
/* WmspIndicateMlmeBeaconRecv  --  Original: WmspIndicateMlmeBeaconRecv @ 0x0230154C                    */
/* Reply to a request (types 8/10): if the session id matches          */
/* (field +0x5d == param+0x44), builds a 0x80 message copying           */
/* the payload (CAM_SetPowerMgtMode_part_40); otherwise sends back WM command 0x24 and,*/
/* on failure, posts an error message. ? ack/handshake.                */
/* ================================================================== */
void WmspIndicateMlmeBeaconRecv(int param_1)
{
    short  sVar1;
    int    iVar3;
    u16   *puVar4;
    short *psVar5;
    u32  **puVar6;

    iVar3 = boot_get();
    puVar6 = *(u32 ***)(iVar3 + g_sysp2_3f8);
    psVar5 = (short *)*puVar6;
    sVar1 = *psVar5;
    if ((sVar1 != 8) && (sVar1 != 10))
        return;

    if (psVar5[0x5d] == *(short *)(param_1 + 0x44)) {
        puVar4 = (u16 *)thunk_boot_helper();
        puVar4[0] = 0x80;
        puVar4[1] = 0;
        puVar4[2] = 0x10;
        puVar4[3] = *(u16 *)(param_1 + 0x44);
        puVar4[4] = *(u16 *)*puVar6;
        puVar4[5] = *(u16 *)(param_1 + 0x16);
        if ((u16)puVar4[5] < 0x81) {
            MI_DmaCopy16(*(u32 *)(iVar3 + g_sysp2_400), (void *)(param_1 + 0x3c), puVar4 + 6,
                         ((u16)puVar4[5] + 1) & 0xfffffffe);
        }
        WMSP_SetAllParams_part_3C();
    } else {
        g_sysp2_3fc[0] = 0x24;
        g_sysp2_3fc[1] = 1;
        iVar3 = boot_get();
        iVar3 = OS_SendMessage((void *)(iVar3 + 100), g_sysp2_3fc, 0); /* WSetMainAntenna_part_48 */
        if (iVar3 == 0) {
            puVar4 = (u16 *)thunk_boot_helper();
            puVar4[0] = 0x80;
            puVar4[1] = 8;
            puVar4[2] = 0x16;
            puVar4[3] = 0x24;
            WMSP_SetAllParams_part_3C();
        }
    }
}

/* ================================================================== */
/* WmspIndicateMlmeBeaconSend  --  Original: WmspIndicateMlmeBeaconSend @ 0x02301604                    */
/* Posts a short message (type 8, field +8 = 2). ? notification.       */
/* ================================================================== */
void WmspIndicateMlmeBeaconSend(void)
{
    u16 *m = (u16 *)thunk_boot_helper();
    m[0] = 8;
    m[1] = 0;
    m[4] = 2;
    WMSP_SetAllParams_part_3C();
}

/* ================================================================== */
/* sys_get  --  Original: sys_get @ 0x02301624                          */
/* "Default" case of the dispatch: does nothing (faithful stub).       */
/* ================================================================== */
void sys_get(void)
{
}

/* ================================================================== */
/* WmspFreeBufOfWL  --  Original: WmspFreeBufOfWL @ 0x02301628                    */
/* In a critical section (CAM_AllocateAID_part_14/10), posts a notification          */
/* (WSetMode_part_5C) with two args read from the context. Called at the    */
/* end of every sys_dispatch pass.                                      */
/* ================================================================== */
void WmspFreeBufOfWL(u32 param_1)
{
    int iVar1;
    u32 saved;

    iVar1 = boot_get();
    saved = OS_DisableInterrupts();         /* CAM_AllocateAID_part_14 : lock ? */
    OS_FreeToHeap(*(u32 *)(iVar1 + g_sysu3_454), *(u32 *)(iVar1 + g_sysu3_458), param_1); /* WSetMode_part_5C */
    OS_RestoreInterrupts(saved);            /* CAM_AllocateAID_part_28 : unlock ? */
}

/* ================================================================== */
/* sys_dispatch  --  Original: sys_dispatch @ 0x02301684                */
/* Routes a received message (id at +0xc) to the appropriate handler by */
/* configurable thresholds/ids (DAT_037f9580..9590) and a fixed switch  */
/* (0x84..0x8d). Always ends with WmspFreeBufOfWL (except early exits).      */
/* ================================================================== */
void sys_dispatch(int param_1)
{
    int iVar1;
    u32 uVar2;

    iVar1 = boot_get();
    if (*(int *)(iVar1 + g_sysd_57c) == 0)
        return;
    iVar1 = boot_get();
    if (*(short *)**(int **)(iVar1 + g_sysd_57c) == 1)
        return;

    uVar2 = (u32)*(u16 *)(param_1 + 0xc);
    if (g_sysd_580 < (int)uVar2) {
        if (g_sysd_588 < (int)uVar2) {
            if (uVar2 == (u32)g_sysd_590) {
                WmspIndicateMaFatalErr(param_1);
                goto done;
            }
        } else {
            if (g_sysd_588 <= (int)uVar2) {
                WmspIndicateMaMultiPollAck(param_1);
                goto done;
            }
            if (uVar2 == (u32)g_sysd_58c) {
                sys_handler(param_1);
                goto done;
            }
        }
        sys_get();
        goto done;
    }

    if (g_sysd_580 <= (int)uVar2) {
        WmspIndicateMaMultiPoll(param_1);
        goto done;
    }

    if (uVar2 < 0x8e) {
        switch (uVar2) {
        case 0x84: WmspIndicateMlmeAuthenticate(param_1);  break;
        case 0x85: boot_handler(param_1); break;
        case 0x86: WmspIndicateMlmeAssociate(param_1);  break;
        case 0x87: WmspIndicateMlmeReAssociate(param_1);  break;
        case 0x88: WmspIndicateMlmeDisAssociate(param_1); break;
        case 0x8b: sys_util(/*param_1*/); break;
        case 0x8c: WmspIndicateMlmeBeaconSend(/*param_1*/); break;
        case 0x8d: WmspIndicateMlmeBeaconRecv(param_1);   break;
        default:   sys_get();             break;
        }
    } else if (uVar2 == (u32)g_sysd_584) {
        WmspIndicateMaData(param_1);
    } else {
        sys_get();
    }

done:
    WmspFreeBufOfWL(param_1);
}

/* ================================================================== */
/* WMSP_IndicateThread  --  Original: WMSP_IndicateThread @ 0x02301794                    */
/* Endless receive loop: receives a message (WSetDiversity_part_6C),             */
/* filters by mask, processes (sys_dispatch) or recycles (WSetMainAntenna_part_48).*/
/* ? pump thread/loop for incoming WM messages.                        */
/* ================================================================== */
void WMSP_IndicateThread(void)
{
    u32 mask;
    int iVar2;
    u32 uVar3;
    int local_18;

    iVar2 = boot_get();
    mask = g_sysu4_5ec;
    for (;;) {
        for (;;) {
            OS_ReceiveMessage((void *)(iVar2 + 0x1c), &local_18, 1); /* WSetDiversity_part_6C : recv */
            uVar3 = *(u16 *)(local_18 + 0xc) & mask;
            if (((uVar3 != 0) && (uVar3 != g_sysu4_5f0)) ||
                ((*(u16 *)(local_18 + 0xc) & 0x80) == 0))
                break;
            sys_dispatch(local_18);
        }
        OS_SendMessage((void *)(iVar2 + 0x40), (void *)local_18, 1); /* WSetMainAntenna_part_48 : recycle */
    }
}

/* ================================================================== */
/* WMSP_RequestThread  --  Original: WMSP_RequestThread @ 0x023017F8                    */
/* Endless processing loop for messages with id <= 0x27: receives      */
/* (WSetDiversity_part_6C), marks the context "busy" (field +4=1, +2=id),        */
/* dispatches to the handler indexed by id (table DAT_037f963c) via the */
/* 0x03805088 veneer, then releases (busy=0). ? command thread.        */
/* ================================================================== */
void WMSP_RequestThread(void)
{
    u16  uVar1;
    int  iVar2;
    int  iVar3;
    int  iVar4;
    u16 *local_18;

    iVar4 = boot_get();
    iVar3 = g_sysp3_640;
    iVar2 = g_sysp3_63c;
    for (;;) {
        do {
            OS_ReceiveMessage((void *)(iVar4 + 100), &local_18, 1); /* WSetDiversity_part_6C : recv */
            uVar1 = *local_18;
        } while (0x27 < uVar1);

        *(u32 *)(**(int **)(iVar4 + iVar3) + 4) = 1;
        *(u16 *)(**(int **)(iVar4 + iVar3) + 2) = uVar1;
        __call_via_r1(local_18, *(void **)(iVar2 + (u32)uVar1 * 4)); /* UpdateApList_part_8C ? dispatch handler */
        *(u32 *)(**(int **)(iVar4 + iVar3) + 4) = 0;
    }
}

/* ================================================================== */
/* WM command message builders.                                         */
/* All follow the same pattern: clear the header (6 u16),               */
/* set an opcode (field [6]) and a length (field [7]), fill in          */
/* the payload, copy the type byte at the end and chain                 */
/* WMSP_WlRequest; return a pointer into the buffer (field [len+8]).       */
/* WMSP_WL_ParamSetGameInfo @0x037f9780, WMSP_WL_ParamSetAll @0x037f98ac, WMSP_WL_MaMp..12, etc.  */
/* ================================================================== */

/* WMSP_WL_ParamSetGameInfo  --  Original: WMSP_WL_ParamSetGameInfo @ 0x02301980 */
u16 *WMSP_WL_ParamSetGameInfo(u16 *param_1, int param_2, u32 param_3)
{
    u16 uVar1;
    short sVar2;

    boot_get();
    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = g_sysp4_7d8;
    sVar2 = (short)(u32)_s32_div_f(/*param_2 + 1, 2*/); /* thunk__s32_div_f : division by 2 ? */
    param_1[7] = sVar2 + 1;
    param_1[8] = (u16)(short)param_2;
    MIi_CpuCopy16((void *)param_3, param_1 + 9, param_2); /* CAM_IncFrameCount : copy payload */
    uVar1 = param_1[7];
    param_1[uVar1 + 8] = param_1[6];
    param_1[uVar1 + 9] = 1;
    WMSP_WlRequest((u32)param_1);
    return param_1 + uVar1 + 8;
}

/* WMSP_WL_ParamSetAll  --  Original: WMSP_WL_ParamSetAll @ 0x02301AAC */
u16 *WMSP_WL_ParamSetAll(u16 *param_1)
{
    u16 uVar1;

    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = g_sysu5_8e4;
    param_1[7] = 0x48;
    uVar1 = param_1[7];
    param_1[uVar1 + 8] = param_1[6];
    param_1[uVar1 + 9] = 1;
    WMSP_WlRequest((u32)param_1);
    return param_1 + uVar1 + 8;
}

/* WMSP_WL_MaMp  --  Original: WMSP_WL_MaMp @ 0x02301AE8 */
/* Copies 5 u16 + 1 u32 read from the caller's stack (accessed via the  */
/* offset DAT_037f9944); stack arithmetic faithful to the decomp.      */
u16 *WMSP_WL_MaMp(u16 *param_1, u16 param_2, u16 param_3, u16 param_4,
                u16 sp08, u16 sp0c, u16 sp10, u16 sp14, u16 sp18, u32 sp_extra)
{
    u16 uVar1;

    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = g_sysp5_940;
    param_1[7] = 10;
    param_1[8] = param_2;
    param_1[9] = param_3;
    param_1[10] = param_4;
    /* Fields [0xb]..[0x10] come from the caller's stack
     * (offset DAT_037f9944). The content is reproduced faithfully. */
    param_1[0xb] = sp08;
    param_1[0xc] = sp0c;
    param_1[0xd] = sp10;
    param_1[0xe] = sp14;
    param_1[0xf] = sp18;
    *(u32 *)(param_1 + 0x10) = sp_extra;
    uVar1 = param_1[7];
    param_1[uVar1 + 8] = param_1[6];
    param_1[uVar1 + 9] = 1;
    WMSP_WlRequest((u32)param_1);
    return param_1 + uVar1 + 8;
}

/* WMSP_WL_MaKeyData  --  Original: WMSP_WL_MaKeyData @ 0x02301B48 */
u16 *WMSP_WL_MaKeyData(u16 *param_1, u16 param_2, u16 param_3, u32 param_4)
{
    u16 uVar1;

    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = g_sysp6_984;
    param_1[7] = 4;
    param_1[8] = param_2;
    param_1[9] = param_3;
    *(u32 *)(param_1 + 10) = param_4;
    uVar1 = param_1[7];
    param_1[uVar1 + 8] = param_1[6];
    param_1[uVar1 + 9] = 1;
    WMSP_WlRequest((u32)param_1);
    return param_1 + uVar1 + 8;
}

/* WMSP_WL_MlmeMeasureChannel  --  Original: WMSP_WL_MlmeMeasureChannel @ 0x02301B88 */
u16 *WMSP_WL_MlmeMeasureChannel(u16 *param_1, u16 param_2, u16 param_3, u16 param_4, u32 param_5)
{
    u16 uVar1;

    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 10;
    param_1[7] = 0xc;
    param_1[8] = 0;
    param_1[9] = param_2;
    param_1[10] = param_3;
    param_1[0xb] = param_4;
    MIi_CpuCopy16((void *)param_5, param_1 + 0xc, 0x10); /* CAM_IncFrameCount : copy payload */
    uVar1 = param_1[7];
    param_1[uVar1 + 8] = param_1[6];
    param_1[uVar1 + 9] = 0x12;
    WMSP_WlRequest((u32)param_1);
    return param_1 + uVar1 + 8;
}

/* WMSP_WL_MlmeStart  --  Original: WMSP_WL_MlmeStart @ 0x02301BE8 */
u16 *WMSP_WL_MlmeStart(u16 *param_1, u16 param_2, u32 param_3, u16 param_4,
                u16 param_5, u16 param_6, u16 param_7, u16 param_8,
                u16 param_9, u32 param_10)
{
    u16 uVar1;
    short sVar2;

    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 9;
    sVar2 = (short)(u32)_s32_div_f(/*param_9 + 1, 2*/); /* thunk__s32_div_f : division by 2 ? */
    param_1[7] = sVar2 + 0x17;
    param_1[8] = param_2;
    MIi_CpuCopy16((void *)param_3, param_1 + 9, 0x20);  /* CAM_IncFrameCount : copy payload */
    param_1[0x19] = param_4;
    param_1[0x1a] = param_5;
    param_1[0x1b] = param_6;
    param_1[0x1c] = param_7;
    param_1[0x1d] = param_8;
    param_1[0x1e] = param_9;
    MIi_CpuCopy16((void *)param_10, param_1 + 0x1f, 0 /* ? len not bound in the decomp */);
    uVar1 = param_1[7];
    param_1[uVar1 + 8] = param_1[6];
    param_1[uVar1 + 9] = 1;
    WMSP_WlRequest((u32)param_1);
    return param_1 + uVar1 + 8;
}

/* WMSP_WL_MlmeAssociate  --  Original: WMSP_WL_MlmeAssociate @ 0x02301C8C */
u16 *WMSP_WL_MlmeAssociate(u16 *param_1, u32 param_2, u16 param_3, u16 param_4)
{
    u16 uVar1;

    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 6;
    param_1[7] = 5;
    MIi_CpuCopy16((void *)param_2, param_1 + 8, 0 /* ? len not bound */); /* CAM_IncFrameCount */
    param_1[0xb] = param_3;
    param_1[0xc] = param_4;
    uVar1 = param_1[7];
    param_1[uVar1 + 8] = param_1[6];
    param_1[uVar1 + 9] = 3;
    WMSP_WlRequest((u32)param_1);
    return param_1 + uVar1 + 8;
}

/* WMSP_WL_MlmeDeAuthenticate  --  Original: WMSP_WL_MlmeDeAuthenticate @ 0x02301CE4 */
u16 *WMSP_WL_MlmeDeAuthenticate(u16 *param_1, u32 param_2, u16 param_3)
{
    u16 uVar1;

    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 5;
    param_1[7] = 4;
    MIi_CpuCopy16((void *)param_2, param_1 + 8, 6); /* CAM_IncFrameCount : copy 6 bytes (MAC?) */
    param_1[0xb] = param_3;
    uVar1 = param_1[7];
    param_1[uVar1 + 8] = param_1[6];
    param_1[uVar1 + 9] = 4;
    WMSP_WlRequest((u32)param_1);
    return param_1 + uVar1 + 8;
}

/* WMSP_WL_MlmeAuthenticate  --  Original: WMSP_WL_MlmeAuthenticate @ 0x02301D40 */
u16 *WMSP_WL_MlmeAuthenticate(u16 *param_1, u32 param_2, u16 param_3, u16 param_4)
{
    u16 uVar1;

    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 4;
    param_1[7] = 5;
    MIi_CpuCopy16((void *)param_2, param_1 + 8, 6); /* CAM_IncFrameCount : copy 6 bytes (MAC?) */
    param_1[0xb] = param_3;
    param_1[0xc] = param_4;
    uVar1 = param_1[7];
    param_1[uVar1 + 8] = param_1[6];
    param_1[uVar1 + 9] = 6;
    WMSP_WlRequest((u32)param_1);
    return param_1 + uVar1 + 8;
}

/* WMSP_WL_MlmeJoin  --  Original: WMSP_WL_MlmeJoin @ 0x02301D9C */
u16 *WMSP_WL_MlmeJoin(u16 *param_1, u16 param_2, u32 param_3)
{
    u16 uVar1;

    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 3;
    param_1[7] = 0x22;
    param_1[8] = param_2;
    param_1[9] = 0;
    MIi_CpuCopy16((void *)param_3, param_1 + 10, 0x44); /* CAM_IncFrameCount : copy payload */
    uVar1 = param_1[7];
    param_1[uVar1 + 8] = param_1[6];
    param_1[uVar1 + 9] = 5;
    WMSP_WlRequest((u32)param_1);
    return param_1 + uVar1 + 8;
}

/* WMSP_WL_MlmeScan  --  Original: WMSP_WL_MlmeScan @ 0x02301DF8 */
/* dynamic opcode: field [len+9] = (param_2 >> 1) - 0x2c. */
u16 *WMSP_WL_MlmeScan(u16 *param_1, u32 param_2, u32 param_3, u16 param_4,
                 u32 param_5, u16 param_6, u32 param_7, u16 param_8)
{
    u16 uVar1;

    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 2;
    param_1[7] = 0x1f;
    MIi_CpuCopy16((void *)param_3, param_1 + 8, 6);    /* CAM_IncFrameCount : copy 6 bytes (MAC?) */
    param_1[0xb] = param_4;
    MIi_CpuCopy16((void *)param_5, param_1 + 0xc, 0x20); /* CAM_IncFrameCount : copy payload */
    param_1[0x1c] = param_6;
    MIi_CpuCopy16((void *)param_7, param_1 + 0x1d, 0x10); /* CAM_IncFrameCount : copy payload */
    param_1[0x25] = param_8;
    param_1[0x26] = 0;
    uVar1 = param_1[7];
    param_1[uVar1 + 8] = param_1[6];
    param_1[uVar1 + 9] = (short)(param_2 >> 1) + -0x2c;
    WMSP_WlRequest((u32)param_1);
    return param_1 + uVar1 + 8;
}

/* WMSP_WL_MlmePowerManagement  --  Original: WMSP_WL_MlmePowerManagement @ 0x02301E9C */
u16 *WMSP_WL_MlmePowerManagement(u16 *param_1, u16 param_2, u16 param_3, u16 param_4)
{
    u16 uVar1;

    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 1;
    param_1[7] = 3;
    param_1[8] = param_2;
    param_1[9] = param_3;
    param_1[10] = param_4;
    uVar1 = param_1[7];
    param_1[uVar1 + 8] = param_1[6];
    param_1[uVar1 + 9] = 1;
    WMSP_WlRequest((u32)param_1);
    return param_1 + uVar1 + 8;
}

/* ================================================================== */
/* WmspError  --  Original: WmspError @ 0x02301F98                    */
/* Posts a type 1 message (subtype 1, two args). ? notification.       */
/* ================================================================== */
void WmspError(u16 param_1, u16 param_2)
{
    u16 *m = (u16 *)thunk_boot_helper();
    m[0] = 1;
    m[1] = 1;
    m[2] = param_1;
    m[3] = param_2;
    WMSP_SetAllParams_part_3C();
}

/* ================================================================== */
/* WMSP_EndMP_part_20  --  Original: WMSP_EndMP_part_20 @ 0x02302F40                    */
/* Posts a type 0x10 message then performs a tail-jump not recovered    */
/* by Ghidra (jumptable). The initial condition (in_ZR) and the final   */
/* target are not reconstructed by the decompiler; reproduced           */
/* faithfully with uncertainty markers.                                 */
/* ================================================================== */
void WMSP_EndMP_part_20(u32 param_1, u16 *param_2)
{
    u16 *m;

    (void)param_1;
    /* ? Original condition on the Z flag (in_ZR) not reconstructed by
     *   Ghidra; the conditional write of param_2 is preserved. */
    /* if (in_ZR) *param_2 = 7;  -- opaque condition, cannot be determined here */
    if (param_2 != 0) {
        /* faithful placeholder: original conditional write */
    }

    m = (u16 *)thunk_boot_helper();
    m[0] = 0x10;
    m[1] = 0;
    WMSP_SetAllParams_part_3C();
    /* WARNING (decomp): unrecovered indirect tail-jump at 0x037fad5a.
     * Unknown target -> not reproduced (no address available). ? */
}

/* ================================================================== */
/* WmspVAlarmHook  --  Original: WmspVAlarmHook @ 0x02303338                      */
/* Empty stub (default case/null handler). Faithful.                   */
/* ================================================================== */
void WmspVAlarmHook(void)
{
}

/* ================================================================== */
/* WmspFromVAlarmToWmspThread  --  Original: WmspFromVAlarmToWmspThread @ 0x0230333C                  */
/* Sends WM command 0x1c (WSetMainAntenna_part_48). ? status/stop request.        */
/* ================================================================== */
void WmspFromVAlarmToWmspThread(void)
{
    int iVar2 = boot_get();
    g_sysu10_158[0] = 0x1c;
    OS_SendMessage((void *)(iVar2 + 100), g_sysu10_158, 0); /* WSetMainAntenna_part_48 */
}

/* ================================================================== */
/* WmspParentVAlarmMP  --  Original: WmspParentVAlarmMP @ 0x0230335C                  */
/* If the context is in state 1 (field +0x10), fills in a              */
/* descriptor (thunk_OS_SetVAlarm @0x037FEF9C) and triggers WmspFromVAlarmToWmspThread.      */
/* ? conditional stop/finalization sequence.                           */
/* ================================================================== */
void WmspParentVAlarmMP(void)
{
    int iVar1 = boot_get();
    if (*(int *)(**(int **)(iVar1 + g_sysu11_188) + 0x10) == 1) {
        OS_SetVAlarm(*(int **)(iVar1 + g_sysu11_188) + 0x34, 0xd3, 10, g_sysu11_18c, 0xd3); /* thunk_OS_SetVAlarm */
        WmspFromVAlarmToWmspThread();
    }
}
