//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: フラッシュROMパラメータテーブル 定義ファイル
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
//  04/12/2004	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__FLASH_H_
#define	__FLASH_H_

//----------------------------------
//  必要なインクルードファイル
//----------------------------------

//----------------------------------
//  アドレス算出マクロ
//----------------------------------
#define	FLASH_ADRS(_field_)			(u32)(&((LPFLASH_TABLE)WL_FLASH_STR_ADRS)->_field_)

//----------------------------------
//  サイズ算出マクロ
//----------------------------------
#define	FLASH_SIZE(_field_)			sizeof(((LPFLASH_TABLE)WL_FLASH_STR_ADRS)->_field_)

//----------------------------------
//  テーブル開始アドレス
//----------------------------------
#define	WL_FLASH_STR_ADRS		0x002a

//----------------------------------
//  テーブルサイズ
//----------------------------------
#define	FLASH_PAGE_SIZE		256
#define	WL_FLASH_MAX_SIZE	(0x200-WL_FLASH_STR_ADRS)
#define	WL_FLASH_MIN_SIZE	(sizeof(FLASH_TABLE)-FLASH_SIZE(rfInit_channelDependData))

//----------------------------------
//  MAX2822固有構造体
//----------------------------------
typedef	struct
{
	u8		init[2*5];
	u16		ch_Reg[14];
	u8		ch_PwrBB[14];
} MAX2822_TABLE, *LPMAX2822_TABLE;

//----------------------------------
//  RF2958固有構造体
//----------------------------------
typedef	struct
{
	u8		init[3*12];		// A4
	u8		ch_Reg[14][6];
	u8		ch_PwrBB[14];
	u8		ch_PwrRF[14];
} RF2958_TABLE, *LPRF2958_TABLE;

//----------------------------------
//  MM3156固有構造体
//----------------------------------
typedef	struct
{
	u8		init[27];
	u8		ch_BbpCnt;
	u8		ch_BB[2][15];
	u8		ch_RF[3][15];
} MM3156_TABLE, *LPMM3156_TABLE;

typedef	struct
{
	u8		init[29];
	u8		ch_BbpCnt;
	u8		ch_BB[2][15];
	u8		ch_RF[2][15];
} MM3156ES3_TABLE, *LPMM3156ES3_TABLE;

typedef	struct
{
	u8		init[RF_MM3156CS1_INIT_NUM];
	u8		ch_BbpCnt;
	u8		ch_BB[2][15];
	u8		ch_RF[RF_MM3156CS1_CHAN_NUM][15];
} MM3156CS1_TABLE, *LPMM3156CS1_TABLE;

//----------------------------------
//  MM3218固有構造体
//----------------------------------
typedef	struct
{
	u8		init[41];
	u8		ch_BbpCnt;
	u8		ch_BB[2][15];
	u8		ch_RF[3][15];
} MM3218_TABLE, *LPMM3218_TABLE;


//----------------------------------
//  テーブル構造体
//----------------------------------
typedef	struct
{
	u16		checkSum;			// 00
	u16		tableSize;			// 02

	u8		vendorID;			// 04
	u8		moduleID;			// 05
	u8		serialNum[5];		// 06
	u8		rsv;				// 0B

	u16		macAdrs[3];			// 0C
	u16		enableChannel;		// 12

	u16		wlOperation;		// 14

	u8		rfDeviceId;			// 16
	u8		rfBitWidth;			// 17
	u8		rfInitRegNum;		// 18
	u8		rfDepChRegNum;		// 19

	u16		macTxRxRegs[16];	// 1A
	u8		bbpInitRegs[105];	// 3A
	u8		pad;				// A3

	union						// A4
	{
		MAX2822_TABLE	MAX2822Tbl;
		RF2958_TABLE	RF2958Tbl;
		MM3156_TABLE	MM3156Tbl;
		MM3156ES3_TABLE	MM3156ES3Tbl;
		MM3156CS1_TABLE	MM3156CS1Tbl;
		MM3218_TABLE	MM3218Tbl;
	} rfInit_channelDependData;
} FLASH_TABLE, *LPFLASH_TABLE;

//----------------------------------
//  Flashアクセス関数
//----------------------------------
u32  FLASH_MakeImage(void);
u32  FLASH_VerifyCheckSum(u32* pCrc);
void FLASH_Wait(void);
void FLASH_Read( u32 adrs, u32 size, u8* pBuf );
void FLASH_DirectRead( u32 adrs, u32 size, u8* pBuf );

#ifndef	ONLY_WL
void FLASH_Write( u32 adrs, u32 size, u8* pBuf );
#endif

#endif	// __FLASH_H_

