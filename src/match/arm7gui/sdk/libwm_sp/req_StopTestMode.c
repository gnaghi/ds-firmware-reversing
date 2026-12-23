/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_StopTestMode.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_StopTestMode.c,v $
  Revision 1.12  2006/08/17 11:19:26  kitase_hirotake
  undo

  Revision 1.11  2006/08/17 10:58:30  kitase_hirotake
  IDLE 状態になった際に、WMStatus.wep_flag を FALSE にするよう変更

  Revision 1.10  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.9  2005/11/25 11:36:45  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.8  2005/03/16 10:07:40  ooe
  StartTestModeで使用可能にした14chを再び使用不可に戻す処理を追加。

  Revision 1.7  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.6  2004/10/01 04:02:55  terui
  WM_ENABLE_TESTMODEスイッチにより機能を制限するよう改造。

  Revision 1.5  2004/08/03 12:21:38  ooe
  WLの変更に対応

  Revision 1.4  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.3  2004/07/20 00:50:09  terui
  small fix

  Revision 1.2  2004/07/13 01:47:16  terui
  リクエストバッファの実体を4バイトアライン

  Revision 1.1  2004/07/10 04:21:18  terui
  WM7改造開始に伴う追加

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult);


/*---------------------------------------------------------------------------*
  Name:         WMSP_StopTestMode

  Description:  テストモードを停止する。

  Arguments:    msg - WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_StopTestMode(OSMessage msg)
{
#pragma unused( msg )

    WMCallback *cb;

#ifdef  WM_ENABLE_TESTMODE
    {
        WMStatus *status = WMSP_GetStatusStructure();
        u32     wlBuf[128];
        WlCmdCfm *pConfirm;

        // テストモード停止処理開始
        // テスト信号送信/停止コマンド
        pConfirm = (WlCmdCfm *)WMSP_WL_DevTestSignal((u16 *)wlBuf, WL_CMDLABEL_TEST_SIGNAL_OFF, // 送信停止
                                                     0, WL_CMDLABEL_TEST_SIGNAL_2M,     // 送信レート
                                                     1);

        if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
        {
            // コマンドに失敗
            WmspError(WL_CMDCODE_DEV_TEST_SIGNAL, pConfirm->resultCode);
            return;
        }
        status->state = WM_STATE_IDLE; // stateをWM_STATE_IDLEにする
    }

    // 利用可能チャンネルを一時的に変更したものを元に戻す。
    {
        u32     wlBuf[128];
        WlParamSetCfm *pSECConfirm;
        WlParamGetEnableChannelCfm *pGECConfirm;

        // 14チャンネルを使用不可とする
        pSECConfirm = (WlParamSetCfm *)WMSP_WL_ParamSetEnableChannel((u16 *)wlBuf, 0x3ffe);
        if (pSECConfirm->resultCode != WL_CMDRES_SUCCESS)
        {
            // コマンドに失敗
            OS_Printf("SetEnableChannel Error!\n");
            WmspError(WL_CMDCODE_PARAM_SET_ENABLECHANNEL, pSECConfirm->resultCode);
            return;
        }

        pGECConfirm = (WlParamGetEnableChannelCfm *)WMSP_WL_ParamGetEnableChannel((u16 *)wlBuf);
        if (pGECConfirm->resultCode != WL_CMDRES_SUCCESS)
        {
            OS_Printf("GetEnableChannel Error!\n");
            WmspError(WL_CMDCODE_PARAM_GET_ENABLECHANNEL, pGECConfirm->resultCode);
            return;
        }

        // 利用可能チャンネル
        OS_Printf("EnableChannel = 0x%x\n", pGECConfirm->enableChannel);
    }

#endif

    // 正常終了
    cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_STOP_TESTMODE;
#ifdef  WM_ENABLE_TESTMODE
    cb->errcode = WM_ERRCODE_SUCCESS;
#else
    cb->errcode = WM_ERRCODE_WM_DISABLE;
#endif
    WMSP_ReturnResult2Wm9((void *)cb);
    return;
}

/*---------------------------------------------------------------------------*
  Name:         WmspError

  Description:  WL操作関数に失敗した場合にWM9にエラーを返す。

  Arguments:    wlCommand - 失敗したWL操作関数ID。
                wlResult  - 失敗した時の Result Sts Code。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult)
{
    WMCallback *cb;

    cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_STOP_TESTMODE;
    cb->errcode = WM_ERRCODE_FAILED;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    WMSP_ReturnResult2Wm9((void *)cb);
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
