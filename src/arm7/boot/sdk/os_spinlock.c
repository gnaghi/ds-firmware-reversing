/* arm7boot (Part 2) -- sdk/os_spinlock.c  [NitroSDK SDK CODE (to be LINKED via lib*_sp.a, do not reimplement)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


int OSi_DoTryLockByWord(ushort lockID,uint *lockp,void *ctrlFuncp,int noEffect)

{
  uint uVar1;
  uint local_20;

  if (noEffect == 0) {
    local_20 = thunk_OS_DisableInterrupts();
  }
  else {
    local_20 = OS_DisableInterrupts();
  }
  uVar1 = OSi_AtomicSwap32((uint)lockID,lockp);
  if (uVar1 == 0) {
    if (ctrlFuncp != (void *)0x0) {
      _call_via_r4();
    }
    *(ushort *)(lockp + 1) = lockID;
  }
  if (noEffect == 0) {
    thunk_OS_RestoreInterrupts(local_20);
  }
  else {
    OS_RestoreInterrupts(local_20);
  }
  return uVar1;
}

/* ---------------------------------------------------------- */

int OS_UnlockByWord(ushort lockID,uint *lockp,void *ctrlFuncp)

{
  int iVar1;

  iVar1 = OSi_DoUnlockByWord(lockID,lockp,ctrlFuncp,0);
  return iVar1;
}

/* ---------------------------------------------------------- */

int OSi_DoUnlockByWord(ushort lockID,uint *lockp,void *ctrlFuncp,int noEffect)

{
  int iVar1;
  uint state;

  if (lockID == (ushort)lockp[1]) {
    if (noEffect == 0) {
      state = thunk_OS_DisableInterrupts();
    }
    else {
      state = OS_DisableInterrupts();
    }
    *(undefined2 *)(lockp + 1) = 0;
    if (ctrlFuncp != (void *)0x0) {
      _call_via_r4();
    }
    *lockp = 0;
    if (noEffect == 0) {
      thunk_OS_RestoreInterrupts(state);
    }
    else {
      OS_RestoreInterrupts(state);
    }
    iVar1 = 0;
  }
  else {
    iVar1 = -2;
  }
  return iVar1;
}

/* ---------------------------------------------------------- */

int OS_LockByWord(ushort lockID,uint *lockp,void *ctrlFuncp)

{
  uint uVar1;

  uVar1 = (uint)lockID;
  OSi_DoLockByWord(lockID,lockp,ctrlFuncp,0);
  return uVar1;
}

/* ---------------------------------------------------------- */

void OSi_DoLockByWord(ushort lockID,uint *lockp,void *ctrlFuncp,int noEffect)

{
  int iVar1;

  while (iVar1 = OSi_DoTryLockByWord(lockID,lockp,ctrlFuncp,noEffect), 0 < iVar1) {
    boot_SpinWaitDispatch();
  }
  return;
}

/* ---------------------------------------------------------- */

void OSi_UnlockAllMutex(OSThread *thread)

{
  OSMutex *queue;

  while ((thread->link).pPrev != (undefined *)0x0) {
    queue = OSi_DequeueHead(thread);
    queue->pThread = (OSThread *)0x0;
    (queue->queue).pTail = (undefined *)0x0;
    OS_WakeupThread(&queue->queue);
  }
  return;
}

/* ---------------------------------------------------------- */

void Nvram_LockDevice(uint command)

{
  OSThreadQueue *queue;
  int *piVar1;
  uint state;

  piVar1 = DAT_03802f78;
  queue = DAT_03802f74;
  while (state = thunk_OS_DisableInterrupts(), *piVar1 != 0) {
    thunk_OS_RestoreInterrupts(state);
    OS_SleepThread(queue);
  }
  Spi_SetDeviceBusy(4);
  *(uint *)(DAT_03802f7c + 0x5c) = command;
  thunk_OS_RestoreInterrupts(state);
  return;
}
