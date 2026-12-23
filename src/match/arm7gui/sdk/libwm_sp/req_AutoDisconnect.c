/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_AutoDisconnect.c

  Copyright 2003-2005 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_AutoDisconnect.c,v $
  Revision 1.6  2005/02/28 05:26:29  yosizaki
  do-indent.

  Revision 1.5  2004/10/26 00:52:52  terui
  WMSP_DisconnectCoreに引数が追加されたことに対応。

  Revision 1.4  2004/09/28 05:18:18  ooe
  ipl_branchとマージ(AutoDisconnect仕様変更)

  Revision 1.3  2004/09/28 01:28:53  seiki_masashi
  CleanSendQueue を一時的に無効に変更

  Revision 1.2  2004/09/25 15:03:54  seiki_masashi
  WMSP_CleanSendQueue の追加

  Revision 1.1  2004/09/23 12:22:35  ooe
  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#include        "wmsp_private.h"

/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
  Name:         WMSP_AutoDisconnect

  Description:  親機のTGIDが変更されていることを検出したときに、自動的に切断する。

  Arguments:    msg : 切断相手のビットマップ

  Returns:      None.
 *---------------------------------------------------------------------------*/
void WMSP_AutoDisconnect(OSMessage msg)
{
    (void)WMSP_DisconnectCore(msg, TRUE);
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
