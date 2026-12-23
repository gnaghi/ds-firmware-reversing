/*
 * os_lock.c  --  Shared-word locks (clean-room reimplementation).
 *
 * Behaviour reference: kameware/docs/spec/05_pxi_shared_memory.md sections 11.1-11.2.
 *  - A lock word is 8 bytes: lock field (u32, 0 = free), owner ID (u16),
 *    extension (u16).
 *  - TryLock: with IRQs disabled, atomic swap (SWP) of the lock ID into the
 *    lock field. Old value 0 = acquired (the optional bus action runs, the
 *    owner ID is written); otherwise the old value is the holder's ID.
 *  - Lock: retries TryLock, waiting 0x1000 BIOS loop iterations between
 *    attempts.
 *  - Unlock: only the owner may unlock (else -2); clears the owner ID, runs
 *    the release action, frees the lock field.
 *  - Lock IDs: ARM7 range 0x80..0xBF, allocated from the shared bitmap at
 *    0x027FFFB8 (bit set = free), set up by the init-lock handshake.
 */

#include "fw_os.h"

/* ARM7 lock-ID allocation bitmap (2 words), shared system area. Word 0
 * covers IDs 0x80..0x9F, word 1 IDs 0xA0..0xBF, most significant bit first.
 * Initial value 0xFFFFFFFF, 0xFFFF0000: the top 16 IDs are reserved. */
#define FW_ARM7_LOCK_ID_BITMAP      ((vu32 *)0x027FFFB8)
#define FW_LOCK_ID_BITMAP_WORD0     0xFFFFFFFFu
#define FW_LOCK_ID_BITMAP_WORD1     0xFFFF0000u
#define FW_LOCK_ID_ERROR            (-1)

#define FW_LOCK_RETRY_WAIT_LOOPS    0x1000

/* ======================================================================== */
/* OSi_WaitByLoop  --  Original @ 0x037FDC40 (named boot_SpinWaitDispatch)   */
/* Wait between two lock attempts.                                           */
/* ======================================================================== */

static void OSi_WaitByLoop(void)
{
    SVC_WaitByLoop(FW_LOCK_RETRY_WAIT_LOOPS);
}

/* ======================================================================== */
/* Lock / unlock  --  Originals: OSi_DoTryLockByWord @ 0x037FDC80,           */
/* OSi_DoLockByWord @ 0x037FDD94, OSi_DoUnlockByWord @ 0x037FDD30            */
/* ======================================================================== */

int OS_TryLockByWord(u16 lockId, OSLockWord *lockp, void (*ctrlFn)(void))
{
    OSIntrMode state = OS_DisableInterrupts();
    u32 previousHolder = OSi_AtomicSwap32(lockId, &lockp->lock);

    if (previousHolder == 0) {
        if (ctrlFn != NULL)
            ctrlFn();
        lockp->ownerId = lockId;
    }
    OS_RestoreInterrupts(state);
    return (int)previousHolder;
}

int OS_LockByWord(u16 lockId, OSLockWord *lockp, void (*ctrlFn)(void))
{
    while (OS_TryLockByWord(lockId, lockp, ctrlFn) > 0)
        OSi_WaitByLoop();
    return 0;
}

int OS_UnlockByWord(u16 lockId, OSLockWord *lockp, void (*ctrlFn)(void))
{
    OSIntrMode state;

    if (lockp->ownerId != lockId)
        return -2;

    state = OS_DisableInterrupts();
    lockp->ownerId = 0;
    if (ctrlFn != NULL)
        ctrlFn();
    lockp->lock = 0;
    OS_RestoreInterrupts(state);
    return 0;
}

/* ======================================================================== */
/* OS_LockCard / OS_UnlockCard  --  Originals @ 0x037FDC58 / 0x037FDC6C      */
/* Card bus lock word 0x027FFFE0. The bus-ownership actions only exist on    */
/* the ARM9 side; the ARM7 lock has no register effect.                      */
/* ======================================================================== */

int OS_LockCard(u16 lockId)
{
    return OS_LockByWord(lockId, OS_LOCK_WORD_CARD, NULL);
}

int OS_UnlockCard(u16 lockId)
{
    return OS_UnlockByWord(lockId, OS_LOCK_WORD_CARD, NULL);
}

/* ======================================================================== */
/* OS_InitLock  --  Original @ 0x037FDDC0 (named boot_InitMsgQueueOnce)      */
/* ARM7 half of the init-lock handshake (spec 05 section 11.1):              */
/*   write 0 to the extension field; wait until the ARM9 owns the init lock  */
/*   with ID 0x7F; set up the ARM7 lock-ID bitmap; write 0xBF to the         */
/*   extension field.                                                        */
/* ======================================================================== */

void OS_InitLock(void)
{
    static BOOL sLockInited;
    volatile OSLockWord *initLock = OS_LOCK_WORD_INIT;

    if (sLockInited)
        return;
    sLockInited = TRUE;

    initLock->extension = 0;
    while (initLock->ownerId != OS_LOCK_ID_INIT_ARM9_KEPT)
        OSi_WaitByLoop();

    FW_ARM7_LOCK_ID_BITMAP[0] = FW_LOCK_ID_BITMAP_WORD0;
    FW_ARM7_LOCK_ID_BITMAP[1] = FW_LOCK_ID_BITMAP_WORD1;

    initLock->extension = OS_LOCK_ID_INIT_ARM7_DONE;
}

/* ======================================================================== */
/* OS_GetLockID  --  Original @ 0x037FDBA8 (named OSi_AllocFromBitmap64)     */
/* Takes the first free ID (most significant bit first) of the shared ARM7   */
/* bitmap. Returns the ID (0x80..0xAF), or FW_LOCK_ID_ERROR if none is free. */
/* ======================================================================== */

int OS_GetLockID(void)
{
    OSIntrMode state = OS_DisableInterrupts();
    int wordIndex;

    for (wordIndex = 0; wordIndex < 2; wordIndex++) {
        u32 freeBits = FW_ARM7_LOCK_ID_BITMAP[wordIndex];
        int bitFromTop;

        for (bitFromTop = 0; bitFromTop < 32; bitFromTop++) {
            u32 bit = 0x80000000u >> bitFromTop;

            if (freeBits & bit) {
                FW_ARM7_LOCK_ID_BITMAP[wordIndex] = freeBits & ~bit;
                OS_RestoreInterrupts(state);
                return OS_LOCK_ID_ARM7_FIRST + wordIndex * 32 + bitFromTop;
            }
        }
    }
    OS_RestoreInterrupts(state);
    return FW_LOCK_ID_ERROR;
}
