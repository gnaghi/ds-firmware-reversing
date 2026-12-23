/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     wmsp_valarm.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: wmsp_valarm.c,v $
  Revision 1.34  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.33  2005/11/25 11:36:45  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.32  2005/11/25 02:38:12  seiki_masashi
  small fix

  Revision 1.31  2005/11/25 02:33:43  seiki_masashi
  VAlarm 構造体の参照場所を wmsp_valarm.c にまとめる変更
  VAlarm 構造体の定義場所を WMSPWork 構造体内に移動

  Revision 1.30  2005/11/24 13:03:32  seiki_masashi
  WMSP_VAlarmIntr 関数を削除し、直接各 VAlarm ハンドラをセットするように変更

  Revision 1.29  2005/11/24 03:57:49  seiki_masashi
  WMStatus.mp_parentVCount, mp_childVCount フィールドを追加

  Revision 1.28  2005/10/28 11:12:40  seiki_masashi
  WMi_DISCONNECT_REASON_～ を WM_～ に変更

  Revision 1.27  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.26  2005/02/24 14:26:28  seiki_masashi
  AutoDisconnect 時に要因別に reason を変えるように変更

  Revision 1.25  2005/02/23 12:48:14  seiki_masashi
  デバッグ表示の整理

  Revision 1.24  2005/02/18 12:27:45  seiki_masashi
  デバッグ用スイッチの判定文を #if から #ifdef に変更

  Revision 1.23  2005/01/31 00:46:47  seiki_masashi
  WM_DEBUG_INDICATE_QUEUE と WM_DEBUG_REQUEST_QUEUE の追加

  Revision 1.22  2005/01/11 07:45:38  takano_makoto
  fix copyright header.

  Revision 1.21  2005/01/07 11:09:16  terui
  リクエストスレッドに要求を発行する際、static なバッファを用いず排他を考慮したメインメモリ上のバッファを用いるように改造。

  Revision 1.20  2004/11/19 11:25:06  terui
  子機のMa-keyデータ送信のタイミングで、mpLifeTimeのカウンタにより自動切断を行う機能を追加。

  Revision 1.19  2004/11/09 02:44:38  seiki_masashi
  無線の実行キューでの VAlarm 処理待ちが同時に複数溜まらないように変更

  Revision 1.18  2004/11/02 07:52:04  seiki_masashi
  意図しない計算が発生していたのを除去
  デバッグ出力の追加

  Revision 1.17  2004/10/21 13:42:23  yasu
  VAlarm 引数の変更にともなう修正

  Revision 1.16  2004/10/21 04:34:38  terui
  スペル間違いを修正。

  Revision 1.15  2004/10/20 06:33:05  terui
  数値のハードコーディングを極力なくし、Vカウント調整のロジックを一部修正。

  Revision 1.14  2004/10/15 08:43:04  yasu
  merge with PR6plus branch

  Revision 1.11.4.2.2.6  2004/10/15 07:01:23  terui
  VAlarm->handler を VAlarm.handler に変更。

  Revision 1.11.4.2.2.5  2004/10/15 06:28:54  terui
  OS_SetVAlarmを重ねて呼び出す可能性があった不具合を修正。

  Revision 1.11.4.2.2.4  2004/10/15 06:13:39  seiki_masashi
  子機の V ライン同期用 Valarm を 210 -> 208,
  親機の V ライン同期用 Valarm を 211 -> 209 に変更

  Revision 1.11.4.2.2.3  2004/10/13 04:48:06  seiki_masashi
  MyVAlarm 関係、及び不要なコードを削除

  Revision 1.11.4.2.2.2  2004/10/12 20:17:53  yasu
  GX_SetVCount の設定範囲チェックを追加

  Revision 1.11.4.2.2.1  2004/10/12 17:31:18  yasu
  Get current VCOUNT and set it.

  Revision 1.11.4.2  2004/09/24 07:40:11  ooe
  HEADとマージ(FIFO_ERROR通知部分)

  Revision 1.11.4.1  2004/09/22 08:22:53  ooe
  MY_VALARMをコメントアウト

  Revision 1.11  2004/09/01 07:56:29  seiki_masashi
  MAC 関係の定数を wmsp_mac.h へ移動
  TSF タイマー値の回り込み対策

  Revision 1.10  2004/08/09 10:11:53  seiki_masashi
  連続送信時も通常と同じ動作に変更

  Revision 1.9  2004/08/04 07:03:09  seiki_masashi
  fix typo

  Revision 1.8  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.7  2004/07/23 14:23:13  terui
  ARM7へのCallback排他制御を統一するため、修正

  Revision 1.6  2004/07/12 13:36:55  seiki_masashi
  fix a bug.

  Revision 1.5  2004/07/10 09:54:34  ooe
  typo修正

  Revision 1.4  2004/07/10 09:28:32  ooe
  VAlarm割り込みからWMSPスレッドへメッセージを投げるように変更

  Revision 1.3  2004/07/10 06:43:56  ooe
  MP送信関数を変更

  Revision 1.2  2004/07/10 05:53:45  ooe
  renewal.  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include "wmsp_private.h"

/*---------------------------------------------------------------------------*
    nioufw: firmware WM V-Alarm (NITRO SDK 2.0RC3 era, rebuilt from the firmware code and the
    2.0RC3 mongoose component): the V-Alarm lives in the ARM7 buffer, one handler WMSP_VAlarmIntr
    dispatches on the V-Count line passed as argument, the MP request is a static word.
 *---------------------------------------------------------------------------*/
#define VALARM_COUNT_CHILD_VSYNC1   200 // child V-Blank sync 1
#define VALARM_COUNT_CHILD_VSYNC2   210 // child V-Blank sync 2
#define VALARM_COUNT_PARENT_VSYNC   211 // parent V-Blank sync
#define VALARM_COUNT_CHILD_MP       240 // child MP
#define VALARM_COUNT_PARENT_MP      260 // parent MP

#define VALARM_DELAY                10

#define VREMAIN_LIMIT_2LINES        140 // us
#define VREMAIN_LIMIT_SYNC2         400 // us

static u32 wmspVAlarmRequest;          // request word posted to the WM thread

static void WmspVAlarmHook(void);
static void WmspFromVAlarmToWmspThread(void);
static void WmspParentVAlarmMP(void);
static void WmspParentAdjustVSync(void);
static void WmspChildVAlarmMP(void);
static void WmspChildAdjustVSync2(void);
static void WmspChildAdjustVSync1(void);
static void WmspExpendVRemain(void);
static void WmspCalcVRemain(void);
static void WmspSetVTSF(void);
void    WMSP_VAlarmIntr(void *arg);

static inline void WmspSetVAlarm(WMArm7Buf *p, s16 count)
{
    OS_SetVAlarm(&p->VAlarm, count, VALARM_DELAY, WMSP_VAlarmIntr, (void *)count);
}

/* Empty in the firmware (0x02303338). */
static void WmspVAlarmHook(void)
{
}

static void WmspFromVAlarmToWmspThread(void)
{
    WMSPWork *sys = WMSP_GetSystemWork();

    wmspVAlarmRequest = WM_APIID_VALARM_MP;
    (void)OS_SendMessage(&(sys->requestQ), (OSMessage)&wmspVAlarmRequest, OS_MESSAGE_NOBLOCK);
}

static void WmspParentVAlarmMP(void)
{
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;

    if (p->status->mp_flag == TRUE)
    {
        WmspSetVAlarm(p, VALARM_COUNT_PARENT_VSYNC);
        WmspFromVAlarmToWmspThread();
    }
}

static void WmspParentAdjustVSync(void)
{
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;

    if (p->status->valarm_counter >= 60)
    {
        if (GX_GetVCount() == VALARM_COUNT_PARENT_VSYNC)
        {
            GX_SetVCount(VALARM_COUNT_PARENT_VSYNC);
        }
        p->status->valarm_counter = 0;
    }
    else
    {
        ++p->status->valarm_counter;
    }

    WmspSetVTSF();
    WmspSetVAlarm(p, VALARM_COUNT_PARENT_MP);
}

static void WmspChildVAlarmMP(void)
{
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;

    if (p->status->mp_flag == TRUE)
    {
        WmspSetVAlarm(p, VALARM_COUNT_CHILD_VSYNC1);
        WmspFromVAlarmToWmspThread();
    }
}

static void WmspChildAdjustVSync2(void)
{
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;

    if (p->status->v_remain > VREMAIN_LIMIT_SYNC2)
    {
        p->status->VSyncFlag = FALSE;
    }
    WmspExpendVRemain();
    WmspSetVAlarm(p, VALARM_COUNT_CHILD_MP);
}

static void WmspChildAdjustVSync1(void)
{
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;

    p->status->v_tsf = *(u16 *)V_TSF;
    if (p->status->v_tsf_bak != p->status->v_tsf)
    {
        p->status->v_tsf_bak = p->status->v_tsf;
        WmspCalcVRemain();
    }

    if (p->status->v_remain > VREMAIN_LIMIT_2LINES)
    {
        WmspSetVAlarm(p, VALARM_COUNT_CHILD_VSYNC2);
    }
    else
    {
        p->status->VSyncFlag = TRUE;
        WmspSetVAlarm(p, VALARM_COUNT_CHILD_MP);
    }
}

static void WmspExpendVRemain(void)
{
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;
    u32     remain = p->status->v_remain;

    if (remain > 140 && remain <= 300)
    {
        GX_SetVCount(210);
        p->status->v_remain -= 65;
    }
    else if (remain > 300 && remain <= 500)
    {
        GX_SetVCount(209);
        p->status->v_remain -= 130;
    }
    else if (remain > 500 && remain <= 1000)
    {
        GX_SetVCount(208);
        p->status->v_remain -= 195;
    }
    else if (remain > 1000 && remain <= 16800)
    {
        GX_SetVCount(202);
        p->status->v_remain -= 585;
    }
}

static void WmspCalcVRemain(void)
{
    u16     low0, low1, high;
    u32     cur_tsf;
    u16     vcount;
    u32     next_0line_tsf;
    int     i;
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;

    p->status->v_tsf <<= 6;

    low0 = *(vu16 *)MREG_TSF0;
    high = *(vu16 *)MREG_TSF1;
    low1 = *(vu16 *)MREG_TSF0;
    if (low0 > low1)
    {
        high = *(vu16 *)MREG_TSF1;
    }
    cur_tsf = high;
    cur_tsf <<= 16;
    cur_tsf |= low1;
    cur_tsf &= 0x003fffc0;

    vcount = (u16)GX_GetVCount();

    next_0line_tsf = cur_tsf;
    next_0line_tsf <<= 1;
    next_0line_tsf += ((263 - vcount) * 127);
    next_0line_tsf >>= 1;
    next_0line_tsf &= 0x003fffc0;

    if (p->status->v_tsf > next_0line_tsf)
    {
        p->status->v_remain = 0;
        return;
    }

    for (i = 1; i < 30; ++i)
    {
        if (p->status->v_tsf > next_0line_tsf)
        {
            p->status->v_remain = p->status->v_tsf - next_0line_tsf;
            if (p->status->v_remain > 16384)
            {
                p->status->v_remain = 0;
            }
            return;
        }
        p->status->v_tsf += HW_LCD_V_CYCLE_US;
    }
}

static void WmspSetVTSF(void)
{
    u16     vcount;
    u32     cur_tsf;
    u16     low0, low1, high;
    u32     v_tsf;

    vcount = (u16)GX_GetVCount();

    low0 = *(vu16 *)MREG_TSF0;
    high = *(vu16 *)MREG_TSF1;
    low1 = *(vu16 *)MREG_TSF0;
    if (low0 > low1)
    {
        high = *(vu16 *)MREG_TSF1;
    }
    cur_tsf = high;
    cur_tsf <<= 16;
    cur_tsf |= low1;

    v_tsf = cur_tsf;
    v_tsf <<= 1;
    v_tsf -= vcount * 127;
    v_tsf >>= 7;
    v_tsf &= 0x0000ffff;

    *(vu16 *)V_TSF = (u16)v_tsf;

    return;
}

void WMSP_VAlarmIntr(void *arg)
{
    switch ((u32)arg)
    {
    case VALARM_COUNT_CHILD_VSYNC1:
        WmspVAlarmHook();
        WmspChildAdjustVSync1();
        break;
    case VALARM_COUNT_CHILD_VSYNC2:
        WmspChildAdjustVSync2();
        break;
    case VALARM_COUNT_CHILD_MP:
        WmspChildVAlarmMP();
        break;
    case VALARM_COUNT_PARENT_VSYNC:
        WmspVAlarmHook();
        WmspParentAdjustVSync();
        break;
    case VALARM_COUNT_PARENT_MP:
        WmspParentVAlarmMP();
        break;
    }
}

void WMSP_SetVAlarm(void)
{
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;

    if (p->status->mode == WL_CMDLABEL_MODE_PARENT)
    {
        WmspSetVAlarm(p, VALARM_COUNT_PARENT_VSYNC);
    }
    else if (p->status->mode == WL_CMDLABEL_MODE_CHILD)
    {
        p->status->VSyncFlag = FALSE;
        WmspSetVAlarm(p, VALARM_COUNT_CHILD_VSYNC1);
        p->status->v_remain = 0;
    }
}

void WMSP_InitVAlarm(void)
{
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;

    OS_CreateVAlarm(&p->VAlarm);
}

void WMSP_CancelVAlarm(void)
{
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;

    OS_CancelVAlarm(&p->VAlarm);
}


