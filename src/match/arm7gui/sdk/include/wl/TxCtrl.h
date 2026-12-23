//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: 送信コントロール 定義ファイル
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
//  09/09/2002	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__TXCTRL_H_
#define	__TXCTRL_H_

//-------------------------------------------------
//  Need Include files
//-------------------------------------------------
#include "nioufw_wl.h"
#include "Dot11Frm.h"
#include "WlFrame.h"
#include "WlCmd.h"

//-------------------------------------------------
//  Tx Frame 構造体
//-------------------------------------------------
typedef	struct
{
	FIRM_HEADER	FirmHeader;
	MAC_HEADER	MacHeader;
	DATA_HEADER	Dot11Header;
	union
	{
		u8		Body[4];
		u8*		Pointer;
	} Data;
} TXFRM, *LPTXFRM;

//-------------------------------------------------
//  MAC Tx Frame 構造体
//-------------------------------------------------
typedef	struct
{
	MAC_HEADER	MacHeader;
	DATA_HEADER	Dot11Header;
	u8			Body[4];
} TXFRM_MAC, *LPTXFRM_MAC;

//-------------------------------------------------
//  MAC Tx MP Frame 構造体
//-------------------------------------------------
typedef	struct
{
	MAC_HEADER	MacHeader;
	DATA_HEADER	Dot11Header;
	u16			TXOP;
	u16			Bitmap;
	u8			Body[4];
} TXMPFRM_MAC, *LPTXMPFRM_MAC;

//-------------------------------------------------
//  MAC Tx MP-ACK Frame 構造体
//-------------------------------------------------
typedef	struct
{
	MAC_HEADER	MacHeader;
	DATA_HEADER	Dot11Header;
	u16			TMPTT;
	u16			Bitmap;
} TXMPACKFRM_MAC, *LPTXMPACKFRM_MAC;


//-------------------------------------------------
//  TxQ構造体
//-------------------------------------------------
typedef	struct
{
	u16				Busy;
	u16				InCount;
	u16				OutCount;
	u16				pad;
	LPTXFRM_MAC		pMacFrm;
	LPTXFRM			pFrm;
	void 			(*pEndFunc)(LPTXFRM pFrm, u32 flag);
} TXQ, *LPTXQ;

//-------------------------------------------------
//  TxCtrl管理構造体
//-------------------------------------------------
typedef	struct
{
	TXQ	Txq[3];		// 通常送信キュー

	TXQ	Mp;			// Multi-Pollキュー
	TXQ Key[2];		// Multi-Poll応答キュー
	TXQ	Beacon;		// Beaconキュー

	u32	Flag;		// 汎用フラグ

	// MP用
	WlMaMpEndInd*	pMpEndInd;		// MA-MPEND.Indicationバッファへのポインタ
	u16				TXOP;
	u16				TMPTT;
	u16				SetKeyMap;		// 要求したKeyのマップ
	u16				GetKeyMap;		// 取得したKeyのマップ
	u16				DataLength;		// 送信データ長(Resume用)
	u16				RetryLimit;		// MPの最大再送回数
	u16				RestBitmap;		// 残りBitmap(Resume用)

//	u16				SaveMap;		// 送信キュー一時停止MAP

/* nioufw: 2.47 layout (MyBitmap before BkKeyIn, trailing rsv, 0xB4 bytes) */
	u16				MyBitmap;
 	u16				BkKeyIn;
 	u16				BkKeyOut;

	u16				BkSeqNum;		// For Debug
	u16				MpBlkCnt;		// Retry最後のMP送信
	u16				MpRstCnt;		// Retry最後のMPACK送信
	u16				MpLastOk;		// Retry最後のMPでOK
/* nioufw: trial layout, one more halfword before TimeOutFrm */
	u16				TimeOutFrm;		// TimeOutしたフレーム数
	u16				rsv;
} TX_CTRL, *LPTX_CTRL;

//-------------------------------------------------
//  汎用フラグ
//-------------------------------------------------
#define	TXQ_FLAG_MP_RESUME		0x8000		// Resume-MP
#define	TXQ_FLAG_SUSPEND_TBTT	0x0002		// Beacon未送信中(Beacon送信後にTBTT処理を行う)

//--------------------------------------------------
//  グローバル関数
//--------------------------------------------------
//-------------------------------
//  キューイング関数
//-------------------------------
void TxqPri(u32 pri);
void TxqBroadCast(void);
void CopyTxFrmToMacBuf( LPTXFRM_MAC pMacTxFrm, WlMaDataReq* pTxReq );

//-------------------------------
//  送信終了処理関数
//-------------------------------
void TxqEndData(LPTXFRM pFrm, u32 flag);
void TxqEndManCtrl(LPTXFRM pFrm, u32 flag);
void TxqEndPsPoll(LPTXFRM pFrm, u32 flag);
void TxEndKeyData(LPTXQ pTxq);

void ResetTxqPri(u32 pri);

void DeleteTxFrames(u32 camAdrs);
void DeleteTxFrameByAdrs(u16* pMacAdrs);
void DeleteAllTxFrames(void);
void MessageDeleteTx(u32 pri,u32 bMsg);

//-------------------------------
//  送信クリア関数
//-------------------------------
void ClearTxKeyData(void);
void ClearTxMp(void);
void ClearTxData(void);
void ClearQueuedPri(u32 pri);

//-------------------------------
//  送信関数
//-------------------------------
void StartBeaconFrame(void);
void StopBeaconFrame(void);

/* nioufw: the firmware WL predates the 2005-04-05 split of TxManCtrlFrame: SetManCtrlFrame also queues */
#define TxManCtrlFrame SetManCtrlFrame
void SetManCtrlFrame(LPTXFRM pFrm);
void TxPsPollFrame(void);

//-------------------------------
//  フレーム作成関数
//-------------------------------
void MakeBeaconFrame(void);
void UpdateGameInfoElement(void);
LPDISASS_FRAME   MakeDisAssFrame( u16* pDA, u16 reasonCode );
LPASSREQ_FRAME   MakeAssReqFrame( u16* pDA );
LPREASSREQ_FRAME MakeReAssReqFrame( u16* pDA );
LPASSRES_FRAME   MakeAssResFrame( u16 camAdrs, u16 statusCode, LPSSID_ELEMENT pSSID );
LPREASSRES_FRAME MakeReAssResFrame( u16 camAdrs, u16 statusCode, LPSSID_ELEMENT pSSID );
LPPRBREQ_FRAME   MakeProbeReqFrame( u16* pDA );
LPPRBRES_FRAME   MakeProbeResFrame( u16* pDA );
LPAUTH_FRAME     MakeAuthFrame( u16* pDA, u16 txtLen );
LPDEAUTH_FRAME   MakeDeAuthFrame( u16* pDA, u16 reasonCode );
void             MakePsPollFrame( u16 aid );

u32 IsExistManFrame( u16* pDA, u16 frameCtrl );

//-----------------------------------------------
//  送信キューOpen/Close関数
//-----------------------------------------------
//void TxqOpen(u32 map);
#if	(EMU_MACREG)
#define	TxqOpen(_x_)			*(vu16*)MREG_TXQ_MAP |=  _x_
#define	TxqClose(_x_)			*(vu16*)MREG_TXQ_MAP &= ~_x_
#else
#define	TxqOpen(_x_)			*(vu16*)MREG_TXQ_OPEN = _x_
#define	TxqClose(_x_)			*(vu16*)MREG_TXQ_CLOSE = _x_
#endif

//-------------------------------
//  初期化関数
//-------------------------------
void InitTxCtrl(void);

//--------------------------------------------------
// MACバグ対策用定義
//--------------------------------------------------
#define	DESTROY_TXBUF_ID0	0xB6B8
#define	DESTROY_TXBUF_ID1	0x1D46

//****************************************************************
//                           __TXCTRL_C_
//****************************************************************
#ifdef	__TXCTRL_C_

//--------------------------------------------------
//  ローカル関数
//--------------------------------------------------
void  TxqEndBroadCast(LPTXFRM pFrm,u32 flag);
void  InitManHeader(LPTXFRM pFrm,u16* pDA);

static u32 SetSSIDElement(u8* pBuf);		// SSID Elementをセットする
static u32 SetSupRateSet(u8* pBuf);			// Supported Rate Setをセットする
static u32 SetDSParamSet(u8* pBuf);			// DS Parameter Setをセットする
static u32 SetGameInfoElement(u8* pBuf);	// GameInfo Elementをセットする

//--------------------------------------------------
//  パケットサイズの定義
//--------------------------------------------------
#define	PACKET_HEADER			(sizeof(WlCmdHeader))
#define	BEACON_PACKET_SIZE		(PACKET_HEADER + BEACON_FRAME_SIZE	)
#define	ATIM_PACKET_SIZE		(PACKET_HEADER + ATIM_FRAME_SIZE	)
#define	DISASS_PACKET_SIZE		(PACKET_HEADER + DISASS_FRAME_SIZE	)
#define	ASSRES_PACKET_SIZE		(PACKET_HEADER + ASSRES_FRAME_SIZE	)
#define	ASSREQ_PACKET_SIZE		(PACKET_HEADER + ASSREQ_FRAME_SIZE	)
#define	REASSREQ_PACKET_SIZE	(PACKET_HEADER + REASSREQ_FRAME_SIZE)
#define	REASSRES_PACKET_SIZE	(PACKET_HEADER + REASSRES_FRAME_SIZE)
#define	PRBRES_PACKET_SIZE		(PACKET_HEADER + PRBRES_FRAME_SIZE	)
#define	PRBREQ_PACKET_SIZE		(PACKET_HEADER + PRBREQ_FRAME_SIZE	)
#define	AUTH_PACKET_SIZE		(PACKET_HEADER + AUTH_FRAME_SIZE	)
#define	DEAUTH_PACKET_SIZE		(PACKET_HEADER + DEAUTH_FRAME_SIZE	)

#endif	// __TXCTRL_C_
#endif	// __TXCTRL_H_

