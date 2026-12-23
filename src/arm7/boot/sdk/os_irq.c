/* arm7boot (Part 2) -- sdk/os_irq.c  [NitroSDK SDK CODE (to be LINKED via lib*_sp.a, do not reimplement)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* ARM7 IRQ handler (dispatcher). Installed by arm7_boot_entry at 0x0380FFFC. If IME(0x04000208)==0
   return. pending = IE(0x04000210) & IF(0x04000214); isolates the lowest bit, acknowledges it in IF,
   then calls the handler from the pointer table at DAT_037fd828 (indexed by IRQ number).
    */

void arm7_irq_handler(void)

{
  uint uVar1;
  uint uVar2;

  if (_DAT_04000208 == 0) {
    return;
  }
  uVar2 = _DAT_04000210 & _DAT_04000214;
  if (uVar2 != 0) {
    for (uVar1 = 0; _DAT_04000214 = uVar2 & 1 << (uVar1 & 0xff), _DAT_04000214 == 0;
        uVar1 = uVar1 + 1) {
    }
                    /* WARNING: Could not recover jumptable at 0x037fd824. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(DAT_037fd828 + uVar1 * 4))();
    return;
  }
  return;
}

/* ---------------------------------------------------------- */

uint OS_SetIrqMask(uint intr)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  uint uVar3;

  puVar2 = DAT_037fda5c/*REG_IME*/;
  uVar1 = *DAT_037fda5c;
  *DAT_037fda5c = 0;
  uVar3 = *DAT_037fda60/*REG_IF*/;
  *DAT_037fda60 = intr;
  *puVar2 = uVar1;
  return uVar3;
}

/* ---------------------------------------------------------- */

uint OS_DisableIrqMask(uint intr)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  uint uVar3;

  puVar2 = DAT_037fda88/*REG_IME*/;
  uVar1 = *DAT_037fda88;
  *DAT_037fda88 = 0;
  uVar3 = *DAT_037fda8c/*REG_IE*/;
  *DAT_037fda8c = uVar3 & ~intr;
  *puVar2 = uVar1;
  return uVar3;
}

/* ---------------------------------------------------------- */

/* OS_EnableIrqMask(intr) (NitroSDK os_interrupt.c): IME off (DAT_037fdab4/*REG_IME*/=reg_IME 0x04000208),
   prep=reg_IE (DAT_037fdab8/*REG_IE*/=0x04000210), reg_IE |= intr, IME restore, returns the old IE. */

uint OS_EnableIrqMask(uint intr)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  uint uVar3;

  puVar2 = DAT_037fdab4;
  uVar1 = *DAT_037fdab4;
  *DAT_037fdab4 = 0;
  uVar3 = *DAT_037fdab8;
  *DAT_037fdab8 = uVar3 | intr;
  *puVar2 = uVar1;
  return uVar3;
}

/* ---------------------------------------------------------- */

uint OS_SetIrqMask(uint intr)

{
  undefined2 uVar1;
  undefined2 *puVar2;
  uint uVar3;

  puVar2 = DAT_037fdad8/*REG_IME*/;
  uVar1 = *DAT_037fdad8;
  *DAT_037fdad8 = 0;
  uVar3 = *DAT_037fdadc/*REG_IE*/;
  *DAT_037fdadc = intr;
  *puVar2 = uVar1;
  return uVar3;
}

/* ---------------------------------------------------------- */

/* OS_SetIrqFunction(intrBit, function) (NitroSDK os_interrupt.c): for each set bit
   of intrBit (0..24), registers the handler. DMA (i 8-11) and some sources ->
   OSi_IrqCallbackInfo (DAT_037fdb80, 0xc-byte entries: func/enable/count); otherwise simple table
   OS_IRQTable (DAT_037fdb88). Dispatched by arm7_irq_handler. */

void OS_SetIrqFunction(uint intrBit,void *function)

{
  undefined4 *puVar1;
  int iVar2;

  iVar2 = 0;
  do {
    if ((intrBit & 1) != 0) {
      if ((iVar2 < 8) || (0xb < iVar2)) {
        if ((iVar2 < 3) || (6 < iVar2)) {
          puVar1 = DAT_037fdb84;
          if (iVar2 != 0) {
            *(void **)(DAT_037fdb88 + iVar2 * 4) = function;
            puVar1 = (undefined4 *)0x0;
          }
        }
        else {
          puVar1 = (undefined4 *)(DAT_037fdb80 + (iVar2 + 1) * 0xc);
        }
      }
      else {
        puVar1 = (undefined4 *)(DAT_037fdb80 + (iVar2 + -8) * 0xc);
      }
      if (puVar1 != (undefined4 *)0x0) {
        *puVar1 = function;
        puVar1[2] = 0;
        puVar1[1] = 1;
      }
    }
    intrBit = intrBit >> 1;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x19);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

uint OS_EnableInterrupts(void)

{
  return 0;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

uint OS_DisableInterrupts(void)

{
  return 0;
}

/* ---------------------------------------------------------- */

uint OS_RestoreInterrupts(uint state)

{
  return 0;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

uint OS_DisableInterrupts(void)

{
  return 0;
}

/* ---------------------------------------------------------- */

uint OS_RestoreInterrupts(uint state)

{
  return 0;
}

/* ---------------------------------------------------------- */

/* OS_WaitIrq(BOOL clear, OSIrqMask mask) (NitroSDK os_interrupt.c). Waits until a bit of 'mask' is
   set in OSi_IrqCheckFlag (DAT_037ff1c4, set by arm7_irq_handler). If clear, first clears
   the bits. Loop: while (mask & checkFlag)==0 -> SVC_Halt (SVC_Halt, SWI 6) then
   re-check. Wrapped in OS_DisableInterrupts/RestoreInterrupts. DAT_037ff1c0/*REG_IME*/ = 'irq
   processing' flag. Used by the service loop of arm7_main. */

void OS_WaitIrq(int clear,uint irqFlags)

{
  undefined2 uVar1;
  uint state;

  state = thunk_OS_DisableInterrupts();
  uVar1 = *DAT_037ff1c0;
  *DAT_037ff1c0 = 1;
  if (clear != 0) {
    *DAT_037ff1c4 = *DAT_037ff1c4 & ~irqFlags;
  }
  while ((irqFlags & *DAT_037ff1c4) == 0) {
    SVC_Halt();
    OS_EnableInterrupts();
    thunk_OS_DisableInterrupts();
  }
  *DAT_037ff1c4 = *DAT_037ff1c4 & ~irqFlags;
  *DAT_037ff1c0 = uVar1;
  thunk_OS_RestoreInterrupts(state);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SVC_Halt(void)

{
  software_interrupt(6);
  return;
}
