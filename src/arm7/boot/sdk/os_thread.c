/* arm7boot (Part 2) -- sdk/os_thread.c  [NitroSDK SDK CODE (to be LINKED via lib*_sp.a, do not reimplement)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


void * OS_SetSwitchThreadCallback(void *callback)

{
  uint state;
  void *pvVar1;

  state = thunk_OS_DisableInterrupts();
  pvVar1 = *(void **)(DAT_037fde30 + 0x10);
  *(void **)(DAT_037fde30 + 0x10) = callback;
  thunk_OS_RestoreInterrupts(state);
  return pvVar1;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void OSi_RescheduleThread(void)

{
  undefined2 *puVar1;
  uint uVar2;
  OSThread *thread;
  int iVar3;
  OSThread *context;

  puVar1 = DAT_037fde98;
  if ((DAT_037fde98[2] == 0) && (uVar2 = OS_GetProcMode(), uVar2 != 0x12)) {
    context = *(OSThread **)*DAT_037fde9c;
    thread = OS_SelectThread();
    if ((context != thread) &&
       ((thread != (OSThread *)0x0 && (iVar3 = OS_SaveContext(&context->context), iVar3 == 0)))) {
      if (*DAT_037fdea0 != 0) {
        _call_via_r2();
      }
      if (*(int *)(puVar1 + 8) != 0) {
        _call_via_r2();
      }
      *(OSThread **)(DAT_037fde98 + 4) = thread;
      OSi_SaveContextReturnTrampoline(thread);
    }
  }
  else {
    *puVar1 = 1;
  }
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

OSThread * OS_SelectThread(void)

{
  OSThread *pOVar1;

  for (pOVar1 = *(OSThread **)(DAT_037fdedc + 0xc);
      (pOVar1 != (OSThread *)0x0 && (pOVar1->state != OS_THREAD_STATE_READY));
      pOVar1 = (OSThread *)pOVar1->pNext) {
  }
  return pOVar1;
}

/* ---------------------------------------------------------- */

void OS_WakeupThreadDirect(OSThread *thread)

{
  uint state;

  state = thunk_OS_DisableInterrupts();
  thread->state = OS_THREAD_STATE_READY;
  OSi_RescheduleThread();
  thunk_OS_RestoreInterrupts(state);
  return;
}

/* ---------------------------------------------------------- */

void OS_WakeupThread(OSThreadQueue *queue)

{
  ushort uVar1;
  uint state;
  int iVar2;

  state = thunk_OS_DisableInterrupts();
  uVar1 = *(ushort *)&queue->pHead;
  if (uVar1 != 0) {
    for (iVar2 = *(int *)(DAT_037fdf48 + 0xc); iVar2 != 0; iVar2 = *(int *)(iVar2 + 0x4c)) {
      if (((uint)uVar1 & 1 << (*(uint *)(iVar2 + 0x50) & 0xff)) != 0) {
        *(undefined4 *)(iVar2 + 0x48) = 1;
      }
    }
    *(undefined2 *)&queue->pHead = 0;
    OSi_RescheduleThread();
  }
  thunk_OS_RestoreInterrupts(state);
  return;
}

/* ---------------------------------------------------------- */

void OS_SleepThread(OSThreadQueue *queue)

{
  uint state;
  int iVar1;

  state = thunk_OS_DisableInterrupts();
  iVar1 = *(int *)*DAT_037fdf88;
  if (queue != (OSThreadQueue *)0x0) {
    *(ushort *)&queue->pHead =
         *(ushort *)&queue->pHead | (ushort)(1 << (*(uint *)(iVar1 + 0x50) & 0xff));
  }
  *(undefined4 *)(iVar1 + 0x48) = 0;
  OSi_RescheduleThread();
  thunk_OS_RestoreInterrupts(state);
  return;
}

/* ---------------------------------------------------------- */

/* OS_CreateThread(OSThread* thread, void(*func)(void*), void* arg, void* stack, u32 stackSize, u32
   prio). Confirmed by exact match with NitroSDK os_thread.c. OSThread layout: +0x48=state,
   +0x50=id, +0x54=priority, +0x68=stackTop, +0x6c=stackBottom, +0x70=stackWarningOffset. Globals:
   DAT_037fe054=OSi_ThreadInfo.entry[], DAT_037fe058=STACK_CHECKNUM_BOTTOM. Helpers :
   OSi_SearchFreeEntry (free slot, <0 if full), OSi_InsertThreadToList. Inside a critical section
   OS_DisableInterrupts/RestoreInterrupts. */

void OS_CreateThread(OSThread *thread,void *func,void *arg,void *stack,uint stackSize,uint prio)

{
  uint state;
  uint uVar1;

  state = thunk_OS_DisableInterrupts();
  uVar1 = OSi_SearchFreeEntry();
  if ((int)uVar1 < 0) {
    thunk_OS_RestoreInterrupts(state);
  }
  else {
    thread->dwPriority = prio;
    thread->dwId = uVar1;
    thread->state = OS_THREAD_STATE_WAITING;
    *(OSThread **)(DAT_037fe054 + uVar1 * 4) = thread;
    OSi_InsertThreadToList(thread);
    thread->dwStackBottom = (uint)stack;
    thread->dwStackTop = (int)stack - stackSize;
    thread->dwStackWarningOffset = 0;
    *(undefined4 *)(thread->dwStackBottom - 4) = DAT_037fe058;
    *(undefined4 *)thread->dwStackTop = DAT_037fe05c;
    OS_InitContext(&thread->context,(uint)func,(int)stack - 4);
    (thread->context).pR[0] = (uint)arg;
    (thread->context).dwLr = DAT_037fe060;
    MIi_CpuClear32(0,(void *)(((int)stack - stackSize) + 4),stackSize - 8);
    thread->pQueue = (OSThreadQueue *)0x0;
    (thread->link).pPrev = (undefined *)0x0;
    (thread->link).pNext = (undefined *)0x0;
    thunk_OS_RestoreInterrupts(state);
  }
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* thread_system_init (singleton via DAT_037fe108): initializes the scheduler. Builds the TCB of the
   initial/idle thread (stack +0x68/+0x6c, state, priority +0x54=0x10), initializes the thread
   list (head DAT_037fe138, 0x10 slots). Called by arm7_init_subsystems. */

void OS_InitThread(void)

{
  undefined2 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;

  if (*DAT_037fe108 == 0) {
    *DAT_037fe108 = 1;
    puVar1 = DAT_037fe10c;
    iVar3 = 0;
    do {
      *(undefined4 *)(puVar1 + iVar3 * 2 + 10) = 0;
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0x10);
    *DAT_037fe114 = DAT_037fe110;
    iVar3 = DAT_037fe118;
    *(undefined4 *)(DAT_037fe118 + 0x54) = 0x10;
    *(undefined4 *)(iVar3 + 0x50) = 0;
    *(undefined4 *)(iVar3 + 0x48) = 1;
    *(undefined4 *)(iVar3 + 0x4c) = 0;
    *(undefined4 *)(iVar3 + 0x58) = 0;
    *(int *)(puVar1 + 10) = iVar3;
    *(int *)(puVar1 + 6) = iVar3;
    *(int *)(puVar1 + 4) = iVar3;
    iVar3 = DAT_037fe118;
    iVar4 = DAT_037fe120;
    if (DAT_037fe11c != 0) {
      iVar4 = (DAT_037fe128 - DAT_037fe124) - DAT_037fe11c;
    }
    iVar2 = DAT_037fe128 - DAT_037fe124;
    *(int *)(DAT_037fe118 + 0x6c) = iVar2;
    *(int *)(iVar3 + 0x68) = iVar4;
    *(undefined4 *)(iVar3 + 0x70) = 0;
    *(undefined4 *)(iVar2 + -4) = DAT_037fe12c;
    **(undefined4 **)(iVar3 + 0x68) = DAT_037fe130;
    *(undefined2 *)(DAT_037fe134 + 0x34) = 0;
    puVar1 = DAT_037fe10c;
    DAT_037fe10c[1] = 0x10;
    *puVar1 = 0;
    puVar1[2] = 0;
    *DAT_037fe138 = puVar1;
    OS_SetSwitchThreadCallback((void *)0x0);
  }
  return;
}

/* ---------------------------------------------------------- */

void OSi_RemoveThreadFromList(OSThread *thread)

{
  OSThread *pOVar1;
  OSThread *pOVar2;

  pOVar1 = (OSThread *)0x0;
  for (pOVar2 = *(OSThread **)(DAT_037fe164 + 0xc);
      (pOVar2 != (OSThread *)0x0 && (pOVar2 != thread)); pOVar2 = (OSThread *)pOVar2->pNext) {
    pOVar1 = pOVar2;
  }
  if (pOVar1 == (OSThread *)0x0) {
    *(undefined **)(DAT_037fe164 + 0xc) = thread->pNext;
    return;
  }
  pOVar1->pNext = thread->pNext;
  return;
}

/* ---------------------------------------------------------- */

void OSi_InsertThreadToList(OSThread *thread)

{
  undefined *puVar1;
  undefined *puVar2;

  puVar1 = (undefined *)0x0;
  for (puVar2 = *(undefined **)(DAT_037fe1a0 + 0xc);
      (puVar2 != (undefined *)0x0 && (*(uint *)(puVar2 + 0x54) < thread->dwPriority));
      puVar2 = *(undefined **)(puVar2 + 0x4c)) {
    puVar1 = puVar2;
  }
  if (puVar1 == (undefined *)0x0) {
    thread->pNext = *(undefined **)(DAT_037fe1a0 + 0xc);
    *(OSThread **)(DAT_037fe1a0 + 0xc) = thread;
  }
  else {
    thread->pNext = *(undefined **)(puVar1 + 0x4c);
    *(OSThread **)(puVar1 + 0x4c) = thread;
  }
  return;
}
