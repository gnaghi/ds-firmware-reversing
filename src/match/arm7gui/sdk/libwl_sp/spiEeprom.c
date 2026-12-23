//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: EEPROM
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
//  12/11/2003	Seyama	 first
//
//======================== END OF FILE DESCRIPTION =============================
#define	__SPIEEPROM_C_
#define	__INSYSROM__

#include "system.h"

#include "EEPROM.h"
#if	(DEBUG)
#include "InclWl.h"
#endif

#include "Compati.h"

//--------------------
// SPI コントロール
//--------------------
#define	SPICNT_LAST			(SPI_ENABLE|SPI_TARGET_EEPROM|SPI_SCK_1M)
#define	SPICNT_CONT			(SPICNT_LAST|SPI_CONTINUOUS_ON)

//--------------------
// EEPROM コマンド
//--------------------
#define	SPI_EEPROM_READ				0x03
#define	SPI_EEPROM_WRITE			0x02
#define	SPI_EEPROM_READ_STATUS		0x05
#define	SPI_EEPROM_WRITE_STATUS		0x01
#define SPI_EEPROM_WRITE_ENABLE 	0x06
#define SPI_EEPROM_WRITE_DISABLE	0x04

//--------------------
// EEPROM Status
//--------------------
#define	EEPROM_STS_WIP					0x01		// 1:書き込み処理中につきデバイスはBusy状態
#define	EEPROM_STS_WEL					0x02		// 1:書き込み可能状態
#define	EEPROM_STS_BP0					0x04		// ライトプロテクト
#define	EEPROM_STS_BP1					0x08		// 00:none,01:Upper quater,10:Upper half,11:Whole mem

#define EEPROM_ERR			0x8000

void MTM_IrisWaitEeprom(void);
void EEPROM_WriteU8 (u32 adrs, u8 value);

Eeprom	eeprom_data;
u32		useEeprom;

static const Eeprom	c_eeprom_data = {
{// PIROT-01 (RF2958)	// Dummy
//     0,    1,    2,    3,    4,    5,    6,    7,    8,    9,    A,    B,    C,    D,    E,    F,
	0x6D, 0x9E, 0x40, 0x05, 0x1B, 0x6C, 0x48, 0x80, 0x38, 0x00, 0x35, 0x07, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0xB0, 0x00, 0x04, 0x01, 0xD8, 0xFF, 0xFF, 0xC7, 0xBB, 0x01, 0xFF, 0x7F,
	0x5A, 0x01, 0x3F, 0x01, 0x3F, 0x36, 0x36, 0x00, 0x78, 0x28, 0x55, 0x08, 0x28, 0x16, 0x00, 0x01,
	0x0E, 0x20, 0x02, 0x98, 0x98, 0x1F, 0x0A, 0x08, 0x04, 0x01, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFE,
	0xFE, 0xFE, 0xFE, 0xFC, 0xFC, 0xFA, 0xFA, 0xFA, 0xFA, 0xFA, 0xF8, 0xF8, 0xF6, 0xA5, 0x12, 0x14,
	0x12, 0x41, 0x23, 0x03, 0x04, 0x70, 0x35, 0x0E, 0x16, 0x16, 0x00, 0x00, 0x06, 0x01, 0xFF, 0xFE,
	0xFF, 0xFF, 0x00, 0x0E, 0x13, 0x00, 0x00, 0x28, 0x1C,
},

{ // パワー設定
	36,	36,	36,	36,	36,	36,	36,	36,	36,	36,	36,	36,	36, 36
},

MDRF2958,				//	u8	rfId;
RF_MDRF2958_BITS,		//	u8	rfBits;
RF_MDRF2958_INIT_NUM,	//	u8	rfInitNum_ChanNum;
RF_MDRF2958_CHAN_NUM,	//	u8	rfInitNum;

//	u8	rfInit[EEPROM_RFINIT_SIZE];  4*12=48
{	0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
	0, 0, 0, 0, 0, 0, 0, 0
},

	// 予約(位置合わせ)
//	u8	rsv4[16];
{	0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
	0, 0, 0, 0, 0, 0
},

	//  固定値
	//  固定変数領域
	{	DEFAULT_SRCMACADRS0, DEFAULT_SRCMACADRS1, DEFAULT_SRCMACADRS2 },	//u16	irisMacAdrs[3];
	{	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 },									//u8	serialNumber[16];
	DEFAULT_ENCH,															//u16	enableChannel;

	// WM テンポラリ変数
	//WmTemp	wmTemp;
	{
	//	WmParam		wmParam;
		{
			{DEFAULT_SRCMACADRS0,DEFAULT_SRCMACADRS1,DEFAULT_SRCMACADRS2},	//	u16	irisMacAdrs[3];
			{DEFAULT_BSSID0,DEFAULT_BSSID1,DEFAULT_BSSID2},					//	u16	bssid[3];	
			{0,0,0},														//	u16	peerMacAdrs[3];

			{ DEFAULT_SSID },												//	u8	ssid[32];
			DEFAULT_SSIDMASK,												//	u8	ssidMask[32];

			DEFAULT_SSIDLENGTH,												//	u8	ssidLength;
			1,//DEFAULT_SCANTYPE,												//	u8	scanType;
			DEFAULT_AUTOALGO,												//	u8	authAlgo;
			0,																//	u8	rsv0;

			DEFAULT_MIB,													//	u8	mib;				// MLME-Reset.Request用
			WL_CMDLABEL_PMG_PS,												//	u8	pwrMgtMode;			// MLME-PowerManagement.Request用
			DEFAULT_WAKEUP,													//	u8	wakeup;				// MLME-PowerManagement.Request用
			DEFAULT_RXDTIM,													//	u8	rxDtim;				// MLME-PowerManagement.Request用

			DEFAULT_CHLIST,													//	u8	channelList[16];
			DEFAULT_MAXCHTIME,												//	u16	maxChannelTime;
			DEFAULT_JOINTIME,												//	u16	joinTimeOut;
			DEFAULT_AUTHTIME,												//	u16	authTimeOut;
			DEFAULT_ASSTIME,												//	u16	assTimeOut;

			0,																//	u16	roaming;
			DEFAULT_LSNINTV,												//	u8	listenInterval;
			DEFAULT_REASONCODE,												//	u8	reasonCode;

			DEFAULT_MODE,													//	u8	mode;
			DEFAULT_RETRYLIMIT,												//	u8	retryLimit;
			0,																//	u8	rsv9;
			2,//DEFAULT_RATE,													//	u8	rate;

			{ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,					//	u8	wepKey[20*4];
			  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
			  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
			  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
			},

			DEFAULT_WEPMODE,												//	u8	wepMode;
			DEFAULT_WEPKEYID,												//	u8	wepKeyId;
			DEFAULT_BEACONTYPE,//1,//DEFAULT_BEACONTYPE,												//	u8	beaconType;
			DEFAULT_RESPONSEBCPRBREQ,										//	u8	responseBcPrbReq;

			2,//DEFAULT_DITMPERIOD,												//	u8	dtimPeriod;
			1,//DEFAULT_PREAMBLETYPE,											//	u8	preambleType;
			1,//DEFAULT_CHANNEL												//	u8	channel;
			0,																//	u8	rsv;

			200,//DEFAULT_BEACONPERIOD,//200,//DEFAULT_BEACONPERIOD,											//	u16	beaconPeriod;
			10,//DEFAULT_ACTIVEZONE,//10,//DEFAULT_ACTIVEZONE,												//	u16	activeZoneTime;
						
			0,																//	u16	txop;
			0,																//	u16	pollBitmap;
			0,																//	u16	nextVBlank;
						
			0,																//	u16	aid;
			0,																//	u16	measTbd;

			{DEFAULT_SRCMACADRS0,DEFAULT_SRCMACADRS1,DEFAULT_SRCMACADRS2},	//	u16	srcMacAdrs[3];
			{DEFAULT_DESTMACADRS0,DEFAULT_DESTMACADRS1,DEFAULT_DESTMACADRS2},//	u16	destMacAdrs[3];

			DEFAULT_BRS,													//	u16	basicRateSet;
			DEFAULT_SRS,													//	u16	supportRateSet;

			DEFAULT_CCAMODE,												//	u8	ccaMode;
			DEFAULT_EDTHRESHOLD,											//	u8	edThreshold;
			DEFAULT_MEASURETIME,											//	u16	measureTime;
		},

		HostDbgLevelSet,	//u32	HostDbgLevel;
		0,					//u32	WmDbgLevel;
		3,					//u32	WlDbgLevel;
		0,					//u32	NetDbgLevel;
		0,					//u16	ddoDbgLevel;
		0					//u16	testDbgLevel;
	},

	// WL 動作規定変数
	0xFFFF,	//	u16	wlOperation;
	0,		//  u16 pad;

	// アプリ テンポラリ変数
	//	AppTemp	appTemp;
	{	
		IP(172,16,40,150),	//u32	srcIpAdrs;
		IP(255,255,255,0),	//u32	subnetMask;
		IP(172,16,40,254),	//u32	gateway;
		IP(172,16,40,150),	//u32	destIpAdrs;

		0x00,				//u8	bps

		{ 0,0,0,0,0 }		//u8	rsv[0x1C - 17];
	},

	// 予約
	{ 0 },	//u8	reserved0[1];

	// バージョン情報
	0x02,	//u8	rf_version;
	0x03,	//u8	version;
	0x03	//u8	bbp_version;
};


//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                     SPI -EEPROM アクセス関数 
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MTM_IrisWaitEeprom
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
#ifdef	SDK_ARM7
void MTM_IrisWaitEeprom(void)
{
	do
	{
		// アクセス待ち
		while( *(vu16*)REG_SPICNT & SPI_BUSY ){}

		// モードセット
		*(vu16*)REG_SPICNT = SPICNT_CONT;
		
		// Read Status Instruction
		*(vu16*)REG_SPIDATA = SPI_EEPROM_READ_STATUS;
		while( *(vu16*)REG_SPICNT & SPI_BUSY ){}

		// ラストアクセス
		*(vu16*)REG_SPICNT = SPICNT_LAST;

		// Send Clock
		*(vu16*)REG_SPIDATA = 0x00;
		while( *(vu16*)REG_SPICNT & SPI_BUSY ){}

		// Read Status

	} while( *(vu16*)REG_SPIDATA & EEPROM_STS_WIP );
}
#endif

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MTM_IrisReadEeprom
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
u16 MTM_IrisReadEeprom( u16* eep_src, u16* dst, u32 hw_size )
{
	u8* pDest = (u8*)dst;
	u32	adrs  = (u32)eep_src;
	u32	r;

	for( ; hw_size > 0 ; hw_size-- )
	{
		r = EEPROM_Read(adrs/2);
		if( r == 0xFFFFFFFF )
		{
			return EEPROM_ERR;	// Access Error
		}
		if( adrs & 1 ) r >>= 8;

		*pDest++ = r;
		adrs++;
	}

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: IrisProgramEeprom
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
u16 MTM_IrisProgramEeprom( u16* src, u16* eep_dst, u32 hw_size )
{
	u8* pSrc = (u8*)src;
	u32	adrs = (u32)eep_dst;

	for( ; hw_size > 0 ; hw_size-- )
	{
		EEPROM_WriteU8(adrs++, *pSrc++);
	}

	return 0;
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MTM_IrisProgramEeprom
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
u16 MTM_IrisExProgramEeprom( u16* src, u16* eep_dst, u32 hw_size )
{
	u8* pSrc = (u8*)src;
	u32	adrs = (u32)eep_dst;

	for( ; hw_size > 0 ; hw_size-- )
	{
		EEPROM_WriteU8(adrs++, *pSrc++);
	}

	return 0;
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: MTM_IrisProgramEeprom
// Description: 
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
void InitVirtualEeprom(void)
{
	Print("Init virtual eeprom\r\n");
	APP_DmaCopy16( (void*)&c_eeprom_data, (void*)&eeprom_data, sizeof(c_eeprom_data) );
}


