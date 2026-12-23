/*
 * os_thread.c  --  Cooperative threads + message queues (clean room).
 *
 * The ARM7 firmware creates two threads besides the main thread (NVRAM/SPI
 * service and WiFi task), scheduled by priority (0 = highest priority),
 * strictly cooperative: control is only handed over on OS_SleepThread /
 * OS_WakeupThread* / blocking on a message queue.
 *
 * Original implementation: linked list of threads, election of the
 * highest-priority READY thread, switching through OSi_SwapContext (os_asm.s).
 * Wake-ups from an IRQ handler mark the thread READY; the actual switch
 * happens at the next cooperation point of the current thread (model
 * sufficient for the current reconstruction -- TODO: check whether the
 * original firmware switches right on IRQ exit).
 */

#include "fw_os.h"

extern void OSi_SwapContext(OSContext *oldCtx, OSContext *newCtx);
extern void OSi_ThreadStarter(void);
extern volatile u16 OSi_IrqDepth;   /* os_irq.c : != 0 inside an IRQ handler */

static OSThread  sMainThread;       /* context of the initial execution flow */
static OSThread *sCurrentThread;
static OSThread *sThreadList;       /* all threads, chained through link   */
static u32       sNextThreadId;

void OS_InitThread(void)
{
    if (sCurrentThread != NULL)
        return;

    sMainThread.state    = OS_THREAD_STATE_READY;
    sMainThread.priority = 16;
    sMainThread.queue    = NULL;
    sMainThread.link     = NULL;
    sMainThread.id       = sNextThreadId++;
    sCurrentThread       = &sMainThread;
    sThreadList          = &sMainThread;
}

void OS_CreateThread(OSThread *thread, void (*func)(void *), void *arg,
                     void *stack, u32 stackSize, u32 priority)
{
    OSIntrMode state = OS_DisableInterrupts();

    /* `stack` = block base; the stack grows down from the top (8-aligned). */
    thread->context.sp  = ((u32)stack + stackSize) & ~7u;
    thread->context.lr  = (u32)OSi_ThreadStarter;
    thread->context.r4  = (u32)func;
    thread->context.r5  = (u32)arg;
    thread->state       = OS_THREAD_STATE_READY;
    thread->priority    = priority;
    thread->queue       = NULL;
    thread->id          = sNextThreadId++;

    thread->link  = sThreadList;
    sThreadList   = thread;

    OS_RestoreInterrupts(state);
}

/* Election: highest-priority READY thread (lowest value). */
static OSThread *OSi_SelectThread(void)
{
    OSThread *best = NULL;
    OSThread *t;

    for (t = sThreadList; t != NULL; t = t->link) {
        if (t->state != OS_THREAD_STATE_READY)
            continue;
        if (best == NULL || t->priority < best->priority)
            best = t;
    }
    return best;
}

static void OSi_Reschedule(void)
{
    OSThread *next;
    OSThread *prev = sCurrentThread;

    /* From an IRQ handler: the woken thread is READY, the switch will
     * happen at the next cooperation point of the interrupted thread. */
    if (OSi_IrqDepth != 0)
        return;

    next = OSi_SelectThread();

    if (next == NULL) {
        /* No ready thread: wait for an IRQ that will wake one up. */
        do {
            OS_EnableInterrupts();
            SVC_Halt();
            OS_DisableInterrupts();
            next = OSi_SelectThread();
        } while (next == NULL);
    }

    if (next != prev) {
        sCurrentThread = next;
        OSi_SwapContext(&prev->context, &next->context);
    }
}

void OS_SleepThread(OSThreadQueue *queue)
{
    OSIntrMode state = OS_DisableInterrupts();

    sCurrentThread->state = OS_THREAD_STATE_WAITING;
    sCurrentThread->queue = queue;
    OSi_Reschedule();
    OS_RestoreInterrupts(state);
}

void OS_WakeupThreadDirect(OSThread *thread)
{
    OSIntrMode state = OS_DisableInterrupts();

    thread->state = OS_THREAD_STATE_READY;
    thread->queue = NULL;
    OSi_Reschedule();
    OS_RestoreInterrupts(state);
}

/* Wakes up all threads sleeping on `queue`. */
void OS_WakeupThread(OSThreadQueue *queue)
{
    OSIntrMode state = OS_DisableInterrupts();
    OSThread  *t;
    BOOL woke = FALSE;

    for (t = sThreadList; t != NULL; t = t->link) {
        if (t->state == OS_THREAD_STATE_WAITING && t->queue == queue) {
            t->state = OS_THREAD_STATE_READY;
            t->queue = NULL;
            woke = TRUE;
        }
    }
    if (woke)
        OSi_Reschedule();
    OS_RestoreInterrupts(state);
}

void OS_ExitThread(void)
{
    OS_DisableInterrupts();
    sCurrentThread->state = OS_THREAD_STATE_ENDED;
    OSi_Reschedule();
    /* never reached */
    for (;;)
        SVC_Halt();
}

void OS_Terminate(void)
{
    OS_DisableInterrupts();
    for (;;)
        SVC_Halt();
}

/* ==================== Message queues ===================================== */

void OS_InitMessageQueue(OSMessageQueue *queue, OSMessage *array, s32 capacity)
{
    queue->sendQueue.head = queue->sendQueue.tail = NULL;
    queue->recvQueue.head = queue->recvQueue.tail = NULL;
    queue->array    = array;
    queue->capacity = capacity;
    queue->first    = 0;
    queue->count    = 0;
}

BOOL OS_SendMessage(OSMessageQueue *queue, OSMessage msg, s32 flags)
{
    OSIntrMode state = OS_DisableInterrupts();

    while (queue->count >= queue->capacity) {
        if (flags == OS_MESSAGE_NOBLOCK) {
            OS_RestoreInterrupts(state);
            return FALSE;
        }
        OS_SleepThread(&queue->sendQueue);
    }

    queue->array[(queue->first + queue->count) % queue->capacity] = msg;
    queue->count++;
    OS_WakeupThread(&queue->recvQueue);
    OS_RestoreInterrupts(state);
    return TRUE;
}

BOOL OS_ReceiveMessage(OSMessageQueue *queue, OSMessage *msg, s32 flags)
{
    OSIntrMode state = OS_DisableInterrupts();

    while (queue->count == 0) {
        if (flags == OS_MESSAGE_NOBLOCK) {
            OS_RestoreInterrupts(state);
            return FALSE;
        }
        OS_SleepThread(&queue->recvQueue);
    }

    if (msg != NULL)
        *msg = queue->array[queue->first];
    queue->first = (queue->first + 1) % queue->capacity;
    queue->count--;
    OS_WakeupThread(&queue->sendQueue);
    OS_RestoreInterrupts(state);
    return TRUE;
}
