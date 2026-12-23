//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: EEPROM 定義ファイル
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
//  DATE:       NAME:   WHAT CHANGED:
//  10/01/2003	Seyama	first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__EEPROM_H_
#define	__EEPROM_H_

#include "WmParam.h"


//--------------------------
//  WM用領域
//--------------------------
typedef	struct
{
	WmParam		wmParam;

	u32	HostDbgLevel;
	u32	WmDbgLevel;
	u32	WlDbgLevel;
	u32	NetDbgLevel;
	u16	ddoDbgLevel;
	u16	testDbgLevel;
} WmTemp;

//--------------------------
//  アプリ用領域
//--------------------------
typedef	struct
{
	u32	srcIpAdrs;
	u32	subnetMask;
	u32	gateway;
	u32	destIpAdrs;

	u8	bps;

	u8	rsv[0x1C - 17];
} AppTemp;	// サイズは0x1Cにすること

//--------------------------
//  送信パワー設定構造体
//--------------------------
typedef	struct
{
	u8	_10dBm;
	u8	_0dBm;
} TxPwrRegs;

//--------------------------
//  EEPROM領域構造体
//--------------------------
typedef	struct
{
	// BBPレジスタ初期値
	u8	bbpRegs[106];
	
	// 送信パワー設定値
	u8	txPwrRegs[14];

	// RFレジスタ初期値
	u8	rfId;
	u8	rfBits;
	u8	rfInitNum_ChanNum;
	u8	rfInitNum;

	u8	rfInit[EEPROM_RFINIT_SIZE];

	// 予約(位置合わせ)
	u8	rsv4[16];

	//  固定値
	//  固定変数領域
	u16	irisMacAdrs[3];
	u8	serialNumber[16];
	u16	enableChannel;

	// WM テンポラリ変数
	WmTemp	wmTemp;

	// WL 動作規定変数
	u16	wlOperation;
	u16	pad;

	// アプリ テンポラリ変数
	AppTemp	appTemp;

	// 予約
	u8	reserved0[1];

	// バージョン情報
	u8	rf_version;
	u8	version;
	u8	bbp_version;
} Eeprom;


//--------------------------
// アドレス取得マクロ
//--------------------------
#define	EEPROM_ADRS(_field_)			(u32)(&((Eeprom*)EEPROM_BASE)->_field_)
#define	IRIS_EEPROM_ADRS(_field_)		(u32)(&((Eeprom*)EEPROM_BASE)->_field_)

u16 MTM_IrisExProgramEeprom( u16* src, u16* eep_dst, u32 hw_size );

//#ifdef	ONLY_WL
u16 WLi_IrisReadEeprom( u16* eep_src, u16* dst, u32 hw_size);
//#define	IrisReadEeprom		WLi_IrisReadEeprom
//#else
#define	IrisReadEeprom		MTM_IrisReadEeprom
//#endif

#define	IrisProgramEeprom	MTM_IrisProgramEeprom

u16 MTM_IrisReadEeprom( u16* eep_src, u16* dst, u32 hw_size);
u16 MTM_IrisProgramEeprom( u16* src, u16* eep_dst, u32 hw_size);

void InitVirtualEeprom(void);

extern Eeprom	eeprom_data;
extern u32		useEeprom;

#endif	// __INCLUDEWL_H_
