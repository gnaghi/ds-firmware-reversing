/*
 * fw_os.h  --  ARM7 system runtime of the reimplementation (standalone).
 *
 * Clean-room reimplementation of the runtime API surface used by the
 * firmware (canonical NitroSDK names kept for identification, original
 * code -- see CLAUDE.md, clean room principle). Implementations in
 * src/arm7/rt/.
 *
 * NB: the internal structure layouts (OSThread, OSMessageQueue...) are
 * SPECIFIC to this reimplementation (never shared with the ARM9). Only
 * OSLockWord may live in shared memory: its layout (lock word + ownerID)
 * reproduces the protocol observed in the original binary.
 */
#ifndef FW_OS_H
#define FW_OS_H

#include "fw_types.h"
#include "fw_svc.h"

/* ==================== Interrupts (CPSR + IME/IE/IF) ====================== */

typedef u32 OSIntrMode;     /* saved CPSR state (I bit) */
typedef u32 OSIrqMask;      /* REG_IE bit mask */

/* ARM7 interrupt control registers (GBATEK). */
#define FW_REG_IME     (*(vu16 *)0x04000208)
#define FW_REG_IE      (*(vu32 *)0x04000210)
#define FW_REG_IF      (*(vu32 *)0x04000214)

/* ARM7 IRQ bits (GBATEK "Interrupt Control"). */
#define OS_IE_VBLANK      (1u << 0)
#define OS_IE_HBLANK      (1u << 1)
#define OS_IE_VCOUNT      (1u << 2)
#define OS_IE_TIMER0      (1u << 3)
#define OS_IE_TIMER1      (1u << 4)
#define OS_IE_TIMER2      (1u << 5)
#define OS_IE_TIMER3      (1u << 6)
#define OS_IE_RTC         (1u << 7)
#define OS_IE_DMA0        (1u << 8)
#define OS_IE_DMA1        (1u << 9)
#define OS_IE_DMA2        (1u << 10)
#define OS_IE_DMA3        (1u << 11)
#define OS_IE_KEY         (1u << 12)
#define OS_IE_CARTRIDGE   (1u << 13)
#define OS_IE_IPC_SYNC    (1u << 16)
#define OS_IE_FIFO_SEND   (1u << 17)
#define OS_IE_FIFO_RECV   (1u << 18)
#define OS_IE_CARD_DATA   (1u << 19)
#define OS_IE_CARD_IREQ   (1u << 20)
#define OS_IE_UNFOLD      (1u << 22)
#define OS_IE_SPI         (1u << 23)
#define OS_IE_WIRELESS    (1u << 24)

#define OS_IRQ_TABLE_MAX  25    /* IRQ 0..24 dispatched by arm7_irq_handler */

typedef void (*OSIrqFunction)(void);

/* CPSR I bit (asm, rt/os_asm.s): returns the previous state. */
OSIntrMode OS_DisableInterrupts(void);
OSIntrMode OS_EnableInterrupts(void);
OSIntrMode OS_RestoreInterrupts(OSIntrMode state);

/* Masks REG_IE with IME cleared (rt/os_irq.c): returns the old IE. */
OSIrqMask OS_SetIrqMask(OSIrqMask mask);
OSIrqMask OS_EnableIrqMask(OSIrqMask mask);
OSIrqMask OS_DisableIrqMask(OSIrqMask mask);

/* Handler table of the arm7_irq_handler dispatcher (rt/os_irq.c). */
void OS_SetIrqFunction(OSIrqMask intrBit, OSIrqFunction function);

/* Check flag set by the handlers, consumed by OS_WaitIrq. */
void OS_SetIrqCheckFlag(OSIrqMask mask);

/* Waits until one of the bits of `mask` is signalled (SVC_Halt between tests). */
void OS_WaitIrq(BOOL clear, OSIrqMask mask);

/* Dispatcher installed at 0x0380FFFC by the start-up code (boot_Start). */
void arm7_irq_handler(void);

/* ==================== Shared locks (LockByWord) ========================= */

/* Lock word (potentially shared ARM7/ARM9): protocol of the original
 * binary -- atomic swap of lockId into `lock`, ownerId at +4. */
typedef struct OSLockWord {
    u32 lock;           /* 0 = free, otherwise lockId of the waiting owner    */
    u16 ownerId;        /* lockId of the actual owner                         */
    u16 extension;
} OSLockWord;

int  OS_LockByWord(u16 lockId, OSLockWord *lockp, void (*ctrlFn)(void));
int  OS_TryLockByWord(u16 lockId, OSLockWord *lockp, void (*ctrlFn)(void));
int  OS_UnlockByWord(u16 lockId, OSLockWord *lockp, void (*ctrlFn)(void));

/* 32-bit atomic swap (SWP instruction, rt/os_asm.s). */
u32  OSi_AtomicSwap32(u32 value, volatile u32 *ptr);

/* Lock IDs (kameware/docs/spec/05_pxi_shared_memory.md section 11.2): ARM9 uses
 * 0x40..0x7F, ARM7 uses 0x80..0xBF. Fixed IDs are part of the ARM9 contract. */
#define OS_LOCK_ID_ARM7_FIRST      0x80
#define OS_LOCK_ID_STATUS_WORD     0xAE    /* boot status word 0x027FF888    */
#define OS_LOCK_ID_CARD            0xAC    /* card bus lock word 0x027FFFE0  */
#define OS_LOCK_ID_INIT_ARM9_FIRST 0x7E    /* init lock: ARM9 first holder   */
#define OS_LOCK_ID_INIT_ARM9_KEPT  0x7F    /* init lock: ARM9 final holder   */
#define OS_LOCK_ID_INIT_ARM7_DONE  0xBF    /* init lock: ARM7 "done" marker  */

/* Shared lock words in the main-memory system area. */
#define OS_LOCK_WORD_CARD   ((OSLockWord *)0x027FFFE0)
#define OS_LOCK_WORD_INIT   ((OSLockWord *)0x027FFFF0)

/* ARM7 half of the init-lock handshake + lock-ID bitmap set-up.
 * Original: OS_InitLock @ 0x037FDDC0 (named boot_InitMsgQueueOnce before). */
void OS_InitLock(void);

/* Allocates an ARM7 lock ID (0x80..0xAF) from the shared bitmap at
 * 0x027FFFB8. Returns -1 when exhausted. Original: OS_GetLockID @ 0x037FDBA8 */
int  OS_GetLockID(void);

/* Card bus lock with the ARM7 fixed ID; no register side effect on the
 * ARM7. Originals: OS_LockCard @ 0x037FDC58, OS_UnlockCard @ 0x037FDC6C
 * (named boot_IpcRegisterHandlerEnter/Exit before). */
int  OS_LockCard(u16 lockId);
int  OS_UnlockCard(u16 lockId);

/* Waits `cycles` CPU cycles (BIOS wait-by-loop, 4 cycles per iteration).
 * Original: OS_SpinWait @ 0x037FF1C8 (named boot_WaitByLoopScaled before). */
void OS_SpinWait(u32 cycles);

/* OS initialisation (kameware/docs/spec/03_arm7_boot.md section 3.4.1).
 * Original: OS_Init @ 0x037FE484 (named arm7_init_subsystems before). */
void OS_Init(void);

/* Resets the IRQ check flags (the handler table is statically initialised
 * with the dummy handler). Original: OS_InitIrqTable @ 0x037FDB8C. */
void OS_InitIrqTable(void);

/* ==================== Threads (cooperative) ============================= */

/* Switch context: non-volatile registers + sp + lr (layout specific
 * to this implementation, saved/restored in rt/os_asm.s). */
typedef struct OSContext {
    u32 r4, r5, r6, r7, r8, r9, r10, r11;
    u32 sp, lr;
} OSContext;

typedef struct OSThread OSThread;

typedef struct OSThreadQueue {
    OSThread *head;
    OSThread *tail;
} OSThreadQueue;

typedef enum {
    OS_THREAD_STATE_WAITING = 0,
    OS_THREAD_STATE_READY   = 1,
    OS_THREAD_STATE_ENDED   = 2
} OSThreadState;

struct OSThread {
    OSContext      context;
    OSThreadState  state;
    u32            priority;      /* 0 = highest priority */
    OSThread      *link;          /* wait queue / thread list link */
    OSThreadQueue *queue;         /* queue the thread sleeps on     */
    u32            id;
};

void OS_InitThread(void);
void OS_CreateThread(OSThread *thread, void (*func)(void *), void *arg,
                     void *stack, u32 stackSize, u32 priority);
void OS_SleepThread(OSThreadQueue *queue);
void OS_WakeupThread(OSThreadQueue *queue);
void OS_WakeupThreadDirect(OSThread *thread);
void OS_ExitThread(void);

/* Permanent halt (masks everything and loops on SVC_Halt). */
void OS_Terminate(void);

/* ==================== Message queues ===================================== */

typedef void *OSMessage;

typedef struct OSMessageQueue {
    OSThreadQueue sendQueue;    /* threads blocked on send       */
    OSThreadQueue recvQueue;    /* threads blocked on receive    */
    OSMessage    *array;        /* circular buffer               */
    s32           capacity;
    s32           first;
    s32           count;
} OSMessageQueue;

#define OS_MESSAGE_NOBLOCK  0
#define OS_MESSAGE_BLOCK    1

void OS_InitMessageQueue(OSMessageQueue *queue, OSMessage *array, s32 capacity);
BOOL OS_SendMessage(OSMessageQueue *queue, OSMessage msg, s32 flags);
BOOL OS_ReceiveMessage(OSMessageQueue *queue, OSMessage *msg, s32 flags);

/* ==================== Arena / heap ======================================= */

typedef int OSArenaId;
#define OS_ARENA_MAX  9     /* ids 0..8 of the SDK 2.x arena enumeration      */
#define OS_ARENA_WRAM_SUBPRIV  8   /* ARM7 private WRAM arena used by the firmware */

void  OS_InitArena(void);
void *OS_GetArenaLo(OSArenaId id);
void *OS_GetArenaHi(OSArenaId id);
void  OS_SetArenaLo(OSArenaId id, void *lo);
void  OS_SetArenaHi(OSArenaId id, void *hi);

int   OS_CreateHeap(OSArenaId id, void *start, void *end);
void *OS_AllocFromHeap(OSArenaId id, int heap, u32 size);
void  OS_FreeToHeap(OSArenaId id, int heap, void *ptr);

/* ==================== Tick / alarms ====================================== */

typedef u64 OSTick;

void   OS_InitTick(void);
OSTick OS_GetTick(void);
void   OS_InitAlarm(void);

/* X/Y buttons + hinge sampling every 4 ms, published at 0x027FFFA8
 * (kameware/docs/spec/03_arm7_boot.md section 3.9). Original: PAD_InitXYButton
 * @ 0x038020DC (named OSi_StartTickPeriodicAlarm before). */
void   PAD_InitXYButton(void);

/* ==================== Memory helpers (MI) ================================ */

void MIi_CpuClear16(u16 value, void *dest, u32 size);
void MIi_CpuClear32(u32 value, void *dest, u32 size);
void MIi_StopDmaChannel(u32 dmaNo);

/* ==================== PXI (FIFO IPC ARM7<->ARM9) ========================= */

typedef void (*PXIFifoCallback)(u32 tag, u32 data, BOOL err);

/* PXI_SendWordByFifo results (kameware/docs/spec/05_pxi_shared_memory.md 2.4).
 * Callers that must deliver a word loop while the result is < 0. */
#define PXI_FIFO_SUCCESS        0
#define PXI_FIFO_FAIL_SEND_ERR  (-1)    /* FIFO error flag was set (acknowledged) */
#define PXI_FIFO_FAIL_SEND_FULL (-2)    /* send FIFO full                         */

/* "Callback ready" mask published for the ARM9, one bit per tag. */
#define PXI_ARM7_CALLBACK_READY_MASK  (*(vu32 *)0x027FFF8C)

void PXI_Init(void);
void PXI_SetFifoRecvCallback(u32 tag, void *callback);
int  PXI_SendWordByFifo(u32 tag, u32 data, BOOL err);

/* ==================== Cartridge (GBA slot) =============================== */

/* Common cartridge init (pull-out detection support only).
 * Originals: CTRDG_Init @ 0x038048B0, CTRDGi_InitCommon @ 0x03804888
 * (named boot_InitBufferOnce / boot_AllocSlotAndInitBuffer before). */
void CTRDG_Init(void);

#endif /* FW_OS_H */
