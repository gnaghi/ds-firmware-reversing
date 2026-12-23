/* arm7boot (Part 2) -- user/pm.c  [USER FIRMWARE CODE (to be RECONSTRUCTED)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


void Pm_UpdateLedBlink(void)

{
  if (*DAT_037facf8 != 0) {
    boot_SystemCmd66_SendState();
  }
  *DAT_037facfc = *DAT_037facfc | 1;
  return;
}

/* ---------------------------------------------------------- */

void Pm_PxiCommandDispatch(int param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;

  uVar1 = thunk_OS_DisableInterrupts();
  iVar2 = Spi_IsDeviceFree();
  if (iVar2 == 0) {
    thunk_OS_RestoreInterrupts(uVar1);
    SPIi_ReturnResult(*(uint *)(param_1 + 4) & 0xffff,4);
  }
  else {
    Spi_SetDeviceBusy(3);
    thunk_OS_RestoreInterrupts(uVar1);
    iVar2 = DAT_03804258;
    switch(*(uint *)(param_1 + 4)) {
    case 0x61:
      *(undefined4 *)(DAT_03804258 + 0x20) = 1;
      *DAT_0380425c = (short)*(undefined4 *)(param_1 + 8);
      *DAT_03804260 = (short)*(undefined4 *)(param_1 + 0xc);
      Pm_GoSleepMode();
      break;
    default:
      SPIi_ReturnResult(*(uint *)(param_1 + 4) & 0xffff,1);
      break;
    case 99:
      *(undefined4 *)(DAT_03804258 + 0x20) = 2;
      *(undefined4 *)(iVar2 + 0x24) = *(undefined4 *)(param_1 + 8);
      Pm_DoUtility();
      SPIi_ReturnResult(99,0);
      break;
    case 100:
      *(undefined4 *)(DAT_03804258 + 0x20) = 4;
      uVar3 = *(uint *)(param_1 + 8);
      *(uint *)(iVar2 + 0x28) = uVar3;
      uVar1 = *(uint *)(param_1 + 0xc);
      *(uint *)(iVar2 + 0x24) = uVar1;
      Pm_WriteRegister(uVar3 & 0xffff,uVar1 & 0xff);
      SPIi_ReturnResult(100,0);
      break;
    case 0x65:
      *(undefined4 *)(DAT_03804258 + 0x20) = 3;
      uVar3 = *(uint *)(param_1 + 8);
      *(uint *)(iVar2 + 0x28) = uVar3;
      uVar3 = uVar3 & 0xffff;
      uVar1 = Pm_ReadRegister(uVar3);
      SPIi_ReturnResult(uVar3 + 0x70 & 0xffff,uVar1);
      break;
    case 0x66:
      Pm_SetBackLight(*(undefined4 *)(param_1 + 8));
    }
    Tp_NotifyCommandDone(3);
  }
  return;
}

/* ---------------------------------------------------------- */

void Pm_PxiRecvCallback(uint param_1)

{
  ushort *puVar1;
  uint uVar2;
  int iVar3;
  uint command;
  uint in_stack_ffffffe8;

  puVar1 = DAT_03804398;
  if ((param_1 & DAT_03804394) != 0) {
    iVar3 = 0;
    do {
      puVar1[iVar3] = 0;
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0x10);
  }
  puVar1 = DAT_03804398;
  DAT_03804398[(param_1 & DAT_0380439c) >> 0x10] = (ushort)param_1;
  if ((param_1 & DAT_038043a0) != 0) {
    uVar2 = (uint)*puVar1;
    command = (uVar2 & DAT_038043a4) >> 8;
    switch(command) {
    case 0x60:
      SPIi_ReturnResult(0x60,0);
      break;
    case 0x61:
      iVar3 = Spi_SendCommandToThread(3,command,2,uVar2 & 0xff,puVar1[1] & DAT_038043a8);
      if (iVar3 == 0) {
        SPIi_ReturnResult(command,4);
      }
      break;
    default:
      SPIi_ReturnResult(command,1);
      break;
    case 99:
      iVar3 = Spi_SendCommandToThread
                        (3,command,1,(uVar2 & 0xff) << 0x10 | puVar1[1] & DAT_038043a8,
                         in_stack_ffffffe8);
      if (iVar3 == 0) {
        SPIi_ReturnResult(command,4);
      }
      break;
    case 100:
      iVar3 = Spi_SendCommandToThread(3,command,2,uVar2 & 0xff,puVar1[1] & DAT_038043a8);
      if (iVar3 == 0) {
        SPIi_ReturnResult(command,4);
      }
      break;
    case 0x65:
      iVar3 = Spi_SendCommandToThread(3,command,1,uVar2 & DAT_038043a8,in_stack_ffffffe8);
      if (iVar3 == 0) {
        SPIi_ReturnResult(command,4);
      }
      break;
    case 0x66:
      boot_SystemCmd66_SetState(uVar2 & 0xff);
      SPIi_ReturnResult(0x66,0);
      break;
    case 0x67:
      uVar2 = Pm_GetLEDPattern();
      SPIi_ReturnResult(0x67,uVar2 & 0xffff);
    }
  }
  return;
}

/* ---------------------------------------------------------- */

void Pm_ResetPxiState(void)

{
  int iVar1;
  int iVar2;

  *DAT_038043c8 = 1;
  iVar1 = DAT_038043cc;
  iVar2 = 0;
  *(undefined4 *)(DAT_038043cc + 0x20) = 0;
  do {
    *(undefined2 *)(iVar1 + iVar2 * 2) = 0;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x10);
  return;
}

/* ---------------------------------------------------------- */

void Pm_SendPxiCommand(uint param_1,uint param_2,uint param_3)

{
                    /* WARNING: Could not recover jumptable at 0x038043e8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_038043f8)(param_3 & DAT_038043ec |
                  (param_1 & DAT_038043f0) << 0x16 | (param_2 & DAT_038043f4) << 0x10);
  return;
}

/* ---------------------------------------------------------- */

void Pm_ClearControlBits(byte param_1)

{
  byte bVar1;

  bVar1 = Pm_ReadRegister(0);
  Pm_WriteRegister(0,bVar1 & ~param_1);
  return;
}

/* ---------------------------------------------------------- */

void Pm_SetControlBits(uint param_1)

{
  uint uVar1;

  uVar1 = Pm_ReadRegister(0);
  Pm_WriteRegister(0,uVar1 | param_1);
  return;
}

/* ---------------------------------------------------------- */

ushort Pm_ReadRegister(ushort param_1)

{
  ushort *puVar1;

  puVar1 = DAT_038044d0/*REG_SPICNT*/;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  Pm_SetSpiChipSelect(1);
  *DAT_038044d4/*REG_SPIDATA*/ = param_1 & 0xff | 0x80;
  puVar1 = DAT_038044d0;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  Pm_SetSpiChipSelect(0);
  *DAT_038044d4 = 0;
  puVar1 = DAT_038044d0;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  return *DAT_038044d4 & 0xff;
}

/* ---------------------------------------------------------- */

void Pm_WriteRegister(ushort param_1,ushort param_2)

{
  ushort *puVar1;

  puVar1 = DAT_03804534/*REG_SPICNT*/;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  Pm_SetSpiChipSelect(1);
  *DAT_03804538/*REG_SPIDATA*/ = param_1 & 0xff;
  puVar1 = DAT_03804534;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  Pm_SetSpiChipSelect(0);
  *DAT_03804538 = param_2 & 0xff;
  return;
}

/* ---------------------------------------------------------- */

void Pm_SetSpiChipSelect(short param_1)

{
  *DAT_0380454c/*REG_SPICNT*/ = param_1 << 0xb | (ushort)DAT_03804548;
  return;
}

/* ---------------------------------------------------------- */

void Pm_SetBackLight(int param_1)

{
  if (param_1 == 1) {
    Pm_ClearControlBits(0x10);
  }
  else if (param_1 == 2) {
    Pm_ClearControlBits(0x20);
    Pm_SetControlBits(0x10);
  }
  else if (param_1 == 3) {
    Pm_SetControlBits(0x30);
  }
  else {
    OS_Terminate();
  }
  *DAT_03804590 = param_1;
  return;
}

/* ---------------------------------------------------------- */

void Pm_DoUtility(undefined4 param_1)

{
  switch(param_1) {
  case 1:
    boot_SystemCmd66_SetState(1);
    Pm_SetBackLight(1);
    break;
  case 2:
    boot_SystemCmd66_SetState(3);
    Pm_SetBackLight(3);
    break;
  case 3:
    boot_SystemCmd66_SetState(2);
    Pm_SetBackLight(2);
    break;
  case 4:
    Pm_SetControlBits(4);
    break;
  case 5:
    Pm_ClearControlBits(4);
    break;
  case 6:
    Pm_SetControlBits(8);
    break;
  case 7:
    Pm_ClearControlBits(8);
    break;
  case 8:
    Pm_SetControlBits(0xc);
    break;
  case 9:
    Pm_ClearControlBits(0xc);
    break;
  case 10:
    Pm_SetControlBits(1);
    break;
  case 0xb:
    Pm_ClearControlBits(1);
    break;
  case 0xc:
    Pm_SetControlBits(2);
    break;
  case 0xd:
    Pm_ClearControlBits(2);
    break;
  case 0xe:
    SndPowerOff();
    Pm_ClearControlBits(1);
    Pm_SetControlBits(0x40);
    break;
  case 0xf:
    Pm_ClearControlBits(0x40);
  }
  return;
}

/* ---------------------------------------------------------- */

undefined2 Pm_GoSleepMode(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  uint state;
  uint intr;
  undefined4 uVar3;
  undefined2 unaff_r5;

  uVar1 = *DAT_03804778/*REG_IME*/;
  *DAT_03804778 = 0;
  state = thunk_OS_DisableInterrupts();
  intr = OS_DisableIrqMask(DAT_0380477c);
  uVar3 = Pm_ReadRegister(0);
  boot_SystemCmd66_SetState(2);
  Pm_SetBackLight(2);
  Pm_SetBackLight(2);
  SndPowerOff();
  Pm_ClearControlBits(1);
  if ((*DAT_03804780 & 1) != 0) {
    *DAT_0380478c/*REG_KEYCNT*/ = *DAT_03804784 | (ushort)DAT_03804788;
    OS_EnableIrqMask(DAT_03804790);
  }
  if ((*DAT_03804780 & 4) != 0) {
    OS_EnableIrqMask(DAT_03804794);
  }
  if ((*DAT_03804780 & 2) != 0) {
    unaff_r5 = *DAT_03804798/*REG_RCNT*/;
    RtcWaitReady((ushort)DAT_0380479c);
    Spi_WriteMaskedReg(0x40,0);
    Spi_WriteMaskedReg((ushort)DAT_038047a0,(ushort)DAT_038047a0);
    OS_EnableIrqMask(0x80);
  }
  if ((*DAT_03804780 & 8) != 0) {
    OS_EnableIrqMask(DAT_038047a4);
  }
  if ((*DAT_03804780 & 0x10) != 0) {
    OS_EnableIrqMask(DAT_038047a8);
  }
  thunk_OS_RestoreInterrupts(state);
  *DAT_03804778 = 1;
  SVC_Sleep();
  Pm_WriteRegister(0,uVar3);
  *DAT_03804798 = unaff_r5;
  Pm_SetControlBits(1);
  SndPowerOn();
  *(undefined4 *)(DAT_038047ac + 0x20) = 0;
  Pm_SendPxiCommand(0x62,0,0);
  thunk_OS_DisableInterrupts();
  OS_EnableIrqMask(intr);
  thunk_OS_RestoreInterrupts(state);
  uVar2 = *DAT_03804778;
  *DAT_03804778 = uVar1;
  return uVar2;
}

/* ---------------------------------------------------------- */

undefined4 Pm_GetLEDPattern(void)

{
  return *DAT_038047b8;
}
