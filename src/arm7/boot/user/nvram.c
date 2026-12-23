/* arm7boot (Part 2) -- user/nvram.c  [USER FIRMWARE CODE (to be RECONSTRUCTED)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


void boot_ReadFirmwareHeader(void)

{
  Nvram_PostCommandAndWakeup(0,DAT_037fab84,0x2c,0x2c,0);
  *DAT_037fab88 = (uint)*(ushort *)(DAT_037fab84 + 0x20) << 3;
  return;
}

/* ---------------------------------------------------------- */

void Nvram_PostCommandAndWakeup
               (undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
               undefined4 param_5)

{
  undefined4 *puVar1;

  puVar1 = DAT_037fac70;
  *DAT_037fac70 = param_5;
  puVar1[1] = param_1;
  puVar1[2] = param_2;
  puVar1[3] = param_3;
  puVar1[4] = param_4;
  OS_WakeupThreadDirect(DAT_037fac74);
  return;
}

/* ---------------------------------------------------------- */

void Nvram_CommandThread(void)

{
  int *piVar1;
  uint *puVar2;
  uint uVar3;

  puVar2 = DAT_037facd0;
  piVar1 = DAT_037faccc;
  do {
    Nvram_LockDevice(*puVar2);
    if (*piVar1 == 0) {
      Spi_NvramRead(piVar1[1],piVar1[3],piVar1[2]);
    }
    else {
      piVar1[3] = 0;
      Spi_NvramRead(piVar1[1],3,DAT_037facd4);
      uVar3 = (uint)piVar1[3] >> 2;
      piVar1[3] = uVar3;
      if ((uint)piVar1[4] < uVar3) {
        do {
                    /* WARNING: Do nothing block with infinite loop */
        } while( true );
      }
      Spi_NvramRead(piVar1[1],uVar3,piVar1[2]);
    }
    Nvram_NotifyCommandDone(*puVar2);
    OS_SleepThread((OSThreadQueue *)0x0);
  } while( true );
}

/* ---------------------------------------------------------- */

undefined4 NvramCheckReadyToWrite(void)

{
  undefined4 uVar1;
  ushort local_8 [4];

  Spi_NvramReadStatus(local_8);
  uVar1 = 1;
  if ((local_8[0] & 1) == 0) {
    if ((local_8[0] & 2) == 0) {
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* ---------------------------------------------------------- */

bool NvramCheckReadyToRead(void)

{
  ushort local_8 [4];

  Spi_NvramReadStatus(local_8);
  return (local_8[0] & 1) == 0;
}

/* ---------------------------------------------------------- */

void NVRAM_ExecuteProcess(int param_1)

{
  uint state;
  int iVar1;

  state = thunk_OS_DisableInterrupts();
  iVar1 = Spi_IsDeviceFree();
  if (iVar1 == 0) {
    thunk_OS_RestoreInterrupts(state);
    SPIi_ReturnResult(*(uint *)(param_1 + 4) & 0xffff,4);
  }
  else {
    Spi_SetDeviceBusy(1);
    thunk_OS_RestoreInterrupts(state);
    switch(*(undefined4 *)(param_1 + 4)) {
    case 0x20:
      Spi_NvramWriteEnable();
      break;
    case 0x21:
      Spi_NvramWriteDisable();
      break;
    case 0x22:
      Spi_NvramReadStatus(*(undefined4 *)(param_1 + 0x10));
      break;
    case 0x23:
      iVar1 = NvramCheckReadyToRead();
      if (iVar1 == 0) {
        SPIi_ReturnResult(*(uint *)(param_1 + 4) & 0xffff,3);
        Tp_NotifyCommandDone(1);
        return;
      }
      Spi_NvramRead(*(undefined4 *)(param_1 + 8),*(undefined4 *)(param_1 + 0xc),
                    *(undefined4 *)(param_1 + 0x10));
      break;
    default:
      Tp_NotifyCommandDone(1);
      SPIi_ReturnResult(*(uint *)(param_1 + 4) & 0xffff,1);
      return;
    case 0x25:
      iVar1 = NvramCheckReadyToWrite();
      if (iVar1 == 0) {
        SPIi_ReturnResult(*(uint *)(param_1 + 4) & 0xffff,3);
        Tp_NotifyCommandDone(1);
        return;
      }
      Spi_NvramPageWrite(*(undefined4 *)(param_1 + 8),*(uint *)(param_1 + 0xc) & 0xffff,
                         *(undefined4 *)(param_1 + 0x10));
      break;
    case 0x27:
      iVar1 = NvramCheckReadyToWrite();
      if (iVar1 == 0) {
        SPIi_ReturnResult(*(uint *)(param_1 + 4) & 0xffff,3);
        Tp_NotifyCommandDone(1);
        return;
      }
      NVRAM_PageErase(*(undefined4 *)(param_1 + 8));
      break;
    case 0x2b:
      iVar1 = NvramCheckReadyToWrite();
      if (iVar1 == 0) {
        SPIi_ReturnResult(*(uint *)(param_1 + 4) & 0xffff,3);
        Tp_NotifyCommandDone(1);
        return;
      }
      NVRAM_ChipErase();
      break;
    case 0x2c:
      NVRAM_ReadSiliconId(*(undefined4 *)(param_1 + 0x10));
      break;
    case 0x2d:
      NVRAM_SoftwareReset();
    }
    SPIi_ReturnResult(*(uint *)(param_1 + 4) & 0xffff,0);
    Tp_NotifyCommandDone(1);
  }
  return;
}

/* ---------------------------------------------------------- */

void NVRAM_AnalyzeCommand(uint param_1,undefined4 param_2,uint param_3,uint param_4)

{
  ushort *puVar1;
  uint uVar2;
  int iVar3;
  uint command;

  puVar1 = DAT_03803c10;
  if ((param_1 & DAT_03803c0c) != 0) {
    iVar3 = 0;
    do {
      puVar1[iVar3] = 0;
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0x10);
  }
  puVar1 = DAT_03803c10;
  DAT_03803c10[(param_1 & DAT_03803c14) >> 0x10] = (ushort)param_1;
  if ((param_1 & DAT_03803c18) != 0) {
    uVar2 = (uint)*puVar1;
    command = (uVar2 & DAT_03803c1c) >> 8;
    switch(command) {
    case 0x22:
    case 0x2c:
      uVar2 = (puVar1[2] & DAT_03803c1c) >> 8 | uVar2 << 0x18 | (uint)puVar1[1] << 8;
      if ((uVar2 < DAT_03803c0c) || (DAT_03803c20 <= uVar2)) {
        SPIi_ReturnResult(command,2);
        return;
      }
      break;
    case 0x23:
      if ((CONCAT22(puVar1[4],puVar1[5]) < DAT_03803c0c) ||
         (DAT_03803c20 <= CONCAT22(puVar1[4],puVar1[5]))) {
        SPIi_ReturnResult(command,2);
        return;
      }
      param_4 = (uVar2 & 0xff) << 0x10 | (uint)puVar1[1];
      param_3 = CONCAT22(puVar1[2],puVar1[3]);
      break;
    case 0x25:
      if ((CONCAT22(puVar1[3],puVar1[4]) < DAT_03803c0c) ||
         (DAT_03803c20 <= CONCAT22(puVar1[3],puVar1[4]))) {
        SPIi_ReturnResult(command,2);
        return;
      }
      param_4 = (uVar2 & 0xff) << 0x10 | (uint)puVar1[1];
      param_3 = (uint)puVar1[2];
      break;
    case 0x27:
      param_4 = (uVar2 & 0xff) << 0x10 | (uint)puVar1[1];
    }
    iVar3 = Spi_SendCommandToThread(1,command,3,param_4,param_3);
    if (iVar3 == 0) {
      SPIi_ReturnResult(command,4);
    }
  }
  return;
}

/* ---------------------------------------------------------- */

void NVRAM_Init(void)

{
  int iVar1;
  int iVar2;

  iVar1 = DAT_03803c38;
  iVar2 = 0;
  do {
    *(undefined2 *)(iVar1 + iVar2 * 2) = 0;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x10);
  return;
}

/* ---------------------------------------------------------- */

void NVRAM_SoftwareReset(void)

{
  ushort *puVar1;

  puVar1 = DAT_03803c7c/*REG_SPICNT*/;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *puVar1 = (ushort)DAT_03803c80;
  *DAT_03803c84/*REG_SPIDATA*/ = 0xff;
  puVar1 = DAT_03803c7c;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  return;
}

/* ---------------------------------------------------------- */

void NVRAM_ReadSiliconId(undefined1 *param_1)

{
  ushort *puVar1;
  undefined2 *puVar2;

  puVar1 = DAT_03803d1c/*REG_SPICNT*/;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *puVar1 = (ushort)DAT_03803d20;
  *DAT_03803d24/*REG_SPIDATA*/ = 0x9f;
  puVar1 = DAT_03803d1c;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *DAT_03803d24 = 0;
  puVar1 = DAT_03803d1c;
  while (puVar2 = DAT_03803d24, (*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *param_1 = (char)*DAT_03803d24;
  *puVar1 = (ushort)DAT_03803d28;
  *puVar2 = 0;
  puVar1 = DAT_03803d1c;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  param_1[1] = (char)*DAT_03803d24;
  return;
}

/* ---------------------------------------------------------- */

void NVRAM_ChipErase(void)

{
  ushort *puVar1;

  puVar1 = DAT_03803d6c/*REG_SPICNT*/;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *puVar1 = (ushort)DAT_03803d70;
  *DAT_03803d74/*REG_SPIDATA*/ = 199;
  puVar1 = DAT_03803d6c;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  return;
}

/* ---------------------------------------------------------- */

void NVRAM_PageErase(undefined4 param_1)

{
  uint uVar1;
  uint uVar2;
  ushort *puVar3;

  puVar3 = DAT_03803e38/*REG_SPICNT*/;
  uVar1 = (uint)DAT_03803e30 >> 0x10;
  uVar2 = (uint)DAT_03803e34 >> 8;
  while ((*puVar3 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *puVar3 = (ushort)DAT_03803e3c;
  *DAT_03803e40/*REG_SPIDATA*/ = 0xdb;
  puVar3 = DAT_03803e38;
  while ((*puVar3 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *DAT_03803e40 = (ushort)((uint)param_1 >> 0x10) & (ushort)uVar1 & 0xff;
  puVar3 = DAT_03803e38;
  while ((*puVar3 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *DAT_03803e40 = (ushort)((uint)param_1 >> 8) & (ushort)uVar2 & 0xff;
  puVar3 = DAT_03803e38;
  while ((*puVar3 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *puVar3 = (ushort)DAT_03803e44;
  *DAT_03803e40 = (ushort)param_1 & 0xff;
  puVar3 = DAT_03803e38;
  while ((*puVar3 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  return;
}
