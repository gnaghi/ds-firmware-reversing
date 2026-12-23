//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: フラッシュROMアクセス ルーチン
//   _____________________________________________________________________
//  |                                                                     |
//  |  Copyright (C) 2001 Mitsumi electric co,. ltd. All Rights Reserved. |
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
//  04/27/2004	Seyama	 first
//
//======================== END OF FILE DESCRIPTION =============================
#define	__FLASH_C_
#define	__INSYSROM__

#include "WlSys.h"
#include "WlLib.h"

#include <..\build\libraries\spi\include\nvram_sp.h>
#include <..\build\libraries\spi\include\spi_sp.h>
#include "Flash.h"

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: FLASH_VerifyCheckSum
// Description: WL領域のチェックサムを確認します
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 04/27/2004  Seyama  Procedure created
// 09/23/2004  Seyama  Flashイメージから計算するように変更
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 FLASH_VerifyCheckSum(u32* pCrc)
{
	u8* p;
	u32	crc,rcrc,tbsize,c;

	tbsize = ((FLASH_TABLE*)wlMan->pFlashImg)->tableSize;

	if( (tbsize < WL_FLASH_MIN_SIZE) || (tbsize > WL_FLASH_MAX_SIZE) )
	{
		DbgPrint("VCS:Tbl Size=%u<%u<%u\r\n",WL_FLASH_MIN_SIZE,tbsize,WL_FLASH_MAX_SIZE);
		return 2;
	}

	p    = (u8*)( (u32)wlMan->pFlashImg + 2 );
	crc  = 0;
	c    = 0;
	for( ; tbsize > 0 ; tbsize-- )
	{
		c   = WL_ReadByte(p++);
		crc = calc_NextCRC( c, crc );
	}

	// CRCの確認
	rcrc = ((FLASH_TABLE*)wlMan->pFlashImg)->checkSum;

	if( pCrc != NULL )
	{
		*pCrc = (crc << 16) | rcrc;
	}

	if( crc != rcrc ) return 1;

	return 0;
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: FLASH_Wait
// Description: フラッシュROMのBusyフラグがクリアになるまで待ちます
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 05/06/2004  Seyama  Procedure created
// 02/22/2005  Seyama  ウエイト方法修正
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void FLASH_Wait(void)
{
	vu32 statusReg;

	while( TRUE )
	{
		NVRAM_ReadStatusRegister( (u8*)&statusReg );
		if( statusReg & NVRAM_STATUS_REGISTER_ERSER )
		{
			NVRAM_SoftwareReset();
		}
		else if( ! ( statusReg & NVRAM_STATUS_REGISTER_WIP ) )
		{
			break;
		}
	}
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: FLASH_Read
// Description: フラッシュROMから読み込みます
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 04/27/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void FLASH_Read( u32 adrs, u32 size, u8* pBuf )
{
/*
	// Busy 状態の確認
	SPI_Lock(wlMan->lockID);
	FLASH_Wait();

	NVRAM_ReadDataBytes(adrs,size,pBuf);
	SPI_Unlock(wlMan->lockID);

*/
	u8*	p;

/* nioufw: the firmware always reads the RAM image */

	if( wlMan->pFlashImg == HEAPBUF_NOT_ENOUGH_MEMORY ) return;

	p = (u8*)( (u32)wlMan->pFlashImg + adrs - WL_FLASH_STR_ADRS );

	while(size > 0)
	{
		WL_WriteByte( pBuf++, WL_ReadByte(p++) );
		size--;
	}
/* nioufw: the firmware always reads the RAM image */
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: FLASH_DirectRead
// Description: フラッシュROMから直接読み込みます
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 12/24/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void FLASH_DirectRead( u32 adrs, u32 size, u8* pBuf )
{
	SPI_Lock(wlMan->lockID);
	FLASH_Wait();

	NVRAM_ReadDataBytes( adrs , size, (u8*)pBuf );
	SPI_Unlock(wlMan->lockID);
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: FLASH_MakeImage
// Description: フラッシュROMの内容をRAMにコピーします
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 08/23/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
u32 FLASH_MakeImage(void)
{
	u32	length;

	// 長さ取得
	SPI_Lock(wlMan->lockID);
	FLASH_Wait();

	length = 0;
	NVRAM_ReadDataBytes( FLASH_ADRS(tableSize) , 2, (u8*)&length );
	SPI_Unlock(wlMan->lockID);

	// サイズの有効性チェック
	if( (length < WL_FLASH_MIN_SIZE) || (length > WL_FLASH_MAX_SIZE) )
	{
		DbgPrint("FIMG:Tbl Size=%u<%u<%u\r\n",WL_FLASH_MIN_SIZE,length,WL_FLASH_MAX_SIZE);
		return FALSE;
	}

	// チェックサム分加算
	length += 2;

	// Flashイメージメモリ確保
	wlMan->pFlashImg = (void*)AllocateHeapBuf( &wlMan->HeapMan.TmpBuf, length );
	if( wlMan->pFlashImg == HEAPBUF_NOT_ENOUGH_MEMORY ) return FALSE;
	wlMan->pFlashImg = (void*)((u32)wlMan->pFlashImg + WL_RSV*2);

	// コピー
	SPI_Lock(wlMan->lockID);
	FLASH_Wait();

	NVRAM_ReadDataBytes( WL_FLASH_STR_ADRS , length, wlMan->pFlashImg );
	SPI_Unlock(wlMan->lockID);

	return TRUE;
}


//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// Name: FLASH_Write
// Description: フラッシュROMへ書き込みます
//
// PARAMETERS IN:	
// DATA IN:         
// DATA ALTERED:    
// RETURNS: 
//
// REVISION HISTORY:
// DATE:       NAME:   WHAT CHANGED:
// 04/27/2004  Seyama  Procedure created
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef	ONLY_WL
void FLASH_Write( u32 adrs, u32 size, u8* pBuf )
{
	u32	wsize,i,ofst;
	u8*	p;


	// イメージへの書き込み
	if( wlMan->pFlashImg != HEAPBUF_NOT_ENOUGH_MEMORY )
	{
		p = (u8*)( (u32)wlMan->pFlashImg + adrs - WL_FLASH_STR_ADRS );

		for( i = 0 ; i < size ; i++ )
		{
			WL_WriteByte( p++, WL_ReadByte(&pBuf[i]) );
		}
	}


	// ページ毎に書き込み指示
	for( i = 0 ; size > 0 ; )
	{
		// 書き込みサイズ計算
		ofst  = (adrs % FLASH_PAGE_SIZE);
		if( (ofst + size) > FLASH_PAGE_SIZE ) wsize = FLASH_PAGE_SIZE-ofst;
		else                                  wsize = size;
//		DbgPrint("[%x:%x]",adrs,wsize);

		// ロック
		SPI_Lock(wlMan->lockID);

		// Busy 状態の確認
		FLASH_Wait();

		// 書き込み許可
		NVRAM_WriteEnable();

		// ページ書き込み
//		DbgPrint("W:%x:%x\r\n",adrs,wsize);
		NVRAM_PageWrite(adrs, wsize, &pBuf[i]);

		// 書き込み不許可
		NVRAM_WriteDisable();
	
		// ロック解除
		SPI_Unlock(wlMan->lockID);

		// 後処理
		size -= wsize;
		adrs += wsize;
		i    += wsize;
	}

}
#endif
