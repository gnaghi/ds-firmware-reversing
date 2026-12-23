/* arm7boot (Part 2) -- sdk/os_misc.c  [NitroSDK SDK CODE (to be LINKED via lib*_sp.a, do not reimplement)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int OSi_SearchFreeEntry(void)

{
  int iVar1;

  iVar1 = 0;
  while( true ) {
    if (0xf < iVar1) {
      return -1;
    }
    if (*(int *)(DAT_037fe1c0 + iVar1 * 4 + 0x14) == 0) break;
    iVar1 = iVar1 + 1;
  }
  return iVar1;
}

/* ---------------------------------------------------------- */

void OS_SetArenaHi(int id,void *newHi)

{
  *(void **)(id * 4 + DAT_037fe4b8) = newHi;
  return;
}

/* ---------------------------------------------------------- */

void OS_SetArenaLo(int id,void *newLo)

{
  *(void **)(id * 4 + DAT_037fe4c4) = newLo;
  return;
}

/* ---------------------------------------------------------- */

void * OS_GetInitArenaHi(int id)

{
  void *pvVar1;

  if (id == 1) {
    return DAT_037fe4f8;
  }
  if (id == 7) {
    pvVar1 = DAT_037fe4fc;
    if (DAT_037fe500 < DAT_037fe4fc) {
      return DAT_037fe500;
    }
  }
  else if (id == 8) {
    pvVar1 = DAT_037fe500;
    if (DAT_037fe500 < DAT_037fe4fc) {
      return DAT_037fe4fc;
    }
  }
  else {
    pvVar1 = (void *)0x0;
  }
  return pvVar1;
}

/* ---------------------------------------------------------- */

void * OS_GetInitArenaLo(int id)

{
  if (id == 1) {
    return DAT_037fe53c;
  }
  if (id == 7) {
    return DAT_037fe540;
  }
  if (id != 8) {
    return (void *)0x0;
  }
  if (DAT_037fe54c == 0) {
    return DAT_037fe540;
  }
  if (DAT_037fe54c < 0) {
    return (void *)((int)DAT_037fe540 - DAT_037fe54c);
  }
  return (void *)((DAT_037fe548 - DAT_037fe544) - DAT_037fe54c);
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void OS_InitArena(void)

{
  if (*DAT_037fe590 == 0) {
    *DAT_037fe590 = 1;
    OS_InitArenaHiAndLo(1);
    OS_InitArenaHiAndLo(7);
    OS_InitArenaHiAndLo(8);
  }
  return;
}

/* ---------------------------------------------------------- */

void OS_InitArenaHiAndLo(int id)

{
  void *pvVar1;

  pvVar1 = OS_GetInitArenaLo(id);
  OS_SetArenaLo(id,pvVar1);
  pvVar1 = OS_GetInitArenaHi(id);
  OS_SetArenaHi(id,pvVar1);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

uint OS_GetProcMode(void)

{
  return 0;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void OS_Terminate(void)

{
  do {
    thunk_OS_DisableInterrupts();
    SVC_Halt();
  } while( true );
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

uint OSi_AtomicSwap32(uint value,uint *ptr)

{
  uint uVar1;

  uVar1 = *ptr;
  *ptr = value;
  return uVar1;
}

/* ---------------------------------------------------------- */

void OSi_CpuClear32_Unrolled(undefined4 *param_1,int param_2)

{
  for (; (int)param_1 < param_2; param_1 = param_1 + 8) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
  }
  return;
}
