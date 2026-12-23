//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Wireless Library コマンドラベル 定義ファイル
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
//  08/27/2002	Seyama   first
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__WLCMDLABEL_H_
#define	__WLCMDLABEL_H_

//-------------------------------------------------
//  MLMEグループ
//-------------------------------------------------
//@@@@@@@@@@@@@@@@@@@@@@@@@@
//  MLME-Requestグループ
//@@@@@@@@@@@@@@@@@@@@@@@@@@
// MLME-Reset.Request
#define	WL_CMDLABEL_RST_MIB_HOLD			0		// リセット後も同じMIBを持続します
#define	WL_CMDLABEL_RST_MIB_CLR				1		// リセット後、MIBはデフォルト値に戻ります

// MLME-PowerManagement.Request
#define	WL_CMDLABEL_PMG_CONT_ACT			0		// Continuous Active Mode
#define	WL_CMDLABEL_PMG_PS					1		// Power Save Mode
#define	WL_CMDLABEL_WAKEUP_CONT_SLEEP		1		// Power Save Mode時に強制的にSleep状態に変更する
#define	WL_CMDLABEL_WAKEUP_NORMAL			0		// Power Save Mode時に通常のパワーセーブを行う
#define	WL_CMDLABEL_RX_ALL_DTIM				1		// すべてのDTIMでActive状態に移行し、DTIMを受信できるよう動作
#define	WL_CMDLABEL_OBEY_LSTN_INV			0		// Listen Intervalに従う

// MLME-Scan.Request
#define	WL_CMDLABEL_SCAN_ACTIVE				0		// Active Scan
#define	WL_CMDLABEL_SCAN_PASSIVE			1		// Passive Scan

// MLME-Auth.Request
// MLME-Auth.Confirm
// MLME-Auth.Indication
#define	WL_CMDLABEL_AUTH_OPEN_SYSTEM		0		// オープンシステム認証
#define	WL_CMDLABEL_AUTH_SHARED_KEY			1		// シェアードキー認証

// Status Code
// MLME-Join.Confirm
// MLME-Auth.Confirm
// MLME-Ass.Confirm
// MLME-ReAss.Confirm
#define	WL_CMDLABEL_STS_SUCCESSFUL					0
#define	WL_CMDLABEL_STS_UNSPECIFIED					1
#define	WL_CMDLABEL_STS_NOT_SUPPORT_CAPABILITY		10
#define	WL_CMDLABEL_STS_REASS_INABILITY				11
#define	WL_CMDLABEL_STS_OUT_OF_STANDARD				12
#define	WL_CMDLABEL_STS_NOT_SUPPORT_AUTH_ALGORITHM	13
#define	WL_CMDLABEL_STS_OUT_OF_AUTH_SEQ_NUM			14
#define	WL_CMDLABEL_STS_CHALLENGE_FAILURE			15
#define	WL_CMDLABEL_STS_AUTH_TIMEOUT				16
#define	WL_CMDLABEL_STS_ASS_UNABLE_HANDLE			17
#define	WL_CMDLABEL_STS_INVALID_BASICRATESET		18
#define	WL_CMDLABEL_STS_NO_ENTRY					19

// Reason ID
// MLME-DeAuth.Request
// MLME-DisAss.Request
// MLME-DeAuth.Indication
// MLME-DisAss.Indication
#define	WL_CMDLABEL_RSN_RESERVED					0		// 予約
#define	WL_CMDLABEL_RSN_UNSPECIFIED					1		// 特定できないエラー
#define	WL_CMDLABEL_RSN_PREV_AUTH_INVALID			2		// 直前の認証はもはや有効でありません
#define	WL_CMDLABEL_RSN_DEAUTH_LEAVING				3		// BSSから離れたため認証を解除しました
#define	WL_CMDLABEL_RSN_INACTIVE					4		// 不活性のため接続を解除しました
#define	WL_CMDLABEL_RSN_UNABLE_HANDLE				5		// APはすべてのSTAを扱えないので接続を解除しました
#define	WL_CMDLABEL_RSN_RX_CLASS2_FROM_NONAUTH_STA	6		// 認証されていないSTAからClass2のフレームを受信した
#define	WL_CMDLABEL_RSN_RX_CLASS3_FROM_NONASS_STA	7		// 接続されていないSTAからClass3のフレームを受信した
#define	WL_CMDLABEL_RSN_DISASS_LEAVING				8		// 接続要求したSTAはまだ認証を受けていません
#define	WL_CMDLABEL_RSN_ASS_STA_NOTAUTHED			9		// 接続要求したSTAはまだ認証を受けていません
#define	WL_CMDLABEL_RSN_NO_ENTRY					19		// エントリーを受け付けていません。

// MLME-MeasureChannel.Request
// CCAモード、ED閾値設定
// CCAモード、ED閾値取得
#define	WL_CMDLABEL_CCA_MODE0				0		// キャリアセンスのみ
#define	WL_CMDLABEL_CCA_MODE1				1		// ED閾値のみ
#define	WL_CMDLABEL_CCA_MODE2				2		// キャリアセンスとED閾値の論理積
#define	WL_CMDLABEL_CCA_MODE3				3		// キャリアセンスとED閾値の論理和

// MA-MP.Request
#define	WL_CMDLABEL_MP_RESUME_EN			0x8000	// MP Resume機能有効
#define	WL_CMDLABEL_MP_RESUME_RATE			0x0001	// レート変更
#define	WL_CMDLABEL_MP_RESUME_TXOP			0x0002	// TXOP変更
#define	WL_CMDLABEL_MP_RESUME_BITMAP		0x0004	// Bitmap変更
#define	WL_CMDLABEL_MP_RESUME_TMPTT			0x0008	// TMPTT変更
#define	WL_CMDLABEL_MP_RESUME_DATA			0x0010	// データ変更
#define	WL_CMDLABEL_MP_TXOP_TIME			0x8000	// 時間指定

// MA-ClrFrm.Request
#define	WL_CMDLABEL_CLRDATA_KEYDATA			0x0001	// KeyDataのクリア
#define	WL_CMDLABEL_CLRDATA_MP				0x0002	// MPのクリア
#define	WL_CMDLABEL_CLRDATA_DATA				0x0004	// Dataのクリア

// 利用可能チャンネル設定
// 利用可能チャンネル取得
#define	WL_CMDLABEL_ENCH_FCC				0x0FFE	// アメリカ
#define	WL_CMDLABEL_ENCH_IC					0x0FFE	// カナダ
#define	WL_CMDLABEL_ENCH_ETSI				0x3FFE	// ヨーロッパ
#define	WL_CMDLABEL_ENCH_SPAIN				0x0C00	// スペイン
#define	WL_CMDLABEL_ENCH_FRANCE				0x3C00	// フランス
#define	WL_CMDLABEL_ENCH_MKK				0x7FFE	// 日本

// 動作モード設定
// 動作モード取得
#define	WL_CMDLABEL_MODE_TEST				0		// テストモード
#define	WL_CMDLABEL_MODE_PARENT				1		// ゲームモード(親機)
#define	WL_CMDLABEL_MODE_CHILD				2		// ゲームモード(子機)
#define	WL_CMDLABEL_MODE_HOTSPOT			3		// ホットスポットモード

// 通信速度設定
// 通信速度取得
#define	WL_CMDLABEL_RATE_AUTO				0		// 自動設定
#define	WL_CMDLABEL_RATE_1M					1		// 1Mbps
#define	WL_CMDLABEL_RATE_2M					2		// 2Mbps

// 暗号モード設定
// 暗号モード取得
#define	WL_CMDLABEL_WEP_NO					0		// 暗号未使用
#define	WL_CMDLABEL_WEP_RC4_40				1		// RC4(40bit)暗号モード
#define	WL_CMDLABEL_WEP_RC4_104				2		// RC4(104bit)暗号モード
#define	WL_CMDLABEL_WEP_RC4_128				3		// RC4(128bit)暗号モード

// ビーコンタイプ設定
// ビーコンタイプ取得
#define	WL_CMDLABEL_INCLUDE_SSID			0		// 標準モード
#define	WL_CMDLABEL_NOT_INCLUDE_SSID		1		// ビーコンにSSIDを含めない

// プローブレスポンス設定
// プローブレスポンス取得
#define	WL_CMDLABEL_RESPONSE_BC_PRBREQ		0		// 標準モード
#define	WL_CMDLABEL_NOT_RESPONSE_BC_PRBREQ	1		// ブロードキャストのSSIDを持つProbe Requestに応答しない

// プリアンブルタイプ設定
// プリアンブルタイプ取得
#define	WL_CMDLABEL_PREAMBLE_LONG			0		// Longプリアンブル
#define	WL_CMDLABEL_PREAMBLE_SHORT			1		// Shortプリアンブル

// 送信パワー設定
// 送信パワー取得
#define	WL_CMDLABEL_TXPOWER_0DBM			0		// 0dBm
#define	WL_CMDLABEL_TXPOWER_10DBM			1		// 10dBm

// メインアンテナ設定
// メインアンテナ取得
#define	WL_CMDLABEL_MAIN_ANTENNA_1			0		// メインアンテナ-アンテナ１
#define	WL_CMDLABEL_MAIN_ANTENNA_2			1		// メインアンテナ-アンテナ２

// ダイバシティ設定
// ダイバシティ取得
#define	WL_CMDLABEL_DIVERSITY_OFF			0		// ダイバシティ機能OFF
#define	WL_CMDLABEL_DIVERSITY_ON			1		// ダイバシティ機能ON
#define	WL_CMDLABEL_USE_MAIN_ANTENNA		0		// メインアンテナ使用
#define	WL_CMDLABEL_USE_SUB_ANTENNA			1		// サブアンテナ使用

// ビーコン送受信メッセージ設定
// ビーコン送受信メッセージ取得
#define	WL_CMDLABEL_BCNIND_OFF				0		// メッセージ機能OFF
#define	WL_CMDLABEL_BCNIND_ON				1		// メッセージ機能ON

// NULL応答モード設定
// NULL応答モード取得
#define	WL_CMDLABEL_NULLKEY_DISABLE			0		// NULL応答無し
#define	WL_CMDLABEL_NULLKEY_ENABLE			1		// NULL応答あり

// テスト信号
#define	WL_CMDLABEL_TEST_SIGNAL_OFF			0		// テスト送信停止
#define	WL_CMDLABEL_TEST_SIGNAL_ON			1		// テスト送信開始
#define	WL_CMDLABEL_TEST_SIGNAL_NOMOD		0		// 無変調(TRDAT=0)
#define	WL_CMDLABEL_TEST_SIGNAL_NOMOD_0		0		// 無変調(TRDAT=0)
#define	WL_CMDLABEL_TEST_SIGNAL_NOMOD_1		1		// 無変調(TRDAT=1)
#define	WL_CMDLABEL_TEST_SIGNAL_PN15		2		// PN15段
#define	WL_CMDLABEL_TEST_SIGNAL_01PTN_SCR_ON	3	// 01パターン(スクランブラON)
#define	WL_CMDLABEL_TEST_SIGNAL_01PTN_SCR_OFF	4	// 01パターン(スクランブラOFF)
#define	WL_CMDLABEL_TEST_SIGNAL_1M			0x0a	// 1MBPS
#define	WL_CMDLABEL_TEST_SIGNAL_2M			0x14	// 2MBPS


// STAステート
#define	WL_STA_SHUTDOWN						0x00
#define	WL_STA_IDLE							0x10
#define	WL_STA_IDLE_TEST					0x11
#define	WL_STA_IDLE_TEST2					0x12
#define	WL_STA_CLASS1						0x20
#define	WL_STA_CLASS2						0x30
#define	WL_STA_CLASS3						0x40


//-------------------------------------------------
//  致命的エラー情報ビット
//-------------------------------------------------
#define	WL_FATAL_ERR_NOT_ENOUGH_MEMORY			0x0001	// ヒープバッファの確保に失敗して、必要な処理が行えませんでした
#define	WL_FATAL_ERR_NOT_ENOUGH_MEMORY_MANCTRL	0x0002	// ヒープバッファの確保に失敗して、マネージメントフレームを送信しませんでした
#define	WL_FATAL_ERR_NOT_ENOUGH_MEMORY_DEFRAG	0x0004	// ヒープバッファの確保に失敗して、デフラグメントフレームを破棄しました
#define	WL_FATAL_ERR_NOT_ENOUGH_MEMORY_RXFRM	0x0008	// ヒープバッファの確保に失敗して、MP以外の受信フレームを破棄しました
#define	WL_FATAL_ERR_NOT_ENOUGH_MEMORY_RXMP		0x0010	// ヒープバッファの確保に失敗して、受信したMPフレームを破棄しました
#define	WL_FATAL_ERR_TXKEY_BUT_NOT_RXMP			0x0020	// キーを送信しましたが、MPフレームを受信していませんでした

//-------------------------------------------------
//  診断エラービット
//-------------------------------------------------
#define	WL_DIAG_ERR_MAC_REG					0x0001
#define	WL_DIAG_ERR_MAC_RAM					0x0002
#define	WL_DIAG_ERR_MAC_DMA					0x0004
#define	WL_DIAG_ERR_BBP_REG					0x0008
#define	WL_DIAG_ERR_EEPROM_ACC				0x0010
#define	WL_DIAG_ERR_EEPROM_CRC				0x0020
#define	WL_DIAG_ERR_ALARM					0x0040
#define	WL_DIAG_ERR_CHECKSUM				0x0080
#define	WL_DIAG_ERR_RF_REG					0x0100
#define	WL_DIAG_ERR_RF_LD					0x0200

#endif	// __WLCMDLABEL_H_
