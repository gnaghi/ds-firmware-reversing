/*---------------------------------------------------------------------------*
  Project:  NitroSDK - RTC - include
  File:     instruction.h

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: instruction.h,v $
  Revision 1.4  2006/01/18 02:11:20  kitase_hirotake
  do-indent

  Revision 1.3  2005/03/22 07:04:41  terui
  RTC_WriteDate関数が想定通り動作しないのでこれを削除

  Revision 1.2  2005/02/28 05:26:03  yosizaki
  do-indent.

  Revision 1.1  2004/05/12 02:28:12  terui
  initial upload

  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#ifndef	NITRO_RTC_ARM7_INSTRUCTION_H_
#define	NITRO_RTC_ARM7_INSTRUCTION_H_

#ifdef	__cplusplus
extern "C" {
#endif

/*===========================================================================*/

#include	<nitro/rtc/common/type.h>

/*---------------------------------------------------------------------------*
	定数定義
 *---------------------------------------------------------------------------*/
// インストラクション(シリアル通信が LSB 仕様のため、LSB<->MSB を反対に定義)
#define		RTC_INSTRUCTION_READ		0x86    // <-> 0x61
#define		RTC_INSTRUCTION_WRITE		0x06    // <-> 0x60

// パラメータ(シリアル通信が LSB 仕様のため、LSB<->MSB を反対に定義)
#define		RTC_INSTRUCTION_STAT1		0x00    // <-> 0x00
#define		RTC_INSTRUCTION_STAT2		0x40    // <-> 0x02
#define		RTC_INSTRUCTION_FULL		0x20    // <-> 0x04
#define		RTC_INSTRUCTION_TIME		0x60    // <-> 0x06
#define		RTC_INSTRUCTION_ALARM1		0x10    // <-> 0x08
#define		RTC_INSTRUCTION_ALARM2		0x50    // <-> 0x0A
#define		RTC_INSTRUCTION_PULSE		0x10    // <-> 0x08
#define		RTC_INSTRUCTION_ADJUST		0x30    // <-> 0x0C
#define		RTC_INSTRUCTION_FREE		0x70    // <-> 0x0E


/*---------------------------------------------------------------------------*
	関数定義
 *---------------------------------------------------------------------------*/
void    RTC_Reset(void);               // デバイスにリセット信号を送る
void    RTC_SetHourFormat(u16 format); // 時間表記を設定する

void    RTC_ReadDateTime(RTCRawData *data);     // 日付・時刻を読み出す
void    RTC_WriteDateTime(const RTCRawData *data);      // 日付・時刻を書き込む
void    RTC_ReadDate(RTCRawDate *date); // 日付を読み出す
void    RTC_ReadTime(RTCRawTime *time); // 時刻を読み出す
void    RTC_WriteTime(const RTCRawTime *time);  // 時刻を書き込む
BOOL    RTC_ReadPulse(RTCRawPulse *pulse);      // 周波数定常割込みレジスタを読み出す
BOOL    RTC_WritePulse(const RTCRawPulse *pulse);       // 周波数定常割込みレジスタを書き込む
BOOL    RTC_ReadAlarm1(RTCRawAlarm *alarm);     // アラーム１割込みレジスタを読み出す
BOOL    RTC_WriteAlarm1(const RTCRawAlarm *alarm);      // アラーム１割込みレジスタを書き込む
BOOL    RTC_ReadAlarm2(RTCRawAlarm *alarm);     // アラーム２割込みレジスタを読み出す
BOOL    RTC_WriteAlarm2(const RTCRawAlarm *alarm);      // アラーム２割込みレジスタを書き込む
void    RTC_ReadStatus1(RTCRawStatus1 *stat);   // ステータス１レジスタを読み出す
void    RTC_WriteStatus1(const RTCRawStatus1 *stat);    // ステータス１レジスタを書き込む
void    RTC_ReadStatus2(RTCRawStatus2 *stat);   // ステータス２レジスタを読み出す
void    RTC_WriteStatus2(const RTCRawStatus2 *stat);    // ステータス２レジスタを書き込む
void    RTC_ReadAdjust(RTCRawAdjust *adjust);   // クロック調整用レジスタを読み出す
void    RTC_WriteAdjust(const RTCRawAdjust *adjust);    // クロック調整用レジスタを書き込む
void    RTC_ReadFree(RTCRawFree *free); // フリーレジスタを読み出す
void    RTC_WriteFree(const RTCRawFree *free);  // フリーレジスタを書き込む


/*===========================================================================*/

#ifdef	__cplusplus
}          /* extern "C" */
#endif

#endif /* NITRO_RTC_ARM7_INSTRUCTION_H_ */

/*---------------------------------------------------------------------------*
  End of file
 *---------------------------------------------------------------------------*/
