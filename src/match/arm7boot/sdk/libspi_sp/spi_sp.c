/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraries - spi
  File:     spi_sp.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: spi_sp.c,v $
  Revision 1.17  2006/01/18 02:12:29  kitase_hirotake
  do-indent

  Revision 1.16  2005/02/28 05:26:32  yosizaki
  do-indent.

  Revision 1.15  2004/09/08 01:24:24  terui
  TEGではPM関連機能が動作しないように修正。

  Revision 1.14  2004/09/06 13:21:18  terui
  SPI処理予約方式の実装に伴う修正。

  Revision 1.13  2004/09/04 09:26:26  yosiokat
  SDK_SMALL_BUILD定義時にマイクのコードを削るよう変更。

  Revision 1.12  2004/08/09 13:21:51  takano_makoto
  SPIi_CheckOwnException()を追加

  Revision 1.11  2004/06/23 05:07:54  terui
  PXIコールバック内でのOS_SendMessageをNOBLOCKに変更。

  Revision 1.10  2004/06/06 23:57:51  terui
  オーバーレイロード時にbssがクリアされない不具合に暫定対応。

  Revision 1.9  2004/06/03 11:16:22  terui
  SPIデバイス毎にスレッド優先度を調整する改造。

  Revision 1.8  2004/06/02 08:53:09  terui
  PXIの応答に失敗時、無限にリトライするよう変更。

  Revision 1.7  2004/05/25 00:57:17  terui
  バイトアクセスを排除し、メインメモリで動作するよう修正

  Revision 1.6  2004/05/12 10:49:46  terui
  コードサイズ圧縮のため、PMIC関連の雛型コールを一旦コメントアウト

  Revision 1.5  2004/05/12 05:27:49  terui
  SPI_Initにスレッド優先度を指定するよう修正

  Revision 1.4  2004/04/29 10:24:12  terui
  排他制御の内部管理を行う関数群を追加
  ARM7での外部ライブラリから排他アクセスを行う為のI/Fを追加

  Revision 1.3  2004/04/14 06:27:50  terui
  SPIライブラリのソース整理に伴う更新

  Revision 1.2  2004/04/09 03:01:52  terui
  Correct subroutine which receive command from FIFO.

  Revision 1.1  2004/04/05 04:48:03  terui
  Initial upload

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    <nitro_sp.h>
#include    "spi_sp.h"
#include    "tp_sp.h"

#ifndef SDK_SMALL_BUILD
#include    "mic_sp.h"
#endif

#ifndef SDK_TEG
#include    "pm_sp.h"
#endif

#include    "nvram_sp.h"


/*---------------------------------------------------------------------------*
    静的変数定義
 *---------------------------------------------------------------------------*/
// 初期化判定用
static u16 spiInitialized;

// ワーク用
static SPIWork spiWork;

/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static void SpiCommonThread(void *arg);
static void SpiPxiCallback(PXIFifoTag tag, u32 data, BOOL err);


/*---------------------------------------------------------------------------*
  Name:         SPI_Init

  Description:  SPIライブラリを初期化する。

  Arguments:    prio    -   SPI共通スレッドの優先度

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SPI_Init(u32 prio)
{
    // 初期化済みを確認
    if (spiInitialized)
    {
        return;
    }
    spiInitialized = 1;

    // 変数初期化
    spiWork.exception = FALSE;
    spiWork.type = SPI_DEVICE_TYPE_MAX;

    // 各デバイスを初期化
    TP_Init();
    NVRAM_Init();
#ifndef SDK_SMALL_BUILD
    MIC_Init();
#endif
#ifndef SDK_TEG
    PM_Init();
#endif

    // PXI関連を初期化
    PXI_Init();
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_TOUCHPANEL, SpiPxiCallback);
#ifndef SDK_SMALL_BUILD
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_MIC, SpiPxiCallback);
#endif
#ifndef SDK_TEG
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_PM, SpiPxiCallback);
#endif
    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_NVRAM, SpiPxiCallback);

    // エントリーキューを初期化
    OS_InitMessageQueue(&(spiWork.message), spiWork.msg_buf, SPI_MESSAGE_ARRAY_MAX);
    {
        s32     i;

        for (i = 0; i < SPI_MESSAGE_ARRAY_MAX; i++)
        {
            MI_CpuFill8(&spiWork.entry[i], 0, sizeof(SPIEntry));
        }
        spiWork.entryIndex = 0;
    }

    // 排他共通スレッドを作成
    OS_InitThreadQueue(&(spiWork.lock));
    OS_CreateThread(&(spiWork.thread),
                    SpiCommonThread,
                    0,
                    (void *)(spiWork.stack + (SPI_THREAD_STACK_SIZE / sizeof(u64))),
                    SPI_THREAD_STACK_SIZE, prio);
    OS_WakeupThreadDirect(&(spiWork.thread));
}

/*---------------------------------------------------------------------------*
  Name:         SPI_Lock

  Description:  SPIデバイス操作権利を取得し、他のプロセスが操作できないように
                ロックする。操作権利を取得できるまで戻らない。
       Notice:  SPIデバイス操作の排他制御はスレッドにて駆動しているので、外部
                から排他的にSPIデバイスにアクセスするにはスレッド内でこの関数
                を呼ぶ必要がある。
                割込みハンドラ内など、割込みの禁止された状態での呼び出しは禁止。
                ARM9がロックしてデバイス操作している場合に、ARM9からのアンロック
                はPXI割込みでしか取得できない為。

  Arguments:    id - ロックする際の鍵。アンロックの際に必要。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SPI_Lock(u32 id)
{
    OSIntrMode enabled;

    while (TRUE)
    {
        // 割込み禁止
        enabled = OS_DisableInterrupts();
        // SPIデバイス操作権利を確認
        if (spiWork.exception)
        {
            // 割込み許可状態戻し
            (void)OS_RestoreInterrupts(enabled);
            // 操作権利が解放されるまで寝る
            OS_SleepThread(&(spiWork.lock));
            // ループのはじめからリトライ
            // (OS_SleepThreadから復帰後、割込み禁止するまでの間に
            //  クリティカルなタイミングで割込まれた場合の対策)
            continue;
        }
        else
        {
            // SPIデバイス操作権利を取得
            SPIi_GetException(SPI_DEVICE_TYPE_ARM7);
            spiWork.lockId = id;
            // 割込み許可状態戻し
            (void)OS_RestoreInterrupts(enabled);
            // ループから抜ける
            break;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         SPI_Unlock

  Description:  占有していたSPIデバイス操作権利を解放し、他のプロセスがデバイス
                を操作可能な状態にする。

  Arguments:    id - ロック時に指定した、アンロックする為の鍵。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SPI_Unlock(u32 id)
{
    OSIntrMode enabled;

    if (spiWork.exception && (spiWork.type == SPI_DEVICE_TYPE_ARM7) && (spiWork.lockId == id))
    {
        // 割込み禁止
        enabled = OS_DisableInterrupts();
        // SPIデバイス操作権利を解放
        spiWork.type = SPI_DEVICE_TYPE_MAX;
        spiWork.exception = FALSE;
        spiWork.lockId = 0;
        // 割込み許可状態戻し
        (void)OS_RestoreInterrupts(enabled);
        // 別スレッドがSPI_Lock関数で待っている場合、これを起こす
        OS_WakeupThread(&(spiWork.lock));
    }
}

/*---------------------------------------------------------------------------*
  Name:         SPIi_ReturnResult

  Description:  PXI経由で処理結果をARM9に送信する。

  Arguments:    command - 処理したコマンド。
                result -  処理結果。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SPIi_ReturnResult(u16 command, u16 result)
{
    PXIFifoTag tag;

    // コマンドからPXI用タグを選択
    switch (command & 0x0070)
    {

        // タッチパネル関連コマンド
    case 0x0000:
    case 0x0010:
        tag = PXI_FIFO_TAG_TOUCHPANEL;
        break;

#ifndef SDK_SMALL_BUILD
        // マイク関連コマンド
    case 0x0040:
    case 0x0050:
        tag = PXI_FIFO_TAG_MIC;
        break;
#endif

#ifndef SDK_TEG
        // パワーマネジメント関連コマンド
    case 0x0060:
    case 0x0070:
        tag = PXI_FIFO_TAG_PM;
        break;
#endif

        // NVRAM(フラッシュROM)関連コマンド
    case 0x0020:
    case 0x0030:
        tag = PXI_FIFO_TAG_NVRAM;
        break;
    }

    // PXIに送信実行(成功するまでリトライ)
    while (0 > PXI_SendWordByFifo(tag,
                                  SPI_PXI_START_BIT |
                                  SPI_PXI_END_BIT |
                                  (0 << SPI_PXI_INDEX_SHIFT) |
                                  ((u32)((command & 0x00ff) | 0x0080) << 8) |
                                  (u32)(result & 0x00ff), 0))
    {
    }
}

/*---------------------------------------------------------------------------*
  Name:         SPIi_CheckException

  Description:  排他フラグを確認する。
                操作中デバイスが指定されたデバイスと同じ場合のみ排他されていても
                操作を許可する旨を示す。

  Arguments:    type - 操作しようとするデバイスのタイプ

  Returns:      BOOL - 他のデバイスによって操作されていないので操作許可の場合は
                       TRUE 、他のデバイスにより操作中である場合は FALSE を返す。
 *---------------------------------------------------------------------------*/
BOOL SPIi_CheckException(SPIDeviceType type)
{
#pragma unused( type )

    if (spiWork.exception)
    {
        return FALSE;
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         SPIi_GetException

  Description:  SPI排他制御用に該当デバイスを操作する権利を取得する。

       Notice:  SPIi_CheckExceptionにて許可を確認してから呼び出す。
                チェックのみ行う場合があるのでCheckとGetを分けることにする。
                Check後Getまでの間に割込み等で別ルーチンによってGetが呼ばれたり
                しないように注意する必要がある。

  Arguments:    type - 操作権利を獲得するSPIデバイス種別。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SPIi_GetException(SPIDeviceType type)
{
    spiWork.exception = TRUE;
    spiWork.type = type;
}

/*---------------------------------------------------------------------------*
  Name:         SPIi_ReleaseException

  Description:  SPI排他制御用に該当デバイスを操作する権利を解放する。

  Arguments:    type - 操作権利を獲得しているSPIデバイス種別。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void SPIi_ReleaseException(SPIDeviceType type)
{
    if (spiWork.type == type)
    {
        spiWork.type = SPI_DEVICE_TYPE_MAX;
        spiWork.exception = FALSE;
        OS_WakeupThread(&(spiWork.lock));
    }
}

/*---------------------------------------------------------------------------*
  Name:         SPIi_SetEntry

  Description:  SPI排他制御スレッドにSPIデバイス操作要求を予約する。

  Arguments:    type    -   SPIデバイス種別を指定。
                process -   行うべき操作のIDを指定。
                args    -   操作に伴うパラメータの数を指定。
                ...     -   各パラメータをu32型で指定。

  Returns:      BOOL    -   予約に成功した場合にTRUEを、失敗した場合にFALSEを返す。
 *---------------------------------------------------------------------------*/
BOOL SPIi_SetEntry(SPIDeviceType type, u32 process, u16 args, ...)
{
    OSIntrMode e;
    void   *w;
    va_list vlist;
    s32     i;

    // 引数の数をチェック
    if (args > SPI_ENTRY_ARGS_MAX)
    {
        return FALSE;
    }

    e = OS_DisableInterrupts();
    spiWork.entry[spiWork.entryIndex].type = type;
    spiWork.entry[spiWork.entryIndex].process = process;

    // 指定数個の引数を追加
    va_start(vlist, args);
    for (i = 0; i < args; i++)
    {
        spiWork.entry[spiWork.entryIndex].arg[i] = va_arg(vlist, u32);
    }
    va_end(vlist);

    w = &(spiWork.entry[spiWork.entryIndex]);
    spiWork.entryIndex = (u32)((spiWork.entryIndex + 1) % SPI_MESSAGE_ARRAY_MAX);
    (void)OS_RestoreInterrupts(e);
    return OS_SendMessage(&(spiWork.message), w, OS_MESSAGE_NOBLOCK);
}

/*---------------------------------------------------------------------------*
  Name:         SPIi_CheckEntry

  Description:  SPI排他制御スレッドにSPIデバイス操作要求が１つ以上予約されて
                いるかどうかを確認する。

  Arguments:    None.

  Returns:      BOOL    -   エントリーが処理されずに溜まっている場合にTRUEを返す。
                            処理すべきエントリーが無い場合はFALSEを返す。
 *---------------------------------------------------------------------------*/
BOOL SPIi_CheckEntry(void)
{
    OSMessage msg;
    BOOL    result;

    result = OS_ReadMessage(&(spiWork.message), &msg, OS_MESSAGE_NOBLOCK);
    return result;
}

/*---------------------------------------------------------------------------*
  Name:         SpiCommonThread

  Description:  各種処理の実体を行うスレッド。

  Arguments:    arg - 使用しない。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void SpiCommonThread(void *arg)
{
#pragma unused(arg)

    OSMessage msg;
    SPIEntry *entry;

    while (TRUE)
    {
        (void)OS_ReceiveMessage(&(spiWork.message), &msg, OS_MESSAGE_BLOCK);

        entry = (SPIEntry *) msg;

        // 種別に従って各種処理を実行
        switch (entry->type)
        {
            // タッチパネル
        case SPI_DEVICE_TYPE_TP:
            TP_ExecuteProcess(entry);
            break;

#ifndef SDK_SMALL_BUILD
            // マイク
        case SPI_DEVICE_TYPE_MIC:
            MIC_ExecuteProcess(entry);
            break;
#endif

#ifndef SDK_TEG
            // パワーマネジメントID
        case SPI_DEVICE_TYPE_PM:
            PM_ExecuteProcess(entry);
            break;
#endif

            // NVRAM(フラッシュROM)
        case SPI_DEVICE_TYPE_NVRAM:
            NVRAM_ExecuteProcess(entry);
            break;
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         SpiPxiCallback

  Description:  PXI経由で受信したデータを解析する。

  Arguments:    tag -  PXI種別を示すタグ。
                data - 受信したデータ。下位26bitが有効。
                err -  PXI通信におけるエラーフラグ。
                       ARM9側にて同種別のPXIが初期化されていないことを示す。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static void SpiPxiCallback(PXIFifoTag tag, u32 data, BOOL err)
{
    // PXI通信エラーをチェック
    if (err)
    {
        return;
    }

    switch (tag)
    {
        // タッチパネル用コマンドを解析
    case PXI_FIFO_TAG_TOUCHPANEL:
        TP_AnalyzeCommand(data);
        break;

#ifndef SDK_SMALL_BUILD
        // マイク用コマンドを解析
    case PXI_FIFO_TAG_MIC:
        MIC_AnalyzeCommand(data);
        break;
#endif

#ifndef SDK_TEG
        // パワーマネジメントIC用コマンドを解析
    case PXI_FIFO_TAG_PM:
        PM_AnalyzeCommand(data);
        break;
#endif

        // NVRAM用コマンドを解析
    case PXI_FIFO_TAG_NVRAM:
        NVRAM_AnalyzeCommand(data);
        break;
    }
}


/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
