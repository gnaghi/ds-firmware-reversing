/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     valarm_SetMPData.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: valarm_SetMPData.c,v $
  Revision 1.30  2006/07/06 11:09:08  okubata_ryoma
  undo

  Revision 1.28  2006/06/06 13:14:26  seiki_masashi
  mp_count が負になるケースへの対応

  Revision 1.27  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.26  2005/12/01 13:57:01  seiki_masashi
  WMStatus.mp_maxFreq の追加

  Revision 1.25  2005/11/25 11:36:45  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.24  2005/11/16 03:04:15  seiki_masashi
  WMSP_LINK_LEVEL_TREAT_ABSENCE_AS_ERROR フラグを追加

  Revision 1.23  2005/08/05 08:37:00  seiki_masashi
  WL の仕様変更に伴う修正

  Revision 1.22  2005/07/12 03:19:24  seiki_masashi
  子機がいないときに MP を開始しないように変更

  Revision 1.21  2005/06/08 08:42:21  seiki_masashi
  WMStatus.mp_limitCount によるフレームあたりの MP 通信回数制限の追加

  Revision 1.20  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.19  2005/02/23 12:48:14  seiki_masashi
  デバッグ表示の整理

  Revision 1.18  2005/02/18 14:23:28  seiki_masashi
  Copyright 表記の修正

  Revision 1.17  2005/02/18 12:27:45  seiki_masashi
  デバッグ用スイッチの判定文を #if から #ifdef に変更

  Revision 1.16  2004/11/09 02:43:07  seiki_masashi
  無線の実行キューでの VAlarm 処理待ちが同時に複数溜まらないように変更

  Revision 1.15  2004/10/22 09:32:59  seiki_masashi
  Resume 用関数の追加

  Revision 1.14  2004/10/01 13:10:24  seiki_masashi
  LinkLevel の計算処理を変更

  Revision 1.13  2004/09/15 14:22:48  seiki_masashi
  small fix.

  Revision 1.12  2004/09/15 06:25:19  seiki_masashi
  WMStatus.mp_ping* の追加

  Revision 1.11  2004/08/27 06:42:00  seiki_masashi
  newFrameFlag の追加

  Revision 1.10  2004/08/19 02:52:44  seiki_masashi
  mp_count の処理でも排他を取ることに

  Revision 1.9  2004/08/16 05:58:18  seiki_masashi
  SendMaMp() の引数 pollbmp の意味の変更（基本的に 0xffff を渡すように）

  Revision 1.8  2004/08/12 14:21:49  seiki_masashi
  WMStatus.mp_vsyncFlag の requestQ 関連スレッド上での操作を atomic に

  Revision 1.7  2004/08/09 10:18:37  seiki_masashi
  送信が終わるまで senqQueue の再設定をできないように排他制御を実装

  Revision 1.6  2004/08/07 14:15:29  seiki_masashi
  連続した WMSP_SendMaMP, SendMaKeyData の起動処理関数を追加

  Revision 1.5  2004/08/05 11:56:45  seiki_masashi
  再送時の処理の bug fix

  Revision 1.4  2004/08/05 09:59:28  seiki_masashi
  連続転送モードの実装変更

  Revision 1.3  2004/08/02 06:30:19  terui
  WMstatus -> WMStatusに統一

  Revision 1.2  2004/07/10 11:08:00  terui
  small fix

  Revision 1.1  2004/07/10 09:31:52  ooe
  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include        "wmsp_private.h"

/*---------------------------------------------------------------------------*
  Name:         WMSP_VAlarmSetMPData

  Description:  VAlarmによって起動されるMPDataセット用関数

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_VAlarmSetMPData(OSMessage msg)
{
#pragma unused( msg )
    WMStatus *status = WMSP_GetSystemWork()->wm7buf->status;
    OSIntrMode enabled;

    status->mp_newFrameFlag = TRUE;

    if (status->state == WM_STATE_MP_PARENT)
    {
        BOOL    sleeping;
        BOOL    kick;

        enabled = OS_DisableInterrupts();
        sleeping = (status->mp_count == 0);
        status->mp_count += status->mp_freq;
        if (status->mp_count > WM_MP_COUNT_LIMIT)
        {
            status->mp_count = WM_MP_COUNT_LIMIT;
        }
        kick = (sleeping && status->mp_count > 0);
        (void)OS_RestoreInterrupts(enabled);

        if (kick)
        {
            WMSP_SendMaMP(0xffff);
        }

        if (status->mp_minPollBmpMode == TRUE)
        {
            status->mp_pingCounter--;
            if (status->mp_pingCounter == 0)
            {
                status->mp_pingFlag = TRUE;
                status->mp_pingCounter = WMSP_MP_PING_COUNT;
            }
        }
    }
    else if (status->state == WM_STATE_MP_CHILD)
    {
        BOOL    kick = FALSE;

        enabled = OS_DisableInterrupts();
        if (status->mp_vsyncFlag == TRUE)
        {
            if (status->sendQueueInUse == TRUE)
            {
                /* the previous MP is still in progress */
            }
            else
            {
                kick = TRUE;
                status->mp_vsyncFlag = FALSE;
            }
        }
        (void)OS_RestoreInterrupts(enabled);

        if (kick == TRUE)
        {
            WMSP_SendMaKeyData();
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         WMSP_KickNextMP_Parent

  Description:  WM7 内からリクエストされるMPDataセット用関数(親機用)

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_KickNextMP_Parent(OSMessage msg)
{
    WMStatus *status = WMSP_GetStatusStructure();
    u32    *reqBuf = (u32 *)msg;

    if (status->state == WM_STATE_MP_PARENT)
    {
        WMSP_SendMaMP((u16)reqBuf[1]);
    }
#ifdef WM_DEBUG
    else
    {
        OS_Warning("state %d != WM_STATE_MP_PARENT", status->state);
    }
#endif

}

/*---------------------------------------------------------------------------*
  Name:         WMSP_KickNextMP_Child

  Description:  WM7 内からリクエストされるMPDataセット用関数(子機用)

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_KickNextMP_Child(OSMessage msg)
{
#pragma unused( msg )

    WMStatus *status = WMSP_GetStatusStructure();

    if (status->state == WM_STATE_MP_CHILD)
    {
        WMSP_SendMaKeyData();
    }
#ifdef WM_DEBUG
    else
    {
        OS_Warning("state %d != WM_STATE_MP_CHILD", status->state);
    }
#endif

}

/*---------------------------------------------------------------------------*
  Name:         WMSP_KickNextMP_Resume

  Description:  WM7 内からリクエストされるMPDataセット用関数(親機 resume 用)

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_KickNextMP_Resume(OSMessage msg)
{
#pragma unused( msg )

    WMStatus *status = WMSP_GetStatusStructure();
    u32    *reqBuf = (u32 *)msg;

    if (status->state == WM_STATE_MP_PARENT)
    {
        WMSP_ResumeMaMP((u16)reqBuf[1]);
    }
#ifdef WM_DEBUG
    else
    {
        OS_Warning("state %d != WM_STATE_MP_PARENT", status->state);
    }
#endif

}
