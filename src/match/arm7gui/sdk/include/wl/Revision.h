//======================== START OF FILE DESCRIPTION  ==========================
//
//  DESCRIPTION: Revisoin Information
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
//  DATE:       Rev.	NAME:	 WHAT CHANGED:
//  06/30/2003	0.01.00	Seyama	 Creation
//  08/01/2003	0.02.00	Seto	 Add file
//								 ScmdARM9.c.h/IOIFARM9.c.h/HOSTIFARM7.c.h/
//								 CmdProcessor.c.h/WManager.c.h			
//	08/05/2003	0.03.00	Sugiyama Modify MM command. Add DMA command.
//	08/19/2003	0.04.00	Seto	 Modify CmdProcessor.c.h--->CmdP.c.h
//								 Modify WManager.c.h    --->WManCmdP.c.h
//								 Select Copy DMA or CPU or Mem Default Mem
//								 Modify ScmdIF
//	08/21/2003	0.05.00	Seto	 Modify Scmd Buffer
//								 Modify Host IF Scmd Display Level 
//  08/22/2003  0.06.00 Seyama   ヒープバッファ参照関数、マクロ追加
//	08/25/2003	0.07.00 Seto	 MacRegisterアクセス時のWait数変更
//								 MacRegister R/W禁止レジスタの処理追加 
//								 初期時、MacのRevision表示の追加
//
//------------------------------------------------------------------------------
//	8月25日提出のファームRevisionは0.07.00
//------------------------------------------------------------------------------
//
//	08/26/2003	0.08.00	Sugiyama Lcd.c, Lcd.h, Font.c, Font.h, 
//								 FontPrint.c, FontPrint.h追加
//  09/01/2003  0.09.00 Seyama   Wireless LibraryとApplicationに分離
//                               アプリ用のタスクを追加できるようにTaskManを修正
//                               アプリ用のヒープバッファ管理変数を追加できるようにBufManを修正
//                               ヒープバッファ領域をアプリから設定可能にした
//                               WLの作業領域をアプリから設定可能にした
//                               ROM,CPU_WORK内のメモリマップ変更
//  09/05/2003  0.10.00 Seyama   WLコマンドI/F追加
//                               WLパラメータ設定取得コマンド追加
//                               WLデバイスコマンド追加
//                               WL MLMEコマンド追加
//                               WL MAコマンド追加
//                               MAC レジスタ追加
//                               シリアルデバイス-BBPアクセス関数追加
//  09/05/2003  0.11.00 Sugiyama カートリッジROMから実行できるようにUART初期化、ROM登録コード修正
//								 キー入力コマンドにおいてBBP項目追加
//  09/11/2003  0.12.00 Seyama   RFコマンド、ROMコマンド追加
//                               シリアルデバイスの初期化値修正
//                               チャンネル設定コマンド、RF初期化コマンド追加
//                               WLテスト用WM追加、Child用WM追加
//  09/12/2003  0.13.00 Seyama   WMコマンド - Confirmの不正なcode値を修正
//                                            MA.Confirm、MA.Indicateのcode値を修正
//                               無線パラメータ初期値設定追加
//  09/16/2003  0.14.00  Seto    WMTst.c.hを追加
//                               
//  09/16/2003  0.14.00 Seto     WMTst.c.hを追加
//	09/17/2003	0.15.00 Seto	 WMTst用ダミーデータ作成シリアルコマンド追加
//	09/17/2003	0.16.00 Sugiyama シリアルコマンドMM,BTXT追加修正
//
//------------------------------------------------------------------------------
//	9月17日提出のファームRevisionは0.16.00
//------------------------------------------------------------------------------
//
//	09/22/2003	0.17.00 Seto	 WMTst用Confirm & Indicationの追加
//								 Host I/FコマンドのMACRegReadのバグ修正
//  09/12/2003  0.18.00  Seyama  DeAuth.Confirm,DisAss.Confirmのタスクを削除
//                               Preambleタイプコマンド追加
//                               MA実装
//                               Defragment追加
//	09/24/2003	0.19.00	Seto	 Wireless Managerコマンド仕様書Rev0.05aの仕様に
//								 Host IFを合わせる
//  09/24/2003  0.20.00 Seyama   検証用WM追加。無変調コマンド追加。Diag追加。
//  09/29/2003  0.21.00 Sugiyama キー入力コマンド（RFTest追加）
//  09/30/2003  0.22.00 Seyama   MAC DMA診断追加
//  10/01/2003  0.23.00 Seto     EEPROM診断追加、HOST IFのBBP関連コードの修正
//  10/02/2003  0.24.00 Seyama   FETコマンドサポート
//                               BBPレジスタR/W診断追加
//								 EEPROMメモリマップ作成
//                               初期値をEEPROMからロード
//                               Hotspot用WM追加
//  10/03/2003  0.25.00 Sugiyama Ping追加、接続画面追加
//  10/06/2003  0.26.00 Seyama   ホットスポット用WM追加、修正
//
//------------------------------------------------------------------------------
//	10月7日提出のファームRevisionは0.26.00
//------------------------------------------------------------------------------
//
//  10/08/2003  0.27.00 Sugiyama BBPRegisterダンプ、メニュー追加、Pingメニュー修正
//                               ユニキャスト、マルチキャスト送信メニュー追加
//  10/10/2003  0.28.00 Sugiyama BBP初期値変更, RFレジスタの初期化バグ修正
//                               PingDemoメニュー修正, OtherメニューにDumpBBPReg,DumpEEPROMを追加
//  10/15/2003  0.29.00 Seto	 WlTest02_05.c.hを追加(デバイス＆パラメータ＆MLME＆MAの各コマンドのテスト追加)
//  10/15/2003  0.30.00 Seyama   WlTest.c/hを追加(親機動作テスト追加)
//  10/21/2003  0.31.00 Seyama   WlTest06.cを追加(子機動作テスト追加) Rev0.02動作確認完了
//  10/22/2003  0.31.01 Seyama   WmParent.cをAPとして動作できるように修正。
//                               MLME-Start.RequestにBasicRateSetとSupport Rate Setを追加。
//  10/23/2003  0.31.02 Seyama   VBlankを多重割り込み許可に変更。
//                               HeapBuf関連関数のデバッグ情報強化
//                               SupRateElementに１つしか要素が無いとき、見つからなくなるバグ修正。
//  10/23/2003  0.31.03 Seto     Host IFにチャンネル設定コマンドの追加
//                               Host IFのMAC Adrの表示修正
//  10/23/2003  0.32.00 Sugiyama TxTestメニュー、RxTestメニューにおいて送信データの照合を追加
//  10/27/2003  0.33.00 Seyama   親機の時、DeAuth、DisAssを送信するとステートがDownするバグを修正
//                               DeAuth、DisAssしたときにステートが変わらないバグを修正
//                               WmParent.cを親機アプリ用WMに変更
//                               ROM内メモリマップ変更
//  10/29/2003  0.33.01 Seyama   WlTest06にテスト項目追加。ActiveZone,V_TSF対応。
//  10/30/2003  0.34.00 Sugiyama TxTestのユニキャスト送信をサポート,カウンタを修正。
//                               バックオフ測定コマンド追加。
//                               親機メニュー追加（親機からPing送信サポート）
//  11/04/2003  0.35.00 Seyama   TEG対応(LCD未対応[コンパイルエラーあり])
//  11/06/2003  0.36.00 Sugiyama LCDをTEGに対応
//  11/10/2003  0.37.00 Seto	 Host IFのMa-Data.Reqの簡易作成コマンドSDDを追加
//  11/10/2003  0.37.01 Sugiyama TxTest画面にMACアドレス設定を追加。
//                               RxTest画面にRSSIカウンタを追加
//  11/10/2003  0.38.00 Seyama   ARM9側にタスク、ヒープバッファ、シリアルコマンド追加
//  11/11/2003  0.38.01 Seyama   ステート名のSLEEPをSTOPに、ACTIVEをCLASS1に修正。
//              0.38.02 Seyama   MLME-(Re)Ass.IndにSSIDを追加。
//              0.38.03 Seyama   SSIDMask ビット反転修正。
//	11/13/2003	0.38.04 Seto     0.38.01～03までの修正に伴うHOST IFの修正
//				0.38.05 Seto     HOST IF関連のWEPKeyを14byteから20byteへ修正
//              0.38.06 Seyama   暗号キー長152bitに対応
//	11/13/2003	0.39.00 Sugiyama RxTest画面のBeacon,WEP,Fragカウンタをサポート、
//								 自MACアドレス設定を追加。
//								 TxTest画面表示を修正、宛先MACアドレス設定を追加、
//								 WEP設定を追加。
//	11/17/2003	0.40.00	Seto	 Host IF New Mac 対応
//								 Host IF TEG 仮対応(ARM7側とARM9側に分けてコンパイルを通す)
//              0.41.00 Seyama   GameInfo Element対応
//                               ToDS/FromDSマスクレジスタ設定、Bufferingレジスタ設定追加
//	11/19/2003	0.42.00	Seto	 Host IF TEG 対応
//								 Host IF GameInfo Element対応
//  11/19/2003  0.42.01 Seyama   新シリアルデバイスI/F対応
//  11/19/2003  0.42.02 Seto     HOST IF用全WmParam取得コマンド(0xAD0)追加
//  11/20/2003  0.43.00 Seyama   DefragmentテストOK
//                               暗号フォーマット対応
//	11/25/2003  0.44.00 Sugiyama MPDemoメニュー追加
//								 RxTestメニューにWEP設定を追加
//	11/25/2003  0.44.01 Seto	 MACデバック用MacTest.c/MacTest.h/MacTest04.c追加
//				0.44.02 Sugiyama TCP/IP奇数ﾊﾞｲﾄのﾁｪｯｸｻﾑ計算ミスを修正
//              0.44.03 Seyama   PS-Poll送信確認
//              0.44.04 Seyama   New BBP Register map
//              0.44.05 Sugiyama BBP Power ControlﾒﾆｭｰをNewBBPﾚｼﾞｽﾀに対応
//  11/28/2003  0.45.00 Seyama   WL_Binファイル生成Target追加
//              0.45.01 Sugiyama MACデバック用MacTest05.c追加
//								 Pingﾒﾆｭｰにおいてｻｲｽﾞをｲﾝｸﾘﾒﾝﾄする項目を追加
//								 TxTestﾒﾆｭｰにおいてTxTypeにﾏﾆｭｱﾙ送信を追加
//				0.45.02 Sugiyama MPDemoにおいてMPEnd.ind時に応答子機ビットマップ読み取りバグを修正
//	12/01/2003	0.46.00 Sugiyama Pingﾀｲﾑｱｳﾄ設定を追加、送信終了後次ﾌﾚｰﾑを送信するように修正(ﾋｰﾌﾟﾊﾞｯﾌｧに溜まらないように)
//								 TxTestメニューの送信データをA55Aに変更
//  12/02/2003  0.47.00 Seyama   TEG版カートリッジROM対応
//  12/04/2003  0.47.01 Seto	 MPENDindが貯まるﾊﾞｸﾞ修正
//              0.47.02 Seyama   GetSignalStrengthコマンド削除
//                               CCAモード設定、ED Threshold設定コマンド追加
//                               LifeTimeの設定コマンド追加
//                               MLME-MeasureChannelの実装
//              0.47.03 Seyama   最大接続許容台数設定/取得コマンド追加
//              0.47.04 Seto     HostIF 0.47.02と03に対応 Start Parentの内容変更 id=A40とAC0の削除
//  12/05/2003  0.48.00 Seyama   Sample2用WLに修正
//  12/05/2003	0.49.00 Sugiyama RxTestメニューのWEPカウンタを修正。TxTestにおいて暗号送信の処理速度UP
//								 MacTest05.c追加
//	12/08/2003	0.50.00	Seto	 Host IF TEG時バイトからワードアクセスに変更
//				0.50.01	Sugiyama MPDemoメニューをIRISに対応
//              0.51.00 Seyama   DMAレジスタ設定を割り込み禁止で保護
//                               接続解除時にバッファ(キュー)しているフレームを削除するように修正
//                               CAMのLifeTimeOutのときに、そのCAM宛のフレームを削除するように修正
//                               Scan.Cfmのバッファ格納オーバーフローチェック
//              0.51.01 Seyama   IRIS-ARM9のプログラム領域をVRAMに設定
//                               MPフレーム交換でCAMのLifeTimeを更新するように修正
//                               ダミーRateSetを許可するように修正
//				0.52.00 Sugyama  MPDemoメニューのデータチェック方法を変更
//								 PingメニューにおいてのICMPチェックサムエラーの場合DataErrカウントをUPするように修正
//	12/10/2003	0.53.00	Seyama	 チャンネル測定画面を追加
//	12/11/2003	0.54.00	Sugiyama MPDomoメニュー子機にDCF送信を追加
//  12/12/2003  0.55.00 Seyama   送信遅延パラメータを変更
//              0.56.00 Seyama   EEPROMへのアクセスを任天堂EEPROMライブラリインターフェースに変更。
//                               TEG用EEPROMへシステムパラメータを設定(選択可)
//                               RF情報の格納フォーマット変更
//              0.56.01 Seyama   受信RSSI格納時に不正アドレスに書き込むバグを修正
//	12/15/2003	0.57.00 Sugyama  Pingﾃﾞｰﾀﾀｲﾌﾟ追加。MPデモにDCF送信、応答追加。
//              0.58.00 Seyama   MP関連カウンタ追加。
//                               KeyData削除をMP受信割り込み時に修正。
//                               TimeStampオフセット値修正。
//	12/16/2003	0.59.00	Seto	 Host IF においてMPとDCF混在時に止まるバグを修正
//  12/17/2003	0.60.00 Sugiyama HostI/FｺﾏﾝﾄﾞのMPReqにVCount値を設定
//				0.60.01	Seto	 MP_Req時のTMPTT値をHost IFコマンドからWLコマンドまでの時間を引いた値をWLへ設定
//								 Host IFコマンド000Ahと0307h修正
//				0.60.02 Sugiyama HostSpotMode、ParentModeメニューにおいてWEP設定されていなかったバグを修正
//	12/18/2003	0.60.03 Sugiyama MPDemoのDataErrが頻繁に起こっていたのを修正。Resume回数を設定できるように修正。
//  12/19/2003  0.61.00 Seyama   MLME-ReAssociate.Requestの動作確認。
//                               親機モードでのScan動作確認
//                               SPI-EEPROMインターフェース対応
//                               RSSIを不正アドレスに書く込むバグを修正
//                               CAMテーブルのLifeTimeの初期値を無限に設定
//                               NULLフレーム動作確認
//				0.61.01	Sugiyama TxTest,RxTestメニューにBSSID設定を追加
//				0.61.02	Seto     StartParentReqにMeasMode追加
//              0.62.00 Seyama   Ack Timeout時間を修正。
//              0.62.02 Seyama   PowerMgt管理方法を変更
//              0.62.08 Seyama   MAC緊急停止時にファームを無限ループにしないように修正
//              0.63.00 Seyama   Defragエラー時のバッファ開放ミスを修正
//  12/22/2003  0.64.00 Seto	 Connect.Request時の各ﾀｲﾑｱｳﾄ時間の設定ﾐｽを修正
//              0.64.01 Seyama   MAC緊急停止時にシリアルコマンドのみ実行可能に修正
//                               暗号モード152bitを受け付けられるように修正
//              0.64.02 Seyama   重複デフラグメント処理でカウント数計算のバグを修正
//  12/25/2003  0.64.03 Seyama   MA-MP.reqデータ長チェック追加
//              0.64.04 Seyama   MA-Confirmの長さを設定していないバグを修正
//	12/26/2003	0.65.00 Seto	 HOST IF用DDO追加
//				0.66.00 Sugiyama MPDemo連続送信テストデバッグ用カウンタ追加
//  12/27/2003  0.67.00 Seyama   MA-MP,KeyのIn/Outカウンタ追加
//                               TIM Virtual Bitmapを割り込み保護
//	12/27/2003	0.67.01	Seto	 ARM9とARM7間のｽﾃｰﾀｽ監視追加
//              0.67.02 Seyama   HeapBufのDeleteしたままになるバグを修正
//	12/28/2003	0.68.00 Sugiyama MPDemoにおいてMPシーケンス中に、DCF送信Requestできるように修正
//                               MacTest14.c追加
//	12/29/2003	0.69.00 Seto	 DisConnect時のレングスエラーを修正
//								 MacRegTraceの追加
//  12/30/2003  0.70.00 Seyama   PS-STAからPS-Poll受信したとき、マネージメントフレームをキューイングしないバグを修正
//				0.70.01 Seto	 HOST IF GlobalDDO対応
//								 APPのKEY_Req修正
//              0.70.02 Seyama   TBTT時、TXQ-0送信中にTXQ-0をリセット&上書きするバグを修正
//                               Domainの初期値読み込みバグを修正
//				0.70.03 Sugiyama Pingの応答を受信したレートで送信するように修正
//								 MPDemo子機においてDCF送信ﾀｲﾑｱｳﾄ設定、送信ﾚｰﾄ設定を追加。
//								 親機からのDCF応答を受信したﾚｰﾄで送信するように修正。
//	01/05/2004	0.71.00 Seto	 MACバージョンの表示バグ修正
//				0.71.01 Sugiyama IRISにおいてMPDemo送信間隔が表示値の2倍になっていたバグを修正
//								 MPDemoにおいてHostI/FからIndicationが入らない場合でも停止しないように修正
//  01/06/2004  0.72.00 Seyama   親機が送信するフレームのPowerManビットを1にしないように修正
//                               キューリセット時、RetryCountを保存しないバグを修正
//                               ActiveZoneの設定値上限を削除
//                               BeaconPeriod値をu8型でEEPROMに書き込んでいたバグを修正
//                               TXOPをバイト指定したときだけ補正するように修正
//				0.72.01 Sugiyama PingTimeout表示追加
//				0.72.02 Seto	 MAC機能試験実施版
//              0.72.03 Seyama   MP.reqのデータサイズ制限を512バイトに設定
//                               KeyData.reqのデータサイズ制限を512バイトに設定
//                               Data.reqのデータサイズ制限を1508バイトに設定
//                               RF-WakeUp時間の設定バグを修正
//  01/07/2004  0.73.00 Seyama   MD RF2958対応
//                               BB初期化ver88対応
//              0.73.01 Seyama   InitWirelessCounterコマンドでカウンタをクリアしていないバグを修正
//              0.73.02 Seyama   Beacon受信後に次のTBTTのTSF値を毎回設定するように修正(MACバグ回避コード)
//                               Hotspot時にPowerSaveしないバグを修正
//  01/08/2004  0.74.00 Seyama   Currずれエラー時にヒープバッファを開放しないバグを修正(Only for Debug)
//                               MP受信時に重複エラーを追加
//				0.74.01 Seto	 Mp_reqとKey_req発行時、ヒープバッファを多めに確保しないように修正
//              0.74.02 Seyama   Queueリセット時、QueueしていないフレームのRetryCountを更新するバグを修正
//				0.74.03 Sugiyama ARM9側AppTimer(MPReqで使用)の精度を1msから100usに修正
//              0.74.04 Sugiyama Hotspot,ParentﾓｰﾄﾞメニューにおいてWEP設定が反映されないバグを修正
//	01/09/2004	0.75.00 Sugiyama MP子機ﾓｰﾄﾞメニューにRxDupErrを追加
//				0.75.01 Seto	 デバック用HIF DDO追加
//	01/13/2004	0.76.00 Sugiyama 0.74.02の修正ではARM9がハングアップしてしまうため、
//                               ARM9Timer0をMPRequest専用に修正。AppTimerは1msに修正
//								 MPDemo子機においてｷｰが設定できなかった場合RxNullがカウントアップされるが
//								 同時にDataErrもカウントアップされていたバグを修正
//	01/14/2004	0.77.00 Seto	 ExecuteARM9Command関数に戻り値を付加した。
//              0.77.01 Seyama   KeyData.reqによりキューイングしたあと、すぐに送信完了してしまうバグを修正
//                               WLのRelease環境追加
//              0.77.02 Seyama   WLのDMAコピーとクリアを関数化
//                               WLのMACアドレスコピーを関数化
//              0.77.03 Seyama   Ring時のCurrずれチェックバグ修正
//                               TIMのVirtual Bitmapが不正値になるバグを修正
//                               TXOPの補正を修正
//              0.77.04 Seyama   EEPROMライブラリ使用を選択可に修正
//				0.77.05 Sugiyama AGBにおいてTMPTTが設定値の2倍で送信されていたバグを修正
//								 TXOPをus単位、Byte単位両方で設定できるように修正
//	01/15/2004	0.78.00 Seto	 MP+DCF送受信時のバグ修正
//				0.78.01 Seto	 HOST IFにて参照アドレス間違いを修正
//------------------------------------------------------------------------------
//	01月16日提出のファームRevisionは0.78.01
//------------------------------------------------------------------------------
//				0.78.02 Seto	 maIndBufが貯まるバグを修正
//------------------------------------------------------------------------------
//	01月19日提出のファームRevisionは0.78.02
//------------------------------------------------------------------------------
//	01/19/2004	0.78.03 Seto	 HOST IF用カウンタ追加
//								 MP+DCF送受信時、MPの開始が遅くなるバグ修正
//              0.79.00 Seyama   ヒープバッファ関数に戻り値を設定
//                               受信終了時のFrameCtrlチェックでエラーが発生したときヒープバッファを開放しないバグを修正
//                               STOPステートをSHUTDOWNステートへ変更
//                               INITIALIZEコマンドをINTERFACEコマンドへ変更
//                               STOPコマンドをSHUTDOWNコマンドへ変更
//                               バージョン情報取得コマンドを追加
//  01/21/2004  0.80.00 Seyama   Join,Auth,Ass,ReAss.cfmにStatusCodeを追加
//  01/21/2004  0.80.01 Seto	 0.80.00に伴いHOST IF修正
//				0.80.02 Seto	 KEY+DCF送受信時KEYとDCFが入れ替わるバグ修正
//  01/22/2004  0.81.00 Seyama   MPのRetryLimitを追加
//                               AIDを接続順に順番に割り当てるように修正
//                               MPDemoにRetryの項目を追加
//                               送信バッファ確認関数追加
//                               フレームのLifeTimeを追加
//				0.81.01 Seto	 Soundを追加(STM_1で開始 STM_0で停止)
//              0.81.02 Seyama   送信バッファ復帰コードを追加
//  01/23/2004  0.81.03 Seyama   PS-Poll送信ルーチンのパフォーマンス向上
//              0.82.00 Seyama   暗号停止バグに対応
//                               MLME-Start.req,Join.req,Scan.reqするとき直ぐにRXPEが上がらないバグを修正
//              0.82.01 Seyama   送信キューリセット時に暗号のRetryCountを更新するのを止めた
//  01/26/2004  0.83.00 Seyama   ElementIDの解析が必要なフレームの長さが異常に短いとき、長いループに入るバグを修正
//                               MACレジスタの診断、初期化追加
//				0.83.01	Sugiyama MPDemo親機においてブロードキャストデータ送信を追加 
//				0.83.02	Seto	 ARM9側でWepKeyの数が違うバグ修正 
//  01/28/2004  0.84.00 Seyama   PS-PollのフレームにLifeTimeを適応していたバグを修正
//  01/30/2004  0.85.00 Seto     AGB時のDatacfm処理修正
//	02/02/2004	0.85.01 Sugiyama MP親機のFlag処理を修正。子機のDCF送信タイムアウト時にカウンタ画面を更新するように修正
//  02/02/2004  0.86.00 Seyama   ActiveZone,V_TSFをSSIDからGameInfoへ移動
//                               SSIDMaskの初期値をすべてゼロに修正
//				0.86.01 Seto	 MP+DCF中はMPreqのResume Bit3を1に修正
//	02/04/2004	0.86.02 Sugiyama MPDemo親機において連続して複数からのDCF受信があり、
//								 前回の処理が終わる前に次のデータがきた場合返信せず破棄していたが、
//								 破棄せずに保存しておきすべて返信するように修正
//				0.86.03	Seto	 AGB時、MaDatareqの戻り値(cfm)がSuccess以外の時ヒープバッファを
//								 リリースしていなかったバグを修正
//	02/05/2004	0.86.04	Sugiyama AGB時MPDemoにおいてData-Confirmエラーのとき送信フレームヒープバッファを削除するように修正
//				0.86.05	Seto	 86.04の対応のため86.03時の修正を戻す							 
//  02/06/2004  0.87.00 Seyama   MPEND後にMPシーケンスを行うMACバグ対策追加
//              0.87.01 Seyama   ICV-OK割り込みにおいて非通信状態のとき暗号回路をリセットする対策を追加
//  02/09/2004  0.88.00 Seyama   TXQにキューイングされていて、非ポールMPを受信したときにBadフレームを送信するMACバグ対策追加
//              0.88.01 Seyama   MPEnd.indに送信回数、未応答回数を追加
//              0.88.02 Seyama   メインアンテナコマンド、ダイバシティコマンド追加
//                               ダイバシティ機能追加
//	02/10/2004	0.88.03 Sugiyama MPDemo親機においてMPEnd.indで取得できる未応答回数カウンタサポート
//  02/12/2004  0.89.00 Seyama   MPEnd.indの未応答回数修正
//  02/13/2004  0.89.01 Seto	 Host IFへメインアンテナコマンド、ダイバシティコマンド追加
//								 Traceのバグ修正
//              0.90.00 Seyama   親機がCont-ACTに設定されているとき、すべてActiveZoneになるように修正
//  02/19/2004  0.90.01 Seto	 BBP_ES1対応
//  02/20/2004  0.91.00 Seyama   受信ヘッダクリアのバグ修正
//                               親機時、すべての接続子機がCont-ActのときDTIM後で無くても、BCを送信するように修正
//                               ListenIntervalの動作確認
//              0.91.01 Sugiyama MPDemoを実行するシリアルコマンドMPP,MPC追加
//  02/23/2004  0.92.00 Seyama   BBP初期値修正
//  02/24/2004  0.92.01 Seyama   MP終了後にMP送信するMACバグに対するパッチが連続２回適用されるバグを修正
//
//------------------------------------------------------------------------------------------------------------
//  03/10/2004  1.00.00 Seyama   新開発環境への移行
//  03/12/2004  1.00.01 Seyama   移行作業中
//  03/17/2004  1.00.02 Seyama   親機モード接続動作確認済み
//  03/25/2004  1.00.03 Seyama   Scan,Auth,Ass,DeAuth動作確認済み
//  03/26/2004  1.00.04 Seyama   MA-DATA.req/cfm/ind基本動作済み
//  03/26/2004  1.00.05 Seyama   MA-MP.req/cfm/ind基本動作済み
//  03/29/2004  1.00.06 Seyama   MA-KeyData.req/cfm基本動作確認済み
//              1.00.07 Seyama   Measure動作確認済み
//  03/31/2004  1.00.08 Seyama   WL内のconst u8をconst u16に変更
//  04/02/2004  1.01.00 Seyama   ROM化対応
//  04/07/2004  1.02.00 Seyama   WL割り込み処理のタスク化
//                               V_TSF、MAC_REG_BASEの定義をWlLib.hに設定
//              1.02.01 Sugiyama MPParent画面でBroadCast送信追加
//              1.02.02 Seto	 Host IF Debug用DDO追加
//              1.02.03 Sugiyama MPParent,MPChildメニューにおいて1PF内でのキーシェアリングに対応
//  04/09/2004  1.02.04 Sugiyama MPChildメニューのDCF送信においてタイマーが2重でセットされハングアップしてしまうバグを修正
//  04/09/2004  1.03.00 Seyama   カートリッジアクセスロック関数を追加
//  04/13/2003  1.04.00 Sugiyama PN15、無変調送信メニュー追加
//              1.05.00 Seyama   シュリンク版動作フラグの設定
//                               TestSignalコマンドのレートチェックバグを修正
//  04/15/2003  1.06.00 Seto	 TxTestReq/SetIPReq/GetIPReq/TxTestEndInd追加
//  04/21/2004  1.07.00 Seyama   ロック関数権利2重取り対策追加
//                               Element解析の統合
//              1.08.00 Seyama   CodeWarrior0.4のコンパイルバグ回避コード削除
//                               MITSUMI-RF(MM3156)に一部対応
//  04/22/2004  1.09.00 Seyama   OS_RecieveMessage関数前後でIMEが変化する対策追加(独自仕様)
//              1.10.00 Sugiyama TxTest,Pingメニューを追加
//              1.11.00 Seyama   MM3156用BBP,RF初期値設定
//  04/26/2004  1.12.00 Sugiyama MP、DCFを同時実行時、停止してしまうバグを修正
//  05/07/2004  1.13.00 Seyama   Flash一部対応
//                               CLASS1からIDLEコマンド発行時にMACを停止するように修正
//              1.14.00 Seyama   CAMテーブルからCLASS1のテーブルを削除するとき、DeAuth.indを発行しないように修正
//  05/11/2004  1.15.00 Seyama   Defragment処理をスレッド版に対応
//              1.16.00 Sugiyama 電波測定メニュー、BBPレジスタ表示メニューを追加
//  05/12/2004  1.17.00 Seyama   Appタスクの割り込み動作が不正な点に対策を施した(ARM9のみ不正？)
//              1.18.00 Seyama   ヒープバッファが一杯かどうかの判断ラベルバグを修正
//  05/12/2004  1.19.00 Seto	 パワーセーブ時にCfmが貯まるバグを修正
//  05/14/2004  1.20.00 Seyama   CAMがアロケートできないことを示すIDが不正値であったバグを修正
//                               親機からDisAss、DeAuthするときにAIDが開放されないバグを修正
//              1.21.00 Sugiyama MPにおいて子機複数台接続時、すべてKeyErrとなるバグを修正。
//                               MACレジスタ表示メニュー追加。
//              1.22.00 Seyama   OS_DisableIrq/OS_RestoreIrqをすべてOS_DisableInterrupts/OS_RestoreInterruptsに変更
//                               メッセージ受信後にOS_IE_WIRELESS割り込みがマスクされる問題にパッチあて
//              1.22.01 Sugyama  MPとDCFとBroadcast送信を同時に行った場合、OverFlowになるのでブロードキャストのキューに溜めるフレーム数を最大3に修正
//                               DCFはﾃﾞﾌｫﾙﾄのタイムアウト値を3秒に修正
//              1.22.02 Seto	 台数を増やすとDCFのCfmが貯まるバグを修正
//  05/17/2004  1.23.00 Seyama   Ctrlフレームに対して重複チェックを行っていたバグを修正
//				1.23.01 Seto	 パワーセーブ時、接続台数を増やすとDCFのCfmが貯まるバグを修正
//              1.24.00 Seyama   子機が親機のCAMのLifeTimeがタイムアウトしたとき、自分のStateが更新されないバグを修正
//  05/18/2004  1.25.00 Sugiyama 子機が親機に接続できない場合自動で再接続し続けるオプションを追加
//              1.26.00 Seyama   親機のTBTT処理のタスク化
//                               Fifoの割り込み関数が設定されていないバグを修正
//                               優先度１の送信フレームはパワーステートチェックしないように修正
//  05/19/2004  1.27.00 Seyama   MITSUMI RF対応
//  05/20/2004  1.28.X0 Seyama   RF2958のTXVGCのマスクが間違っているのを修正
//                               チャンネル毎のパワー設定しない特別バージョン
//              1.29.00 Sugiyama MAC,BBPレジスタ表示をParameter設定画面に移動
//  05/21/2004  1.30.00 Seyama   子機モードのときMeasureChannelコマンドを発行してもActiveにならないバグを修正
//              1.31.00 Sugiyama スキャンタイプ、最大接続数、アンテナ番号、ダイバシティ設定項目追加
//              1.32.00 Seyama   PIROT版BBP初期値追加
//  05/25/2004  1.33.00 Seyama   RF2958のCH13の周波数設定値が間違っていたのを修正
//  05/28/2004  1.34.00 Seyama   Rebootコマンド後、再スタートすると停止するバグを修正
//  05/31/2004  1.35.00 Sugiyama WEP、パワーセーブ、ビーコン間隔、ActiveZoneTime設定画面追加
//  06/01/2004  1.36.00 Seyama   RF2958時、PCONTROLの値に従いRFかBBPのレジスタ設定を行うように修正
//  06/02/2004  1.37.00 Sugiyama Pingタイムアウト時ARM9が暴走してしまうバグを修正
//                               リトライ設定項目をMP、DCFそれぞれに追加
//                               TxTestにてWEPをサポート
//				1.37.01 Seto	 WLが処理していないMACfmをリリースするバグ修正
//  06/03/2004  1.38.00 Sugiyama MP子機にNoResカウンタ(最大回数レジューム実行してもキー応答がない回数)追加
//              1.39.00 Seyama   Set/Get BeaconSend/Recv.indコマンド追加
//                               GameInfoのElementIDを221に変更
//                               GameInfoにSubtypeを追加
//                               GameInfo関連のバグ修正
//  06/04/2004  1.40.00 Seyama   シリアルを抜くと停止するバグを修正
//                               MITSUMI-RF用初期値を修正
//              1.41.00 Seyama   MLME-BeaconSend/Recv.indicateを追加
//  06/11/2004  1.41.01 Seyama   TSボード対応のため、MI_WriteByte,MI_ReadByteをWL_WriteByte,WL_ReadByteに変更
//                               EEPROMが無い状態でWMパラメータを初期化できるように対応
//                               EEPROMアクセス関数をWireless Libraryから外した
//  06/07/2004	1.42.00 Sugiyama MP親機メニューにNoRes％カウンタ、RSSIバー追加
//              1.42.01 Sugiyama BBCコマンドのFCEカウンタをSFD-MDRからMACのFCSErr値に変更
//  06/08/2004  1.42.02 Sugiyama MP親機メニューにRxErrカウンタ追加、RSSIを%表示に変更
//  06/11/2004  1.42.03 Sugiyama TxTestメニューにおいてDestMAC、SrcMACが0に表示されてしまうバグを修正
//                               MP親機メニューにおいてNoRes、RSSI値のバー表示を追加
//				1.42.04 Seto	 Sound追加(psg/pcm)
//  06/14/2004  1.43.00 Seyama   EEPROMだけを使用するWLのリンクエラーバグを修正
//                               Beacon作成時にGameInfoのアラインがずれる場合があるバグを修正
//  06/15/2004  1.44.00 Sugiyama MP親機メニューにおいてRSSIを間違って取得していたバグを修正
//                               MPにおいてすべての子機から応答があった場合レジュームカウンタをクリアしていなかった（最大設定回数を越えた場合のみクリアしていた）バグを修正
//				1.44.01 Seto	 Host IF コマンドにSet&GetSoundCmd追加
//              1.45.00 Seyama   WLの作業領域とヒープをメインメモリに配置
//                               TMPTTが0のMP.reqに対して、１MPシーケンスが出来る時間を自動設定する機能の追加
//              1.46.00 Sugiyama MP親機においてNoWaitモード（MPEndInd受信後直ちにTMPTT=0でMP送信を開始する）を追加
//  06/16/2004  1.47.00 Sugiyama Sound設定項目追加、ﾋﾞｰｺﾝTxRxInd対応
//              1.48.00 Seyama   TEG版ではカートリッジバスアクセスのロックを行うように戻した
//                               WLのスタック使用量表示コマンドの実装
//              1.48.01 Sugiyama ﾋﾞｰｺﾝTxRxInd ON/OFF設定項目追加
//              1.48.02 Sugiyama Sound設定においてPCMの曲を選択できるように変更
//                               MP親機でカウンタリセットすると子機もリセットするが、その後子機でKeyErrにならないように修正
//                               MP子機でGameInfo表示を追加
//  06/21/2004  1.49.00 Seyama   ListenIntervalのActive/PS動作方法の変更
//                               Shutdownステート時にRF2958をHibernateモードに移行するようにした
//                               MA-Data.req,MA-KeyData.req,MA-MP.reqのデータ部をポインタに変更
//  06/23/2004  1.49.01 Seto     Host IF MA-Data.req,MA-KeyData.req,MA-MP.reqのデータ部をポインタに変更
//              1.49.02 Sugiyama メニュー右下に起動時からの経過時間を表示
//              1.50.00	Seyama   BBPのSleep解除後のウエイト時間を3msに変更
//  06/24/2004  1.51.00 Seyama   MA-KeyData.req,MA-MP.reqにwmHeaderを追加
//              1.51.01 Seto     Host IF MA-KeyData.req,MA-MP.reqにwmHeaderを追加
//              1.51.02 Sugiyama MP親機、子機メニューにてMA-KeyData.req,MA-MP.reqのwmHeader追加に対応
//  06/25/2004  1.52.00 Seyama   受信バッファのアライン設定バグを修正
//  06/28/2004  1.53.00 Seyama   New MACではEEPROMを使用しないように自動設定可能に修正
//                               暗号時のDCFフレームIV設定バグを修正
//  06/29/2004  1.54.00 Seyama   ActiveScan時にProbeRequestをMaxTime期間に４回送信するように修正
//  06/30/2004  1.54.01 Seyama   INTERFACEコマンド削除。Domainコマンドを利用可能チャンネルコマンドに変更。(暫定)
//  			1.54.02 Seto     HOST IF対応( INTERFACEコマンド削除。Domainコマンドを利用可能チャンネルコマンドに変更。)
//  07/02/2004  1.55.00 Sugiyama MP子機メニューにおいてDCF送信データが0xAA固定になっていたが、パラメータ設定のデータタイプが反映されるように修正
//                               同様にMP親機メニューにおいてブロードキャスト送信も修正
//              1.56.00 Seyama   Scan時にRateSetの一致テストを削除
//  07/09/2004  1.57.00 Seyama   SSIDの無いBeaconをPassiveScanしたときに、無い筈のSSIDをコピーしていたバグを修正
//                               TSボードのカード起動に対応
//  07/15/2004  1.58.00 Seyama   TestSignalコマンドに、Carrier Suppresion測定用信号を追加
//  07/16/2004  1.59.00 Sugiyama Parameter設定画面においてEnableChannel項目を追加
//  07/17/2004  1.60.00 Seyama   TMPTTが128msを超えるとPowerSave動作が不正になるバグを修正
//                               無線のＤＭＡチャンネルを２へ変更
//                               ACKを送信しない問題対策フラグを追加
//  07/18/2004  1.61.00 Seyama   Diagが不正なメモリ領域に書き込みを行うバグを修正(ACK応答無しの問題解決)
//                               MACのアクセスウエイト設定を修正
//  07/21/2004  1.62.00 Seyama   TMPTT中にMP-Ma.reqが来たとき、AlarmをCancelするように修正
//  07/22/2004  1.63.00 Seyama   PowerモードコマンドをWLを使用するように修正
//                               Shutdown時にSDOをHigh出力するように修正
//  07/22/2004  1.63.01 Seyama   WSetTxTimeStampOffsetにてUSE_FLASHを0指定したときに対応
//  07/30/2004  1.64.00 Seyama   MA-MPACK.indを追加
//                               MA-Data.indにTimeStampを追加
//                               MA-MP.indにTimeStampとMPACKを受信するTimeStampを追加
//                               UC SSID指定時に、SSIDの無いBeaconを見つけていた問題を修正
//  08/02/2004  1.65.00 Seyama   MM3156-ES3に対応
//              1.66.00 Seyama   MeasureChannelにおいてCCAを少しでも検出したら１になるように修正
//  08/05/2004  1.67.00 Seyama   MP.indのACK-TimeStampに補正値を追加
//                               indicationのTimeStampをTSFの4bitシフトした16ビット値に修正
//
//----------------------------------------------------------------------------------------------]
//  DATE:       Rev.	WL-Rev.  NAME:	  WHAT CHANGED:
//
//  08/19/2004  1.68.00 1.68.00  Seyama   MPACK.indにKey送信ステータスを追加
//                                        WLで使用している構造体のPAD処理
//  08/19/2004  1.69.00 1.69.00  Seyama   MarioneaとWLのバージョン分離
//                                        最大接続台数以上がAuthしたとき、NO_ENTRYとなるように修正
//  08/20/2004  1.70.00 1.70.00  Seyama   MITSUMI-RF用テストコマンド追加
//                                        EnableChannelが0xFFFFのとき、15チャンネルが有効になるバグを修正
//  08/21/2004  1.71.00 1.71.00  Seyama   BSSDescriptionのgameInfoを4バイトアラインに修正
//  08/24/2004  1.72.00 1.72.00  Seyama   AssReq受信時にRateSetチェックしていないバグを修正
//                                        WLの使用DMAチャンネルを指定できるように修正
//  08/26/2004  1.73.00 1.73.00  Seyama   Join直後からActive状態になるように修正
//              1.74.00 1.74.00  Seyama   同期時のCLASS1、CLASS2のときACTIVEZONEに従うように修正
//              1.75.00 1.75.00  Seyama   暗号フレーム使用時にWriteJumpDMAの設定が通常DMAに影響を与えていた問題を修正(IP MAC版対策)
//  08/27/2004  1.76.00 1.75.00  Sugiyama TxTestにおいて暗号通信ができないバグを修正
//                                        デフォルト設定でMP15台接続時に通信できるようにデフォルトTXOP,Keyサイズを修正
//                                        MP2/1PFモードで通信ができないバグを修正
//  08/30/2004  1.77.00 1.77.00  Seyama   MPACK.indのTxKeyStsにPoll、KeyDataバッファ状態を示すピットを追加した
//  08/31/2004  1.78.00 1.77.00  Sugiyama Pingの応答時間平均時間計算ミスを修正
//                                        MP子機のRxMcastカウンタがMulticast以外のフレームでもカウントしていたバグを修正
//                                        TxRxTestの暗号送信時0バイトデータを送信できないように修正
//              1.79.00 1.79.00  Seyama   Join後から初めのTBTTまでActive状態になるように再修正
//                                        タッチパネルによるシリアルコマンドサポート
//  09/02/2004  1.80.00 1.80.00  Seyama   WlInitにdmaMaxSizeを追加
//              1.81.00 1.80.00  Sugiyama TxRxTestのリトライカウンタ表示が+1されていたバグを修正
//              1.82.00 1.82.00  Seyama   TBTT割り込みの送信フレームタイムアウト処理においてタイムアウトしたフレームの後処理を行わないバグを修正
//  09/03/2004  1.83.00 1.82.00  Sugiyama MP親機子機間でのデータ配信方法を変更
//              1.84.00 1.82.00  Sugiyama MP子機DCF送信データを変更
//  09/07/2004  1.85.00 1.85.00  Seyama   KeyDataを確保より2バイト大きいサイズを格納するバグを修正
//                                        あるAID宛の送信フレームがあるとき、それより大きいAID宛からPS-Pollを受信してもそのAID宛にフレームを送信しないバグを修正
//                                        送信フレームがある状態でMLME-Reset.reqやREBOOT.reqコマンドを実行するとヒープバッファを破壊するバグを修正
//                                        Associate Requestの送信成功時に再送していたバグを修正
//                                        SharedKey時にAuthSeqが２でStatusが！0のとき、MLME-Auth.cfmのResultStsCodeが不正値を示すバグを修正
//              1.86.00 1.85.00  Sugiyama TXOP=512ﾊﾞｲﾄまで使用できるように修正
//                                        HostI/Fでパラメータを取得できない場合にデフォルト値を入れるように修正
//              1.87.00 1.87.00  Seyama   コンパイルオプションにSDK_INCLUDE_MAX2822、SDK_SIMPLE_DIAG_WL、SDK_SMALL_BUILD_WLを追加
//                                        Flashのチェックサム確認コードを追加
//              1.87.01 1.87.01  Seyama   MAC内部メモリマップ修正ミスの修正
//  09/09/2004  1.88.00 1.87.01  Seyama   MeasureLockDetectにおいてCalibrationビットチェックを追加
//              1.89.00 1.87.01  Sugiyama メニューにおいてSSIDを32Byteまで設定できるように修正
//  09/09/2004  1.90.00 1.90.00  Seyama   送信キューリセット時に送信Busyフラグをクリアしないバグを修正
//                                        ACTIVE ZONEの設定をTBTTからの経過時間を考慮するように修正
//              1.91.00 1.91.00  Seyama   MA-MP.indのlengthの間違いを修正
//                                        パワー状態を示す変数に正常に状態を設定出来ていなかったバグを修正
//                                        MLME-PwerMgt.reqのWakeupに2を指定できたバグを修正
//                                        MLME-Scan.reqのScan時間に10以下が指定できたバグを修正
//  09/10/2004  1.92.00 1.92.00  Seyama   同期直後のActiveZoneをTSFタイマを使用して補正するように修正
//              1.92.01 1.92.01  Seyama   MP.reqのDataLengthチェックをResume確認後に行うように修正
//              1.93.00 1.92.00  Sugiyama アンテナ、ダイバシティ設定項目をパラメータ設定メニューから削除
//                                        パラメータ設定メニュ－にRebootWLを追加
//              1.94.00 1.94.00  Seyama   1.90.00の修正で混入した致命的バグの修正
//                                        WLが外部ヒープ管理関数を使用するテストフラグを追加
//  09/11/2004  1.95.00 1.95.00  Seyama   TSFオフセット補正を追加
//                                        MLME-Reset.req時のHOSTIFメモリ開放を修正
//  09/12/2004  1.96.00 1.96.00  Seyama   MA-ClrData.requestコマンド追加
//  09/13/2004  1.97.00 1.97.00  Seyama   KeyData応答、NULL応答判断をKeyフレームのRetryCntを参照するように修正
//              1.98.00 1.98.00  Seyama   MA-MP.indにtxKeyStsを追加
//                                        モジュールのMLCK安定時間を8msに変更
//  09/16/2004  1.99.00 1.98.00  Sugiyama 親機に対して接続切断の連続実行をするメニュー追加
//                                        PingメニューにDataErr,LenErrカウンタ追加
//              2.00.00 1.98.00  Sugiyama MP子機において切断後、MP受信でｷｰを設定していたバグを修正
//  09/17/2004  2.01.00 2.01.00  Seyama   Auth、Assタイムアウト後にそれらのフレームを送信しないように修正
//                                        ManCtrlリトライ機能削除
//                                        ShutDown時にBBP_CSおよびRF_CSをLowにしていたバグを修正
//  09/21/2004  2.02.00 2.01.00  Sugiyama MACTest修正完了
//              2.03.00 2.03.00  Seyama   Scan、MeasChan時の始動方法変更
//                                        MLME-ScanにBSSIDMASKを追加
//                                        Scan開始時にBBP,RFのレジスタ確認するコードを追加(削除予定)
//  09/23/2004  2.04.00 2.04.00  Seyama   Scan開始時にBBP,RFのレジスタ確認するコードをオプション化(デフォルト無し)
//                                        FlashアクセスをSPI_Lock関数でロックするように修正
//                                        Flashのイメージをヒープバッファにコピーするように修正
//              2.05.00 2.05.00  Seyama   MA-MPEND.IndicationにMPEND Buf err情報となるerrBitmapを追加
//                                        MA-FatalErr.Indicationを追加
//                                        Keyが送信されたかのチェックをMP受信後に行うように修正
//		                                  バッファフレームが無い状態でKey送信チェックを行いクリアされた場合にエラーと判断するようにコード追加
//  09/24/2004  2.06.00 2.05.00  Sugiyama MP子機メニューにKeyTxStsを追加
//              2.06.01 2.05.00  Sugiyama MP子機メニューにKeyInOut0カウンタを追加
//  09/25/2004  2.07.00 2.05.00  Sugiyama パラメータ設定メニューに無線カウンタ表示を追加
//              2.07.01 2.05.00  Sugiyama MP子機メニューにおいてKeyReqCfmが返っていなくてもMP受信でKeyReqを発行するように変更
//  09/27/2004  2.08.00 2.08.00  Seyama   MP中にMREG_KSIDをクリアするとMACがハングアップするバグの回避コードを追加
//                                        データ、ビーコン受信時にCAMライフタイムをリセットするように修正
//  09/28/2004  2.09.00 2.09.00  Seyama   WLスレッド構造体へのポインタ取得関数追加
//                                        OS_DisableInterruptsを可能な限りOS_DisableIrqMaskに変更
//  09/29/2004  2.10.00 2.10.00  Seyama   Flash(メモリイメージ)のチェックサム確認コードを追加
//                                        コンパイルオプションSDK_CPU_COPY_WLを指定するとDMA使用せずにCPUコピーするように修正
//
//------------------------------------------------------------------------------
//	09/29/2004 Rev 2.10.00/2.10.00 Final Release
//------------------------------------------------------------------------------
//
//  10/04/2004  2.11.00 2.11.00  Seyama   Sound(PCM)修復
//                                        MACTest、WlTestコードオプション化(SDK_MAC_TEST,SDK_WL_TEST)
//                                        MPとKeyDataのMAXサイズをwmHeader(2バイト)を含めて518バイトに変更
//  10/14/2004  2.12.00 2.12.00  Seyama   MA-Data.reqにより要求されたフレームが次のTBTTにならないと送信しないバグを修正
//                                        VirtualBitmapの自局が１のとき、つぎのTBTTまでActive状態を保つようにフラグ設定
//              2.13.00 2.12.00  Seyama   TxRx TestのRxBufサイズ変数初期化追加
//                                        TxRx TestではDMAを使用するように修正
//  10/20/2004  2.13.D0 2.12.00  Seyama   重複MACアドレス検出&Flash54書き換え用Marionea(起動テスト用)
//              2.13.D1 2.12.00  Seyama   重複MACアドレス検出&Flash54書き換え用Marionea
//  10/21/2004  2.14.00 2.14.00  Seyama   ACKタイムアウトレジつたの設定をフラッシュアドレス0x54の値を使用せずに固定値へ変更
//  10/22/2004  2.15.00 2.14.00  Sugiyama Car Demoにカメラ画像表示を追加
//  10/26/2004  2.16.00 2.16.00  Seyama   WLのコードサイズ縮小化
//  10/26/2004  2.17.00 2.16.00  Sugiyama 初期画面からLEFTキーでTxRxTest移動した場合カウンタがUPされない不具合を修正
//  10/26/2004  2.18.00 2.16.00  Sugiyama TxRxTestにおいて送信レート、プリアンブル、再送回数が起動時設定されていなかったバグを修正
//  11/05/2004  2.19.00 2.19.00  Seyama   MP中にResetコマンドを実行すると、MPENDINDのメモリがリークするバグを修正
//  11/09/2004  2.20.00 2.20.00  Seyama   2.19の修正でメモリ破壊を起こすバグを修正
//                                        ManagementのBCを直ぐに送信するバグを修正
//  11/11/2004  2.21.00 2.21.00  Seyama   WLを開放する関数WL_Terminateを実装
//  11/15/2004  2.22.00 2.21.00  Seyama   MeasureLD中は割り込み禁止に設定
//  11/16/2004  2.23.00 2.21.00  Seyama   RFのDiagを追加（DEBUG)
//  12/13/2004  2.24.00 2.24.00  Seyama   RFレジスタの初期化後60msのウエイトを挿入
//  12/20/2004  2.25.00 2.25.00  Seyama   RFレジスタの初期化後60msのウエイトを削除
//                                        PLLがロックするまでチャンネル設定を行うように修正
//  12/21/2004  2.26.00 2.26.00  Seyama   RFレジスタの読み出し値が0x3FFFFのときPLLロック確認を無視するように修正
//  12/24/2004  2.27.00 2.27.00  Seyama   Test信号コマンドのときだけチャンネル設定のパラメータを直接Flashから読み出すように修正
//  01/28/2005  2.28.00 2.28.00  Seyama   チャンネル設定をRF_SLEEPがLowの状態のときに設定するように修正
//                                        PLLがロックするまでチャンネル設定を行う処理を削除
//  01/31/2005  2.29.00 2.28.00  Seyama   MM3165用初期値追加
//  02/02/2005  2.30.00 2.30.00  Seyama   Test信号送信時にMCLK調整用BBPレジスタ(0x01)をFlashの値に再設定するように修正
//  02/03/2005  2.31.00 2.30.00  Sugiyama 親機終了時、ﾌﾞﾛｰﾄﾞｷｬｽﾄでDeAuthentication Requestを送信するように修正
//  02/07/2005  2.32.00 2.32.00  Seyama   WL初期化時にDTIM_PERIODレジスタを１に設定するように修正
//                                        DTIM_PEIORDレジスタ設定時にDTIM_COUNTレジスタに０を書くように修正
//  02/14/2005  2.33.00 2.33.00  Seyama   親機起動時の最初のTBTTをTSFタイマ停止状態で計算するように修正
//  02/16/2005  2.34.00 2.33.00  Seyama   MeasLockDetectをIFとRFに分けた
//  02/17/2005  2.35.00 2.35.00  Seyama   子機のステートがCLASS3のときのみTIMのBitmapを更新するように修正
//                                        CLASS3の子機へ送信するマネージメントフレームのキューイング時にPowerStateを参照するように修正
//              2.36.00 2.36.00  Seyama   MP動作中に接続すると最初のTBTTでActiveにならないバグ対策
//  02/22/2005  2.37.00 2.37.00  Seyama   FLASH_Wait関数修正
//  02/24/2005  2.38.00 2.38.00  Seyama   DeAuth、DisAssの送信失敗時にWL_CMDRES_FAILUREを返すように修正
//  03/02/2005  2.39.00 2.39.00  Seyama   Scan時のSSIDチェックで自身のSSIDLengthまで一致チェックを行うように修正
//  03/11/2005  2.40.00 2.40.00  Seyama   Scan結果の情報にElement情報を追加
//  03/15/2005  2.41.00 2.41.00  Seyama   gameInfoとotherElementとunion型に修正
//  03/22/2005  2.42.00 2.42.00  Seyama   TestSignalコマンドではEnableChannel設定を無視するように修正
//  03/28/2005  2.43.00 2.43.00  Seyama   BuffaloのステルスSSID対応
//  04/01/2005  2.44.00 2.44.00  Seyama   非CLASS3のSTAからKeyDataを受信したらDeAuthを発行するように修正
//                                        CAMのLifeTime切れでCLASS2以上のSTAに対してDeAuthを発行するように修正
//                                        親機においてAssResponseフレーム送信失敗時にMLME-Ass.Ind(AID=0x00FF)を発行するように修正
//  04/01/2005  2.45.00 2.45.00  Seyama   親機においてAssResponseフレーム送信失敗時にDeAuthを送信するように修正
//  04/05/2005  2.46.00 2.46.00  Seyama   AssResのフレームライフタイム切れのとき、ハングアップするバグを修正
//  04/08/2005  2.47.00 2.47.00  Seyama   Managementフレームはライフタイム切れでも少なくとも１回送信するように修正
//  04/25/2005  2.48.00 2.47.00  Seyama   MITSUMI-RF用初期値修正
//  04/26/2005  2.48.01 2.47.00  Seyama   量産テスト用バージョン
//  05/06/2005  2.49.00 2.49.00  Seyama   CCAModeAndEDTh設定コマンドにAGCリミット値を追加
//  07/08/2005  2.50.00 2.49.00  Seyama   MM3218LockTime測定対応
//  07/14/2005  2.51.00 2.49.00  Sugiyama TxRxTest画面にRSSI平均表示(受信フレーム数分の平均を表示)を追加 
//  07/14/2005  2.51.01 2.49.00  Sugiyama RSSI平均を四捨五入するように修正、RFレジスタダンプをadrs=41まで表示修正
//  07/15/2005  2.52.00 2.52.00  Seyama   Join時のRateSetチェックをしないように修正
//  07/22/2005  2.53.00 2.52.00  Sugiyama MP子機において接続切断テスト実行時ARM9がハングアップしてしまうバグを修正
//  07/25/2005  2.54.00 2.54.00  Seyama   CAMタイムアウト後にCAMステートを不正に変更するバグを修正
//                                        CLASS2で取得したAIDをCLASS3にならない場合に開放しないバグを修正
//                                        DeAuthする前にKeyDataを送信しないように修正
//                                        ShortPreamble非サポートのBSSにJoinした後にShortPreambleサポートBSSに接続できなくなるバグを修正
//  07/26/2005  2.55.00 2.55.00  Seyama   CAMタイムアウト後の接続を切断する前にCLASS1に変更していた問題を修正
//  07/27/2005  2.56.00 2.56.00  Seyama   AssResponse中に同じ宛先からAssReqを受信するとAIDを再取得していた問題を修正
//  07/28/2005  2.57.00 2.57.00  Seyama   NullKey応答選択コマンド追加
//                                        AlignをATTRIBUTE_ALIGNを使用するように修正
//  08/01/2005  2.58.00 2.58.00  Seyama   同じ子機への同じマネージメントフレームをキューイングしないように修正(FatalErr=0x0020対策)
//                                        MA-ClrData.reqによりKeyが削除された時にKSIDをクリアしていないバグを修正
//                                        Null応答しないMPのMP.indを発生しないように修正
//  08/02/2005  2.59.00 2.59.00  Seyama   Null応答しないMPシーケンスのMPACK.indを発生しないように修正
//  08/04/2005  2.60.00 2.60.00  Seyama   マネージメントフレームを少なくとも１回送信する機能を削除
//                                        マネージメントフレームのフレームライフタイムを設定値の８倍に修正
//                                        Keyの重複チェックが行われていたMACバグの対策
//  08/09/2005  2.61.00 2.61.00  Seyama   ResumeMP受信時にMP.indが発生しない問題を修正
//  08/12/2005  2.62.00 2.61.00  Seyama   AGBカートリッジシリアル対応
//  09/09/2005  2.63.00 2.63.00  Seyama   間違ったLongPreambleを送信するバグを修正(BBPのCR90を2にした)
//  09/16/2005  2.64.00 2.64.00  Seyama   ターゲットBeaconの一致条件としてSSID一致を削除(ステルス対策)
//  09/22/2005  2.65.00 2.64.00  Seyama   MM3156CS2用初期化データ追加
//  10/04/2005  2.64.D1 2.64.D1  Seyama   解析用WL
//  10/06/2005  2.64.02 2.64.02  Seyama   解析コード削除
//  10/14/2005  2.65.00 2.65.00  Seyama   ClrDataコマンドでKeyDataをクリアするタイミングを調整
//  11/01/2005  2.66.00 2.66.00  Seyama   MACカウンタバグ対策追加（完全対策不可能）
//                                        受信テストモード追加
//  12/02/2005  2.67.00 2.66.00  Seyama   AGBカートリッジシリアル初期化調整追加
//  12/09/2005  2.68.00 2.68.00  Seyama   USGにおいて連続送信状態になるバグ対策追加
//  12/28/2005  2.69.00 2.69.00  Seyama   USGにおいて不具合９が修正されたことによるTMPTTがDSに比べて短縮され、
//                                        MP通信エラーの発生頻度が増加する対策追加
//  01/06/2006  2.70.00 2.70.00  Seyama   TMPTT=0モード時はTMPTTが0になってからMPEND.indを発生させるように修正
//  01/07/2006  2.71.00 2.71.00  Seyama   USG-MAC/TMPTT=0モード時はTMPTTに+1ms追加する
//  01/23/2006  2.71.01 2.71.00	 Seyama   TXTコマンド修正
//  02/14/2006  2.72.00 2.72.00  Seyama   100%送信不具合検出コード追加
//                                        KSIDをクリアするタイミングを修正
//  03/28/2006  2.73.00 2.73.00	 Seyama   CodeWarrior 2.0に対応
//  03/30/2006  2.74.00 2.74.00  Seyama   CodeWarrior 2.0に対応(Prototype宣言修正)
//  05/10/2006  2.75.00 2.75.00  Seyama   2.72.00をマージ
//                                        Authフレームの確保サイズを修正
//                                        Management(PrbRes,Auth,DeAuth)の同時フレーム生成数に制限を追加
//  05/29/2006  2.76.00 2.76.00  Seyama   非CLASS3子機からKeyDataを受信したときMLME-DeAuth.indを発生するように修正
//                                        "能"+改行になっていた個所を修正
//  06/03/2006  2.77.00 2.77.00  Seyama   AssRespフレーム送信後、CLASS2のときのみCLASS3へ移行するように修正
//                                        (AssResp送信に時間がかかるとその前にAuthを受けてCLASS1になっている可能性がある)
//  06/13/2006  2.78.00 2.78.00  Seyama   DisAss,DeAuth.reqの送信フレームを正確に識別してcfmを発行するように修正
//
//======================== END OF FILE DESCRIPTION =============================
#ifndef	__REVISION_H_
#define	__REVISION_H_

#define	FW_REVISION	"2.78.00"
#define	WL_REVISION	"2.78.00"

#ifdef	SDK_ARM7
	#define MSG_PLATFORM	"SDK_ARM7"
#endif
#ifdef	SDK_ARM9
	#define MSG_PLATFORM	"SDK_ARM9"
#endif
#ifndef	MSG_PLATFORM
	#define MSG_PLATFORM	"Unknown"
#endif

#if	(DEBUG_WL==1)
#define	MSG_FW_PLATFORM1	"DEBUG"
#else
#define	MSG_FW_PLATFORM1	"RELEASE"
#endif


#endif	// __REVISION_H_
