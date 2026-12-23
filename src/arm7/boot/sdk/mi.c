/* arm7boot (Part 2) -- sdk/mi.c  [NitroSDK SDK CODE (to be LINKED via lib*_sp.a, do not reimplement)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


void MIi_StopDmaChannel(uint dmaNo)

{
  uint state;
  ushort *puVar1;

  state = thunk_OS_DisableInterrupts();
  puVar1 = (ushort *)((dmaNo * 6 + 5) * 2 + DAT_037ff218/*REG_DMA0SAD*/);
  *puVar1 = *puVar1 & (ushort)DAT_037ff21c;
  *puVar1 = *puVar1 & (ushort)DAT_037ff220;
  thunk_OS_RestoreInterrupts(state);
  return;
}

/* ---------------------------------------------------------- */

void MIi_CpuClear16(ushort data,void *destp,uint size)

{
  int iVar1;

  for (iVar1 = 0; iVar1 < (int)size; iVar1 = iVar1 + 2) {
    *(ushort *)((int)destp + iVar1) = data;
  }
  return;
}

/* ---------------------------------------------------------- */

void MIi_CpuClear32(uint data,void *destp,uint size)

{
  int iVar1;

  iVar1 = (int)destp + size;
  for (; (int)destp < iVar1; destp = (void *)((int)destp + 4)) {
    *(uint *)destp = data;
  }
  return;
}

/* ---------------------------------------------------------- */

void MIi_CpuCopy32(void *srcp,void *destp,uint size)

{
  undefined4 uVar1;
  int iVar2;

  iVar2 = (int)destp + size;
  for (; (int)destp < iVar2; destp = (void *)((int)destp + 4)) {
    uVar1 = *(undefined4 *)srcp;
    srcp = (void *)((int)srcp + 4);
    *(undefined4 *)destp = uVar1;
  }
  return;
}

/* ---------------------------------------------------------- */

void MI_CpuFill8(void *dest,uchar data,uint size)

{
  int iVar1;

  for (iVar1 = 0; iVar1 < (int)size; iVar1 = iVar1 + 1) {
    *(uchar *)((int)dest + iVar1) = data;
  }
  return;
}
