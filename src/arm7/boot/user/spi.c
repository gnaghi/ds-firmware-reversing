/* arm7boot (Part 2) -- user/spi.c  [USER FIRMWARE CODE (to be RECONSTRUCTED)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


void Spi_PollDeviceStatusBusy(void)

{
  uint local_10;

  local_10 = 2;
  while ((local_10 & 2) != 0) {
    Spi_NvramReadStatus(&local_10);
  }
  return;
}

/* ---------------------------------------------------------- */

void firmware_flash_read(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  Spi_PollDeviceStatusBusy();
  Spi_NvramRead(param_1,param_2,param_3);
  return;
}

/* ---------------------------------------------------------- */

void Spi_NvramPageWrite(uint param_1,uint param_2,int param_3)

{
  ushort *puVar1;
  ushort *puVar2;
  int iVar3;
  ushort local_20 [6];

  puVar1 = DAT_03803f44/*REG_SPICNT*/;
  if (param_2 != 0) {
    if (param_1 >> 8 < (param_1 + param_2) - 1 >> 8) {
      param_2 = DAT_03803f38 - (param_1 & 0xff) & 0xffff;
    }
    local_20[0] = (ushort)(param_1 >> 0x10) & (ushort)((uint)DAT_03803f3c >> 0x10);
    local_20[1] = (ushort)(param_1 >> 8) & (ushort)((uint)DAT_03803f40 >> 8);
    local_20[2] = (ushort)param_1 & 0xff;
    while ((*puVar1 & 0x80) != 0) {
      SVC_WaitByLoop(1);
    }
    *puVar1 = (ushort)DAT_03803f48;
    puVar1 = DAT_03803f4c/*REG_SPIDATA*/;
    *DAT_03803f4c = 10;
    for (iVar3 = 0; puVar2 = DAT_03803f44, iVar3 < 3; iVar3 = iVar3 + 1) {
      while ((*DAT_03803f44 & 0x80) != 0) {
        SVC_WaitByLoop(1);
      }
      *puVar1 = local_20[iVar3] & 0xff;
    }
    for (iVar3 = 0; puVar1 = DAT_03803f44, iVar3 < (int)(param_2 - 1); iVar3 = iVar3 + 1) {
      while ((*puVar2 & 0x80) != 0) {
        SVC_WaitByLoop(1);
      }
      *DAT_03803f4c = (ushort)*(byte *)(param_3 + iVar3);
    }
    while ((*puVar1 & 0x80) != 0) {
      SVC_WaitByLoop(1);
    }
    *puVar1 = (ushort)DAT_03803f50;
    *DAT_03803f4c = (ushort)*(byte *)(param_3 + iVar3);
    puVar1 = DAT_03803f44;
    while ((*puVar1 & 0x80) != 0) {
      SVC_WaitByLoop(1);
    }
  }
  return;
}

/* ---------------------------------------------------------- */

void Spi_NvramRead(undefined4 param_1,int param_2,int param_3)

{
  ushort *puVar1;
  ushort *puVar2;
  int iVar3;
  uint uVar4;
  ushort local_20 [6];

  puVar1 = DAT_03804040/*REG_SPICNT*/;
  if (param_2 != 0) {
    local_20[0] = (ushort)((uint)param_1 >> 0x10) & (ushort)((uint)DAT_03804038 >> 0x10);
    local_20[1] = (ushort)((uint)param_1 >> 8) & (ushort)((uint)DAT_0380403c >> 8);
    local_20[2] = (ushort)param_1 & 0xff;
    while ((*puVar1 & 0x80) != 0) {
      SVC_WaitByLoop(1);
    }
    *puVar1 = (ushort)DAT_03804044;
    puVar1 = DAT_03804048/*REG_SPIDATA*/;
    *DAT_03804048 = 3;
    for (iVar3 = 0; puVar2 = DAT_03804040, iVar3 < 3; iVar3 = iVar3 + 1) {
      while ((*DAT_03804040 & 0x80) != 0) {
        SVC_WaitByLoop(1);
      }
      *puVar1 = local_20[iVar3] & 0xff;
    }
    while ((*puVar2 & 0x80) != 0) {
      SVC_WaitByLoop(1);
    }
    for (uVar4 = 0; puVar1 = DAT_03804040, uVar4 < param_2 - 1U; uVar4 = uVar4 + 1) {
      *DAT_03804048 = 0;
      while ((*DAT_03804040 & 0x80) != 0) {
        SVC_WaitByLoop(1);
      }
      *(char *)(param_3 + uVar4) = (char)*DAT_03804048;
    }
    *DAT_03804040 = (ushort)DAT_0380404c;
    *DAT_03804048 = 0;
    while ((*puVar1 & 0x80) != 0) {
      SVC_WaitByLoop(1);
    }
    *(char *)(param_3 + uVar4) = (char)*DAT_03804048;
  }
  return;
}

/* ---------------------------------------------------------- */

void Spi_NvramReadStatus(undefined1 *param_1)

{
  ushort *puVar1;

  puVar1 = DAT_038040c0/*REG_SPICNT*/;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *puVar1 = (ushort)DAT_038040c4;
  *DAT_038040c8/*REG_SPIDATA*/ = 5;
  puVar1 = DAT_038040c0;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *puVar1 = (ushort)DAT_038040cc;
  *DAT_038040c8 = 0;
  puVar1 = DAT_038040c0;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *param_1 = (char)*DAT_038040c8;
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Removing unreachable block (ram,0x0380410a) */
/* WARNING: Removing unreachable block (ram,0x03804106) */
/* WARNING: Removing unreachable block (ram,0x0380410e) */

void Spi_NvramWriteDisable(void)

{
  ushort *puVar1;
  undefined4 *puVar2;
  undefined4 in_lr;

  puVar1 = puRam03804110;
  while ((*puVar1 & 0x80) != 0) {
    in_lr = 0x38040e1;
    SVC_WaitByLoop(1);
  }
  *puVar1 = (ushort)DAT_03804114;
  *DAT_03804118/*REG_SPIDATA*/ = 4;
  puVar1 = puRam03804110;
  puVar2 = (undefined4 *)(uint)*puRam03804110;
  *puVar2 = in_lr;
  puVar2[-1] = puVar1;
  *(undefined2 *)((int)puVar2 * 0x10000 + 8) = 0;
  puVar1 = DAT_0380415c/*REG_SPICNT*/;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *puVar1 = (ushort)DAT_03804160;
  *DAT_03804164/*REG_SPIDATA*/ = 6;
  puVar1 = DAT_0380415c;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  return;
}

/* ---------------------------------------------------------- */

void Spi_NvramWriteEnable(void)

{
  ushort *puVar1;

  puVar1 = DAT_0380415c;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *puVar1 = (ushort)DAT_03804160;
  *DAT_03804164 = 6;
  puVar1 = DAT_0380415c;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  return;
}
