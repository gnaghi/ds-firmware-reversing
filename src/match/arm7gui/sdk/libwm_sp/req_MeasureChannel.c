/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_MeasureChannel.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_MeasureChannel.c,v $
  Revision 1.17  2006/08/17 11:25:04  kitase_hirotake
  undo

  Revision 1.16  2006/08/17 10:58:30  kitase_hirotake
  IDLE 状態になった際に、WMStatus.wep_flag を FALSE にするよう変更

  Revision 1.15  2006/07/06 11:09:07  okubata_ryoma
  undo

  Revision 1.13  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.12  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.11  2005/03/08 06:46:45  terui
  パワーセーブモード変更時に状態を退避するよう機能追加。

  Revision 1.10  2005/03/04 04:45:59  seiki_masashi
  状態チェックを強化

  Revision 1.9  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.8  2004/09/13 07:43:20  ooe
  small fix

  Revision 1.7  2004/09/10 11:01:55  terui
  シーケンス完了後、CLASS1からIDLE状態に戻すように改造。

  Revision 1.6  2004/08/24 10:53:57  ooe
  small fix

  Revision 1.5  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.4  2004/07/30 05:19:41  ooe
  コマンドを実際に発行できるようにした

  Revision 1.3  2004/07/29 12:23:15  ooe
  initial release


  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "wmsp_private.h"


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void WmspError(u16 wlCommand, u16 wlResult);


/*---------------------------------------------------------------------------*
  Name:         WMSP_MeasureChannel

  Description:  チャンネルの使用状況を測定する

  Arguments:    msg - WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_MeasureChannel(OSMessage msg)
{
#pragma unused( msg )
#define MEAS_CHANNEL_MAX    16
    WMArm7Buf *p = WMSP_GetSystemWork()->wm7buf;
    u32     wlBuf[128];
    u16    *buf = (u16 *)wlBuf;
    u16     ccaMode;
    u16     edThreshold;
    u16     measureTime;
    u16     channel;
    u8      channelList[MEAS_CHANNEL_MAX];
    u16     current_state;
    WlMlmeMeasureChannelCfm *pConfirm;
    {
        WlDevGetStationStateCfm *p_confirm;
        p_confirm = WMSP_WL_DevGetStationState(buf);
        if (p_confirm->resultCode != WL_CMDRES_SUCCESS)
        {
            WmspError(WL_CMDCODE_DEV_GET_STATE, p_confirm->resultCode);
            return;
        }
        current_state = p_confirm->state;
    }
    p->status->mode = WL_CMDLABEL_MODE_CHILD;
    if (current_state == WL_STA_IDLE)
    {
        if (!WMSP_SetAllParams(WM_APIID_START_SCAN, buf))
            return;
        {
            WlDevClass1Cfm *p_confirm;
            p_confirm = WMSP_WL_DevClass1(buf);
            if (p_confirm->resultCode != WL_CMDRES_SUCCESS)
            {
                WmspError(WL_CMDCODE_DEV_CLASS1, p_confirm->resultCode);
                return;
            }
        }
        p->status->state = WM_STATE_CLASS1;
        {
            WlMlmePowerManagementCfm *p_confirm;
            u16     pwrMgtMode;
            u16     wakeUp;
            u16     recieveDtims;
            pwrMgtMode = WL_CMDLABEL_PMG_PS;
            wakeUp = WL_CMDLABEL_WAKEUP_NORMAL;
            recieveDtims = WL_CMDLABEL_RX_ALL_DTIM;
            p_confirm = WMSP_WL_MlmePowerManagement(buf, pwrMgtMode, wakeUp, recieveDtims);
            if (p_confirm->resultCode != WL_CMDRES_SUCCESS)
            {
                WmspError(WL_CMDCODE_MLME_PWRMGT, p_confirm->resultCode);
                return;
            }
        }
        current_state = WL_STA_CLASS1;
    }
    {
        WMMeasureChannelReq *args = (WMMeasureChannelReq *)msg;
        ccaMode = args->ccaMode;
        edThreshold = args->edThreshold;
        channel = args->channel;
        measureTime = args->measureTime;
        MI_CpuFill8(channelList, 0x00, MEAS_CHANNEL_MAX);
        channelList[0] = (u8)channel;
    }
    {
        pConfirm = WMSP_WL_MlmeMeasureChannel(buf, ccaMode, edThreshold, measureTime, channelList);
        if (pConfirm->resultCode != WL_CMDRES_SUCCESS)
        {
            WmspError(WL_CMDCODE_MLME_MEASCH, pConfirm->resultCode);
            return;
        }
    }
    {
        u16     cb_channel;
        u16     cb_ccaBusyRatio;
        WMMeasureChannelCallback *cb;
        cb_channel = (u16)(pConfirm->ccaBusyInfo[0] & 0x00ff);
        cb_ccaBusyRatio = (u16)(pConfirm->ccaBusyInfo[0] >> 8);
        {
            WlDevIdleCfm *p_confirm = WMSP_WL_DevIdle(buf);
            if (p_confirm->resultCode != WL_CMDRES_SUCCESS)
            {
                WmspError(WL_CMDCODE_DEV_IDLE, p_confirm->resultCode);
                return;
            }
        }
        p->status->state = WM_STATE_IDLE;
        cb = (WMMeasureChannelCallback *)WMSP_GetBuffer4Callback2Wm9();
        cb->apiid = WM_APIID_MEASURE_CHANNEL;
        cb->errcode = WM_ERRCODE_SUCCESS;
        cb->channel = cb_channel;
        cb->ccaBusyRatio = cb_ccaBusyRatio;
        WMSP_ReturnResult2Wm9((void *)cb);
    }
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
    cb->apiid = WM_APIID_MEASURE_CHANNEL;
    cb->errcode = WM_ERRCODE_FAILED;
    cb->wlCmdID = wlCommand;
    cb->wlResult = wlResult;
    WMSP_ReturnResult2Wm9((void *)cb);
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
