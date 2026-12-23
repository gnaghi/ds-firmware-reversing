/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WVR - include
  File:     wvr_sp.h

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: wvr_sp.h,v $
  Revision 1.3  2006/01/18 02:12:40  kitase_hirotake
  do-indent

  Revision 1.2  2005/02/28 05:26:35  yosizaki
  do-indent.

  Revision 1.1  2004/12/20 00:44:48  terui
  Initial upload.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#ifndef NITRO_WVR_ARM7_WVR_SP_H_
#define NITRO_WVR_ARM7_WVR_SP_H_

#ifdef  __cplusplus
extern "C" {
#endif

/*===========================================================================*/

/*---------------------------------------------------------------------------*
  Name:         WVR_Begin

  Description:  WVRライブラリ外部から無線ライブラリの駆動を開始する。
                WVR_Initの代わりに起動時に一度だけ呼び出される。
                呼び出された後の駆動制御は考慮しない。mongoose専用

  Arguments:    handle  -   WLライブラリに与えるWRAM内のヒープのハンドル。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void    WVR_Begin(OSHeapHandle handle);

/*---------------------------------------------------------------------------*
  Name:         WVR_ShelterExtWram

  Description:  AUTOLOAD時に拡張WRAMに配置されるべきバイナリのブロックを
                メインメモリ内のアリーナから確保したバッファに退避する。
                メインメモリのアリーナに128Kbyteの空きが必要で、拡張WRAMに配置
                されるべきブロックが無い場合は実質無駄になる。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void    WVR_ShelterExtWram(void);

/*---------------------------------------------------------------------------*
  Name:         WVR_Init

  Description:  無線駆動制御ライブラリを初期化する。ichneumon専用。
                初期化直後の無線ライブラリの駆動状態は停止状態。

  Arguments:    handle  -   WLライブラリに与える WRAM 内のヒープハンドルを指定。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void    WVR_Init(OSHeapHandle handle);

/*---------------------------------------------------------------------------*
  Name:         WVR_Shutdown

  Description:  無線ハードウェアを強制的に停止させる。
                正統な手順を踏んだ停止処理ではないので、呼び出し以後の復旧を
                考慮していないのはもちろん、呼び出し以後の無線ライブラリの
                状態管理にもなんら考慮していない。
                アプリケーションの強制停止処理等での使用のみを想定。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void    WVR_Shutdown(void);


/*===========================================================================*/

#ifdef  __cplusplus
}       /* extern "C" */
#endif

#endif /* NITRO_WVR_ARM7_WVR_SP_H_ */

/*---------------------------------------------------------------------------*
    End of file
 *---------------------------------------------------------------------------*/
