/* arm7boot (Part 2) -- sdk/os_message.c  [NitroSDK SDK CODE (to be LINKED via lib*_sp.a, do not reimplement)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


int OS_ReceiveMessage(OSMessageQueue *mq,void **msg,int flags)

{
  uint state;
  longlong lVar1;

  state = thunk_OS_DisableInterrupts();
  while( true ) {
    if (mq->pMsgArray != (undefined **)0x0) {
      if (msg != (void **)0x0) {
        *msg = *(void **)((mq->queueSend).pTail + (int)(mq->queueReceive).pTail * 4);
      }
      lVar1 = _s32_div((int)((mq->queueReceive).pTail + 1),(int)(mq->queueReceive).pHead);
      (mq->queueReceive).pTail = (undefined *)((ulonglong)lVar1 >> 0x20);
      mq->pMsgArray = (undefined **)((int)mq->pMsgArray + -1);
      OS_WakeupThread(&mq->queueSend);
      thunk_OS_RestoreInterrupts(state);
      return 1;
    }
    if ((flags & 1U) == 0) break;
    OS_SleepThread((OSThreadQueue *)((int)&(mq->queueSend).pHead + 2));
  }
  thunk_OS_RestoreInterrupts(state);
  return 0;
}

/* ---------------------------------------------------------- */

int OS_SendMessage(OSMessageQueue *mq,void *msg,int flags)

{
  uint state;
  undefined *den;
  longlong lVar1;

  state = thunk_OS_DisableInterrupts();
  while( true ) {
    den = (mq->queueReceive).pHead;
    if ((int)mq->pMsgArray < (int)den) {
      lVar1 = _s32_div((int)((mq->queueReceive).pTail + (int)mq->pMsgArray),(int)den);
      *(void **)((mq->queueSend).pTail + (int)((ulonglong)lVar1 >> 0x20) * 4) = msg;
      mq->pMsgArray = (undefined **)((int)mq->pMsgArray + 1);
      OS_WakeupThread((OSThreadQueue *)((int)&(mq->queueSend).pHead + 2));
      thunk_OS_RestoreInterrupts(state);
      return 1;
    }
    if ((flags & 1U) == 0) break;
    OS_SleepThread(&mq->queueSend);
  }
  thunk_OS_RestoreInterrupts(state);
  return 0;
}

/* ---------------------------------------------------------- */

/* OS_InitMessageQueue(mq, msgArray, msgCount) (NitroSDK os_message.c). Layout OSMessageQueue : +0
   queueSend, +2 queueReceive, +4 msgArray, +8 msgCount, +0xc firstIndex, +0x10 usedCount. Paire :
   OS_SendMessage (037fe300), OS_ReceiveMessage (037fe288). */

void OS_InitMessageQueue(OSMessageQueue *mq,void **msgArray,int msgCount)

{
  *(undefined2 *)&(mq->queueSend).pHead = 0;
  *(undefined2 *)((int)&(mq->queueSend).pHead + 2) = 0;
  (mq->queueSend).pTail = (undefined *)msgArray;
  (mq->queueReceive).pHead = (undefined *)msgCount;
  (mq->queueReceive).pTail = (undefined *)0x0;
  mq->pMsgArray = (undefined **)0x0;
  return;
}

