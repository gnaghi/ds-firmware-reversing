/*
 * wifi_task.c  --  WiFi: task manager, buffers (heap) and ARM7 command
 *                  interface (Mitsumi WL / Marionea driver).
 *
 * FUNCTIONAL RECONSTRUCTION ("user" code). Rewritten from the Ghidra
 * decompilation (src/arm7/boot/user/wireless.c), base 0x037FA800. Matches the
 * WL driver of the Marionea SDK (WL/src/TaskMan.c, BufMan.c, WlCmdIf.c); see
 * docs/analysis/arm7_wifi_sdk_match.md. The SDK code called (OS_*) is linked in.
 *
 * Canonical WL names kept (confirmed match): MainTaskRoutine, AddTask,
 * DeleteTask, LowestIdleTask, ExecuteMessage, AddHeapBuf, DeleteHeapBuf,
 * AllocateHeapBuf, ReleaseHeapBuf, MoveHeapBuf, NewHeapBuf, RequestCmdTask,
 * SendMessageToWmDirect.
 *
 * Structures (offsets in bytes, kameware/docs/spec/09_wifi.md section 9.13.3):
 *  - wlMan (DAT_*): pointer to the global WL management block.
 *  - TaskMan:
 *      +0x00 : EnQ[4]   (queue head per priority, u16)
 *      +0x08 : DeQ[4]   (queue tail per priority, u16)
 *      +0x10 : NextPri  (u16)   +0x12 : TaskPri (u16)   +0x14 : CurrTaskID (u16)
 *      +0x90 : TaskTbl[] (8-byte entries: NextId u16 @+0, Flag u16 @+2)
 *      TaskTbl[id].pTaskFunc : task function pointer (indirect dispatch).
 *  - HEAPBUF_MAN (list param):   *p=Head, p[1]=Tail, (u16)p[2]=Count, (u16)@+10=Flag
 *  - HEAPBUF_HEADER (block param): *p=Prev, p[1]=Next, (u16)@+8=queue flag,
 *                                  (u16)@+10=BufID (HEAPBUF_ID = 0xBF1D)
 *  Raw accesses *(...)(base + off) are kept as-is for lack of a struct.
 */

#include "fw_os.h"
#include "fw_hw.h"
#include "fw_wifi.h"

/* SDK (to be linked): threads / messages / IRQ / heap. */
extern int        OS_ReceiveMessage(OSMessageQueue *q, OSMessage *msg, s32 flag);
extern int        OS_SendMessage(OSMessageQueue *q, OSMessage msg, s32 flag);
extern u32        OS_DisableIrqMask(u32 mask);
extern u32        OS_EnableIrqMask(u32 mask);
extern void      *OS_AllocFromHeap(int id, int heap, u32 size);
extern void       OS_FreeToHeap(int id, int heap, void *ptr);

/* Indirect dispatch of tasks / commands (function pointers of the WL table).
 * The decompilation expresses them via _call_via_rN (call through register):
 * they are modelled as function pointers taken from the WL tables. */
extern void TaskFunc_Dispatch(u16 taskId);            /* (*pTaskTbl[id].pTaskFunc)() */
extern u16  CmdFunc_Dispatch(void *pReq, void *pCfm); /* (*pCmdTbl[v].pCmdFunc)()    */

/* ------------------------------------------------------------------ */
/* MainTaskRoutine  --  Original: Wl_TaskThread @ 0x037FB34C           */
/*                      (SDK: MainTaskRoutine in TaskMan.c:136)        */
/* Main loop of the WL thread: drains the message queue, then runs     */
/* the highest-priority pending task (otherwise lowers the             */
/* priority). WIRELESS|TIMER1 IRQs masked during the selection.        */
/* ------------------------------------------------------------------ */
extern int  *g_wlMan;          /* DAT_037FB3B4 : &(*wlMan) -> TaskMan block via * */
extern u32   g_recvQueueOffset;/* DAT_037FB3BC : offset of pRecvMsgQueue          */
extern u32   g_taskLast;       /* DAT_037FB3B8 : TASK_LAST (empty queue / final id)*/
extern u32   g_wlIrqMask;      /* DAT_037FB3C0 : OS_IE_WIRELESS|OS_IE_TIMER1      */

void MainTaskRoutine(void *arg)
{
    int  *pwlMan = g_wlMan;
    int   taskMan = *g_wlMan;        /* &TaskMan */
    u32   recvOff = g_recvQueueOffset;
    u32   taskLast = g_taskLast;
    u32   intr;
    u16   taskId;
    void *msg;

    (void)arg;

    *(u16 *)(taskMan + 0x10) = 0;    /* NextPri = 0    */
    *(u16 *)(taskMan + 0x14) = 0;    /* CurrTaskID = 0 */

    for (;;) {
        for (;;) {
            if (OS_ReceiveMessage(*(OSMessageQueue **)(*pwlMan + recvOff),
                                  (OSMessage *)&msg, 0 /*NOBLOCK*/) != 0) {
                ExecuteMessage((OSMessage *)&msg);
            }

            intr = OS_DisableIrqMask(g_wlIrqMask);
            *(u16 *)(taskMan + 0x12) = *(u16 *)(taskMan + 0x10);   /* TaskPri = NextPri */
            /* EnQ[TaskPri] != TASK_LAST -> there is a task to run */
            if (*(u16 *)(taskMan + (u32)*(u16 *)(taskMan + 0x12) * 2) != (u16)taskLast)
                break;
            *(u16 *)(taskMan + 0x10) += 1;     /* NextPri++ */
            OS_EnableIrqMask(intr);
        }
        OS_EnableIrqMask(intr);

        taskId = (u16)DeleteTask(*(u16 *)(taskMan + 0x12));
        *(u16 *)(taskMan + 0x14) = taskId;     /* CurrTaskID */
        TaskFunc_Dispatch(taskId);             /* (*pTaskTbl[CurrTaskID].pTaskFunc)() */
        *(u16 *)(taskMan + 0x14) = (u16)taskLast;  /* CurrTaskID = TASK_LAST */
    }
}

/* ------------------------------------------------------------------ */
/* AddTask  --  Original: Wl_PostTask @ 0x037FB3C4                     */
/*              (SDK: AddTask in TaskMan.c:291)                        */
/* Enqueues a task (by id) at the end of the given priority's queue    */
/* if it is free. If a non-IDLE task is added while the system is      */
/* IDLE, wakes the thread up with a message.                           */
/* ------------------------------------------------------------------ */
extern int *g_wlMan2;        /* DAT_037FB440 : *  -> &TaskMan                */
extern u32  g_wlIrqMask2;    /* DAT_037FB444 : OS_IE_WIRELESS|OS_IE_TIMER1   */
extern u32  g_taskLast2;     /* DAT_037FB448 : TASK_LAST                     */
extern u32  g_recvQueueOff2; /* DAT_037FB44C : offset of pRecvMsgQueue       */

void AddTask(s32 priority, u32 taskId)
{
    int  taskMan = *g_wlMan2;
    u32  intr;
    int  tblOff;
    u32  deqId;
    u16  id16;

    intr   = OS_DisableIrqMask(g_wlIrqMask2);
    tblOff = (int)taskId * 8;
    /* TaskTbl[taskId].Flag (@+0x92) == TASK_FREE (0) ? */
    if (*(u16 *)(taskMan + 0x92 + tblOff) == 0) {
        *(u16 *)(taskMan + 0x92 + tblOff) = 1;          /* Flag = TASK_RESERVED   */
        *(u16 *)(taskMan + 0x90 + tblOff) = (u16)g_taskLast2;  /* NextId = TASK_LAST */

        tblOff = (int)priority * 2;
        deqId  = *(u16 *)(taskMan + 8 + tblOff);        /* DeQ[priority]          */
        id16   = (u16)taskId;
        if (deqId == g_taskLast2) {
            *(u16 *)(taskMan + tblOff) = id16;          /* EnQ[priority] = taskId */
        } else {
            *(u16 *)(taskMan + deqId * 8 + 0x90) = id16;/* TaskTbl[DeQ].NextId    */
        }
        *(u16 *)(taskMan + 8 + tblOff) = id16;          /* DeQ[priority] = taskId */

        /* NextPri @+0x10 : if priority is higher, lower NextPri */
        if (priority < (int)(u32)*(u16 *)(taskMan + 0x10))
            *(u16 *)(taskMan + 0x10) = (u16)priority;
    }
    OS_EnableIrqMask(intr);

    /* IDLE -> wake-up by message if a non-IDLE task is enqueued while
     * TaskPri (@+0x12) == TASK_LOW_PRIORITY (3). */
    if (priority != 3 && *(u16 *)(taskMan + 0x12) == 3) {
        OS_SendMessage(*(OSMessageQueue **)(*g_wlMan2 + g_recvQueueOff2),
                       (OSMessage)0, 0 /*NOBLOCK*/);
    }
}

/* ------------------------------------------------------------------ */
/* DeleteTask  --  Original: Wl_PopTask @ 0x037FB450                   */
/*                 (SDK: DeleteTask in TaskMan.c:362)                  */
/* Dequeues the task at the head of the given priority's queue, marks  */
/* its entry TASK_FREE, updates head/tail. Returns the dequeued id.    */
/* ------------------------------------------------------------------ */
extern int *g_wlMan3;     /* DAT_037FB498 : *  -> &TaskMan          */
extern u32  g_wlIrqMask3; /* DAT_037FB49C : IRQ mask               */
extern u32  g_taskLast3;  /* DAT_037FB4A0 : TASK_LAST              */

u32 DeleteTask(u32 priority)
{
    int  taskMan = *g_wlMan3;
    u32  intr;
    u32  taskId;
    u16 *pEnQ;
    int  tblBase;
    int  idOff;
    u16  last;

    intr = OS_DisableIrqMask(g_wlIrqMask3);
    pEnQ = (u16 *)(taskMan + priority * 2);            /* &EnQ[priority] */
    taskId = (u32)*(u16 *)(taskMan + priority * 2);
    if (taskId != g_taskLast3) {
        tblBase = taskMan + 0x90;                      /* TaskTbl[]      */
        idOff   = (int)taskId * 8;
        *(u16 *)(tblBase + idOff + 2) = 0;             /* Flag = TASK_FREE */
        last = (u16)g_taskLast3;
        if (*(u16 *)(tblBase + idOff) == (u16)g_taskLast3) {
            /* NextId == TASK_LAST : queue emptied */
            *pEnQ    = last;                           /* EnQ[priority] = TASK_LAST */
            pEnQ[4]  = last;                           /* DeQ[priority] = TASK_LAST (offset +8 bytes) */
        } else {
            *pEnQ = *(u16 *)(tblBase + idOff);         /* EnQ[priority] = TaskTbl[id].NextId */
            *(u16 *)(tblBase + idOff) = last;          /* TaskTbl[id].NextId = TASK_LAST     */
        }
    }
    OS_EnableIrqMask(intr);
    return taskId;
}

/* ------------------------------------------------------------------ */
/* LowestIdleTask  --  Original: Wl_WaitAndProcessTask @ 0x037FB4A4    */
/*                     (SDK: LowestIdleTask in TaskMan.c:416)          */
/* Idle task (lowest priority): blocks on a message, processes it,     */
/* then re-enqueues itself (TASK_LOW_PRIORITY, LOWEST_IDLE id).        */
/* ------------------------------------------------------------------ */
extern int *g_wlMan4;      /* DAT_037FB4CC : *  -> WL block         */
extern u32  g_recvQueueOff4;/* DAT_037FB4D0 : offset pRecvMsgQueue  */

void LowestIdleTask(void)
{
    void *msg[2];

    OS_ReceiveMessage(*(OSMessageQueue **)(*g_wlMan4 + g_recvQueueOff4),
                      (OSMessage *)msg, 1 /*BLOCK*/);
    ExecuteMessage((OSMessage *)msg);
    AddTask(3 /*TASK_LOW_PRIORITY*/, 0xC /*LOWEST_IDLE_TASK_ID*/);
}

/* ------------------------------------------------------------------ */
/* ExecuteMessage  --  Original: Wl_ProcessRecvBlock @ 0x037FB4D4      */
/*                     (SDK: ExecuteMessage in TaskMan.c:501)          */
/* If the message carries a command, attaches it to the RequestCmd     */
/* queue then enqueues the REQUEST_CMD task (normal priority 2).       */
/* ------------------------------------------------------------------ */
extern int *g_wlMan5;        /* DAT_037FB4F8 : *  -> WL block                */
extern u32  g_requestCmdOff; /* DAT_037FB4FC : offset of HeapMan.RequestCmd  */

void ExecuteMessage(OSMessage *msg)
{
    if (*(int *)msg != 0) {
        NewHeapBuf((void *)(*g_wlMan5 + g_requestCmdOff), (void *)*(int *)msg);
        AddTask(2 /*TASK_NORMAL_PRIORITY*/, 0xB /*REQUEST_CMD_TASK_ID*/);
    }
}

#define HEAPBUF_ID  0xBF1D       /* integrity stamp of a heap buffer header */

/* ------------------------------------------------------------------ */
/* NewHeapBuf  --  Original @ 0x037FB500 (Ghidra: NewHeapBuf)          */
/* Links a block at the tail of a buffer queue WITHOUT checking its    */
/* header, then stamps it: queue flag = list flag, BufID = HEAPBUF_ID. */
/* Used for WM request buffers, which carry no ID yet (spec 09         */
/* section 9.13.3: this and AddHeapBuf were swapped before).           */
/* IRQs masked.                                                        */
/* ------------------------------------------------------------------ */
extern u32 g_wlIrqMaskBuf;  /* DAT_037FB548 : OS_IE_WIRELESS */

u32 NewHeapBuf(void *list, void *buf)
{
    int  *pList = (int *)list;
    int  *pBuf  = (int *)buf;
    u32   intr;
    int   tail;

    intr = OS_DisableIrqMask(g_wlIrqMaskBuf);
    if (*(short *)(pList + 2) == 0) {           /* Count == 0 */
        *pBuf  = -1;                            /* Prev = PREV_NONE */
        *pList = (int)pBuf;                     /* Head = buf       */
    } else {
        tail   = pList[1];                      /* Tail            */
        *pBuf  = tail;                          /* Prev = Tail     */
        *(int **)(tail + 4) = pBuf;             /* Tail->Next = buf */
    }
    pBuf[1] = -1;                               /* Next = NEXT_NONE */
    *(u16 *)(pBuf + 2) = *(u16 *)((int)pList + 10);  /* queue flag = list.Flag */
    *(u16 *)((int)pBuf + 10) = HEAPBUF_ID;      /* BufID                     */
    pList[1] = (int)pBuf;                       /* Tail = buf       */
    *(short *)(pList + 2) += 1;                 /* Count++          */
    OS_EnableIrqMask(intr);
    return 0;                                   /* HEAPBUF_SUCCESS  */
}

/* ------------------------------------------------------------------ */
/* DeleteHeapBuf  --  Original: Wl_DequeueBlock @ 0x037FB550           */
/*                    (SDK: DeleteHeapBuf in BufMan.c:408)             */
/* Removes a block from a queue. First checks its BufID (HEAPBUF_ID)   */
/* then that its flag matches the queue. Re-stitches the links.        */
/* Returns 0 (OK), 1 (bad BufID), 2 (flag mismatch).                   */
/* ------------------------------------------------------------------ */
extern u32 g_heapbufId;     /* DAT_037FB5D4 : HEAPBUF_ID (integrity constant)     */
extern u32 g_wlIrqMaskBuf2; /* DAT_037FB5D8 : OS_IE_WIRELESS                      */

u32 DeleteHeapBuf(void *list, void *buf)
{
    int *pList = (int *)list;
    int *pBuf  = (int *)buf;
    u32  intr;

    if (*(u16 *)((int)pBuf + 10) != g_heapbufId)         /* BufID/Flag check */
        return 1;
    if ((short)pBuf[2] != *(short *)((int)pList + 10))   /* queue flag       */
        return 2;

    intr = OS_DisableIrqMask(g_wlIrqMaskBuf2);
    *(short *)(pList + 2) = (short)pList[2] + -1;         /* Count-- */
    if ((short)pList[2] == 0) {
        *pList  = -1;                                    /* Head = HEAD_NONE */
        pList[1] = -1;                                   /* Tail = TAIL_NONE */
    } else if (pBuf == (int *)*pList) {                  /* at head */
        *pList = pBuf[1];                                /* Head = buf->Next */
        *(int *)*pList = -1;                             /* Head->Prev = NONE */
    } else if (pBuf == (int *)pList[1]) {                /* at tail */
        pList[1] = *pBuf;                                /* Tail = buf->Prev */
        *(int *)(pList[1] + 4) = -1;                     /* Tail->Next = NONE */
    } else {                                             /* in the middle */
        *(int *)pBuf[1] = *pBuf;                         /* Next->Prev = buf->Prev */
        *(int *)(*pBuf + 4) = pBuf[1];                   /* Prev->Next = buf->Next */
    }
    *(u16 *)(pBuf + 2) = 0;                              /* queue flag = 0 (HEAPBUF_NOUSE) */
    OS_EnableIrqMask(intr);
    return 0;
}

/* ------------------------------------------------------------------ */
/* AllocateHeapBuf  --  Original: Wl_AllocAndEnqueueBlock @ 0x037FB5DC */
/*                      (SDK: AllocateHeapBuf in BufMan.c:71)          */
/* Allocates a block (size + 0xC header) according to the heap type,   */
/* sets its header (Flag NOUSE, BufID), then inserts it into the queue */
/* via AddHeapBuf. Returns NULL if size is zero or allocation failed.  */
/* ------------------------------------------------------------------ */
extern int *g_wlMan6;     /* DAT_037FB63C : *  -> WL block                 */
extern u32  g_heapInfoOff;/* DAT_037FB640 : HeapMan.HeapInfo offset        */
extern u16  g_heapbufId2; /* DAT_037FB644 : HEAPBUF_ID                     */

/* func.ext.alloc / func.ext.free : external heap pointers (WL_HEAP_EXT).
 * The decomp expresses these calls via _call_via_rN (indirect call). */
extern void *HeapExtAlloc(u32 size);
extern void  HeapExtFree(void *buf);

void *AllocateHeapBuf(u32 list, int size)
{
    int  *pHeapInfo = (int *)(*g_wlMan6 + g_heapInfoOff);
    void *allocSize;
    void *buf = NULL;

    if (size == 0)
        return NULL;

    allocSize = (void *)(size + 0xC);              /* +sizeof(HEAPBUF_HEADER) */
    if (*pHeapInfo == 0) {                          /* WL_HEAP_OS  */
        buf = OS_AllocFromHeap(pHeapInfo[1], pHeapInfo[2], (u32)allocSize);
    } else if (*pHeapInfo == 1) {                   /* WL_HEAP_EXT : alloc via pointer */
        /* (*HeapInfo.func.ext.alloc)(allocSize) -- indirect dispatch, see decomp */
        buf = HeapExtAlloc((u32)allocSize);
    }

    if (buf == NULL)
        return NULL;

    *(u16 *)((int)buf + 10) = g_heapbufId2;         /* BufID = HEAPBUF_ID */
    *(u16 *)((int)buf + 8)  = 0;                    /* Flag = HEAPBUF_NOUSE */
    AddHeapBuf((void *)list, buf);
    return buf;
}

/* ------------------------------------------------------------------ */
/* ReleaseHeapBuf  --  Original: Wl_DequeueAndFreeBlock @ 0x037FB648   */
/*                     (SDK: ReleaseHeapBuf in BufMan.c:162)           */
/* Removes the block from its queue (DeleteHeapBuf) then frees memory */
/* per heap type (OS or external). Returns the Delete status.          */
/* ------------------------------------------------------------------ */
extern int *g_wlMan7;      /* DAT_037FB694 : *  -> WL block           */
extern u32  g_heapInfoOff2;/* DAT_037FB698 : HeapMan.HeapInfo offset  */
extern u32  g_heapbufId3;  /* DAT_037FB69C : HEAPBUF_ID               */

int ReleaseHeapBuf(u32 list, void *buf)
{
    int *pHeapInfo = (int *)(*g_wlMan7 + g_heapInfoOff2);
    int  sts;

    if (*(u16 *)((int)buf + 10) != g_heapbufId3)    /* BufID check */
        return 1;

    sts = DeleteHeapBuf((void *)list, buf);
    if (sts == 0) {
        if (*pHeapInfo == 0) {                       /* WL_HEAP_OS  */
            OS_FreeToHeap(pHeapInfo[1], pHeapInfo[2], buf);
        } else if (*pHeapInfo == 1) {                /* WL_HEAP_EXT */
            HeapExtFree(buf);                        /* (*func.ext.free)(buf) */
        }
    }
    return sts;
}

/* ------------------------------------------------------------------ */
/* MoveHeapBuf  --  Original: Wl_EnqueueRecvBlockGuarded @ 0x037FB6A0  */
/*                  (SDK: MoveHeapBuf in BufMan.c:238)                 */
/* Moves a block from one queue to another (Delete then AddHeapBuf),   */
/* with IRQs masked. Checks the BufID first. Returns the status.       */
/* ------------------------------------------------------------------ */
extern u32 g_heapbufId4;   /* DAT_037FB6E8 : HEAPBUF_ID    */
extern u32 g_wlIrqMaskBuf3;/* DAT_037FB6EC : OS_IE_WIRELESS */

int MoveHeapBuf(u32 fromList, u32 toList, int buf)
{
    int  sts;
    u32  intr;

    if (*(u16 *)(buf + 10) != g_heapbufId4)        /* BufID check */
        return 1;

    intr = OS_DisableIrqMask(g_wlIrqMaskBuf3);
    sts = DeleteHeapBuf((void *)fromList, (void *)buf);
    if (sts == 0)
        sts = (int)AddHeapBuf((void *)toList, (void *)buf);
    OS_EnableIrqMask(intr);
    return sts;
}

/* ------------------------------------------------------------------ */
/* AddHeapBuf  --  Original @ 0x037FB6F0 (Ghidra: AddHeapBuf)          */
/* Inserts an already allocated block at the tail of a queue (sets     */
/* Prev/Next/Flag and increments Count). Checks BufID and that the     */
/* block is not already linked (flag == 0). Returns 0/1/2 as Delete.   */
/* ------------------------------------------------------------------ */
extern u32 g_heapbufId5;   /* DAT_037FB74C : HEAPBUF_ID    */
extern u32 g_wlIrqMaskBuf4;/* DAT_037FB750 : OS_IE_WIRELESS */

u32 AddHeapBuf(void *list, void *buf)
{
    int *pList = (int *)list;
    int *pBuf  = (int *)buf;
    u32  intr;
    int  tail;

    if (*(u16 *)((int)pBuf + 10) != g_heapbufId5)    /* BufID check */
        return 1;
    if ((short)pBuf[2] != 0)                         /* already in a queue? */
        return 2;

    intr = OS_DisableIrqMask(g_wlIrqMaskBuf4);
    if (*(short *)(pList + 2) == 0) {                /* Count == 0 */
        *pBuf  = -1;                                 /* Prev = PREV_NONE */
        *pList = (int)pBuf;                          /* Head = buf       */
    } else {
        tail   = pList[1];                           /* Tail            */
        *pBuf  = tail;                               /* Prev = Tail     */
        *(int **)(tail + 4) = pBuf;                  /* Tail->Next = buf */
    }
    pBuf[1] = -1;                                    /* Next = NEXT_NONE */
    *(u16 *)(pBuf + 2) = *(u16 *)((int)pList + 10);  /* queue flag = list.Flag */
    pList[1] = (int)pBuf;                            /* Tail = buf      */
    *(short *)(pList + 2) += 1;                      /* Count++         */
    OS_EnableIrqMask(intr);
    return 0;
}

/* ------------------------------------------------------------------ */
/* RequestCmdTask  --  Original: Wl_ProcessRequestCommand @ 0x037FB758 */
/*                     (SDK: RequestCmdTask in WlCmdIf.c:263)          */
/* Processing task for commands received from the ARM9 (WM). Fetches   */
/* the command at the head of RequestCmd, validates code/group/lengths,*/
/* executes the command (dispatch table), and reports the result via   */
/* SendMessageToWmDirect. Re-enqueues the task if other commands       */
/* remain.                                                             */
/*                                                                     */
/* NB: the SDK's per-group decoding (MLME/MA/PARAM/DEV) is expressed   */
/* here as raw numeric comparisons on the command code                 */
/* and tables (local_1c = selected LPWLLIB_CMD_TBL). The DAT_*         */
/* correspond to the group/sub-code constants and to the tables.       */
/* ------------------------------------------------------------------ */
extern int *g_wlMan8;       /* DAT_037FB920 : *  -> WL block                      */
extern u32  g_cmdIfOff;     /* DAT_037FB924 : CmdIf offset                        */
extern u32  g_requestCmdOff2;/* DAT_037FB928 : HeapMan.RequestCmd offset          */
extern u32  g_diagResultOff;/* DAT_037FB92C : Config.DiagResult offset           */
extern u32  g_gcodeMask;    /* DAT_037FB930 : WL_CMDGCODE_MASK                    */
extern int  g_gcodeMlme;    /* DAT_037FB934 : group code (MLME boundary)         */
extern int  g_gcodePparam;  /* DAT_037FB938 : group code (PARAM boundary)        */
extern u32  g_gcodeDev;     /* DAT_037FB93C : DEV group code                      */
extern u32  g_staOff;       /* DAT_037FB944 : Work.STA offset (WL state)         */
extern u32  g_cmdTblMlme;   /* DAT_037FB940 : &WlibCmdTbl_MLME                    */
extern u32  g_cmdTblMa;     /* DAT_037FB948 : &WlibCmdTbl_MA                      */
extern u32  g_cmdTblParamSet;  /* DAT_037FB94C : &WlibCmdTbl_PARAMSET            */
extern u32  g_cmdTblParamSet2; /* DAT_037FB950 : &WlibCmdTbl_PARAMSET2           */
extern u32  g_cmdTblParamGet;  /* DAT_037FB954 : &WlibCmdTbl_PARAMGET            */
extern u32  g_cmdTblDev;       /* DAT_037FB958 : &WlibCmdTbl_DEV                 */
extern u32  g_toWmCountOff; /* DAT_037FB95C : HeapMan.ToWM.Count offset          */

void RequestCmdTask(void)
{
    int  *pwlMan  = g_wlMan8;
    int  *pCmdIf  = (int *)(*g_wlMan8 + g_cmdIfOff);
    u16   err = 0;
    u16   currBusy = 0;
    int   wlBlock;
    int   pReq;       /* WlCmdReq* (iVar3)         */
    int   pCfm;       /* WlCmdCfm* (iVar7)         */
    u32   vCode;      /* command sub-code (uVar9)  */
    u32   vCodeMax;   /* bound / reused (uVar6)    */
    int   cmdTbl;     /* LPWLLIB_CMD_TBL (local_1c)*/
    u16   res;        /* returned resultCode       */

    /* CmdIf->Busy (@+4) != 0 -> already busy */
    if ((short)pCmdIf[1] != 0)
        return;

    /* pCmd = head of the RequestCmd queue */
    *pCmdIf = *(int *)(*g_wlMan8 + g_requestCmdOff2);
    pReq = *pCmdIf;
    if (pReq == -1)             /* HEAPBUF_HEAD_NONE */
        return;

    /* pCfm = WL_CalcConfirmPointer(pReq) : pReq + header.length(@+0xE) * 2 */
    pCfm = pReq + (u32)*(u16 *)(pReq + 0xE) * 2;
    wlBlock = *pwlMan;

    /* Config.DiagResult (@DAT_037FB92C) != 0 -> refused (WL_CMDRES_REFUSE = 6) */
    if (*(short *)(wlBlock + g_diagResultOff) != 0) {
        *(u16 *)(pCfm + 0x12) = 1;                  /* Cfm length = 1 */
        *(u16 *)(pCfm + 0x14) = 6;                  /* resultCode = REFUSE */
    } else {
        vCode = (u32)*(u16 *)(pReq + 0xC);          /* pReq->header.code */

        if (vCode != *(u16 *)(pCfm + 0x10)) {       /* code != pCfm->header.code */
            *(u16 *)(pCfm + 0x14) = 0xD;            /* WL_CMDRES_CONFIRM_CODE_ERR */
        } else {
            vCodeMax = vCode & g_gcodeMask;         /* command group */
            currBusy = 0;

            if (g_gcodeMlme < (int)vCodeMax) {
                if ((int)g_gcodePparam < (int)vCodeMax) {
                    if (vCodeMax != g_gcodeDev)
                        goto not_support;           /* WL_CMDRES_NOT_SUPPORT */
                    /* --- DEV group --- */
                    currBusy = 0x40;
                    cmdTbl   = (int)g_cmdTblDev;
                    vCode   &= 0xFF;
                    vCodeMax = 10;                  /* vCodeMax (DEV) */
                } else if (vCodeMax == (u32)g_gcodePparam) {
                    /* --- PARAM group --- */
                    vCode &= 0xFF;
                    if (vCode < 0x40) {             /* PARAMSET */
                        err      = (u16)(*(u16 *)(wlBlock + g_staOff) < 0x10);
                        cmdTbl   = (int)g_cmdTblParamSet;
                        vCodeMax = 0x16;
                        currBusy = 4;
                    } else if (vCode < 0x80) {      /* PARAMSET2 */
                        err      = (u16)(*(short *)(wlBlock + g_staOff) != 0x40);
                        cmdTbl   = (int)g_cmdTblParamSet2;
                        vCode    = (vCode - 0x40) & 0xFFFF;
                        vCodeMax = 6;
                        currBusy = 8;
                    } else if (vCode < 0xC0) {      /* PARAMGET */
                        err      = (u16)(*(u16 *)(wlBlock + g_staOff) < 0x10);
                        cmdTbl   = (int)g_cmdTblParamGet;
                        vCode    = (vCode - 0x80) & 0xFFFF;
                        vCodeMax = 0x16;
                        currBusy = 0x10;
                    } else {                        /* PARAMGET2 not supported (small build) */
                        vCode    = 1;
                        vCodeMax = 0;
                    }
                } else {
                    goto not_support;
                }
            } else if ((int)vCodeMax < g_gcodeMlme) {
                if (vCodeMax != 0)
                    goto not_support;
                /* --- MLME group --- */
                currBusy = 1;
                cmdTbl   = (int)g_cmdTblMlme;
                vCode   &= 0xFF;
                vCodeMax = 0xB;
                if ((*(u16 *)(pCmdIf + 1) & 1) == 0) {       /* !(Busy & CMDBUSY_MLME) */
                    if (*(u16 *)(wlBlock + g_staOff) < 0x20)  /* STA < STA_CLASS1 */
                        err = 1;                              /* WL_CMDRES_STATE_WRONG */
                } else {
                    err = 2;                                  /* WL_CMDRES_REQUEST_BUSY */
                }
            } else {
                /* --- MA group --- */
                cmdTbl   = (int)g_cmdTblMa;
                vCode   &= 0xFF;
                vCodeMax = 5;
                currBusy = 2;
                if (*(short *)(wlBlock + g_staOff) != 0x40)   /* STA != STA_CLASS3 */
                    err = 1;                                  /* WL_CMDRES_STATE_WRONG */
            }

            /* Code / length checks */
            if (vCodeMax < vCode) {
                err = 3;                            /* WL_CMDRES_NOT_SUPPORT */
            } else if (*(u16 *)(pReq + 0xE) < *(u16 *)(cmdTbl + vCode * 8) ||
                       *(u16 *)(pCfm + 0x12) < *(u16 *)(cmdTbl + vCode * 8 + 2)) {
                err = 4;                            /* WL_CMDRES_LENGTH_ERR */
            }

            if (err == 0) {
                /* Execution: Busy |= currBusy, dispatch, fetch resultCode */
                *(u16 *)(pCmdIf + 1) |= currBusy;
                res = CmdFunc_Dispatch((void *)pReq, (void *)pCfm);
                *(u16 *)(pCfm + 0x14) = res;
                if (*(short *)(pCfm + 0x14) == 0x80)  /* WL_CMDRES_OPERATING_MLME */
                    return;
                if (*(short *)(pCfm + 0x14) == 0x81) {/* WL_CMDRES_OPERATING_MA   */
                    *(u16 *)(pCmdIf + 1) &= ~currBusy;
                    goto setup_next_command;
                }
            } else {
                *(u16 *)(pCfm + 0x12) = 1;          /* Cfm length = 1 */
                *(u16 *)(pCfm + 0x14) = err;        /* resultCode = err */
            }
        }
    }

end_of_command:
    *(u16 *)(pCmdIf + 1) &= ~currBusy;              /* Busy &= ~currBusy */
    SendMessageToWmDirect(*g_wlMan8 + g_requestCmdOff2, (void *)*pCmdIf);

setup_next_command:
    /* HeapMan.RequestCmd.Count (@DAT_037FB95C) != 0 -> commands remain */
    if (*(short *)(*g_wlMan8 + g_toWmCountOff) != 0)
        AddTask(2 /*TASK_NORMAL_PRIORITY*/, 0xB /*REQUEST_CMD_TASK_ID*/);
    return;

not_support:
    /* unknown group: vCode=1 > vCodeMax=0 -> WL_CMDRES_NOT_SUPPORT */
    vCode    = 1;
    vCodeMax = 0;
    if (vCodeMax < vCode)
        err = 3;
    *(u16 *)(pCfm + 0x12) = 1;
    *(u16 *)(pCfm + 0x14) = err;
    goto end_of_command;
}

/* ------------------------------------------------------------------ */
/* SendMessageToWmDirect  --  Original: Wl_SendRecvBlockMessage        */
/*                            @ 0x037FB960                             */
/*                            (SDK: SendMessageToWmDirect, WlCmdIf:564)*/
/* Reports a command result to the ARM9 (WM). If the send queue        */
/* (ToWM) is free, posts the message directly; if the send fails,      */
/* puts the block back into the guarded receive queue.                 */
/* Otherwise (queue busy) moves the block into ToWM and enqueues the   */
/* SEND_MSG task.                                                      */
/*                                                                     */
/* This is the driver logic (spec 09 section 9.13.3): if the pending  */
/* to-WM list is non-empty, append and post the send-message task      */
/* (19); otherwise try a non-blocking send and keep the buffer in the  */
/* to-WM list on failure.                                              */
/* ------------------------------------------------------------------ */
extern int *g_wlMan9;       /* DAT_037FB9B8 : *  -> WL block                   */
extern u32  g_sendBusyOff;  /* DAT_037FB9BC : offset of tested "busy/Count" field */
extern u32  g_sendQueueOff; /* DAT_037FB9C4 : pSendMsgQueue offset             */
extern u32  g_toWmOff;      /* DAT_037FB9C0 : HeapMan.ToWM offset              */

void SendMessageToWmDirect(u32 tag, void *buf)
{
    int wlBlock = *g_wlMan9;

    if (*(short *)(wlBlock + g_sendBusyOff) == 0) {
        if (OS_SendMessage(*(OSMessageQueue **)(wlBlock + g_sendQueueOff),
                           (OSMessage)buf, 0 /*NOBLOCK*/) == 0) {
            /* send failed: put the block back into the (guarded) queue */
            MoveHeapBuf(tag, *g_wlMan9 + g_toWmOff, (int)buf);
        } else {
            /* send OK: remove the block from its queue */
            DeleteHeapBuf((void *)tag, buf);
        }
    } else {
        MoveHeapBuf(tag, wlBlock + g_toWmOff, (int)buf);
        AddTask(2 /*TASK_NORMAL_PRIORITY*/, 0x13 /*SEND_MSG_TASK_ID*/);
    }
}
