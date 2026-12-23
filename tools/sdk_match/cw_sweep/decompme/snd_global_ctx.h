typedef unsigned char u8;
typedef unsigned short int u16;
typedef unsigned long u32;
typedef unsigned long long int u64;
typedef signed char s8;
typedef signed short int s16;
typedef signed long s32;
typedef signed long long int s64;
typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile u64 vu64;
typedef volatile s8 vs8;
typedef volatile s16 vs16;
typedef volatile s32 vs32;
typedef volatile s64 vs64;
typedef float f32;
typedef volatile f32 vf32;
typedef u8 REGType8;
typedef u16 REGType16;
typedef u32 REGType32;
typedef u64 REGType64;
typedef vu8 REGType8v;
typedef vu16 REGType16v;
typedef vu32 REGType32v;
typedef vu64 REGType64v;
typedef int BOOL;
typedef enum SNDChannelOut
{
    SND_CHANNEL_OUT_MIXER,
    SND_CHANNEL_OUT_BYPASS
}
SNDChannelOut;
typedef enum SNDOutput
{
    SND_OUTPUT_MIXER,
    SND_OUTPUT_CHANNEL1,
    SND_OUTPUT_CHANNEL3,
    SND_OUTPUT_CHANNEL1_3
}
SNDOutput;
void SND_Enable(void);
void SND_Disable(void);
void SND_Shutdown(void);
void SND_BeginSleep(void);
void SND_EndSleep(void);
void SND_SetMasterVolume(int volume);
void SND_SetOutputSelector(SNDOutput left,
                              SNDOutput right, SNDChannelOut channel1, SNDChannelOut channel3);
typedef s32 (*MIi_InitReadStreamCallback) (const u8 *devicep, void *ramp, const void *paramp);
typedef s32 (*MIi_TerminateReadStreamCallback) (const u8 *devicep);
typedef u8 (*MIi_ReadByteStreamCallback) (const u8 *devicep);
typedef u16 (*MIi_ReadShortStreamCallback) (const u8 *devicep);
typedef u32 (*MIi_ReadWordStreamCallback) (const u8 *devicep);
typedef struct
{
    MIi_InitReadStreamCallback initStream;
    MIi_TerminateReadStreamCallback terminateStream;
    MIi_ReadByteStreamCallback readByteStream;
    MIi_ReadShortStreamCallback readShortStream;
    MIi_ReadWordStreamCallback readWordStream;
}
MIReadStreamCallbacks;
MIReadStreamCallbacks *MI_GetReadStreamFromMemoryCallbacks(void);
#pragma warn_padding off
typedef unsigned int size_t;
typedef int ptrdiff_t;
typedef char* va_list;
#pragma warn_padding reset
int OS_SPrintf(char *dst, const char *fmt, ...);
int OS_VSPrintf(char *dst, const char *fmt, va_list vlist);
int OS_SNPrintf(char *dst, size_t len, const char *fmt, ...);
int OS_VSNPrintf(char *dst, size_t len, const char *fmt, va_list vlist);
typedef union
{
    u16 s;
    char c[2];
}
OSPrintWChar;
typedef volatile struct
{
    u32 in;
    u32 out;
    OSPrintWChar buffer[(1024/sizeof(OSPrintWChar))];
}
OSPrintServerBuffer;
void OSi_ReferSymbol(void *symbol);
typedef enum
{
    MI_COMPRESSION_LZ = 0x10,
    MI_COMPRESSION_HUFFMAN = 0x20,
    MI_COMPRESSION_RL = 0x30,
    MI_COMPRESSION_DIFF = 0x80,
    MI_COMPRESSION_TYPE_MASK = 0xf0,
    MI_COMPRESSION_TYPE_EX_MASK = 0xff
}
MICompressionType;
typedef struct
{
    u32 compParam:4;
    u32 compType:4;
    u32 destSize:24;
}
MICompressionHeader;
typedef struct
{
    u16 srcNum;
    u16 srcBitNum:8;
    u16 destBitNum:8;
    u32 destOffset:31;
    u32 destOffset0_on:1;
}
MIUnpackBitsParam;
void MI_UnpackBits(const void *srcp, void *destp, MIUnpackBitsParam *paramp);
void MI_UncompressLZ8(const void *srcp, void *destp);
void MI_UncompressLZ16(const void *srcp, void *destp);
void MI_UncompressHuffman(const void *srcp, void *destp);
void MI_UncompressRL8(const void *srcp, void *destp);
void MI_UncompressRL16(const void *srcp, void *destp);
void MI_UnfilterDiff8(const void *srcp, void *destp);
void MI_UnfilterDiff16(const void *srcp, void *destp);
static inline u32 MI_GetUncompressedSize(const void *srcp)
{
    return (*(u32 *)srcp >> 8);
}
static inline MICompressionType MI_GetCompressionType(const void *srcp)
{
    return (MICompressionType)(*(u32 *)srcp & MI_COMPRESSION_TYPE_MASK);
}
void MIi_UncompressBackward(void *bottom);
void SVC_WaitByLoop(s32 count);
void SVC_CpuSet(const void *srcp, void *destp, u32 dmaCntData);
void SVC_CpuSetFast(const void *srcp, void *destp, u32 dmaCntData);
void SVC_UnpackBits(const void *srcp, void *destp, const MIUnpackBitsParam *paramp);
void SVC_UncompressLZ8(const void *srcp, void *destp);
void SVC_UncompressRL8(const void *srcp, void *destp);
s32 SVC_UncompressLZ16FromDevice(const void *srcp, void *destp, const void *paramp,
                                     const MIReadStreamCallbacks *callbacks);
s32 SVC_UncompressRL16FromDevice(const void *srcp, void *destp, const void *paramp,
                                     const MIReadStreamCallbacks *callbacks);
s32 SVC_UncompressHuffmanFromDevice(const void *srcp, void *destp, u8 *tableBufp,
                                        const MIReadStreamCallbacks *callbacks);
u16 SVC_GetCRC16(u32 start, const void *datap, u32 size);
BOOL SVC_IsMmemExpanded(void);
s32 SVC_Div(s32 number, s32 denom);
s32 SVC_DivRem(s32 number, s32 denom);
u16 SVC_Sqrt(u32 src);
void SVC_Halt(void);
void SVC_Sleep(void);
void SVC_SetSoundBias(s32 stepLoops);
void SVC_ResetSoundBias(s32 stepLoops);
s16 SVC_GetSinTable(int index);
u16 SVC_GetPitchTable(int index);
u8 SVC_GetVolumeTable(int index);
typedef enum
{
    OS_PROCMODE_USER = 0x10,
    OS_PROCMODE_FIQ = 0x11,
    OS_PROCMODE_IRQ = 0x12,
    OS_PROCMODE_SVC = 0x13,
    OS_PROCMODE_ABORT = 0x17,
    OS_PROCMODE_UNDEF = 0x1b,
    OS_PROCMODE_SYS = 0x1f
}
OSProcMode;
typedef enum
{
    OS_INTRMODE_IRQ_DISABLE = 0x80,
    OS_INTRMODE_IRQ_ENABLE = 0
}
OSIntrMode_Irq;
typedef enum
{
    OS_INTRMODE_FIQ_DISABLE = 0x40,
    OS_INTRMODE_FIQ_ENABLE = 0
}
OSIntrMode_Fiq;
typedef u32 OSIntrMode;
extern OSIntrMode OS_EnableInterrupts(void);
extern OSIntrMode OS_DisableInterrupts(void);
extern OSIntrMode OS_RestoreInterrupts(OSIntrMode state);
extern OSIntrMode OS_EnableInterrupts_IrqAndFiq(void);
extern OSIntrMode OS_DisableInterrupts_IrqAndFiq(void);
extern OSIntrMode OS_RestoreInterrupts_IrqAndFiq(OSIntrMode state);
extern OSIntrMode_Irq OS_GetCpsrIrq(void);
extern OSProcMode OS_GetProcMode(void);
extern void OS_Terminate(void);
static inline void OS_Halt(void)
{
    SVC_Halt();
}
extern void OS_Exit(int status);
extern void OS_SpinWait(u32 cycle);
typedef u32 OSIrqMask;
extern void OS_WaitInterrupt(BOOL clear, OSIrqMask irqFlags);
extern void OS_WaitVBlankIntr(void);
typedef struct OSContext
{
    u32 cpsr;
    u32 r[13];
    u32 sp;
    u32 lr;
    u32 pc_plus4;
    u32 sp_svc;
}
OSContext;
void OS_InitContext(OSContext *context, u32 newpc, u32 newsp);
BOOL OS_SaveContext(OSContext *context);
void OS_LoadContext(OSContext *context);
void OS_DumpContext(OSContext *context);
void __PROFILE_ENTRY(void);
void __PROFILE_EXIT(void);
typedef struct
{
    u32 name;
    u32 returnAddress;
    u32 level;
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
}
OSCallTrace;
typedef struct
{
    OSCallTrace *current;
    OSCallTrace *limit;
    u16 enable;
    u16 circular;
    u32 level;
    OSCallTrace array[1];
}
OSCallTraceInfo;
typedef enum
{
    OS_CALLTRACE_STACK = 0,
    OS_CALLTRACE_LOG = 1
}
OSCallTraceMode;
void OS_InitCallTrace(void *buf, u32 size, OSCallTraceMode mode);
void OS_DumpCallTrace(void);
int OS_CalcCallTraceLines(u32 size);
u32 OS_CalcCallTraceBufferSize(int lines);
void OS_ClearCallTraceBuffer(void);
BOOL OS_EnableCallTrace();
BOOL OS_DisableCallTrace();
BOOL OS_RestoreCallTrace(BOOL enable);
void OSi_SetCallTraceEntry(const char *name, u32 lr);
typedef struct _OSThread OSThread;
typedef struct _OSThreadQueue OSThreadQueue;
typedef struct _OSThreadLink OSThreadLink;
typedef struct _OSMutexQueue OSMutexQueue;
typedef struct _OSMutexLink OSMutexLink;
typedef struct OSMutex OSMutex;
typedef struct OSiAlarm OSAlarm;
struct _OSThreadQueue
{
    OSThread *head;
    OSThread *tail;
};
struct _OSThreadLink
{
    OSThread *prev;
    OSThread *next;
};
struct _OSMutexQueue
{
    OSMutex *head;
    OSMutex *tail;
};
struct _OSMutexLink
{
    OSMutex *next;
    OSMutex *prev;
};
typedef enum
{
    OS_THREAD_STATE_WAITING = 0,
    OS_THREAD_STATE_READY = 1,
    OS_THREAD_STATE_TERMINATED = 2
}
OSThreadState;
typedef void (*OSThreadDestructor) (void *);
struct _OSThread
{
    OSContext context;
    OSThreadState state;
    OSThread *next;
    u32 id;
    u32 priority;
    void *profiler;
    OSThreadQueue *queue;
    OSThreadLink link;
    OSMutex *mutex;
    OSMutexQueue mutexQueue;
    u32 stackTop;
    u32 stackBottom;
    u32 stackWarningOffset;
    OSThreadQueue joinQueue;
    void *specific[3];
    OSAlarm *alarmForSleep;
    OSThreadDestructor destructor;
    void *userParameter;
    int systemErrno;
};
typedef struct OSThreadInfo
{
    u16 isNeedRescheduling;
    u16 irqDepth;
    OSThread *current;
    OSThread *list;
    void *switchCallback;
}
OSThreadInfo;
typedef enum
{
    OS_STACK_NO_ERROR = 0,
    OS_STACK_OVERFLOW = 1,
    OS_STACK_ABOUT_TO_OVERFLOW = 2,
    OS_STACK_UNDERFLOW = 3
}
OSStackStatus;
typedef void (*OSSwitchThreadCallback) (OSThread *from, OSThread *to);
void OSi_CheckStack(const char *file, int line, const OSThread *thread);
u32 OSi_GetSystemStackPointer(void);
u32 OSi_GetCurrentStackPointer(void);
OSThread *OSi_GetIdleThread(void);
void OS_InitThread(void);
BOOL OS_IsThreadAvailable(void);
void OS_CreateThread(OSThread *thread,
                        void (*func) (void *), void *arg, void *stack, u32 stackSize, u32 prio);
void OS_ExitThread(void);
void OS_DestroyThread(OSThread *thread);
void OS_KillThread(OSThread *thread, void *arg);
void OS_KillThreadWithPriority(OSThread *thread, void *arg, u32 prio);
void OS_JoinThread(OSThread *thread);
BOOL OS_IsThreadTerminated(const OSThread *thread);
OSThread *OS_SelectThread(void);
void OS_RescheduleThread(void);
extern void OS_YieldThread(void);
void OS_SleepThread(OSThreadQueue *queue);
void OS_SleepThreadDirect(OSThread *thread, OSThreadQueue *queue);
void OS_WakeupThread(OSThreadQueue *queue);
void OS_WakeupThreadDirect(OSThread *thread);
void OS_DumpThreadList(void);
int OS_GetNumberOfThread(void);
extern OSThreadInfo OSi_ThreadInfo;
static inline OSThreadInfo *OS_GetThreadInfo(void)
{
    return &OSi_ThreadInfo;
}
static inline u32 OS_GetMaxThreadId(void)
{
    return 0x7fffffff;
}
extern OSThread *OS_GetThread(u32 id);
static inline u32 OS_GetThreadId(const OSThread *thread)
{
    ((void) 0);
    return thread->id;
}
static inline OSThreadState OS_GetThreadState(const OSThread *thread)
{
    ((void) 0);
    return thread->state;
}
static inline OSContext *OS_GetThreadContext(const OSThread *thread)
{
    ((void) 0);
    return (OSContext *)&thread->context;
}
static inline BOOL OS_IsThreadRunnable(const OSThread *thread)
{
    return thread->state == OS_THREAD_STATE_READY;
}
static inline void OS_InitThreadQueue(OSThreadQueue *queue)
{
    queue->head = queue->tail = ((void *)0);
}
static inline OSThread *OS_GetCurrentThread(void)
{
    return OS_GetThreadInfo()->current;
}
static inline void OS_SetCurrentThread(OSThread *thread)
{
    OS_GetThreadInfo()->current = thread;
}
void OS_SetThreadStackWarningOffset(OSThread *thread, u32 offset);
OSStackStatus OS_GetStackStatus(const OSThread *thread);
BOOL OS_SetThreadPriority(OSThread *thread, u32 prio);
u32 OS_GetThreadPriority(const OSThread *thread);
void OS_Sleep(u32 msec);
OSSwitchThreadCallback OS_SetSwitchThreadCallback(OSSwitchThreadCallback callback);
void OS_DumpThreadCallTrace(const OSThread *thread);
u32 OS_DisableScheduler(void);
u32 OS_EnableScheduler(void);
void OS_SetThreadDestructor(OSThread *thread, OSThreadDestructor dtor);
OSThreadDestructor OS_GetThreadDestructor(const OSThread *thread);
void OS_SetThreadParameter(OSThread *thread, void *parameter);
void *OS_GetThreadParameter(const OSThread *thread);
int OS_GetErrno(void);
BOOL OS_IsThreadInList(const OSThread *thread);
void OS_SetThreadDestructorStack(void *stack);
extern OSMutex *OSi_RemoveMutexLinkFromQueue(OSMutexQueue * queue);
void OSi_SetSystemErrno(OSThread *thread, int errno);
int OSi_GetSystemErrno(const OSThread *thread);
static inline void OSi_SetSpecificData(OSThread *thread, int index, void *data)
{
    ((void) 0);
    thread->specific[index] = data;
}
static inline void *OSi_GetSpecificData(const OSThread *thread, int index)
{
    ((void) 0);
    return thread->specific[index];
}
static inline OSThread *OS_GetThreadList(void)
{
    return OS_GetThreadInfo()->list;
}
static inline OSThread *OS_GetNextThread(const OSThread *thread)
{
    ((void) 0);
    return thread->next;
}
void OSi_EnterDmaCallback(u32 dmaNo, void (*callback) (void *), void *arg);
void OSi_EnterTimerCallback(u32 timerNo, void (*callback) (void *), void *arg);
typedef void (*OSIrqFunction) (void);
typedef struct
{
    void (*func) (void *);
    u32 enable;
    void *arg;
}
OSIrqCallbackInfo;
extern OSIrqFunction OS_IRQTable[];
extern OSIrqCallbackInfo OSi_IrqCallbackInfo[(8+1)];
void OS_IrqDummy(void);
void OS_IrqHandler(void);
void OS_IrqHandler_ThreadSwitch(void);
static inline BOOL OS_EnableIrq(void)
{
    u16 prep = (*( REGType16v *) (0x04000000 + 0x208));
    (*( REGType16v *) (0x04000000 + 0x208)) = (1UL << 0);
    return (BOOL)prep;
}
static inline BOOL OS_DisableIrq(void)
{
    u16 prep = (*( REGType16v *) (0x04000000 + 0x208));
    (*( REGType16v *) (0x04000000 + 0x208)) = (0UL << 0);
    return (BOOL)prep;
}
static inline BOOL OS_RestoreIrq(BOOL enable)
{
    u16 prep = (*( REGType16v *) (0x04000000 + 0x208));
    (*( REGType16v *) (0x04000000 + 0x208)) = (u16)enable;
    return (BOOL)prep;
}
OSIrqMask OS_SetIrqMask(OSIrqMask intr);
static inline OSIrqMask OS_GetIrqMask(void)
{
    return (*( REGType32v *) (0x04000000 + 0x210));
}
OSIrqMask OS_EnableIrqMask(OSIrqMask intr);
OSIrqMask OS_DisableIrqMask(OSIrqMask intr);
OSIrqMask OS_ResetRequestIrqMask(OSIrqMask intr);
static inline OSIrqMask OS_GetRequestIrqMask(void)
{
    return (*( REGType32v *) (0x04000000 + 0x214));
}
void OS_InitIrqTable(void);
void OS_SetIrqFunction(OSIrqMask intrBit, OSIrqFunction function);
OSIrqFunction OS_GetIrqFunction(OSIrqMask intrBit);
static inline void OS_SetIrqCheckFlag(OSIrqMask intr)
{
    *(vu32 *)((0x03800000 + (0x03810000 -0x03800000) - 0x40) + 0x38) |= (u32)intr;
}
static inline void OS_ClearIrqCheckFlag(OSIrqMask intr)
{
    *(vu32 *)((0x03800000 + (0x03810000 -0x03800000) - 0x40) + 0x38) &= (u32)~intr;
}
static inline OSIrqMask OS_GetIrqCheckFlag(void)
{
    return *(OSIrqMask *)((0x03800000 + (0x03810000 -0x03800000) - 0x40) + 0x38);
}
void OS_WaitIrq(BOOL clear, OSIrqMask irqFlags);
void OS_WaitAnyIrq(void);
static inline vu32 OS_GetVBlankCount(void)
{
    return *(vu32 *)(0x02000000 + 0x007ffc3c);
}
static inline void OSi_SetVBlankCount(u32 count)
{
    *(u32 *)(0x02000000 + 0x007ffc3c) = count;
}
extern void OS_SetIrqStackWarningOffset(u32 offset);
extern OSStackStatus OS_GetIrqStackStatus(void);
extern void OS_SetIrqStackChecker(void);
void OSi_CheckIrqStack(char *file, int line);
typedef volatile struct OSLockWord
{
    u32 lockFlag;
    u16 ownerID;
    u16 extension;
}
OSLockWord;
void OS_InitLock(void);
s32 OS_LockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp) (void));
s32 OS_LockCartridge(u16 lockID);
s32 OS_LockCard(u16 lockID);
s32 OS_UnlockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp) (void));
s32 OS_UnlockCartridge(u16 lockID);
s32 OS_UnlockCard(u16 lockID);
s32 OS_UnLockByWord(u16 lockID, OSLockWord *lockp, void (*ctrlFuncp) (void));
s32 OS_UnLockCartridge(u16 lockID);
s32 OS_UnLockCard(u16 lockID);
s32 OS_TryLockByWord(u16 lockID, OSLockWord *lockp, void (*crtlFuncp) (void));
s32 OS_TryLockCartridge(u16 lockID);
s32 OS_TryLockCard(u16 lockID);
u16 OS_ReadOwnerOfLockWord(OSLockWord *lockp);
s32 OS_GetLockID(void);
void OS_ReleaseLockID(u16 lockID);
typedef enum
{
    OS_TIMER_PRESCALER_1 = (0UL << 0),
    OS_TIMER_PRESCALER_64 = (1UL << 0),
    OS_TIMER_PRESCALER_256 = (2UL << 0),
    OS_TIMER_PRESCALER_1024 = (3UL << 0)
}
OSTimerPrescaler;
typedef enum
{
    OS_TIMER_0 = 0,
    OS_TIMER_1 = 1,
    OS_TIMER_2 = 2,
    OS_TIMER_3 = 3
}
OSTimer;
typedef enum
{
    OS_TIMER32_01 = 0,
    OS_TIMER32_12 = 1,
    OS_TIMER32_23 = 2
}
OSTimer32;
typedef enum
{
    OS_TIMER48_012 = 0,
    OS_TIMER48_123 = 1
}
OSTimer48;
static inline void OS_SetTimerCount(OSTimer id, u16 count)
{
    ((void) 0);
    *((REGType16 *)((u32)(0x04000000 + 0x100) + id * 4)) = count;
}
static inline void OS_SetTimerControl(OSTimer id, u16 control)
{
    ((void) 0);
    *((REGType16 *)((u32)(0x04000000 + 0x102) + id * 4)) = control;
}
void OS_StartTimer(OSTimer id, u16 count, OSTimerPrescaler preScale);
void OS_StartTimer32(OSTimer32 id, u32 count, OSTimerPrescaler preScale);
void OS_StartTimer48(OSTimer48 id, u64 count, OSTimerPrescaler preScale);
void OS_StartTimer64(u64 count, OSTimerPrescaler preScale);
void OS_StopTimer(OSTimer id);
void OS_StopTimer32(OSTimer32 id);
void OS_StopTimer48(OSTimer48 id);
void OS_StopTimer64(void);
BOOL OS_IsRunOnEmulator(void);
u32 OS_GetConsoleType(void);
typedef struct OSMessageQueue OSMessageQueue;
typedef void *OSMessage;
#pragma warn_padding off
struct OSMessageQueue
{
    OSThreadQueue queueSend;
    OSThreadQueue queueReceive;
    OSMessage *msgArray;
    s32 msgCount;
    s32 firstIndex;
    s32 usedCount;
};
#pragma warn_padding reset
void OS_InitMessageQueue(OSMessageQueue *mq, OSMessage *msgArray, s32 msgCount);
BOOL OS_SendMessage(OSMessageQueue *mq, OSMessage msg, s32 flags);
BOOL OS_ReceiveMessage(OSMessageQueue *mq, OSMessage *msg, s32 flags);
BOOL OS_JamMessage(OSMessageQueue *mq, OSMessage msg, s32 flags);
BOOL OS_ReadMessage(OSMessageQueue *mq, OSMessage *msg, s32 flags);
static inline s32 OS_GetMessageCount(OSMessageQueue *mq)
{
    ((void) 0);
    return mq->msgCount;
}
static inline BOOL OS_IsMessageQueueFull(OSMessageQueue *mq)
{
    ((void) 0);
    return (mq->usedCount >= mq->msgCount);
}
#pragma warn_padding off
struct OSMutex
{
    OSThreadQueue queue;
    OSThread *thread;
    s32 count;
    OSMutexLink link;
};
#pragma warn_padding reset
void OS_InitMutex(OSMutex *mutex);
void OS_LockMutex(OSMutex *mutex);
void OS_UnlockMutex(OSMutex *mutex);
BOOL OS_TryLockMutex(OSMutex *mutex);
void OSi_UnlockAllMutex(OSThread *thread);
typedef void (*OSExceptionHandler) (u32, void *);
void OS_SetExceptionVectorUpper(void);
void OS_SetExceptionVectorLower(void);
void OS_InitException(void);
void OS_SetUserExceptionHandler(OSExceptionHandler handler, void *arg);
void OS_Init(void);
typedef enum
{
    OS_ARENA_MAIN = 0,
    OS_ARENA_MAIN_SUBPRIV = 1,
    OS_ARENA_MAINEX = 2,
    OS_ARENA_ITCM = 3,
    OS_ARENA_DTCM = 4,
    OS_ARENA_SHARED = 5,
    OS_ARENA_WRAM_MAIN = 6,
    OS_ARENA_WRAM_SUB = 7,
    OS_ARENA_WRAM_SUBPRIV = 8,
    OS_ARENA_MAX = 9
}
OSArenaId;
typedef struct
{
    void *lo[OS_ARENA_MAX];
    void *hi[OS_ARENA_MAX];
    u16 initialized;
    u8 padding[2];
}
OSArenaInfo;
void OS_InitArena(void);
void *OS_GetArenaInfo(void);
void *OS_GetArenaHi(OSArenaId id);
void *OS_GetArenaLo(OSArenaId id);
void *OS_GetInitArenaHi(OSArenaId id);
void *OS_GetInitArenaLo(OSArenaId id);
void OS_SetArenaHi(OSArenaId id, void *newHi);
void OS_SetArenaLo(OSArenaId id, void *newLo);
void *OS_AllocFromArenaLo(OSArenaId id, u32 size, u32 align);
void *OS_AllocFromArenaHi(OSArenaId id, u32 size, u32 align);
static inline void OS_SetMainArenaHi(void *newHi)
{
    OS_SetArenaHi(OS_ARENA_MAIN, newHi);
}
static inline void OS_SetMainArenaLo(void *newLo)
{
    OS_SetArenaLo(OS_ARENA_MAIN, newLo);
}
static inline void *OS_GetMainArenaHi(void)
{
    return OS_GetArenaHi(OS_ARENA_MAIN);
}
static inline void *OS_GetMainArenaLo(void)
{
    return OS_GetArenaLo(OS_ARENA_MAIN);
}
static inline void *OS_AllocFromMainArenaLo(u32 size, u32 align)
{
    return OS_AllocFromArenaLo(OS_ARENA_MAIN, size, align);
}
static inline void *OS_AllocFromMainArenaHi(u32 size, u32 align)
{
    return OS_AllocFromArenaHi(OS_ARENA_MAIN, size, align);
}
static inline void OS_SetSubPrivArenaHi(void *newHi)
{
    OS_SetArenaHi(OS_ARENA_MAIN_SUBPRIV, newHi);
}
static inline void OS_SetSubPrivArenaLo(void *newLo)
{
    OS_SetArenaLo(OS_ARENA_MAIN_SUBPRIV, newLo);
}
static inline void *OS_GetSubPrivArenaHi(void)
{
    return OS_GetArenaHi(OS_ARENA_MAIN_SUBPRIV);
}
static inline void *OS_GetSubPrivArenaLo(void)
{
    return OS_GetArenaLo(OS_ARENA_MAIN_SUBPRIV);
}
static inline void *OS_AllocFromSubPrivArenaLo(u32 size, u32 align)
{
    return OS_AllocFromArenaLo(OS_ARENA_MAIN_SUBPRIV, size, align);
}
static inline void *OS_AllocFromSubPrivArenaHi(u32 size, u32 align)
{
    return OS_AllocFromArenaHi(OS_ARENA_MAIN_SUBPRIV, size, align);
}
static inline void OS_SetMainExArenaHi(void *newHi)
{
    OS_SetArenaHi(OS_ARENA_MAINEX, newHi);
}
static inline void OS_SetMainExArenaLo(void *newLo)
{
    OS_SetArenaLo(OS_ARENA_MAINEX, newLo);
}
static inline void *OS_GetMainExArenaHi(void)
{
    return OS_GetArenaHi(OS_ARENA_MAINEX);
}
static inline void *OS_GetMainExArenaLo(void)
{
    return OS_GetArenaLo(OS_ARENA_MAINEX);
}
static inline void *OS_AllocFromMainExArenaLo(u32 size, u32 align)
{
    return OS_AllocFromArenaLo(OS_ARENA_MAINEX, size, align);
}
static inline void *OS_AllocFromMainExArenaHi(u32 size, u32 align)
{
    return OS_AllocFromArenaHi(OS_ARENA_MAINEX, size, align);
}
static inline void OS_SetITCMArenaHi(void *newHi)
{
    OS_SetArenaHi(OS_ARENA_ITCM, newHi);
}
static inline void OS_SetITCMArenaLo(void *newLo)
{
    OS_SetArenaLo(OS_ARENA_ITCM, newLo);
}
static inline void *OS_GetITCMArenaHi(void)
{
    return OS_GetArenaHi(OS_ARENA_ITCM);
}
static inline void *OS_GetITCMArenaLo(void)
{
    return OS_GetArenaLo(OS_ARENA_ITCM);
}
static inline void *OS_AllocFromITCMArenaLo(u32 size, u32 align)
{
    return OS_AllocFromArenaLo(OS_ARENA_ITCM, size, align);
}
static inline void *OS_AllocFromITCMArenaHi(u32 size, u32 align)
{
    return OS_AllocFromArenaHi(OS_ARENA_ITCM, size, align);
}
static inline void OS_SetDTCMArenaHi(void *newHi)
{
    OS_SetArenaHi(OS_ARENA_DTCM, newHi);
}
static inline void OS_SetDTCMArenaLo(void *newLo)
{
    OS_SetArenaLo(OS_ARENA_DTCM, newLo);
}
static inline void *OS_GetDTCMArenaHi(void)
{
    return OS_GetArenaHi(OS_ARENA_DTCM);
}
static inline void *OS_GetDTCMArenaLo(void)
{
    return OS_GetArenaLo(OS_ARENA_DTCM);
}
static inline void *OS_AllocFromDTCMArenaLo(u32 size, u32 align)
{
    return OS_AllocFromArenaLo(OS_ARENA_DTCM, size, align);
}
static inline void *OS_AllocFromDTCMArenaHi(u32 size, u32 align)
{
    return OS_AllocFromArenaHi(OS_ARENA_DTCM, size, align);
}
static inline void OS_SetSharedArenaHi(void *newHi)
{
    OS_SetArenaHi(OS_ARENA_SHARED, newHi);
}
static inline void OS_SetSharedArenaLo(void *newLo)
{
    OS_SetArenaLo(OS_ARENA_SHARED, newLo);
}
static inline void *OS_GetSharedArenaHi(void)
{
    return OS_GetArenaHi(OS_ARENA_SHARED);
}
static inline void *OS_GetSharedArenaLo(void)
{
    return OS_GetArenaLo(OS_ARENA_SHARED);
}
static inline void *OS_AllocFromSharedArenaLo(u32 size, u32 align)
{
    return OS_AllocFromArenaLo(OS_ARENA_SHARED, size, align);
}
static inline void *OS_AllocFromSharedArenaHi(u32 size, u32 align)
{
    return OS_AllocFromArenaHi(OS_ARENA_SHARED, size, align);
}
static inline void OS_SetWramMainArenaHi(void *newHi)
{
    OS_SetArenaHi(OS_ARENA_WRAM_MAIN, newHi);
}
static inline void OS_SetWramMainArenaLo(void *newLo)
{
    OS_SetArenaLo(OS_ARENA_WRAM_MAIN, newLo);
}
static inline void *OS_GetWramMainArenaHi(void)
{
    return OS_GetArenaHi(OS_ARENA_WRAM_MAIN);
}
static inline void *OS_GetWramMainArenaLo(void)
{
    return OS_GetArenaLo(OS_ARENA_WRAM_MAIN);
}
static inline void *OS_AllocFromWramMainArenaLo(u32 size, u32 align)
{
    return OS_AllocFromArenaLo(OS_ARENA_WRAM_MAIN, size, align);
}
static inline void *OS_AllocFromWramMainArenaHi(u32 size, u32 align)
{
    return OS_AllocFromArenaHi(OS_ARENA_WRAM_MAIN, size, align);
}
static inline void OS_SetWramSubArenaHi(void *newHi)
{
    OS_SetArenaHi(OS_ARENA_WRAM_SUB, newHi);
}
static inline void OS_SetWramSubArenaLo(void *newLo)
{
    OS_SetArenaLo(OS_ARENA_WRAM_SUB, newLo);
}
static inline void *OS_GetWramSubArenaHi(void)
{
    return OS_GetArenaHi(OS_ARENA_WRAM_SUB);
}
static inline void *OS_GetWramSubArenaLo(void)
{
    return OS_GetArenaLo(OS_ARENA_WRAM_SUB);
}
static inline void *OS_AllocFromWramSubArenaLo(u32 size, u32 align)
{
    return OS_AllocFromArenaLo(OS_ARENA_WRAM_SUB, size, align);
}
static inline void *OS_AllocFromWramSubArenaHi(u32 size, u32 align)
{
    return OS_AllocFromArenaHi(OS_ARENA_WRAM_SUB, size, align);
}
static inline void OS_SetWramSubPrivArenaHi(void *newHi)
{
    OS_SetArenaHi(OS_ARENA_WRAM_SUBPRIV, newHi);
}
static inline void OS_SetWramSubPrivArenaLo(void *newLo)
{
    OS_SetArenaLo(OS_ARENA_WRAM_SUBPRIV, newLo);
}
static inline void *OS_GetWramSubPrivArenaHi(void)
{
    return OS_GetArenaHi(OS_ARENA_WRAM_SUBPRIV);
}
static inline void *OS_GetWramSubPrivArenaLo(void)
{
    return OS_GetArenaLo(OS_ARENA_WRAM_SUBPRIV);
}
static inline void *OS_AllocFromWramSubPrivArenaLo(u32 size, u32 align)
{
    return OS_AllocFromArenaLo(OS_ARENA_WRAM_SUBPRIV, size, align);
}
static inline void *OS_AllocFromWramSubPrivArenaHi(u32 size, u32 align)
{
    return OS_AllocFromArenaHi(OS_ARENA_WRAM_SUBPRIV, size, align);
}
static inline void OS_InitArenaHi(OSArenaId id)
{
    OS_SetArenaHi((id), OS_GetInitArenaHi((OSArenaId)id));
}
static inline void OS_InitArenaLo(OSArenaId id)
{
    OS_SetArenaLo((id), OS_GetInitArenaLo(id));
}
static inline void OS_InitArenaHiAndLo(OSArenaId id)
{
    OS_InitArenaHi(id);
    OS_InitArenaLo(id);
}
typedef int OSHeapHandle;
typedef void (*OSAllocVisitor) (void *obj, u32 size);
extern void *OS_InitAlloc(OSArenaId id, void *arenaStart, void *arenaEnd, int maxHeaps);
extern void OS_ClearAlloc(OSArenaId id);
extern OSHeapHandle OS_CreateHeap(OSArenaId id, void *start, void *end);
extern void OS_DestroyHeap(OSArenaId id, OSHeapHandle heap);
extern void OS_AddToHeap(OSArenaId id, OSHeapHandle heap, void *start, void *end);
extern OSHeapHandle OS_SetCurrentHeap(OSArenaId id, OSHeapHandle heap);
extern void *OS_AllocFromHeap(OSArenaId id, OSHeapHandle heap, u32 size);
extern void *OS_AllocFixed(OSArenaId id, void **rstart, void **rend);
extern void OS_FreeToHeap(OSArenaId id, OSHeapHandle heap, void *ptr);
extern void OS_FreeAllToHeap(OSArenaId id, OSHeapHandle heap);
extern s32 OS_CheckHeap(OSArenaId id, OSHeapHandle heap);
extern void OS_DumpHeap(OSArenaId id, OSHeapHandle heap);
extern u32 OS_ReferentSize(OSArenaId id, void *ptr);
extern void OS_VisitAllocated(OSArenaId id, OSAllocVisitor visitor);
extern u32 OSi_GetTotalAllocSize(OSArenaId id, OSHeapHandle heap, BOOL isHeadInclude);
static inline u32 OS_GetTotalAllocSize(OSArenaId id, OSHeapHandle heap)
{
    return OSi_GetTotalAllocSize(id, heap, 0);
}
static inline u32 OS_GetTotalOccupiedSize(OSArenaId id, OSHeapHandle heap)
{
    return OSi_GetTotalAllocSize(id, heap, 1);
}
extern u32 OS_GetTotalFreeSize(OSArenaId id, OSHeapHandle heap);
extern u32 OS_GetMaxFreeSize(OSArenaId id, OSHeapHandle heap);
extern void OS_ClearHeap(OSArenaId id, OSHeapHandle heap, void *start, void *end);
static inline void *OS_AllocFromMain(u32 size)
{
    return OS_AllocFromHeap(OS_ARENA_MAIN, ((OSHeapHandle)-1), size);
}
static inline void OS_FreeToMain(void *ptr)
{
    OS_FreeToHeap(OS_ARENA_MAIN, ((OSHeapHandle)-1), ptr);
}
static inline void OS_FreeAllToMain(void)
{
    OS_FreeAllToHeap(OS_ARENA_MAIN, ((OSHeapHandle)-1));
}
static inline void *OS_AllocFromSubPriv(u32 size)
{
    return OS_AllocFromHeap(OS_ARENA_MAIN_SUBPRIV, ((OSHeapHandle)-1), size);
}
static inline void OS_FreeToSubPriv(void *ptr)
{
    OS_FreeToHeap(OS_ARENA_MAIN_SUBPRIV, ((OSHeapHandle)-1), ptr);
}
static inline void OS_FreeAllToSubPriv(void)
{
    OS_FreeAllToHeap(OS_ARENA_MAIN_SUBPRIV, ((OSHeapHandle)-1));
}
static inline void *OS_AllocFromMainEx(u32 size)
{
    return OS_AllocFromHeap(OS_ARENA_MAINEX, ((OSHeapHandle)-1), size);
}
static inline void OS_FreeToMainEx(void *ptr)
{
    OS_FreeToHeap(OS_ARENA_MAINEX, ((OSHeapHandle)-1), ptr);
}
static inline void OS_FreeAllToMainEx(void)
{
    OS_FreeAllToHeap(OS_ARENA_MAINEX, ((OSHeapHandle)-1));
}
static inline void *OS_AllocFromShared(u32 size)
{
    return OS_AllocFromHeap(OS_ARENA_SHARED, ((OSHeapHandle)-1), size);
}
static inline void OS_FreeToShared(void *ptr)
{
    OS_FreeToHeap(OS_ARENA_SHARED, ((OSHeapHandle)-1), ptr);
}
static inline void OS_FreeAllToShared(void)
{
    OS_FreeAllToHeap(OS_ARENA_SHARED, ((OSHeapHandle)-1));
}
static inline void *OS_AllocFromWramMain(u32 size)
{
    return OS_AllocFromHeap(OS_ARENA_WRAM_MAIN, ((OSHeapHandle)-1), size);
}
static inline void OS_FreeToWramMain(void *ptr)
{
    OS_FreeToHeap(OS_ARENA_WRAM_MAIN, ((OSHeapHandle)-1), ptr);
}
static inline void OS_FreeAllToWramMain(void)
{
    OS_FreeAllToHeap(OS_ARENA_WRAM_MAIN, ((OSHeapHandle)-1));
}
static inline void *OS_AllocFromWramSub(u32 size)
{
    return OS_AllocFromHeap(OS_ARENA_WRAM_SUB, ((OSHeapHandle)-1), size);
}
static inline void OS_FreeToWramSub(void *ptr)
{
    OS_FreeToHeap(OS_ARENA_WRAM_SUB, ((OSHeapHandle)-1), ptr);
}
static inline void OS_FreeAllToWramSub(void)
{
    OS_FreeAllToHeap(OS_ARENA_WRAM_SUB, ((OSHeapHandle)-1));
}
static inline void *OS_AllocFromSubPrivWram(u32 size)
{
    return OS_AllocFromHeap(OS_ARENA_WRAM_SUBPRIV, ((OSHeapHandle)-1), size);
}
static inline void OS_FreeToSubPrivWram(void *ptr)
{
    OS_FreeToHeap(OS_ARENA_WRAM_SUBPRIV, ((OSHeapHandle)-1), ptr);
}
static inline void OS_FreeAllToSubPrivWram(void)
{
    OS_FreeAllToHeap(OS_ARENA_WRAM_SUBPRIV, ((OSHeapHandle)-1));
}
typedef u64 OSTick;
void OS_InitTick(void);
BOOL OS_IsTickAvailable(void);
OSTick OS_GetTick(void);
u16 OS_GetTickLo(void);
void OS_SetTick(OSTick count);
typedef void (*OSAlarmHandler) (void *);
struct OSiAlarm
{
    OSAlarmHandler handler;
    void *arg;
    u32 tag;
    OSTick fire;
    OSAlarm *prev;
    OSAlarm *next;
    OSTick period;
    OSTick start;
};
void OS_InitAlarm(void);
void OS_EndAlarm(void);
BOOL OS_IsAlarmAvailable(void);
void OS_CreateAlarm(OSAlarm *alarm);
void OS_SetAlarm(OSAlarm *alarm, OSTick tick, OSAlarmHandler handler, void *arg);
void OS_SetPeriodicAlarm(OSAlarm *alarm, OSTick start, OSTick period, OSAlarmHandler handler,
                            void *arg);
void OS_SetAlarmTag(OSAlarm *alarm, u32 tag);
void OS_CancelAlarm(OSAlarm *alarm);
void OS_CancelAlarms(u32 tag);
void OS_CancelAllAlarms(void);
struct OSiAlarmQueue
{
    OSAlarm *head;
    OSAlarm *tail;
};
struct OSiAlarmQueue *OSi_GetAlarmQueue(void);
typedef void (*OSVAlarmHandler) (void *);
typedef struct OSiVAlarm OSVAlarm;
struct OSiVAlarm
{
    OSAlarmHandler handler;
    void *arg;
    u32 tag;
    u32 frame;
    s16 fire;
    s16 delay;
    OSVAlarm *prev;
    OSVAlarm *next;
    BOOL period;
    BOOL finish;
    BOOL canceled;
};
void OS_InitVAlarm(void);
void OS_EndVAlarm(void);
BOOL OS_IsVAlarmAvailable(void);
void OS_CreateVAlarm(OSVAlarm *alarm);
void OS_SetVAlarm(OSVAlarm *alarm, s16 count, s16 delay, OSVAlarmHandler handler, void *arg);
static inline void OS_SetOneTimeVAlarm(OSVAlarm *alarm, s16 count, OSVAlarmHandler handler,
                                       void *arg)
{
    OS_SetVAlarm(alarm, count, 10, handler, arg);
}
void OS_SetPeriodicVAlarm(OSVAlarm *alarm, s16 count, s16 delay, OSVAlarmHandler handler,
                             void *arg);
void OS_SetVAlarmTag(OSVAlarm *alarm, u32 tag);
void OS_CancelVAlarm(OSVAlarm *alarm);
void OS_CancelVAlarms(u32 tag);
void OS_CancelAllVAlarms(void);
void OS_InitReset(void);
void OS_ResetSystem(void);
BOOL OS_IsResetOccurred(void);
inline u32 OS_GetResetParameter(void)
{
    return (u32)*(u32 *)(0x02000000 + 0x007ffc20);
}
typedef struct NVRAMConfigDate
{
    u8 month;
    u8 day;
}
NVRAMConfigDate;
typedef struct NVRAMConfigNickname
{
    u16 str[10];
    u8 length;
    u8 rsv;
}
NVRAMConfigNickname;
typedef struct NVRAMConfigComment
{
    u16 str[26];
    u8 length;
    u8 rsv;
}
NVRAMConfigComment;
typedef struct NVRAMConfigOwnerInfo
{
    u8 favoriteColor:4;
    u8 rsv:4;
    NVRAMConfigDate birthday;
    u8 pad;
    NVRAMConfigNickname nickname;
    NVRAMConfigComment comment;
}
NVRAMConfigOwnerInfo;
typedef struct NVRAMConfigAlarm
{
    u8 hour;
    u8 minute;
    u8 second;
    u8 pad;
    u16 enableWeek:7;
    u16 alarmOn:1;
    u16 rsv:8;
}
NVRAMConfigAlarm;
typedef struct NVRAMConfigTpCalibData
{
    u16 raw_x1;
    u16 raw_y1;
    u8 dx1;
    u8 dy1;
    u16 raw_x2;
    u16 raw_y2;
    u8 dx2;
    u8 dy2;
}
NVRAMConfigTpCalibData;
typedef struct NVRAMConfigOption
{
    u16 language:3;
    u16 agbLcd:1;
    u16 detectPullOutCardFlag:1;
    u16 detectPullOutCtrdgFlag:1;
    u16 autoBootFlag:1;
    u16 rsv:4;
    u16 input_favoriteColor:1;
    u16 input_tp:1;
    u16 input_language:1;
    u16 input_rtc:1;
    u16 input_nickname:1;
    u8 timezone;
    u8 rtcClockAdjust;
    s64 rtcOffset;
}
NVRAMConfigOption;
typedef struct NVRAMConfigData
{
    u8 version;
    u8 pad;
    NVRAMConfigOwnerInfo owner;
    NVRAMConfigAlarm alarm;
    NVRAMConfigTpCalibData tp;
    NVRAMConfigOption option;
}
NVRAMConfigData;
typedef struct NVRAMConfig
{
    NVRAMConfigData ncd;
    u16 saveCount;
    u16 crc16;
}
NVRAMConfig;
typedef struct NVRAMConfigDataEx
{
    u8 version;
    u8 language;
    u16 valid_language_bitmap;
    u8 padding[256 - sizeof(NVRAMConfigData) - 4 - 4 - 2];
}
NVRAMConfigDataEx;
typedef struct NVRAMConfigEx
{
    NVRAMConfigData ncd;
    u16 saveCount;
    u16 crc16;
    NVRAMConfigDataEx ncd_ex;
    u16 crc16_ex;
}
NVRAMConfigEx;
void MIi_CpuClear16(u16 data, void *destp, u32 size);
void MIi_CpuCopy16(const void *srcp, void *destp, u32 size);
void MIi_CpuSend16(const void *srcp, volatile void *destp, u32 size);
void MIi_CpuClear32(u32 data, void *destp, u32 size);
void MIi_CpuCopy32(const void *srcp, void *destp, u32 size);
void MIi_CpuSend32(const void *srcp, volatile void *destp, u32 size);
void MIi_CpuClearFast(u32 data, void *destp, u32 size);
void MIi_CpuCopyFast(const void *srcp, void *destp, u32 size);
static inline void MI_CpuFill32(void *dest, u32 data, u32 size)
{
    ((void) 0);
    ((void) 0);
    MIi_CpuClear32(data, dest, size);
}
static inline void MI_CpuCopy32(const void *src, void *dest, u32 size)
{
    ((void) 0);
    ((void) 0);
    ((void) 0);
    MIi_CpuCopy32(src, dest, size);
}
static inline void MI_CpuClear32(void *dest, u32 size)
{
    MI_CpuFill32(dest, 0, size);
}
static inline void MI_CpuSend32(const void *src, volatile void *dest, u32 size)
{
    ((void) 0);
    ((void) 0);
    ((void) 0);
    MIi_CpuSend32(src, dest, size);
}
static inline void MI_CpuFill16(void *dest, u16 data, u32 size)
{
    ((void) 0);
    ((void) 0);
    MIi_CpuClear16(data, dest, size);
}
static inline void MI_CpuCopy16(const void *src, void *dest, u32 size)
{
    ((void) 0);
    ((void) 0);
    ((void) 0);
    MIi_CpuCopy16(src, dest, size);
}
static inline void MI_CpuClear16(void *dest, u32 size)
{
    MI_CpuFill16(dest, 0, size);
}
static inline void MI_CpuSend16(const void *src, volatile void *dest, u32 size)
{
    ((void) 0);
    ((void) 0);
    ((void) 0);
    MIi_CpuSend16(src, dest, size);
}
static inline void MI_CpuFillFast(void *dest, u32 data, u32 size)
{
    ((void) 0);
    ((void) 0);
    MIi_CpuClearFast(data, dest, size);
}
static inline void MI_CpuCopyFast(const void *src, void *dest, u32 size)
{
    ((void) 0);
    ((void) 0);
    ((void) 0);
    MIi_CpuCopyFast(src, dest, size);
}
static inline void MI_CpuClearFast(void *dest, u32 size)
{
    MI_CpuFillFast(dest, 0, size);
}
void MI_CpuFill8(void *dest, u8 data, u32 size);
void MI_CpuCopy8(const void *src, void *dest, u32 size);
static inline void MI_CpuClear8(void *dest, u32 size)
{
    MI_CpuFill8(dest, 0, size);
}
void MI_Copy16B(register const void *pSrc, register void *pDest);
void MI_Copy32B(register const void *pSrc, register void *pDest);
void MI_Copy36B(register const void *pSrc, register void *pDest);
void MI_Copy48B(register const void *pSrc, register void *pDest);
void MI_Copy64B(register const void *pSrc, register void *pDest);
void MI_Copy128B(register const void *pSrc, register void *pDest);
void MI_Zero32B(register void *pDest);
void MI_Zero36B(register void *pDest);
void MI_Zero48B(register void *pDest);
void MI_Zero64B(register void *pDest);
typedef s32 fx32;
typedef s64 fx64;
typedef s64 fx64c;
typedef s16 fx16;
typedef struct
{
    fx32 x;
    fx32 y;
    fx32 z;
}
VecFx32;
typedef struct
{
    fx16 x;
    fx16 y;
    fx16 z;
}
VecFx16;
typedef union
{
    struct
    {
        fx32 _00, _01, _02, _03;
        fx32 _10, _11, _12, _13;
        fx32 _20, _21, _22, _23;
        fx32 _30, _31, _32, _33;
    };
    fx32 m[4][4];
    fx32 a[16];
}
MtxFx44;
typedef union
{
    struct
    {
        fx32 _00, _01, _02;
        fx32 _10, _11, _12;
        fx32 _20, _21, _22;
        fx32 _30, _31, _32;
    };
    fx32 m[4][3];
    fx32 a[12];
}
MtxFx43;
typedef union
{
    struct
    {
        fx32 _00, _01, _02;
        fx32 _10, _11, _12;
        fx32 _20, _21, _22;
    };
    fx32 m[3][3];
    fx32 a[9];
}
MtxFx33;
typedef union
{
    struct
    {
        fx32 _00, _01;
        fx32 _10, _11;
    };
    fx32 m[2][2];
    fx32 a[4];
}
MtxFx22;
void FX_Init(void);
static s32 FX_Whole(fx32 v);
static fx32 FX_Floor(fx32 v);
fx32 FX_Modf(fx32 x, fx32 *iPtr);
static inline s32 FX_Whole(fx32 v)
{
    return (s32)(v >> 12);
}
static inline fx32 FX_Floor(fx32 v)
{
    return (fx32)(v & (0x7ffff000 | 0x80000000));
}
static inline fx32 FX32_CAST(s64 res)
{
    ((void) 0);
    return (fx32)res;
}
fx32 FX_MulFunc(fx32 v1, fx32 v2);
static fx32 FX_MulInline(fx32 v1, fx32 v2);
static inline fx32 FX_MulInline(fx32 v1, fx32 v2)
{
    return FX32_CAST(((s64)(v1) * v2 + 0x800LL) >> 12);
}
fx32 FX_Mul32x64cFunc(fx32 v32, fx64c v64c);
static fx32 FX_Mul32x64cInline(fx32 v32, fx64c v64c);
static inline fx32 FX_Mul32x64cInline(fx32 v32, fx64c v64c)
{
    fx64c tmp = v64c * v32 + 0x80000000LL;
    return FX32_CAST(tmp >> 32);
}
extern u32 GXi_DmaId;
typedef u16 GXRgb;
typedef u16 GXRgba;
typedef u32 VecFx10;
typedef enum OSLanguage
{
    OS_LANGUAGE_JAPANESE = 0,
    OS_LANGUAGE_ENGLISH = 1,
    OS_LANGUAGE_FRENCH = 2,
    OS_LANGUAGE_GERMAN = 3,
    OS_LANGUAGE_ITALIAN = 4,
    OS_LANGUAGE_SPANISH = 5,
    OS_LANGUAGE_CHINESE = 6,
    OS_LANGUAGE_RESERVED = 7,
    OS_LANGUAGE_CODE_MAX = 8
}
OSLanguage;
typedef struct OSBirthday
{
    u8 month;
    u8 day;
}
OSBirthday;
typedef struct OSOwnerInfo
{
    u8 language;
    u8 favoriteColor;
    OSBirthday birthday;
    u16 nickName[10];
    u16 nickNameLength;
    u16 comment[26];
    u16 commentLength;
}
OSOwnerInfo;
void OS_GetOwnerInfo(OSOwnerInfo *info);
s64 OS_GetOwnerRtcOffset(void);
void OS_GetMacAddress(u8 *macAddress);
const GXRgb *OS_GetFavoriteColorTable(void);
static inline GXRgb OS_GetFavoriteColor(int index)
{
    return OS_GetFavoriteColorTable()[index & 0x0F];
}
void OS_GetLowEntropyData(u32 buffer[32 / sizeof(u32)]);
typedef union
{
    u32 b32;
    u16 b16;
}
OSDmaClearSrc;
typedef struct
{
    u8 bootCheckInfo[0x20];
    u32 resetParameter;
    u8 padding5[0x8];
    u32 romBaseOffset;
    u8 cartridgeModuleInfo[12];
    u32 vblankCount;
    u8 wmBootBuf[0x40];
    u8 nvramUserInfo[0x100];
    u8 isd_reserved1[0x20];
    u8 arenaInfo[0x48];
    u8 real_time_clock[8];
    u32 dmaClearBuf[4];
    u8 rom_header[0x160];
    u8 isd_reserved2[32];
    u32 pxiSignalParam[2];
    u32 pxiHandleChecker[2];
    u32 mic_last_address;
    u16 mic_sampling_data;
    u16 wm_callback_control;
    u16 wm_rssi_pool;
    u8 ctrdg_SetModuleInfoFlag;
    u8 ctrdg_IsExisting;
    u32 component_param;
    OSThreadInfo *threadinfo_mainp;
    OSThreadInfo *threadinfo_subp;
    u16 button_XY;
    u8 touch_panel[4];
    u16 autoloadSync;
    u32 lockIDFlag_mainp[2];
    u32 lockIDFlag_subp[2];
    struct OSLockWord lock_VRAM_C;
    struct OSLockWord lock_VRAM_D;
    struct OSLockWord lock_WRAM_BLOCK0;
    struct OSLockWord lock_WRAM_BLOCK1;
    struct OSLockWord lock_CARD;
    struct OSLockWord lock_CARTRIDGE;
    struct OSLockWord lock_INIT;
    u16 mmem_checker_mainp;
    u16 mmem_checker_subp;
    u8 padding4[2];
    u16 command_area;
}
OSSystemWork;
typedef union
{
    struct
    {
        u32 name;
        u32 time;
    }
    entry;
    struct
    {
        u32 tag;
        u32 time;
    }
    exit;
}
OSFunctionCost;
typedef struct
{
    OSFunctionCost *current;
    OSFunctionCost *limit;
    u16 enable;
    u16 padding;
    OSFunctionCost array[1];
}
OSFunctionCostInfo;
typedef struct
{
    u32 name;
    u32 count;
    u64 time;
}
OSFunctionCostStatistics;
typedef struct
{
    u32 size;
    OSFunctionCostStatistics *limit;
    OSFunctionCostStatistics array[1];
}
OSFunctionCostStatisticsInfo;
void OS_InitFunctionCost(void *buf, u32 size);
int OS_CalcFunctionCostLines(u32 size);
u32 OS_CalcFunctionCostBufferSize(int lines);
BOOL OS_CheckFunctionCostBuffer(void* buf);
extern void OSi_ClearThreadFunctionCostBuffer(OSThread *thread);
static inline void OS_ClearFunctionCostBuffer(void)
{
    OSi_ClearThreadFunctionCostBuffer(((void *)0));
}
BOOL OS_EnableFunctionCost();
BOOL OS_DisableFunctionCost();
BOOL OS_RestoreFunctionCost(BOOL enable);
void OS_InitStatistics(void *statBuf, u32 size);
void OS_CalcThreadStatistics(void *statBuf, OSThread *thread);
static inline void OS_CalcStatistics(void *statBuf)
{
    OS_CalcThreadStatistics(statBuf, ((void *)0));
}
BOOL OS_CheckStatisticsBuffer(void* statBuf);
void OS_DumpStatistics(void *statBuf);
enum
{
    PM_UTIL_DUMMY = 0,
    PM_UTIL_LED_ON,
    PM_UTIL_LED_BLINK_HIGH_SPEED,
    PM_UTIL_LED_BLINK_LOW_SPEED,
    PM_UTIL_LCD1_BACKLIGHT_ON,
    PM_UTIL_LCD1_BACKLIGHT_OFF,
    PM_UTIL_LCD2_BACKLIGHT_ON,
    PM_UTIL_LCD2_BACKLIGHT_OFF,
    PM_UTIL_LCD12_BACKLIGHT_ON,
    PM_UTIL_LCD12_BACKLIGHT_OFF,
    PM_UTIL_SOUND_POWER_ON,
    PM_UTIL_SOUND_POWER_OFF,
    PM_UTIL_SOUND_VOL_CTRL_ON,
    PM_UTIL_SOUND_VOL_CTRL_OFF,
    PM_UTIL_FORCE_POWER_OFF,
    PM_UTIL_FORCE_POWER_ON
};
typedef u32 PMWakeUpTrigger;
typedef u32 PMLogic;
typedef enum
{
    PM_LED_PATTERN_NONE = 0,
    PM_LED_PATTERN_ON = 1,
    PM_LED_PATTERN_BLINK_LOW = 2,
    PM_LED_PATTERN_BLINK_HIGH = 3,
    PM_LED_PATTERN_BLINK1 = 4,
    PM_LED_PATTERN_BLINK2 = 5,
    PM_LED_PATTERN_BLINK3 = 6,
    PM_LED_PATTERN_BLINK4 = 7,
    PM_LED_PATTERN_BLINK5 = 8,
    PM_LED_PATTERN_BLINK6 = 9,
    PM_LED_PATTERN_BLINK8 = 10,
    PM_LED_PATTERN_BLINK10 = 11,
    PM_LED_PATTERN_PATTERN1 = 12,
    PM_LED_PATTERN_PATTERN2 = 13,
    PM_LED_PATTERN_PATTERN3 = 14,
    PM_LED_PATTERN_WIRELESS = 15
}
PMLEDPattern;
typedef enum
{
    PM_LED_NONE = 0,
    PM_LED_ON = 1,
    PM_LED_BLINK_LOW = 2,
    PM_LED_BLINK_HIGH = 3
}
PMLEDStatus;
typedef enum
{
    SND_CHANNEL_0,
    SND_CHANNEL_1,
    SND_CHANNEL_2,
    SND_CHANNEL_3,
    SND_CHANNEL_4,
    SND_CHANNEL_5,
    SND_CHANNEL_6,
    SND_CHANNEL_7,
    SND_CHANNEL_8,
    SND_CHANNEL_9,
    SND_CHANNEL_10,
    SND_CHANNEL_11,
    SND_CHANNEL_12,
    SND_CHANNEL_13,
    SND_CHANNEL_14,
    SND_CHANNEL_15
}
SNDChannelId;
typedef enum
{
    SND_WAVE_FORMAT_PCM8,
    SND_WAVE_FORMAT_PCM16,
    SND_WAVE_FORMAT_ADPCM,
    SND_WAVE_FORMAT_PSG,
    SND_WAVE_FORMAT_NOISE = SND_WAVE_FORMAT_PSG
}
SNDWaveFormat;
typedef enum
{
    SND_CHANNEL_LOOP_MANUAL,
    SND_CHANNEL_LOOP_REPEAT,
    SND_CHANNEL_LOOP_1SHOT
}
SNDChannelLoop;
typedef enum
{
    SND_DUTY_1_8,
    SND_DUTY_2_8,
    SND_DUTY_3_8,
    SND_DUTY_4_8,
    SND_DUTY_5_8,
    SND_DUTY_6_8,
    SND_DUTY_7_8
}
SNDDuty;
typedef enum
{
    SND_CHANNEL_DATASHIFT_NONE,
    SND_CHANNEL_DATASHIFT_1BIT,
    SND_CHANNEL_DATASHIFT_2BIT,
    SND_CHANNEL_DATASHIFT_4BIT
}
SNDChannelDataShift;
static inline void SND_StartChannel(int chNo)
{
    ((void) 0);
    *((REGType8v *)((0x04000000 + 0x403) + ( (chNo) << 4 )))
        |= 0x80;
}
void SND_SetupChannelPcm(int chNo,
                            const void *dataaddr,
                            SNDWaveFormat format,
                            SNDChannelLoop loop,
                            int loopStart,
                            int loopLen, int volume, SNDChannelDataShift shift, int timer, int pan);
void SND_SetupChannelPsg(int chNo,
                            SNDDuty duty,
                            int volume, SNDChannelDataShift shift, int timer, int pan);
void SND_SetupChannelNoise(int chNo, int volume, SNDChannelDataShift shift, int timer, int pan);
void SND_StopChannel(int chNo, s32 flags);
void SND_SetChannelVolume(int chNo, int volume, SNDChannelDataShift shift);
void SND_SetChannelTimer(int chNo, int timer);
void SND_SetChannelPan(int chNo, int pan);
BOOL SND_IsChannelActive(int chNo);
void SND_SetMasterPan(int pan);
u32 SND_GetChannelControl(int chNo);
void SNDi_SetSurroundDecay(int decay);
typedef enum
{
    SND_CAPTURE_0,
    SND_CAPTURE_1
}
SNDCapture;
typedef enum
{
    SND_CAPTURE_FORMAT_PCM16,
    SND_CAPTURE_FORMAT_PCM8
}
SNDCaptureFormat;
typedef enum
{
    SND_CAPTURE_REPEAT_YES,
    SND_CAPTURE_REPEAT_NO
}
SNDCaptureRepeat;
typedef enum
{
    SND_CAPTURE_IN_MIXER,
    SND_CAPTURE_IN_CHANNEL,
    SND_CAPTURE_IN_MIXER_L = SND_CAPTURE_IN_MIXER,
    SND_CAPTURE_IN_MIXER_R = SND_CAPTURE_IN_MIXER,
    SND_CAPTURE_IN_CHANNEL0 = SND_CAPTURE_IN_CHANNEL,
    SND_CAPTURE_IN_CHANNEL2 = SND_CAPTURE_IN_CHANNEL
}
SNDCaptureIn;
typedef enum
{
    SND_CAPTURE_OUT_NORMAL,
    SND_CAPTURE_OUT_CHANNEL_MIX,
    SND_CAPTURE_OUT_CHANNEL0_MIX = SND_CAPTURE_OUT_CHANNEL_MIX,
    SND_CAPTURE_OUT_CHANNEL2_MIX = SND_CAPTURE_OUT_CHANNEL_MIX
}
SNDCaptureOut;
static inline void SND_StartCapture(SNDCapture capture)
{
    REGType8v *reg = (REGType8v *)((0x04000000 + 0x508) + capture);
    *reg |= 0x80;
}
static inline void SND_StartCaptureBoth(void)
{
    (*( REGType16v *) (0x04000000 + 0x508)) |= 0x0080 | 0x8000;
}
static inline void SND_StopCapture(SNDCapture capture)
{
    (*(REGType8v *)((0x04000000 + 0x508) + capture)) = 0;
}
void SND_SetupCapture(SNDCapture capture,
                         SNDCaptureFormat format,
                         void *buffer_addr,
                         int length, BOOL repeat, SNDCaptureIn in, SNDCaptureOut out);
BOOL SND_IsCaptureActive(SNDCapture capture);
