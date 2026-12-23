/* nioufw: Marionea 2.60 source; KeyAlarm uses guarded with NIOUFW_WL_NO_KEY_ALARM (ARM7 boot WL has no KeyAlarm, see include/wl/Param.h). */
//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library NIC ソースコード
//   _____________________________________________________________________
//  |                                                                     |
//  |  Copyright (C) 2003 Mitsumi electric co,. ltd. All Rights Reserved. |
//  |  This software contains the valuable trade secrets of Mitsumi.      |
//  |  The software is protected under copyright laws as an unpublished   |
//  |  work of Mitsumi. Notice is for informational purposes only and     |
//  |  does not imply publication. The user of this software may make     |
//  |  copies of the software for use with parts manufactured by Mitsumi  |
//  |  or under license from Mitsumi and for no other use.                |
//  |_____________________________________________________________________|
//
//  Manually generated revision history:
//  DATE:       NAME:    WHAT CHANGED:
//  09/03/2003	Seyama	 first
//  09/12/2003  Seyama   無線パラメータ初期値設定関数追加
//  09/22/2003  Seyama   カウンタ関数追加
//  09/29/2003  Seyama   テストモードのWStart実装
//  10/14/2003  Seyama   WSetAuthAlgo追加
//
//======================== END OF FILE DESCRIPTION =============================
#define	__WLNIC_C_
#define	__INSYSROM__

#include "WlSys.h"
#include "WlLib.h"

#include "WlCmdIf.h"
#include "ParamCmd.h"
#include "MA.h"

#include "MAC.h"
#include "CfgDevs.h"
#include "DbgChar.h"
#include "WlOpe.h"
#include "WaitLoop.h"
#include "TaskMan.h"
#include "WlIntr.h"

#include "libirissubpeeprom.h"
#include "EEPROM.h"
#include "FLASH.h"

#include "Compati.h"

#if	(DEBUG)
#include "Inclwl.h"
#include "SCmd.h"
#endif

//-------------------------------------------------
//  Global constant
//-------------------------------------------------
const u16	NULL_ADRS[3]  = { 0x0000, 0x0000, 0x0000 };
const u16	BC_ADRS[3]    = { 0xFFFF, 0xFFFF, 0xFFFF };
const u16	MP_ADRS[3]    = { MP_ADRS0, MP_ADRS1, MP_ADRS2 };
const u16	MPKEY_ADRS[3] = { MPKEY_ADRS0, MPKEY_ADRS1, MPKEY_ADRS2 };

//---------------------------------
// MAC初期設定
//---------------------------------
static const MAC_INIT_REGS	macInitRegs[] = {
	// Clear
	{ OFST_MREG_CMD					, 0x0000 },
	{ OFST_MREG_TXCONFIG			, 0x0000 },
	{ OFST_MREG_RXCONFIG			, 0x0000 },
	{ OFST_MREG_IMR					, 0x0000 },
	{ OFST_MREG_ISR					, 0xFFFF },
	{ OFST_MREG_DDO					, 0x0000 },
	{ OFST_MREG_TXQ_RESET			, 0xFFFF },
	{ OFST_MREG_BCN_ADRS			, 0x0000 },
	{ OFST_MREG_DTIM_PERIOD			, 0x0001 },
	{ OFST_MREG_DTIM_COUNT			, 0x0000 },
	{ OFST_MREG_AID					, 0x0000 },
	{ OFST_MREG_KSID				, 0x0000 },
	{ OFST_MREG_TSF_ENABLE			, 0x0000 },
	{ OFST_MREG_TBTT_ENABLE			, 0x0000 },
	{ OFST_MREG_TMPTT_ENABLE		, 0x0001 },
	{ OFST_MREG_NAV_ENABLE			, 0x3F03 },
	{ OFST_MREG_SERIAL_DAT_SEL		, 0x0001 },
	{ OFST_MREG_EN_DIRECT_CTL		, 0x0000 },

	// Pre-TBTT
	{ OFST_MREG_PRE_TBTT			, 0x0800 },

	// Preamble
	{ OFST_MREG_TXPREAMBLE_TYPE		, PRE_MP_SHORT },

	// その他
	{ OFST_MREG_RESPONSE_CTRL		, 0x0003 },
	{ OFST_MREG_BUFOVF_TH			, 0x0004 },
	{ OFST_MREG_DEFRAG_OFST			, 0x0602 },
	{ OFST_MREG_WDMA_JUMP_CNT		, 0x0000 },
	{ OFST_MREG_RESPONSE_TIMEOUT 	, 326	 },
};

//------------------------------------------------------------
// Depend on RF
//------------------------------------------------------------
#if	(!USE_FLASH)
static const MAC_INIT_REGS	macTimingRegs[3][16] = {
//----------------
// MAX2522
//----------------
{	// Tx-Rx Timing
	{ OFST_MREG_TXPE_HOLD			, 2 },
	{ OFST_MREG_TXDELAY				, 23 },
	{ OFST_MREG_RXDELAY				, 80 },
	{ OFST_MREG_TRXPRE_INTERVAL		, 0x1818 },
	{ OFST_MREG_RDY_TIMEOUT			, 0x0048 },
	{ OFST_MREG_RX_TIMEOUT			, 0x4840 },
	{ OFST_MREG_MPACK_DELAY			, 0x0058 },
	{ OFST_MREG_CCA_DELAY			, 0x0042 },
	{ OFST_MREG_RESPONSE_TIMEOUT	, 326 },
	{ OFST_MREG_ACK_CCA_TIMEOUT		, 0x8064 },

	// TimeStampオフセット設定
	{ OFST_MREG_TS_TXOFST			, 0xE6E6 },
	{ OFST_MREG_TS_RXOFST			, 0x2443 },

	// PowerSav
	{ OFST_MREG_WAKEUP_CTRL			, WAKEUP_CTRL_SLP_MPACK|WAKEUP_CTRL_SLP_MPKEY|
									  WAKEUP_CTRL_WAKEUP_TMPTT },
//									  WAKEUP_CTRL_WAKEUP_TMPTT|WAKEUP_CTRL_WAKEUP_TBTT },
	{ OFST_MREG_TMPTT_ACT_TIME		, 0x0001 },
	{ OFST_MREG_TBTT_ACT_TIME		, 0x0001 },
	{ OFST_MREG_RF_WAKEUP_TIME		, 0x0402 },
},

//----------------
// RFMD2958
//----------------
{	// Tx-Rx Timing
	{ OFST_MREG_TXPE_HOLD			, 2 },		// 0x146
	{ OFST_MREG_TXDELAY				, 29 },		// 0x148
	{ OFST_MREG_RXDELAY				, 44 },		// 0x14A
	{ OFST_MREG_TRXPRE_INTERVAL		, 0x1002 },	// 0x14C
	{ OFST_MREG_RDY_TIMEOUT			, 0x0048 },	// 0x120
	{ OFST_MREG_RX_TIMEOUT			, 0x4840 }, // 0x122
	{ OFST_MREG_MPACK_DELAY			, 0x0058 }, // 0x154
	{ OFST_MREG_CCA_DELAY			, 0x0042 }, // 0x144
	{ OFST_MREG_RESPONSE_TIMEOUT	, 326 },	// 0x130
	{ OFST_MREG_ACK_CCA_TIMEOUT		, 0x8064 },	// 0x132

	// TimeStampオフセット設定
	{ OFST_MREG_TS_TXOFST			, 0xE0E0 },	// 0x140
	{ OFST_MREG_TS_RXOFST			, 0x2443 },	// 0x142

	// PowerSav
	{ OFST_MREG_WAKEUP_CTRL			, WAKEUP_CTRL_SLP_MPACK|WAKEUP_CTRL_SLP_MPKEY|
									  WAKEUP_CTRL_WAKEUP_TMPTT },	// 0x038
//									  WAKEUP_CTRL_WAKEUP_TMPTT|WAKEUP_CTRL_WAKEUP_TBTT },
	{ OFST_MREG_TMPTT_ACT_TIME		,     30 },	// 0x124
	{ OFST_MREG_TBTT_ACT_TIME		,    300 },	// 0x128
	{ OFST_MREG_RF_WAKEUP_TIME		, 0x0101 },	// 0x150
},

//----------------
// MM3156
//----------------
{	// Tx-Rx Timing
	{ OFST_MREG_TXPE_HOLD			, 2 },
	{ OFST_MREG_TXDELAY				, 23 },
	{ OFST_MREG_RXDELAY				, 80 },
	{ OFST_MREG_TRXPRE_INTERVAL		, 0x1818 },
	{ OFST_MREG_RDY_TIMEOUT			, 0x0048 },
	{ OFST_MREG_RX_TIMEOUT			, 0x4840 },
	{ OFST_MREG_MPACK_DELAY			, 0x0058 },
	{ OFST_MREG_CCA_DELAY			, 0x0042 },
	{ OFST_MREG_RESPONSE_TIMEOUT	, 326 },
	{ OFST_MREG_ACK_CCA_TIMEOUT		, 0x8064 },

	// TimeStampオフセット設定
	{ OFST_MREG_TS_TXOFST			, 0xE6E6 },
	{ OFST_MREG_TS_RXOFST			, 0x2443 },

	// PowerSav
	{ OFST_MREG_WAKEUP_CTRL			, WAKEUP_CTRL_SLP_MPACK|WAKEUP_CTRL_SLP_MPKEY|
									  WAKEUP_CTRL_WAKEUP_TMPTT },
//									  WAKEUP_CTRL_WAKEUP_TMPTT|WAKEUP_CTRL_WAKEUP_TBTT },
	{ OFST_MREG_TMPTT_ACT_TIME		, 0x0001 },
	{ OFST_MREG_TBTT_ACT_TIME		, 0x0001 },
	{ OFST_MREG_RF_WAKEUP_TIME		, 0x0402 },
}
};
#endif	// !USE_FLASH

#ifdef	ONLY_WL
static 
#endif
const u16 macTxRxRegAdrs[16] = {
	// Tx-Rx Timing
	OFST_MREG_TXPE_HOLD,
	OFST_MREG_TXDELAY,
	OFST_MREG_RXDELAY,
	OFST_MREG_TRXPRE_INTERVAL,
	OFST_MREG_RDY_TIMEOUT,
	OFST_MREG_RX_TIMEOUT,
	OFST_MREG_MPACK_DELAY,
	OFST_MREG_CCA_DELAY,
	OFST_MREG_ACK_CCA_TIMEOUT,	// OFST_MREG_RESPONSE_TIMEOUT, // ダミー書き込み
	OFST_MREG_ACK_CCA_TIMEOUT,

	// TimeStampオフセット設定
	OFST_MREG_TS_TXOFST,
	OFST_MREG_TS_RXOFST,

	// PowerSav
	OFST_MREG_WAKEUP_CTRL,
	OFST_MREG_TMPTT_ACT_TIME,
	OFST_MREG_TBTT_ACT_TIME,
	OFST_MREG_RF_WAKEUP_TIME,
};

//---------------------------------
// 通信速度 
//---------------------------------
// Bit → Element                   1M, 2M,5.5M, 6M, 9M,11M,12M,18M,24M,36M,48M,54M
const u16	RateBit2Element[16] = {  2,  4,  11, 12, 18, 22, 24, 36, 48, 72, 96,108, 0, 0, 0, 0 };
// Bit → RF
const u16	RateBit2RFRate[]  = { RF_RATE_1M, RF_RATE_2M };
//                                   0     1     2     3     4     5     6     7     8     9    10    11    12    13    14    15    16    17    18    19
//                                 0.5,  1.0,  1.5,  2.0,  2.5,  3.0,  3.5,  4.0,  4.5,  5.0,  5.5,  6.0,  6.5,  7.0,  7.5,  8.0,  8.5,  9.0,  9.5, 10.0,
const u16	RateElement2Bit[] = { 0xFF,    0, 0xFF,    1, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,    2,    3, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,    4, 0xFF, 0xFF,	// + 0.0
								  0xFF,    5, 0xFF,    6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,    7, 0xFF, 0xFF, 0xFF, 0xFF,	// +10.0
								  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,    8, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,	// +20.0
								  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,    9, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,	// +30.0
								  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,   10, 0xFF, 0xFF, 0xFF, 0xFF,	// +40.0
								  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,   11, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,	// +50.0
};
#define	RATE_TABLE_NUM	sizeof(RateElement2Bit)/2

//---------------------------------
// デフォルト値テーブル
//---------------------------------
// Set align - 4
static const u16 def_WepKey[20*4/2] ATTRIBUTE_ALIGN(4) = WLDEF_WEP_KEY;
static const u16 def_SsidMask[32/2] ATTRIBUTE_ALIGN(4) = WLDEF_SSID_MASK;

//---------------------------------
// RF チャンネル設定データ
//---------------------------------
#if	(!USE_FLASH)
static const u16 ch_MAX2822[14]   = { 
	0x3000+12,  // CH-1
	0x3000+17,  // CH-2
	0x3000+22,  // CH-3
	0x3000+27,  // CH-4
	0x3000+32,  // CH-5
	0x3000+37,  // CH-6
	0x3000+42,  // CH-7
	0x3000+47,  // CH-8
	0x3000+52,  // CH-9
	0x3000+57,  // CH-10
	0x3000+62,  // CH-11
	0x3000+67,  // CH-12
	0x3000+72,  // CH-13
	0x3000+84 };// CH-14

static const u32 ch_RF2958[14][2] = { 
	{ 0x141728, 0x1AE8BA },	// CH-1
	{ 0x141737, 0x191746 },	// CH-2
	{ 0x141745, 0x1B45D1 },	// CH-3
	{ 0x141754, 0x19745D },	// CH-4
	{ 0x141762, 0x1BA2E9 },	// CH-5
	{ 0x141771, 0x19D174 },	// CH-6
	{ 0x141780, 0x180000 },	// CH-7
	{ 0x14178E, 0x1A2E8C },	// CH-8
	{ 0x14179D, 0x185D17 },	// CH-9
	{ 0x1417AB, 0x1A8BA3 },	// CH-10
	{ 0x1417BA, 0x18BA2F },	// CH-11
	{ 0x1417C8, 0x1AE8BA },	// CH-12
	{ 0x1417D7, 0x191746 },	// CH-13
	{ 0x1417FA, 0x18BA2F }	// CH-14
};

static const u16 ch_MM3156[14][2] = { 
	{ 0x0100+75, 0x0200+12 },	// CH-1
	{ 0x0100+75, 0x0200+17 },	// CH-2
	{ 0x0100+75, 0x0200+22 },	// CH-3
	{ 0x0100+75, 0x0200+27 },	// CH-4
	{ 0x0100+76, 0x0200+ 0 },	// CH-5
	{ 0x0100+76, 0x0200+ 5 },	// CH-6
	{ 0x0100+76, 0x0200+10 },	// CH-7
	{ 0x0100+76, 0x0200+15 },	// CH-8
	{ 0x0100+76, 0x0200+20 },	// CH-9
	{ 0x0100+76, 0x0200+25 },	// CH-10
	{ 0x0100+76, 0x0200+30 },	// CH-11
	{ 0x0100+75, 0x0200+ 3 },	// CH-12
	{ 0x0100+75, 0x0200+ 8 },	// CH-13
	{ 0x0100+75, 0x0200+20 },	// CH-14
};

static const u16 pwr_MM3156[4][15] = { 
//   adrs, CH-1, CH-2, CH-3, CH-4, CH-5, CH-6, CH-7, CH-8, CH-9,CH-10,CH-11,CH-12,CH-13,CH-14
	{   7, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80 }, // LNAR
	{  14,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0 }, // VCO2
	{  24,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0 }, // TXAOF1
	{  25,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0 }, // TXAOF2
};
#endif	// !USE_FLASH

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                  パラメータ初期化関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: InitializeParam
// Description: 無線パラメータ初期化関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/10/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void InitializeParam(LPCAM_ELEMENT pCam, u32 staNum)
{
	void* pGameInfo = wlMan->Work.GameInfoAdrs;

    WLLIB_DmaClear16((u32)&wlMan->Config, sizeof(CONFIG_PARAM));  // 作業領域 クリア
    WLLIB_DmaClear16((u32)&wlMan->Work  , sizeof(WORK_PARAM)  );  // 作業領域 クリア

	wlMan->Config.pCAM         = pCam;
	wlMan->Config.CamMaxStaNum = (u16)staNum;
	wlMan->Config.MaxStaNum    = (u16)staNum;
	wlMan->Work.GameInfoAdrs   = pGameInfo;
}

//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                  パラメータ設定関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetMacAdrs
// Description: 無線MACアドレス設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetMacAdrs(u16* pMacAdrs)
{
	// マルチキャストアドレスは許可しない
	if( pMacAdrs[0] & 0x0001 ) return WL_CMDRES_INVALID_PARAM;

	// 設定
	WSetMacAdrs1(wlMan->Config.MacAdrs, pMacAdrs);

	// MACレジスタに設定
	WSetMacAdrs1((u16*)MREG_MAC_ADRS0, pMacAdrs);

	// 設定フラグON
	wlMan->Config.ParamFlag |= PARAM_FLAG_MACADRS;

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetRetryLimit
// Description: 送信リトライ上限数の設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetRetryLimit(u16 retry)
{
	if( retry > MAX_RETRY_LIMIT ) return WL_CMDRES_INVALID_PARAM;

	// 設定
	wlMan->Config.RetryLimit = retry;

	// MACレジスタに設定
	*(vu16*)MREG_RETRY_LIMIT = retry;

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetEnableChannel
// Description: 利用可能チャンネル設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetEnableChannel(u16 enableChannel)
{
	if( (enableChannel & MASK_ENABLE_CHANNEL) == 0 ) return WL_CMDRES_INVALID_PARAM;

	wlMan->Config.EnableChannel = enableChannel;

	// 設定フラグON
	wlMan->Config.ParamFlag |= PARAM_FLAG_ENCH;

	return 0;
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetMode
// Description: 動作モード設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetMode(u16 mode)
{
	if( mode > MAX_MODE_NUM ) return WL_CMDRES_INVALID_PARAM;

	// 設定
	wlMan->Config.Mode = mode;
	wlMan->Work.Mode   = mode;

	// MACレジスタに設定
	BitSet( *(vu16*)MREG_CONFIG, MACCFG_WORK_MASK, mode );

	// FrameCtrlのPowerManビット設定
	WSetPowerMgtMode(wlMan->Work.PowerMgtMode);

	// 設定フラグON
	wlMan->Config.ParamFlag |= PARAM_FLAG_MODE;

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetRate
// Description: 通信速度設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetRate(u16 rate)
{
	if( (rate == WL_CMDLABEL_RATE_AUTO) || (rate == WL_CMDLABEL_RATE_1M) || (rate == WL_CMDLABEL_RATE_2M) )
	{
		wlMan->Config.Rate = rate;

		WSetTxTimeStampOffset();

		return 0;
	}

	return WL_CMDRES_INVALID_PARAM;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetWepMode
// Description: 暗号モード設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetWepMode(u16 mode)
{
	LPBEACON_BODY	pBody;
	LPWORK_PARAM	pWork = &wlMan->Work;

	if( mode > MAX_WEPMODE_NUM ) return WL_CMDRES_INVALID_PARAM;

	// 設定
	wlMan->Config.WepMode = mode;
	
	// CapaInfo設定
	if( mode == WL_CMDLABEL_WEP_NO )
	{
		pWork->CapaInfo  &= ~B_CAPA_PRIVACY;
		pWork->FrameCtrl &= ~B_FC_WEP;
	}
	else
	{
		pWork->CapaInfo  |= B_CAPA_PRIVACY;
		pWork->FrameCtrl |= B_FC_WEP;
	}

	if( (pWork->STA == STA_CLASS3) && (mode == WL_CMDLABEL_MODE_PARENT) )
	{
		pBody = (LPBEACON_BODY)wlMan->TxCtrl.Beacon.pMacFrm->Body;
		pBody->CapaInfo.Data = pWork->CapaInfo;
	}

	// MACレジスタに設定
	if( mode == 0 ) mode = 1;
	BitSet( *(vu16*)MREG_CONFIG, MACCFG_WEP_MASK, mode * MACCFG_WEP_NO );

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetWepKeyId
// Description: 暗号デフォルトKEY IDの設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetWepKeyId(u16 keyId)
{
	if( keyId > MAX_WEP_KEYID_NUM ) return WL_CMDRES_INVALID_PARAM;

	// 設定
	wlMan->Config.WepKeyId = keyId;

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetWepKey
// Description: 暗号キー設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetWepKey(u16* pKey)
{
	// 暗号キーの設定
	DMA_Write( (void*)(MAC_MEM_BASE+MBUF_WEPKEY_0), (void*)((u32)pKey+MAX_WEPKEY_LENGTH*0), MAX_WEPKEY_LENGTH );
	DMA_Write( (void*)(MAC_MEM_BASE+MBUF_WEPKEY_1), (void*)((u32)pKey+MAX_WEPKEY_LENGTH*1), MAX_WEPKEY_LENGTH );
	DMA_Write( (void*)(MAC_MEM_BASE+MBUF_WEPKEY_2), (void*)((u32)pKey+MAX_WEPKEY_LENGTH*2), MAX_WEPKEY_LENGTH );
	DMA_Write( (void*)(MAC_MEM_BASE+MBUF_WEPKEY_3), (void*)((u32)pKey+MAX_WEPKEY_LENGTH*3), MAX_WEPKEY_LENGTH );

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetBeaconType
// Description: ビーコンタイプ設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetBeaconType(u16 type)
{
	if( type > MAX_BEACONTYPE_NUM ) return WL_CMDRES_INVALID_PARAM;

	// 設定
	wlMan->Config.BeaconType = type;

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetBcSsidResponse
// Description: ブロードキャストSSIDに応答/非応答設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetBcSsidResponse(u16 response)
{
	if( response > MAX_BCSSIDRESPONSE_NUM ) return WL_CMDRES_INVALID_PARAM;

	// 設定
	wlMan->Config.BcSsidResponse = response;

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetBeaconLostThreshold
// Description: ビーコンロスト閾値設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
// 10/20/2003  Seyama  Clear current counter
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetBeaconLostThreshold(u16 threshold)
{
	if( threshold > MAX_BCNLOSTTH_NUM ) return WL_CMDRES_INVALID_PARAM;

	// 設定
	wlMan->Work.BeaconLostCnt = 0;
	wlMan->Work.BeaconLostTh  = threshold;

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetActiveZoneTime
// Description: ActiveZone設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
// 10/28/2003  Seyama  SSIDにActiveZoneを書き込み
// 01/05/2004  Seyama  上限削除
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetActiveZoneTime(u16 time, u32 update)
{
	u8*	p;

	if( time < MIN_ACTIVE_ZONE ) return WL_CMDRES_INVALID_PARAM;

	wlMan->Config.ActiveZone = time;

	// MACレジスタに設定
	if(update)
	{
		*(vu16*)MREG_ACTZONE = time;
	}

	// Beaconを更新
//	if( (wlMan->Config.Mode == WL_CMDLABEL_MODE_PARENT) && 
//		(wlMan->Work.STA    == STA_CLASS3 ) )
	if( wlMan->TxCtrl.Beacon.Busy )
	{
		// Update ActZone
		p = (u8*)((u32)wlMan->TxCtrl.Beacon.pMacFrm->Body + wlMan->Work.Ofst.Beacon.GameInfo + 2+3+1);	// 2:ElementID,Length 3:OUI 1:SubType

		if(wlMan->Work.PowerMgtMode == WL_CMDLABEL_PMG_PS )
		{
			WL_WriteByte(p++,time);
			WL_WriteByte(p  ,time>>8);
		}
		else
		{
			WL_WriteByte(p++,0xFF);
			WL_WriteByte(p  ,0xFF);
		}
	}

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetSsidMask
// Description: SSID マスク設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetSsidMask(u16* pMask)
{
	u32	i;
	u16* pDest = (u16*)wlMan->Work.SSIDMask;

	for( i = 0 ; i < MAX_SSID_LENGTH/2 ; i++ )
	{
		*pDest++ = *pMask++;
	}

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetPreambleType
// Description: プリアンブル設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/18/2003  Seyama  Procedure created
// 10/15/2003  Seyama  Set Capability
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetPreambleType(u16 type)
{
	LPBEACON_BODY	pBody;
	LPWORK_PARAM	pWork = &wlMan->Work;

	if( type > MAX_PREAMBLE_TYPE ) return WL_CMDRES_INVALID_PARAM;

	// 設定
	wlMan->Config.PreambleType = type;

	// CapaInfo設定
	if( type == WL_CMDLABEL_PREAMBLE_LONG )
	{
		pWork->CapaInfo &= ~B_CAPA_SHORTPREAMBLE;
	}
	else
	{
		pWork->CapaInfo |= B_CAPA_SHORTPREAMBLE;
	}

	if( (pWork->STA == STA_CLASS3) && (wlMan->Config.Mode == WL_CMDLABEL_MODE_PARENT) )
	{
		pBody = (LPBEACON_BODY)wlMan->TxCtrl.Beacon.pMacFrm->Body;
		pBody->CapaInfo.Data = pWork->CapaInfo;
	}

	// レジスタ設定
	if( type == WL_CMDLABEL_PREAMBLE_LONG )
	{
		*(vu16*)MREG_TXPREAMBLE_TYPE &= ~(BM_PRE_DCF|BM_PRE_BEACON);
	}
	else
	{
		*(vu16*)MREG_TXPREAMBLE_TYPE |= (BM_PRE_DCF|BM_PRE_BEACON);
	}

	// 送信TimeStampオフセット設定
	WSetTxTimeStampOffset();

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetAuthAlgo
// Description: Authentication Algoritm設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/18/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetAuthAlgo(u16 type)
{
	if( type > MAX_AUTHALGO ) return WL_CMDRES_INVALID_PARAM;

	// 設定
	wlMan->Config.AuthAlgo = type;

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetCCA_ED
// Description: CCAモード、ED閾値設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetCCA_ED(u32 ccaMode, u32 edThreshold)
{
	if( ccaMode     > MAX_CCA_MODE     ) return WL_CMDRES_INVALID_PARAM;
	if( edThreshold > MAX_ED_THRESHOLD ) return WL_CMDRES_INVALID_PARAM;

	// CCAモード設定
	BBP_Write( 0x13, ccaMode );

	// ED閾値設定
	BBP_Write( 0x35, edThreshold );

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetMainAntenna
// Description: メインアンテナ設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 02/09/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetMainAntenna(u32 mainAntenna)
{
	if( mainAntenna > MAX_ANTENNA ) return WL_CMDRES_INVALID_PARAM;

	wlMan->Config.MainAntenna = mainAntenna;

	WSetAntenna();

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetDiversity
// Description: ダイバシティ設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 02/09/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetDiversity(u32 diversity,u32 useAntenna)
{
	if( (diversity > MAX_DIVERSITY_MODE ) ||
		(useAntenna > MAX_ANTENNA)        ) return WL_CMDRES_INVALID_PARAM;

	switch(diversity)
	{
	case	WL_CMDLABEL_DIVERSITY_OFF:
		wlMan->Config.UseAntenna = useAntenna;
		break;

	case	WL_CMDLABEL_DIVERSITY_ON:
		if( wlMan->Config.Mode != WL_CMDLABEL_MODE_PARENT ) return WL_CMDRES_ILLEGAL_MODE;
		wlMan->Config.UseAntenna = WL_CMDLABEL_USE_MAIN_ANTENNA;
		break;
	}

	wlMan->Config.Diversity = diversity;

	WSetAntenna();

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetDiversity
// Description: ダイバシティ設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 02/09/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetBeaconSendRecvIndicate(u32 mode)
{
	if( mode > MAX_BCN_TXRX_IND_MODE ) return WL_CMDRES_INVALID_PARAM;

	wlMan->Config.BcnTxRxIndMsg = mode;

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetNullKeyMode
// Description: NULL応答設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 07/28/2005  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetNullKeyMode(u32 mode)
{
	if( mode > MAX_NULLKEY_MODE ) return WL_CMDRES_INVALID_PARAM;

	wlMan->Config.NullKeyRes = mode;

	if( mode == WL_CMDLABEL_NULLKEY_ENABLE )
	{
		*(vu16*)MREG_KSID = *(vu16*)MREG_AID;
	}

	return 0;
}




//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                パラメータ設定関数関数 第２部 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetBssid
// Description: BSSID設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetBssid(u16* pBssid)
{
	// 設定
	WSetMacAdrs1(wlMan->Work.BSSID, pBssid);

	// MACレジスタ設定
	WSetMacAdrs1((u16*)MREG_BSSID0, pBssid);

	if( pBssid[0] & 0x0001)
	{
		*(vu16*)MREG_BUF_SELECT &= ~BF_OTHER_BSSID_MAN;
	}
	else
	{
		*(vu16*)MREG_BUF_SELECT |=  BF_OTHER_BSSID_MAN;
	}

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetSsid
// Description: SSID設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
// 10/15/2003  Seyama  親機動作中は長さを変えられない
//                     親機動作中BeaconのSSID更新
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetSsid(u16 length, u8* pSsid)
{
	LPWORK_PARAM pWork = &wlMan->Work;
	u32 i,b=0;
	u8*	pBuf;

	// 長さチェック
	if( length > MAX_SSID_LENGTH ) return WL_CMDRES_INVALID_PARAM;

	// 動作中は長さを変えられない
	if( (pWork->STA == STA_CLASS3) &&
		(wlMan->Config.Mode == WL_CMDLABEL_MODE_PARENT) )
	{
		if( pWork->SSIDLength != length  ) return WL_CMDRES_REFUSE;
		if( pWork->Ofst.Beacon.SSID != 0 )	b = 1;
	}

	// コピー
	for( i = 0 ; i < length ; i++ )
	{
		WL_WriteByte(&pWork->SSID[i], WL_ReadByte(pSsid));
		pSsid++;
	}
	// NULL 埋め
	for( ; i < MAX_SSID_LENGTH ; i++ )
	{
		WL_WriteByte(&pWork->SSID[i],0);
	}
	pWork->SSIDLength = length;

	// コピー
	if(b)
	{
		pBuf = (u8*)((u32)wlMan->TxCtrl.Beacon.pMacFrm + 12 + 24 + 2 + (u32)pWork->Ofst.Beacon.SSID);
		for( i = 0 ; i < length ; i++ )
		{
			WL_WriteByte(&pBuf[i],WL_ReadByte(&pWork->SSID[i]));
		}
	}
	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetBeaconPeriod
// Description: ビーコン間隔設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetBeaconPeriod(u16 period)
{
	if( (period < MIN_BEACON_PERIOD) ||
		(period > MAX_BEACON_PERIOD) ) return WL_CMDRES_INVALID_PARAM;

	// 設定
	wlMan->Work.BeaconPeriod = period;

	// MACレジスタ設定
	*(vu16*)MREG_BCN_PERIOD = period;

	// フレームライフタイム設定
	WSetFrameLifeTime(wlMan->Config.FrameLifeTimePerBeacon);

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetDTIMPeiod
// Description: DTIM間隔設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetDTIMPeriod(u16 period)
{
	if( (period < MIN_DTIM_PERIOD) ||
		(period > MAX_DTIM_PERIOD) ) return WL_CMDRES_INVALID_PARAM;

	// 設定
	wlMan->Work.DTIMPeriod = period;

	// MACレジスタ設定
	*(vu16*)MREG_DTIM_PERIOD = period;
	*(vu16*)MREG_DTIM_COUNT  = 0;

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetListenInterval
// Description: ビーコン受信間隔設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
// 10/17/2003  Seyama  パラメータチェック追加
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetListenInterval(u16 interval)
{
	// パラメータチェック
	if( (interval < MIN_LISTEN_INTERVAL) ||
		(interval > MAX_LISTEN_INTERVAL) ) return WL_CMDRES_INVALID_PARAM;

	// 設定
	wlMan->Work.ListenInterval = interval;

	return 0;
}



//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                 パラメータデフォルト設定関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetDefaultParameters
// Description: すべてのパラメータをデフォルト値にする
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
// 10/14/2003  Seyama  WSetAuthAlgo追加
// 12/03/2003  Seyama  CCA,ED追加
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WSetDefaultParameters(void)
{
	static const RATE_SET c_RateSet = { WLDEF_RATESET_BASIC, WLDEF_RATESET_SUPPORT };
	u16	macAdrs[3];
	u16	ench;

	DbgPrint("Setup Default Params\r\n");

	// EEPROMから読み込む
	#if	(USE_FLASH)
	FLASH_Read( FLASH_ADRS(macAdrs[0])   , 6, (u8*)macAdrs );
	FLASH_Read( FLASH_ADRS(enableChannel), 2, (u8*)&ench );
	#else
	WLi_IrisReadEeprom( (u16*)IRIS_EEPROM_ADRS(irisMacAdrs[0]), (u16*)macAdrs, 6 );
	WLi_IrisReadEeprom( (u16*)IRIS_EEPROM_ADRS(enableChannel) , (u16*)&ench, 2 );
	#endif

	// RF関連パラメータの読み込み

	// Default値設定
	WSetMacAdrs(macAdrs);							// MACアドレス
	WSetRetryLimit(WLDEF_RETRY_LIMIT);				// RetryLimit
	WSetEnableChannel(ench & 0x7FFE);				// 利用可能チャンネル
	WSetMode(WLDEF_MODE);							// 動作モード
	WSetRate(WLDEF_RATE);							// 通信速度
	WSetWepMode(WLDEF_WEP_MODE);					// 暗号モード
	WSetWepKeyId(WLDEF_WEP_KEYID);					// 暗号キーID
	WSetWepKey((u16*)def_WepKey);					// 暗号キー
	WSetBeaconPeriod(WLDEF_BEACON_PERIOD);			// Beacon Period
	WSetBeaconType(WLDEF_BCN_TYPE);					// Beacon Frame Type
	WSetBcSsidResponse(WLDEF_BCSSID_RESPONSE);		// Response Broadcast SSID
	WSetBeaconLostThreshold(WLDEF_BCN_LOST_TH);		// Beacon Lost
	WSetActiveZoneTime(WLDEF_ACTIVE_ZONE,FALSE);	// Active Zone
	WSetSsidMask((u16*)def_SsidMask);				// SSID Mask
	WSetPreambleType(WLDEF_PREAMBLE_TYPE);			// Preamble Type
	WSetAuthAlgo(WLDEF_AUTHALGO);					// Auth Algo

//	WSetChannel(WLDEF_CHANNEL,FALSE);				// チャンネル
	WSetRateSet((LPRATE_SET)&c_RateSet);			// RateSet
	WSetCCA_ED(WLDEF_CCA_MODE, WLDEF_ED_THRESHOLD);	// CCAモード、ED閾値
	WSetFrameLifeTime(WLDEF_FRAME_LIFETIME);		// Frame LifeTime

	WSetDiversity(WLDEF_DIVERSITY,WLDEF_USEANTENNA);// ダイバシティ
	WSetMainAntenna(WLDEF_MAIN_ANTENNA);			// メインアンテナ
	WSetBeaconSendRecvIndicate(WLDEF_BCN_TXRX_IND);	// BeaconSend/Recv.ind


	RND_init( *(vu16*)MREG_MSEQ16 + (*(vu16*)MREG_MSEQ16 << 8), *(vu16*)MREG_MSEQ16 );	// 乱数初期化

	wlMan->Work.RxDtims = WL_CMDLABEL_RX_ALL_DTIM;	// DTIMを受信するためにActiveになる
}










//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                         その他の設定関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetChannel
// Description: チャンネル設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetChannel(u16 channel,u32 bDirect)
{
#pragma	unused(bDirect)
	u32	reg;
	u32	bkpwr;
	#if	(USE_FLASH)
	u32	flash_adrs,i,adrs;
	void (*pFlashReadFunc)( u32 adrs, u32 size, u8* pBuf );

	if(bDirect)
	{
		pFlashReadFunc = FLASH_DirectRead;
	}
	else
	{
		pFlashReadFunc = FLASH_Read;
	}
	#endif

	if( CheckEnableChannel(channel) == 0 ) return WL_CMDRES_INVALID_PARAM;

	// RFをSLEEP状態に設定(RFMD対策)
	bkpwr = *(vu16*)MREG_SET_FORCE_POWER;
	*(vu16*)MREG_SET_FORCE_POWER = FPWR_STS_SLEEP;

	// RF_SLEEPがLowになるまで待機
	while(1)
	{
		u32	ps,st;

		ps = *(vu16*)MREG_SET_POWER >> 8;
		st = *(vu16*)MREG_MAC_STATE;

		if( (ps == 2) && 
			( (st==0) || (st==9) ) ) break;
	}

	// チャンネル保存
	wlMan->Work.CurrChannel = channel;

	// PLL設定
	switch(wlMan->Rf.Id)
	{
	#if	(INCLUDE_BBP_ES1)
	case	MTMBBP_ES1:
	#endif
	#ifdef	SDK_INCLUDE_MAX2822
	case	MAX2822:
//		DbgPrint("[CH:%04x]",ch_MAX2822[channel-1]);
		#if	(USE_FLASH)
		reg = 0;
		(*pFlashReadFunc)( FLASH_ADRS(rfInit_channelDependData.MAX2822Tbl.ch_Reg[channel-1]), 2, (u8*)&reg );
		#else
		reg = ch_MAX2822[channel-1];
		#endif
		RF_Write(reg);
		if(bWait) WWaitus(200);

		// 送信パワー設定
		reg     = 0;
		#if	(USE_FLASH)
		(*pFlashReadFunc)( FLASH_ADRS(rfInit_channelDependData.MAX2822Tbl.ch_PwrBB[channel-1]), 1, (u8*)&reg );
		#else
		WLi_IrisReadEeprom( (u16*)IRIS_EEPROM_ADRS(txPwrRegs[channel-1]), (u16*)&reg, 1 );
		#endif
		BBP_Write(30,reg);
		break;
	#endif	//	#ifdef	SDK_INCLUDE_MAX2822

	case	MDRF2958:
//		DbgPrint("[CH:%06x:%06x]",ch_RF2958[channel-1][0],ch_RF2958[channel-1][1]);
		#if	(USE_FLASH)
		reg     = 0;
		(*pFlashReadFunc)( FLASH_ADRS(rfInit_channelDependData.RF2958Tbl.ch_Reg[channel-1][0]), 3, (u8*)&reg );
		RF_Write(reg);
		(*pFlashReadFunc)( FLASH_ADRS(rfInit_channelDependData.RF2958Tbl.ch_Reg[channel-1][3]), 3, (u8*)&reg );
		RF_Write(reg);
		#else
		RF_Write(ch_RF2958[channel-1][0]);
		RF_Write(ch_RF2958[channel-1][1]);
		#endif

		// 送信パワー設定
		reg     = 0;
		if( wlMan->Rf.BkReg & 0x10000 )
		{
			// 内部AGC設定
			if( (wlMan->Rf.BkReg & 0x08000) == 0 )
			{
				// TXVGCコントロール
				#if	(USE_FLASH)
				(*pFlashReadFunc)( FLASH_ADRS(rfInit_channelDependData.RF2958Tbl.ch_PwrRF[channel-1]), 1, (u8*)&reg );
				reg = wlMan->Rf.BkReg | ((reg & 0x1F) << 10);
				//DbgPrint("[RF:%x]",reg);
				RF_Write(reg);
				#endif
			}
		}
		else
		{
			// 外部AGC設定
			#if	(USE_FLASH)
			(*pFlashReadFunc)( FLASH_ADRS(rfInit_channelDependData.RF2958Tbl.ch_PwrBB[channel-1]), 1, (u8*)&reg );
			#else
			WLi_IrisReadEeprom( (u16*)IRIS_EEPROM_ADRS(txPwrRegs[channel-1]), (u16*)&reg, 1 );
			#endif
//			DbgPrint("[BBP:%x]",reg);
			BBP_Write(30,reg);
		}
		break;

	case	MM3156:
//		Print("[Ch:%u]",channel);
		#if	(USE_FLASH)
		flash_adrs = FLASH_ADRS(rfInit_channelDependData.MM3156Tbl.init[0]) + wlMan->Rf.InitNum + 1;
		// BBP設定
		for( i = 0 ; i < wlMan->Rf.BbpCnt ; i++ )
		{
			adrs = reg = 0;
			(*pFlashReadFunc)( flash_adrs, 1, (u8*)&adrs );
			(*pFlashReadFunc)( flash_adrs + channel, 1, (u8*)&reg );
//			DbgPrint("[BBP:%x-%x]",adrs,reg);
			BBP_Write(adrs,reg);

			flash_adrs += 15;
		}

		// RF設定
		for( i = 0 ; i < wlMan->Rf.ChanNum ; i++ )
		{
			reg = 0;
			(*pFlashReadFunc)( flash_adrs, 1, (u8*)&reg );
			reg <<= 8;
			(*pFlashReadFunc)( flash_adrs + channel, 1, (u8*)&reg );
			reg |= (5<<16);
//			DbgPrint("[RF:%x]",reg);
			RF_Write(reg);

			flash_adrs += 15;
		}
		#endif
		break;

#if	(DEBUG)
	case	TESTRF:
		DbgPuts("No Setting for Test-RF\r");
		break;

	default:
		DbgPuts("Unknown RF Device\r");
		break;
#endif
	}

	// RFのパワー状態を復元（RFMD対策)
	*(vu16*)MREG_SET_FORCE_POWER = bkpwr;
	*(vu16*)MREG_MP_POWER_SEQ    = 3;

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetBasicRate
// Description: BasicRateSet関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetRateSet(LPRATE_SET pRateSet)
{
	LPRATE_SET pWRS = &wlMan->Work.RateSet;

	pWRS->Basic   = pRateSet->Basic;
	pWRS->Support = (u16)(pRateSet->Support | pRateSet->Basic);

	// TimeStamp送信オフセット
	WSetTxTimeStampOffset();

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetTxTimeStampOffset
// Description: 送信タイムスタンプオフセット設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/15/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WSetTxTimeStampOffset(void)
{
	u32	ofst = 0xe2e2;

	// Offset値読み込み(1M,Long)
	#if	(USE_FLASH)
	FLASH_Read( FLASH_ADRS(macTxRxRegs[10]), 2, (u8*)&ofst );
	#else
	{
		u32	i;

		for( i = 0 ; i < sizeof(macTimingRegs[0]) ; i++ )
		{
			if( macTimingRegs[1][i].adrs == OFST_MREG_TS_TXOFST )
			{
				ofst = macTimingRegs[1][i].value;
				break;
			}
		}
	}
	#endif
	ofst += 0x0202;

	if( WCalcManRate() == RF_RATE_2M )
	{
		// 2M
		ofst -= (97+97*0x100);

		// プリアンブル
		// Beaconのビットは読み出せない・・・
		if( *(vu16*)MREG_TXPREAMBLE_TYPE & PRE_DCF_SHORT )
		{
			// DCF Short
//			// Beacon Short
			ofst -= (96+96*0x100);
//		}
//		if( *(vu16*)MREG_TXPREAMBLE_TYPE & PRE_BEACON_SHORT )
//		{
//			// Beacon Short
//			ofst -= 96;
		}
	}

	*(vu16*)MREG_TS_TXOFST = ofst;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetPowerMgtMode
// Description: パワーマネージメント設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/20/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetPowerMgtMode(u32 mode)
{
	LPCONFIG_PARAM pConfig = &wlMan->Config;

	wlMan->Work.PowerMgtMode = mode;
	
	if(mode && (pConfig->Mode != WL_CMDLABEL_MODE_PARENT))
	{
		*(vu16*)MREG_CONFIG |= MACCFG_PWR_PS;
	}
	else
	{
		*(vu16*)MREG_CONFIG &= ~MACCFG_PWR_PS;

		// 親子の場合、CONT-ACTならActiveZoneを0xFFFFにする
		WSetActiveZoneTime(pConfig->ActiveZone,FALSE);
	}

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetPowerState
// Description: パワーステート設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/20/2003  Seyama  Procedure created
// 11/17/2003  Seyama  レジスタ設定
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetPowerState(u32 state)
{
	DbgSetDDO(DDO_WL_PS,DDO_WL_PS_SET_POWER);

	#if	(DEBUG)
	switch(state)
	{
	case	PWRSTS_ACT:
		DbgSetDDO(DDO_WL_PS,DDO_WL_PS_FIRM_ACT);
		DbgWlPutchar(B_WL_DBG_POWERSAVE, (WL_DBG_PS_ACTIVE));
		break;

	case	PWRSTS_PS:
		DbgClrDDO(DDO_WL_PS,DDO_WL_PS_FIRM_ACT);
		DbgWlPutchar(B_WL_DBG_POWERSAVE, (WL_DBG_PS_SLEEP));
		break;

	default:
		DbgPuts("PwrSts Err\r");
		break;
	}
	#endif

	wlMan->Work.PowerState = state >> 1;

	#if	(DEBUG)
	if( DBG_TEST_ON(TEST_WL_PS_9) ) return 0;
	#endif

	// MACのレジスタ設定
	*(vu16*)MREG_SET_POWER = (u16)state;

	DbgClrDDO(DDO_WL_PS,DDO_WL_PS_SET_POWER);

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetForcePowerState
// Description: 強制パワーステート設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 11/17/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetForcePowerState(u32 state)
{
	#if (DEBUG)
	switch(state)
	{
	case	FPWR_STS_DISABLE:
		DbgWlPutchar(B_WL_DBG_POWERSAVE,(WL_DBG_FPS_DISABLE));
		break;

	case	FPWR_STS_SLEEP:
		DbgWlPutchar(B_WL_DBG_POWERSAVE,(WL_DBG_FPS_SLEEP));
		DbgClrDDO(DDO_WL_PS,DDO_WL_PS_FIRM_ACT);
		break;

	case	FPWR_STS_ACTIVE:
		DbgWlPutchar(B_WL_DBG_POWERSAVE,(WL_DBG_FPS_ACTIVE));
		DbgSetDDO(DDO_WL_PS,DDO_WL_PS_FIRM_ACT);
		break;

	default:
		DbgPuts("Unknown ForceState\r");
		break;
	}
	#endif

	// MACのレジスタ設定
	*(vu16*)MREG_SET_FORCE_POWER = (u16)state;

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WShutdown
// Description: 停止関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 06/17/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WShutdown(void)
{
	u32	tmp;

	// RF down
	switch(wlMan->Rf.Id)
	{
#ifdef	SDK_INCLUDE_MAX2822
	case	MAX2822:
		break;
#endif

	case	MDRF2958:
		// Enter hibernate mode
		RF_Write(0x00C008);
		break;

#if(DEBUG)
	case	MM3156:
		break;
#endif

#if(DEBUG)
	default:
		DbgPrint("Unknown RF Device[%u]\r\n",wlMan->Rf.Id);
		break;
#endif
	}

	// BBPの消費電流を低くする
	tmp = BBP_Read(30) | 0x3f;
	BBP_Write(30,tmp);

	// SDOをHighにするとモジュールの消費電流が小さくなる
	*(vu16*)MREG_SCF_DIRECT = 0x800D;

	// BBP OFF
	*(vu16*)MREG_SHUTDOWN = SHDWN_ENABLE;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WWakeup
// Description: 動作開始関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 06/17/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WWakeUp(void)
{
	u32	bp;

	// BBP ON
	*(vu16*)MREG_SHUTDOWN = SHDWN_DISABLE;

	// Wait 8ms
	WWait(8);

	// SDOを通常モードにする
	*(vu16*)MREG_SCF_DIRECT = 0;

	// RF down
	switch(wlMan->Rf.Id)
	{
#ifdef	SDK_INCLUDE_MAX2822
	case	MAX2822:
		break;
#endif

	case	MDRF2958:

		#if	(DEBUG)
		// test BBP
		bp = BBP_Read(0x00);
		if( bp != 0x6D )
		{
			DbgPrint("BBP Wakeup err[%x]\r\n",bp);
		}
		#endif

		// exit hibernate mode
		bp = BBP_Read(0x01);
		BBP_Write(0x01,bp & 0x7F);
		BBP_Write(0x01,bp);			// BBPのSleep時RXEN,TXEN極性反転を利用

		// Wait 40ms
		WWait(40);

		// Init RF
		InitRF();
		break;

	case	MM3156:
		// Init RF
		InitRF();
		break;

	default:
		DbgPrint("Unknown RF Device[%u]\r\n",wlMan->Rf.Id);
		break;
	}
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetFrameLifeTime
// Description: フレームのライフタイム設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 01/22/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetFrameLifeTime(u32 lifeTimePerBeacon)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPCONFIG_PARAM	pConfig = &wlMan->Config;

	if( lifeTimePerBeacon == 0xFFFF )
	{
		pConfig->FrameLifeTimePerBeacon = 0xFF;
		pWork->FrameLifeTime            = 0xFFFF;
	}
	else
	{
		u32 lifeTime = (u32)lifeTimePerBeacon * (u32)pWork->BeaconPeriod / WINTERVAL_TIMER;

		if( lifeTime > 0x00010000 ) return WL_CMDRES_INVALID_PARAM;

		pConfig->FrameLifeTimePerBeacon = lifeTimePerBeacon;
		pWork->FrameLifeTime            = lifeTime;
	}

	return 0;
}



//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                           機能関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WDisableTmpttPowerSave
// Description: TMPTTによるパワーセーブを無効にする(ACTIVE ZONEのみActive)
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 01/21/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WDisableTmpttPowerSave(void)
{
	wlMan->Work.TmpttPs       =  1;
	if( wlMan->TxCtrl.Mp.Busy == 0 )
	{
		*(vu16*)MREG_WAKEUP_CTRL  &= ~WAKEUP_CTRL_WAKEUP_TMPTT;
		*(vu16*)MREG_MP_POWER_SEQ  = 0;
//		*(vu16*)MREG_TMPTT_ENABLE =  0;
//		*(vu16*)MREG_TMPTT_TIMER  = 10;
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WEnableTmpttPowerSave
// Description: TMPTTによるパワーセーブを有効にする(DOZE ZONE+TMPTTのみSleep)
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 01/21/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WEnableTmpttPowerSave(void)
{
	wlMan->Work.TmpttPs       =  0;
	*(vu16*)MREG_WAKEUP_CTRL |= WAKEUP_CTRL_WAKEUP_TMPTT;
//	*(vu16*)MREG_TMPTT_TIMER  = 10;
//	*(vu16*)MREG_TMPTT_ENABLE =  1;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WInitGameInfo
// Description: GameInfo初期化関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/21/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WInitGameInfo(u32 length, u8* pGameInfo)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;

	// Length チェック
	if( length > MAX_GAMEINFO_LENGTH ) return WL_CMDRES_LENGTH_ERR;

	// 通常コピー
	WLLIB_DmaCopy16((u32)pGameInfo, (u32)pWork->GameInfoAdrs, length+1);

	pWork->GameInfoLength  = length;

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetGameInfo
// Description: GameInfo設定関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/21/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WSetGameInfo(u32 length, u8* pGameInfo)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	u8	*p;
	u32	i;

	// Length チェック
	if( length > MAX_GAMEINFO_LENGTH ) return WL_CMDRES_LENGTH_ERR;

	if( length != 0 )
	{
		if( pWork->GameInfoAlign & 1 )
		{
			p    = (u8*)pWork->GameInfoAdrs;
			WL_WriteByte(p,0xFF);
			p++;
			for( i = 0 ; i < length ; i++ )
			{
				WL_WriteByte(p, WL_ReadByte(pGameInfo));
//				*p = *pGameInfo;
				p++;
				pGameInfo++;
			}
		}
		else
		{
			WLLIB_DmaCopy16((u32)pGameInfo, (u32)pWork->GameInfoAdrs, length+1);
		}
	}

	pWork->GameInfoLength  = length;
	pWork->bUpdateGameInfo = TRUE;

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WClearAids
// Description: AID,KSIDのクリア
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/21/2003  Seyama  Procedure created
// 12/05/2003  Seyama  AP Connection 情報クリア追加
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WSetAids(u16 aid)
{
	wlMan->Work.AID        = aid;
	wlMan->TxCtrl.MyBitmap = (u16)(0x0001 << aid);
	*(vu16*)MREG_AID       = aid;
	*(vu16*)MREG_KSID      = aid;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WClearAids
// Description: AID,KSIDのクリア
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/21/2003  Seyama  Procedure created
// 12/05/2003  Seyama  AP Connection 情報クリア追加
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WClearAids(void)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;

	pWork->AID        = 0;
	wlMan->TxCtrl.MyBitmap = 0;
	WaitLoop_ClrAid();
	*(vu16*)MREG_KSID      = 0;
	*(vu16*)MREG_AID       = 0;

	if( pWork->APCamAdrs != 0 )
	{
		DeleteTxFrames(pWork->APCamAdrs);
		CAM_SetStaState(pWork->APCamAdrs,STA_CLASS1);
		pWork->APCamAdrs = 0;
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetKSID
// Description: KSIDのリストア
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 07/26/2005  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WSetKSID(void)
{
	*(vu16*)MREG_KSID      = wlMan->Work.AID;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WClearKSID
// Description: KSIDのクリア
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 07/26/2005  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WClearKSID(void* arg)
{
#pragma	unused(arg)
	if( (*(vu16*)MREG_KEYIN_ADRS & TXQ_ENABLE) == 0 )
	{
		*(vu16*)MREG_KSID = 0;
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetStaState
// Description: STAステートの設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/21/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WSetStaState(u32 state)
{
	LPWORK_PARAM pWork = &wlMan->Work;

	if( pWork->STA == state ) return;

	if( pWork->STA == STA_CLASS3 ) ClearTimeOut();

	switch(state)
	{
	case	STA_SHUTDOWN:
		WShutdown();
		break;

	case	STA_IDLE:
		WSetForcePowerState(FPWR_STS_DISABLE);
		WStop();
		WWakeUp();
		break;

	case	STA_CLASS3:
		if( pWork->Mode == WL_CMDLABEL_MODE_CHILD )
		{
			WEnableTmpttPowerSave();
		}
		SetupPeriodicTimeOut( WINTERVAL_TIMER, WIntervalTimer );
		break;
	}
	
	pWork->STA = state;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetMacAdrs1
// Description: MACアドレス設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 01/14/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WSetMacAdrs1( u16* dst, u16* src1 )
{
	*dst++ = *src1++;
	*dst++ = *src1++;
	*dst   = *src1;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetMacAdrs2
// Description: MACアドレス設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 01/14/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WSetMacAdrs2( u16* dst, u16* src1, u16* src2 )
{
	*dst++ = *src1++;
	*dst++ = *src1++;
	*dst++ = *src1;
	*dst++ = *src2++;
	*dst++ = *src2++;
	*dst   = *src2;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WSetMacAdrs3
// Description: MACアドレス設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 01/14/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WSetMacAdrs3( u16* dst, u16* src1, u16* src2, u16* src3 )
{
	*dst++ = *src1++;
	*dst++ = *src1++;
	*dst++ = *src1;
	*dst++ = *src2++;
	*dst++ = *src2++;
	*dst++ = *src2;
	*dst++ = *src3++;
	*dst++ = *src3++;
	*dst   = *src3;
}



//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                         カウンタ関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WInitCounter
// Description: カウンタ情報初期化関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/22/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WInitCounter(void)
{
	#if	(DEBUG)
	extern u32	wlRxCrcOkIntrCnt;
	extern u32	wlRxIcvResetCnt;
	extern u32	wlRxNoWepAuthCnt;
	extern u32  wlRxAuthResetCnt;
	wlRxCrcOkIntrCnt = 0;
	wlRxIcvResetCnt  = 0;
	wlRxNoWepAuthCnt = 0;
	wlRxAuthResetCnt = 0;
	#endif

	WUpdateCounter();
	WLLIB_DmaClear32((u32)&wlMan->Counter, sizeof(WlCounter));
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WUpdateCounter
// Description: カウンタ情報更新関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/22/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#define	WORD_B1(_x_)		(_x_ >> 8)
#define	WORD_B0(_x_)		(_x_ & 0x00FF)

void WUpdateCounter(void)
{
	WlCounter*	pCounter = &wlMan->Counter;
	u16*	pMRegCounter = (u16*)MREG_RXCOUNTER;
	u16	tmp;

	//tmp = *(vu16*)MREG_RXPLCP_CRC_ERR;		// 受信PLCPエラーカウンタ
	tmp = *pMRegCounter++;
	pCounter->rx.plcpErr		+= (u32)LoadLow(&tmp);	// tmp.f.low;
	
	//tmp = *(vu16*)MREG_RXPLCP_BDY_ERR;		// 受信Length/Signalエラーカウンタ
	tmp = *pMRegCounter++;
	pCounter->rx.lengthErr		+= (u32)LoadHigh(&tmp);	// .f.high;
	pCounter->rx.rateErr		+= (u32)LoadLow(&tmp);	// .f.low;

	//tmp = *(vu16*)MREG_RXBUF_ERR;			// 受信Path/BufOvfエラーカウンタ
	tmp = *pMRegCounter++;
	pCounter->rx.pathErr		+= (u32)LoadHigh(&tmp);	// .f.high;
	pCounter->rx.bufOvfErr		+= (u32)LoadLow(&tmp);	// tmp.f.low;

	//tmp = *(vu16*)MREG_RXFCS_OK_ERR;		// 受信FCS OK/ERRカウンタ
	tmp = *pMRegCounter++;
	pCounter->rx.fcsOk			+= (u32)LoadHigh(&tmp);	// tmp.f.high;
	pCounter->rx.fcsErr			+= (u32)LoadLow(&tmp);	// tmp.f.low;
	
	//tmp = *(vu16*)MREG_RXFC_ERR;			// 受信FCエラーカウンタ
	tmp = *pMRegCounter++;
	pCounter->rx.fcErr			+= (u32)LoadLow(&tmp);	// tmp.f.low;

	//tmp = *(vu16*)MREG_RXRTS;				// 受信RTSカウンタ
	tmp = *pMRegCounter++;
	pCounter->rx.rts			+= (u32)LoadLow(&tmp);	// tmp.f.low;

	//tmp = *(vu16*)MREG_RXICV_OK_ERR;		// 受信ICV OK/ERRカウンタ
	tmp = *pMRegCounter++;
	pCounter->rx.wep			+= (u32)LoadHigh(&tmp);	// tmp.f.high;
	pCounter->rx.icvErr			+= (u32)LoadLow(&tmp);	// tmp.f.low;

	//tmp = *(vu16*)MREG_DUP_ERR;				// 受信MP/Other 重複カウンタ
	tmp = *pMRegCounter++;
	pCounter->rx.duplicateErr	+= (u32)LoadLow(&tmp);	// tmp.f.low;
	pCounter->rx.mpDuplicateErr	+= (u32)LoadHigh(&tmp);	// tmp.f.high;

	//tmp = *(vu16*)MREG_ACK_ERR;				// ACKエラーカウンタ
	tmp = *pMRegCounter++;
	pCounter->tx.ackErr			+= (u32)LoadLow(&tmp);	// tmp.f.low;

	pMRegCounter+= (0xE/2);

	//tmp = *(vu16*)MREG_RES_CRR_CNT_01;		// Key応答エラーカウンタ
	tmp = *pMRegCounter++;
	pCounter->multiPoll.keyResponseErr[ 0] += (u32)LoadHigh(&tmp);	// tmp.f.high;

	//tmp = *(vu16*)MREG_RES_CRR_CNT_23;		// Key応答エラーカウンタ
	tmp = *pMRegCounter++;
	pCounter->multiPoll.keyResponseErr[ 1] += (u32)LoadLow(&tmp);	// tmp.f.low;
	pCounter->multiPoll.keyResponseErr[ 2] += (u32)LoadHigh(&tmp);	// tmp.f.high;

	//tmp = *(vu16*)MREG_RES_CRR_CNT_45;		// Key応答エラーカウンタ
	tmp = *pMRegCounter++;
	pCounter->multiPoll.keyResponseErr[ 3] += (u32)LoadLow(&tmp);	// tmp.f.low;
	pCounter->multiPoll.keyResponseErr[ 4] += (u32)LoadHigh(&tmp);	// tmp.f.high;

	//tmp = *(vu16*)MREG_RES_CRR_CNT_67;		// Key応答エラーカウンタ
	tmp = *pMRegCounter++;
	pCounter->multiPoll.keyResponseErr[ 5] += (u32)LoadLow(&tmp);	// tmp.f.low;
	pCounter->multiPoll.keyResponseErr[ 6] += (u32)LoadHigh(&tmp);	// tmp.f.high;

	//tmp = *(vu16*)MREG_RES_CRR_CNT_89;		// Key応答エラーカウンタ
	tmp = *pMRegCounter++;
	pCounter->multiPoll.keyResponseErr[ 7] += (u32)LoadLow(&tmp);	// tmp.f.low;
	pCounter->multiPoll.keyResponseErr[ 8] += (u32)LoadHigh(&tmp);	// tmp.f.high;

	//tmp = *(vu16*)MREG_RES_CRR_CNT_AB;		// Key応答エラーカウンタ
	tmp = *pMRegCounter++;
	pCounter->multiPoll.keyResponseErr[ 9] += (u32)LoadLow(&tmp);	// tmp.f.low;
	pCounter->multiPoll.keyResponseErr[10] += (u32)LoadHigh(&tmp);	// tmp.f.high;

	//tmp = *(vu16*)MREG_RES_CRR_CNT_CD;		// Key応答エラーカウンタ
	tmp = *pMRegCounter++;
	pCounter->multiPoll.keyResponseErr[11] += (u32)LoadLow(&tmp);	// tmp.f.low;
	pCounter->multiPoll.keyResponseErr[12] += (u32)LoadHigh(&tmp);	// tmp.f.high;

	//tmp = *(vu16*)MREG_RES_CRR_CNT_EF;		// Key応答エラーカウンタ
	tmp = *pMRegCounter++;
	pCounter->multiPoll.keyResponseErr[13] += (u32)LoadLow(&tmp);	// tmp.f.low;
	pCounter->multiPoll.keyResponseErr[14] += (u32)LoadHigh(&tmp);	// tmp.f.high;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WUpdateMpCounter
// Description: MP系カウンタ情報更新関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 02/12/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
/*
void WUpdateMpCounter(u16 map)
{
	WlCounter*	pCounter = &wlMan->Counter;
	LPTX_CTRL	pTxCtrl  = &wlMan->TxCtrl;
	union 
	{
		struct
		{
			u8	low;
			u8	high;
		} f;

		u16	data;
	} tmp;

	if(map & 0x0002)
	{
		tmp.data = *(vu16*)MREG_RES_CRR_CNT_01;		// Key応答エラーカウンタ
		pCounter->multiPoll.keyResponseErr[ 0] += (u32)tmp.f.high;
//		pTxCtrl->NoResCnt[ 0]                  += (u16)tmp.f.high;
	}

	if(map & 0x000C)
	{
		tmp.data = *(vu16*)MREG_RES_CRR_CNT_23;		// Key応答エラーカウンタ
		pCounter->multiPoll.keyResponseErr[ 1] += (u32)tmp.f.low;
		pCounter->multiPoll.keyResponseErr[ 2] += (u32)tmp.f.high;
//		pTxCtrl->NoResCnt[ 1]                  += (u16)tmp.f.low;
//		pTxCtrl->NoResCnt[ 2]                  += (u16)tmp.f.high;
	}

	if(map & 0x0030)
	{
		tmp.data = *(vu16*)MREG_RES_CRR_CNT_45;		// Key応答エラーカウンタ
		pCounter->multiPoll.keyResponseErr[ 3] += (u32)tmp.f.low;
		pCounter->multiPoll.keyResponseErr[ 4] += (u32)tmp.f.high;
//		pTxCtrl->NoResCnt[ 3]                  += (u16)tmp.f.low;
//		pTxCtrl->NoResCnt[ 4]                  += (u16)tmp.f.high;
	}

	if(map & 0x00C0)
	{
		tmp.data = *(vu16*)MREG_RES_CRR_CNT_67;		// Key応答エラーカウンタ
		pCounter->multiPoll.keyResponseErr[ 5] += (u32)tmp.f.low;
		pCounter->multiPoll.keyResponseErr[ 6] += (u32)tmp.f.high;
//		pTxCtrl->NoResCnt[ 5]                  += (u16)tmp.f.low;
//		pTxCtrl->NoResCnt[ 6]                  += (u16)tmp.f.high;
	}

	if(map & 0x0300)
	{
		tmp.data = *(vu16*)MREG_RES_CRR_CNT_89;		// Key応答エラーカウンタ
		pCounter->multiPoll.keyResponseErr[ 7] += (u32)tmp.f.low;
		pCounter->multiPoll.keyResponseErr[ 8] += (u32)tmp.f.high;
//		pTxCtrl->NoResCnt[ 7]                  += (u16)tmp.f.low;
//		pTxCtrl->NoResCnt[ 8]                  += (u16)tmp.f.high;
	}

	if(map & 0x0C00)
	{
		tmp.data = *(vu16*)MREG_RES_CRR_CNT_AB;		// Key応答エラーカウンタ
		pCounter->multiPoll.keyResponseErr[ 9] += (u32)tmp.f.low;
		pCounter->multiPoll.keyResponseErr[10] += (u32)tmp.f.high;
//		pTxCtrl->NoResCnt[ 9]                  += (u16)tmp.f.low;
//		pTxCtrl->NoResCnt[10]                  += (u16)tmp.f.high;
	}

	if(map & 0x3000)
	{
		tmp.data = *(vu16*)MREG_RES_CRR_CNT_CD;		// Key応答エラーカウンタ
		pCounter->multiPoll.keyResponseErr[11] += (u32)tmp.f.low;
		pCounter->multiPoll.keyResponseErr[12] += (u32)tmp.f.high;
//		pTxCtrl->NoResCnt[11]                  += (u16)tmp.f.low;
//		pTxCtrl->NoResCnt[12]                  += (u16)tmp.f.high;
	}

	if(map & 0xC000)
	{
		tmp.data = *(vu16*)MREG_RES_CRR_CNT_EF;		// Key応答エラーカウンタ
		pCounter->multiPoll.keyResponseErr[13] += (u32)tmp.f.low;
		pCounter->multiPoll.keyResponseErr[14] += (u32)tmp.f.high;
//		pTxCtrl->NoResCnt[13]                  += (u16)tmp.f.low;
//		pTxCtrl->NoResCnt[14]                  += (u16)tmp.f.high;
	}
}
*/


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                         チェック関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WCheckSSID
// Description: SSIDマッチング評価
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/17/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 WCheckSSID( u16 len, u8* pSSID )
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	u8	*pBuf,*pMask;
	u32	mask,ssid,myss;
	u32	i;

//	DbgPrint("[len:%u:%u]",len,wlMan->Work.SSIDLength);

	// MAXオーバーはエラー
	if( len > MAX_SSID_LENGTH ) return FALSE;

	// ブロードキャストSSIDに設定されている場合はすべてOK
	if( pWork->SSIDLength == 0 ) return TRUE;

	// 長さチェック
/* nioufw: older WL, no prefix match while scanning */
	if( len != pWork->SSIDLength ) return FALSE;

	// 比較
	pBuf  = pWork->SSID;
	pMask = pWork->SSIDMask;

	for( i = 0 ; i < len ; i++ )
	{
		mask = WL_ReadByte(pMask);	pMask++;
		ssid = WL_ReadByte(pSSID);	pSSID++;
		myss = WL_ReadByte(pBuf);	pBuf++;

//		DbgPrint("[%u:%x:%x:%x]",i,*pSSID,*pBuf,mask);

		if( (ssid | mask) != (myss | mask) ) return FALSE;
	}

	return TRUE;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MatchMacAdrs
// Description: MACアドレスマッチング評価
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/17/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 MatchMacAdrs(u16* pAdrs1, u16* pAdrs2)
{
	return (pAdrs1[2] == pAdrs2[2]) && (pAdrs1[1] == pAdrs2[1]) && (pAdrs1[0] == pAdrs2[0]);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CheckEnableChannel
// Description: チャンネル指定評価
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/17/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 CheckEnableChannel( u32 ch )
{
	return ((u32)0x0001 << ch) & wlMan->Config.EnableChannel;	//有効なチャンネルかチェック
}


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                         変換関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WElement2RateSet
// Description: Supported Rate ElementからRATE_SET構造体に変換
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/17/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WElement2RateSet( LPSUP_RATE_ELEMENT pSup, LPRATE_SET pRateSet )
{
	u32	i,length,brate,srate;

	pRateSet->Basic   = 0;
	pRateSet->Support = 0;

	#if	(DEBUG)
	// Check ELEMENET ID
	if( WL_ReadByte(&pSup->ID) != ID_SUPRATE_ELEMENT )
	{
		DbgPuts("Need SUP_RATE_ELEMENT\r");
		return;
	}
	#endif

	length = WL_ReadByte(&pSup->Length);
	for( i = 0 ; i < length ; i++ )
	{
		brate = WL_ReadByte(&pSup->SupportedRate[i]);
		srate = (brate & 0x7F) - 1;
//		DbgPrint("[%u:%u]",srate,RateElement2Bit[srate]);

		if( (srate < RATE_TABLE_NUM) && (RateElement2Bit[srate] != 0xFF) )
		{
			// Set Support Rate Set
			pRateSet->Support |= (0x01 << RateElement2Bit[srate]);

			// Set Basic Rate Set
			if( brate & 0x80 )
				pRateSet->Basic |= (0x01 << RateElement2Bit[srate]);
		}
		else
		{
			// わからないレート
			pRateSet->Support |= 0x8000;
			if( brate & 0x80 )
				pRateSet->Basic |= 0x8000;
		}
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WCalcManRate
// Description: Basic Rate Setから最も低いレートを取得する
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/30/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 WCalcManRate(void)
{
	switch(wlMan->Config.Rate)
	{
	case	WL_CMDLABEL_RATE_AUTO:
		if( wlMan->Work.RateSet.Basic & 0x01 ) return RF_RATE_1M;
		break;

	case	WL_CMDLABEL_RATE_1M:
		return RF_RATE_1M;
		break;
	}

	return RF_RATE_2M;
}


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                        動作開始/停止 関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WStart
// Description: 動作開始関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WStart(void)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPCONFIG_PARAM	pConfig = &wlMan->Config;
	u32		bp;
	u16*	ptsf;
	u64		lltsf;

	// 動作中なら停止
	WStop();
	
	// Pre-Common-Setting
	RND_init( (u32)(*(vu16*)MREG_MSEQ16 + (*(vu16*)MREG_MSEQ16 << 8)), *(vu16*)MREG_MSEQ16 );	// 乱数初期化
	pWork->CapaInfo    = B_CAPA_ESS;
	if( pConfig->PreambleType == WL_CMDLABEL_PREAMBLE_SHORT ) pWork->CapaInfo |= B_CAPA_SHORTPREAMBLE;
	if( pConfig->WepMode      != WL_CMDLABEL_WEP_NO         ) pWork->CapaInfo |= B_CAPA_PRIVACY;
	pWork->bSynchro    = 0;
	*(vu16*)MREG_WEP_CONFIG  = WEP_CFG_ON;
	*(vu16*)MREG_ACTZONE     = 0xFFFF;
	*(vu16*)MREG_AID         = 0;
	*(vu16*)MREG_KSID        = 0;
	*(vu16*)MREG_WAKEUP_CTRL = WAKEUP_CTRL_SLP_MPACK|WAKEUP_CTRL_SLP_MPKEY|WAKEUP_CTRL_WAKEUP_TMPTT|WAKEUP_CTRL_WAKEUP_TBTT;

	// TxCtrl/RxCtrl初期化
	InitCAM();
	InitApList();
	InitTxCtrl();
	InitRxCtrl();

	//MDP Program RAM書き込み禁止
	*(u16 *)MREG_MDP_CONFIG = 0x8000;

	#if	(EMU_MACREG)
	*(vu16*)MREG_ISR        = 0x0000;
	#else
	*(vu16*)MREG_ISR        = 0xFFFF;
	#endif
	*(vu16*)MREG_CNTOVF_IMR = 0x1FFF;
	if( wlMan->WlOperation & MAC_BUG_WEP )
	{
		*(vu16*)MREG_CNTUP_IMR  = RXCNTSTS_ICV_OK;
	}
	else
	{
		*(vu16*)MREG_CNTUP_IMR  = 0;
	}
	*(vu16*)MREG_TXCONFIG    = 0;
	*(vu16*)MREG_RXCONFIG    = 0;

	switch(pWork->Mode)
	{
	// テストモード
	case	WL_CMDLABEL_MODE_TEST:
		*(vu16*)MREG_IMR        = MISR_ACKCNT_OVF|MISR_CNT_OVF|MISR_TXERR|MISR_TXEND|MISR_RXCNTUP|MISR_RXEND;
		*(vu16*)MREG_BUF_SELECT = 0xFFFF;
		*(vu16*)MREG_DS_MASK    = TODS_FROMDS_TEST;
		*(vu16*)MREG_TXCONFIG   = 0;
		*(vu16*)MREG_RXCONFIG   = 0;
		*(vu16*)MREG_TSF_ENABLE = 0;
		*(vu16*)MREG_CMD        = MACCMD_START;

		// Set State
		WSetStaState(STA_CLASS3);
		break;

	// ゲームモード(親機)
	case	WL_CMDLABEL_MODE_PARENT:
		*(vu16*)MREG_IMR         = 
			MISR_TBTT|MISR_ACTEND|MISR_ACKCNT_OVF|MISR_CNT_OVF|MISR_TXERR|MISR_TXEND|MISR_RXCNTUP|MISR_RXEND|MISR_MPEND|
			#if	(DEBUG)
//			MISR_START_TX | MISR_START_RX;
			MISR_RF_WAKEUP|
			#endif
			0;
		*(vu16*)MREG_CNTOVF_IMR  = 0x1FFF;
	    #if	(DEBUG)
		*(vu16*)MREG_CNTUP_IMR  |= RXCNTSTS_BUF_OVF_ERR;
		#endif
		*(vu16*)MREG_BUF_SELECT  = BF_OTHER_BSSID_BEACON|BF_BC_BSSID_MAN|BF_MP_NULLKEY;
		*(vu16*)MREG_DS_MASK     = TODS_FROMDS_PARENT;
		*(vu16*)MREG_TXCONFIG    = TXCFG_INT_BCN|TXCFG_INT_MP|TXCFG_INT_MP_ACK;
		*(vu16*)MREG_CMD         = MACCMD_START;

		// Next TBTT TSF設定
		ptsf    =  ( u16*)&lltsf;
		ptsf[0] = *(vu16*)MREG_TSF0;	// シーケンシャルアクセス不可
		ptsf[1] = *(vu16*)MREG_TSF1;
		ptsf[2] = *(vu16*)MREG_TSF2;
		ptsf[3] = *(vu16*)MREG_TSF3;
//		DbgPrint("{T:%04x%04x:%04x%04x}\r\n", ptsf[3], ptsf[2], ptsf[1], ptsf[0]);
		bp     = (u32)pWork->BeaconPeriod * 1024;
		lltsf /= bp;
		lltsf++;
		lltsf *= bp;
		*(vu16*)MREG_NEXT_TBTT_TSF3  = ptsf[3];
		*(vu16*)MREG_NEXT_TBTT_TSF2  = ptsf[2];
		*(vu16*)MREG_NEXT_TBTT_TSF1  = ptsf[1];
		*(vu16*)MREG_NEXT_TBTT_TSF0  = (u16)(ptsf[0] | 0x0001);
//		wlMan->Work.NextTbttTsf      = lltsf;
//		DbgPrint("{S:%04x%04x:%04x%04x}\r\n", *(vu16*)MREG_NEXT_TBTT_TSF3, *(vu16*)MREG_NEXT_TBTT_TSF2, *(vu16*)MREG_NEXT_TBTT_TSF1, *(vu16*)MREG_NEXT_TBTT_TSF0);

		// TBTT Enable
		*(vu16*)MREG_TSF_ENABLE  = 1;
		*(vu16*)MREG_TBTT_ENABLE = 1;

		// Set Work Param
		WSetStaState(STA_CLASS3);

		// Start Beacon
		StartBeaconFrame();

		// OPEN MP
		TxqOpen(TXQ_OPEN_MP);
		break;

	// ゲームモード(子機)
	case	WL_CMDLABEL_MODE_CHILD:
		*(vu16*)MREG_IMR        = 
			MISR_PRE_TBTT|MISR_TBTT|MISR_ACTEND|MISR_ACKCNT_OVF|MISR_CNT_OVF|MISR_TXERR|MISR_TXEND|MISR_RXCNTUP|MISR_RXEND|
			#if	(DEBUG)
			MISR_RF_WAKEUP|
			#endif
			0;
		if( wlMan->WlOperation & MAC_BUG_TXBUG_RXNOTPOLL )
		{
			*(vu16*)MREG_IMR |= (MISR_START_TX|MISR_START_RX);
		}
		#if	(DEBUG)
		*(vu16*)MREG_CNTUP_IMR  |= (RXCNTSTS_BUF_OVF_ERR | RXCNTSTS_MPDUP);
		#endif
		if( wlMan->WlOperation & MAC_BUG_TXBUG_RXNOTPOLL )
		{
			*(vu16*)MREG_CNTUP_IMR |= (RXCNTSTS_FCS_ERR | RXCNTSTS_FCS_OK | RXCNTSTS_BUF_OVF_ERR);
		}
		if( pWork->BSSID[0] & 0x001 )
		{
			*(vu16*)MREG_BUF_SELECT = BF_OTHER_BSSID_BEACON | BF_MP_NULLKEY | BF_MP_ACK | BF_OTHER_BSSID_MAN;
		}
		else
		{
			*(vu16*)MREG_BUF_SELECT = BF_OTHER_BSSID_BEACON | BF_MP_NULLKEY | BF_MP_ACK;
		}
		*(vu16*)MREG_DS_MASK     = TODS_FROMDS_CHILD;
		*(vu16*)MREG_CMD         = MACCMD_START;
		*(vu16*)MREG_TSF_ENABLE  = 1;
		*(vu16*)MREG_TBTT_ENABLE = 1;

		// Set Work Param
		WSetStaState(STA_CLASS1);
		break;

	// ホットスポットモード
	case	WL_CMDLABEL_MODE_HOTSPOT:
		#if	(EMU_MACREG)
		*(vu16*)MREG_ISR        = 0x0000;
		#else
		*(vu16*)MREG_ISR        = 0xFFFF;
		#endif
		*(vu16*)MREG_IMR        = 
			MISR_PRE_TBTT|MISR_TBTT|MISR_ACKCNT_OVF|MISR_CNT_OVF|MISR_TXERR|MISR_TXEND|MISR_RXCNTUP|MISR_RXEND|
			#if	(DEBUG)
//			MISR_START_TX | MISR_START_RX|
			MISR_RF_WAKEUP|
			#endif
			0;
		#if	(DEBUG)
		*(vu16*)MREG_CNTUP_IMR  |= (RXCNTSTS_BUF_OVF_ERR);
		#endif
		if( pWork->BSSID[0] & 0x001 )
		{
			*(vu16*)MREG_BUF_SELECT = BF_OTHER_BSSID_BEACON | BF_OTHER_BSSID_MAN;
		}
		else
		{
			*(vu16*)MREG_BUF_SELECT = BF_OTHER_BSSID_BEACON ;
		}
		*(vu16*)MREG_DS_MASK     = TODS_FROMDS_HOTSPOT;
		*(vu16*)MREG_CMD         = MACCMD_START;
		*(vu16*)MREG_TSF_ENABLE  = 1;
		*(vu16*)MREG_TBTT_ENABLE = 1;
		*(vu16*)MREG_MP_POWER_SEQ = 0;

		// Set Work Param
		WSetStaState(STA_CLASS1);
		break;

	// チャンネル測定モード
	case	WL_CMDLABEL_MODE_MEASCHAN:
		*(vu16*)MREG_IMR        = 0x0000;
		*(vu16*)MREG_CNTOVF_IMR = 0x0000;
		*(vu16*)MREG_CMD        = MACCMD_START;

		// Set Work Param
		WSetStaState(STA_CLASS1);
		break;
	}

	// Post-Common-Setting
	*(vu16*)MREG_MP_POWER_SEQ =   0;
	WDisableTmpttPowerSave();
	TxqOpen(TXQ_OPEN_MP);

	// Active
	if( pWork->PowerMgtMode == WL_CMDLABEL_PMG_PS )
	{
		WSetPowerState(PWRSTS_ACT);
	}

	WaitLoop_Rxpe();
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WStop
// Description: 動作停止関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WStop(void)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;

	// Timer Stop
	ClearPeriodicTimeOut();
	ClearTimeOut();

	// Pre-Common-Setting
	WSetStaState(STA_CLASS1);
	pWork->bUpdateGameInfo = FALSE;
	pWork->bSynchro        = 0;

	// MAC停止
	*(vu16*)MREG_IMR            = 0;
	*(vu16*)MREG_CMD            = 0;

	// レジスタクリア
	*(vu16*)MREG_TBTT_ENABLE    = 0;
	*(vu16*)MREG_TSF_ENABLE     = 0;
	*(vu16*)MREG_TXCONFIG       = 0;
	*(vu16*)MREG_RXCONFIG       = 0;

	switch(pWork->Mode)
	{
	// ゲームモード(親機)
	case	WL_CMDLABEL_MODE_PARENT:
		StopBeaconFrame();
		break;
/*
	// テストモード
	case	WL_CMDLABEL_MODE_TEST:
		break;

	// ゲームモード(子機)
	case	WL_CMDLABEL_MODE_CHILD:
		break;

	// ホットスポットモード
	case	WL_CMDLABEL_MODE_HOTSPOT:
		break;

	// チャンネル測定モード
	case	WL_CMDLABEL_MODE_MEASCHAN:
		break;
*/	}

	// Post-Common-Setting
	// All Close Queue
	TxqClose(0xFFFF);

	// All Reset Queue
	*(vu16*)MREG_TXQ_RESET = 0xFFFF;

	// Release HeapBuf
	DeleteAllTxFrames();
	ReleaseAllWlHeapBuf();
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DbgTerminateMac
// Description: MACを強制停止する
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/16/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#if	(DEBUG)
void WTerminateMac(u32 bFlag, char* pMsg, u32 line)
{
	#ifndef	ONLY_WL
	void SerialCmdTask(void);
	#endif
	u32	i;

	DbgPrint("[%s]\r\n\r\n",__func__);

	// MACステート表示
	DbgPrint("MAC State :");
	for( i = 0 ; i < 32 ; i++ )
	{
		DbgPrint(" %04X",*(vu16*)MREG_MAC_STATE);
	}
	DbgPuts("\r");

	if( (bFlag & TERMINATE_MAC_MACSTOP) && ((wlMan->WlDbgLevel & B_WL_DBG_MACSTOP) == 0) )
	{
		*(vu16*)MREG_CMD = 0;	// MAC停止
	}

	// MAC レジスタのスナップショット
	if( bFlag & TERMINATE_MAC_SNAPSHOT ) DumpMACRegister(0xFFFFFFFF,2);

	// シリアルのみ許可
	OS_EnableIrqMask(OS_IE_SIO);			// SIO割り込み許可

	if( bFlag & TERMINATE_MAC_SNAPSHOT )
	{
		// HeapBufのスナップショット
//		DispHeapBufMan();

		// TaskListのスナップショット
//		DispTaskQueueList();
	}

	// メッセージ表示
	DbgPrint("[MAC Terminated at line %u in %s]\r\n",line, pMsg);
	DbgPrint("[Only working 'SerialCmdTask']\r\n");

	// シリアルコマンドタスクのみ実行
	while(1)
	{
		#ifndef	ONLY_WL
		SerialCmdTask();
		#endif
	}
}
#endif	// DEBUG


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//              シリアルデバイス(BBP,RF,ROM) アクセス関数 
//                     (デバッグのみ使用?)
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: BBP_Read
// Description: ベースバンドレジスタの読み込み
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/05/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 BBP_Read(u32 adrs)
{
	// アクセスチェック
//	WaitLoop_BbpAccess();

	// アドレス リードコマンド設定
	*(vu16*)MREG_BBP_CMD = (u16)( SRLBBP_CMD_READ | (adrs * SRLDEV_CMD_ADRS) );

	// 読み込み待ち
	WaitLoop_BbpAccess();

	return (u32)(*(vu16*)MREG_BBP_RDAT);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: BBP_Write
// Description: ベースバンドレジスタの書き込み
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/05/2003  Seyama  Procedure created
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 BBP_Write( u32 adrs, u32 data )
{
	//
	#if	(DEBUG)
	if( wlMan->WlDbgLevel & B_WL_DBG_WRITE_DEV )
	{
		DispWriteDeviceData(0,adrs,data);
	}
	#endif

	// アクセスチェック
//	if( WaitLoop_BbpAccess() ) return -1;

	// データセット
	*(vu16*)MREG_BBP_WDAT = (u16)data;

	// アドレス ライトコマンド設定
	*(vu16*)MREG_BBP_CMD  = (u16)( SRLBBP_CMD_WRITE | (adrs * SRLDEV_CMD_ADRS) );

	// 書き込み待ち
	if( WaitLoop_BbpAccess() ) return -1;

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name:								
// Description: RF(PLL)レジスタの書き込み
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/08/2003  Seyama  Procedure created
// 12/12/2003  Seyama  汎用化
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void RF_Write( u32 data )
{
	//
	#if	(DEBUG)
	if( wlMan->WlDbgLevel & B_WL_DBG_WRITE_DEV )
	{
		DispWriteDeviceData(1,0,data);
	}
	#endif

	// アクセスチェック
//	WaitLoop_RfAccess();

	// データセット
	*(vu16*)MREG_RF_DAT = (u16)data;
	*(vu16*)MREG_RF_CMD = (u16)(data >> 16);

	// 書き込み待ち
	WaitLoop_RfAccess();
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name:								
// Description: RF(PLL)レジスタの読み込み
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/19/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 RF_Read( u32 data )
{
	RF_Write(data);

	return ((u32)*(vu16*)MREG_RF_CMD << 16) + (u32)*(vu16*)MREG_RF_DAT;
}



//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: APP_CalcBbpCRC
// Description: BBP初期値のCRC計算
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/27/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 CalcBbpCRC(void)
{
	u32	adrs,i,data;
	u16	crc;

	#if	(USE_FLASH)
	adrs = FLASH_ADRS(bbpInitRegs[0]);
	#else
	adrs = IRIS_EEPROM_ADRS(bbpRegs[0]);
	#endif
	data = 0;
	for( i = crc = 0 ; i < BBP_REG_SIZE ; adrs++,i++ )
	{
		#if	(USE_FLASH)
		FLASH_Read( adrs, 1, (u8*)&data );
		#else
		WLi_IrisReadEeprom( (u16*)adrs, (u16*)&data, 1 );
		#endif
		
		// 周波数トリマ設定をスキップ
		if( i == 1 ) data &= 0x0080;

		crc = calc_NextCRC( (u8)data, crc );
	}

	return crc;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CheckPllLock
// Description: PLLロック状態の検出
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 04/22/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 CheckPllLock(void)
{
	if( wlMan->Work.STA != STA_SHUTDOWN )
	{
		switch(wlMan->Rf.Id)
		{
		case	MDRF2958:
			{
				u32	bLock,reg,reg_rf,reg_if,reg_ld,dat;

				// LD読み込み準備
				bLock  = 0;
				reg_ld = 0x00800000 + (0x1F << 18);
				reg    = 0x00800000 + (0x1B << 18);
				dat    = RF_Read(reg) & 0x3FFFF;
				if(dat == 0x3FFFF) return TRUE;	// Read Only?
				reg    = (0x1B << 18) | (dat & (~0x01800)) | 0x20000;
				reg_if = reg | 0x01000;	// IF
				reg_rf = reg | 0x00800;	// RF

				RF_Write(reg_if);
				dat = RF_Read(reg_ld);
				if( (dat & (1<<17)) && ((dat & (1<<16))==0) )
				{
					bLock++;
				}

				RF_Write(reg_rf);
				dat = RF_Read(reg_ld);
				if( (dat & (1<<17)) && ((dat & (1<<16))==0) )
				{
					bLock++;
				}

				return bLock == 2;
			}
			break;
			
		case	MM3156:
			// Read reg at adrs 17
			return RF_Read(0x61100) & 1;
			break;

		default:
			#if	(DEBUG)
			DbgPrint("Not support Lock check\r\n");
			return TRUE;
			#endif
			break;
		}
	}

	return TRUE;
}


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                      デバイス初期化関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: ConfigDevice
// Description: デバイス設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 06/17/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WConfigDevice(void)
{
	LPRF_CONFIG	pRf = &wlMan->Rf;

	// RF情報保存
	MI_CpuClear16( pRf, sizeof(wlMan->Rf) );
	#if	(USE_FLASH)
	FLASH_Read( FLASH_ADRS(rfDeviceId)   , 1, (u8*)&pRf->Id      );
	FLASH_Read( FLASH_ADRS(rfBitWidth)   , 1, (u8*)&pRf->Bits    );
	FLASH_Read( FLASH_ADRS(rfInitRegNum) , 1, (u8*)&pRf->InitNum );
	FLASH_Read( FLASH_ADRS(rfDepChRegNum), 1, (u8*)&pRf->ChanNum );
	#else
	WLi_IrisReadEeprom( (u16*)IRIS_EEPROM_ADRS(rfId), (u16*)&pRf->Id, 1 );
	WLi_IrisReadEeprom( (u16*)IRIS_EEPROM_ADRS(rfBits), (u16*)&pRf->Bits, 1 );
	WLi_IrisReadEeprom( (u16*)IRIS_EEPROM_ADRS(rfInitNum_ChanNum), (u16*)&pRf->ChanNum, 1 );
	WLi_IrisReadEeprom( (u16*)IRIS_EEPROM_ADRS(rfInitNum)        , (u16*)&pRf->InitNum, 1 );
	pRf->InitNum  = (u32)(pRf->ChanNum >> 4) | (u32)(pRf->InitNum << 4);;
	pRf->ChanNum &= 0x0F;
	#endif
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: InitMac
// Description: Macレジスタの初期化
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/02/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void InitMac(void)
{
	u32	i;

#if	(EMU_MACREG)
	u16	*pSrc  = (u16*)MAC_REG_RBASE;
	u16	*pDest = (u16*)MAC_REG_BASE;

	// 初期値コピー
	for( i = 0 ; i < MAC_REG_SIZE ; i+=2 )
	{
		if( ((u32)pSrc != MREG_RDMA_PORT) &&
			((u32)pSrc != MREG_WDMA_PORT) )
		{
			*pDest = *pSrc;
		}

		pDest++;
		pSrc++;
	}
#endif

	DbgPuts("Init MAC\r");

	// MACレジスタの初期化
	for( i = 0 ; i < sizeof(macInitRegs)/sizeof(MAC_INIT_REGS) ; i++ )
	{
		*(vu16*)(MAC_REG_BASE + macInitRegs[i].adrs) = macInitRegs[i].value;
	}

//	// MACバグ対策[バグじゃない]
//	if( wlMan->WlOperation & MAC_BUG_DISABLE_MP_NAV )
//	{
//		*(vu16*)MREG_NAV_ENABLE |= NAV_IGNORE_KEYRESPONSE;
//	}

#if	(EMU_MACREG)
	*(vu16*)MREG_ISR        = 0x0000;
#endif
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: InitBaseBand
// Description: BaseBandレジスタの初期化
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/25/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void InitBaseBand(void)
{
	u32	i,data,eep_adrs;

	DbgPuts("Init BBP\r\n");

	// BBP IF 初期化
	*(vu16*)MREG_BBP_CFG = SDV_RF_CLK_4M | SDV_RF_ADD_CLK;

	// BBP 初期化
	#if	(USE_FLASH)
	eep_adrs = FLASH_ADRS(bbpInitRegs[0]);
	#else
	eep_adrs = IRIS_EEPROM_ADRS(bbpRegs[0]);
	#endif
	for( i = data = 0 ; i < BBP_REG_SIZE ; eep_adrs++,i++ )
	{
		#if	(USE_FLASH)
		FLASH_Read( eep_adrs, 1, (u8*)&data );
		#else
		WLi_IrisReadEeprom( (u16*)eep_adrs, (u16*)&data, 1 );
		#endif
		BBP_Write(i,data);
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: InitRF
// Description: RFレジスタの初期化
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/25/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void InitRF(void)
{
//	static const u16 MM3156SkipAdrs[] = { 0, 17, 18, 0xFF };
	u32	eep_adrs,num,reg,bytes,adrs,i,j;
	LPRF_CONFIG	pRf = &wlMan->Rf;
	#if	(USE_FLASH)
	u32	data;
	#endif

	// RF情報保存
//	DbgPrint("{%x}",IRIS_EEPROM_ADRS(rfId));
#if	(RF_ID == TESTRF)
	DbgPuts("No Initialize Test RF\r");
#else

	#if	(DEBUG)
	DbgPrint("Init RF for ");
	switch(wlMan->Rf.Id)
	{
	#if	(INCLUDE_BBP_ES1)
	case	MTMBBP_ES1:
		DbgPuts("MAX2822(BBP ES1)\r");
		break;
	#endif

	#ifdef	SDK_INCLUDE_MAX2822
	case	MAX2822:
		DbgPuts("MAX2822\r");
		break;
	#endif

	case	MDRF2958:
		DbgPuts("RF2958\r");
		break;

	case	MM3156:
		DbgPuts("MM3156\r");
		break;

	case	TESTRF:
		DbgPuts("Test RF(Do nothing)\r");
		break;

	case	0x00FF:
		DbgPuts("RF(Do nothing)\r");
		return;

	default:
		DbgPrint("Unknown RF Device[%u]\r\n",wlMan->Rf.Id);
		break;
	}
	#endif

	// Init MAC regs
	#if	(USE_FLASH)
	for( i = data = 0 ; i < sizeof(macTxRxRegAdrs)/2 ; i++ )
	{
		// 初期値読み込み
		FLASH_Read( FLASH_ADRS(macTxRxRegs[i]), 2, (u8*)&data );

		// 書き込み
//		if( macTxRxRegAdrs[i] == OFST_MREG_TMPTT_ACT_TIME )	data = 30;
//		if( macTxRxRegAdrs[i] == OFST_MREG_TBTT_ACT_TIME ) data = 300;
//		if( macTxRxRegAdrs[i] == OFST_MREG_RF_WAKEUP_TIME ) data = 0x101;
/*		{
			void FLASH_Write( u32 adrs, u32 size, u8* pBuf );
			data = 1000;
//			FLASH_Write( FLASH_ADRS(macTxRxRegs[i]), 2, (u8*)&data );
//			DbgPrint("[%04x=%04x]",macTxRxRegAdrs[i],data);
		}*/
//		Print("[MAC=%03x:%04x]\r\n",macTxRxRegAdrs[i],data);
		*(vu16*)(MAC_REG_BASE + macTxRxRegAdrs[i]) = data;
	}
	#else
	if( (pRf->Id >= MAX2822) && (pRf->Id <= MM3156) )
	{
		MAC_INIT_REGS*	pInitReg = (MAC_INIT_REGS*)&macTimingRegs[pRf->Id-1][0];

		for( i = 0 ; i < sizeof(macTimingRegs[0])/sizeof(MAC_INIT_REGS) ; i++ )
		{
			*(vu16*)(MAC_REG_BASE + pInitReg[i].adrs) = pInitReg[i].value;
		}
	}
	#endif

	#if	(DEBUG)
	if( pRf->Id != TESTRF )
	#endif
	{
		// RF-IF初期化
		reg  = SDV_RF_CLK_4M | (((u32)pRf->Bits >> 7) * SDV_RF_ADD_CLK);
//		wlMan->Rf.Bits &= 0x7F;
		reg |= pRf->Bits & 0x7F;
		*(vu16*)MREG_RF_CFG = (u16)reg;

		// RF 初期化
		#if	(USE_FLASH)
		eep_adrs = FLASH_ADRS(rfInit_channelDependData);
		#else
		eep_adrs = IRIS_EEPROM_ADRS(rfInit[0]);
		#endif
		bytes    = (u32)(((pRf->Bits & 0x7F)+7)/8);
		num      = pRf->InitNum;

		if( pRf->Id == MM3156 )
		{
			#if	(USE_FLASH)
			FLASH_Read( FLASH_ADRS(rfInit_channelDependData.MM3156Tbl.init[0])+pRf->InitNum, 1, (u8*)&pRf->BbpCnt );
			#else
			pRf->BbpCnt = 0;
			#endif

			for( i = j = 0 ; i < num ; i++,eep_adrs++ )
			{
				reg  = 0;
				#if	(USE_FLASH)
				FLASH_Read( eep_adrs, 1, (u8*)&reg );
				#else
				WLi_IrisReadEeprom( (u16*)eep_adrs, (u16*)&reg, 1 );
				#endif
				reg |= ((i<<8) + (5<<16));
//				DbgPrint("[%x]",reg);
				RF_Write(reg);
				#if	(0)
				#if	(DEBUG)
				if( (i != 0) && (i != 17) )
				{
					u32 regw,regr;

					regw = (reg & 0x0000FFFF) | (6<<16);
					regr = RF_Read(regw);

					if( (reg & 0x00FF) != (regr & 0x00FF) )
					{
						wlMan->Config.DiagResult |= WL_DIAG_ERR_RF_REG;
						DbgPrint("rf verify err(%x:%x)\r\n",reg,regr);
					}
				}
				#endif
				#endif
			}
		}
		else
		{
			for( reg = 0 ; num > 0 ; num--,eep_adrs+=bytes )
			{
				#if	(USE_FLASH)
				FLASH_Read( eep_adrs, bytes, (u8*)&reg );
				#else
				WLi_IrisReadEeprom( (u16*)eep_adrs, (u16*)&reg, bytes );
				#endif
				RF_Write(reg);
				if(pRf->Id == MDRF2958)
				{
					// 
					adrs = reg >> 18;
					if( adrs == 9 )
					{
						pRf->BkReg = reg & ~(0x1F<<10);
//						DbgPrint("[BkReg:%x]",reg);
					}
				}
				#if	(DEBUG)
				{
					u32 regw,regr;

					if(pRf->Id == MDRF2958)
					{
						regw = reg & 0xFFFC0000;
						regr = RF_Read(regw|0x800000) & 0x7FFFFF;

						if( reg != regr )
						{
							wlMan->Config.DiagResult |= WL_DIAG_ERR_RF_REG;
							DbgPrint("rf verify err(%x:%x)\r\n",reg,regr);
						}
					}
				}
				#endif
			}
		}
	}

#endif
}






//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                      アラーム関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: InitalizeAlarm
// Description:
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 03/01/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void InitializeAlarm(void)
{
	LPWL_MAN pWl = (LPWL_MAN)&wlMan->TaskMan;

	if( OS_IsAlarmAvailable() )
	{
		// アラームの初期化
		OS_CreateAlarm(&pWl->PeriodicAlarm);
		OS_CreateAlarm(&pWl->Alarm);
	}
	else
	{
		// アラームが使用できない
		pWl->Config.DiagResult |= WL_DIAG_ERR_ALARM;
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WWait
// Description: ウエイト
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 10/03/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static void TimeoutDummy( void* arg )
{
	u32	*flag = (u32*)arg;

	*flag = FALSE;
}
void WWait( u16 ms )
{
	WWaitus(ms*1000);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WWaitus
// Description: usウエイト
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/15/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WWaitus( u32 us )
{
	WaitLoop_Waitus(us,TimeoutDummy);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: SetupPeriodicTimeOut
// Description: 定期的に呼び出される関数の設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 03/11/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void SetupPeriodicTimeOut(u32 ms, void (*pFunc)(void*) )
{
	OSTick	startTime;

	// 停止
	OS_CancelAlarm(&wlMan->PeriodicAlarm);

	ms = OS_MilliSecondsToTicks(ms);

	// 開始
	startTime = OS_GetTick() + ms;
	OS_SetPeriodicAlarm(&wlMan->PeriodicAlarm, startTime, ms, pFunc, NULL);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: ClearPeriodicTimeOut
// Description: 定期的に呼び出される関数のクリア
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 03/11/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void ClearPeriodicTimeOut(void)
{
	// 停止
	OS_CancelAlarm(&wlMan->PeriodicAlarm);
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WIntervalTimer
// Description: 定期的に呼び出される関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/22/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WIntervalTimer(void* arg)
{
#pragma	unused(arg)
	LPWL_MAN pWl = (LPWL_MAN)&wlMan->TaskMan;

	// Power-Save動作テスト用
	#if	(DEBUG)	
	if( DBG_TEST_ON(TEST_WL_PS_1) )
	{
		// MACのレジスタ設定
		if(wlMan->Work.IntervalCount & 1)
		{
			DbgSetDDO(DDO_WL_PS,DDO_WL_PS_CHG_STATE);
			*(vu16*)MREG_SET_POWER = PWR_STS_ACTIVE;
		}
		else
		{
			DbgClrDDO(DDO_WL_PS,DDO_WL_PS_CHG_STATE);
			*(vu16*)MREG_SET_POWER = PWR_STS_SLEEP;
		}
	}
	#endif

	// カウンタ
	pWl->Work.IntervalCount++;

	// CAMテーブル更新
	AddTask( TASK_HIGH_PRIORITY, CAM_TIMER_TASK_ID );
	
	// APリスト更新
	AddTask( TASK_NORMAL_PRIORITY, UPDATE_APLIST_TASK_ID );

	// Defragテーブル更新
	AddTask( TASK_HIGH_PRIORITY, DEFRAG_TIMER_TASK_ID );

	// メッセージが溜まっているか？
	if( GetHeapBufCount(&pWl->HeapMan.ToWM) != 0 )
	{
		AddTask( TASK_NORMAL_PRIORITY, SEND_MSG_TASK_ID );
	}

	// Fatal Errが発生しているか？
	if( pWl->Work.FatalErr )
	{
		AddTask( TASK_NORMAL_PRIORITY, SEND_FATALERR_MSG_TASK_ID );
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: SetupTimeOut
// Description: タイムアウトの開始 [0-3997(AGB),2031(AGB)ms]
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/08/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void SetupTimeOut( u32 ms, void (*pFunc)(void*) )
{
	// Clear Timer
	OS_CancelAlarm(&wlMan->Alarm);

	OS_SetAlarm( &wlMan->Alarm, OS_MilliSecondsToTicks(ms), pFunc, NULL );
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: SetupUsTimeOut
// Description: マイクロ秒タイムアウトの開始 [0-(AGB),2031(AGB)ms]
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/08/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void SetupUsTimeOut( u32 us, void (*pFunc)(void* arg) )
{
	// Clear Timer
	OS_CancelAlarm(&wlMan->Alarm);

	OS_SetAlarm( &wlMan->Alarm, OS_MicroSecondsToTicks(us), pFunc, NULL );
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: ClearTimeOut
// Description: タイムアウトの停止
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/10/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void ClearTimeOut(void)
{
	// この関数を呼び出す前に
	// タイムアウトが発生する可能性あり
	OS_CancelAlarm(&wlMan->Alarm);
}







//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                         DMA 関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DMA_Read
// Description: リードDMAコピー
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/09/2003  Seyama  Procedure created
// 10/16/2003  Seyama  非DMA時にリングバッファ対応
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void DMA_Read(void* destAdrs, void* srcAdrs, u32 length)
{
#ifdef	SDK_CPU_COPY_WL
	u32	count = ((length + 1) / 2) * 2;
	u32	dst = (u32)destAdrs;
	u32	src = (u32)srcAdrs;
	u32		cpy1,cpy2;

	// リング？
	if( ((u32)src + count) > (MAC_MEM_BASE + MBUF_MAC_RX_END) )
	{
		cpy1 = ((MAC_MEM_BASE + MBUF_MAC_RX_END) - (u32)src);
		cpy2 = count - cpy1;
	}
	else
	{
		cpy1 = count;
		cpy2 = 0;
	}

	// コピー(シーケンシャルアクセス不可)
	//for( i = 0 ; i < cpy1 ; i++ ) *dst++ = *src++;
	MI_CpuCopy16( (void*)src, (void*)dst, cpy1 );
	if( cpy2 != 0 )
	{
		src  = src + cpy1 - wlMan->Work.Ofst.RxBuf.Size;
		dst += cpy1;
		MI_CpuCopy16( (void*)src, (void*)dst, cpy2 );
		//for( i = 0 ; i < cpy2 ; i++ ) *dst++ = *src++;
	}

#else
	u32	count = (length + 1) / 2;
	u32	dmaCnt,cpyCnt;
	OSIrqMask BkIe;

    vu32* p = (vu32*)( (u32)REG_DMA0SAD_ADDR + WLLIB_DMA_CHANNEL * 12 );

	for( cpyCnt = 0 ; cpyCnt < count ; cpyCnt += dmaCnt )
	{
		// DMAサイズ設定
		dmaCnt = count - cpyCnt;
		if( dmaCnt > wlMan->DmaMaxCount ) dmaCnt = wlMan->DmaMaxCount;

		// 割り込み禁止
		BkIe = OS_DisableIrqMask(WLLIB_DMA_MASK);

		// MAC DMA設定
		*(vu16*)MREG_RDMA_STR = (u32)srcAdrs;

		// NITRO DMA設定
		*p      = (vu32)(MREG_RDMA_PORT);
		*(p+1)  = (vu32)(destAdrs);
		*(p+2)  = (vu32)(DMA_ENABLE | DMA_TIMMING_IMM | DMA_SRC_FIX | DMA_DEST_INC | DMA_16BIT_BUS | dmaCnt);

		// 割り込み許可
		OS_EnableIrqMask(BkIe);

		// 次の転送元を計算
		destAdrs = (void*)( (u32)destAdrs + dmaCnt*2 );
		srcAdrs  = (void*)( (u32)srcAdrs  + dmaCnt*2 );
		if( (u32)srcAdrs >= (MAC_MEM_BASE + MBUF_MAC_RX_END) )
		{
			srcAdrs = (void*)( (u32)srcAdrs - wlMan->Work.Ofst.RxBuf.Size );
		}
	}
#endif
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DMA_WriteCore
// Description: ライト分割DMAコピー
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/02/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void DMA_WriteCore(void* destAdrs, void* srcAdrs, u32 count )
{
#ifdef	SDK_CPU_COPY_WL
//	u16*	dst = (u16*)destAdrs;
//	u16*	src = (u16*)srcAdrs;
//	u32		i;

	// コピー(シーケンシャルアクセス不可)
	//for( i = 0 ; i < count ; i++ ) *dst++ = *src++;
	MI_CpuCopy16( srcAdrs, destAdrs, count * 2 );

#else
	u32	dmaCnt,cpyCnt;
	OSIrqMask BkIe;

    vu32* p = (vu32*)( (u32)REG_DMA0SAD_ADDR + WLLIB_DMA_CHANNEL * 12 );

	// 割り込み禁止
	BkIe = OS_DisableIrqMask(WLLIB_DMA_MASK);

	for( cpyCnt = 0 ; cpyCnt < count ; cpyCnt += dmaCnt )
	{
		// DMAサイズ設定
		dmaCnt = count - cpyCnt;
		if( dmaCnt > wlMan->DmaMaxCount ) dmaCnt = wlMan->DmaMaxCount;

		// MAC DMA設定
		*(vu16*)MREG_WDMA_STR  = (u32)destAdrs;

		// NITRO DMA設定
		*p      = (vu32)srcAdrs;
	    *(p+1)  = (vu32)(MREG_WDMA_PORT);
		*(p+2)  = (vu32)(DMA_ENABLE | DMA_TIMMING_IMM | DMA_SRC_INC | DMA_DEST_FIX | DMA_16BIT_BUS | dmaCnt);

		// 次の転送元を計算
		srcAdrs  = (void*)( (u32)srcAdrs  + dmaCnt*2 );
		destAdrs = (void*)( (u32)destAdrs + dmaCnt*2 );
	}

	// 割り込み許可
	OS_EnableIrqMask(BkIe);
#endif
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DMA_Write
// Description: ライトDMAコピー
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/09/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void DMA_Write(void* destAdrs, void* srcAdrs, u32 length)
{
	DMA_WriteCore(destAdrs,srcAdrs,(length + 1) / 2);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DMA_WriteHeaderData
// Description: ライトDMAコピー2
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 06/21/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void DMA_WriteHeaderData(LPTXFRM_MAC destAdrs, LPMAC_HEADER header, u8* data, u32 length)
{
	// ヘッダコピー
	DMA_WriteCore( destAdrs, header, (sizeof(MAC_HEADER) + sizeof(DATA_HEADER)) / 2 );

	// データコピー
	if( length != 0 )
	{
		destAdrs = (LPTXFRM_MAC)( (u32)destAdrs + sizeof(MAC_HEADER) + sizeof(DATA_HEADER) );
		DMA_WriteCore( destAdrs, data, (length + 1) / 2 );
	}
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: DMA_WepWriteHeaderData
// Description: 暗号ライトDMAコピー2
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 06/21/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void DMA_WepWriteHeaderData(LPTXFRM_MAC destAdrs, LPMAC_HEADER header, u8* data, u32 length)
{
	// ヘッダコピー
	DMA_WriteCore( destAdrs, header, (sizeof(MAC_HEADER) + sizeof(DATA_HEADER)) / 2 );

	// データコピー
	if( length != 0 )
	{
		destAdrs = (LPTXFRM_MAC)( (u32)destAdrs + sizeof(MAC_HEADER) + sizeof(DATA_HEADER) + 4 );	// 4=IV
		DMA_WriteCore( destAdrs, data, (length + 1) / 2 );
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WLLIB_DmaCopy32
// Description: メモリからメモリへのDMA
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/23/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
#ifndef	SDK_CPU_COPY_WL
void WLLIB_DmaCopy32( u32 src, u32 dst, u32 length )
{
	u32	cpyLen,dmaLen;

	length = (length + 3) / 4;

	for( cpyLen = 0 ; cpyLen < length ; cpyLen += dmaLen )
	{
		// DMAサイズ設定
		dmaLen = length - cpyLen;
		if( dmaLen > wlMan->DmaMaxCount/2 ) dmaLen = wlMan->DmaMaxCount/2;

		// Copy
		MI_DmaCopy32( WLLIB_DMA_CHANNEL, (void*)src, (void*)dst, dmaLen*4 );

		// 次のアドレス設定
		src += (dmaLen*4);
		dst += (dmaLen*4);
	}
}
#endif
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WLLIB_DmaCopy16
// Description: メモリからメモリへのDMA
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/23/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
#ifndef	SDK_CPU_COPY_WL
void WLLIB_DmaCopy16( u32 src, u32 dst, u32 length )
{
	u32	cpyLen,dmaLen;

	length = (length + 1) /2;

	for( cpyLen = 0 ; cpyLen < length ; cpyLen += dmaLen )
	{
		// DMAサイズ設定
		dmaLen = length - cpyLen;
		if( dmaLen > wlMan->DmaMaxCount ) dmaLen = wlMan->DmaMaxCount;

		// Copy
		MI_DmaCopy16( WLLIB_DMA_CHANNEL, (void*)src, (void*)dst, dmaLen*2 );

		// 次のアドレス設定
		src += (dmaLen*2);
		dst += (dmaLen*2);
	}
}
#endif
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WLLIB_DmaClear32
// Description: メモリクリアDMA
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/23/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
#ifndef	SDK_CPU_COPY_WL
void WLLIB_DmaClear32( u32 dst, u32 length )
{
	u32	clrLen,dmaLen;

	length = (length + 3) / 4;

	for( clrLen = 0 ; clrLen < length ; clrLen += dmaLen )
	{
		// DMAサイズ設定
		dmaLen = length - clrLen;
		if( dmaLen > wlMan->DmaMaxCount/2 ) dmaLen = wlMan->DmaMaxCount/2;

		// Copy
		MI_DmaClear32( WLLIB_DMA_CHANNEL, (void*)dst, dmaLen*4 );

		// 次のアドレス設定
		dst += (dmaLen*4);
	}
}
#endif
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WLLIB_DmaClear16
// Description: メモリクリアDMA
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/23/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	SDK_SMALL_BUILD_WL
#ifndef	SDK_CPU_COPY_WL
void WLLIB_DmaClear16( u32 dst, u32 length )
{
	u32	clrLen,dmaLen;

	length = (length + 1) / 2;

	for( clrLen = 0 ; clrLen < length ; clrLen += dmaLen )
	{
		// DMAサイズ設定
		dmaLen = length - clrLen;
		if( dmaLen > wlMan->DmaMaxCount ) dmaLen = wlMan->DmaMaxCount;

		// Copy
		MI_DmaClear16( WLLIB_DMA_CHANNEL, (void*)dst, dmaLen*2 );

		// 次のアドレス設定
		dst += (dmaLen*2);
	}
}
#endif
#endif


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                       バイトアクセス 関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WL_WriteByte
// Description: バイト書き込み関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 06/11/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WL_WriteByte( void *p, u8 data )
{
	/* nioufw: older form (byte pointer moved back to the aligned halfword) */
	u8	*pBuf = (u8*)p;

	if( (u32)pBuf & 1 )
	{
		pBuf--;
		*(u16*)pBuf = (u16)((*(u16*)pBuf & 0x00FF) | (data << 8));
	}
	else *(u16*)pBuf = (u16)((*(u16*)pBuf & 0xFF00) | (data & 0x00FF));
}
/*
void WL_WriteByte( u8* pBuf, u32 data )
{
	u16*	pBuf2 = (u16*)((u32)pBuf & 0xFFFFFFFE);
	u16		shift = (u16)(8 * ((u32)pBuf & 1));
	u32		data2;

	data2 = (u32)(*pBuf2 & (0xFF00 >> shift));
	data  = (u32)(data << shift);

	*pBuf2 = (u16)(data2 | data);
}
*/
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WL_ReadByte
// Description: バイト読み込み関数
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 06/11/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u8 WL_ReadByte( void *p )
{
	u16	data;

	ReadByte(p,data);

	return (u8)data;
}






//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                         EEPROM 関数 (最終版削除)
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
#if	(USE_FLASH==0)
//#ifdef	ONLY_WL
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WLi_WLi_IrisReadEeprom
// Description: 
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/11/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 WLi_IrisReadEeprom( u16* eep_src, u16* dst, u32 hw_size )
{
	u8* pDest = (u8*)dst;
	u32	adrs  = (u32)eep_src;
	u32	r;

	for( ; hw_size > 0 ; hw_size-- )
	{
		r = WLi_EEPROM_Read(adrs/2);
		if( r == 0xFFFFFFFF )
		{
			return EEPROM_ERR;	// Access Error
		}
		if( adrs & 1 ) r >>= 8;

		WL_WriteByte(pDest,r);
		pDest++;
		adrs++;
	}

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WLi_EEPROM_Read
// Description: EEPROMの読み出し
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/08/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 WLi_EEPROM_Read(u32 adrs)
{
	u32 i = 0;

	// アクセスチェック
	while( *(vu16*)MREG_ROM_STS & SRLDEV_STS_BUSY )
	{
		if( i++ > 10000 )
		{
			DbgPuts("Check ROM Timeout\r");
			return -1;
		}
	}

	// アドレス リードコマンド設定
	*(vu16*)MREG_ROM_CMD = (u16)( SRLROM_CMD_READ | (adrs * SRLDEV_CMD_ADRS) );

	// 読み込み待ち
	i = 0;
	while( *(vu16*)MREG_ROM_STS & SRLDEV_STS_BUSY )
	{
		if( i++ > 10000 )
		{
			DbgPuts("Read ROM Timeout\r");
			return -1;
		}
	}

	return (u32)(*(vu16*)MREG_ROM_RDAT);
}
//#endif	// ONLY_WL
#endif	// USE_FLASH==0





//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                         擬似乱数 関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RND_Init
// Description: 乱数式初期化
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 11/29/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void RND_init( u32 a, u32 b )
{
	LPRAND_CTRL	pRand = &wlMan->Rand;

	pRand->a = (u16)( (a & 0xFFF8) + 5 );
	pRand->b = (u16)( b | 1 );
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RND_Seed
// Description: 乱数種設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 11/29/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void RND_seed( u32 seed )
{
	wlMan->Rand.seed = (u16)seed;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RND_rand
// Description: 乱数生成
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 11/29/2003  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u16 RND_rand(void)
{
	LPRAND_CTRL	pRand = &wlMan->Rand;

	pRand->seed = (u16)((u32)pRand->seed * (u32)pRand->a + (u32)pRand->b);

	return pRand->seed;
}




//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                         任天堂CRC 関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

/**********************************************************************
 * CRC-ANSI( CRC-16)
 **********************************************************************/
static const u16 crc16_table[16] = {
    0x0000, 0xCC01, 0xD801, 0x1400,
    0xF001, 0x3C00, 0x2800, 0xE401,
    0xA001, 0x6C00, 0x7800, 0xB401,
    0x5000, 0x9C01, 0x8801, 0x4400
};
/*
u16 calc_CRC( u8* data, u16 len)
{
    u16 r1, total;
    
    total = 0;
    while( len-- > 0) {
        //下位4bit
        r1 = crc16_table[ total & 0xf];
        total = (total >> 4) & 0x0FFF;
		total = (u16)(total ^ r1 ^ crc16_table[ *data & 0xf]);

		//上位4bit
		r1 = crc16_table[ total & 0xf];
		total = (total >> 4) & 0x0fff;
		total = total ^ r1 ^ crc16_table[ (*data >> 4) & 0xf];

		//次のバイトへ
		data++;
	}
	return total;
}
*/
u16 calc_NextCRC( u8 data, u16 total)
{
    u16 r1;

    /*下位4bit*/
    r1 = crc16_table[ total & 0xf];
    total = (total >> 4) & 0x0FFF;
	total = total ^ r1 ^ crc16_table[ data & 0xf];

	/*上位4bit*/
	r1 = crc16_table[ total & 0xf];
	total = (total >> 4) & 0x0fff;
	total = total ^ r1 ^ crc16_table[ (data >> 4) & 0xf];

	return total;
}











//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                    MAC送信バッファ破壊検出 関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CheckTxBufIdAfterFrame
// Description: 送信フレームの後ろにあるIDのチェック
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 01/21/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#if	(DEBUG)
static u32 WCheckTxBufIdAfterFrame( LPTXQ pTxq )
{
	u16*	pId;

	if( pTxq->InCount != 0 )
	{
		pId = (u16*)( ((u32)&pTxq->pMacFrm->Dot11Header + pTxq->pMacFrm->MacHeader.Tx.MPDU - 1) & 0xFFFFFFFC);
		if( (pId[0] != DESTROY_TXBUF_ID0) || (pId[1] != DESTROY_TXBUF_ID1) )
		{
			pId[0] = DESTROY_TXBUF_ID0;
			pId[1] = DESTROY_TXBUF_ID1;

			wlMan->Work.TxBufErrCount++;
			return 1;
		}
	}

	return 0;
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CheckTxBufIdBeforeFrame
// Description: 送信フレームの前にあるIDのチェック
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 01/21/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static u32 WCheckTxBufIdBeforeFrame( LPTXQ pTxq )
{
	u16*	pId;

	pId = (u16*)((u32)pTxq->pMacFrm - 4);
	if( (pId[0] != DESTROY_TXBUF_ID0) || (pId[1] != DESTROY_TXBUF_ID1) )
	{
		// Init Length & ID
		DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_DESTROY_TXBUF);
		
		pTxq->pMacFrm->MacHeader.Tx.MPDU = 1;

		pId[0] = DESTROY_TXBUF_ID0;
		pId[1] = DESTROY_TXBUF_ID1;

		pId    = (u16*)&pTxq->pMacFrm->Dot11Header;
		pId[0] = DESTROY_TXBUF_ID0;
		pId[1] = DESTROY_TXBUF_ID1;

		DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_DESTROY_TXBUF);

		wlMan->Work.TxBufErrCount++;

		return 1;
	}

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: WaitMacStop
// Description: MAC停止待ち
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 01/22/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static void WaitMacStop(void)
{
	u32	i,state;

	// 停止
	*(vu16*)MREG_CMD = 0;

//	DbgSetDDO(DDO_WL_MAC,DDO_WL_MAC_RESTORE_TXBUF);

	// 停止待ち
	for( i = 16 ; i > 0 ; i-- )
	{
		state = *(vu16*)MREG_MAC_STATE;
		if( (state == MAC_STATE_STANDBY) || (state == MAC_STATE_SLEEP) ) break;

		DbgPrint("[W:%x]",*(vu16*)MREG_MAC_STATE);
	}

	if( i == 0 )
	{
		DbgPrint("MAC STOP TIMEOUT!!\r\n");
	}

//	DbgClrDDO(DDO_WL_MAC,DDO_WL_MAC_RESTORE_TXBUF);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: RestoreTxFrame
// Description: 送信フレームの復帰
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 01/22/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static void RestoreTxFrame( LPTXQ pTxq )
{
	// フラグチェック
	if( pTxq->Busy )
	{
		// MACを停止
		WaitMacStop();

		// 復帰
		CopyTxFrmToMacBuf(pTxq->pMacFrm,(WlMaDataReq*)CalcReqAdrsFromFrame(pTxq->pFrm));

		// Msg
		DbgPrint("Restore TxFrame\r\n");

		wlMan->Work.TxBufResCount++;
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CheckTxBufId
// Description: 送信バッファのIDのチェック
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 01/21/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void WCheckTxBuf(void)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	LPTX_CTRL	pTxCtrl = &wlMan->TxCtrl;
	#if	(DEBUG)
	u16*	pId;
	#endif

	#if	(DEBUG)
	if( WCheckTxBufIdAfterFrame(&pTxCtrl->Beacon) )
	{
		DbgPrint("Destroyed ID after beacon\r\n");
	}

	if( WCheckTxBufIdAfterFrame(&pTxCtrl->Mp) )
	{
		DbgPrint("Destroyed ID after MP\r\n");
	}

	if( WCheckTxBufIdAfterFrame(&pTxCtrl->Key[0]) )
	{
		DbgPrint("Destroyed ID after Key[0]\r\n");
	}

	if( WCheckTxBufIdAfterFrame(&pTxCtrl->Key[1]) )
	{
		DbgPrint("Destroyed ID after Key[1]\r\n");
	}

	if( WCheckTxBufIdAfterFrame(&pTxCtrl->Txq[0]) )
	{
		DbgPrint("Destroyed ID after Txq[0]\r\n");
	}

	if( WCheckTxBufIdAfterFrame(&pTxCtrl->Txq[1]) )
	{
		DbgPrint("Destroyed ID after Txq[1]\r\n");
	}

	if( WCheckTxBufIdAfterFrame(&pTxCtrl->Txq[2]) )
	{
		DbgPrint("Destroyed ID after Txq[2]\r\n");
	}
	#endif	// DEBUG

	switch(wlMan->Work.Mode)
	{
	case	WL_CMDLABEL_MODE_PARENT:
		if( WCheckTxBufIdBeforeFrame(&pTxCtrl->Beacon) )
		{
			// MACを停止
			WaitMacStop();

			// Beaconフレームの復帰
			MakeBeaconFrame();

			// Msg
			DbgPrint("Restore Beacon frame\r\n");
			DbgPrint("Maybe destroyed Beacon frame\r\n");
		}
		if( WCheckTxBufIdBeforeFrame(&pTxCtrl->Txq[2]) )
		{
			// Msg
			DbgPrint("Maybe destroyed Txq[2] frame\r\n");

			// Txq[2]フレームの復帰
			RestoreTxFrame(&pTxCtrl->Txq[2]);
		}
		break;

	case	WL_CMDLABEL_MODE_CHILD:
		if( WCheckTxBufIdBeforeFrame(&pTxCtrl->Key[1]) )
		{
			// Msg
			DbgPrint("Maybe destroyed Key[1] frame\r\n");

			// Txq[2]フレームの復帰
			//RestoreTxFrame(&pTxCtrl->Key[1]);
		}
		if( WCheckTxBufIdBeforeFrame(&pTxCtrl->Txq[2]) )
		{
			// Msg
			DbgPrint("Maybe destroyed Txq[2] frame\r\n");

			// Txq[2]フレームの復帰(Ps-Poll)
			// フラグチェック
			if( pTxCtrl->Txq[2].Busy )
			{
				// MACを停止
				WaitMacStop();
			}

			// 復帰
			MakePsPollFrame(pWork->AID);

			// Msg
			DbgPrint("Restore PsPoll Frame\r\n");

			pWork->TxBufResCount++;
		}
		break;

	case	WL_CMDLABEL_MODE_HOTSPOT:
		break;
	}

	// 各モード共通
	if( WCheckTxBufIdBeforeFrame(&pTxCtrl->Txq[1]) )
	{
		// Msg
		DbgPrint("Maybe destroyed Txq[1] frame\r\n");

		// Txq[1]フレームの復帰
		RestoreTxFrame(&pTxCtrl->Txq[1]);
	}
	if( WCheckTxBufIdBeforeFrame(&pTxCtrl->Txq[0]) )
	{
		// Msg
		DbgPrint("Maybe destroyed Txq[0] frame\r\n");

		// Txq[0]フレームの復帰
		RestoreTxFrame(&pTxCtrl->Txq[0]);
	}

	// 受信バッファの確認
	// カレントずれが起きているので強制的に受信バッファはクリアされる
	#if	(DEBUG)
	pId = (u16*)( (MAC_MEM_BASE & 0xFFFF0000) + (*(vu16*)MREG_RXBUF_STR) - 4 );
	if( (pId[0] != DESTROY_TXBUF_ID0) || (pId[1] != DESTROY_TXBUF_ID1) )
	{
		pId[0] = DESTROY_TXBUF_ID0;
		pId[1] = DESTROY_TXBUF_ID1;

		DbgPrint("Maybe destroyed RxBuf\r\n");
	}
	#endif

	// MACが停止している場合はONにする
	if( *(vu16*)MREG_CMD == 0 )
	{
		*(vu16*)MREG_CMD = 1;
	}
}




//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                  致命的エラー発生処理関数
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: SetFatalErr
// Description: エラー情報の設定
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/23/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void SetFatalErr(u32 errCode)
{
	u32 x;

	// 割り込み禁止
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	// エラー設定
	wlMan->Work.FatalErr |= errCode;

	// 割り込み許可
//	OS_RestoreInterrupts(x);
	OS_EnableIrqMask(x);

	DbgPrint("Fatal Err(%04x)\r\n",errCode);
	ASSERT(TRUE);

	// 通知タスク登録
	AddTask( TASK_NORMAL_PRIORITY, SEND_FATALERR_MSG_TASK_ID );
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: SendFatalErrTask
// Description: エラー情報をWMに通知する		(SEND_FATALERR_MSG_TASK_ID)
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/23/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void SendFatalErrMsgTask(void)
{
	LPWORK_PARAM	pWork   = &wlMan->Work;
	WlMaFatalErrInd*	pInd;
	u32	x;

	if( pWork->FatalErr == 0 ) return;

	// エラーメッセージ用メモリ確保
	pInd = (WlMaFatalErrInd*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, sizeof(WlMaFatalErrInd) );
	if( (u32)pInd == HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		//SetFatalErr(WL_FATAL_ERR_NOT_ENOUGH_MEMORY);
		//DbgPuts("FatalErr Ind buf err\r");
		return;
	}

	// ヘッダ作成
	pInd->header.code    = WL_CMDCODE_MA_FATAL_ERR_IND;
	pInd->header.length  = CalcIndMsgLength(WlMaFatalErrInd);

	// 割り込み禁止
	x = OS_DisableIrqMask(OS_IE_WIRELESS);

	// 内容作成
	pInd->errCode        = pWork->FatalErr;
	pWork->FatalErr      = 0;

	// 割り込み許可
//	OS_RestoreInterrupts(x);
	OS_EnableIrqMask(x);

	// MA-FatalErr.Indicateの発行
	SendMessageToWmDirect( &wlMan->HeapMan.TmpBuf, pInd );
}


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                  BBP、RFレジスタ確認関数 
//
#if	(BBP_RF_REGCHK)
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: CheckBbpRfRegs
// Description: BBP、RFレジスタ確認
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 09/21/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
static const u16 BBPDiagSkipAdrsRelease[] = {
// New-BBP
	 0,  9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 20, 21, 22, 23, 24, 
	25, 26, 39, 77, 93, 94, 95, 96, 97, 100, 102, 0 };

u32 CheckBbpRfRegs(u16* p);
u32 CheckBbpRfRegs(u16* p)
{
	#if	(USE_FLASH)
	u32		bbpErrCnt,rfErrCnt;
	u32		i,k,data,eep_adrs,rd,reg,regr,regw;
	u16*	pBuf = &p[1];
	u16*	pBbpCnt = p;
	u16*	pRfCnt;

	// BBP 確認
	eep_adrs = FLASH_ADRS(bbpInitRegs[0]);
	for( bbpErrCnt = i = k = data = 0 ; i < BBP_REG_SIZE ; eep_adrs++,i++ )
	{
		// Read Only?
		if( i == BBPDiagSkipAdrsRelease[k] )
		{
			k++;
			continue;
		}
		else if( i == 30 )
		{
			FLASH_Read( FLASH_ADRS(rfInit_channelDependData.RF2958Tbl.ch_PwrBB[wlMan->Work.CurrChannel-1]), 1, (u8*)&data );
		}
		else
		{
			FLASH_Read( eep_adrs, 1, (u8*)&data );
		}
		rd = BBP_Read(i);

		if( data != rd )
		{
			bbpErrCnt++;
			*pBuf++ = i;
			*pBuf++ = data;
			*pBuf++ = rd;
			DbgPrint("BBP err %02x = %02x -> %02x\r\n", i, data, rd);
		}
	}
	pRfCnt  = pBuf++;

	// RF確認
	eep_adrs = FLASH_ADRS(rfInit_channelDependData);
	for( rfErrCnt = reg = i = 0 ; i < wlMan->Rf.InitNum ; i++,eep_adrs+=3 )
	{
		if( i == 2 )
		{
			FLASH_Read( FLASH_ADRS(rfInit_channelDependData.RF2958Tbl.ch_Reg[wlMan->Work.CurrChannel-1][0]), 3, (u8*)&reg );
		}
		else if( i == 3 )
		{
			FLASH_Read( FLASH_ADRS(rfInit_channelDependData.RF2958Tbl.ch_Reg[wlMan->Work.CurrChannel-1][3]), 3, (u8*)&reg );
		}
		else
		{
			FLASH_Read( eep_adrs, 3, (u8*)&reg );
		}

		regw = reg & 0xFFFC0000;
		regr = RF_Read(regw|0x800000) & 0x7FFFFF;

		if( reg != regr )
		{
			rfErrCnt++;
			*pBuf++ = (u16)reg;
			*pBuf++ = (u16)(reg >> 16);
			*pBuf++ = (u16)regr;
			*pBuf++ = (u16)(regr >> 16);
			DbgPrint("rf verify err(%x:%x)\r\n",reg,regr);
		}
	}

	// エラー発生時はカウントを書き込む
	if( (bbpErrCnt + rfErrCnt) != 0 )
	{
		*pBbpCnt = bbpErrCnt;
		*pRfCnt  = rfErrCnt;
	}

	return bbpErrCnt + rfErrCnt;
	#else
#pragma	unused(p)
	return 0;
	#endif
}
#endif


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                          WL終了関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: TerminateWlTask
// Description: WL終了タスク					(TERMINATE_WL_TASK_ID)
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 11/09/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void TerminateWlTask(void)
{
	DbgPrint("TerminateWlTask\r\n");

	// すべてのコマンド受け入れ中止
	wlMan->Config.DiagResult |= 0x8000;

	if( wlMan->Work.STA != STA_SHUTDOWN )
	{
		// 無線停止
		WStop();

		if( wlMan->MLME.State != MLME_STATE_IDLE )
		{
			// ステートクリア
			wlMan->MLME.State = MLME_STATE_IDLE;

			// Confirm発行
			wlMan->MLME.pCfm.Cfm->resultCode = WL_CMDRES_REFUSE;
			IssueMlmeConfirm();
		}

		// モジュール停止
		WShutdown();
	}

	while( DeleteTask( TASK_LOW_PRIORITY ) != TASK_LAST ) {}
	AddTask( TASK_LOW_PRIORITY, RELEASE_WL_TASK_ID );
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: ReleaseWlTask
// Description: WL開放タスク					(RELEASE_WL_TASK_ID)
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 11/09/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void ReleaseWlTask(void)
{
	LPHEAP_MAN	pHeapMan = &wlMan->HeapMan;

	DbgPrint("ReleaseWlTask\r\n");

	// 割り込み開放
	ReleaseIntr();

	// Flashメモリ開放
	ReleaseHeapBuf( &pHeapMan->TmpBuf, (void*)((u32)wlMan->pFlashImg - WL_RSV*2) );

	// GameInfo領域の開放
	ReleaseHeapBuf( &pHeapMan->TmpBuf, (void*)((u32)wlMan->Work.GameInfoAdrs - WL_RSV*2) );

	// ロック解除
	#ifdef	SDK_TEG
	OS_UnLockCartridge(wlMan->lockID);
	wlMan->bUnLocked = TRUE;
	#endif

	// スレッドの終了
	OS_ExitThread();
}
