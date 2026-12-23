/* nioufw: NitroSDK 3.2 nvram_sp.c; the 2.0 library bounds the ARM9 buffer check at 0x02400000 (NVRAM_BUF_LIMIT). */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraries - spi
  File:     nvram_sp.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: nvram_sp.c,v $
  Revision 1.10  2006/01/18 02:11:30  kitase_hirotake
  do-indent

  Revision 1.9  2005/08/31 11:55:15  terui
  出力先バッファがメインメモリ上にあることを確認するための上限アドレスを 0x02400000 から 0x02800000 に修正

  Revision 1.8  2005/02/28 05:26:27  yosizaki
  do-indent.

  Revision 1.7  2004/10/07 08:00:20  terui
  全消去コマンドの前に書き込み許可フラグを確認するよう修正。

  Revision 1.6  2004/10/07 06:49:34  terui
  NVRAMについて別メーカー製の場合のコマンド追加に伴う修正。

  Revision 1.5  2004/09/16 04:56:30  terui
  NVRAMの書き込み・読み出し前のチェックを追加。

  Revision 1.4  2004/09/06 13:16:45  terui
  SPI処理予約方式の実装に伴う修正。

  Revision 1.3  2004/09/04 09:25:45  yosiokat
  SDK_SMALL_BUILD定義時にいくつかのコードを削るよう変更。

  Revision 1.2  2004/06/03 11:12:42  terui
  SPIデバイス毎にスレッド優先度を調整する改造。

  Revision 1.1  2004/05/25 01:07:10  terui
  NVRAMライブラリをSPIライブラリから分離

  Revision 1.3  2004/05/12 10:52:41  terui
  コンパイルスイッチによりメインメモリへのアクセスをMI関数にて行う仕様を追加
  コンパイルスイッチにてReadHigherSpeedインストラクションを切り離す仕様を追加

  Revision 1.2  2004/04/29 10:19:49  terui
  排他制御を共通関数で行うよう変更

  Revision 1.1  2004/04/14 06:27:50  terui
  SPIライブラリのソース整理に伴う更新

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    "spi_sp.h"
#include    "nvram_sp.h"

/* nioufw: the 2.0 library accepts buffers in the first 4 MB of main memory only */
#define NVRAM_BUF_LIMIT     (HW_MAIN_MEM + HW_MAIN_MEM_SIZE)


/*---------------------------------------------------------------------------*
    内部変数定義
 *---------------------------------------------------------------------------*/
static NVRAMWork nvramw;


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static BOOL NvramCheckReadyToRead(void);
static BOOL NvramCheckReadyToWrite(void);


/*---------------------------------------------------------------------------*
  Name:         NVRAM_Init

  Description:  NVRAMに関する内部管理変数を初期化する。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NVRAM_Init(void)
{
    s32     i;

    // PXIコマンド退避用の配列をクリア
    for (i = 0; i < SPI_PXI_CONTINUOUS_PACKET_MAX; i++)
    {
        nvramw.command[i] = 0x0000;
    }
}

/*---------------------------------------------------------------------------*
  Name:         NVRAM_AnalyzeCommand

  Description:  NVRAM(フラッシュROM)関連PXIコマンドを解析し、処理の準備をする。
                ここではスレッドに処理要求を予約し、実際のSPI操作はスレッド内
                で行われる。

  Arguments:    data  - PXI経由で受け取ったARM9からの要求コマンド。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NVRAM_AnalyzeCommand(u32 data)
{
    // PXI経由で受け取ったデータを解析
    if (data & SPI_PXI_START_BIT)
    {
        s32     i;

        // 連続パケット開始なら、コマンド退避用配列をクリア
        for (i = 0; i < SPI_PXI_CONTINUOUS_PACKET_MAX; i++)
        {
            nvramw.command[i] = 0x0000;
        }
    }
    // 受信したデータをコマンド配列に退避
    nvramw.command[(data & SPI_PXI_INDEX_MASK) >> SPI_PXI_INDEX_SHIFT] = (u16)((data &
                                                                                SPI_PXI_DATA_MASK)
                                                                               >>
                                                                               SPI_PXI_DATA_SHIFT);

    // 連続パケット終了なら、コマンドを解釈する
    if (data & SPI_PXI_END_BIT)
    {
        u16     command;
        u32     wu32;
        u32     buf;
        u32     addr;
        u32     size;

        // 受信データからコマンドを抽出
        command = (u16)((nvramw.command[0] & 0xff00) >> 8);

        // パラメータをチェック
        switch (command)
        {
        case SPI_PXI_COMMAND_NVRAM_RDSR:       // ステータスレジスタ読み出し
#ifdef  SDK_NVRAM_ANOTHER_MAKER
        case SPI_PXI_COMMAND_NVRAM_RSI:
#endif
            // "buf"パラメータをチェック
            wu32 = (((u32)(nvramw.command[0] & 0x00ff) << 24) |
                    ((u32)(nvramw.command[1]) << 8) | ((u32)(nvramw.command[2] & 0xff00) >> 8));
            if ((wu32 < HW_MAIN_MEM) || (wu32 >= NVRAM_BUF_LIMIT))
            {
                // データ出力先アドレスがメインメモリ上でない
                SPIi_ReturnResult(command, SPI_PXI_RESULT_INVALID_PARAMETER);
                return;
            }
            buf = wu32;
            break;

#ifdef  SDK_NVRAM_USE_READ_HIGHER_SPEED
        case SPI_PXI_COMMAND_NVRAM_FAST_READ:  // 高速読み出し
#endif
        case SPI_PXI_COMMAND_NVRAM_READ:       // 読み出し
            // "buf"パラメータをチェック
            wu32 = (((u32)nvramw.command[4] << 16) | ((u32)nvramw.command[5]));
            if ((wu32 < HW_MAIN_MEM) || (wu32 >= NVRAM_BUF_LIMIT))
            {
                // データ出力先アドレスがメインメモリ上でない
                SPIi_ReturnResult(command, SPI_PXI_RESULT_INVALID_PARAMETER);
                return;
            }
            buf = wu32;
            // "address"パラメータを退避
            addr = (((u32)(nvramw.command[0] & 0x00ff) << 16) | ((u32)nvramw.command[1]));
            // "size"パラメータをチェック
            size = (((u32)nvramw.command[2] << 16) | ((u32)nvramw.command[3]));
            break;

        case SPI_PXI_COMMAND_NVRAM_PW: // ページ書き込み
#ifndef SDK_SMALL_BUILD
        case SPI_PXI_COMMAND_NVRAM_PP: // ページ書き込み(条件付)
#endif
            // "buf"パラメータをチェック
            wu32 = (((u32)nvramw.command[3] << 16) | ((u32)nvramw.command[4]));
            if ((wu32 < HW_MAIN_MEM) || (wu32 >= NVRAM_BUF_LIMIT))
            {
                // データ出力先アドレスがメインメモリ上でない
                SPIi_ReturnResult(command, SPI_PXI_RESULT_INVALID_PARAMETER);
                return;
            }
            buf = wu32;
            // "address"パラメータを退避
            addr = (((u32)(nvramw.command[0] & 0x00ff) << 16) | ((u32)nvramw.command[1]));
            // "size"パラメータを退避
            size = (u32)nvramw.command[2];
            break;

        case SPI_PXI_COMMAND_NVRAM_PE: // ページ消去
#ifndef SDK_SMALL_BUILD
        case SPI_PXI_COMMAND_NVRAM_SE: // セクタ消去
#endif
            // "address"パラメータを退避
            addr = (((u32)(nvramw.command[0] & 0x00ff) << 16) | ((u32)nvramw.command[1]));
            break;
        }

        // NVRAM操作をスレッドに予約
        if (!SPIi_SetEntry(SPI_DEVICE_TYPE_NVRAM, (u32)command, 3, addr, size, buf))
        {                              // スレッドへの処理予約に失敗
            SPIi_ReturnResult(command, SPI_PXI_RESULT_EXCLUSIVE);
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         NVRAM_ExecuteProcess

  Description:  NVRAMに関する実際のSPI操作処理を行う。
                この関数はSPIを一元管理するスレッドから呼び出される。

  Arguments:    entry   -   エントリー構造体へのポインタ。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NVRAM_ExecuteProcess(SPIEntry * entry)
{
    // 排他制御
    {
        OSIntrMode e;

        e = OS_DisableInterrupts();
        if (!SPIi_CheckException(SPI_DEVICE_TYPE_NVRAM))
        {
            (void)OS_RestoreInterrupts(e);
            // 外部スレッドからのSPI排他中
            SPIi_ReturnResult((u16)(entry->process), SPI_PXI_RESULT_EXCLUSIVE);
            return;
        }
        SPIi_GetException(SPI_DEVICE_TYPE_NVRAM);
        (void)OS_RestoreInterrupts(e);
    }

    // 内部状態管理変数に従ってNVRAM操作を実行
    switch (entry->process)
    {

        // 書き込み許可
    case SPI_PXI_COMMAND_NVRAM_WREN:
        NVRAM_WriteEnable();
        break;

        // 書き込み禁止
    case SPI_PXI_COMMAND_NVRAM_WRDI:
        NVRAM_WriteDisable();
        break;

        // ステータスレジスタ読み出し
    case SPI_PXI_COMMAND_NVRAM_RDSR:
        NVRAM_ReadStatusRegister((u8 *)(entry->arg[2]));
        break;

        // 読み出し
    case SPI_PXI_COMMAND_NVRAM_READ:
        if (!NvramCheckReadyToRead())
        {
            SPIi_ReturnResult((u16)(entry->process), SPI_PXI_RESULT_ILLEGAL_STATUS);
            SPIi_ReleaseException(SPI_DEVICE_TYPE_NVRAM);
            return;
        }
        NVRAM_ReadDataBytes(entry->arg[0], entry->arg[1], (u8 *)(entry->arg[2]));
        break;

#ifdef  SDK_NVRAM_USE_READ_HIGHER_SPEED
        // 高速読み出し
    case SPI_PXI_COMMAND_NVRAM_FAST_READ:
        if (!NvramCheckReadyToRead())
        {
            SPIi_ReturnResult((u16)(entry->process), SPI_PXI_RESULT_ILLEGAL_STATUS);
            SPIi_ReleaseException(SPI_DEVICE_TYPE_NVRAM);
            return;
        }
        NVRAM_ReadDataBytesAtHigherSpeed(entry->arg[0], entry->arg[1], (u8 *)(entry->arg[2]));
        break;
#endif

        // ページ書き込み
    case SPI_PXI_COMMAND_NVRAM_PW:
        if (!NvramCheckReadyToWrite())
        {
            SPIi_ReturnResult((u16)(entry->process), SPI_PXI_RESULT_ILLEGAL_STATUS);
            SPIi_ReleaseException(SPI_DEVICE_TYPE_NVRAM);
            return;
        }
        NVRAM_PageWrite(entry->arg[0], (u16)(entry->arg[1]), (const u8 *)(entry->arg[2]));
        break;

#ifndef SDK_SMALL_BUILD
        // ページ書き込み(条件付)
    case SPI_PXI_COMMAND_NVRAM_PP:
        if (!NvramCheckReadyToWrite())
        {
            SPIi_ReturnResult((u16)(entry->process), SPI_PXI_RESULT_ILLEGAL_STATUS);
            SPIi_ReleaseException(SPI_DEVICE_TYPE_NVRAM);
            return;
        }
        NVRAM_PageProgram(entry->arg[0], (u16)(entry->arg[1]), (const u8 *)(entry->arg[2]));
        break;
#endif

        // ページ消去
    case SPI_PXI_COMMAND_NVRAM_PE:
        if (!NvramCheckReadyToWrite())
        {
            SPIi_ReturnResult((u16)(entry->process), SPI_PXI_RESULT_ILLEGAL_STATUS);
            SPIi_ReleaseException(SPI_DEVICE_TYPE_NVRAM);
            return;
        }
        NVRAM_PageErase(entry->arg[0]);
        break;

#ifndef SDK_SMALL_BUILD
        // セクタ消去
    case SPI_PXI_COMMAND_NVRAM_SE:
        if (!NvramCheckReadyToWrite())
        {
            SPIi_ReturnResult((u16)(entry->process), SPI_PXI_RESULT_ILLEGAL_STATUS);
            SPIi_ReleaseException(SPI_DEVICE_TYPE_NVRAM);
            return;
        }
        NVRAM_SectorErase(entry->arg[0]);
        break;

        // 省電力
    case SPI_PXI_COMMAND_NVRAM_DP:
        NVRAM_DeepPowerDown();
        break;

        // 省電力から復帰
    case SPI_PXI_COMMAND_NVRAM_RDP:
        NVRAM_ReleaseFromDeepPowerDown();
        break;
#endif

#ifdef  SDK_NVRAM_ANOTHER_MAKER
        // チップ消去
    case SPI_PXI_COMMAND_NVRAM_CE:
        if (!NvramCheckReadyToWrite())
        {
            SPIi_ReturnResult((u16)(entry->process), SPI_PXI_RESULT_ILLEGAL_STATUS);
            SPIi_ReleaseException(SPI_DEVICE_TYPE_NVRAM);
            return;
        }
        NVRAM_ChipErase();
        break;

        // シリコンID読み出し
    case SPI_PXI_COMMAND_NVRAM_RSI:
        NVRAM_ReadSiliconId((u8 *)(entry->arg[2]));
        break;

        // ソフトウェアリセット
    case SPI_PXI_COMMAND_NVRAM_SR:
        NVRAM_SoftwareReset();
        break;
#endif

        // 不明なコマンド
    default:
        SPIi_ReleaseException(SPI_DEVICE_TYPE_NVRAM);
        SPIi_ReturnResult((u16)(entry->process), SPI_PXI_RESULT_INVALID_COMMAND);
        return;
    }

    // ARM9に処理の成功を通知
    SPIi_ReturnResult((u16)(entry->process), SPI_PXI_RESULT_SUCCESS);
    // 排他制御終了
    SPIi_ReleaseException(SPI_DEVICE_TYPE_NVRAM);
}

/*---------------------------------------------------------------------------*
  Name:         NvramCheckReadyToRead

  Description:  NVRAMを読み出し可能な状態かどうか確認する。

  Arguments:    None.

  Returns:      BOOL    -   読み出し可能な状態の場合にTRUEを返す。
                            FALSEの場合は読み出し禁止の状態。
 *---------------------------------------------------------------------------*/
static BOOL NvramCheckReadyToRead(void)
{
    u16     tempStatus;

    // ステータスレジスタ読み出し
    NVRAM_ReadStatusRegister((u8 *)(&tempStatus));
    // 書き込みもしくは消去操作中かを確認
    if (tempStatus & NVRAM_STATUS_REGISTER_WIP)
    {
        return FALSE;
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         NvramCheckReadyToWrite

  Description:  NVRAMを書き込み可能な状態かどうか確認する。

  Arguments:    None.

  Returns:      BOOL    -   書き込み可能な状態の場合にTRUEを返す。
                            FALSEの場合は書き込み禁止の状態。
 *---------------------------------------------------------------------------*/
static BOOL NvramCheckReadyToWrite(void)
{
    u16     tempStatus;

    // ステータスレジスタ読み出し
    NVRAM_ReadStatusRegister((u8 *)(&tempStatus));
    // 書き込みもしくは消去操作中かを確認
    if (tempStatus & NVRAM_STATUS_REGISTER_WIP)
    {
        return FALSE;
    }
    // 書き込み許可されているかを確認
    if (!(tempStatus & NVRAM_STATUS_REGISTER_WEL))
    {
        return FALSE;
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
