/* arm7boot (Part 2) -- sdk/os_alloc.c  [NitroSDK SDK CODE (to be LINKED via lib*_sp.a, do not reimplement)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int OSi_AllocFromBitmap64(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint *puVar4;

  uVar3 = 0;
  uVar1 = 0x80000000;
  while (((*DAT_037fdc38 & uVar1) == 0 && (uVar3 = uVar3 + 1, uVar3 != 0x20))) {
    uVar1 = uVar1 >> 1;
  }
  if (uVar3 == 0x20) {
    puVar4 = DAT_037fdc38 + 1;
    uVar3 = 0;
    uVar1 = 0x80000000;
    while (((*puVar4 & uVar1) == 0 && (uVar3 = uVar3 + 1, uVar3 != 0x20))) {
      uVar1 = uVar1 >> 1;
    }
    if (uVar3 == 0x20) {
      return DAT_037fdc3c;
    }
    iVar2 = 0xa0;
  }
  else {
    iVar2 = 0x80;
    puVar4 = DAT_037fdc38;
  }
  *puVar4 = *puVar4 & ~(0x80000000U >> (uVar3 & 0xff));
  return iVar2 + uVar3;
}

/* ---------------------------------------------------------- */

int OS_CreateHeap(int id,void *start,void *end)

{
  uint state;
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  undefined4 *puVar5;

  state = thunk_OS_DisableInterrupts();
  iVar2 = *(int *)(DAT_037fe628 + id * 4);
  puVar5 = (undefined4 *)((int)start + 0x1fU & 0xffffffe0);
  iVar4 = 0;
  while( true ) {
    if (*(int *)(iVar2 + 4) <= iVar4) {
      thunk_OS_RestoreInterrupts(state);
      return -1;
    }
    iVar1 = *(int *)(iVar2 + 0x10);
    piVar3 = (int *)(iVar1 + iVar4 * 0xc);
    if (*(int *)(iVar1 + iVar4 * 0xc) < 0) break;
    iVar4 = iVar4 + 1;
  }
  *piVar3 = ((uint)end & 0xffffffe0) - (int)puVar5;
  *puVar5 = 0;
  puVar5[1] = 0;
  puVar5[2] = *piVar3;
  piVar3[1] = (int)puVar5;
  piVar3[2] = 0;
  thunk_OS_RestoreInterrupts(state);
  return iVar4;
}

/* ---------------------------------------------------------- */

undefined4 OS_InitAlloc(int param_1,undefined4 *param_2,uint param_3,int param_4)

{
  uint state;
  int iVar1;
  int iVar2;

  state = thunk_OS_DisableInterrupts();
  *(undefined4 **)(DAT_037fe6a4 + param_1 * 4) = param_2;
  param_2[4] = param_2 + 5;
  param_2[1] = param_4;
  for (iVar1 = 0; iVar1 < (int)param_2[1]; iVar1 = iVar1 + 1) {
    iVar2 = param_2[4] + iVar1 * 0xc;
    *(undefined4 *)(param_2[4] + iVar1 * 0xc) = 0xffffffff;
    *(undefined4 *)(iVar2 + 8) = 0;
    *(undefined4 *)(iVar2 + 4) = *(undefined4 *)(iVar2 + 8);
  }
  *param_2 = 0xffffffff;
  param_2[2] = param_2[4] + param_4 * 0xc + 0x1fU & 0xffffffe0;
  param_2[3] = param_3 & 0xffffffe0;
  thunk_OS_RestoreInterrupts(state);
  return param_2[2];
}

/* ---------------------------------------------------------- */

int OS_SetCurrentHeap(int id,int heap)

{
  uint state;
  int *piVar1;
  int iVar2;

  state = thunk_OS_DisableInterrupts();
  piVar1 = *(int **)(DAT_037fe6cc + id * 4);
  iVar2 = *piVar1;
  *piVar1 = heap;
  thunk_OS_RestoreInterrupts(state);
  return iVar2;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void OS_FreeToHeap(int id,int heap,void *ptr)

{
  uint state;
  int *piVar1;
  undefined4 uVar2;
  Cell *pCVar3;
  int iVar4;

  state = thunk_OS_DisableInterrupts();
  piVar1 = *(int **)(DAT_037fe718 + id * 4);
  if (heap < 0) {
    heap = *piVar1;
  }
  iVar4 = piVar1[4] + heap * 0xc;
  uVar2 = OSi_DLExtract(*(undefined4 *)(iVar4 + 8),(Cell *)((int)ptr + -0x20));
  *(undefined4 *)(iVar4 + 8) = uVar2;
  pCVar3 = OSi_DLInsert(*(Cell **)(iVar4 + 4),(Cell *)((int)ptr + -0x20));
  *(Cell **)(iVar4 + 4) = pCVar3;
  thunk_OS_RestoreInterrupts(state);
  return;
}

/* ---------------------------------------------------------- */

void * OS_AllocFromHeap(int id,int heap,uint size)

{
  uint state;
  undefined4 *puVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  int iVar6;

  state = thunk_OS_DisableInterrupts();
  piVar3 = *(int **)(DAT_037fe7c4 + id * 4);
  if (piVar3 == (int *)0x0) {
    thunk_OS_RestoreInterrupts(state);
    puVar1 = (undefined4 *)0x0;
  }
  else {
    if (heap < 0) {
      heap = *piVar3;
    }
    iVar6 = piVar3[4] + heap * 0xc;
    uVar5 = size + 0x3f & 0xffffffe0;
    for (puVar1 = *(undefined4 **)(iVar6 + 4);
        (puVar1 != (undefined4 *)0x0 && ((int)puVar1[2] < (int)uVar5));
        puVar1 = (undefined4 *)puVar1[1]) {
    }
    if (puVar1 == (undefined4 *)0x0) {
      thunk_OS_RestoreInterrupts(state);
      puVar1 = (undefined4 *)0x0;
    }
    else {
      iVar4 = puVar1[2];
      if (iVar4 - uVar5 < 0x40) {
        uVar2 = OSi_DLExtract(*(undefined4 **)(iVar6 + 4),puVar1);
        *(undefined4 *)(iVar6 + 4) = uVar2;
      }
      else {
        puVar1[2] = uVar5;
        piVar3 = (int *)((int)puVar1 + uVar5);
        piVar3[2] = iVar4 - uVar5;
        *(undefined4 *)((int)puVar1 + uVar5) = *puVar1;
        piVar3[1] = puVar1[1];
        if ((int *)piVar3[1] != (int *)0x0) {
          *(int *)piVar3[1] = (int)piVar3;
        }
        if (*piVar3 == 0) {
          *(int **)(iVar6 + 4) = piVar3;
        }
        else {
          *(int **)(*piVar3 + 4) = piVar3;
        }
      }
      uVar2 = OSi_DLAddFront(*(undefined4 *)(iVar6 + 8),puVar1);
      *(undefined4 *)(iVar6 + 8) = uVar2;
      thunk_OS_RestoreInterrupts(state);
      puVar1 = puVar1 + 8;
    }
  }
  return puVar1;
}

/* ---------------------------------------------------------- */

Cell * OSi_DLInsert(Cell *list,Cell *cell)

{
  Cell *pCVar1;
  Cell *pCVar2;
  Cell *pCVar3;

  pCVar1 = list;
  pCVar3 = (Cell *)0x0;
  while ((pCVar2 = pCVar1, pCVar2 != (Cell *)0x0 && (pCVar2 < cell))) {
    pCVar3 = pCVar2;
    pCVar1 = (Cell *)pCVar2->pNext;
  }
  cell->pNext = (undefined *)pCVar2;
  cell->pPrev = (undefined *)pCVar3;
  if (pCVar2 != (Cell *)0x0) {
    pCVar2->pPrev = (undefined *)cell;
    if ((Cell *)((int)&cell->pPrev + cell->nSize) == pCVar2) {
      cell->nSize = cell->nSize + pCVar2->nSize;
      pCVar2 = (Cell *)pCVar2->pNext;
      cell->pNext = (undefined *)pCVar2;
      if (pCVar2 != (Cell *)0x0) {
        pCVar2->pPrev = (undefined *)cell;
      }
    }
  }
  pCVar1 = cell;
  if (pCVar3 != (Cell *)0x0) {
    pCVar3->pNext = (undefined *)cell;
    pCVar1 = list;
    if ((Cell *)((int)&pCVar3->pPrev + pCVar3->nSize) == cell) {
      pCVar3->nSize = pCVar3->nSize + cell->nSize;
      pCVar3->pNext = (undefined *)pCVar2;
      if (pCVar2 != (Cell *)0x0) {
        pCVar2->pPrev = (undefined *)pCVar3;
      }
    }
  }
  return pCVar1;
}

/* ---------------------------------------------------------- */

int OSi_DLExtract(int param_1,int *param_2)

{
  if ((int *)param_2[1] != (int *)0x0) {
    *(int *)param_2[1] = *param_2;
  }
  if (*param_2 == 0) {
    return param_2[1];
  }
  *(int *)(*param_2 + 4) = param_2[1];
  return param_1;
}

/* ---------------------------------------------------------- */

undefined4 * OSi_DLAddFront(undefined4 *param_1,undefined4 *param_2)

{
  param_2[1] = param_1;
  *param_2 = 0;
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = param_2;
  }
  return param_2;
}
