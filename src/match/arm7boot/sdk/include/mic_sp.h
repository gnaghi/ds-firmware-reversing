/*---------------------------------------------------------------------------*
  Project:  NitroSDK - libraries - spi
  File:     mic_sp.h

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: mic_sp.h,v $
  Revision 1.5  2006/01/18 02:11:30  kitase_hirotake
  do-indent

  Revision 1.4  2005/03/08 01:05:40  terui
  外部リファレンス使用時のワンタイムサンプリングのロジックを修正。

  Revision 1.3  2005/02/28 05:26:27  yosizaki
  do-indent.

  Revision 1.2  2004/11/05 05:47:24  terui
  SPIコマンドについての制約事項をコメントに追加。

  Revision 1.1  2004/09/06 12:54:18  terui
  libraries/spi/includeからlibraries/spi/ARM7/includeに移動。
  SPI処理予約方式の実装に伴う修正。

  Revision 1.13  2004/08/09 13:24:09  takano_makoto
  MICi_SetTpReservation(), MICi_ResetTpReservation()を追加

  Revision 1.12  2004/07/31 08:08:20  terui
  サンプリングコマンドをターゲットHWにより振り分ける仕様を追加

  Revision 1.11  2004/07/28 04:20:52  terui
  Fix padding of structure

  Revision 1.10  2004/07/27 07:16:38  yasu
  Add #pragma  warn_padding off

  Revision 1.9  2004/06/29 10:30:53  terui
  MIC_SPIChangeModeをTS用に修正

  Revision 1.8  2004/06/17 11:08:46  terui
  パワーダウン用コマンドを追加。
  単体サンプリング用のサンプリング関数を追加。

  Revision 1.7  2004/06/02 06:13:00  terui
  12ビットサンプリング時の有効ビット左シフト用定数を追加。

  Revision 1.6  2004/05/31 08:55:27  terui
  ワーク構造体のメンバ変更。

  Revision 1.5  2004/05/25 00:58:01  terui
  SPI各デバイス用ライブラリ細分化に伴う修正

  Revision 1.4  2004/05/19 09:11:27  terui
  多重割込み時のスタック位置を変更

  Revision 1.3  2004/04/29 10:26:19  terui
  関数定義の引数削除に伴う変更

  Revision 1.2  2004/04/27 12:05:10  terui
  マイクサンプリングの多重割込み対応

  Revision 1.1  2004/04/14 06:26:46  terui
  SPIライブラリのソース整理に伴う更新

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef LIBRARIES_MIC_SP_H_
#define LIBRARIES_MIC_SP_H_

#include    <nitro/types.h>
#include    <nitro/hw/ARM7/ioreg_OS.h>
#include    "spi_sp.h"

#ifdef __cplusplus
extern "C" {
#endif

/*===========================================================================*/

/*---------------------------------------------------------------------------*
    定数定義
 *---------------------------------------------------------------------------*/
/* 2004/11/04 照井
 *
 * 新規別デバイスのために、以下のコマンド以外は予約とします。
 * ARM7がTPコントローラにこれら以外のコマンドを発行する必要がある場合は
 * 予約されていることを考慮して注意して使用して下さい。
 *
 * 0x0000   ダミー命令
 * 0x0084   リファレンスリセット命令
 * 0x00E4   12ビットサンプリング
 * 0x00E6   12ビットサンプリング(旧バージョン)
 * 0x00EC   8 ビットサンプリング
 * 0x00EE   8 ビットサンプリング(旧バージョン)
 *
 */
#ifdef  SDK_TEG
    // 内部リファレンスを使用
#define		MIC_USE_INNER_REFERENCE		1
#define     MIC_COMMAND_SAMPLING_8      0x00ee  // 8ビットサンプリング
#define     MIC_COMMAND_SAMPLING_12     0x00e6  // 12ビットサンプリング
#else  // SDK_TS
#if ( SDK_TS_VERSION >= 100 )          // 青箱Ver.D以降
        // 外部リファレンスを使用
#undef		MIC_USE_INNER_REFERENCE
#define     MIC_COMMAND_SAMPLING_8      0x00ec  // 8ビットサンプリング
#define     MIC_COMMAND_SAMPLING_12     0x00e4  // 12ビットサンプリング
#else  // 青箱Ver.D未満
        // 内部リファレンスを使用
#define		MIC_USE_INNER_REFERENCE		1
#define     MIC_COMMAND_SAMPLING_8      0x00ee  // 8ビットサンプリング
#define     MIC_COMMAND_SAMPLING_12     0x00e6  // 12ビットサンプリング
#endif
#endif

#define     MIC_COMMAND_POWER_DOWN      0x0084  // TPコントローラをパワーダウンへ

#define     MIC_S8_VALID_BIT_MASK       0x7f80  // 有効データビット
#define     MIC_S8_VALID_BIT_SHIFT      7       // xooooooo oxxxxxxx
#define     MIC_S12_VALID_BIT_MASK      0x7ff8  // 有効データビット
#define     MIC_S12_VALID_BIT_SHIFT     3       // xooooooo oooooxxx
#define     MIC_S12_VALID_BIT_L_SHIFT   1

// マイク用タイマー定義
#define     reg_MIC_TMCNT_L             reg_OS_TM3CNT_L
#define     reg_MIC_TMCNT_H             reg_OS_TM3CNT_H

#define     MIC_TMCNT_L_REG_OFFSET      REG_TM3CNT_L_OFFSET
#define     MIC_TMCNT_H_REG_OFFSET      REG_TM3CNT_H_OFFSET

#define     MIC_TMCNT_H_E_SHIFT         REG_OS_TM3CNT_H_E_SHIFT
#define     MIC_TMCNT_H_E_SIZE          REG_OS_TM3CNT_H_E_SIZE
#define     MIC_TMCNT_H_E_MASK          REG_OS_TM3CNT_H_E_MASK

#define     MIC_TMCNT_H_I_SHIFT         REG_OS_TM3CNT_H_I_SHIFT
#define     MIC_TMCNT_H_I_SIZE          REG_OS_TM3CNT_H_I_SIZE
#define     MIC_TMCNT_H_I_MASK          REG_OS_TM3CNT_H_I_MASK

#define     MIC_TMCNT_H_CH_SHIFT        REG_OS_TM3CNT_H_CH_SHIFT
#define     MIC_TMCNT_H_CH_SIZE         REG_OS_TM3CNT_H_CH_SIZE
#define     MIC_TMCNT_H_CH_MASK         REG_OS_TM3CNT_H_CH_MASK

#define     MIC_TMCNT_H_PS_SHIFT        REG_OS_TM3CNT_H_PS_SHIFT
#define     MIC_TMCNT_H_PS_SIZE         REG_OS_TM3CNT_H_PS_SIZE
#define     MIC_TMCNT_H_PS_MASK         REG_OS_TM3CNT_H_PS_MASK

#define     MIC_IE_TIMER                OS_IE_TIMER3

// 多重割込み制御用スタックのサイズ
#define     MIC_MULTI_INTR_STACK_SIZE   0x100   //0x120

// 多重割込みワーク構造体内のオフセット
#define     MIC_INTRINFO_OFFSET_COUNT   0
#define     MIC_INTRINFO_OFFSET_SP      4
#define     MIC_INTRINFO_OFFSET_IE      8


/*---------------------------------------------------------------------------*
    構造体定義
 *---------------------------------------------------------------------------*/
// マイクに関する内部的な状態
typedef enum MICStatus
{
    MIC_STATUS_READY = 0,              // 通常操作待ち状態
    MIC_STATUS_AUTO_START,             // 自動サンプリング開始待ち
    MIC_STATUS_AUTO_SAMPLING,          // 自動サンプリング中
    MIC_STATUS_AUTO_END,               // 自動サンプリング終了待ち
    MIC_STATUS_END_WAIT                // 自動サンプリング完了待ち(バッファ一杯時の自動終了)
}
MICStatus;

// マイク用ワーク構造体
typedef struct MICWork
{
    u16     command[SPI_PXI_CONTINUOUS_PACKET_MAX];
    MICStatus status;                  // マイク内部状態管理変数
    u16     type;                      // 操作種別
    u16     admode;                    // サンプリング時の処理モード
    void   *buf;                       // データストア先のバッファ
    u32     index;                     // 自動サンプリングの格納先インデックス
    u32     size;                      // 自動サンプリング格納先バッファサイズ
    u16     timerValue;                // タイマーレジスタ設定値
    u16     timerPrescaler;            // タイマープリスケーラ設定値

    u16     temp16;
    u16     temporary;

}
MICWork;

// マイク用割込みハンドラ関連ワーク構造体
typedef struct MICIntrInfo
{
    u32     count;                     // 多重割込み回数
    u32     sp;                        // スタックポインタ退避領域
    u32     ie;                        // 多重割込み許可時のIE
    u32     handler;                   // IRQハンドラアドレス退避領域

}
MICIntrInfo;


/*---------------------------------------------------------------------------*
    関数定義
 *---------------------------------------------------------------------------*/
void    MIC_Init(void);
void    MIC_AnalyzeCommand(u32 data);
void    MIC_ExecuteProcess(SPIEntry * entry);

// 8ビットサンプリングを行う一連のシーケンスを実行する
u16     MIC_ExecSampling8(void);
u16     MIC_OneTimeSampling8(void);
// 12ビットサンプリングを行う一連のシーケンスを実行する
u16     MIC_ExecSampling12(void);
u16     MIC_OneTimeSampling12(void);

void    MIC_SetIrqFunction(OSIrqMask intrBit, OSIrqFunction function);
void    MIC_EnableMultipleInterrupt(void);
void    MIC_DisableMultipleInterrupt(void);
void    MIC_IrqHandler(void);


/*---------------------------------------------------------------------------*
    インライン関数定義
 *---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*
  Name:         MIC_SPIChangeMode

  Description:  SPIコントロールレジスタを編集してマイク用コマンド転送準備を整える。
                この時同時に、SPI連続クロック発振モードを切り替える。

  Arguments:    continuous - SPI連続クロック発振可否。'1'で1byte通信の都度CSを上げ
                             ないモード。ただし連続転送の最後の1バイトでは'0'にして
                             1byte転送モードにしないと永久にCSが上がらない。

  Returns:      None.
 *---------------------------------------------------------------------------*/
static inline void MIC_SPIChangeMode(SPITransMode continuous)
{
    reg_SPI_SPICNT = (u16)((0x0001 << REG_SPI_SPICNT_E_SHIFT) | (0x0000 << REG_SPI_SPICNT_I_SHIFT) |
//      ( SPI_COMMPARTNER_PMIC << REG_SPI_SPICNT_SEL_SHIFT ) |
                           (SPI_COMMPARTNER_TP << REG_SPI_SPICNT_SEL_SHIFT) |   // TEG,TS共用
                           (continuous << REG_SPI_SPICNT_MODE_SHIFT) |
                           (0x0000 << REG_SPI_SPICNT_BUSY_SHIFT) |
                           (SPI_BAUDRATE_2MHZ << REG_SPI_SPICNT_BAUDRATE_SHIFT));
}


/*===========================================================================*/

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* LIBRARIES_TP_SP_H_ */

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
