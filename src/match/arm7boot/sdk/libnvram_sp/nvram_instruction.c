/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraries - spi
  File:     nvram_instruction.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: nvram_instruction.c,v $
  Revision 1.6  2006/01/18 02:11:30  kitase_hirotake
  do-indent

  Revision 1.5  2005/02/28 05:26:27  yosizaki
  do-indent.

  Revision 1.4  2004/10/07 06:49:34  terui
  NVRAMについて別メーカー製の場合のコマンド追加に伴う修正。

  Revision 1.3  2004/09/16 07:18:37  terui
  強制的にARMでコンパイルする指定を削除。

  Revision 1.2  2004/09/06 13:09:42  terui
  Delete #include "spi.h"

  Revision 1.1  2004/05/25 01:07:10  terui
  NVRAMライブラリをSPIライブラリから分離

  Revision 1.5  2004/05/12 10:53:33  terui
  コンパイルスイッチによりメインメモリへのアクセスをMI関数にて行う仕様を追加
  コンパイルスイッチにてReadHigherSpeedインストラクションを切り離す仕様を追加

  Revision 1.4  2004/04/29 10:19:12  terui
  ライト時のサイズ指定が反映されないバグを修正

  Revision 1.3  2004/04/14 06:27:50  terui
  SPIライブラリのソース整理に伴う更新

  Revision 1.2  2004/04/09 03:00:59  terui
  spi.hを明示的にインクルード

  Revision 1.1  2004/04/05 04:48:03  terui
  Initial upload

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    <nitro_sp.h>
#include    "spi_sp.h"
#include    "nvram_sp.h"


/*---------------------------------------------------------------------------*
  Name:         NVRAM_WriteEnable

  Description:  「書き込み許可」命令をNVRAMに送る。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NVRAM_WriteEnable(void)
{
    SPI_Wait();
    NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
    SPI_SendWait(NVRAM_INSTRUCTION_WREN);
}

/*---------------------------------------------------------------------------*
  Name:         NVRAM_WriteDisable

  Description:  「書き込み禁止」命令をNVRAMに送る。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NVRAM_WriteDisable(void)
{
    SPI_Wait();
    NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
    SPI_SendWait(NVRAM_INSTRUCTION_WRDI);
}

/*---------------------------------------------------------------------------*
  Name:         NVRAM_ReadStatusRegister

  Description:  「ステータスレジスタ読み出し」命令をNVRAMに送る。

  Arguments:    buf - 読み出したステータスレジスタの値を格納する変数へのポインタ

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NVRAM_ReadStatusRegister(u8 *buf)
{
    SPI_Wait();
    NVRAM_SPIChangeMode(SPI_TRANSMODE_CONTINUOUS);
    SPI_SendWait(NVRAM_INSTRUCTION_RDSR);
    NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
    SPI_Dummy();

#ifdef  SDK_SPI_LOW_SPEED_LOW_CODE_SIZE
    SPI_Wait();
    MI_WriteByte((void *)buf, (u8)SPI_Receive());
#else
    {
        u16     r;
        u16     temp;

        if ((u32)buf % 2)
        {
            temp = *((u16 *)(buf - 1)); // Access to main memory
            SPI_Wait();
            r = SPI_Receive();
            temp = (u16)((temp & 0x00ff) | ((u16)r << 8));
            *((u16 *)(buf - 1)) = temp; // Access to main memory
        }
        else
        {
            temp = *((u16 *)buf);      // Access to main memory
            SPI_Wait();
            r = SPI_Receive();
            temp = (u16)((temp & 0xff00) | (u16)r);
            *((u16 *)buf) = temp;      // Access to main memory
        }
    }
#endif
}

/*---------------------------------------------------------------------------*
  Name:         NVRAM_ReadDataBytes

  Description:  「読み出し」命令をNVRAMに送る。

  Arguments:    address - NVRAM上の読み出し開始アドレス。24bitのみ有効。
                size    - 連続して読み出すバイト数。'1'以上。
                buf     - 読み出した値を格納する配列。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NVRAM_ReadDataBytes(u32 address, u32 size, u8 *buf)
{
    u16     adr[3];
    s32     i;

    if (size < 1)
    {
        return;
    }

    adr[0] = (u16)((address & 0x00ff0000) >> 16);
    adr[1] = (u16)((address & 0x0000ff00) >> 8);
    adr[2] = (u16)(address & 0x000000ff);

    // 命令部4バイト送信
    SPI_Wait();
    NVRAM_SPIChangeMode(SPI_TRANSMODE_CONTINUOUS);
    SPI_Send(NVRAM_INSTRUCTION_READ);
    for (i = 0; i < 3; i++)
    {
        SPI_Wait();
        SPI_Send(adr[i]);
    }

#ifdef  SDK_SPI_LOW_SPEED_LOW_CODE_SIZE
    // データ部受信
    SPI_Wait();
    for (i = 0; i < (size - 1); i++)
    {
        SPI_Dummy();
        SPI_Wait();
        MI_WriteByte((void *)(buf + i), (u8)SPI_Receive());
    }
    // 最後の1バイト
    NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
    SPI_DummyWait();
    MI_WriteByte((void *)(buf + i), (u8)SPI_Receive());
#else
    {
        s32     j;
        u16     r;
        u16     temp;

        // データ部受信
        if (size == 1)
        {
            // 読み出しサイズが1バイトの場合、特殊処理
            SPI_Wait();
            NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
            SPI_Dummy();
            if ((u32)buf % 2)
            {
                temp = *((u16 *)(buf - 1));     // Access to main memory
                SPI_Wait();
                r = SPI_Receive();
                temp = (u16)((temp & 0x00ff) | (r << 8));
                *((u16 *)(buf - 1)) = temp;     // Access to main memory
            }
            else
            {
                temp = *((u16 *)buf);  // Access to main memory
                SPI_Wait();
                r = SPI_Receive();
                temp = (u16)((temp & 0xff00) | r);
                *((u16 *)buf) = temp;  // Access to main memory
            }
        }
        else
        {
            // 読み出しサイズが複数バイト
            SPI_Wait();
            SPI_Dummy();
            if ((u32)buf % 2)
            {
                // 最初の1バイトを奇数アドレスに格納する場合
                temp = *((u16 *)(buf - 1));     // Access to main memory
                SPI_Wait();
                r = SPI_Receive();
                SPI_Dummy();
                temp = (u16)((temp & 0x00ff) | (r << 8));
                *((u16 *)(buf - 1)) = temp;     // Access to main memory
                i = 1;
            }
            else
            {
                i = 0;
            }
            // NVRAMから2バイト読み出しの都度メインメモリに書き出し
            for (j = 0; i < (size - 1); i++, j++)
            {
                if (j % 2)
                {
                    SPI_Wait();
                    temp |= (u16)((u16)SPI_Receive() << 8);
                    SPI_Dummy();
                    *((u16 *)(buf + i - 1)) = temp;     // Access to main memory
                }
                else
                {
                    SPI_Wait();
                    temp = (u16)SPI_Receive();
                    SPI_Dummy();
                }
            }
            // 最後の1バイト
            if (j % 2)
            {
                // ループ内で半分終わっているので、残り半分
                SPI_Wait();
                temp |= (u16)((u16)SPI_Receive() << 8);
                NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
                SPI_Dummy();
                *((u16 *)(buf + i - 1)) = temp; // Access to main memory
            }
            else
            {
                // 最後の1バイトを偶数アドレスに格納する場合
                temp = *((u16 *)(buf + i));     // Access to main memory
                SPI_Wait();
                r = SPI_Receive();
                NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
                SPI_Dummy();
                temp = (u16)((temp & 0xff00) | r);
                *((u16 *)(buf + i)) = temp;     // Access to main memory
            }
            SPI_Wait();
        }
    }
#endif
}

#ifdef  SDK_NVRAM_USE_READ_HIGHER_SPEED
/*---------------------------------------------------------------------------*
  Name:         NVRAM_ReadDataBytesAtHigherSpeed

  Description:  「高速読み出し」命令をNVRAMに送る。
                25MHzのクロックでの読み出しにまで耐えられる高速読み出し命令だが、
                SPIが最高で4MHzまでしか対応していないので、実質無意味。
                ちなみにNVRAMは普通の「読み出し」命令でも20MHzまで対応している。

  Arguments:    address - NVRAM上の読み出し開始アドレス。24bitのみ有効。
                size -    連続して読み出すバイト数。'1'以上。
                pData -   読み出した値を格納する配列。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NVRAM_ReadDataBytesAtHigherSpeed(u32 address, u32 size, u8 *buf)
{
    u16     adr[3];
    s32     i;

    if (size < 1)
    {
        return;
    }

    adr[0] = (u16)((address & 0x00ff0000) >> 16);
    adr[1] = (u16)((address & 0x0000ff00) >> 8);
    adr[2] = (u16)(address & 0x000000ff);

    // 命令部4バイト + ダミー1バイト送信
    SPI_Wait();
    NVRAM_SPIChangeMode(SPI_TRANSMODE_CONTINUOUS);
    SPI_Send(NVRAM_INSTRUCTION_FAST_READ);
    for (i = 0; i < 3; i++)
    {
        SPI_Wait();
        SPI_Send(adr[i]);
    }
    SPI_Wait();
    SPI_Dummy();

#ifdef  SDK_SPI_LOW_SPEED_LOW_CODE_SIZE
    // データ部受信
    SPI_Wait();
    for (i = 0; i < (size - 1); i++)
    {
        SPI_Dummy();
        SPI_Wait();
        MI_WriteByte((void *)(buf + i), (u8)SPI_Receive());
    }
    // 最後の1バイト
    NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
    SPI_DummyWait();
    MI_WriteByte((void *)(buf + i), (u8)SPI_Receive());
#else
    {
        s32     j;
        u16     r;
        u16     temp;

        // データ部受信
        if (size == 1)
        {
            // 読み出しサイズが1バイトの場合、特殊処理
            SPI_Wait();
            NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
            SPI_Dummy();
            if ((u32)buf % 2)
            {
                temp = *((u16 *)(buf - 1));     // Access to main memory
                SPI_Wait();
                r = SPI_Receive();
                temp = (u16)((temp & 0x00ff) | (r << 8));
                *((u16 *)(buf - 1)) = temp;     // Access to main memory
            }
            else
            {
                temp = *((u16 *)buf);  // Access to main memory
                SPI_Wait();
                r = SPI_Receive();
                temp = (u16)((temp & 0xff00) | r);
                *((u16 *)buf) = temp;  // Access to main memory
            }
        }
        else
        {
            SPI_Wait();
            SPI_Dummy();
            // 読み出しサイズが複数バイト
            if ((u32)buf % 2)
            {
                // 最初の1バイトを奇数アドレスに格納する場合
                temp = *((u16 *)(buf - 1));     // Access to main memory
                SPI_Wait();
                r = SPI_Receive();
                SPI_Dummy();
                temp = (u16)((temp & 0x00ff) | (r << 8));
                *((u16 *)(buf - 1)) = temp;     // Access to main memory
                i = 1;
            }
            else
            {
                i = 0;
            }
            // NVRAMから2バイト読み出しの都度メインメモリに書き出し
            for (j = 0; i < (size - 1); i++, j++)
            {
                if (j % 2)
                {
                    SPI_Wait();
                    temp |= (u16)((u16)SPI_Receive() << 8);
                    SPI_Dummy();
                    *((u16 *)(buf + i - 1)) = temp;     // Access to main memory
                }
                else
                {
                    SPI_Wait();
                    temp = (u16)SPI_Receive();
                    SPI_Dummy();
                }
            }
            // 最後の1バイト
            if (j % 2)
            {
                // ループ内で半分終わっているので、残り半分
                SPI_Wait();
                temp |= (u16)((u16)SPI_Receive() << 8);
                NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
                SPI_Dummy();
                *((u16 *)(buf + i - 1)) = temp; // Access to main memory
            }
            else
            {
                // 最後の1バイトを偶数アドレスに格納する場合
                temp = *((u16 *)(buf + i));     // Access to main memory
                SPI_Wait();
                r = SPI_Receive();
                NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
                SPI_Dummy();
                temp = (u16)((temp & 0xff00) | r);
                *((u16 *)(buf + i)) = temp;     // Access to main memory
            }
            SPI_Wait();
        }
    }
#endif
}
#endif

/*---------------------------------------------------------------------------*
  Name:         NVRAM_PageWrite

  Description:  「ページ書き込み」命令をNVRAMに送る。
                NVRAMの内部では、「ページ消去」と「ページ書き込み(条件付)」が
                連続して行われる。

  Arguments:    address - NVRAM上の書き込み開始アドレス。24bitのみ有効。
                size -    連続して書き込むバイト数。'1'以上。
                          address + size がページ境界(256バイト)を越えると越えた
                          分のデータは無視される。
                buf -     書き込む値が格納されている配列。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NVRAM_PageWrite(u32 address, u16 size, const u8 *buf)
{
    u16     adr[3];
    s32     i;

    if (size < 1)
    {
        return;
    }

    // 連続書き込みがページ境界を越える場合はページの端でクランプ
    if (((address + size - 1) / SPI_NVRAM_PAGE_SIZE) > (address / SPI_NVRAM_PAGE_SIZE))
    {
        size = (u16)(SPI_NVRAM_PAGE_SIZE - (address % SPI_NVRAM_PAGE_SIZE));
    }

    adr[0] = (u16)((address & 0x00ff0000) >> 16);
    adr[1] = (u16)((address & 0x0000ff00) >> 8);
    adr[2] = (u16)(address & 0x000000ff);

    // 命令部4バイト送信
    SPI_Wait();
    NVRAM_SPIChangeMode(SPI_TRANSMODE_CONTINUOUS);
    SPI_Send(NVRAM_INSTRUCTION_PW);
    for (i = 0; i < 3; i++)
    {
        SPI_Wait();
        SPI_Send(adr[i]);
    }

#ifdef  SDK_SPI_LOW_SPEED_LOW_CODE_SIZE
    // データ部送信
    for (i = 0; i < (size - 1); i++)
    {
        SPI_Wait();
        SPI_Send((u16)MI_ReadByte((void *)(buf + i)));
    }
    // 最後の1バイト
    SPI_Wait();
    NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
    SPI_SendWait((u16)MI_ReadByte((void *)(buf + i)));
#else
    {
        u16     temp;

        // データ部送信
        if ((u32)buf % 2)
        {
            // 最初の1バイトを奇数アドレスから取得する場合
            temp = *((u16 *)(buf - 1)); // Access to main memory
        }
        // メインメモリから2バイトづつ読み出し、2回に分けてNVRAMに書き込み
        for (i = 0; i < (size - 1); i++)
        {
            if (((u32)buf + i) % 2)
            {
                SPI_Wait();
                SPI_Send((u16)((temp & 0xff00) >> 8));
            }
            else
            {
                temp = *((u16 *)(buf + i));     // Access to main memory
                SPI_Wait();
                SPI_Send((u16)(temp & 0x00ff));
            }
        }
        // 最後の1バイト
        if (((u32)buf + i) % 2)
        {
            // ループ内で半分終わっているので、残り半分
            SPI_Wait();
            NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
            SPI_Send((u16)((temp & 0xff00) >> 8));
        }
        else
        {
            // 最後の1バイトを偶数アドレスから取得する場合
            temp = *((u16 *)(buf + i)); // Access to main memory
            SPI_Wait();
            NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
            SPI_Send((u16)(temp & 0x00ff));
        }
        SPI_Wait();
    }
#endif
}

/*---------------------------------------------------------------------------*
  Name:         NVRAM_PageProgram

  Description:  「ページ書き込み(条件付)」命令をNVRAMに送る。
                普通の「ページ書き込み」より圧倒的に早く書き込めるが、ビットを
                下げる操作しかできない。'0'のビットに'1'を書き込んでも'0'のまま。

  Arguments:    address - NVRAM上の書き込み開始アドレス。24bitのみ有効。
                size -    連続して書き込むバイト数。'2'以上。偶数という前提。
                          address + size がページ境界(256バイト)を越えると越えた
                          分のデータは無視される。
                pData -   書き込む値が格納されている配列。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NVRAM_PageProgram(u32 address, u16 size, const u8 *buf)
{
    u16     adr[3];
    s32     i;

    if (size < 1)
    {
        return;
    }

    // 連続書き込みがページ境界を越える場合はページの端でクランプ
    if (((address + size - 1) / SPI_NVRAM_PAGE_SIZE) > (address / SPI_NVRAM_PAGE_SIZE))
    {
        size = (u16)(SPI_NVRAM_PAGE_SIZE - (address % SPI_NVRAM_PAGE_SIZE));
    }

    adr[0] = (u16)((address & 0x00ff0000) >> 16);
    adr[1] = (u16)((address & 0x0000ff00) >> 8);
    adr[2] = (u16)(address & 0x000000ff);

    // 命令部4バイト送信
    SPI_Wait();
    NVRAM_SPIChangeMode(SPI_TRANSMODE_CONTINUOUS);
    SPI_Send(NVRAM_INSTRUCTION_PP);
    for (i = 0; i < 3; i++)
    {
        SPI_Wait();
        SPI_Send(adr[i]);
    }

#ifdef  SDK_SPI_LOW_SPEED_LOW_CODE_SIZE
    // データ部送信
    for (i = 0; i < (size - 1); i++)
    {
        SPI_Wait();
        SPI_Send((u16)MI_ReadByte((void *)(buf + i)));
    }
    // 最後の1バイト
    SPI_Wait();
    NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
    SPI_SendWait((u16)MI_ReadByte((void *)(buf + i)));
#else
    {
        u16     temp;

        // データ部送信
        if ((u32)buf % 2)
        {
            // 最初の1バイトを奇数アドレスから取得する場合
            temp = *((u16 *)(buf - 1)); // Access to main memory
        }
        // メインメモリから2バイトづつ読み出し、2回に分けてNVRAMに書き込み
        for (i = 0; i < (size - 1); i++)
        {
            if (((u32)buf + i) % 2)
            {
                SPI_Wait();
                SPI_Send((u16)((temp & 0xff00) >> 8));
            }
            else
            {
                temp = *((u16 *)(buf + i));     // Access to main memory
                SPI_Wait();
                SPI_Send((u16)(temp & 0x00ff));
            }
        }
        // 最後の1バイト
        if (((u32)buf + i) % 2)
        {
            // ループ内で半分終わっているので、残り半分
            SPI_Wait();
            NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
            SPI_Send((u16)((temp & 0xff00) >> 8));
        }
        else
        {
            // 最後の1バイトを偶数アドレスから取得する場合
            temp = *((u16 *)(buf + i)); // Access to main memory
            SPI_Wait();
            NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
            SPI_Send((u16)(temp & 0x00ff));
        }
        SPI_Wait();
    }
#endif
}

/*---------------------------------------------------------------------------*
  Name:         NVRAM_PageErase

  Description:  「ページ消去」命令をNVRAMに送る。
                消去されたページはビットが全て'1'になる。

  Arguments:    address - NVRAM上の消去するページのアドレス。24bitのみ有効。
                          このアドレスが含まれるページの256byteが全て消去される。
                          NVRAM内部ではアドレスの下位8bitがクリアされたアドレスが
                          消去対象アドレスとなる、と思われる。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NVRAM_PageErase(u32 address)
{
    u16     adr[3];

    adr[0] = (u16)((address & 0x00ff0000) >> 16);
    adr[1] = (u16)((address & 0x0000ff00) >> 8);
    adr[2] = (u16)(address & 0x000000ff);

    SPI_Wait();
    NVRAM_SPIChangeMode(SPI_TRANSMODE_CONTINUOUS);
    SPI_SendWait(NVRAM_INSTRUCTION_PE);
    SPI_SendWait(adr[0]);
    SPI_SendWait(adr[1]);
    NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
    SPI_SendWait(adr[2]);
}

/*---------------------------------------------------------------------------*
  Name:         NVRAM_SectorErase

  Description:  「セクタ消去」命令をNVRAMに送る。
                消去されたセクタはビットが全て'1'になる。

  Arguments:    address - NVRAM上の消去するセクタのアドレス。24bitのみ有効。
                          このアドレスが含まれるセクタの64Kbyteが全て消去される。
                          NVRAM内部ではアドレスの下位16bitがクリアされたアドレスが
                          消去対象アドレスとなる、と思われる。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NVRAM_SectorErase(u32 address)
{
    u16     adr[3];

    adr[0] = (u16)((address & 0x00ff0000) >> 16);
    adr[1] = (u16)((address & 0x0000ff00) >> 8);
    adr[2] = (u16)(address & 0x000000ff);

    SPI_Wait();
    NVRAM_SPIChangeMode(SPI_TRANSMODE_CONTINUOUS);
    SPI_SendWait(NVRAM_INSTRUCTION_SE);
    SPI_SendWait(adr[0]);
    SPI_SendWait(adr[1]);
    NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
    SPI_SendWait(adr[2]);
}

/*---------------------------------------------------------------------------*
  Name:         SPI_NvramPowerDown

  Description:  「省電力」命令をNVRAMに送る。
                「省電力から復帰」命令以外を受け付けなくなる。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NVRAM_DeepPowerDown(void)
{
    SPI_Wait();
    NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
    SPI_SendWait(NVRAM_INSTRUCTION_DP);
}

/*---------------------------------------------------------------------------*
  Name:         NVRAM_ReleaseFromDeepPowerDown

  Description:  「省電力から復帰」命令をNVRAMに送る。
                省電力モードになっていない時は無視される。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NVRAM_ReleaseFromDeepPowerDown(void)
{
    SPI_Wait();
    NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
    SPI_SendWait(NVRAM_INSTRUCTION_RDP);
}

#ifdef  SDK_NVRAM_ANOTHER_MAKER
/*---------------------------------------------------------------------------*
  Name:         NVRAM_ChipErase

  Description:  「チップ消去」命令をNVRAMに送る。
                チップ内の全セクタはビットが全て'1'になる。
                デバイスがM45PE40の場合、不明なinstructionとして無視される。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NVRAM_ChipErase(void)
{
    SPI_Wait();
    NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
    SPI_SendWait(NVRAM_INSTRUCTION_CE);
}

/*---------------------------------------------------------------------------*
  Name:         NVRAM_ReadSiliconId

  Description:  「シリコンID読み出し」命令をNVRAMに送る。

  Arguments:    buf - 読み出したシリコンIDの値を格納する変数へのポインタ。
                      シリコンIDは「製造者コード」「デバイスコード」の2バイトで
                      構成されるため、2バイトのバッファが必要。
                      デバイスがM45PE40の場合0x00-0x00が格納される。

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NVRAM_ReadSiliconId(u8 *buf)
{
    SPI_Wait();
    NVRAM_SPIChangeMode(SPI_TRANSMODE_CONTINUOUS);
    SPI_SendWait(NVRAM_INSTRUCTION_RSI);
    SPI_Dummy();

#ifdef  SDK_SPI_LOW_SPEED_LOW_CODE_SIZE
    SPI_Wait();
    MI_WriteByte(buf, (u8)SPI_Receive());
    NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
    SPI_Dummy();
    SPI_Wait();
    MI_WriteByte((u8 *)(buf + 1), (u8)SPI_Receive());
#else
    {
        u16     r;
        u16     temp;
        s32     i;

        for (i = 0; i < 2; i++)
        {
            if ((u32)buf % 2)
            {
                temp = *((u16 *)(buf - 1));
                SPI_Wait();
                r = SPI_Receive();
                temp = (u16)((temp & 0x00ff) | ((u16)r << 8));
                *((u16 *)(buf - 1)) = temp;
            }
            else
            {
                temp = *((u16 *)buf);
                SPI_Wait();
                r = SPI_Receive();
                temp = (u16)((temp & 0xff00) | (u16)r);
                *((u16 *)(buf - 1)) = temp;
            }

            buf = (u8 *)(buf + 1);
            NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
            SPI_Dummy();
        }
    }
#endif
}

/*---------------------------------------------------------------------------*
  Name:         NVRAM_SoftwareReset

  Description:  「ソフトウェアリセット」命令をNVRAMに送る。
                デバイスがM45PE40の場合、不明なinstructionとして無視される。

  Arguments:    None.

  Returns:      None.
 *---------------------------------------------------------------------------*/
void NVRAM_SoftwareReset(void)
{
    SPI_Wait();
    NVRAM_SPIChangeMode(SPI_TRANSMODE_1BYTE);
    SPI_SendWait(NVRAM_INSTRUCTION_SR);
}

#endif

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
