/* arm7boot (Part 2) -- sdk/os_context.c  [NitroSDK SDK CODE (to be LINKED via lib*_sp.a, do not reimplement)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


void OS_InitContext(OSContext *context,uint newpc,uint newsp)

{
  uint uVar1;

  context->dwPc_plus4 = newpc + 4;
  context->dwSp_svc = newsp;
  context->dwSp = newsp - 0x40;
  if ((newpc + 4 & 1) == 0) {
    uVar1 = 0x1f;
  }
  else {
    uVar1 = 0x3f;
  }
  context->dwCpsr = uVar1;
  context->pR[0] = 0;
  context->pR[1] = 0;
  context->pR[2] = 0;
  context->pR[3] = 0;
  context->pR[4] = 0;
  context->pR[5] = 0;
  context->pR[6] = 0;
  context->pR[7] = 0;
  context->pR[8] = 0;
  context->pR[9] = 0;
  context->pR[10] = 0;
  context->pR[0xb] = 0;
  context->pR[0xc] = 0;
  context->dwLr = 0;
  return;
}

/* ---------------------------------------------------------- */

int OS_SaveContext(OSContext *context)

{
  uint uVar1;
  uint in_r3;
  uint unaff_r4;
  uint unaff_r5;
  uint unaff_r6;
  uint unaff_r7;
  uint unaff_r8;
  uint unaff_r9;
  uint unaff_r10;
  uint unaff_r11;
  uint in_r12;
  uint in_lr;
  char in_NG;
  char in_ZR;
  char in_CY;
  char in_OV;
  byte in_Q;

  uVar1 = (uint)(byte)(in_NG << 4 | in_ZR << 3 | in_CY << 2 | in_OV << 1 | in_Q) << 0x1b;
  context->dwCpsr = uVar1;
  context->dwSp_svc = (uint)register0x00000054;
  context->pR[0] = 1;
  context->pR[1] = (uint)context->pR;
  context->pR[2] = uVar1;
  context->pR[3] = in_r3;
  context->pR[4] = unaff_r4;
  context->pR[5] = unaff_r5;
  context->pR[6] = unaff_r6;
  context->pR[7] = unaff_r7;
  context->pR[8] = unaff_r8;
  context->pR[9] = unaff_r9;
  context->pR[10] = unaff_r10;
  context->pR[0xb] = unaff_r11;
  context->pR[0xc] = in_r12;
  context->dwSp = (uint)register0x00000054;
  context->dwLr = in_lr;
  context->dwPc_plus4 = (uint)OSi_SaveContextReturnTrampoline;
  return 0;
}

/* ---------------------------------------------------------- */

void OSi_SaveContextReturnTrampoline(OSThread *thread)

{
                    /* WARNING: Could not recover jumptable at 0x037fe284. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((thread->context).dwLr - 4))
            ((thread->context).pR[0],(thread->context).pR[1],(thread->context).pR[2],
             (thread->context).pR[3]);
  return;
}

