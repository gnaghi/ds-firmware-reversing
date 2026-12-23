//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: MAC レジスタ 定義ファイル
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
#ifndef	__MAC_H_
#define	__MAC_H_


#define	NEW_SDV			1		// 新シリアルデバイスI/F
//#define	NEW_SDV			0		// 旧シリアルデバイスI/F

//-------------------------------------------------
//  Need Include files
//-------------------------------------------------

//-------------------------------------------------
//  レジスタ アドレス
//-------------------------------------------------
#define	MREG_VERSION			(MAC_REG_BASE + OFST_MREG_VERSION)				// MACバージョン
#define	MREG_CMD				(MAC_REG_BASE + OFST_MREG_CMD)					// MACコマンド
#define	MREG_CONFIG				(MAC_REG_BASE + OFST_MREG_CONFIG)				// MAC動作設定
#define	MREG_TXCONFIG			(MAC_REG_BASE + OFST_MREG_TXCONFIG)				// 送信動作設定
#define	MREG_RXCONFIG			(MAC_REG_BASE + OFST_MREG_RXCONFIG)				// 受信動作設定
#define	MREG_ISR				(MAC_REG_BASE + OFST_MREG_ISR)					// 割り込みステータス
#define	MREG_IMR				(MAC_REG_BASE + OFST_MREG_IMR)					// 割り込みマスク

#define	MREG_MAC_ADRS			(MAC_REG_BASE + OFST_MREG_MAC_ADRS)				// 自局MACアドレス
#define	MREG_MAC_ADRS0			(MAC_REG_BASE + OFST_MREG_MAC_ADRS0)			// 自局MACアドレス０
#define	MREG_MAC_ADRS1			(MAC_REG_BASE + OFST_MREG_MAC_ADRS1)			// 自局MACアドレス１
#define	MREG_MAC_ADRS2			(MAC_REG_BASE + OFST_MREG_MAC_ADRS2)			// 自局MACアドレス２
#define	MREG_BSSID				(MAC_REG_BASE + OFST_MREG_BSSID)				// BSSID
#define	MREG_BSSID0				(MAC_REG_BASE + OFST_MREG_BSSID0)				// BSSID０
#define	MREG_BSSID1				(MAC_REG_BASE + OFST_MREG_BSSID1)				// BSSID１
#define	MREG_BSSID2				(MAC_REG_BASE + OFST_MREG_BSSID2)				// BSSID２
#define	MREG_KSID				(MAC_REG_BASE + OFST_MREG_KSID)					// KSID
#define	MREG_AID				(MAC_REG_BASE + OFST_MREG_AID)					// AID
#define	MREG_RETRY_LIMIT		(MAC_REG_BASE + OFST_MREG_RETRY_LIMIT)			// 再送回数上限設定
#define	MREG_BASIC_RATE			(MAC_REG_BASE + OFST_MREG_BASIC_RATE)			// ベーシックレート設定
#define	MREG_TXPREAMBLE_TYPE	(MAC_REG_BASE + OFST_MREG_TXPREAMBLE_TYPE)		// プリアンブル設定

#define	MREG_BUF_SELECT			(MAC_REG_BASE + OFST_MREG_BUF_SELECT)			// Bufferマスク設定
#define	MREG_DS_MASK			(MAC_REG_BASE + OFST_MREG_DS_MASK)				// ToDS/FromDSマスク設定

#define	MREG_SET_POWER			(MAC_REG_BASE + OFST_MREG_SET_POWER)			// パワーステート
#define	MREG_SET_FORCE_POWER	(MAC_REG_BASE + OFST_MREG_SET_FORCE_POWER)		// 強制パワーステート
#define	MREG_MP_POWER_SEQ		(MAC_REG_BASE + OFST_MREG_MP_POWER_SEQ)			// MPパワー状態

#define	MREG_TSF_ENABLE			(MAC_REG_BASE + OFST_MREG_TSF_ENABLE)			// TSFタイマ許可
#define	MREG_TBTT_ENABLE		(MAC_REG_BASE + OFST_MREG_TBTT_ENABLE)			// TBTT開始
#define	MREG_NAV_ENABLE			(MAC_REG_BASE + OFST_MREG_NAV_ENABLE)			// NAV設定開始
#define	MREG_TMPTT_ENABLE		(MAC_REG_BASE + OFST_MREG_TMPTT_ENABLE)			// TMPTT許可

#define	MREG_TSF				(MAC_REG_BASE + OFST_MREG_TSF)					// TSFタイマ値
#define	MREG_TSF0				(MAC_REG_BASE + OFST_MREG_TSF0)					// TSFタイマ値０
#define	MREG_TSF1				(MAC_REG_BASE + OFST_MREG_TSF1)					// TSFタイマ値１
#define	MREG_TSF2				(MAC_REG_BASE + OFST_MREG_TSF2)					// TSFタイマ値２
#define	MREG_TSF3				(MAC_REG_BASE + OFST_MREG_TSF3)					// TSFタイマ値３
#define	MREG_NEXT_TBTT_TSF		(MAC_REG_BASE + OFST_MREG_NEXT_TBTT_TSF)		// 次のTBTTのTSFタイマ値
#define	MREG_NEXT_TBTT_TSF0		(MAC_REG_BASE + OFST_MREG_NEXT_TBTT_TSF0)		// 次のTBTTのTSFタイマ値０
#define	MREG_NEXT_TBTT_TSF1		(MAC_REG_BASE + OFST_MREG_NEXT_TBTT_TSF1)		// 次のTBTTのTSFタイマ値０
#define	MREG_NEXT_TBTT_TSF2		(MAC_REG_BASE + OFST_MREG_NEXT_TBTT_TSF2)		// 次のTBTTのTSFタイマ値０
#define	MREG_NEXT_TBTT_TSF3		(MAC_REG_BASE + OFST_MREG_NEXT_TBTT_TSF3)		// 次のTBTTのTSFタイマ値０
#define	MREG_RXED_TSF			(MAC_REG_BASE + OFST_MREG_RXED_TSF)				// 受信時TSFタイマ値
#define	MREG_RXED_TSF0			(MAC_REG_BASE + OFST_MREG_RXED_TSF0)			// 受信時TSFタイマ値０
#define	MREG_RXED_TSF1			(MAC_REG_BASE + OFST_MREG_RXED_TSF1)			// 受信時TSFタイマ値１
#define	MREG_RXED_TSF2			(MAC_REG_BASE + OFST_MREG_RXED_TSF2)			// 受信時TSFタイマ値２
#define	MREG_RXED_TSF3			(MAC_REG_BASE + OFST_MREG_RXED_TSF3)			// 受信時TSFタイマ値３

#define	MREG_TS_TXOFST			(MAC_REG_BASE + OFST_MREG_TS_TXOFST)			// TimeStamp送信オフセット値
#define MREG_TS_RXOFST			(MAC_REG_BASE + OFST_MREG_TS_RXOFST)			// TimeStamp受信オフセット値
#define	MREG_TIMEOUT			(MAC_REG_BASE + OFST_MREG_RESPONSE_TIMEOUT)		// ACKタイムアウト時間
#define	MREG_TIME_STS			(MAC_REG_BASE + OFST_MREG_TIME_STS)				// 時間ステータス
#define	MREG_NAV				(MAC_REG_BASE + OFST_MREG_NAV)					// NAV値

#define	MREG_BCN_ADRS			(MAC_REG_BASE + OFST_MREG_BCN_ADRS)				// Beaconバッファアドレス
#define	MREG_BCN_DTIM_OFST		(MAC_REG_BASE + OFST_MREG_BCN_DTIM_OFST)		// DTIMCountフィールドオフセット値
#define	MREG_BCN_PERIOD			(MAC_REG_BASE + OFST_MREG_BCN_PERIOD)			// BeaconPeriod値
#define	MREG_DTIM_PERIOD		(MAC_REG_BASE + OFST_MREG_DTIM_PERIOD)			// DTIMPeriod値
#define	MREG_DTIM_COUNT			(MAC_REG_BASE + OFST_MREG_DTIM_COUNT)			// DTIMCount
#define	MREG_PRE_TBTT			(MAC_REG_BASE + OFST_MREG_PRE_TBTT)				// PRE_TBTT割り込みタイミング設定
#define MREG_TBTT_TIMER			(MAC_REG_BASE + OFST_MREG_TBTT_TIMER)			// TBTT時間
#define MREG_TMPTT_TIMER		(MAC_REG_BASE + OFST_MREG_TMPTT_TIMER)			// TMPTT時間

#define	MREG_ACTZONE			(MAC_REG_BASE + OFST_MREG_ACTZONE)				// Active Zone Time
#define	MREG_WAVEUP_TIME0		(MAC_REG_BASE + OFST_MREG_WAVEUP_TIME0)			// Waveupに必要な時間０
#define	MREG_WAVEUP_TIME1		(MAC_REG_BASE + OFST_MREG_WAVEUP_TIME1)			// Waveupに必要な時間１
#define	MREG_WAVEUP_TIME2		(MAC_REG_BASE + OFST_MREG_WAVEUP_TIME2)			// Waveupに必要な時間２
#define	MREG_REST_TBTT			(MAC_REG_BASE + OFST_MREG_REST_TBTT)			// TBTTまでの残り時間
#define	MREG_MSEQ16				(MAC_REG_RBASE + OFST_MREG_MSEQ16)				// 乱数
#define	MREG_CCA_DELAY			(MAC_REG_BASE + OFST_MREG_CCA_DELAY)			// CCA検出遅延

#define MREG_RDY_TIMEOUT		(MAC_REG_BASE + OFST_MREG_RDY_TIMEOUT)			// 
#define MREG_RX_TIMEOUT			(MAC_REG_BASE + OFST_MREG_RX_TIMEOUT)			// 
#define MREG_TBTT_ACT_TIME		(MAC_REG_BASE + OFST_MREG_TBTT_ACT_TIME)		// 
#define	MREG_TBTT_WAKEUP_TIME	(MAC_REG_BASE + OFST_MREG_TBTT_WAKEUP_TIME)		// 
#define	MREG_TMPTT_ACT_TIME		(MAC_REG_BASE + OFST_MREG_TMPTT_ACT_TIME)		// 
#define MREG_TMPTT_WAKEUP_TIME	(MAC_REG_BASE + OFST_MREG_TMPTT_WAKEUP_TIME)	// 

#define	MREG_RF_WAKEUP_TIME		(MAC_REG_BASE + OFST_MREG_RF_WAKEUP_TIME)		//

#define	MREG_TXPE_HOLD			(MAC_REG_BASE + OFST_MREG_TXPE_HOLD)			// 
#define	MREG_TXDELAY			(MAC_REG_BASE + OFST_MREG_TXDELAY)				// 送信完了遅延
#define	MREG_RXDELAY			(MAC_REG_BASE + OFST_MREG_RXDELAY)
#define	MREG_TRXPRE_INTERVAL	(MAC_REG_BASE + OFST_MREG_TRXPRE_INTERVAL)

#define	MREG_RXBUF_STR			(MAC_REG_RBASE + OFST_MREG_RXBUF_STR)			// 受信バッファ開始アドレス
#define	MREG_RXBUF_END			(MAC_REG_RBASE + OFST_MREG_RXBUF_END)			// 受信バッファ終了アドレス

#define	MREG_RDMA_STR			(MAC_REG_RBASE + OFST_MREG_RDMA_STR)			// リードDMA開始アドレス 
#define	MREG_RDMA_CNT			(MAC_REG_RBASE + OFST_MREG_RDMA_CNT)			// リードDMAカウント
#define	MREG_RDMA_JUMP			(MAC_REG_RBASE + OFST_MREG_RDMA_JUMP)			// リードDMAジャンプアドレス 
#define	MREG_RDMA_JCNT			(MAC_REG_RBASE + OFST_MREG_RDMA_JUMP_CNT)		// リードDMAジャンプカウント
#define	MREG_RDMA_PORT			(MAC_DMA_BASE  + OFST_MREG_RDMA_PORT)			// リードDMAポート

#define	MREG_WDMA_STR			(MAC_REG_RBASE + OFST_MREG_WDMA_STR)			// ライトDMA開始アドレス
#define	MREG_WDMA_CNT			(MAC_REG_RBASE + OFST_MREG_WDMA_CNT)			// ライトDMA回数
#define	MREG_WDMA_JUMP			(MAC_REG_RBASE + OFST_MREG_WDMA_JUMP)			// ライトDMAジャンプアドレス
#define	MREG_WDMA_JCNT			(MAC_REG_RBASE + OFST_MREG_WDMA_JUMP_CNT)		// ライトDMAジャンプ回数
#define	MREG_WDMA_PORT			(MAC_DMA_BASE  + OFST_MREG_WDMA_PORT)			// ライトDMAポート

#define	MREG_RXBUF_CUR			(MAC_REG_BASE + OFST_MREG_RXBUF_CUR)			// 受信バッファ書き込みアドレス
#define	MREG_RXBUF_WCUR			(MAC_REG_BASE + OFST_MREG_RXBUF_WCUR)			// 受信バッファ書き込みアドレス(書き込み用)
#define	MREG_RXSTATUS			(MAC_REG_BASE + OFST_MREG_RX_STATUS)			// 受信ステータス
#define	MREG_RXBUF_BNR			(MAC_REG_BASE + OFST_MREG_RXBUF_BNR)			// 受信バッファ読み込みアドレス
#define	MREG_RXBUFOVF_TH		(MAC_REG_BASE + OFST_MREG_RXBUFOVF_TH)			// 受信バッファオーバーフロー閾値
#define	MREG_DEFRAG_OFST		(MAC_REG_BASE + OFST_MREG_DEFRAG_OFST)			// 

#define	MREG_CNTUP_ISR			(MAC_REG_BASE + OFST_MREG_CNTUP_ISR)			// カウントUP割り込みステータス
#define	MREG_CNTUP_IMR			(MAC_REG_BASE + OFST_MREG_CNTUP_IMR)			// カウントUP割り込みマスク
#define	MREG_CNTOVF_ISR			(MAC_REG_BASE + OFST_MREG_CNTOVF_ISR)			// カウントオーバーフロー割り込みステータス
#define	MREG_CNTOVF_IMR			(MAC_REG_BASE + OFST_MREG_CNTOVF_IMR)			// カウントオーバーフロー割り込みマスク

#define	MREG_RXCOUNTER			(MAC_REG_BASE + OFST_MREG_RXCOUNTER)			// 受信カウンタ

#define	MREG_RXPLCP_CRC_ERR		(MAC_REG_BASE + OFST_MREG_RXPLCP_CRC_ERR)		// 受信PLCP CRCエラーカウンタ
#define	MREG_RXPLCP_BDY_ERR		(MAC_REG_BASE + OFST_MREG_RXPLCP_BDY_ERR)		// 受信Length/Signalエラーカウンタ
#define	MREG_RXBUF_ERR			(MAC_REG_BASE + OFST_MREG_RXBUF_ERR)			// 受信Path/BufOvfエラーカウンタ
#define	MREG_RXFCS_OK_ERR		(MAC_REG_BASE + OFST_MREG_RXFCS_OK_ERR)			// 受信FCS OK/ERRカウンタ
#define	MREG_RXFC_ERR			(MAC_REG_BASE + OFST_MREG_RXFC_ERR)				// 受信FCエラーカウンタ
#define	MREG_RXRTS				(MAC_REG_BASE + OFST_MREG_RXRTS)				// 受信RTSカウンタ
#define	MREG_RXICV_OK_ERR		(MAC_REG_BASE + OFST_MREG_RXICV_OK_ERR)			// 受信ICV OK/ERRカウンタ
#define	MREG_DUP_ERR			(MAC_REG_BASE + OFST_MREG_DUP_ERR)				// 受信MP/Other 重複カウンタ
#define	MREG_ACK_ERR			(MAC_REG_BASE + OFST_MREG_ACK_ERR)				// ACKエラーカウンタ
#define	MREG_RXS_CNT			(MAC_REG_BASE + OFST_MREG_RXS_CNT)
#define	MREG_RES_CRR_CNT		(MAC_REG_BASE + OFST_MREG_RES_CRR_CNT_01)		// Key応答エラーカウンタ
#define	MREG_RES_CRR_CNT_01		(MAC_REG_BASE + OFST_MREG_RES_CRR_CNT_01)		// Key応答エラーカウンタ
#define	MREG_RES_CRR_CNT_23		(MAC_REG_BASE + OFST_MREG_RES_CRR_CNT_23)		// Key応答エラーカウンタ
#define	MREG_RES_CRR_CNT_45		(MAC_REG_BASE + OFST_MREG_RES_CRR_CNT_45)		// Key応答エラーカウンタ
#define	MREG_RES_CRR_CNT_67		(MAC_REG_BASE + OFST_MREG_RES_CRR_CNT_67)		// Key応答エラーカウンタ
#define	MREG_RES_CRR_CNT_89		(MAC_REG_BASE + OFST_MREG_RES_CRR_CNT_89)		// Key応答エラーカウンタ
#define	MREG_RES_CRR_CNT_AB		(MAC_REG_BASE + OFST_MREG_RES_CRR_CNT_AB)		// Key応答エラーカウンタ
#define	MREG_RES_CRR_CNT_CD		(MAC_REG_BASE + OFST_MREG_RES_CRR_CNT_CD)		// Key応答エラーカウンタ
#define	MREG_RES_CRR_CNT_EF		(MAC_REG_BASE + OFST_MREG_RES_CRR_CNT_EF)		// Key応答エラーカウンタ


#define	MREG_KEYIN_ADRS			(MAC_REG_BASE + OFST_MREG_KEYIN_ADRS)			// KEYデータキュー入力アドレス
#define	MREG_KEYOUT_ADRS		(MAC_REG_BASE + OFST_MREG_KEYOUT_ADRS)			// KEYデータキュー出力アドレス
#define	MREG_SLOT_CONFIG		(MAC_REG_BASE + OFST_MREG_SLOT_CONFIG)			// バックオフスロット設定
#define	MREG_TXQ				(MAC_REG_BASE + OFST_MREG_TXQ0)					// 送信キューアドレス
#define	MREG_TXQ0				(MAC_REG_BASE + OFST_MREG_TXQ0)					// 送信キュー０アドレス
#define	MREG_TXQ1				(MAC_REG_BASE + OFST_MREG_TXQ1)					// 送信キュー１アドレス
#define	MREG_TXQ2				(MAC_REG_BASE + OFST_MREG_TXQ2)					// 送信キュー２アドレス
#define	MREG_TXQ_CLOSE			(MAC_REG_BASE + OFST_MREG_TXQ_CLOSE)			// 送信キュー停止設定
#define	MREG_TXQ_OPEN			(MAC_REG_BASE + OFST_MREG_TXQ_OPEN)				// 送信キュー開始設定
#define	MREG_TXQ_MAP			(MAC_REG_BASE + OFST_MREG_TXQ_MAP)				// 送信キュー状態
#define	MREG_TXQ_RESET			(MAC_REG_BASE + OFST_MREG_TXQ_RESET)			// 送信キューリセット
#define	MREG_TXQ_CURR			(MAC_REG_BASE + OFST_MREG_TXQ_CURR)				// 送信カレント優先度

#define	MREG_MP_ADRS			(MAC_REG_BASE + OFST_MREG_MP_ADRS)				// MPアドレス
#define	MREG_MP_DUR				(MAC_REG_BASE + OFST_MREG_MP_DUR)				// Duration値
#define	MREG_MP_TXOP			(MAC_REG_BASE + OFST_MREG_MP_TXOP)				// TXOP値
#define MREG_MP_TMPTT			(MAC_REG_BASE + OFST_MREG_MP_TMPTT)				// TMPTT値
#define	MREG_MP_RESULT			(MAC_REG_BASE + OFST_MREG_MP_RESULT)			// MP終了時の応答結果

#define	MREG_TXSTATUS			(MAC_REG_BASE + OFST_MREG_TXSTATUS)				// 送信ステータス

#define	MREG_MDP_CONFIG			(MAC_REG_BASE + OFST_MREG_MDP_CONFIG)			// 
#define	MREG_WEP_CONFIG			(MAC_REG_BASE + OFST_MREG_WEP_CONFIG)			// 自動WEP機能設定
#define	MREG_DMA_CTRL			(MAC_REG_BASE + OFST_MREG_DMA_CTRL)				// 
#define	MREG_WDP_CTRL			(MAC_REG_BASE + OFST_MREG_WDP_CTRL)				// 
#define	MREG_SHUTDOWN			(MAC_REG_RBASE+ OFST_MREG_SHUTDOWN)
#define	MREG_WAKEUP_CTRL		(MAC_REG_BASE + OFST_MREG_WAKEUP_CTRL)

#define	MREG_MDP_JUMP_TST		(MAC_REG_BASE + OFST_MREG_MDP_JUMP_TST)			//
#define MREG_TX_TEST_MODE		(MAC_REG_BASE + OFST_MREG_TX_TEST_MODE)			// テストモード送信
#define	MREG_TXTST_CMD			(MAC_REG_BASE + OFST_MREG_TXTST_CMD)			// テスト送信コマンド
#define	MREG_TXTST_PARAM		(MAC_REG_BASE + OFST_MREG_TXTST_PARAM)			// テスト送信パラメータ
#define	MREG_MP_TEST			(MAC_REG_BASE + OFST_MREG_MP_TEST)				// MPテスト
#define	MREG_EN_DIRECT_CTL		(MAC_REG_BASE + OFST_MREG_EN_DIRECT_CTL)		// 
#define	MREG_SIGNAL_STATE		(MAC_REG_BASE + OFST_MREG_SIGNAL_STATE)			// 外部信号モニタレジスタ
#define MREG_SERIAL_DAT_SEL		(MAC_REG_RBASE + OFST_MREG_SERIAL_DAT_SEL)		// シリアル・データ選択
#define	MREG_SP_DIRECT			(MAC_REG_RBASE + OFST_MREG_SP_DIRECT)			//

#define	MREG_MAC_STATE			(MAC_REG_RBASE + OFST_MREG_MAC_STATE)			// MACステート
#define	MREG_TXS_TX_STATUS		(MAC_REG_RBASE + OFST_MREG_TXS_TX_STATUS)		// MAC送信ステート

#define	MREG_ANTENNA			(MAC_REG_RBASE + OFST_MREG_ANTENNA)				// アンテナ設定

#define MREG_BBP_CMD			(MAC_REG_RBASE + OFST_MREG_BBP_CMD)				// BBPアクセスコマンド
#define MREG_BBP_WDAT			(MAC_REG_RBASE + OFST_MREG_BBP_WDAT)			// BBP書き込みデータ
#define MREG_BBP_RDAT			(MAC_REG_RBASE + OFST_MREG_BBP_RDAT)			// BBP読み込みデータ
#define MREG_BBP_STS			(MAC_REG_RBASE + OFST_MREG_BBP_STS)				// BBPステータス
#define MREG_BBP_CFG			(MAC_REG_RBASE + OFST_MREG_BBP_CFG)				// BBPアクセスコンフィグレーション

#if	(NEW_SDV)
#define MREG_RF_CMD				(MAC_REG_RBASE + OFST_MREG_RF_CMD)				// RFアクセスコマンド
#define MREG_RF_DAT				(MAC_REG_RBASE + OFST_MREG_RF_DAT)				// RFデータ
#define MREG_RF_STS				(MAC_REG_RBASE + OFST_MREG_RF_STS)				// RFステータス
#define MREG_RF_CFG				(MAC_REG_RBASE + OFST_MREG_RF_CFG)				// RFアクセスコンフィグレーション
#else
#define MREG_RF_CMD				(MAC_REG_RBASE + OFST_MREG_RF_CMD)				// RFアクセスコマンド
#define MREG_RF_WDAT			(MAC_REG_RBASE + OFST_MREG_RF_WDAT)				// RF書き込みデータ
#define MREG_RF_RDAT			(MAC_REG_RBASE + OFST_MREG_RF_RDAT)				// RF読み込みデータ
#define MREG_RF_STS				(MAC_REG_RBASE + OFST_MREG_RF_STS)				// RFステータス
#define MREG_RF_CFG				(MAC_REG_RBASE + OFST_MREG_RF_CFG)				// RFアクセスコンフィグレーション
#endif

#define	MREG_SCF_DIRECT			(MAC_REG_RBASE + OFST_MREG_SCF_DIRECT)			// シリアル直接出力

#define MREG_ROM_CMD			(MAC_REG_RBASE + OFST_MREG_ROM_CMD)				// ROMアクセスコマンド
#define MREG_ROM_WDAT			(MAC_REG_RBASE + OFST_MREG_ROM_WDAT)			// ROM書き込みデータ
#define MREG_ROM_RDAT			(MAC_REG_RBASE + OFST_MREG_ROM_RDAT)			// ROM読み込みデータ
#define MREG_ROM_STS			(MAC_REG_RBASE + OFST_MREG_ROM_STS)				// ROMステータス
#define MREG_ROM_CFG			(MAC_REG_RBASE + OFST_MREG_ROM_CFG)				// ROMアクセスコンフィグレーション

#define	MREG_SLOT_MEASURE		(MAC_REG_BASE  + OFST_MREG_SLOT_MEASURE)
#define	MREG_CURR_SEQCTRL		(MAC_REG_BASE  + OFST_MREG_CURR_SEQCTRL)		// 現在のSeqCtrl値
#define	MREG_JUMP_TST			(MAC_REG_BASE  + OFST_MREG_JUMP_TST)			// 
 
#define	MREG_DDO				(MAC_REG_RBASE + OFST_MREG_DDO)					// テスト出力

#define	MREG_WDP_STR_BUF_ADRS	(MAC_REG_BASE  + OFST_MREG_WDP_BUF_STR_ADRS)
#define	MREG_WDP_CUR_BUF_ADRS	(MAC_REG_BASE  + OFST_MREG_WDP_CUR_BUF_ADRS)	// 現在の書き込みアドレス
#define	MREG_WDP_MSDU_END_ADRS	(MAC_REG_BASE  + OFST_MREG_WDP_MSDU_END_ADRS)

#define	MREG_LAST_RX_ADRS0		(MAC_REG_BASE  + OFST_MREG_LAST_RX_ADRS2)
#define	MREG_LAST_RX_ADRS1		(MAC_REG_BASE  + OFST_MREG_LAST_RX_ADRS2+2)
#define	MREG_LAST_RX_ADRS2		(MAC_REG_BASE  + OFST_MREG_LAST_RX_ADRS2+4)

#define	MREG_DCF_LAST_ADRS0		(MAC_MEM_BASE  + 0x1f70)						// 最後の受信したDCFのAdrs
#define	MREG_DCF_LAST_ADRS1		(MAC_MEM_BASE  + 0x1f72)						// 最後の受信したDCFのAdrs
#define	MREG_DCF_LAST_ADRS2		(MAC_MEM_BASE  + 0x1f74)						// 最後の受信したDCFのAdrs
#define	MREG_DCF_LAST_SEQCTRL	(MAC_MEM_BASE  + 0x1f76)						// 最後の受信したDCFのSeqCtrl
#define	MREG_MP_LAST_SEQCTRL	(MAC_MEM_BASE  + 0x1f7e)						// 最後の受信したMPのSeqCtrl

//-------------------------------------------------
//  新 レジスタ オフセット
//-------------------------------------------------
#define	OFST_MREG_VERSION			0x000		// MACバージョン
#define	OFST_MREG_CMD				0x004		// MACコマンド
#define	OFST_MREG_CONFIG			0x006		// MAC動作設定
#define	OFST_MREG_TXCONFIG			0x008		// 送信動作設定
#define	OFST_MREG_RXCONFIG			0x00A		// 受信動作設定

#define	OFST_MREG_ISR				0x010		// 割り込みステータス
#define	OFST_MREG_IMR				0x012		// 割り込みマスク

#define	OFST_MREG_MAC_ADRS			0x018		// 自局MACアドレス
#define	OFST_MREG_MAC_ADRS0			0x018		// 自局MACアドレス０
#define	OFST_MREG_MAC_ADRS1			0x01A		// 自局MACアドレス１
#define	OFST_MREG_MAC_ADRS2			0x01C		// 自局MACアドレス２
#define	OFST_MREG_BSSID				0x020		// BSSID
#define	OFST_MREG_BSSID0			0x020		// BSSID０
#define	OFST_MREG_BSSID1			0x022		// BSSID１
#define	OFST_MREG_BSSID2			0x024		// BSSID２
#define	OFST_MREG_KSID				0x028		// KSID
#define	OFST_MREG_AID				0x02A		// AID
#define	OFST_MREG_RETRY_LIMIT		0x02C		// 再送回数上限設定
#define	OFST_MREG_BASIC_RATE		0x02E		// ベーシックレート設定

#define	OFST_MREG_MDP_CONFIG		0x030
#define	OFST_MREG_WEP_CONFIG		0x032
#define	OFST_MREG_MOD_CTRL			0x034
#define	OFST_MREG_SHUTDOWN			0x036
#define	OFST_MREG_WAKEUP_CTRL		0x038

#define	OFST_MREG_SET_POWER			0x03C
#define	OFST_MREG_SET_FORCE_POWER	0x040

#define	OFST_MREG_MP_POWER_SEQ		0x048
#define	OFST_MREG_MSEQ16			0x044		// 乱数

#define	OFST_MREG_RXBUF_STR			0x050		// 受信バッファ開始アドレス
#define	OFST_MREG_RXBUF_END			0x052		// 受信バッファ終了アドレス
#define	OFST_MREG_RXBUF_CUR			0x054		// 受信バッファ書き込みアドレス
#define	OFST_MREG_RXBUF_WCUR		0x056		// 受信バッファ書き込みアドレス(書き込み用)
#define	OFST_MREG_RXBUF_BNR			0x05A		// 受信バッファ読み込みアドレス

#define	OFST_MREG_RDMA_STR			0x058		// リードDMAアドレス 
#define	OFST_MREG_RDMA_CNT			0x05C		// リードDMAカウント
#define	OFST_MREG_RDMA_JUMP			0x062		// リードDMAジャンプアドレス 
#define	OFST_MREG_RDMA_JUMP_CNT		0x064		// リードDMAジャンプカウント
#define	OFST_MREG_RDMA_PORT			0x060		// リードDMAポート

#define	OFST_MREG_WDMA_STR			0x068		// ライトDMA開始アドレス
#define	OFST_MREG_WDMA_CNT			0x06C		// ライトDMA回数
#define	OFST_MREG_WDMA_JUMP			0x074		// ライトDMAジャンプアドレス
#define	OFST_MREG_WDMA_JUMP_CNT		0x076		// ライトDMAジャンプ回数
#define	OFST_MREG_WDMA_PORT			0x070		// ライトDMAポート
#define	OFST_MREG_DMA_CTRL			0x078

#define	OFST_MREG_BCN_ADRS			0x080		// Beaconバッファアドレス
#define	OFST_MREG_BCN_DTIM_OFST		0x084		// DTIMCountフィールドオフセット値
#define	OFST_MREG_BCN_PERIOD		0x08C		// BeaconPeriod値
#define	OFST_MREG_DTIM_PERIOD		0x08E		// DTIMPeriod値
#define	OFST_MREG_DTIM_COUNT		0x088		// DTIMCount

#define	OFST_MREG_KEYIN_ADRS		0x094		// KEYデータキュー入力アドレス
#define	OFST_MREG_KEYOUT_ADRS		0x098		// KEYデータキュー出力アドレス
#define	OFST_MREG_SLOT_CONFIG		0x09C		// バックオフスロット設定
#define	OFST_MREG_TXQ0				0x0A0		// 送信キュー０アドレス
#define	OFST_MREG_TXQ1				0x0A4		// 送信キュー１アドレス
#define	OFST_MREG_TXQ2				0x0A8		// 送信キュー２アドレス
#define	OFST_MREG_TXQ_CLOSE			0x0AC		// 送信キュー停止設定
#define	OFST_MREG_TXQ_OPEN			0x0AE		// 送信キュー開始設定
#define	OFST_MREG_TXQ_MAP			0x0B0		// 送信キュー状態
#define	OFST_MREG_TXQ_RESET			0x0B4		// 送信キューリセット
#define	OFST_MREG_TXQ_CURR			0x0B6		// 送信カレント優先度

#define	OFST_MREG_TXSTATUS			0x0B8		// 送信ステータス
#define	OFST_MREG_TXERR_STATUS		0x0BA		// 送信エラーステータス
#define	OFST_MREG_TXPREAMBLE_TYPE	0x0BC		// 送信プリアンブルタイプ

#define	OFST_MREG_MP_ADRS			0x090		// MP アドレス
#define	OFST_MREG_MP_DUR			0x0C0		// MP Duratoin
#define	OFST_MREG_MP_TXOP			0x0C4		// MP TXOP
#define OFST_MREG_MP_TMPTT			0x118		// MP TMPTT
#define	OFST_MREG_MP_RESULT			0x0C8		// MP 結果PollBitmap

#define	OFST_MREG_BUF_SELECT		0x0D0		// Bufferマスク設定
#define	OFST_MREG_RESPONSE_CTRL		0x0D4
#define	OFST_MREG_BUFOVF_TH			0x0D8
#define	OFST_MREG_DEFRAG_OFST		0x0DA

#define	OFST_MREG_DS_MASK			0x0E0		// ToDS/FromDSマスク設定

#define	OFST_MREG_TSF_ENABLE		0x0E8		// TSFタイマ許可
#define	OFST_MREG_TBTT_ENABLE		0x0EA		// TBTT許可
#define	OFST_MREG_NAV_ENABLE		0x0EC		// NAV許可
#define	OFST_MREG_TMPTT_ENABLE		0x0EE		// TMPTT許可

#define	OFST_MREG_NEXT_TBTT_TSF		0x0F0		// NEXT TBTT TSFタイマ値
#define	OFST_MREG_NEXT_TBTT_TSF0	0x0F0		// NEXT TBTT TSFタイマ値0
#define	OFST_MREG_NEXT_TBTT_TSF1	0x0F2		// NEXT TBTT TSFタイマ値1
#define	OFST_MREG_NEXT_TBTT_TSF2	0x0F4		// NEXT TBTT TSFタイマ値2
#define	OFST_MREG_NEXT_TBTT_TSF3	0x0F6		// NEXT TBTT TSFタイマ値3
#define	OFST_MREG_TSF				0x0F8		// TSFタイマ値
#define	OFST_MREG_TSF0				0x0F8		// TSFタイマ値０
#define	OFST_MREG_TSF1				0x0FA		// TSFタイマ値１
#define	OFST_MREG_TSF2				0x0FC		// TSFタイマ値２
#define	OFST_MREG_TSF3				0x0FE		// TSFタイマ値３
#define	OFST_MREG_RXED_TSF			0x100		// 受信時TSFタイマ値
#define	OFST_MREG_RXED_TSF0			0x102		// 受信時TSFタイマ値０
#define	OFST_MREG_RXED_TSF1			0x104		// 受信時TSFタイマ値１
#define	OFST_MREG_RXED_TSF2			0x106		// 受信時TSFタイマ値２
#define	OFST_MREG_RXED_TSF3			0x108		// 受信時TSFタイマ値３

#define	OFST_MREG_NAV				0x10C		// NAV値

#define	OFST_MREG_PRE_TBTT			0x110		// PRE_TBTT割り込みタイミング設定
#define	OFST_MREG_MP_WAKEUP_TIME	0x114		//
#define OFST_MREG_TMPTT_TIMER		0x118		// TMPTT時間
#define OFST_MREG_TBTT_TIMER		0x11C		// TBTT時間

#define OFST_MREG_RDY_TIMEOUT		0x120
#define OFST_MREG_RX_TIMEOUT		0x122
#define OFST_MREG_TMPTT_ACT_TIME	0x124
#define	OFST_MREG_TMPTT_WAKEUP_TIME	0x126
#define	OFST_MREG_TBTT_ACT_TIME		0x128
#define OFST_MREG_TBTT_WAKEUP_TIME	0x12A

#define	OFST_MREG_RESPONSE_TIMEOUT	0x130		// ACKタイムアウト時間
#define	OFST_MREG_ACK_CCA_TIMEOUT	0x132
#define	OFST_MREG_ACTZONE			0x134

#define	OFST_MREG_TS_TXOFST			0x140		// TimeStamp送信オフセット値
#define OFST_MREG_TS_RXOFST			0x142		// TimeStamp受信オフセット値
#define	OFST_MREG_CCA_DELAY			0x144		// CCA検出遅延
#define	OFST_MREG_TXPE_HOLD			0x146
#define	OFST_MREG_TXDELAY			0x148		// 送信完了遅延
#define	OFST_MREG_RXDELAY			0x14A
#define	OFST_MREG_TRXPRE_INTERVAL	0x14C

#define	OFST_MREG_RF_WAKEUP_TIME	0x150
#define	OFST_MREG_MPACK_DELAY		0x154

#define OFST_MREG_BBP_CMD			0x158		// BBPアクセスコマンド
#define OFST_MREG_BBP_WDAT			0x15A		// BBP書き込みデータ
#define OFST_MREG_BBP_RDAT			0x15C		// BBP読み込みデータ
#define OFST_MREG_BBP_STS			0x15E		// BBPステータス
#define OFST_MREG_BBP_CFG			0x160		// BBPアクセスコンフィグレーション

#define	OFST_MREG_RF_CMD			0x17C		// RFアクセスコマンド
#define	OFST_MREG_RF_DAT			0x17E		// RFデータ
#define	OFST_MREG_RF_STS			0x180		// RFステータス
#define	OFST_MREG_RF_CFG			0x184		// RFコンフィグレーション

#define OFST_MREG_SCF_DIRECT		0x168		// シリアル直接出力

#define OFST_MREG_ROM_CMD			0x170		// ROMアクセスコマンド
#define OFST_MREG_ROM_WDAT			0x172		// ROM書き込みデータ
#define OFST_MREG_ROM_RDAT			0x174		// ROM読み込みデータ
#define OFST_MREG_ROM_STS			0x176		// ROMステータス
#define OFST_MREG_ROM_CFG			0x178		// ROMアクセスコンフィグレーション

#define	OFST_MREG_MP_BURST_TEST		0x190
#define	OFST_MREG_TX_TEST_MODE		0x194
#define	OFST_MREG_RX_TEST_MODE		0x198
#define	OFST_MREG_SIGNAL_STATE		0x19C		// 外部信号モニタレジスタ
#define	OFST_MREG_EN_DIRECT_CTL		0x1A0
#define	OFST_MREG_SERIAL_DAT_SEL	0x1A2
#define	OFST_MREG_SP_DIRECT			0x1A4

#define	OFST_MREG_CNTUP_ISR			0x1A8		// カウントUP割り込みステータス
#define	OFST_MREG_CNTUP_IMR			0x1AA		// カウントUP割り込みマスク
#define	OFST_MREG_CNTOVF_ISR		0x1AC		// カウントオーバーフロー割り込みステータス
#define	OFST_MREG_CNTOVF_IMR		0x1AE		// カウントオーバーフロー割り込みマスク

#define	OFST_MREG_RXCOUNTER			0x1B0		// 受信カウンタ

#define	OFST_MREG_RXPLCP_CRC_ERR	0x1B0		// 受信PLCPエラーカウンタ
#define	OFST_MREG_RXPLCP_BDY_ERR	0x1B2
#define	OFST_MREG_RXBUF_ERR			0x1B4
#define	OFST_MREG_RXFCS_OK_ERR		0x1B6		// 受信FCS OK/ERRカウンタ
#define	OFST_MREG_RXFC_ERR			0x1B8		// 受信FCエラーカウンタ
#define	OFST_MREG_RXRTS				0x1BA		// 受信RTSカウンタ
#define	OFST_MREG_RXICV_OK_ERR		0x1BC		// 受信ICV OK/ERRカウンタ
#define	OFST_MREG_DUP_ERR			0x1BE
#define	OFST_MREG_ACK_ERR			0x1C0		// ACKエラーカウンタ

#define	OFST_MREG_RXS_CNT			0x1C4

#define	OFST_MREG_RES_CRR_CNT_01	0x1D0
#define	OFST_MREG_RES_CRR_CNT_23	0x1D2
#define	OFST_MREG_RES_CRR_CNT_45	0x1D4
#define	OFST_MREG_RES_CRR_CNT_67	0x1D6
#define	OFST_MREG_RES_CRR_CNT_89	0x1D8
#define	OFST_MREG_RES_CRR_CNT_AB	0x1DA
#define	OFST_MREG_RES_CRR_CNT_CD	0x1DC
#define	OFST_MREG_RES_CRR_CNT_EF	0x1DE

#define	OFST_MREG_SLOT_MEASURE		0x208
#define	OFST_MREG_CURR_SEQCTRL		0x210
#define	OFST_MREG_MAC_STATE			0x214
#define	OFST_MREG_ISR_TEST_SET		0x21C
#define	OFST_MREG_MAIN_MUTE			0x220
#define	OFST_MREG_RX_RESP_DBG		0x224
#define	OFST_MREG_MAIN_ST			0x228
#define	OFST_MREG_BYTE_WORD_DIR		0x238
#define	OFST_MREG_TXS_TX_STATUS		0x23C
#define	OFST_MREG_JUMP_TST			0x244
#define	OFST_MREG_WDP_CONFIG		0x248
#define	OFST_MREG_LAST_RX_ADRS2		0x24C
#define	OFST_MREG_DDO				0x254

#define	OFST_MREG_LAST_RSSI			0x258
#define	OFST_MREG_WDP_STATUS		0x25C
#define	OFST_MREG_WDP_BYTE_COUNT	0x260
#define	OFST_MREG_WDP_BUF_STR_ADRS	0x264
#define	OFST_MREG_WDP_CUR_BUF_ADRS	0x268
#define	OFST_MREG_WDP_MSDU_STR_ADRS	0x26C
#define	OFST_MREG_WDP_MSDU_END_ADRS	0x270
#define	OFST_MREG_WDP_DEFRAG_CNT	0x274
#define	OFST_MREG_LAST_SEQCTRL		0x278
#define	OFST_MREG_RX_STATUS			0x27C
#define	OFST_MREG_WLESS_CTRL1		0x284
#define	OFST_MREG_WLESS_CTRL2		0x288
#define	OFST_MREG_ANTENNA			0x290
#define	OFST_MREG_TRF_CTRL			0x298
#define	OFST_MREG_TRF_TXRATE		0x2A4
#define	OFST_MREG_TRF_LEN_NORMAL	0x2A8
#define	OFST_MREG_TRF_LEN_SEL		0x2AC
#define	OFST_MREG_TRF_LEN_INPLCP	0x2B0

#define	OFST_MREG_LAST_RATESVC		0x2C4
#define	OFST_MREG_LAST_RAWLEN		0x2C8
#define	OFST_MREG_LAST_FC			0x2CC

//-------------------------------------------------
//  レジスタ 定義ラベル
//-------------------------------------------------
//-----------------------------
//  MACコマンド 定義ラベル
//-----------------------------
#define	MACCMD_RST_BBP				(0x0001 << 15)		// BBPリセット
#define	MACCMD_RST_MAC				(0x0001 << 14)		// MACリセット
#define	MACCMD_PWR_ACTIVE			(0x0000 <<  8)		// ACTIVE状態
#define	MACCMD_PWR_SLEEP1			(0x0001 <<  8)		// SLEEP LEVEL１状態
#define	MACCMD_PWR_SLEEP2			(0x0002 <<  8)		// SLEEP LEVEL２状態
#define	MACCMD_PWR_SLEEP3			(0x0003 <<  8)		// SLEEP LEVEL３状態
#define	MACCMD_RST_RX				(0x0001 <<  4)		// 受信リセット
#define	MACCMD_RST_TX				(0x0001 <<  3)		// 送信リセット
#define	MACCMD_START				(0x0001 <<  0)		// MACスタート

//-----------------------------
//  MAC動作設定 定義ラベル
//-----------------------------
#define	MACCFG_PWR_PS				(0x0001 <<  6)		// パワーセーブモード
#define	MACCFG_PWR_ACT				(0x0000 <<  6)		// アクティブモード
#define	MACCFG_WEP_NO				(0x0001 <<  3)		// 暗号未使用
#define	MACCFG_WEP_40				(0x0001 <<  3)		// RC4-40bit使用
#define	MACCFG_WEP_104				(0x0002 <<  3)		// RC4-104bit使用
#define	MACCFG_WEP_128				(0x0003 <<  3)		// RC4-128bit使用
#define	MACCFG_WEP_232				(0x0004 <<  3)		// RC4-232bit使用
#define	MACCFG_WORK_TEST			(0x0000 <<  0)		// テストモード
#define	MACCFG_WORK_PARENT			(0x0001 <<  0)		// 親機モード
#define	MACCFG_WORK_CHILD			(0x0002 <<  0)		// 子機モード
#define	MACCFG_WORK_HOTSPOT			(0x0003 <<  0)		// ホットスポットモード

#define	MACCFG_WEP_MASK				(0x0007 <<  3)		// 暗号モードマスク
#define	MACCFG_WORK_MASK			(0x0007 <<  0)		// 動作モードマスク

//-----------------------------
//  送信動作設定 定義ラベル
//-----------------------------
#define	TXCFG_INT_BCN				(0x0001 << 15)		// Beacon送信時の割り込み許可
#define	TXCFG_INT_MP				(0x0001 << 14)		// MP送信時の割り込み許可
#define	TXCFG_INT_MP_ACK			(0x0001 << 13)		// MP-ACK送信時の割り込み許可
#define	TXCFG_INT_RES_MP			(0x0001 << 12)		// MP応答時の割り込み許可

//-----------------------------
//  受信動作設定 定義ラベル
//-----------------------------
#define	RXCFG_NCHK_BCN_DUP			(0x0001 <<  7)		// Beaconの重複チェックしない
#define	RXCFG_RX_BCN				(0x0001 <<  6)		// 他のBeaconを受信する
#define	RXCFG_DIFF_BSSID_UC			(0x0001 <<  5)		// BSSIDが不一致の自局宛を受信する
#define	RXCFG_DIFF_BSSID_BC			(0x0001 <<  4)		// BSSIDが不一致のBCを受信する

//-----------------------------
//  割り込みステータス 定義ラベル
//-----------------------------
#define	MISR_PRE_TBTT				(0x0001 << 15)		// TBTT直前割り込み
#define	MISR_TBTT					(0x0001 << 14)		// TBTT割り込み
#define	MISR_ACTEND					(0x0001 << 13)		// ActiveZone終了割り込み
#define	MISR_MPEND					(0x0001 << 12)		// MPシーケンス終了割り込み
#define	MISR_RF_WAKEUP				(0x0001 << 11)		// RF Wakeup割り込み
#define	MISR_RDMA_END				(0x0001 <<  9)		// リードDMA終了割り込み
#define	MISR_WDMA_END				(0x0001 <<  8)		// ライトDMA終了割り込み
#define	MISR_START_TX				(0x0001 <<  7)		// 送信開始割り込み
#define	MISR_START_RX				(0x0001 <<  6)		// 受信開始割り込み
#define	MISR_ACKCNT_OVF				(0x0001 <<  5)		// ACKエラーカウンタオーバーフロー割り込み
#define	MISR_CNT_OVF				(0x0003 <<  4)		// カウンタオーバーフロー割り込み
#define	MISR_TXERR					(0x0001 <<  3)		// 送信エラー割り込み
#define	MISR_RXCNTUP				(0x0001 <<  2)		// 受信カウントアップ割り込み
#define	MISR_TXEND					(0x0001 <<  1)		// 送信終了割り込み
#define	MISR_RXEND					(0x0001 <<  0)		// 受信終了割り込み

//-----------------------------
//  割り込みマスク 定義ラベル
//-----------------------------
#define	MIMR_PRE_TBTT				(0x0001 << 15)		// TBTT直前割り込み
#define	MIMR_TBTT					(0x0001 << 14)		// TBTT割り込み
#define	MIMR_ACTEND					(0x0001 << 13)		// ActiveZone終了割り込み
#define	MIMR_MPEND					(0x0001 << 12)		// MPシーケンス終了割り込み
#define	MIMR_RF_WAKEUP				(0x0001 << 11)		// RF Wakeup割り込み
#define	MIMR_TXEND_TST				(0x0001 <<  9)		// テストモード送信終了割り込み
#define	MIMR_RXEND_TST				(0x0001 <<  8)		// テストモード受信終了割り込み
#define	MIMR_RDMA_END				(0x0001 <<  7)		// リードDMA終了割り込み
#define	MIMR_WDMA_END				(0x0001 <<  6)		// ライトDMA終了割り込み
#define	MIMR_CNT_OVF				(0x0001 <<  4)		// カウンタオーバーフロー割り込み
#define	MIMR_TXERR					(0x0001 <<  3)		// 送信エラー割り込み
#define	MIMR_RXCNTUP				(0x0001 <<  2)		// 受信カウントアップ割り込み
#define	MIMR_TXEND					(0x0001 <<  1)		// 送信終了割り込み
#define	MIMR_RXEND					(0x0001 <<  0)		// 受信終了割り込み

//-----------------------------
//  プリアンブル 定義ラベル
//-----------------------------
#define PRE_MP_LONG					(0x0000 <<  0)		// MPのプリアンブル設定(LONG)
#define PRE_MP_SHORT				(0x0001 <<  0)		// MPのプリアンブル設定(SHORT)
#define PRE_DCF_LONG				(0x0000 <<  1)		// DCFのプリアンブル設定(LONG)
#define PRE_DCF_SHORT				(0x0001 <<  1)		// DCFのプリアンブル設定(SHORT)
#define PRE_BEACON_LONG				(0x0000 <<  2)		// Beaconのプリアンブル設定(LONG)
#define PRE_BEACON_SHORT			(0x0001 <<  2)		// Beaconのプリアンブル設定(SHORT)

#define	BM_PRE_MP					(0x0001 <<  0)		// MPのプリアンブル設定マスク
#define	BM_PRE_DCF					(0x0001 <<  1)		// DCFのプリアンブル設定マスク
#define	BM_PRE_BEACON				(0x0001 <<  2)		// BEACONのプリアンブル設定マスク

//-----------------------------
//  ベーシックレート 定義ラベル
//-----------------------------
#define	BRS_2MBPS					(0x0001 <<  1)		// 2MBPSを使用
#define	BRS_1MBPS					(0x0001 <<  0)		// 1MBPSを使用

//-----------------------------
//  バッファーマスク 定義ラベル
//-----------------------------
#define	BF_OTHER_BSSID_PSPOLL		(0x0001 << 11)		// BSSIDが異なるPS-Pollフレームを格納する
#define	BF_OTHER_BSSID_MAN			(0x0001 << 10)		// BSSIDが異なるマネージメントフレームを格納する
#define	BF_BC_BSSID_MAN				(0x0001 <<  9)		// BSSIDがBCのマネージメントフレームを格納する
#define	BF_MP_NULLKEY				(0x0001 <<  8)		// MP-KeyData(NULL)を格納する
#define	BF_MP_ACK					(0x0001 <<  7)		// MP-ACKを格納する
#define	BF_CF_POLLACK_NULL			(0x0001 <<  6)		// CF-POLL+CF-ACK(NULL)を格納する
#define	BF_CF_POLL_NULL				(0x0001 <<  5)		// CF-POLL(NULL)を格納する
#define	BF_CF_ACK_NULL				(0x0001 <<  4)		// CF-ACK(NULL)を格納する
#define	BF_CF_POLLACK				(0x0001 <<  3)		// CF-POLL+CF-ACKを格納する
#define	BF_CF_POLL					(0x0001 <<  2)		// CF-POLLを格納する
#define	BF_CF_ACK					(0x0001 <<  1)		// CF-ACKを格納する
#define	BF_OTHER_BSSID_BEACON		(0x0001 <<  0)		// BSSIDが異なるBeaconを格納する

//-----------------------------
//  ToDS/FromDSマスク 定義ラベル
//-----------------------------
#define	BF_TOFROMDS_11				(0x0001 <<  3)		// ToDS=0,FromDS=0のフレームを格納しない
#define	BF_TOFROMDS_01				(0x0001 <<  2)		// ToDS=0,FromDS=1のフレームを格納しない
#define	BF_TOFROMDS_10				(0x0001 <<  1)		// ToDS=1,FromDS=0のフレームを格納しない
#define	BF_TOFROMDS_00				(0x0001 <<  0)		// ToDS=0,FromDS=0のフレームを格納しない

#define	TODS_FROMDS_PARENT			(BF_TOFROMDS_11 | BF_TOFROMDS_01 | BF_TOFROMDS_00)
#define	TODS_FROMDS_CHILD			(BF_TOFROMDS_11 | BF_TOFROMDS_10 | BF_TOFROMDS_00)
#define	TODS_FROMDS_HOTSPOT			(BF_TOFROMDS_11 | BF_TOFROMDS_10 | BF_TOFROMDS_00)
#define	TODS_FROMDS_TEST			(BF_TOFROMDS_11)

//-----------------------------
//  Shutdown 定義ラベル
//-----------------------------
#define	SHDWN_ENABLE				1					// Shutdown
#define	SHDWN_DISABLE				0					// Sleep

//-----------------------------
//  パワーステート 定義ラベル
//-----------------------------
#define	PWR_STS_ACTIVE				(0x0001 << 1)		// Active状態
#define	PWR_STS_SLEEP				(0x0001 << 0)		// Sleep状態

//-----------------------------
//  パワーステート 定義ラベル
//-----------------------------
#define	FPWR_STS_ENABLE				(0x0001 << 15)						// 強制パワー設定 ON
#define	FPWR_STS_DISABLE			(0x0000 << 15)						// 強制パワー設定 OFF
#define	FPWR_STS_ACTIVE				((0x0000 <<  0)|FPWR_STS_ENABLE)	// 強制Active
#define	FPWR_STS_SLEEP				((0x0001 <<  0)|FPWR_STS_ENABLE)	// 強制Sleep

//-----------------------------
//  MPパワーステート 定義ラベル
//-----------------------------
#define	MPPWR_WAKEUP				(0x0001 << 1)
#define	MPPWR_ACTIVATE				(0x0001 << 0)

//-----------------------------
//  TSFタイマイネーブル 定義ラベル
//-----------------------------
#define	TSFEN_ON					(0x0001 <<  0)		// TSFタイマON
#define	TSFEN_OFF					(0x0000 <<  0)		// TSFタイマOFFN

//-----------------------------
//  TBTTイネーブル 定義ラベル
//-----------------------------
#define	TBTTEN_ON					(0x0001 <<  0)		// TBTTタイマON
#define	TBTTEN_OFF					(0x0000 <<  0)		// TBTTタイマOFF

#define	TBTTFEN_ON					(0x0001 <<  1)		// Force TBTTタイマON
#define	TBTTFEN_OFF					(0x0000 <<  1)		// Force TBTTタイマOFF

//-----------------------------
//  NAVイネーブル 定義ラベル
//-----------------------------
#define	NAV_ON						(0x0001 <<  0)		// NAV ON
#define	NAV_OFF						(0x0000 <<  0)		// NAV OFF
#define	NAV_CFP_BCN_ON				(0x0001 <<  1)		// CFP Beacon NAV(0xFFFF) ON
#define	NAV_CFP_BCN_OFF				(0x0001 <<  1)		// CFP Beacon NAV(0xFFFF) OFF
#define	NAV_IGNORE					(0x0001 <<  2)		// Ignore NAV when tx ACK/CTS/Key
#define NAV_CNT_HOLD				(0x0001 <<  4)		// Hold NAV counter				
#define	NAV_IGNORE_KEYRESPONSE		(0x0001 <<  5)		// Key応答でNAVを無視

//-----------------------------
//  暗号イネーブル 定義ラベル
//-----------------------------
#define	WEP_CFG_ON					(0x8000)			// 暗号ON
#define	WEP_CFG_OFF					(0x0000)			// 暗号OFF

//-----------------------------
//  TimeStamp送信オフセット 定義ラベル
//-----------------------------
#define	TS_TXOFST_1M				(0x00e6 * 0x0001)			// 1Mbps : 0xe6
#define	TS_TXOFST_2M_L				(0x0085 * 0x0001)			// 2Mbps, Long : 0x85
#define	TS_TXOFST_2M_S				(0x0026 * 0x0001)			// 2Mbps, Short : 0x26

#define	TS_TXOFST_BCN_1M			(TS_TXOFST_1M   * 0x0001)	// Beacon用
#define	TS_TXOFST_BCN_2M_L			(TS_TXOFST_2M_L * 0x0001)
#define	TS_TXOFST_BCN_2M_S			(TS_TXOFST_2M_S * 0x0001)
#define	TS_TXOFST_PRB_1M			(TS_TXOFST_1M   * 0x0100)	// Probe Response用
#define	TS_TXOFST_PRB_2M_L			(TS_TXOFST_2M_L * 0x0100)
#define	TS_TXOFST_PRB_2M_S			(TS_TXOFST_2M_S * 0x0100)

//-----------------------------
//  TimeStamp受信オフセット 定義ラベル
//-----------------------------
#define	TS_RXOFST_2M				(0x0001 <<  8)		// TimpStampの受信オフセット値(2MBPS)
#define	TS_RXOFST_1M				(0x0001 <<  0)		// TimpStampの受信オフセット値(2MBPS)

//-----------------------------
//  時間ステータス 定義ラベル
//-----------------------------
#define	TMSTS_TX					(0x0001 <<  1)		// 送信中
#define	TMSTS_RX					(0x0001 <<  0)		// 受信中

//-----------------------------
//  BCNアドレス 定義ラベル
//-----------------------------
#define	BCNADRS_EN					(0x0001 << 15)		// Beacon送信許可
#define	BCNADRS						(0x0001 <<  0)		// Beaconフレーム格納アドレス

//-----------------------------
//  BCN PARAMオフセット 定義ラベル
//-----------------------------
#define	BCNPARAM_DTIM				(0x0001 <<  0)		// DTIMCount位置オフセット

//-----------------------------
//  受信ステータス 定義ラベル
//-----------------------------
#define	RXSTS_MATCHBSSID			(0x0001 << 15)		// BSSIDが一致するフレーム受信
#define	RXSTS_TX_KEY				(0x0001 << 14)		// KeyData送信(ファーム設定)
#define	RXSTS_POLLED_MP				(0x0001 << 13)		// PolledMPSeq(ファーム設定)
#define	RXSTS_KEY_IN				(0x0001 << 12)		// KeyIn状態(ファーム設定)
#define	RXSTS_KEY_OUT				(0x0001 << 11)		// KeyOut状態(ファーム設定)
#define	RXSTS_ICV_ERR				(0x0001 << 10)		// ICVエラー
#define RXSTS_INCOMPLETE			(0x0001 <<  9)		// MSDUの一部
#define	RXSTS_MOREFRAG				(0x0001 <<  8)		// MoreFrag
#define	RXSTS_FRAGCNT				(0x0001 <<  4)		// defragmentしたMPDUの個数
#define	RXSTS_BEACON				(0x0001 <<  0)		// ビーコンフレーム
#define	RXSTS_MAN					(0x0000 <<  0)		// MANAGEMENTフレーム
#define	RXSTS_PSPOLL				(0x0005 <<  0)		// PS-POLLフレーム
#define	RXSTS_CFEND					(0x0006 <<  0)		// CF-ENDフレーム
#define	RXSTS_CTRL					(0x0008 <<  0)		// CTRLフレーム
#define	RXSTS_MP					(0x000C <<  0)		// MPフレーム
#define	RXSTS_MPACK					(0x000D <<  0)		// MP-ACKフレーム
#define	RXSTS_KEY					(0x000E <<  0)		// Keyフレーム
#define	RXSTS_NULLKEY				(0x000F <<  0)		// NULLKEYフレーム
#define	RXSTS_DATA					(0x0008 <<  0)		// データフレーム

#define	RXSTS_FRAGCNT_MASK			(0x000F * RXSTS_FRAGCNT)	// DefragCountマスク
#define	RXSTS_FRAME_TYPE_MASK		(0x000F)			// Frame Typeマスク

//-----------------------------
//  受信カウンタスータス 定義ラベル
//-----------------------------
#define	RXCNTSTS_MPDUP				(0x0001 << 12)		// 重複エラー
#define	RXCNTSTS_EXMPDUP			(0x0001 << 11)		// 重複エラー
#define	RXCNTSTS_ICV_OK				(0x0001 << 10)		// ICVエラー
#define	RXCNTSTS_ICV_ERR			(0x0001 <<  9)		// ICVエラー
#define RXCNTSTS_RTS				(0x0001 <<  8)		// 自局宛RTS
#define	RXCNTSTS_FC_ERR				(0x0001 <<  7)		// FrameCtrlエラー
#define RXCNTSTS_FCS_OK				(0x0001 <<  6)		// FCSOK
#define	RXCNTSTS_FCS_ERR			(0x0001 <<  5)		// FCSエラー
#define	RXCNTSTS_BUF_PATH_ERR		(0x0001 <<  4)		// バッファ書き込みエラー
#define	RXCNTSTS_BUF_OVF_ERR		(0x0001 <<  3)		// バッファオーバーフローエラー
#define	RXCNTSTS_LENGTH_ERR			(0x0001 <<  2)		// 長さエラー
#define	RXCNTSTS_SIGNAL_ERR			(0x0001 <<  1)		// 非サポートレートエラー
#define	RXCNTSTS_PLCP_ERR			(0x0001 <<  0)		// PLCPエラー

//-----------------------------
//  送信キュー 定義ラベル
//-----------------------------
#define	TXQ_ENABLE					(0x0001 << 15)		// 送信キューイング
#define	TXQ_RESUME					(0x0001 << 14)		// Resume送信
#define	TXQ_CTRL					(0x0001 << 13)		// CTRLフレーム指定
#define	TXQ_PRBRES					(0x0001 << 12)		// PrbResフレーム指定

//-----------------------------
//  送信キュークローズ 定義ラベル
//-----------------------------
#define	TXQ_CLOSE_TXQ2				(0x0001 <<  3)		// TXQ2の送信キューをブロック
#define	TXQ_CLOSE_TXQ1				(0x0001 <<  2)		// TXQ1の送信キューをブロック
#define	TXQ_CLOSE_MP				(0x0001 <<  1)		// MP  の送信キューをブロック
#define	TXQ_CLOSE_TXQ0				(0x0001 <<  0)		// TXQ0の送信キューをブロック

//-----------------------------
//  送信キューオープン 定義ラベル
//-----------------------------
#define	TXQ_OPEN_TXQ2				(0x0001 <<  3)		// TXQ2の送信キューをオープン
#define	TXQ_OPEN_TXQ1				(0x0001 <<  2)		// TXQ1の送信キューをオープン
#define	TXQ_OPEN_MP					(0x0001 <<  1)		// MP  の送信キューをオープン
#define	TXQ_OPEN_TXQ0				(0x0001 <<  0)		// TXQ0の送信キューをオープン

//-----------------------------
//  送信キューマップ 定義ラベル
//-----------------------------
#define	TXQ_NBLOCK_TXQ2				(0x0001 <<  3)		// TXQ2はオープン
#define	TXQ_NBLOCK_TXQ1				(0x0001 <<  2)		// TXQ1はオープン
#define	TXQ_NBLOCK_MP				(0x0001 <<  1)		// MP  はオープン
#define	TXQ_NBLOCK_TXQ0				(0x0001 <<  0)		// TXQ0はオープン

//-----------------------------
//  送信キューリセット 定義ラベル
//-----------------------------
#define	TXQ_RST_KEYIN				(0x0001 <<  7)		// KEYをリセット
#define	TXQ_RST_KEYOUT				(0x0001 <<  6)		// KEYをリセット
#define	TXQ_RST_TXQ2				(0x0001 <<  3)		// TXQ2をリセット
#define	TXQ_RST_TXQ1				(0x0001 <<  2)		// TXQ1をリセット
#define	TXQ_RST_MP					(0x0001 <<  1)		// MP  をリセット
#define	TXQ_RST_TXQ0				(0x0001 <<  0)		// TXQ0をリセット

//-----------------------------
//  送信キューカレント 定義ラベル
//-----------------------------
#define	TXQ_CURR_BEACON				(0x0001 <<  4)		// Beaconを送信
#define	TXQ_CURR_TXQ2				(0x0001 <<  3)		// TXQ2を送信
#define	TXQ_CURR_TXQ1				(0x0001 <<  2)		// TXQ1を送信
#define	TXQ_CURR_MP					(0x0001 <<  1)		// MP  を送信
#define	TXQ_CURR_TXQ0				(0x0001 <<  0)		// TXQ0を送信

//-----------------------------
//  送信ステータス 定義ラベル
//-----------------------------
#define	TXSTS_NORMAL				(0x0000 <<  8)		// 通常フレーム
#define	TXSTS_BEACON				(0x0003 <<  8)		// ビーコンフレーム
#define	TXSTS_KEY					(0x0004 <<  8)		// Keyフレーム
#define	TXSTS_MP					(0x0008 <<  8)		// MPフレーム
#define	TXSTS_NULL					(0x0009 <<  8)		// NULLフレーム
#define	TXSTS_MPACK					(0x000B <<  8)		// MP-ACKフレーム
#define	TXSTS_RETRY_ERR				(0x0001 <<  1)		// 再送回数の上限を超えた
#define	TXSTS_FINISH				(0x0001 <<  0)		// フレームを消去した

#define	TXSTS_FRAME_TYPE_MASK		(0x000F <<  8)		// Frame Typeマスク

//-----------------------------
//  送信テストモード
//-----------------------------
#define	TXTEST_NOSEQCTRL			(0x0001 <<  2)		// SeqCtrlをつけない
#define	TXTEST_NOFCS				(0x0001 <<  1)		// FCSをつけない
#define	TXTEST_TX					(0x0001 <<  0)		// テスト送信

//-----------------------------
//  外部信号 定義ラベル
//-----------------------------
#define	SIGNAL_STATE_RXPE			(0x0001 <<  7)		// RX_PE
#define	SIGNAL_STATE_TXPE			(0x0001 <<  6)		// TX_PE
#define	SIGNAL_STATE_PLL_LOCK		(0x0001 <<  2)		// PLL Lock
#define	SIGNAL_STATE_TRRDY			(0x0001 <<  1)		// TRRDY
#define	SIGNAL_STATE_CCA			(0x0001 <<  0)		// CCA

//-----------------------------
//  外部信号制御 定義ラベル
//-----------------------------
#define	ENG_RXPE_SET_HIGH			((0x0001 << 7)|ENG_RXPE_ENABLE)
#define	ENG_RXPE_SET_LOW			((0x0001 << 6)|ENG_RXPE_ENABLE)
#define	ENG_RXPE_ENABLE				(0x0001 << 5)		// 制御ON
#define	ENG_RXPE_DISABLE			(0x0000 << 5)		// 制御OFF
#define	ENG_TXPE_SET_HIGH			((0x0001 << 3)|ENG_TXPE_ENABLE)
#define	ENG_TXPE_SET_LOW			((0x0001 << 2)|ENG_TXPE_ENABLE)
#define	ENG_TXPE_ENABLE				(0x0001 << 1)		// 制御ON
#define	ENG_TXPE_DISABLE			(0x0000 << 1)		// 制御OFF

//-----------------------------
//  WakeUp コントロール
//-----------------------------
#define	WAKEUP_CTRL_SLP_MPACK		(0x0001 <<  3)		// MP-ACK受信時にSleepへ移行する
#define	WAKEUP_CTRL_SLP_MPKEY		(0x0001 <<  2)		// MP-Key応答中にStandbyへ移行する
#define	WAKEUP_CTRL_WAKEUP_TMPTT	(0x0001 <<  1)		// TMPTTが0になる直前にActiveへ移行する
#define	WAKEUP_CTRL_WAKEUP_TBTT		(0x0001 <<  0)		// TBTTの直前にActiveへ移行する

//-----------------------------
//  MACステート
//-----------------------------
#define	MAC_STATE_STANDBY			0
#define	MAC_STATE_IDLE				1
#define	MAC_STATE_PRETX				2
#define	MAC_STATE_TX				3
#define	MAC_STATE_POSTTX			4
#define	MAC_STATE_WAIT				5
#define	MAC_STATE_RX				6
#define	MAC_STATE_PRERSP			7
#define	MAC_STATE_RESP				8
#define	MAC_STATE_SLEEP				9

//-----------------------------
//  シリアルデバイス 定義ラベル
//-----------------------------
#define	SRLDEV_CMD					(0x0001 << 12)			// コマンド
#define	SRLBBP_CMD_WRITE			(0x0005 * SRLDEV_CMD)	// 書き込みコマンド
#define	SRLBBP_CMD_READ				(0x0006 * SRLDEV_CMD)	// 読み込みコマンド
#define	SRLROM_CMD_READ				(0x0006 * SRLDEV_CMD                         )	// 読み出しコマンド (ROM)
#define	SRLROM_CMD_WRITE_EN			(0x0004 * SRLDEV_CMD + 0xC0 * SRLDEV_CMD_ADRS)	// 書き込み可能コマンド (ROM)
#define	SRLROM_CMD_WRITE			(0x0005 * SRLDEV_CMD                         )	// 書き込みコマンド (ROM)
#define	SRLROM_CMD_WRITE_ALL		(0x0004 * SRLDEV_CMD + 0x40 * SRLDEV_CMD_ADRS)	// 全アドレス書き込みコマンド (ROM)
#define	SRLROM_CMD_WRITE_DIS		(0x0004 * SRLDEV_CMD + 0x00 * SRLDEV_CMD_ADRS)	// 書き込み禁止コマンド (ROM)
#define	SRLROM_CMD_ERASE			(0x0007 * SRLDEV_CMD                         )	// 消去コマンド (ROM)
#define	SRLROM_CMD_ERASE_ALL		(0x0004 * SRLDEV_CMD + 0x80 * SRLDEV_CMD_ADRS)	// チップ消去コマンド (ROM)
#define	SRLDEV_CMD_ADRS				(0x0001 <<  0)			// アドレス
#define	SRLDEV_STS_PROPE			(0x0001 <<  5)			// アクセス禁止
#define	SRLDEV_STS_RETRY			(0x0001 <<  3)			// リトライ中
#define	SRLDEV_STS_ACSING			(0x0001 <<  2)			// アクセス中
#define	SRLDEV_STS_REQING			(0x0001 <<  1)			// 処理待ち中
#define	SRLDEV_STS_BUSY				(0x0001 <<  0)			// コマンド処理中
#define	SRLDEV_CFG_ERASE_PERIOD		(0x0001 <<  8)			// 消去時間
#define	SRLDEV_CFG_ADRSBITCNT		(0x0001 <<  4)			// アドレスビット数
#define	SRLDEV_CFG_NOCMD			(0x0001 <<  2)			// コマンドデータなし
#define	SRLDEV_CFG_DATA12BIT		(0x0001 <<  1)			// データ12ビット幅
#define	SRLDEV_CFG_DATA8BIT			(0x0001 <<  0)			// データ 8ビット幅
#define	SRLDEV_CFG_DATA16BIT		(0x0000 <<  0)			// データ16ビット幅
#define	SRLROM_SIZE_256W			256						// ROMサイズ


//-----------------------------
//  RFデバイス CMD 定義ラベル
//-----------------------------
#define	SDV_RF_WRITE				(0x0001 << 15)			// RF Writeアクセス
#define	SDV_RF_READ					(0x0000 << 15)			// RF Readアクセス
#define	SDV_RF_DAT_H				(0x0001 <<  0)			// RF データ(HIGH30-16)

//-----------------------------
//  RFデバイス DAT 定義ラベル
//-----------------------------
#define	SDV_RF_DAT_L				(0x0001 <<  0)			// RF データ(HIGH30-16)

//-----------------------------
//  RFデバイス STS 定義ラベル
//-----------------------------
#define	SDV_RF_BUSY					(0x0001 <<  0)			// RF BUSY

//-----------------------------
//  RFデバイス CFG 定義ラベル
//-----------------------------
#define	SDV_RF_CLK_8M				(0x0001 << 14)			// 8.257MHz
#define	SDV_RF_CLK_4M				(0x0000 << 14)			// 4.1285MHz
#define	SDV_RF_ADD_CLK				(0x0001 <<  8)			
#define	SDV_RF_BITCOUNT				(0x0001 <<  0)			// 送信ビット数







//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//
//
//                         BBP レジスタ
//
//
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

//-------------------------------------------------
//  レジスタ アドレス
//-------------------------------------------------
#define	BBPREG_CCA_MODE				0x13
#define	BBPREG_ED_TH				0x35
#define	BBPREG_AGC_LIMIT			0x2E



//-----------------------------
//  CCAモード 定義ラベル
//-----------------------------
#define	BP_CCA_MODE_0				0
#define	BP_CCA_MODE_1				1
#define	BP_CCA_MODE_2				2
#define	BP_CCA_MODE_3				3

#endif	// __MAC_H_

