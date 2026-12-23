/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_SetMPData.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_SetMPData.c,v $
  Revision 1.28  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.27  2005/12/01 15:05:14  seiki_masashi
  WMPortSend/RecvCallback 構造体に maxSend/RecvDataSize フィールドを追加

  Revision 1.26  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.25  2005/03/04 05:49:59  seiki_masashi
  WM_SEND_QUEUE_FULL の時に restBitmap に正しい値を入れるように修正

  Revision 1.24  2005/03/04 03:58:44  seiki_masashi
  WMSP_PutSendQueue の引数に childBitmap を追加

  Revision 1.23  2005/03/03 14:55:12  seiki_masashi
  minPollBmpMode 使用時の不具合を修正
  WMPortSendCallback 構造体に destBitmap 他を追加

  Revision 1.22  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.21  2005/02/14 12:47:47  terui
  Copyrightを更新。

  Revision 1.20  2005/02/13 22:37:24  seiki_masashi
  送信先が誰も接続していなかったらすぐに返るように修正

  Revision 1.19  2004/09/17 06:31:36  seiki_masashi
  WM_ERRCODE_SEND_QUEUE_FULL が正常に返っていなかった不具合を修正

  Revision 1.18  2004/09/09 05:10:01  seiki_masashi
  SetMPData の callback に引数を渡せるように変更

  Revision 1.17  2004/08/12 00:47:23  seiki_masashi
  子機の場合は destBitmap を強制的に 0x0001 に上書き

  Revision 1.16  2004/08/09 10:17:19  seiki_masashi
  PutSendQueue の第一引数を priority に変更

  Revision 1.15  2004/08/05 09:58:48  seiki_masashi
  tmptt を受け取らないように変更
  連続転送モードの実装変更

  Revision 1.14  2004/08/05 08:25:54  seiki_masashi
  sendQueue の実装に伴う変更

  Revision 1.13  2004/08/04 01:45:43  seiki_masashi
  port 導入の前準備

  Revision 1.12  2004/08/02 06:30:19  terui
  WMstatus -> WMStatusに統一

  Revision 1.11  2004/07/28 02:49:11  terui
  キーシェアリング時にTXOPを増やす処理を追加

  Revision 1.10  2004/07/22 07:08:00  terui
  small fix

  Revision 1.9  2004/07/13 01:47:16  terui
  リクエストバッファの実体を4バイトアライン

  Revision 1.8  2004/07/12 09:05:12  terui
  コンパイル時に警告が出ていた部分を修正

  Revision 1.7  2004/07/10 11:11:55  terui
  Callback only when mp_sendFlag is true.

  Revision 1.6  2004/07/10 10:15:01  terui
  small fix

  Revision 1.5  2004/07/10 06:16:49  yada
  only arrange spacing

  Revision 1.4  2004/07/10 06:14:23  yada
  consider for mp_sendFlag!=TRUE

  Revision 1.3  2004/07/10 06:05:57  yada
  let WMSP_SendMaKeyData() and WMSP_SendMaMP() not be static function.

  Revision 1.2  2004/07/10 06:02:03  yada
  fix a little

  Revision 1.1  2004/07/10 04:48:26  yada
  renewal.  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include        "wmsp_private.h"

/*---------------------------------------------------------------------------*
  Name:         WMSP_SetMPData

  Description:  

  Arguments:    msg : WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_SetMPData(OSMessage msg)
{
    u32    *buf = (u32 *)msg;
    WMSPWork *sys = WMSP_GetSystemWork();
    u16    *sendData;
    u16     sendSize;
    u16     destBitmap;
    u16     port;
    u16     priority;
    WMCallbackFunc callback;
    void   *arg;
    int     result;

    sendData = (u16 *)buf[1];
    sendSize = (u16)buf[2];
    destBitmap = (u16)buf[3];
    port = (u16)buf[4];
    priority = (u16)buf[5];
    callback = (WMCallbackFunc)buf[6];
    arg = (void *)buf[7];

    /* a child always sends to the parent */
    if (sys->wm7buf->status->aid != 0)
    {
        destBitmap = 0x0001U;
    }

    result = WMSP_PutSendQueue(priority, port, destBitmap, sendData, sendSize, callback, arg);

    if (result != WM_ERRCODE_OPERATING)
    {
        WMPortSendCallback *cb_PortSend = (WMPortSendCallback *)WMSP_GetBuffer4Callback2Wm9();
        cb_PortSend->apiid = WM_APIID_PORT_SEND;
        cb_PortSend->errcode = (u16)result;
        cb_PortSend->state = WM_STATECODE_PORT_SEND;
        cb_PortSend->port = port;
        cb_PortSend->restBitmap = destBitmap;
        cb_PortSend->size = sendSize;
        cb_PortSend->data = sendData;
        cb_PortSend->callback = callback;
        cb_PortSend->arg = arg;
        cb_PortSend->seqNo = 0xffff;
        WMSP_ReturnResult2Wm9((void *)cb_PortSend);
    }
}
