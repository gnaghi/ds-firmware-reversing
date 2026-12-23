/* nioufw: NitroSDK 3.2 tp_sampling.c adapted to the firmware's older TP library (SDK_VERSION_MAJOR < 3):
   TPi_DetectPos keeps two samples and takes up to 'retry' more until one lies within 'range' of both;
   TP_ExecSampling(data, range, retry) does not OR the Y result into the X one. All functions byte-exact. */
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraries - spi
  File:     tp_sampling.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: tp_sampling.c,v $
  Revision 1.17  2006/01/18 02:12:29  kitase_hirotake
  do-indent

  Revision 1.16  2005/02/28 05:26:32  yosizaki
  do-indent.

  Revision 1.15  2004/12/29 02:04:13  takano_makoto
  SetStability関数のretryパラメータを廃止

  Revision 1.13  2004/12/28 12:31:12  takano_makoto
  LCDノイズ対策を実装

  Revision 1.12  2004/12/15 12:02:51  takano_makoto
  コードの省サイズ化

  Revision 1.11  2004/12/15 09:12:19  takano_makoto
  rangeの自動調整を追加。tp_sp.hのSDK_TP_AUTO_ADJUST_RANGEによって有効になる。

  Revision 1.10  2004/12/15 06:16:08  takano_makoto
  HBlankの立上がり、立下りに取得した座標を破棄するよう修正

  Revision 1.9  2004/09/28 13:07:42  takano_makoto
  on->offに切り替わる点でも、すべてinvalideで返すのではなくOFFのチェックを行なうように変更

  Revision 1.8  2004/09/28 00:50:31  takano_makoto
  取得値の下位2bitしかマスクしていなかったバグを修正

  Revision 1.7  2004/09/27 04:47:01  takano_makoto
  valid値での座標跳び対策

  Revision 1.6  2004/09/16 07:18:37  terui
  強制的にARMでコンパイルする指定を削除。

  Revision 1.5  2004/08/27 05:38:48  terui
  サンプリング後の接触確認判定の前に、誤認識対策のウェイトを追加。

  Revision 1.4  2004/07/09 05:39:42  takano_makoto
  TPの座標値の下位３ビットをマスクし、上位9ビットのみ有効とする

  Revision 1.3  2004/06/11 11:19:07  terui
  close SDK_BB support

  Revision 1.2  2004/06/11 10:53:47  terui
  接触判定検出用GPIOポートをリードモードに設定する処理を追加。

  Revision 1.1  2004/05/25 01:05:48  terui
  TPライブラリをSPIライブラリから分離

  Revision 1.10  2004/05/21 09:55:00  takano_makoto
  コンデンサ付きTEG基盤用にウェイト時間を延ばす

  Revision 1.9  2004/05/20 09:59:59  takano_makoto
  off ノイズ対策追加

  Revision 1.8  2004/05/20 09:12:21  takano_makoto
  コンデンサ付タッチパネルでの誤動作に対処するためTPi_DetectTouch()内の
  SPI_DummyWait()の回数を１回追加

  Revision 1.7  2004/05/20 01:31:33  takano_makoto
  revise for off noise.

  Revision 1.6  2004/04/29 10:22:20  terui
  インライン関数をSPI関連デバイス群で統一
  通信データ内容の有効ビット指定がハードコーディングだった部分を変更

  Revision 1.5  2004/04/21 12:11:41  takano_makoto
  Modify chattering algorism.

  Revision 1.4  2004/04/15 11:40:51  takano_makoto
  divide TP_ExecSampling()

  Revision 1.3  2004/04/14 06:27:50  terui
  SPIライブラリのソース整理に伴う更新

  Revision 1.2  2004/04/09 03:00:54  terui
  spi.hを明示的にインクルード

  Revision 1.1  2004/04/05 04:48:03  terui
  Initial upload

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include    <nitro_sp.h>
#include    "spi_sp.h"
#include    "tp_sp.h"


/*---------------------------------------------------------------------------*
    定数定義
 *---------------------------------------------------------------------------*/
typedef enum
{
    TP_DETECT_AXIS_X,
    TP_DETECT_AXIS_Y
}
TPDetectAxis;

enum
{
    TOUCH_OFF = 0,
    TOUCH_ON = 1,
    TOUCH_MAY_OFFNOISE = 2
};


/*---------------------------------------------------------------------------*
    内部関数定義
 *---------------------------------------------------------------------------*/
static u32 TPi_DetectTouch(void);

static SPITpValidity TPi_DetectPos(u16 *data, s32 range, s32 retry, TPDetectAxis axis);

/*---------------------------------------------------------------------------*
    内部変数定義
 *---------------------------------------------------------------------------*/
static u16 last_touch_flg = 0;         // offノイズ対策

/*---------------------------------------------------------------------------*
    詳細関数群
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
  Name:         TPi_DetectTouch

  Description:  タッチパネルに接触しているかを判定する。

  Arguments:    None.

  Returns:      0以外 - 接触していると判定
                0     - 接触していないと判定
 *---------------------------------------------------------------------------*/
static u32 TPi_DetectTouch(void)
{
    // 汎用端子を汎用入出力モードに設定(接触判定の結果が"R6"ポートに返される為)
    EXIi_SelectRcnt(EXI_GPIOIF_GPIO);
#ifdef  SDK_TEG
    // R6ポートをREAD MODEに設定
    EXIi_SetBitRcnt0H(REG_EXI_RCNT0_H_DIR_R6_MASK, 0x0000);
#endif

    // 接触判定命令を発行
    SPI_Wait();
    TP_SPIChangeMode(SPI_TRANSMODE_CONTINUOUS);
    SPI_SendWait(TP_COMMAND_DETECT_TOUCH);
    SPI_DummyWait();
#ifdef  SDK_TEG
    SPI_DummyWait();                   // <- TP回路にコンデンサのあるTEG用にウェイトを多めにとる
#endif // SDK_TEG
    TP_SPIChangeMode(SPI_TRANSMODE_1BYTE);
    SPI_DummyWait();

    // 前回取得結果がoffの場合は値をそのまま返す
    if (!last_touch_flg)
    {
        return !(reg_EXI_RCNT0_H & REG_EXI_RCNT0_H_DATA_R6_MASK);
    }

    // on->off に変化している場合はoffノイズをチェックする
    if (!(reg_EXI_RCNT0_H & REG_EXI_RCNT0_H_DATA_R6_MASK))
    {
        return TOUCH_ON;
    }

    // offノイズ対策に再読み込み
    TP_SPIChangeMode(SPI_TRANSMODE_CONTINUOUS);
    SPI_SendWait(TP_COMMAND_DETECT_TOUCH);
    SPI_DummyWait();
#ifdef  SDK_TEG
    SPI_DummyWait();                   // <- TP回路にコンデンサのあるTEG用にウェイトを多めにとる
#endif // SDK_TEG
    TP_SPIChangeMode(SPI_TRANSMODE_1BYTE);
    SPI_DummyWait();

    if (!(reg_EXI_RCNT0_H & REG_EXI_RCNT0_H_DATA_R6_MASK))
    {
        return TOUCH_MAY_OFFNOISE;     // offノイズの可能性あり
    }
    else
    {
        return TOUCH_OFF;
    }
}

/*---------------------------------------------------------------------------*
  Name:         TPi_DetectPos

  Description:  タッチパネルの座標を検出する。

  Arguments:    data  - 取得したデータの格納先ポインタ。
                range - 連続して検知した電圧の中にこの範囲内に収まる点が３点あれば、
                        安定した電圧とみなす。
                axis  - 検出する座標軸を指定、X軸方向かY軸方向かを指定できる。

  Returns:       - 接触していないと判定
 *---------------------------------------------------------------------------*/
/* nioufw: older algorithm of the firmware's TP library (before 2004/12): two first samples, then up to
   'retry' extra samples until one lies within 'range' of both kept samples. */
static SPITpValidity TPi_DetectPos(u16 *data, s32 range, s32 retry, TPDetectAxis axis)
{
    s32     i;
    s32     temp[2];
    s32     sample;
    u16     command;
    SPITpValidity validity;

    SDK_NULL_ASSERT(data);
    SDK_ASSERT(range >= 0);

    if (axis == TP_DETECT_AXIS_X)
    {
        command = TP_COMMAND_SAMPLING_X;
        validity = SPI_TP_VALIDITY_INVALID_X;
    }
    else
    {
        command = TP_COMMAND_SAMPLING_Y;
        validity = SPI_TP_VALIDITY_INVALID_Y;
    }

    SPI_Wait();
    TP_SPIChangeMode(SPI_TRANSMODE_CONTINUOUS);
    SPI_SendWait(command);

    temp[0] = (s32)(SPI_DummyWaitReceive()) << 8;
    temp[0] |= (s32)SPI_SendWaitReceive(command);
    temp[0] = (s32)((temp[0] & TP_VALID_BIT_MASK) >> TP_VALID_BIT_SHIFT);
    temp[1] = (s32)(SPI_DummyWaitReceive()) << 8;
    temp[1] |= (s32)SPI_SendWaitReceive(command);
    temp[1] = (s32)((temp[1] & TP_VALID_BIT_MASK) >> TP_VALID_BIT_SHIFT);

    if (retry == 0)
    {
        *data = (u16)((temp[0] + temp[1]) >> 1);
        validity = SPI_TP_VALIDITY_VALID;
    }

    for (i = 0; i < retry; i++)
    {
        sample = (s32)(SPI_DummyWaitReceive()) << 8;
        sample |= (s32)SPI_SendWaitReceive(command);
        sample = (s32)((sample & TP_VALID_BIT_MASK) >> TP_VALID_BIT_SHIFT);
        if ((temp[0] - sample >= -range) && (temp[0] - sample <= range)
            && (temp[1] - sample >= -range) && (temp[1] - sample <= range))
        {
            *data = (u16)((sample + temp[(i + 1) % 2]) >> 1);
            validity = SPI_TP_VALIDITY_VALID;
            break;
        }
        temp[i % 2] = sample;
    }

    if (validity != SPI_TP_VALIDITY_VALID)
    {
        *data = (u16)((temp[0] + temp[1]) >> 1);
    }
    TP_SPIChangeMode(SPI_TRANSMODE_1BYTE);
    SPI_DummyWait();

    *data &= ~0x7;
    return validity;
}


/*---------------------------------------------------------------------------*
  Name:         TP_ExecSampling

  Description:  タッチパネルの接触位置座標を取得する為の一連のシーケンスを実行する。

  Arguments:    data -  取得したデータの格納先構造体へのポインタ。
                range - 連続して検知した電圧がこの範囲内であれば、振動している
                        出力電圧が安定したとみなす。
    
  Returns:      None.
 *---------------------------------------------------------------------------*/
/* nioufw: older form (retry parameter; the Y result does not OR into the X result) */
void TP_ExecSampling(SPITpData *data, s32 range, s32 retry)
{
    u16     temp_pos;
    u32     temp_touch;

    SDK_NULL_ASSERT(data);

    if (range < 0)
    {
        range = -range;
    }

    temp_touch = TPi_DetectTouch();
    if (temp_touch == TOUCH_OFF)
    {
        data->e.x = 0;
        data->e.y = 0;
        data->e.touch = SPI_TP_TOUCH_OFF;
        data->e.validity = SPI_TP_VALIDITY_INVALID_XY;
        last_touch_flg = 0;
        return;
    }

    data->e.validity = TPi_DetectPos(&temp_pos, range, retry, TP_DETECT_AXIS_X);
    data->e.x = temp_pos;

    if (TPi_DetectPos(&temp_pos, range, retry, TP_DETECT_AXIS_Y) == SPI_TP_VALIDITY_INVALID_Y)
    {
        if (data->e.validity == SPI_TP_VALIDITY_INVALID_X)
        {
            data->e.validity = SPI_TP_VALIDITY_INVALID_XY;
        }
        else
        {
            data->e.validity = SPI_TP_VALIDITY_INVALID_Y;
        }
    }
    data->e.y = temp_pos;

    {
        s32     i;

        TP_SPIChangeMode(SPI_TRANSMODE_CONTINUOUS);
        for (i = 0; i < 12; i++)
        {
            SPI_DummyWait();
        }
        TP_SPIChangeMode(SPI_TRANSMODE_1BYTE);
        SPI_DummyWait();
    }

    if (temp_touch == TOUCH_MAY_OFFNOISE)
    {
        data->e.validity = SPI_TP_VALIDITY_INVALID_XY;
    }

    temp_touch = TPi_DetectTouch();

    switch (temp_touch)
    {
    case TOUCH_MAY_OFFNOISE:
        data->e.touch = SPI_TP_TOUCH_ON;
        data->e.validity = SPI_TP_VALIDITY_INVALID_XY;
        last_touch_flg = 0;
        break;
    case TOUCH_ON:
        data->e.touch = SPI_TP_TOUCH_ON;
        last_touch_flg = 1;
        break;
    case TOUCH_OFF:
        data->e.touch = SPI_TP_TOUCH_OFF;
        last_touch_flg = 0;
        break;
    default:
        OS_TPanic("Illegal Touch Parameter\n");
    }
}


/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
