/* nioufw: NitroSDK 3.2 wm_sp.h without SDK_CPU_COPY_WL (the firmware WL uses DMA copies). */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - include
  File:     wm_sp.h

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: wm_sp.h,v $
  Revision 1.17  2006/01/18 02:12:40  kitase_hirotake
  do-indent

  Revision 1.16  2005/02/28 05:26:35  yosizaki
  do-indent.

  Revision 1.15  2004/11/09 06:47:13  terui
  WM_WL_HEAP_SIZE定数を追加定義。

  Revision 1.14  2004/10/06 07:06:19  ooe
  SDK_SMALL_BUILD_WLスイッチをデフォルトでOFFにした。

  Revision 1.13  2004/10/01 04:08:40  terui
  WLライブラリにてDMAコピーを使用しなくするためのコンパイルスイッチを定義。

  Revision 1.12  2004/09/29 10:07:24  terui
  無線関連スレッドの優先度を高低２段階に変更可能にする仕様への対応。

  Revision 1.11  2004/09/07 00:13:52  terui
  WL用バッファサイズ定数定義の名称を変更

  Revision 1.10  2004/09/06 13:04:06  terui
  使用DMA番号、DMA最大長をこのファイルで管理するよう定義を移動。

  Revision 1.9  2004/08/31 23:56:01  terui
  WLが使用するDMA番号を3->2へ。サウンドとの共存問題の暫定対策です。

  Revision 1.8  2004/08/27 08:17:30  terui
  Change pass to version_wl.h

  Revision 1.7  2004/08/26 09:38:43  miya
  define WL DMA No.

  Revision 1.6  2004/07/27 09:54:11  yasu
  Append version_wl.h

  Revision 1.5  2004/07/20 01:18:41  terui
  WMSP仕様変更に伴い使用されなくなった定義を削除

  Revision 1.4  2004/07/10 11:49:24  terui
  Marioneaインストール場所変更に伴う修正

  Revision 1.3  2004/07/08 09:48:32  terui
  WM7の改造開始に伴う変更

  Revision 1.2  2004/06/19 04:03:19  miya
  ver. up Marionea-1.48.00

  Revision 1.1  2004/05/26 08:50:01  terui
  無線組み込みに伴う追加

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#ifndef NITRO_WM_ARM7_WM_SP_H_
#define NITRO_WM_ARM7_WM_SP_H_

#ifdef  __cplusplus
extern "C" {
#endif

/*===========================================================================*/

#include <nitro.h>
#include <nitro_wl/common/version_wl.h>
#include <nitro_wl/ARM7/WlLib.h>


/*---------------------------------------------------------------------------*
    定数定義
 *---------------------------------------------------------------------------*/
#define WM_WL_WORK_SIZE         0x700
#define WM_WL_STACK_SIZE        0x600
#define WM_WL_CAMTABLE_NUM      16
#define WM_WL_HEAP_SIZE         0x2100

/* WMSP内でDMAを使用しない対策が施されたので実質何を指定しても無関係です。 */
// WMライブラリが使用するDMA番号
#define WM_SP_WM_DMA_NO         3

/* 下記スイッチによりWLはDMAを使用しなくなるので実質何を指定しても無関係です。*/
// WLライブラリが使用するDMA番号
#define WM_SP_WL_DMA_NO         2
// WLライブラリが使用するDMAの最大サイズ
//(サウンドDMAの品質との関係で決定する?)
#define WM_DMA_MAX_SIZE         64

// WLライブラリにてDMAを使用しないようにする設定
//#define SDK_SMALL_BUILD_WL      1       // Marionea1.87.01以降で有効なスイッチ
//#define   SDK_SIMPLE_DIAG_WL  1       // Marionea1.87.01以降で有効なスイッチ
/* nioufw: the firmware WL still copies with DMA (no SDK_CPU_COPY_WL) */
// #define SDK_CPU_COPY_WL         1      // Marionea2.10.00以降で有効なスイッチ
/* この状態でWLライブラリをコンパイルし直す必要があります。 */


/*---------------------------------------------------------------------------*
    構造体定義
 *---------------------------------------------------------------------------*/
// WMSP初期化用 構造体
#if ( SDK_VERSION_WL >= 20900 ) && !defined(NIOUFW_WM_OLD)   /* nioufw: the firmware WM predates the low/high priorities */
typedef struct WmInit
{
    u32     dmaNo;
    u32     indPrio_low;
    u32     indPrio_high;
    u32     reqPrio_low;
    u32     reqPrio_high;
    u32     wlPrio_low;
    u32     wlPrio_high;
}
WmInit;
#else
typedef struct WmInit
{
    u32     dmaNo;
    u32     indPrio;
    u32     reqPrio;

}
WmInit;
#endif

/*---------------------------------------------------------------------------*
    関数定義
 *---------------------------------------------------------------------------*/
// WMSPの初期化処理
/*  WLの起動、WMスレッドの作成・起動、及びWMで使用するFIFOの設定を行います。
    NitroSpMain()にて起動時に一度だけコールしてください。 */
void    WM_sp_init(WlInit *wlInit, WmInit *wmInit);


/*===========================================================================*/

#ifdef  __cplusplus
}       /* extern "C" */
#endif

#endif /* NITRO_WM_ARM7_WM_SP_H_ */

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
