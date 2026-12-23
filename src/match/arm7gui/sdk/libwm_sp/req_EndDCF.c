/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_EndDCF.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_EndDCF.c,v $
  Revision 1.8  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.7  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.6  2005/03/08 12:09:31  terui
  ステートをDCF_CHILDからCHILDに変更するよう修正。
  WLへの送信予約データをクリアするよう改造。
  DCF_CHILD以外のステートの場合はエラーを返すようチェック機能を追加。

  Revision 1.5  2005/03/03 14:49:43  seiki_masashi
  dcf_flag を処理していなかったのを修正

  Revision 1.4  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.3  2004/07/20 01:08:45  terui
  コメント整理

  Revision 1.2  2004/07/10 08:30:59  yada
  temporary change:  let return SUCCESS

  Revision 1.1  2004/07/10 04:48:26  yada
  renewal.  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include        "wmsp_private.h"

/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult);

/*---------------------------------------------------------------------------*
  Name:         WMSP_EndDCF

  Description:  DCFモードでの通信を終了する

  Arguments:    msg : WM9からFIFO経由で受信したデータ。
                      not used

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_EndDCF(OSMessage msg)
{
#pragma unused( msg )
    WMStatus *status = WMSP_GetStatusStructure();
    OSIntrMode e;

#if SDK_VERSION_WL >= 19600
    u32     wlBuf[128];
    WlCmdCfm *pConfirm;
#endif

    /* 正しい状態でない場合はエラー */
    e = OS_DisableInterrupts();
    if (status->state != WM_STATE_DCF_CHILD)
    {                                  /* ARM9へのコマンド作成 */
        WMCallback *callback;

        (void)OS_RestoreInterrupts(e);
        callback = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
        callback->apiid = WM_APIID_END_DCF;
        callback->errcode = WM_ERRCODE_ILLEGAL_STATE;
        WMSP_ReturnResult2Wm9(callback);
        return;
    }

    // TODO: ここで何をしないといけないのかを確認
    status->dcf_flag = FALSE;          // DCF実行中フラグをリセット
    status->state = WM_STATE_CHILD;

    (void)OS_RestoreInterrupts(e);

#if SDK_VERSION_WL >= 19600
    // WLへデータクリアコマンドを発行
    pConfirm = (WlCmdCfm *)WMSP_WL_MaClearData((u16 *)wlBuf,
                                               (u16)(WL_CMDLABEL_CLRDATA_KEYDATA |
                                                     WL_CMDLABEL_CLRDATA_MP |
                                                     WL_CMDLABEL_CLRDATA_DATA));

    if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
    {
        // コマンドに失敗
        WmspError(WL_CMDCODE_MA_CLRDATA, pConfirm->resultCode);
        return;
    }
#endif

    //---------------- send result to ARM9
    {
        WMCallback *cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();

        //---- set parameters
        cb->apiid = WM_APIID_END_DCF;
        cb->errcode = WM_ERRCODE_SUCCESS;

        //---- send to ARM9
        WMSP_ReturnResult2Wm9((void *)cb);
    }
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
    cb->apiid = WM_APIID_END_DCF;
    cb->errcode = WM_ERRCODE_FAILED;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    WMSP_ReturnResult2Wm9((void *)cb);
}

/*---------------------------------------------------------------------------*
    End of file
 *---------------------------------------------------------------------------*/
