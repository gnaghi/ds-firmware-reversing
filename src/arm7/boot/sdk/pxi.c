/* arm7boot (Part 2) -- sdk/pxi.c  [NitroSDK SDK CODE (to be LINKED via lib*_sp.a, do not reimplement)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


void PxiFifoCallback(uint tag,uint data,uint err)

{
  uint state;

  state = thunk_OS_DisableInterrupts();
  if (data < DAT_03801b64) {
    if (data == 0) {
      SndAlarmCallback();
    }
  }
  else {
    OS_SendMessage(DAT_03801b68,(void *)data,0);
  }
  thunk_OS_RestoreInterrupts(state);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void PXIi_HandlerRecvFifoNotEmpty(void)

{
  ushort *puVar1;
  int iVar2;
  uint uVar3;
  undefined4 local_18;

  puVar1 = DAT_03801f14/*REG_IPCFIFOCNT*/;
  while( true ) {
    if ((*puVar1 & DAT_03801f18) == 0) {
      uVar3 = thunk_OS_DisableInterrupts();
      if ((*puVar1 & DAT_03801f20) == 0) {
        local_18 = *DAT_03801f24/*REG_IPCFIFORECV*/;
        thunk_OS_RestoreInterrupts(uVar3);
        iVar2 = 0;
      }
      else {
        thunk_OS_RestoreInterrupts(uVar3);
        iVar2 = -4;
      }
    }
    else {
      *puVar1 = *puVar1 | (ushort)DAT_03801f1c;
      iVar2 = -3;
    }
    if (iVar2 == -4) break;
    if (iVar2 != -3) {
      if ((local_18 & 0x1f) != 0) {
        if (*(int *)(DAT_03801f28 + (local_18 & 0x1f) * 4) == 0) {
          if ((local_18 & 0x3f) >> 5 == 0) {
            local_18 = local_18 | 0x20;
            if ((*puVar1 & DAT_03801f18) == 0) {
              uVar3 = thunk_OS_DisableInterrupts();
              if ((*puVar1 & 2) == 0) {
                *DAT_03801f2c/*REG_IPCFIFOSEND*/ = local_18;
                thunk_OS_RestoreInterrupts(uVar3);
              }
              else {
                thunk_OS_RestoreInterrupts(uVar3);
              }
            }
            else {
              *puVar1 = *puVar1 | (ushort)DAT_03801f1c;
            }
          }
        }
        else {
          _call_via_r3();
        }
      }
    }
  }
  return;
}

/* ---------------------------------------------------------- */

int PXI_SendWordByFifo(int fifotag,uint data,uint err)

{
  int iVar1;
  uint state;
  uint uVar2;

  uVar2 = data & DAT_03801fa4;
  if ((*DAT_03801fa8/*REG_IPCFIFOCNT*/ & DAT_03801fac) == 0) {
    state = thunk_OS_DisableInterrupts();
    if ((*DAT_03801fa8 & 2) == 0) {
      *DAT_03801fb4/*REG_IPCFIFOSEND*/ = fifotag & 0x1fU | (err & 1) << 5 | uVar2 << 6;
      thunk_OS_RestoreInterrupts(state);
      iVar1 = 0;
    }
    else {
      thunk_OS_RestoreInterrupts(state);
      iVar1 = -2;
    }
  }
  else {
    *DAT_03801fa8 = *DAT_03801fa8 | (ushort)DAT_03801fb0;
    iVar1 = -1;
  }
  return iVar1;
}

/* ---------------------------------------------------------- */

/* register_handler(id, fn): stores pointer fn in slot 'id' of table DAT_03801ffc, and
   sets (fn!=0) or clears (fn==0) bit 'id' of the enable mask (DAT_03802000/*SYS_CHIPID1_COPY*/+DAT_03802004).
   Wrapped in a critical section (IRQ off/on via thunk_OS_DisableInterrupts/118). Used by all the subsystem
   inits of arm7_main. */

void PXI_SetFifoRecvCallback(int fifotag,void *callback)

{
  uint state;

  state = thunk_OS_DisableInterrupts();
  *(void **)(DAT_03801ffc + fifotag * 4) = callback;
  if (callback == (void *)0x0) {
    *(uint *)(DAT_03802000 + DAT_03802004) =
         *(uint *)(DAT_03802000 + DAT_03802004) & ~(1 << (fifotag & 0xffU));
  }
  else {
    *(uint *)(DAT_03802000 + DAT_03802004) =
         *(uint *)(DAT_03802000 + DAT_03802004) | 1 << (fifotag & 0xffU);
  }
  thunk_OS_RestoreInterrupts(state);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void PXI_Init(void)

{
  int iVar1;
  ushort *puVar2;
  uint state;
  int iVar3;
  uint uVar4;

  state = thunk_OS_DisableInterrupts();
  if (*DAT_0380207c == 0) {
    *DAT_0380207c = 1;
    iVar3 = 0;
    *(undefined4 *)(DAT_03802080/*SYS_CHIPID1_COPY*/ + DAT_03802084) = 0;
    iVar1 = DAT_03802088;
    do {
      *(undefined4 *)(iVar1 + iVar3 * 4) = 0;
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0x20);
    OS_SetIrqFunction(DAT_0380208c,DAT_03802090);
    OS_EnableIrqMask(DAT_0380208c);
    *DAT_03802098/*REG_IPCFIFOCNT*/ = (short)DAT_03802094;
    puVar2 = DAT_0380209c/*REG_IPCSYNC*/;
    for (uVar4 = 8; -1 < (int)uVar4; uVar4 = uVar4 - 1) {
      *puVar2 = (ushort)(uVar4 << 8);
      boot_WaitByLoopScaled(DAT_038020a0);
      if ((*puVar2 & 0xf) != uVar4) {
        uVar4 = 8;
      }
    }
  }
  thunk_OS_RestoreInterrupts(state);
  return;
}
