/* nioufw: older WM of the firmware, see wmsp_private.h */
#define NIOUFW_WM_OLD
/*---------------------------------------------------------------------------*
  Project:  NitroSDK - WM - libraries
  File:     wmsp_port.c

  Copyright 2003-2006 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: wmsp_port.c,v $
  Revision 1.95  2006/07/06 11:09:08  okubata_ryoma
  undo

  Revision 1.93  2006/02/07 01:19:15  seiki_masashi
  minPollBmpMode 時の ping 送信に関する不具合を修正

  Revision 1.92  2006/01/18 02:12:28  kitase_hirotake
  do-indent

  Revision 1.91  2005/12/09 11:43:29  seiki_masashi
  実行時の送信バッファサイズチェックの不具合を修正

  Revision 1.90  2005/12/09 07:25:27  seiki_masashi
  WmspGetTmptt 関数内の txop の計算ミスを修正
  WmspGetTmptt 関数の計算先の VCount 値を mp_parentVCount に変更

  Revision 1.89  2005/12/07 03:10:17  seiki_masashi
  warning 対策

  Revision 1.88  2005/12/06 14:59:35  seiki_masashi
  sendBufSize が足りなかった場合の処理を追加

  Revision 1.87  2005/12/01 15:05:15  seiki_masashi
  WMPortSend/RecvCallback 構造体に maxSend/RecvDataSize フィールドを追加

  Revision 1.86  2005/12/01 14:01:54  seiki_masashi
  MP フレーム送信時に毎回受信バッファのサイズを確認するように変更

  Revision 1.85  2005/11/25 11:36:45  seiki_masashi
  WMSPWork, WMArm7Buf 及び WMStatus 構造体へのアクセス方法を最適化

  Revision 1.84  2005/11/16 06:44:49  seiki_masashi
  デバッグ用コードの修正

  Revision 1.83  2005/07/30 14:46:35  seiki_masashi
  mp_setDataFlag でのガードを一時的に無効に

  Revision 1.82  2005/07/30 13:07:22  seiki_masashi
  WmspMakePortPacket 関数の不要な引数を除去
  mp_setDataFlag で再入の簡単なフィルタリングを行うように変更

  Revision 1.81  2005/06/08 08:42:37  seiki_masashi
  WMStatus.mp_limitCount によるフレームあたりの MP 通信回数制限の追加

  Revision 1.80  2005/03/04 14:45:35  seiki_masashi
  デバッグ表示の修正

  Revision 1.79  2005/03/04 14:22:56  seiki_masashi
  warning 対応

  Revision 1.78  2005/03/04 14:09:54  seiki_masashi
  warning 対応

  Revision 1.77  2005/03/04 05:51:44  seiki_masashi
  送信するシークエンス番号の上位1ビットを必ず0にするように修正
  パケット重複チェックで範囲が狭すぎたのを修正
  デバッグ出力の修正

  Revision 1.76  2005/03/04 03:57:54  seiki_masashi
  resume の不具合を修正
  WMSP_PutSendQueue の引数に childBitmap を追加
  WMSP_CleanSendQueue で sendingBitmap も変更するように変更

  Revision 1.75  2005/03/03 15:06:11  seiki_masashi
  送信先管理を大幅に修正

  Revision 1.74  2005/02/28 05:26:30  yosizaki
  do-indent.

  Revision 1.73  2005/02/23 12:48:14  seiki_masashi
  デバッグ表示の整理

  Revision 1.72  2005/02/22 06:22:30  seiki_masashi
  aid のチェックを追加

  Revision 1.71  2005/02/22 05:48:00  seiki_masashi
  OS_Panic を WM_WARNING に変更

  Revision 1.70  2005/02/22 02:14:47  seiki_masashi
  WM_ASSERT の挿入

  Revision 1.69  2005/02/18 12:27:45  seiki_masashi
  デバッグ用スイッチの判定文を #if から #ifdef に変更

  Revision 1.68  2005/02/18 07:52:53  seiki_masashi
  warning 対策

  Revision 1.67  2005/02/17 04:47:21  seiki_masashi
  WMSP_CleanSendQueue 内の無限ループのバグを修正

  Revision 1.66  2005/02/16 00:34:52  seiki_masashi
  WMSP_CleanSendQueue の処理を変更

  Revision 1.65  2005/02/13 22:38:06  seiki_masashi
  再送時に特定の条件で発生する不具合を修正

  Revision 1.64  2005/01/31 03:16:33  seiki_masashi
  除算の除去のため、常に速度優先で最適化を行うように指定

  Revision 1.63  2005/01/18 12:59:50  seiki_masashi
  シークエンス番号の許容値を妥当な値まで縮小
  restBitmap に正しい値が入っていなかった不具合を修正

  Revision 1.62  2005/01/17 12:50:14  seiki_masashi
  1フレームに2パケット以上の同 port への Sequential 通信が乗っていた場合の
  再送処理時にパケットが複製されてしまう場合がある不具合の修正

  Revision 1.61  2005/01/11 07:45:38  takano_makoto
  fix copyright header.

  Revision 1.60  2005/01/06 06:53:00  seiki_masashi
  WmspGetTmptt の高速化と、特定の VCount で発生する不具合の修正

  Revision 1.59  2005/01/06 02:58:57  seiki_masashi
  u16 への型変換を減らすように最適化

  Revision 1.58  2004/11/30 06:08:31  seiki_masashi
  デバッグ出力の変更

  Revision 1.57  2004/10/22 09:35:16  seiki_masashi
  Resume 用関数の追加

  Revision 1.56  2004/10/05 07:37:44  seiki_masashi
  Packet Header の length フィールドが 0 だったら 512 バイト長を示すように変更

  Revision 1.55  2004/10/04 00:17:29  seiki_masashi
  small fix.

  Revision 1.54  2004/10/01 04:06:22  terui
  MI_CpuCopy16をMI_CpuCopyFastに統一。

  Revision 1.53  2004/09/30 12:11:55  seiki_masashi
  MI_DmaCopy16 を MI_CpuCopy16 に変更

  Revision 1.52  2004/09/27 03:28:58  seiki_masashi
  small fix.

  Revision 1.51  2004/09/27 03:14:16  seiki_masashi
  small fix.

  Revision 1.50  2004/09/25 15:03:54  seiki_masashi
  WMSP_CleanSendQueue の追加

  Revision 1.49  2004/09/23 09:45:59  seiki_masashi
  デバッグ出力を OS_Printf から OS_TPrintf に変更

  Revision 1.48  2004/09/20 05:11:25  ooe
  "* 63.5 / 10" を "127 /20"に修正。

  Revision 1.47  2004/09/17 06:35:23  seiki_masashi
  WmspMakePortPacket と WMSP_FlushSendQueue での state チェックを厳密に変更
  WMPortRecvCallback.myAid フィールドの追加

  Revision 1.46  2004/09/15 06:28:42  seiki_masashi
  minPollBmpMode の時のみ、60フレームに1回 ping フレームを送信するように変更

  Revision 1.45  2004/09/09 12:39:09  seiki_masashi
  txop が WM_HEADER_SIZE 分小さかったことを修正

  Revision 1.44  2004/09/09 08:49:16  seiki_masashi
  WMPortSendCallback.destBitmap を restBitmap に rename

  Revision 1.43  2004/09/09 05:09:53  seiki_masashi
  SetMPData の callback に引数を渡せるように変更

  Revision 1.42  2004/09/03 11:56:22  seiki_masashi
  送信完了 callback で WM_ERRCODE_TIMEOUT を廃止

  Revision 1.41  2004/09/03 09:17:35  seiki_masashi
  送信時に seqNo を 0x7fff でマスク

  Revision 1.40  2004/09/03 05:06:04  seiki_masashi
  minPollBmpMode でも正常に制御できるように変更

  Revision 1.39  2004/09/03 04:44:31  seiki_masashi
  子機変動時の送受信処理の調整

  Revision 1.38  2004/09/02 09:10:55  seiki_masashi
  small fix.

  Revision 1.37  2004/09/01 07:57:03  seiki_masashi
  MAC 関係の定数を wmsp_mac.h へ移動

  Revision 1.36  2004/09/01 03:01:07  seiki_masashi
  small fix

  Revision 1.35  2004/08/31 09:24:44  seiki_masashi
  排他制御の調整

  Revision 1.34  2004/08/30 08:33:50  seiki_masashi
  排他処理の強化

  Revision 1.33  2004/08/27 10:47:41  seiki_masashi
  small fix.

  Revision 1.32  2004/08/27 08:16:36  seiki_masashi
  新しいフレームに入ると再送モードから通常通信に復帰するよう変更

  Revision 1.31  2004/08/27 06:47:39  seiki_masashi
  再送処理の変更

  Revision 1.30  2004/08/27 04:55:01  seiki_masashi
  子機送信データが上書きされる不具合を修正

  Revision 1.29  2004/08/26 07:19:37  seiki_masashi
  childMaxSize を maxReceiveSize に置き換え

  Revision 1.28  2004/08/26 04:26:50  seiki_masashi
  ParsePortPacket 時に length が status->maxReceiveSize 以下であることを確認

  Revision 1.27  2004/08/25 09:19:19  seiki_masashi
  small fix

  Revision 1.26  2004/08/25 08:17:52  seiki_masashi
  status->mp_minPollBmpMode と mp_singlePacketMode の追加

  Revision 1.25  2004/08/19 06:27:18  seiki_masashi
  再送処理の一部変更

  Revision 1.24  2004/08/19 02:15:00  seiki_masashi
  送信制御の一部変更

  Revision 1.23  2004/08/18 12:36:57  ooe
  WmspGetTmptt()を追加

  Revision 1.22  2004/08/18 03:48:10  seiki_masashi
  複数パケット送信の不具合の修正

  Revision 1.21  2004/08/18 02:06:23  seiki_masashi
  デバッグ出力の変更

  Revision 1.20  2004/08/18 00:22:58  seiki_masashi
  small fix

  Revision 1.19  2004/08/17 12:45:23  seiki_masashi
  送信バッファをユーザプログラム指定のものを使用するように変更
  送信パケット中にあて先ビットマップの追加
  1MP中に複数パケットの送信を可能に

  Revision 1.18  2004/08/16 05:58:18  seiki_masashi
  SendMaMp() の引数 pollbmp の意味の変更（基本的に 0xffff を渡すように）

  Revision 1.17  2004/08/12 14:27:27  seiki_masashi
  WMStatus.maxSendSize の追加
  送信データがない場合は sendQueueInUse を立てないように変更
  FlushSendQueue は sendQueueInUse が寝ていれば何もしないように変更

  Revision 1.16  2004/08/12 01:07:46  seiki_masashi
  small fix

  Revision 1.15  2004/08/11 04:24:06  seiki_masashi
  Debug メッセージの変更

  Revision 1.14  2004/08/09 10:24:16  seiki_masashi
  small fix

  Revision 1.13  2004/08/09 10:18:26  seiki_masashi
  PutSendQueue の第一引数を priority に変更
  送信が終わるまで senqQueue の再設定をできないように排他制御を実装

  Revision 1.12  2004/08/07 10:21:46  seiki_masashi
  送受信した packet の seq 番号も ARM9 に通知するように変更

  Revision 1.11  2004/08/07 06:49:21  seiki_masashi
  WMSP_ParsePortPacket() : 受信データがなければ早々に return

  Revision 1.10  2004/08/07 05:21:18  seiki_masashi
  デバッグ出力もろもろ
  CheckSendQueue を一時的に無効に

  Revision 1.9  2004/08/07 01:22:16  seiki_masashi
  sendQueue の操作時には Mutex を取るように

  Revision 1.8  2004/08/07 00:21:23  seiki_masashi
  keySharing の処理を WM9 に移動
  seqNo の処理の修正

  Revision 1.7  2004/08/06 05:12:33  seiki_masashi
  WMSP_CheckSendQueue() の追加（デバッグ用）

  Revision 1.6  2004/08/05 12:44:10  seiki_masashi
  sequential な packet の受信時処理

  Revision 1.5  2004/08/05 11:56:45  seiki_masashi
  再送時の処理の bug fix

  Revision 1.4  2004/08/05 10:00:20  seiki_masashi
  連続転送モードの実装変更

  Revision 1.3  2004/08/05 08:25:54  seiki_masashi
  sendQueue の実装に伴う変更

  Revision 1.2  2004/08/04 07:13:34  seiki_masashi
  WMSP_InitSendQueue の追加

  Revision 1.1  2004/08/04 05:15:15  seiki_masashi
  Port 処理用に新規追加


  $NoKeywords: $
 *---------------------------------------------------------------------------*/

#include "wmsp_private.h"

/*---------------------------------------------------------------------------*
    nioufw: firmware WM port layer (NITRO SDK ipl_branch, September 2004), rebuilt from the
    firmware code: the send queue entries have no rest/sent/sending bitmaps (destBitmap is
    narrowed in place), the ready bitmap gates the destinations, data is copied with
    MI_DmaCopy16, no ping/size bookkeeping of the 3.x MP parameters.
 *---------------------------------------------------------------------------*/
#define WM_MAMP_VCOUNT_MARGIN   2
#define WMSP_VCOUNT_PARENT_MP   260     // V-Alarm line of the parent MP (wmsp_valarm.c)

#define TIME_BYTE_2M            4       // us
#define TIME_PREAMBLE_SHORT     96      // us
#define TIME_SLOT               20      // us
#define TIME_SIFS               10      // us
#define TIME_PIFS               (TIME_SIFS + TIME_SLOT) // us
#define TIME_DIFS               (TIME_PIFS + TIME_SLOT) // us
#define TIME_MAX_MP_BACKOFF     (TIME_DIFS + 620)
#define MPACK_2M_S              (TIME_SIFS + TIME_PREAMBLE_SHORT + 32*TIME_BYTE_2M)

#define WM_PACKED_PACKET_MAX    64      // (not yet in the firmware wm.h)

static int WmspMakePortPacket(u32 pollBitmap, int restSize, u16 *wmHeader, u16 *sendBuf,
                              u16 *destBitmap, u16 *dataLength);
static u16 WmspGetTmptt(u32 dataLength, u32 txop, u32 pollBitmap);

static u16 WmspGetTmptt(u32 dataLength, u32 txop, u32 pollBitmap)
{
    s32     tmptt;
    u16     pollCnt;
    u32     mp_time;
    int     i;

    pollCnt = 0;
    for (i = 0; i < 16; i++)
    {
        if (pollBitmap & (1 << i))
        {
            pollCnt++;
        }
    }
    mp_time = (u32)(TIME_PREAMBLE_SHORT + (28 + 4 + dataLength + 2) * TIME_BYTE_2M);
    mp_time += TIME_MAX_MP_BACKOFF + txop * pollCnt + MPACK_2M_S;

    tmptt = (int)(WMSP_VCOUNT_PARENT_MP - WM_MAMP_VCOUNT_MARGIN - GX_GetVCount());
    if (tmptt < 0)
    {
        tmptt += 263;
    }
    tmptt *= 127;

#if defined(SDK_CW) || defined(__MWERKS__)
#pragma optimize_for_size off
#endif
    tmptt /= 20;

    if (tmptt * 10 < mp_time)
    {
        tmptt = 0;
    }

    return (u16)tmptt;
}

void WMSP_ParsePortPacket(u16 aid, u16 wmHeader, u16 *data, u16 length, WMMpRecvBuf *recvBuf)
{
    WMStatus *status = WMSP_GetSystemWork()->wm7buf->status;
    int     restSize = length;
    BOOL    firstPacketFlag;

    if (length == 0)
    {
        return;
    }
    if (length > status->maxReceiveSize)
    {
        return;
    }
    if (aid == status->aid || aid >= (WM_NUM_MAX_CHILD + 1))
    {
        return;
    }
    if (length & 1 == 1)
    {
        return;
    }

    firstPacketFlag = TRUE;

    while (restSize > 0)
    {
        int     len, packetLength;
        BOOL    destBmpFlag, seqNoFlag;
        u16    *header;
        u16    *footer;
        u16    *contents;
        u32     port;
        u16     seqNo = 0xffffU;

        if (firstPacketFlag == TRUE)
        {
            firstPacketFlag = FALSE;
            header = &wmHeader;
        }
        else
        {
            header = data;
            data++;
            restSize -= WM_HEADER_SIZE;
        }

        len = (*header & WM_HEADER_LENGTH_MASK) * WM_HEADER_LENGTH_SCALE;
        destBmpFlag = (*header & WM_HEADER_DEST_BITMAP) ? TRUE : FALSE;
        seqNoFlag = (*header & WM_HEADER_SEQ_FLAG) ? TRUE : FALSE;
        packetLength = len + (seqNoFlag ? 2 : 0) + (destBmpFlag ? 2 : 0);
        restSize -= packetLength;

        if (restSize < 0)
        {
            break;
        }

        port = ((u16)(((*header) & WM_HEADER_PORT_MASK) >> WM_HEADER_PORT_SHIFT));
        contents = data;
        footer = (u16 *)((u32)data + len);

        data = (u16 *)((u32)data + packetLength);

        if (seqNoFlag == TRUE)
        {
            u16    *pCurrSeqNo = &(status->portSeqNo[aid][port & WM_SEQ_PORT_MASK]);
            u32     currSeqNo = *pCurrSeqNo;

            seqNo = *footer;
            footer++;

            if (currSeqNo & 1)
            {
                *pCurrSeqNo = (u16)(seqNo << 1);
            }
            else
            {
                seqNo <<= 1;
                if ((u16)(currSeqNo - seqNo) < (WM_PACKED_PACKET_MAX << 1))
                {
                    continue;
                }
                else
                {
                    *pCurrSeqNo = (u16)seqNo;
                }
            }
        }

        if (destBmpFlag == TRUE)
        {
            u32     destBitmap;

            destBitmap = *footer;
            footer++;

            if (!(destBitmap & (1 << status->aid)))
            {
                continue;
            }
        }

        if (len > 0)
        {
            WMPortRecvCallback *cb_Port;
            cb_Port = (WMPortRecvCallback *)WMSP_GetBuffer4Callback2Wm9();

            cb_Port->apiid = WM_APIID_PORT_RECV;
            cb_Port->errcode = WM_ERRCODE_SUCCESS;
            cb_Port->state = WM_STATECODE_PORT_RECV;
            cb_Port->port = (u16)port;
            cb_Port->recvBuf = recvBuf;
            cb_Port->data = contents;
            cb_Port->length = (u16)len;
            cb_Port->aid = aid;
            cb_Port->myAid = status->aid;
            cb_Port->seqNo = (u16)seqNo;
            WMSP_ReturnResult2Wm9(cb_Port);
        }
    }
}

BOOL WMSP_FlushSendQueue(BOOL timeout, u16 pollBitmap)
{
    WMStatus *status = WMSP_GetSystemWork()->wm7buf->status;
    WMPortSendQueueData *queueData = status->sendQueueData;
    int     iPrio;
    BOOL    isParent;
    u32     childBitmap;
    BOOL    retryFlag = FALSE;

    if (status->state == WM_STATE_MP_PARENT)
    {
        isParent = TRUE;
    }
    else if (status->state == WM_STATE_MP_CHILD)
    {
        isParent = FALSE;
    }
    else
    {
        return FALSE;
    }

    OS_LockMutex(&status->sendQueueMutex);

    if (status->sendQueueInUse == FALSE)
    {
        OS_UnlockMutex(&status->sendQueueMutex);
        return FALSE;
    }

    if (isParent == TRUE)
    {
        childBitmap = status->mp_readyBitmap;
    }
    else
    {
        childBitmap = 0x0001U;
    }

    for (iPrio = 0; iPrio < WM_PRIORITY_LEVEL; iPrio++)
    {
        WMPortSendQueue *queue = &status->sendQueue[iPrio];
        u32     tmpTail = WM_SEND_QUEUE_END;
        u32     tmpHead = WM_SEND_QUEUE_END;
        u32     index;

        for (index = queue->head; index != WM_SEND_QUEUE_END; index = queue->head)
        {
            WMPortSendQueueData *data = &queueData[index];

            if ((data->destBitmap & (u16)childBitmap) != 0 &&
                (timeout || (pollBitmap & data->destBitmap) != 0) &&
                ((data->port & WM_SEQ_PORT_FLAG) || data->retryCount != 0))
            {
                retryFlag = TRUE;

                if (data->retryCount != 0)
                {
                    data->retryCount--;
                }
                if (!timeout)
                {
                    data->destBitmap &= pollBitmap;
                }

                if (data->next == WM_SEND_QUEUE_END)
                {
                    queue->tail = WM_SEND_QUEUE_END;
                }
                queue->head = data->next;
                data->next = WM_SEND_QUEUE_END;

                if (tmpTail == WM_SEND_QUEUE_END)
                {
                    tmpHead = index;
                }
                else
                {
                    queueData[tmpTail].next = (u16)index;
                }
                tmpTail = index;
            }
            else
            {
                WMPortSendCallback *cb_PortSend;

                cb_PortSend = (WMPortSendCallback *)WMSP_GetBuffer4Callback2Wm9();

                cb_PortSend->apiid = WM_APIID_PORT_SEND;
                if ((data->destBitmap & (u16)childBitmap) == 0)
                {
                    cb_PortSend->errcode = WM_ERRCODE_SUCCESS;
                    data->destBitmap = 0;
                }
                else if (timeout || (pollBitmap & data->destBitmap) != 0)
                {
                    if (!timeout)
                    {
                        data->destBitmap &= pollBitmap & (u16)childBitmap;
                    }
                    cb_PortSend->errcode = WM_ERRCODE_SEND_FAILED;
                }
                else
                {
                    cb_PortSend->errcode = WM_ERRCODE_SUCCESS;
                }
                cb_PortSend->state = WM_STATECODE_PORT_SEND;
                cb_PortSend->port = data->port;
                cb_PortSend->restBitmap = data->destBitmap;
                cb_PortSend->size = data->size;
                cb_PortSend->data = data->data;
                cb_PortSend->callback = data->callback;
                cb_PortSend->arg = data->arg;
                cb_PortSend->seqNo = data->seqNo;
                WMSP_ReturnResult2Wm9(cb_PortSend);

                if (data->next == WM_SEND_QUEUE_END)
                {
                    queue->tail = WM_SEND_QUEUE_END;
                }
                queue->head = data->next;
                data->next = WM_SEND_QUEUE_END;

                if (status->sendQueueFreeList.tail == WM_SEND_QUEUE_END)
                {
                    status->sendQueueFreeList.head = (u16)index;
                }
                else
                {
                    queueData[status->sendQueueFreeList.tail].next = (u16)index;
                }
                status->sendQueueFreeList.tail = (u16)index;
            }
        }

        if (tmpTail != WM_SEND_QUEUE_END)
        {
            queueData[tmpTail].next = status->readyQueue[iPrio].head;
            if (status->readyQueue[iPrio].tail == WM_SEND_QUEUE_END)
            {
                status->readyQueue[iPrio].tail = (u16)tmpTail;
            }
            status->readyQueue[iPrio].head = (u16)tmpHead;
        }
    }

    status->sendQueueInUse = FALSE;

    OS_UnlockMutex(&status->sendQueueMutex);

    return retryFlag;
}

int WMSP_PutSendQueue(u16 priority, u16 port, u16 destBitmap, const u16 *sendData,
                      u16 sendDataSize, WMCallbackFunc callback, void *arg)
{
    WMStatus *status = WMSP_GetSystemWork()->wm7buf->status;
    WMPortSendQueueData *queueData = status->sendQueueData;
    WMPortSendQueue *queue = &status->readyQueue[priority];
    WMPortSendQueueData *newData;
    u16     newIndex;

    if (sendDataSize == 0)
    {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (sendDataSize + ((port & WM_SEQ_PORT_FLAG) ? 2 : 0) > status->maxSendSize)
    {
        return WM_ERRCODE_INVALID_PARAM;
    }

    OS_LockMutex(&status->sendQueueMutex);

    newIndex = status->sendQueueFreeList.head;

    if (newIndex == WM_SEND_QUEUE_END)
    {
        OS_UnlockMutex(&status->sendQueueMutex);
        return WM_ERRCODE_SEND_QUEUE_FULL;
    }

    newData = &queueData[newIndex];

    status->sendQueueFreeList.head = newData->next;
    if (status->sendQueueFreeList.tail == newIndex)
    {
        status->sendQueueFreeList.tail = WM_SEND_QUEUE_END;
    }

    newData->port = port;
    newData->destBitmap = destBitmap;
    newData->data = sendData;
    newData->size = sendDataSize;
    newData->callback = callback;
    newData->arg = arg;
    newData->next = WM_SEND_QUEUE_END;
    newData->seqNo = 0xffffU;
    newData->retryCount = status->mp_defaultRetryCount;

    if (queue->tail == WM_SEND_QUEUE_END)
    {
        queue->head = newIndex;
    }
    else
    {
        queueData[queue->tail].next = newIndex;
    }
    queue->tail = newIndex;

    OS_UnlockMutex(&status->sendQueueMutex);

    return WM_ERRCODE_OPERATING;
}

static int WmspMakePortPacket(u32 pollBitmap, int restSize, u16 *wmHeader, u16 *sendBuf,
                              u16 *destBitmap, u16 *dataLength)
{
    WMSPWork *sys = WMSP_GetSystemWork();
    WMStatus *status = sys->wm7buf->status;
    u16     portBitmap;
    u16     mpReadyBitmap;
    BOOL    firstPacket;
    BOOL    isParent;
    u16     tmpDestBitmap;
    u16     tmpDataLength;
    u16    *write_p;

    if (status->state == WM_STATE_MP_PARENT)
    {
        isParent = TRUE;
    }
    else if (status->state == WM_STATE_MP_CHILD)
    {
        isParent = FALSE;
    }
    else
    {
        return WM_ERRCODE_FAILED;
    }

    tmpDestBitmap = 0;
    *wmHeader = 0;
    *destBitmap = 0;
    *dataLength = 0;
    tmpDataLength = 0;

    mpReadyBitmap = (u16)((isParent == TRUE) ? status->mp_readyBitmap : 0x0001U);

    if (restSize < 0)
    {
        return WM_ERRCODE_FAILED;
    }

    portBitmap = 0;
    write_p = sendBuf;
    firstPacket = TRUE;

    OS_LockMutex(&status->sendQueueMutex);

    if (status->sendQueueInUse == TRUE)
    {
        OS_UnlockMutex(&status->sendQueueMutex);
        return WM_ERRCODE_FAILED;
    }
    status->sendQueueInUse = TRUE;

    {
        WMPortSendQueueData *queueData = status->sendQueueData;
        u16     iPrio;

        for (iPrio = 0; iPrio < WM_PRIORITY_LEVEL && restSize > WM_HEADER_SIZE; iPrio++)
        {
            WMPortSendQueue *queue;
            WMPortSendQueue *sendQueue;
            u32     index;
            u16    *prevPointer;
            u32     prevIndex;

            queue = &(status->readyQueue[iPrio]);
            sendQueue = &(status->sendQueue[iPrio]);
            prevPointer = &queue->head;
            prevIndex = WM_SEND_QUEUE_END;
            for (index = queue->head; index != WM_SEND_QUEUE_END && restSize > WM_HEADER_SIZE;
                 index = (u16)((index != WM_SEND_QUEUE_END) ? queueData[index].next : queue->head))
            {
                WMPortSendQueueData *data = &(queueData[index]);
                u16     portBit;
                u16     currDestBitmap;
                BOOL    addSeqNoFlag, addDestBmpFlag;

                portBit = (u16)(1U << data->port);
                if ((u16)(portBitmap & portBit) != 0)
                {
                    goto next_packet;
                }
                portBitmap |= portBit;

                currDestBitmap = (data->destBitmap & mpReadyBitmap);

                if (isParent && (currDestBitmap & ~(mpReadyBitmap & pollBitmap) & ~1))
                {
                    goto next_packet;
                }

                addSeqNoFlag = (data->port & WM_SEQ_PORT_FLAG) ? TRUE : FALSE;

                addDestBmpFlag = (isParent && ((data->destBitmap | 1) != 0xffffU)) ? TRUE : FALSE;

                if ((data->size & 1) == 1)
                {
                    data->size++;
                }

                if (data->size + (firstPacket ? 0 : WM_HEADER_SIZE) + (addSeqNoFlag ? 2 : 0) +
                    (addDestBmpFlag ? 2 : 0) <= restSize)
                {
                    if (firstPacket == FALSE)
                    {
                        wmHeader = write_p;
                        *wmHeader = 0;
                        write_p++;
                        tmpDataLength += WM_HEADER_SIZE;
                        restSize -= WM_HEADER_SIZE;
                    }
                    *wmHeader |= ((data->port << WM_HEADER_PORT_SHIFT) & WM_HEADER_PORT_MASK)
                        | ((data->size / WM_HEADER_LENGTH_SCALE) & WM_HEADER_LENGTH_MASK);

                    MI_DmaCopy16(sys->dmaNo, data->data, write_p, data->size);
                    write_p += data->size / sizeof(u16);
                    tmpDataLength += data->size;
                    restSize -= data->size;

                    if (addSeqNoFlag == TRUE)
                    {
                        u16     seqNo;
                        if (data->seqNo & 1)
                        {
                            seqNo = status->portSeqNo[status->aid][data->port & WM_SEQ_PORT_MASK]++;
                            data->seqNo = (u16)(seqNo << 1);
                        }
                        else
                        {
                            seqNo = (u16)((data->seqNo >> 1U) & 0x7fffU);
                        }

                        *write_p = seqNo;
                        write_p++;
                        tmpDataLength += 2;
                        restSize -= 2;
                    }

                    if (addDestBmpFlag == TRUE)
                    {
                        *wmHeader |= WM_HEADER_DEST_BITMAP;
                        *write_p = (u16)currDestBitmap;
                        write_p++;
                        tmpDataLength += 2;
                        restSize -= 2;
                    }

                    if (firstPacket == TRUE)
                    {
                        firstPacket = FALSE;
                    }

                    if (queue->tail == index)
                    {
                        queue->tail = (u16)prevIndex;
                    }
                    *prevPointer = data->next;

                    data->next = WM_SEND_QUEUE_END;
                    if (sendQueue->tail == WM_SEND_QUEUE_END)
                    {
                        sendQueue->head = (u16)index;
                    }
                    else
                    {
                        queueData[sendQueue->tail].next = (u16)index;
                    }
                    sendQueue->tail = (u16)index;

                    portBitmap &= ~portBit;

                    tmpDestBitmap |= data->destBitmap;

                    index = prevIndex;

                    if (status->mp_singlePacketMode == TRUE)
                    {
                        goto packet_found;
                    }
                }

              next_packet:
                if (index != WM_SEND_QUEUE_END)
                {
                    prevPointer = &(queueData[index].next);
                }
                else
                {
                    prevPointer = &queue->head;
                }
                prevIndex = index;
            }
        }
    }

  packet_found:

    *destBitmap = tmpDestBitmap;
    *dataLength = tmpDataLength;

    OS_UnlockMutex(&status->sendQueueMutex);

    return WM_ERRCODE_SUCCESS;
}

void WMSP_ResumeMaMP(u16 pollBitmap)
{
    WMSPWork *sys = WMSP_GetSystemWork();
    u32     wlBuf[128];

    (void)WMSP_WL_MaMp((u16 *)wlBuf, 0x8004, 0, 0, pollBitmap, 0, *(u16 *)MREG_TSF0, 0,
                       sys->wm7buf->status->mp_prevWmHeader, NULL);
}

void WMSP_SendMaMP(u16 pollBitmap)
{
    WMStatus *status = WMSP_GetSystemWork()->wm7buf->status;
    u32     wlBuf[128];
    u16     destBitmap;
    u16     dataLength;
    u16     wmHeader;
    u16     retryLimit;
    u16     txop;
    u16     currTsf;
    u16     tmptt;
    u16     currPollBitmap;
    BOOL    pingFlag = FALSE;
    u16    *sendBuf = (u16 *)status->mp_sendBuf;
    int     maxSize = status->maxSendSize;

    if (status->mp_newFrameFlag == TRUE)
    {
        pollBitmap = 0xffffU;
        status->mp_newFrameFlag = FALSE;
    }

    if (status->mp_pingFlag == TRUE)
    {
        pollBitmap = 0xffffU;
        pingFlag = TRUE;
        maxSize = 0;
        status->mp_pingFlag = FALSE;
    }

    if (WmspMakePortPacket(pollBitmap, maxSize, &wmHeader, sendBuf, &destBitmap, &dataLength)
        == WM_ERRCODE_FAILED)
    {
        return;
    }

    txop = (u16)(status->maxReceiveSize + WM_HEADER_SIZE);
    currTsf = *(u16 *)MREG_TSF0;

    if (status->mp_count == 1)
    {
        retryLimit = 0;
        tmptt = WmspGetTmptt(dataLength, txop, pollBitmap);
        wmHeader |= WM_HEADER_VSYNC;
    }
    else
    {
        retryLimit = 0;
        tmptt = 0;
    }

    if (status->mp_minPollBmpMode == TRUE)
    {
        if (pingFlag == FALSE)
        {
            currPollBitmap = (u16)(destBitmap & status->child_bitmap);
        }
        else
        {
            currPollBitmap = status->child_bitmap;
            txop = 0;
            tmptt = 0;
            status->mp_count++;
            wmHeader &= ~WM_HEADER_VSYNC;
        }
    }
    else
    {
        currPollBitmap = (u16)(pollBitmap & status->child_bitmap);
    }

    (void)WMSP_WL_MaMp((u16 *)wlBuf, 0, retryLimit, txop, currPollBitmap, tmptt, currTsf, dataLength,
                       wmHeader, sendBuf);

    status->mp_prevPollBitmap = currPollBitmap;
    status->mp_prevWmHeader = wmHeader;
}

void WMSP_SendMaKeyData(void)
{
    WMStatus *status = WMSP_GetSystemWork()->wm7buf->status;
    u32     wlBuf[128];
    WlMaKeyDataCfm *wlResult;
    u16    *sendBuf = (u16 *)status->mp_sendBuf;
    u16     destBitmap;
    u16     dataLength;
    u16     wmHeader;

    if (WmspMakePortPacket(0x0001U, status->maxSendSize, &wmHeader, sendBuf, &destBitmap,
                           &dataLength) == WM_ERRCODE_SUCCESS)
    {
        if (status->VSyncFlag == TRUE)
        {
            wmHeader |= WM_HEADER_VSYNC;
        }

        wlResult = WMSP_WL_MaKeyData((u16 *)wlBuf, dataLength, wmHeader, sendBuf);
        if (wlResult->resultCode == WL_CMDRES_SUCCESS)
        {
            status->mp_setDataFlag = TRUE;
        }
    }
}

void WMSP_InitSendQueue(void)
{
    WMStatus *status = WMSP_GetSystemWork()->wm7buf->status;
    u16     i;

    OS_LockMutex(&status->sendQueueMutex);

    MI_CpuClear16(status->sendQueueData, sizeof(status->sendQueueData));
    for (i = 0; i < WM_SEND_QUEUE_NUM - 1; i++)
    {
        status->sendQueueData[i].next = (u16)(i + 1);
    }
    status->sendQueueData[i].next = WM_SEND_QUEUE_END;

    status->sendQueueFreeList.head = 0;
    status->sendQueueFreeList.tail = i;

    for (i = 0; i < WM_PRIORITY_LEVEL; i++)
    {
        status->readyQueue[i].head = WM_SEND_QUEUE_END;
        status->readyQueue[i].tail = WM_SEND_QUEUE_END;

        status->sendQueue[i].head = WM_SEND_QUEUE_END;
        status->sendQueue[i].tail = WM_SEND_QUEUE_END;
    }

    OS_UnlockMutex(&status->sendQueueMutex);
}

