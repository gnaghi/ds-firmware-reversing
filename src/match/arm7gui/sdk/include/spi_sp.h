/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraries - spi
  File:     spi_sp.h

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: spi_sp.h,v $
  Revision 1.6  2006/01/18 02:12:27  kitase_hirotake
  do-indent

  Revision 1.5  2005/06/30 00:01:44  yosizaki
  support SDK_THREAD_INFINITY.

  Revision 1.4  2005/02/28 05:26:27  yosizaki
  do-indent.

  Revision 1.3  2005/01/26 02:59:12  yasu
  Copyright 表記の修正

  Revision 1.2  2005/01/25 02:17:27  terui
  SPI_Wait関数を単純な空ループにすることにより最適化

  Revision 1.1  2004/09/06 12:54:18  terui
  libraries/spi/includeからlibraries/spi/ARM7/includeに移動。
  SPI処理予約方式の実装に伴う修正。

  Revision 1.13  2004/08/09 13:23:37  takano_makoto
  SPIi_CheckOwnException()を追加

  Revision 1.12  2004/07/28 02:43:14  terui
  Fix padding of structure

  Revision 1.11  2004/07/27 07:31:28  yasu
  Fix commnet

  Revision 1.10  2004/07/27 07:16:38  yasu
  Add #pragma  warn_padding off

  Revision 1.9  2004/06/23 05:09:12  terui
  メッセージキューを4段から16段に変更。

  Revision 1.8  2004/06/16 11:41:45  terui
  SPI通信完了待ちループにSVC_WaitByLoopを再度追加。
  CWのリンカのバグ対策のために暫定的にコメントアウトしていた所を元に戻した。

  Revision 1.7  2004/06/03 11:15:26  terui
  SPIデバイス毎にスレッド優先度を調整する改造。

  Revision 1.6  2004/06/02 11:13:10  terui
  SPI通信完了待ちループにSVC_WaitByLoopを追加。

  Revision 1.5  2004/05/25 00:59:48  terui
  バイトアクセス排除に伴う修正

  Revision 1.4  2004/05/12 10:48:36  terui
  コンポーネント統合にあたってスレッド用スタックサイズを縮小

  Revision 1.3  2004/05/12 05:26:24  terui
  Delete thread priority definition.

  Revision 1.2  2004/04/29 10:29:21  terui
  排他制御を行う関数定義を追加

  Revision 1.1  2004/04/14 06:26:46  terui
  SPIライブラリのソース整理に伴う更新

  Revision 1.2  2004/04/09 02:59:15  terui
  Correct misspell.

  Revision 1.1  2004/04/05 04:46:32  terui
  Initial upload.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef LIBRARIES_SPI_SP_H_
#define LIBRARIES_SPI_SP_H_

#include    <nitro_sp.h>

#ifdef __cplusplus
extern "C" {
#endif

/*===========================================================================*/

/*---------------------------------------------------------------------------*
    定数定義
 *---------------------------------------------------------------------------*/
#define     SPI_THREAD_STACK_SIZE       512     // スレッドのスタックのサイズ

#define     SPI_DEVICE_COMMAND_DUMMY    0x0000  // SPIデバイス共通ダミー命令

#define     SPI_MESSAGE_ARRAY_MAX       16

#define     SPI_ENTRY_ARGS_MAX          4

/*---------------------------------------------------------------------------*
    構造体定義
 *---------------------------------------------------------------------------*/

// SPIエントリーキュー用ワーク構造体
typedef struct SPIEntry
{
    SPIDeviceType type;
    u32     process;
    u32     arg[SPI_ENTRY_ARGS_MAX];

}
SPIEntry;

// SPIデバイス全体ワーク用構造体
typedef struct SPIWork
{
    BOOL    exception;                 // SPIデバイス操作の排他フラグ
    SPIDeviceType type;                // 操作中のSPIデバイス種別

    OSThread thread;
    u64     stack[SPI_THREAD_STACK_SIZE / sizeof(u64)];
    OSMessageQueue message;            // 各デバイス共有スレッドの同期用
    OSMessage msg_buf[SPI_MESSAGE_ARRAY_MAX];
    SPIEntry entry[SPI_MESSAGE_ARRAY_MAX];
    u32     entryIndex;

    OSThreadQueue lock;                // ARM7の別ライブラリからの排他操作用

#ifndef SDK_THREAD_INFINITY
#if ( OS_THREAD_MAX_NUM <= 16 )
    u8      reserved[2];               // for padding 4byte align
#endif
#endif

    u32     lockId;

}
SPIWork;


/*---------------------------------------------------------------------------*
    関数定義
 *---------------------------------------------------------------------------*/
void    SPI_Lock(u32 id);              // 外部スレッドから呼ばれ、SPIデバイスの操作権利を取得する
void    SPI_Unlock(u32 id);            // 外部スレッドから呼ばれ、SPIデバイスの操作権利を解放する

void    SPIi_ReturnResult(u16 command, u16 result);
BOOL    SPIi_CheckException(SPIDeviceType type);
void    SPIi_GetException(SPIDeviceType type);
void    SPIi_ReleaseException(SPIDeviceType type);
BOOL    SPIi_SetEntry(SPIDeviceType type, u32 process, u16 args, ...);
BOOL    SPIi_CheckEntry(void);

/*---------------------------------------------------------------------------*
    インライン関数定義
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
  Name:         SPI_Wait

  Description:  SPIを用いたデータ転送を実行中の場合、1バイト転送が完了するまで
                待機する。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
static inline void SPI_Wait(void)
{
    while (reg_SPI_SPICNT & REG_SPI_SPICNT_BUSY_MASK)
    {
    }
}

/*---------------------------------------------------------------------------*
  Name:         SPI_Dummy

  Description:  SPIにてダミー命令を送信開始する。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
static inline void SPI_Dummy(void)
{
    reg_SPI_SPID = SPI_DEVICE_COMMAND_DUMMY;
}

/*---------------------------------------------------------------------------*
  Name:         SPI_Send

  Description:  SPIにて指定された1バイトデータを送信開始する。

  Arguments:    data - デバイスに送信する1バイトのデータ。
                       u16の下位8ビットに格納。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static inline void SPI_Send(u16 data)
{
    reg_SPI_SPID = (u16)(data & 0x00ff);
}

/*---------------------------------------------------------------------------*
  Name:         SPI_Receive

  Description:  SPIにて受信したデータ1バイトを取得する。

  Arguments:    None.

  Returns:      u16  - 受信した1バイトのデータ。u16の下位8ビットが有効。
 *---------------------------------------------------------------------------*/
static inline u16 SPI_Receive(void)
{
    return (u16)(reg_SPI_SPID & 0x00ff);
}

/*---------------------------------------------------------------------------*
  Name:         SPI_DummyWait

  Description:  SPIにてダミー命令を送信し、送信が完了するまで待つ。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
static inline void SPI_DummyWait(void)
{
    SPI_Dummy();
    SPI_Wait();
}

/*---------------------------------------------------------------------------*
  Name:         SPI_SendWait

  Description:  SPIにて指定された1バイトデータを送信し、送信が完了するまで待つ。
                指定するデータはu16の下位8ビットに格納。

  Arguments:    data - デバイスに送信する1バイトのデータ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static inline void SPI_SendWait(u16 data)
{
    SPI_Send(data);
    SPI_Wait();
}

/*---------------------------------------------------------------------------*
  Name:         SPI_DummyWaitReceive

  Description:  SPIにてダミーデータを送信し、送信が完了するまで待ち、受信した
                データ1バイトを取得する。

  Arguments:    None.

  Returns:      u16  - 受信した1バイトのデータ。u16の下位8ビットが有効。
 *---------------------------------------------------------------------------*/
static inline u16 SPI_DummyWaitReceive(void)
{
    SPI_Dummy();
    SPI_Wait();
    return SPI_Receive();
}

/*---------------------------------------------------------------------------*
  Name:         SPI_SendWaitReceive

  Description:  SPIにて指定された1バイトデータを送信し、送信が完了するまで待ち、
                受信したデータ1バイトを取得する。

  Arguments:    data - デバイスに送信する1バイトのデータ。
                       指定するデータはu16の下位8ビットに格納。

  Returns:      u8  - 受信した1バイトのデータ。u16の下位8ビットが有効。
 *---------------------------------------------------------------------------*/
static inline u16 SPI_SendWaitReceive(u16 data)
{
    SPI_Send(data);
    SPI_Wait();
    return SPI_Receive();
}

/*===========================================================================*/

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* LIBRARIES_SPI_H_ */

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
