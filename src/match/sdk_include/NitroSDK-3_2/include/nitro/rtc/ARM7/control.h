/*---------------------------------------------------------------------------*
  Project:  NitroSDK - RTC - include
  File:     control.h

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: control.h,v $
  Revision 1.8  2006/01/18 02:11:20  kitase_hirotake
  do-indent

  Revision 1.7  2005/06/28 09:49:44  yada
  applied for SDK_THREAD_INFINITY

  Revision 1.6  2005/02/28 05:26:03  yosizaki
  do-indent.

  Revision 1.5  2004/07/28 04:31:46  terui
  Fix padding of structure

  Revision 1.4  2004/07/27 07:08:45  yasu
  Add #pragma  warn_padding off

  Revision 1.3  2004/07/20 07:36:43  yada
  tick interval changed 500 -> 5000 (about 10ms)

  Revision 1.2  2004/05/12 11:02:57  terui
  コードサイズ圧縮のため、スレッド用スタックサイズを縮小

  Revision 1.1  2004/05/12 02:28:12  terui
  initial upload

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef NITRO_RTC_ARM7_CONTROL_H_
#define NITRO_RTC_ARM7_CONTROL_H_

#ifdef  __cplusplus
extern "C" {
#endif

/*===========================================================================*/

#include    <nitro/os.h>

/*---------------------------------------------------------------------------*
    定数定義
 *---------------------------------------------------------------------------*/
#define     RTC_MESSAGE_ARRAY_MAX       4       // スレッド同期用メッセージキューのサイズ
#define     RTC_THREAD_STACK_SIZE       256     // スレッドのスタックサイズ
#define     RTC_POLLING_STACK_SIZE      256     // アラーム監視スレッドのスタックサイズ
#define     RTC_POLLING_SPAN_TICK       5000    // アラーム監視時のポーリング間隔(Ticks)


/*---------------------------------------------------------------------------*
    構造体定義
 *---------------------------------------------------------------------------*/
// RTCライブラリ用ワーク構造体

typedef struct RTCWork
{
    OSMessageQueue msgQ;               // スレッド同期用メッセージキュー
    OSMessage msgArray[RTC_MESSAGE_ARRAY_MAX];
    // メッセージを格納するバッファ
    OSThread thread;                   // RTC用スレッド
    u64     stack[RTC_THREAD_STACK_SIZE / sizeof(u64)];
    // RTC用スレッドのスタック
    BOOL    busy;                      // デバイスへの排他アクセス用フラグ
    u16     command;                   // ARM9からのリクエスト保存用
    u16     padding;
    OSThread polling;                  // アラーム監視用スレッド
    OSThreadQueue pollingQ;            // 監視用スレッド同期用スレッドキュー

#ifndef SDK_THREAD_INFINITY
#if ( OS_THREAD_MAX_NUM <= 16 )
    u8      reserved[2];               // for padding 4byte align
#endif
#endif

    u64     pollingStack[RTC_POLLING_STACK_SIZE / sizeof(u64)];
    // 監視用スレッドのスタック
    OSAlarm pollingAlarm;              // アラーム監視ポーリング用タイマー

}
RTCWork;

/*---------------------------------------------------------------------------*
    関数定義
 *---------------------------------------------------------------------------*/
void    RTC_Init(u32 priority);        // 初期化、及びスレッドを開始


/*===========================================================================*/

#ifdef  __cplusplus
}       /* extern "C" */
#endif

#endif /* NITRO_RTC_ARM7_CONTROL_H_ */

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
