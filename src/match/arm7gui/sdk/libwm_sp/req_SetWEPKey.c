/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_SetWEPKey.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_SetWEPKey.c,v $
  Revision 1.13  2006/08/17 10:56:56  kitase_hirotake
  wep_flag が TRUE の場合のみ wepkey を設定するよう変更

  Revision 1.12  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.11  2005/11/25 11:36:44  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.10  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.9  2005/02/03 23:39:59  ooe
  Copyright 表記の修正。

  Revision 1.8  2005/02/03 11:29:29  ooe
  WMSP_SetWEPKeyExを追加。

  Revision 1.7  2004/10/04 02:06:41  terui
  CpuCopyのアラインを調整

  Revision 1.6  2004/10/01 04:00:12  terui
  DMAコピーをCPUコピーに変更。

  Revision 1.5  2004/08/02 06:30:19  terui
  WMstatus -> WMStatusに統一

  Revision 1.4  2004/07/20 01:53:04  terui
  small fix

  Revision 1.3  2004/07/20 00:58:47  terui
  暗号化を指定された場合、暗号化実行フラグをセットするよう機能追加

  Revision 1.2  2004/07/10 10:14:55  terui
  small fix

  Revision 1.1  2004/07/10 04:48:26  yada
  renewal.  initial release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include        "wmsp_private.h"

/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
  Name:         WMSP_SetWEPKey

  Description:  暗号機能、暗号キーを設定する。

  Arguments:    msg : WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
  Name:         WMSP_SetWEPKeyEx

  Description:  暗号機能、暗号キー、暗号キーIDを設定する。

  Arguments:    msg : WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
  Name:         WmspError

  Description:  WL操作関数に失敗した場合にWM9にエラーを返す。

  Arguments:    wlCommand - 失敗したWL操作関数ID
                wlResult  - 失敗した時の Result Sts Code 。

  Returns:      None.
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
    End of file
 *---------------------------------------------------------------------------*/
