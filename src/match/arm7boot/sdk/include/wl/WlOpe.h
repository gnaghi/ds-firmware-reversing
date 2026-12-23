//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: 動作規定 定義ファイル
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
//  04/13/2004	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__WLOPE_H_
#define	__WLOPE_H_

//-------------------------------------------------
//  MACバグ動作フラグ
//-------------------------------------------------
#define	MAC_BUG_DIFF_CURR			0x00000001		// CURRずれ対策
#define	MAC_BUG_TXOP_REV			0x00000002		// TXOP補正対策
#define MAC_BUG_DESTROY_TXBUF		0x00000004		// 送信バッファ破壊対策
#define	MAC_BUG_WEP					0x00000008		// 暗号ブロック停止対策
#define	MAC_BUG_TXMP_AFTER_MPEND	0x00000010		// MP-End後にMPを送信するバグ対策
#define	MAC_BUG_TXBUG_RXNOTPOLL		0x00000020		// 非ポールMPを受信したときTXQがあると壊れたフレームを送信するバグ対策
#define	MAC_BUG_RESPONSE_COUNTER	0x00000040		// 非応答子機カウンタバグ対策
#define	MAC_BUG_DISABLE_MP_NAV		0x00000080		// MP中のNAV動作バグ対策

#define	MAC_BUG_ERR_4				0x00000001

#define	MAC_BUG_ERR_NUM				16

#endif	// __WLOPE_H_

