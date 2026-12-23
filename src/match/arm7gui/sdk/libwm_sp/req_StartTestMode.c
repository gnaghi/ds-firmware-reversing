/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/* nioufw: NitroSDK 3.2 source, copied for phase 1 matching. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     req_StartTestMode.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: req_StartTestMode.c,v $
  Revision 1.13  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.12  2005/12/06 00:17:59  seiki_masashi
  small fix

  Revision 1.11  2005/11/25 11:36:45  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.10  2005/10/31 07:02:44  ooe
  コールバックの引数を整理。

  Revision 1.9  2005/07/11 00:07:03  ooe
  RFMD製以外のRFにも対応するための変更。

  Revision 1.8  2005/03/16 10:06:36  ooe
  PllLockテスト用のコードを追加。
  一時的に14チャンネルを使用可能にするように修正。

  Revision 1.7  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.6  2004/10/01 04:02:47  terui
  WM_ENABLE_TESTMODEスイッチにより機能を制限するよう改造。

  Revision 1.5  2004/08/03 12:21:42  ooe
  WLの変更に対応

  Revision 1.4  2004/08/02 02:53:03  terui
  構造体名を命名規約に基づき統一

  Revision 1.3  2004/07/20 00:50:37  terui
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

#ifdef  WM_ENABLE_TESTMODE
extern u32 CheckPllLock(void);
extern u32 RF_Read(u32 data);
#endif

/*---------------------------------------------------------------------------*
  Name:         WMSP_StartTestMode

  Description:  テストモードを開始する。

  Arguments:    msg - WM9からFIFO経由で受信したデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
  Name:         WmspError

  Description:  WL操作関数に失敗した場合にWM9にエラーを返す。

  Arguments:    wlCommand - 失敗したWL操作関数ID。
                wlResult  - 失敗した時の Result Sts Code。

  Returns:      None.
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
