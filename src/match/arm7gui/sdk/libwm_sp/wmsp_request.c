/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     wmsp_request.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: wmsp_request.c,v $
  Revision 1.37  2006/07/06 11:09:08  okubata_ryoma
  undo

  Revision 1.35  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.34  2005/11/25 11:36:45  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.33  2005/11/24 03:07:21  seiki_masashi
  SetMPFrequency を削除し、SetMPParameter を追加

  Revision 1.32  2005/11/02 01:20:41  ooe
  WMSP_StartTestRxMode, WMSP_StopTestRxModeを追加。

  Revision 1.31  2005/07/27 06:54:10  ooe
  関数テーブルにWMSP_SetPowerSaveModeを追加。

  Revision 1.30  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.29  2005/02/23 12:48:14  seiki_masashi
  デバッグ表示の整理

  Revision 1.28  2005/02/18 12:27:45  seiki_masashi
  デバッグ用スイッチの判定文を #if から #ifdef に変更

  Revision 1.27  2005/02/03 11:30:08  ooe
  WMSP_SetWEPKeyExを追加。

  Revision 1.26  2005/01/31 00:46:47  seiki_masashi
  WM_DEBUG_INDICATE_QUEUE と WM_DEBUG_REQUEST_QUEUE の追加

  Revision 1.25  2005/01/17 00:45:08  ooe
  WMSP_StartConnectを、WMSP_StartConnectExに差し替え。

  Revision 1.24  2005/01/11 07:45:38  takano_makoto
  fix copyright header.

  Revision 1.23  2005/01/06 08:03:41  terui
  自動的に発生するリクエストに対するバッファの排他を考慮するように修正。

  Revision 1.22  2004/12/27 05:32:24  terui
  リクエスト伝達用リングバッファの排他処理を追加。

  Revision 1.21  2004/12/20 01:30:21  terui
  スレッドを終了させる機能の追加。

  Revision 1.20  2004/10/26 08:21:02  ooe
  WM_StartScanExを追加

  Revision 1.19  2004/10/22 09:35:31  seiki_masashi
  Resume 用関数の追加

  Revision 1.18  2004/09/23 12:19:11  ooe
  WMSP_AutoDisconnectを追加。

  Revision 1.17  2004/09/20 10:25:49  ooe
  WMSP_SetBeaconPeriodを追加。

  Revision 1.16  2004/09/13 04:09:34  seiki_masashi
  WM_SetMPFrequency の追加

  Revision 1.15  2004/09/09 01:50:17  terui
  Enable,Disable,PowerOn,PowerOff各関数をテーブルへ登録。

  Revision 1.14  2004/09/08 05:30:03  terui
  API追加に伴う変更準備。

  Revision 1.13  2004/08/19 02:47:39  terui
  WMSP_SetEntry , WMSP_AutoDeAuthをテーブルに追加。

  Revision 1.12  2004/08/09 10:11:01  seiki_masashi
  デバッグ出力を準備

  Revision 1.11  2004/08/07 14:15:29  seiki_masashi
  連続した WMSP_SendMaMP, SendMaKeyData の起動処理関数を追加

  Revision 1.10  2004/08/07 09:05:59  seiki_masashi
  WMSP_StartKeySharing, WMSP_EndKeySharing, WMSP_GetKeySet の削除

  Revision 1.9  2004/08/04 06:17:14  ooe
  WMSP_InitWirelessCounterとWMSP_GetWirelessCounterを追加

  Revision 1.8  2004/07/29 12:12:56  ooe
  WMSP_MeasureChannelを追加

  Revision 1.7  2004/07/29 07:24:55  miya
  add function

  Revision 1.6  2004/07/20 00:45:35  terui
  small fix

  Revision 1.5  2004/07/11 05:45:24  miya
  WMSP_SetBeaconTxRxInd追加

  Revision 1.4  2004/07/10 09:29:08  ooe
  WMSP_VAlarmSetMPDataを追加

  Revision 1.3  2004/07/09 12:10:35  terui
  関数テーブルを編集。
  API処理中フラグのOn/Offを呼び出し元で行うよう処理を追加。

  Revision 1.2  2004/07/09 06:33:27  terui
  関数テーブルを更新

  Revision 1.1  2004/07/08 10:10:16  terui
  WM7改造開始に伴う追加

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/


/*---------------------------------------------------------------------------*
    WM9からの要求処理関数テーブル
 *---------------------------------------------------------------------------*/
/* Firmware WM: 40 request kinds (WM_APIID_SET_MP_FREQ = 35, then AUTO_DISCONNECT = 36 and
   KICK_MP_PARENT / CHILD / RESUME = 37..39, as read from the firmware code). The table itself
   lives in the main-RAM data of the ARM7 GUI part, which is not in the dumps: the entries of
   the APIs whose handlers are not linked in the firmware (DCF, WEP key, test mode,
   auto-disconnect) are not known and set to NULL here. */
#define WMSP_REQUEST_KIND_MAX   40

void    WMSP_StartConnect(OSMessage msg);
void    WMSP_SetMPFrequency(OSMessage msg);

static const WMSPRequestFunc WmspRequestFuncTable[WMSP_REQUEST_KIND_MAX] = {
    WMSP_Initialize,
    WMSP_Reset,
    WMSP_End,
    WMSP_Enable,
    WMSP_Disable,
    WMSP_PowerOn,
    WMSP_PowerOff,
    WMSP_SetParentParam,
    WMSP_StartParent,
    WMSP_EndParent,
    WMSP_StartScan,
    WMSP_EndScan,
    WMSP_StartConnect,
    WMSP_Disconnect,
    WMSP_StartMP,
    WMSP_SetMPData,
    WMSP_EndMP,
    NULL,                              // StartDCF
    NULL,                              // SetDCFData
    NULL,                              // EndDCF
    NULL,                              // SetWEPKey
    NULL,
    NULL,
    NULL,
    WMSP_SetGameInfo,
    WMSP_SetBeaconTxRxInd,
    NULL,                              // StartTestMode
    NULL,                              // StopTestMode
    WMSP_VAlarmSetMPData,              // SetMPData started from the V-Alarm
    WMSP_SetLifeTime,
    WMSP_MeasureChannel,
    WMSP_InitWirelessCounter,
    WMSP_GetWirelessCounter,
    WMSP_SetEntry,
    WMSP_AutoDeAuth,
    WMSP_SetMPFrequency,
    NULL,                              // AutoDisconnect
    WMSP_KickNextMP_Parent,
    WMSP_KickNextMP_Child,
    WMSP_KickNextMP_Resume,
};


/*---------------------------------------------------------------------------*
  Name:         WMSP_RequestThread

  Description:  WM9からの要求を処理するスレッド。

  Arguments:    arg - 未使用。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_RequestThread(void *arg)
{
#pragma unused( arg )

    WMSPWork *p = WMSP_GetSystemWork();
    OSMessage msg;
    u16     apiid;

    while (TRUE)
    {
        // wait for a request from WM9
        (void)OS_ReceiveMessage(&(p->requestQ), &msg, OS_MESSAGE_BLOCK);

        apiid = *((u16 *)msg);
        if (apiid < WMSP_REQUEST_KIND_MAX)
        {
            p->wm7buf->status->apiBusy = TRUE;
            p->wm7buf->status->BusyApiid = apiid;
            (WmspRequestFuncTable[apiid]) (msg);
            p->wm7buf->status->apiBusy = FALSE;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         WmspRequestFuncDummy

  Description:  各リクエスト処理関数のダミー。最終的には削除予定。

  Arguments:    msg - 未使用。

  Returns:      None.
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
