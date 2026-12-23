/*---------------------------------------------------------------------------*
  Project:  NitroSDK - CTRDG - include
  File:     ctrdg_sp.h

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: ctrdg_sp.h,v $
  Revision 1.9  2006/01/18 02:11:20  kitase_hirotake
  do-indent

  Revision 1.8  2005/11/11 02:32:26  okubata_ryoma
  振動カートリッジのSDK対応を有効に

  Revision 1.7  2005/11/10 08:58:56  okubata_ryoma
  サイズの削減と修正

  Revision 1.5  2005/11/02 07:20:48  okubata_ryoma
  #ifdef SDK_COMPONENT_VIBの追加

  Revision 1.4  2005/11/01 05:41:59  okubata_ryoma
  SDK_ASSERT_ON_COMPILEを共用に

  Revision 1.3  2005/11/01 02:53:07  okubata_ryoma
  vibライブラリに対応

  Revision 1.2  2005/02/28 05:26:03  yosizaki
  do-indent.

  Revision 1.1  2004/09/14 07:25:46  yada
  first release

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef NITRO_CTRDG_SP_H_
#define NITRO_CTRDG_SP_H_


#include <nitro/types.h>
#include <nitro/memorymap.h>
#include <nitro/mi.h>
#include <nitro/os.h>
#include <nitro/pxi.h>


#ifdef __cplusplus
extern "C" {
#endif

/*-----------------------------------------------------------------------*
                    Type, Constant
 *-----------------------------------------------------------------------*/

/* SDK_COMPONENT_VIBがここで定義されていると振動カートリッジのSDK対応が有効です。 */
#define SDK_COMPONENT_VIB


#ifdef SDK_COMPONENT_VIB

//! パルスセット内のパルスの最大数。変更した場合はライブラリを再ビルドしてください。
#define PULSE_NUM_MAX   6

#define VIB_ADDRESS     0x08001000
#define VIB_BITID       2

typedef enum
{
    VIB_STOP = 0,
    VIB_START = 2
}
VibSwitch;

typedef void (*CartridgePulloutCallback) (void);

typedef struct
{
    u32     current_pos;               // パルスセット内の現在位置
    u32     rest_pos;                  // 休止時間になる位置
    u32     rest_tick;                 // 休止時間の長さ。1 = 1 Tick
    u32     vib_tick[PULSE_NUM_MAX];   // 起動時間の長さ。1 = 1 Tick
    u32     stop_tick[PULSE_NUM_MAX];  // 停止時間の長さ。1 = 1 Tick
    BOOL    is_enable;                 // 振動しているときTRUEになる
    u32     repeat_num;                // パルスセットを繰り返す数。0のときは、終わりなく繰り返します。
    u32     current_count;             // 何回パルスセットを繰り返したかを示します。
    CartridgePulloutCallback cartridge_pullout_callback;        // カートリッジ抜けのコールバック
    u8      padding[20];               // 32バイト単位にあわせるため
}
CTRDGPulseVib;

/* コンパイル時チェック */
SDK_COMPILER_ASSERT((sizeof(CTRDGPulseVib) % 32) == 0);

/*---------------------------------------------------------------------------*
  Name:         CTRDG_VibPulseEdgeUpdate

  Description:  設定したタイミングでON/OFFを切り替える

  Arguments:    ctrdg_ex_data  : NULLならVIB_STOP
                                 CTRDGPulseVib構造体へのポインタならそのデータを反映したpulseをスタートします。

  Returns:      None
 *---------------------------------------------------------------------------*/
void    CTRDG_VibPulseEdgeUpdate(void *ctrdg_ex_data);

#else

#define CTRDG_VibPulseEdgeUpdate(...) (void)0

#endif

/*---------------------------------------------------------------------------*
  Name:         CTRDG_CheckPullOut_Polling()

  Description:  polling that cartridge is pulled out

  Arguments:    None

  Returns:      None
 *---------------------------------------------------------------------------*/
void    CTRDG_CheckPullOut_Polling(void);


#ifdef __cplusplus
} /* extern "C" */
#endif

/* NITRO_CTRDG_SP_H_ */
#endif
