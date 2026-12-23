/* arm7boot (Part 2) -- sdk/svc.c  [NitroSDK SDK CODE (to be LINKED via lib*_sp.a, do not reimplement)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


void SVC_WaitByLoop(int count)

{
  software_interrupt(3);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SVC_Sleep(void)

{
  software_interrupt(7);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SVC_ResetSoundBias(void)

{
  software_interrupt(8);
  return;
}

/* ---------------------------------------------------------- */

void SVC_CpuSet(void *srcp,void *destp,uint dmaCntData)

{
  software_interrupt(0xb);
  return;
}

/* ---------------------------------------------------------- */

void SVC_GetPitchTable(void)

{
  software_interrupt(0x1b);
  return;
}

/* ---------------------------------------------------------- */

short SVC_GetVolumeTable(int index)

{
  software_interrupt(0x1c);
  return (short)index;
}

