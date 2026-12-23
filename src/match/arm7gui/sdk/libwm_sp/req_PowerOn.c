/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_PowerOn.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_PowerOn.c,v $
  Revision 1.8  2006/08/17 11:24:53  kitase_hirotake
  undo

  Revision 1.7  2006/08/17 10:58:30  kitase_hirotake
  IDLE 状態になった際に、WMStatus.wep_flag を FALSE にするよう変更

  Revision 1.6  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.5  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.4  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.3  2004/11/09 00:01:53  seiki_masashi
  Null 応答によるタイムアウトを実装

  Revision 1.2  2004/10/05 00:32:59  ooe
  WMSP_CopyMacAddressSwapを削除。

  Revision 1.1  2004/09/09 01:49:06  terui
  Initial upload.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
    定数定義
 *---------------------------------------------------------------------------*/


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void WmspStabilizeBeacon(void);
/* nioufw: debug helper not in the firmware WM */

BOOL    WMSPi_CommonWlIdle(u16 *pWlCommand, u16 *pWlResult);


/*---------------------------------------------------------------------------*
  Name:         WMSP_PowerOn

  Description:  無線ハードウェアをSHUTDOWN状態からIDLE状態にし、各種初期化を
                行う。

  Arguments:    msg : WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_PowerOn(OSMessage msg)
{
#pragma unused( msg )

    WMCallback *cb;
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;

    // ステートがSTOPでない場合はエラー
    if (p->status->state != WM_STATE_STOP)
    {
        cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
        cb->apiid = WM_APIID_POWER_ON;
        cb->errcode = WM_ERRCODE_ILLEGAL_STATE;
        WMSP_ReturnResult2Wm9((void *)cb);
        return;
    }

    // WL各種初期化処理を行う
    {
        u16     wlcom;
        u16     wlres;

        if (!WMSPi_CommonWlIdle(&wlcom, &wlres))
        {
            cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
            cb->apiid = WM_APIID_POWER_ON;
            cb->errcode = WM_ERRCODE_FAILED;
            cb->wlCmdID = wlcom;
            cb->wlResult = wlres;
            WMSP_ReturnResult2Wm9((void *)cb);
            return;
        }
    }

    // ステート更新
    p->status->state = WM_STATE_IDLE;

    // 正常終了
    cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();
    cb->apiid = WM_APIID_POWER_ON;
    cb->errcode = WM_ERRCODE_SUCCESS;
    WMSP_ReturnResult2Wm9((void *)cb);
}

/*---------------------------------------------------------------------------*
  Name:         WMSPi_CommonWlIdle

  Description:  無線ハードウェアをSHUTDOWN状態からIDLE状態にし、各種初期化を
                行う。

  Arguments:    pWlCommand  -   初期化に失敗した場合、失敗したWLのコマンドIDを
                                格納するバッファへのポインタを指定。
                pWlResult   -   初期化に失敗した場合、失敗したWLのリザルトコード
                                を格納するバッファへのポインタを指定。

  Returns:      BOOL        -   正常に初期化が完了した場合にTRUEを返す。
                                初期化の途中で失敗した場合にFALSEを返す。
 *---------------------------------------------------------------------------*/
BOOL WMSPi_CommonWlIdle(u16 *pWlCommand, u16 *pWlResult)
{
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;
    WlCmdCfm *pConfirm;
    u32     wlBuf[128];
    u16     enableChannel;

    pConfirm = (WlCmdCfm *)WMSP_WL_DevRestart((u16 *)wlBuf);
    if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
    {
        *pWlCommand = WL_CMDCODE_DEV_REBOOT;
        *pWlResult = pConfirm->resultCode;
        return FALSE;
    }

    pConfirm = (WlCmdCfm *)WMSP_WL_DevIdle((u16 *)wlBuf);
    if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
    {
        *pWlCommand = WL_CMDCODE_DEV_IDLE;
        *pWlResult = pConfirm->resultCode;
        return FALSE;
    }

    WmspStabilizeBeacon();

    {
        WlParamGetEnableChannelCfm *pECConfirm;

        pECConfirm = (WlParamGetEnableChannelCfm *)WMSP_WL_ParamGetEnableChannel((u16 *)wlBuf);
        if (pECConfirm->resultCode != WL_CMDRES_SUCCESS)
        {
            *pWlCommand = WL_CMDCODE_PARAM_GET_ENABLECHANNEL;
            *pWlResult = pECConfirm->resultCode;
            return FALSE;
        }
        enableChannel = pECConfirm->enableChannel;
    }
    p->status->enableChannel = enableChannel;
    p->status->allowedChannel = WMSP_GetAllowedChannel((u16)(enableChannel >> 1));

    (void)WMSP_WL_ParamSetLifeTime((u16 *)wlBuf, 0xffff,
                                   WMSP_DEFAULT_CAM_LIFE_TIME, WMSP_DEFAULT_FRAME_LIFE_TIME);

    p->status->rate = WL_CMDLABEL_RATE_2M;
    p->status->preamble = WL_CMDLABEL_PREAMBLE_SHORT;

    {
        WlDevGetVerInfoCfm *pVConfirm;

        pVConfirm = (WlDevGetVerInfoCfm *)WMSP_WL_DevGetVersion((u16 *)wlBuf);
        if (pVConfirm->resultCode != WL_CMDRES_SUCCESS)
        {
            *pWlCommand = WL_CMDCODE_DEV_GET_VERINFO;
            *pWlResult = pVConfirm->resultCode;
            return FALSE;
        }
        MI_CpuCopy16(pVConfirm->wlVersion, p->status->wlVersion, WM_SIZE_WL_VERSION);
        p->status->macVersion = pVConfirm->macVersion;
        p->status->bbpVersion[0] = pVConfirm->bbpVersion[0];
        p->status->bbpVersion[1] = pVConfirm->bbpVersion[1];
        p->status->rfVersion = pVConfirm->rfVersion;
    }

    {
        WlParamGetMacAdrsCfm *pMConfirm;

        pMConfirm = (WlParamGetMacAdrsCfm *)WMSP_WL_ParamGetMacAddress((u16 *)wlBuf);
        if (pMConfirm->resultCode != WL_CMDRES_SUCCESS)
        {
            *pWlCommand = WL_CMDCODE_PARAM_GET_MAC_ADRS;
            *pWlResult = pMConfirm->resultCode;
            return FALSE;
        }
        WMSP_CopyMacAddressSwap((u16 *)p->status->MacAddress, (u16 *)pMConfirm->staMacAdrs);
    }

    pConfirm = (WlCmdCfm *)WMSP_WL_ParamSetBeaconSendRecvInd((u16 *)wlBuf, 1);
    if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
    {
        *pWlCommand = WL_CMDCODE_PARAM_SET_BCNTXRX_IND;
        *pWlResult = pConfirm->resultCode;
        return FALSE;
    }

    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         WmspStabilizeBeacon

  Description:  ビーコン安定化対策。IDLEコマンドの直後に呼び出す。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void WmspStabilizeBeacon(void)
{
    *(vu16 *)MREG_TMPTT_ACT_TIME = 200;
    *(vu16 *)MREG_TBTT_ACT_TIME = 2000;
    *(vu16 *)MREG_RF_WAKEUP_TIME = 0x0202;
}


/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
