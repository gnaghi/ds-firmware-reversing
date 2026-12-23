/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_StartDCF.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_StartDCF.c,v $
  Revision 1.8  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.7  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.6  2005/03/08 11:03:29  terui
  dcf_flagをTRUEにするタイミングをARM9に通知した後に移動。

  Revision 1.5  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.4  2004/08/02 06:30:19  terui
  WMstatus -> WMStatusに統一

  Revision 1.3  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.2  2004/07/10 10:14:50  terui
  small fix

  Revision 1.1  2004/07/10 04:48:26  yada
  renewal.  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include        "wmsp_private.h"

/*---------------------------------------------------------------------------*
  Name:         WMSP_StartDCF

  Description:  

  Arguments:    msg : WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_StartDCF(OSMessage msg)
{
    u32    *buf = (u32 *)msg;
    WMSPWork *sys = WMSP_GetSystemWork();
    WMStatus *status = WMSP_GetStatusStructure();

    WMDcfRecvBuf *recvBuf;
    u16     recvSize;
    OSIntrMode e;

    //---- status/parameters
    recvBuf = (WMDcfRecvBuf *)buf[1];  // DCF受信バッファアドレス
    recvSize = (u16)buf[2];            // DCF受信バッファサイズ

    /* 
     * 2005/03/08 terui
     * ARM9に処理の成功を通知した後にdcf_flagをTRUEにするよう修正
     */
    e = OS_DisableInterrupts();
    status->dcf_recvBuf[0] = recvBuf;
    status->dcf_recvBufSize = recvSize;
    status->dcf_recvBuf[1] = (WMDcfRecvBuf *)((u32)recvBuf + (u32)recvSize);
    status->dcf_recvBufSel = 0;

    status->dcf_sendData = NULL;
    status->dcf_sendSize = 0;
    status->dcf_sendFlag = FALSE;

    //---- become CHILD
    status->state = WM_STATE_DCF_CHILD;

    /* 2005/03/08 terui
       リクエストスレッド内で割込み禁止中にARM9への通知を行った場合、
       OS_LockMutexで必ずロックできるので、スレッドが切り替わることは
       ありえないはず。
       よってdcf_flagを通知の後にTRUEにしても整合性は保たれる。 */

    //---------------- send result to ARM9
    {
        WMStartDCFCallback *cb = (WMStartDCFCallback *)WMSP_GetBuffer4Callback2Wm9();

        //---- set parameters
        cb->apiid = WM_APIID_START_DCF;
        cb->errcode = WM_ERRCODE_SUCCESS;
        cb->state = WM_STATECODE_DCF_START;

        //---- send to ARM9
        WMSP_ReturnResult2Wm9((void *)cb);
    }
    status->dcf_flag = TRUE;
    (void)OS_RestoreInterrupts(e);
}
