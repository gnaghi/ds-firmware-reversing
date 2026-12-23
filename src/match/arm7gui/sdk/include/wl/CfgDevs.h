//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: 各種デバイスの設定 定義ファイル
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
//  09/05/2003	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__CFGDEVS_H_
#define	__CFGDEVS_H_

//-------------------------------------------------
//  Need Include files
//-------------------------------------------------

#if	(EEPROM_TYPE == AT93C46)
#define	ACC_CFG_ROM_ADRS	(6*SRLDEV_CFG_ADRSBITCNT)	// ROM アドレスビット数 = 6 bits
#define	ACC_CFG_ROM_ERASE	(10*SRLDEV_CFG_ERASE_PERIOD)// ROM 消去時間(10ms)
#elif	(EEPROM_TYPE == BR93L66)
#define	ACC_CFG_ROM_ADRS	(8*SRLDEV_CFG_ADRSBITCNT)	// ROM アドレスビット数 = 8 bits
#define	ACC_CFG_ROM_ERASE	(5*SRLDEV_CFG_ERASE_PERIOD)	// ROM 消去時間(5ms)
#endif
#define	ACC_CFG_ROM_DATA	(SRLDEV_CFG_DATA16BIT)		// ROM データビット数   = 16 bits

#define	AccConfigROM( _adrsBitCnt_, _dataBitCnt_, _eraseWait_ )		*(vu16*)MREG_ROM_CFG = (u16)(_adrsBitCnt_|_dataBitCnt_|_eraseWait_)

//-------------------------------------------------
//  シリアルデバイス設定
//-------------------------------------------------
#define	ACC_CFG_BBP_DATA	(SDV_RF_CLK_4M|SDV_RF_ADD_CLK)		// BBP 4Mclk,AddClk
#define	ACC_CFG_RF_DATA		(SDV_RF_CLK_4M|((SDV_RF_ADRS_CNT+SDV_RF_DATA_CNT)*SDV_RF_BITCOUNT))	// RF  ビット数 = 16 bits

//--------------------------
//  MAX2822設定
//--------------------------
#define	MAX2822_CFG_ADRS	0x00						// 設定レジスタ
#define	MAX2822_EN_ADRS		0x01						// Enable Blockレジスタ
#define	MAX2822_RF_ADRS		0x02						// Reference Frequency Dividerレジスタ
#define	MAX2822_CF_ADRS		0x03						// チャンネル周波数設定レジスタ
#define	MAX2822_RX_ADRS		0x04						// 受信レジスタ
#define	MAX2822_TX_ADRS		0x05						// 送信レジスタ

#endif	// __MAC_H_

