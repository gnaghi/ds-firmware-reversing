/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_SetDCFData.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_SetDCFData.c,v $
  Revision 1.14  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.13  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.12  2005/07/27 06:55:59  ooe
  WL_RATE_1MBPSとWL_RATE_2MBPSの定義を、wmsp_private.hに移動。

  Revision 1.11  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.10  2004/10/08 08:37:16  ooe
  small fix

  Revision 1.9  2004/10/05 09:45:28  terui
  MACアドレスをu8型の配列に統一。

  Revision 1.8  2004/10/05 00:32:33  ooe
  WMSP_CopyMacAddressSwapを削除。

  Revision 1.7  2004/08/02 06:30:19  terui
  WMstatus -> WMStatusに統一

  Revision 1.6  2004/07/13 01:47:16  terui
  リクエストバッファの実体を4バイトアライン

  Revision 1.5  2004/07/12 09:05:12  terui
  コンパイル時に警告が出ていた部分を修正

  Revision 1.4  2004/07/10 10:15:11  terui
  small fix

  Revision 1.3  2004/07/10 06:35:21  terui
  関数名を修正

  Revision 1.2  2004/07/10 06:22:37  yada
  fix a little

  Revision 1.1  2004/07/10 04:48:26  yada
  renewal.  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include        "wmsp_private.h"

/*---------------------------------------------------------------------------*
  Name:         WMSP_SetDCFData

  Description:

  Arguments:    msg : WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_SetDCFData(OSMessage msg)
{
    u32    *buf = (u32 *)msg;
    WMStatus *status = WMSP_GetStatusStructure();

    u32     wlBuf[128];
    WlTxFrame wlTxFrame;
    WlMaDataCfm *wlResult;

    //---- set status structure
    MI_CpuCopy8(&buf[1], status->dcf_destAdr, 6);
    status->dcf_sendData = (u16 *)buf[3];       // 送信データのポインタ
    status->dcf_sendSize = (u16)buf[4]; // 送信データサイズ
    status->dcf_sendFlag = TRUE;       // 送信要求フラグセット

    //---- make WlTxFrame
    MI_CpuClear16(&wlTxFrame, sizeof(wlTxFrame));       // zzzz WMSP_WL_MaData でクリアしているが…
    wlTxFrame.frameId = (u16)0;        // zzzz 付加可能なＩＤは使用していない
    wlTxFrame.length = (u16)buf[4];    // 送信データサイズ
//    wlTxFrame.rate        = 
//      (status->rate == WL_CMDLABEL_RATE_2M)? WL_RATE_2MBPS: WL_RATE_1MBPS;  // 送信レート
    MI_WriteByte(&wlTxFrame.rate,
                 (u8)((status->rate == WL_CMDLABEL_RATE_2M) ? WL_RATE_2MBPS : WL_RATE_1MBPS));
    MI_CpuCopy8(&buf[1], wlTxFrame.destAdrs, WM_SIZE_MACADDR);  // 送信先MACアドレス
    MI_CpuCopy8(status->MacAddress, wlTxFrame.srcAdrs, WM_SIZE_MACADDR);        // 送信元MACアドレス
    wlTxFrame.datap = (u16 *)buf[3];   // 送信データへのポインタ

    //---------------- send command to WL
    wlResult = WMSP_WL_MaData((u16 *)wlBuf, &wlTxFrame);

    //---------------- send result to ARM9
    {
        WMCallback *cb = (WMCallback *)WMSP_GetBuffer4Callback2Wm9();

        //---- set parameters
        cb->apiid = WM_APIID_SET_DCF_DATA;
        cb->errcode = (wlResult->resultCode == WL_CMDRES_SUCCESS) ?
            WM_ERRCODE_SUCCESS : WM_ERRCODE_FAILED;
        if (wlResult->resultCode != WL_CMDRES_SUCCESS)
        {
            cb->wlCmdID = WL_CMDCODE_MA_DATA;
            cb->wlResult = wlResult->resultCode;
        }

        //---- send to ARM9
        WMSP_ReturnResult2Wm9((void *)cb);
    }
}
