/* arm7boot (Part 2) -- user/wireless.c  [USER FIRMWARE CODE (to be RECONSTRUCTED)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


/* Loads the WiFi calibration from the firmware flash. Calls verify_wifi_cal_crc(); if the CRC16
   of the calibration data (firmware offset 0x2A/0x2C, doc firmware_format §7) is valid: sets
   a flag (DAT_037fb060/*REG_POWCNT2*/|2), writes 0x30 to DAT_037fb064/*REG_WIFIWAITCNT*/, applies the calibration
   (Wl_ReadRfInitFromFlash/324/188/16c/2dc), releases the flag. Returns true if the CRC is OK. */

bool wifi_load_calibration(void)

{
  int iVar1;
  undefined2 local_10 [8];

  iVar1 = verify_wifi_cal_crc();
  if (iVar1 != 0) {
    *DAT_037fb060 = *DAT_037fb060 | 2;
    *DAT_037fb064 = 0x30;
    Wl_ReadRfInitFromFlash(local_10);
    Wl_WakeUpRf();
    Wl_InitBbpFromFlash();
    Wl_RfWriteData(local_10);
    Wl_ShutdownRf(local_10[0]);
    *DAT_037fb060 = *DAT_037fb060 & 0xfffd;
  }
  return iVar1 != 0;
}

/* ---------------------------------------------------------- */

void Wl_WaitRfBusy(void)

{
  int iVar1;

  iVar1 = DAT_037fb0c0;
  while ((iVar1 != 0 && ((*DAT_037fb0c4/*MREG_RF_STS*/ & 1) != 0))) {
    iVar1 = iVar1 + -1;
  }
  return;
}

/* ---------------------------------------------------------- */

void Wl_RfWrite(undefined4 param_1)

{
  Wl_WaitRfBusy();
  *DAT_037fb0e4/*MREG_RF_DAT*/ = (short)param_1;
  *DAT_037fb0e8/*MREG_RF_CMD*/ = (short)((uint)param_1 >> 0x10);
  Wl_WaitRfBusy();
  return;
}

/* ---------------------------------------------------------- */

void Wl_WaitBbBusy(void)

{
  int iVar1;

  iVar1 = DAT_037fb104;
  while ((iVar1 != 0 && ((*DAT_037fb108/*MREG_BBP_STS*/ & 1) != 0))) {
    iVar1 = iVar1 + -1;
  }
  return;
}

/* ---------------------------------------------------------- */

undefined4 Wl_BbWrite(ushort param_1,undefined2 param_2)

{
  Wl_WaitBbBusy();
  *DAT_037fb134/*MREG_BBP_WDAT*/ = param_2;
  *DAT_037fb13c/*MREG_BBP_CMD*/ = param_1 | (ushort)DAT_037fb138;
  Wl_WaitBbBusy();
  return 0;
}

/* ---------------------------------------------------------- */

undefined2 Wl_BbRead(ushort param_1)

{
  Wl_WaitBbBusy();
  *DAT_037fb164/*MREG_BBP_CMD*/ = param_1 | (ushort)DAT_037fb160;
  Wl_WaitBbBusy();
  return *DAT_037fb168/*MREG_BBP_RDAT*/;
}

/* ---------------------------------------------------------- */

void Wl_RfWriteData(int param_1)

{
  ushort uVar1;

  uVar1 = *(ushort *)(param_1 + 2);
  *(ushort *)(param_1 + 2) = uVar1 & 0x7f;
  *DAT_037fb184/*MREG_RF_CFG*/ = (uVar1 >> 7) << 8 | *(ushort *)(param_1 + 2);
  return;
}

/* ---------------------------------------------------------- */

void Wl_InitBbpFromFlash(void)

{
  int iVar1;
  uint uVar2;
  undefined4 local_18;

  *DAT_037fb1c4/*MREG_BBP_CFG*/ = (short)DAT_037fb1c0;
  iVar1 = 100;
  uVar2 = 0;
  local_18 = 0;
  do {
    firmware_flash_read(iVar1,1,&local_18);
    Wl_BbWrite(uVar2,local_18);
    iVar1 = iVar1 + 1;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x69);
  return;
}

/* ---------------------------------------------------------- */

void Wl_ReadRfInitFromFlash(void *param_1)

{
  MIi_CpuClear16(0,param_1,8);
  firmware_flash_read(0x40,1,param_1);
  firmware_flash_read(0x41,1,(int)param_1 + 2);
  firmware_flash_read(0x42,1,(int)param_1 + 4);
  firmware_flash_read(0x43,1,(int)param_1 + 6);
  return;
}

/* ---------------------------------------------------------- */

uint crc16_update(uint param_1,uint param_2)

{
  uint uVar1;

  uVar1 = (int)param_2 >> 4 & DAT_037fb270 & 0xffff ^
          (uint)*(ushort *)(DAT_037fb26c + (param_2 & 0xf) * 2) ^
          (uint)*(ushort *)(DAT_037fb26c + (param_1 & 0xf) * 2);
  return (int)uVar1 >> 4 & DAT_037fb270 ^ (uint)*(ushort *)(DAT_037fb26c + (uVar1 & 0xf) * 2) ^
         (uint)*(ushort *)(DAT_037fb26c + ((int)param_1 >> 4 & 0xfU) * 2);
}

/* ---------------------------------------------------------- */

undefined4 verify_wifi_cal_crc(void)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined1 local_20 [2];
  ushort local_1e;
  ushort local_1c [4];

  firmware_flash_read(0x2a,2,&local_1e);
  iVar3 = 0x2c;
  firmware_flash_read(0x2c,2,local_1c);
  if (local_1c[0] < DAT_037fb2d8) {
    uVar4 = 0;
    for (uVar2 = 0; uVar2 < local_1c[0]; uVar2 = uVar2 + 1) {
      firmware_flash_read(iVar3,1,local_20);
      iVar3 = iVar3 + 1;
      uVar4 = crc16_update(local_20[0],uVar4);
    }
    if (uVar4 == local_1e) {
      uVar1 = 1;
    }
    else {
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* ---------------------------------------------------------- */

void Wl_ShutdownRf(int param_1)

{
  uint uVar1;

  if (param_1 == 2) {
    Wl_RfWrite(DAT_037fb314);
  }
  uVar1 = Wl_BbRead(0x1e);
  Wl_BbWrite(0x1e,uVar1 | 0x3f);
  *DAT_037fb31c/*MREG_SCF_DIRECT*/ = (short)DAT_037fb318;
  *DAT_037fb320/*MREG_SHUTDOWN*/ = 1;
  return;
}

/* ---------------------------------------------------------- */

void Wl_WakeUpRf(void)

{
  *DAT_037fb340/*MREG_SHUTDOWN*/ = 0;
  boot_WaitByLoopScaled(DAT_037fb344);
  *DAT_037fb348/*MREG_SCF_DIRECT*/ = 0;
  return;
}

/* ---------------------------------------------------------- */

void Wl_TaskThread(void)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  undefined2 uVar4;
  int iVar5;
  uint intr;
  int iVar6;
  void *pvStack_18;

  piVar1 = DAT_037fb3b4;
  iVar6 = *DAT_037fb3b4;
  *(undefined2 *)(iVar6 + 0x10) = 0;
  *(undefined2 *)(iVar6 + 0x14) = 0;
  iVar3 = DAT_037fb3bc;
  uVar2 = DAT_037fb3b8;
  do {
    while( true ) {
      iVar5 = OS_ReceiveMessage(*(OSMessageQueue **)(*piVar1 + iVar3),&pvStack_18,0);
      if (iVar5 != 0) {
        Wl_ProcessRecvBlock(&pvStack_18);
      }
      intr = OS_DisableIrqMask(DAT_037fb3c0);
      *(undefined2 *)(iVar6 + 0x12) = *(undefined2 *)(iVar6 + 0x10);
      if (*(ushort *)(iVar6 + (uint)*(ushort *)(iVar6 + 0x12) * 2) != uVar2) break;
      *(short *)(iVar6 + 0x10) = *(short *)(iVar6 + 0x10) + 1;
      OS_EnableIrqMask(intr);
    }
    OS_EnableIrqMask(intr);
    uVar4 = Wl_PopTask(*(undefined2 *)(iVar6 + 0x12));
    *(undefined2 *)(iVar6 + 0x14) = uVar4;
    _call_via_r0();
    *(short *)(iVar6 + 0x14) = (short)uVar2;
  } while( true );
}

/* ---------------------------------------------------------- */

void Wl_PostTask(int param_1,int param_2)

{
  undefined2 uVar1;
  uint intr;
  int iVar2;
  uint uVar3;
  int iVar4;

  iVar4 = *DAT_037fb440;
  intr = OS_DisableIrqMask(DAT_037fb444);
  iVar2 = param_2 * 8;
  if (*(short *)(iVar4 + 0x92 + iVar2) == 0) {
    *(undefined2 *)(iVar4 + 0x92 + iVar2) = 1;
    *(short *)(iVar4 + 0x90 + iVar2) = (short)DAT_037fb448;
    iVar2 = param_1 * 2;
    uVar3 = (uint)*(ushort *)(iVar4 + 8 + iVar2);
    uVar1 = (undefined2)param_2;
    if (uVar3 == DAT_037fb448) {
      *(undefined2 *)(iVar4 + iVar2) = uVar1;
    }
    else {
      *(undefined2 *)(iVar4 + uVar3 * 8 + 0x90) = uVar1;
    }
    *(undefined2 *)(iVar4 + 8 + iVar2) = uVar1;
    if (param_1 < (int)(uint)*(ushort *)(iVar4 + 0x10)) {
      *(short *)(iVar4 + 0x10) = (short)param_1;
    }
  }
  OS_EnableIrqMask(intr);
  if ((param_1 != 3) && (*(short *)(iVar4 + 0x12) == 3)) {
    OS_SendMessage(*(OSMessageQueue **)(*DAT_037fb440 + DAT_037fb44c),(void *)0x0,0);
  }
  return;
}

/* ---------------------------------------------------------- */

uint Wl_PopTask(int param_1)

{
  ushort uVar1;
  uint uVar2;
  uint intr;
  int iVar3;
  uint uVar4;
  int iVar5;
  ushort *puVar6;

  iVar5 = *DAT_037fb498;
  intr = OS_DisableIrqMask(DAT_037fb49c);
  uVar2 = DAT_037fb4a0;
  puVar6 = (ushort *)(iVar5 + param_1 * 2);
  uVar4 = (uint)*(ushort *)(iVar5 + param_1 * 2);
  if (uVar4 != DAT_037fb4a0) {
    iVar5 = iVar5 + 0x90;
    iVar3 = uVar4 * 8;
    *(undefined2 *)(iVar5 + iVar3 + 2) = 0;
    uVar1 = (ushort)uVar2;
    if (*(ushort *)(iVar5 + iVar3) == uVar2) {
      *puVar6 = uVar1;
      puVar6[4] = uVar1;
    }
    else {
      *puVar6 = *(ushort *)(iVar5 + iVar3);
      *(ushort *)(iVar5 + iVar3) = uVar1;
    }
  }
  OS_EnableIrqMask(intr);
  return uVar4;
}

/* ---------------------------------------------------------- */

void Wl_WaitAndProcessTask(void)

{
  void *apvStack_8 [2];

  OS_ReceiveMessage(*(OSMessageQueue **)(*DAT_037fb4cc + DAT_037fb4d0),apvStack_8,1);
  Wl_ProcessRecvBlock(apvStack_8);
  Wl_PostTask(3,0xc);
  return;
}

/* ---------------------------------------------------------- */

void Wl_ProcessRecvBlock(int *param_1)

{
  if (*param_1 != 0) {
    Wl_EnqueueBlock(*DAT_037fb4f8 + DAT_037fb4fc);
    Wl_PostTask(2,0xb);
  }
  return;
}

/* ---------------------------------------------------------- */

undefined4 Wl_EnqueueBlock(undefined4 *param_1,int *param_2)

{
  uint intr;
  int iVar1;

  intr = OS_DisableIrqMask(DAT_037fb548);
  if (*(short *)(param_1 + 2) == 0) {
    *param_2 = -1;
    *param_1 = param_2;
  }
  else {
    iVar1 = param_1[1];
    *param_2 = iVar1;
    *(int **)(iVar1 + 4) = param_2;
  }
  param_2[1] = -1;
  *(undefined2 *)(param_2 + 2) = *(undefined2 *)((int)param_1 + 10);
  *(short *)((int)param_2 + 10) = (short)DAT_037fb54c;
  param_1[1] = param_2;
  *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + 1;
  OS_EnableIrqMask(intr);
  return 0;
}

/* ---------------------------------------------------------- */

undefined4 Wl_DequeueBlock(int *param_1,int *param_2)

{
  undefined4 uVar1;
  uint intr;

  if (*(ushort *)((int)param_2 + 10) == DAT_037fb5d4) {
    if ((short)param_2[2] == *(short *)((int)param_1 + 10)) {
      intr = OS_DisableIrqMask(DAT_037fb5d8);
      *(short *)(param_1 + 2) = (short)param_1[2] + -1;
      if ((short)param_1[2] == 0) {
        *param_1 = -1;
        param_1[1] = -1;
      }
      else if (param_2 == (int *)*param_1) {
        *param_1 = param_2[1];
        *(undefined4 *)*param_1 = 0xffffffff;
      }
      else if (param_2 == (int *)param_1[1]) {
        param_1[1] = *param_2;
        *(undefined4 *)(param_1[1] + 4) = 0xffffffff;
      }
      else {
        *(int *)param_2[1] = *param_2;
        *(int *)(*param_2 + 4) = param_2[1];
      }
      *(undefined2 *)(param_2 + 2) = 0;
      OS_EnableIrqMask(intr);
      uVar1 = 0;
    }
    else {
      uVar1 = 2;
    }
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

/* ---------------------------------------------------------- */

void * Wl_AllocAndEnqueueBlock(undefined4 param_1,int param_2)

{
  void *size;
  int *piVar1;
  void *unaff_r4;

  piVar1 = (int *)(*DAT_037fb63c + DAT_037fb640);
  if (param_2 == 0) {
    unaff_r4 = (void *)0x0;
  }
  else {
    size = (void *)(param_2 + 0xc);
    if (*piVar1 == 0) {
      unaff_r4 = OS_AllocFromHeap(piVar1[1],piVar1[2],(uint)size);
    }
    else if (*piVar1 == 1) {
      _call_via_r1();
      unaff_r4 = size;
    }
    if (unaff_r4 == (void *)0x0) {
      unaff_r4 = (void *)0x0;
    }
    else {
      *(short *)((int)unaff_r4 + 10) = (short)DAT_037fb644;
      *(undefined2 *)((int)unaff_r4 + 8) = 0;
      Wl_InsertBlockIntoQueue(param_1,unaff_r4);
    }
  }
  return unaff_r4;
}

/* ---------------------------------------------------------- */

int Wl_DequeueAndFreeBlock(undefined4 param_1,void *param_2)

{
  int iVar1;
  int *piVar2;

  piVar2 = (int *)(*DAT_037fb694 + DAT_037fb698);
  if (*(ushort *)((int)param_2 + 10) == DAT_037fb69c) {
    iVar1 = Wl_DequeueBlock();
    if (iVar1 == 0) {
      if (*piVar2 == 0) {
        OS_FreeToHeap(piVar2[1],piVar2[2],param_2);
      }
      else if (*piVar2 == 1) {
        _call_via_r1();
      }
    }
  }
  else {
    iVar1 = 1;
  }
  return iVar1;
}

/* ---------------------------------------------------------- */

int Wl_EnqueueRecvBlockGuarded(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  uint intr;

  if (*(ushort *)(param_3 + 10) == DAT_037fb6e8) {
    intr = OS_DisableIrqMask(DAT_037fb6ec);
    iVar1 = Wl_DequeueBlock(param_1,param_3);
    if (iVar1 == 0) {
      iVar1 = Wl_InsertBlockIntoQueue(param_2,param_3);
    }
    OS_EnableIrqMask(intr);
  }
  else {
    iVar1 = 1;
  }
  return iVar1;
}

/* ---------------------------------------------------------- */

undefined4 Wl_InsertBlockIntoQueue(undefined4 *param_1,int *param_2)

{
  undefined4 uVar1;
  uint intr;
  int iVar2;

  if (*(ushort *)((int)param_2 + 10) == DAT_037fb74c) {
    if ((short)param_2[2] == 0) {
      intr = OS_DisableIrqMask(DAT_037fb750);
      if (*(short *)(param_1 + 2) == 0) {
        *param_2 = -1;
        *param_1 = param_2;
      }
      else {
        iVar2 = param_1[1];
        *param_2 = iVar2;
        *(int **)(iVar2 + 4) = param_2;
      }
      param_2[1] = -1;
      *(undefined2 *)(param_2 + 2) = *(undefined2 *)((int)param_1 + 10);
      param_1[1] = param_2;
      *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + 1;
      OS_EnableIrqMask(intr);
      uVar1 = 0;
    }
    else {
      uVar1 = 2;
    }
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

/* ---------------------------------------------------------- */

void Wl_ProcessRequestCommand(void)

{
  int *piVar1;
  undefined2 uVar2;
  int iVar3;
  int iVar4;
  ushort uVar5;
  uint uVar6;
  int iVar7;
  int *piVar8;
  uint uVar9;
  ushort uVar10;
  int local_1c;

  piVar1 = DAT_037fb920;
  piVar8 = (int *)(*DAT_037fb920 + DAT_037fb924);
  uVar5 = 0;
  uVar10 = 0;
  if ((short)piVar8[1] != 0) {
    return;
  }
  *piVar8 = *(int *)(*DAT_037fb920 + DAT_037fb928);
  iVar3 = *piVar8;
  if (iVar3 == -1) {
    return;
  }
  iVar7 = iVar3 + (uint)*(ushort *)(iVar3 + 0xe) * 2;
  iVar4 = *piVar1;
  if (*(short *)(iVar4 + DAT_037fb92c) == 0) {
    uVar9 = (uint)*(ushort *)(iVar3 + 0xc);
    if (uVar9 == *(ushort *)(iVar7 + 0x10)) {
      uVar6 = uVar9 & DAT_037fb930;
      uVar10 = 0;
      if (DAT_037fb934 < (int)uVar6) {
        if ((int)DAT_037fb938 < (int)uVar6) {
          if (uVar6 != DAT_037fb93c) goto LAB_037fb892;
          uVar10 = 0x40;
          local_1c = DAT_037fb958;
          uVar9 = uVar9 & 0xff;
          uVar6 = 10;
        }
        else if (uVar6 == DAT_037fb938) {
          uVar9 = uVar9 & 0xff;
          if (uVar9 < 0x40) {
            uVar5 = (ushort)(*(ushort *)(iVar4 + DAT_037fb944) < 0x10);
            local_1c = DAT_037fb94c;
            uVar6 = 0x16;
            uVar10 = 4;
          }
          else if (uVar9 < 0x80) {
            uVar5 = (ushort)(*(short *)(iVar4 + DAT_037fb944) != 0x40);
            local_1c = DAT_037fb950;
            uVar9 = uVar9 - 0x40 & 0xffff;
            uVar6 = 6;
            uVar10 = 8;
          }
          else if (uVar9 < 0xc0) {
            uVar5 = (ushort)(*(ushort *)(iVar4 + DAT_037fb944) < 0x10);
            local_1c = DAT_037fb954;
            uVar9 = uVar9 - 0x80 & 0xffff;
            uVar6 = 0x16;
            uVar10 = 0x10;
          }
          else {
            uVar9 = 1;
            uVar6 = 0;
          }
        }
        else {
LAB_037fb892:
          uVar9 = 1;
          uVar6 = 0;
        }
      }
      else if ((int)uVar6 < DAT_037fb934) {
        if (uVar6 != 0) goto LAB_037fb892;
        uVar10 = 1;
        local_1c = DAT_037fb940;
        uVar9 = uVar9 & 0xff;
        uVar6 = 0xb;
        if ((*(ushort *)(piVar8 + 1) & 1) == 0) {
          if (*(ushort *)(iVar4 + DAT_037fb944) < 0x20) {
            uVar5 = 1;
          }
        }
        else {
          uVar5 = 2;
        }
      }
      else {
        local_1c = DAT_037fb948;
        uVar9 = uVar9 & 0xff;
        uVar6 = 5;
        uVar10 = 2;
        if (*(short *)(iVar4 + DAT_037fb944) != 0x40) {
          uVar5 = 1;
        }
      }
      if (uVar6 < uVar9) {
        uVar5 = 3;
      }
      else if ((*(ushort *)(iVar3 + 0xe) < *(ushort *)(local_1c + uVar9 * 8)) ||
              (*(ushort *)(iVar7 + 0x12) < *(ushort *)(local_1c + uVar9 * 8 + 2))) {
        uVar5 = 4;
      }
      if (uVar5 == 0) {
        *(ushort *)(piVar8 + 1) = *(ushort *)(piVar8 + 1) | uVar10;
        uVar2 = (undefined2)iVar3;
        _call_via_r2();
        *(undefined2 *)(iVar7 + 0x14) = uVar2;
        if (*(short *)(iVar7 + 0x14) == 0x80) {
          return;
        }
        if (*(short *)(iVar7 + 0x14) == 0x81) {
          *(ushort *)(piVar8 + 1) = *(ushort *)(piVar8 + 1) & ~uVar10;
          goto LAB_037fb904;
        }
      }
      else {
        *(undefined2 *)(iVar7 + 0x12) = 1;
        *(ushort *)(iVar7 + 0x14) = uVar5;
      }
    }
    else {
      *(undefined2 *)(iVar7 + 0x14) = 0xd;
    }
  }
  else {
    *(undefined2 *)(iVar7 + 0x12) = 1;
    *(undefined2 *)(iVar7 + 0x14) = 6;
  }
  *(ushort *)(piVar8 + 1) = *(ushort *)(piVar8 + 1) & ~uVar10;
  Wl_SendRecvBlockMessage(*DAT_037fb920 + DAT_037fb928,*piVar8);
LAB_037fb904:
  if (*(short *)(*DAT_037fb920 + DAT_037fb95c) != 0) {
    Wl_PostTask(2,0xb);
  }
  return;
}

/* ---------------------------------------------------------- */

void Wl_SendRecvBlockMessage(undefined4 param_1,void *param_2)

{
  int iVar1;

  iVar1 = *DAT_037fb9b8;
  if (*(short *)(iVar1 + DAT_037fb9bc) == 0) {
    iVar1 = OS_SendMessage(*(OSMessageQueue **)(iVar1 + DAT_037fb9c4),param_2,0);
    if (iVar1 == 0) {
      Wl_EnqueueRecvBlockGuarded(param_1,*DAT_037fb9b8 + DAT_037fb9c0,param_2);
    }
    else {
      Wl_DequeueBlock(param_1,param_2);
    }
  }
  else {
    Wl_EnqueueRecvBlockGuarded(param_1,iVar1 + DAT_037fb9c0,param_2);
    Wl_PostTask(2,0x13);
  }
  return;
}

/* ---------------------------------------------------------- */

void Wl_SetupMacMode(void)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  ushort *puVar3;
  int iVar4;
  int iVar5;
  uint den_lo;
  longlong lVar6;
  undefined4 local_20;
  undefined4 local_1c;

  iVar4 = *DAT_037fbc68 + DAT_037fbc6c;
  iVar5 = *DAT_037fbc68 + DAT_037fbc70;
  Wl_ResetMacState();
  thunk_RND_init((uint)*DAT_037fbc74/*MREG_MSEQ16*/ + (uint)*DAT_037fbc74 * 0x100,*DAT_037fbc74);
  *(undefined2 *)(iVar4 + 0x7c) = 1;
  if ((*(ushort *)(iVar5 + 0x1e) & 7) >> 2 == 1) {
    *(ushort *)(iVar4 + 0x7c) = *(ushort *)(iVar4 + 0x7c) | 0x20;
  }
  if (*(short *)(iVar5 + 0x18) != 0) {
    *(ushort *)(iVar4 + 0x7c) = *(ushort *)(iVar4 + 0x7c) | 0x10;
  }
  *(undefined2 *)(iVar4 + 0x12) = 0;
  *DAT_037fbc7c/*MREG_WEP_CONFIG*/ = (short)DAT_037fbc78;
  *DAT_037fbc84/*MREG_ACTZONE*/ = (short)DAT_037fbc80;
  *DAT_037fbc88/*MREG_AID*/ = 0;
  *DAT_037fbc8c/*MREG_KSID*/ = 0;
  *DAT_037fbc90/*MREG_WAKEUP_CTRL*/ = 0xf;
  thunk_InitCAM();
  thunk_InitApList();
  Wl_ConfigMacPhyByMode();
  Wl_ConfigTimingByMode();
  *DAT_037fbc94/*MREG_MDP_CONFIG*/ = (short)DAT_037fbc78;
  *DAT_037fbc98/*MREG_ISR*/ = (short)DAT_037fbc80;
  *DAT_037fbca0/*MREG_CNTOVF_IMR*/ = (short)DAT_037fbc9c;
  if ((*(ushort *)(*DAT_037fbc68 + DAT_037fbca4) & 8) == 0) {
    *DAT_037fbcac/*MREG_CNTUP_IMR*/ = 0;
  }
  else {
    *DAT_037fbcac = (ushort)DAT_037fbca8;
  }
  puVar1 = DAT_037fbcb0/*MREG_TXCONFIG*/;
  *DAT_037fbcb0 = 0;
  puVar2 = DAT_037fbcb4/*MREG_RXCONFIG*/;
  *DAT_037fbcb4 = 0;
  puVar3 = DAT_037fbcb8/*MREG_IMR*/;
  switch(*(undefined2 *)(iVar4 + 0xc)) {
  case 0:
    *DAT_037fbcb8 = 0x3f;
    *DAT_037fbcbc/*MREG_BUF_SELECT*/ = (short)DAT_037fbc80;
    *DAT_037fbcc0/*MREG_DS_MASK*/ = 8;
    *puVar1 = 0;
    *puVar2 = 0;
    *DAT_037fbcc4/*MREG_TSF_ENABLE*/ = 0;
    *DAT_037fbcc8/*MREG_CMD*/ = 1;
    Wl_SetPowerState(0x40);
    break;
  case 1:
    *DAT_037fbcb8 = (ushort)DAT_037fbccc;
    *DAT_037fbca0 = (short)DAT_037fbc9c;
    *DAT_037fbcbc = (short)DAT_037fbcd0;
    *DAT_037fbcc0 = 0xd;
    *puVar1 = (short)DAT_037fbcd4;
    *DAT_037fbcc8 = 1;
    local_20 = CONCAT22(*DAT_037fbcdc/*MREG_TSF1*/,*DAT_037fbcd8/*MREG_TSF*/);
    _local_20 = CONCAT26(*DAT_037fbce4/*MREG_TSF3*/,CONCAT24(*DAT_037fbce0/*MREG_TSF2*/,local_20));
    den_lo = (uint)*(ushort *)(iVar4 + 0x6e) * 0x400;
    lVar6 = _ull_div(local_20,local_1c,den_lo,0);
    lVar6 = _ll_mul((uint)(lVar6 + 1),(int)((ulonglong)(lVar6 + 1) >> 0x20),den_lo,0);
    local_1c._2_2_ = (undefined2)((ulonglong)lVar6 >> 0x30);
    *DAT_037fbce8/*MREG_NEXT_TBTT_TSF3*/ = local_1c._2_2_;
    local_1c._0_2_ = (undefined2)((ulonglong)lVar6 >> 0x20);
    *DAT_037fbcec/*MREG_NEXT_TBTT_TSF2*/ = (undefined2)local_1c;
    local_20._2_2_ = (undefined2)((ulonglong)lVar6 >> 0x10);
    *DAT_037fbcf0/*MREG_NEXT_TBTT_TSF1*/ = local_20._2_2_;
    local_20._0_2_ = (ushort)lVar6;
    *DAT_037fbcf4/*MREG_NEXT_TBTT_TSF*/ = (ushort)local_20 | 1;
    *DAT_037fbcc4 = 1;
    *DAT_037fbcf8/*MREG_TBTT_ENABLE*/ = 1;
    Wl_SetPowerState(0x40);
    thunk_StartBeaconFrame();
    *DAT_037fbcfc/*MREG_TXQ_OPEN*/ = 2;
    break;
  case 2:
    *DAT_037fbcb8 = (ushort)DAT_037fbd00;
    if ((*(ushort *)(*DAT_037fbc68 + DAT_037fbca4) & 0x20) != 0) {
      *puVar3 = *puVar3 | 0xc0;
    }
    if ((*(ushort *)(*DAT_037fbc68 + DAT_037fbca4) & 0x20) != 0) {
      *DAT_037fbcac = *DAT_037fbcac | 0x68;
    }
    if ((*(ushort *)(iVar4 + 100) & 1) == 0) {
      *DAT_037fbcbc = (short)DAT_037fbd08;
    }
    else {
      *DAT_037fbcbc = (short)DAT_037fbd04;
    }
    *DAT_037fbcc0 = 0xb;
    *DAT_037fbcc8 = 1;
    *DAT_037fbcc4 = 1;
    *DAT_037fbcf8 = 1;
    Wl_SetPowerState(0x20);
    break;
  case 3:
    *DAT_037fbc98 = (short)DAT_037fbc80;
    *DAT_037fbcb8 = (ushort)DAT_037fbd0c;
    if ((*(ushort *)(iVar4 + 100) & 1) == 0) {
      *DAT_037fbcbc = 1;
    }
    else {
      *DAT_037fbcbc = (short)DAT_037fbd10;
    }
    *DAT_037fbcc0 = 0xb;
    *DAT_037fbcc8 = 1;
    *DAT_037fbcc4 = 1;
    *DAT_037fbcf8 = 1;
    *DAT_037fbd14/*MREG_MP_POWER_SEQ*/ = 0;
    Wl_SetPowerState(0x20);
    break;
  case 4:
    *DAT_037fbcb8 = 0;
    *DAT_037fbca0 = 0;
    *DAT_037fbcc8 = 1;
    Wl_SetPowerState(0x20);
  }
  *DAT_037fbd14 = 0;
  thunk_WDisableTmpttPowerSave();
  *DAT_037fbcfc = 2;
  if (*(short *)(iVar4 + 0xe) == 1) {
    thunk_WSetPowerState();
  }
  thunk_WaitLoop_Rxpe();
  return;
}

/* ---------------------------------------------------------- */

void Wl_ResetMacState(void)

{
  undefined2 uVar1;
  int iVar2;

  iVar2 = *DAT_037fbdfc + DAT_037fbe00;
  thunk_ClearPeriodicTimeOut();
  thunk_ClearTimeOut();
  Wl_SetPowerState(0x20);
  *(undefined2 *)(iVar2 + 0xa4) = 0;
  *(undefined2 *)(iVar2 + 0x12) = 0;
  *DAT_037fbe04/*MREG_IMR*/ = 0;
  *DAT_037fbe08/*MREG_CMD*/ = 0;
  *DAT_037fbe0c/*MREG_TBTT_ENABLE*/ = 0;
  *DAT_037fbe10/*MREG_TSF_ENABLE*/ = 0;
  *DAT_037fbe14/*MREG_TXCONFIG*/ = 0;
  *DAT_037fbe18/*MREG_RXCONFIG*/ = 0;
  if (*(short *)(iVar2 + 0xc) == 1) {
    thunk_StopBeaconFrame();
  }
  uVar1 = (undefined2)DAT_037fbe1c;
  *DAT_037fbe20/*MREG_TXQ_CLOSE*/ = uVar1;
  *DAT_037fbe24/*MREG_TXQ_RESET*/ = uVar1;
  thunk_DeleteAllTxFrames();
  thunk_ReleaseAllWlHeapBuf();
  return;
}

/* ---------------------------------------------------------- */

void Wl_SetPowerState(uint param_1)

{
  int iVar1;

  iVar1 = *DAT_037fbed4 + DAT_037fbed8;
  if (*(ushort *)(iVar1 + 8) != param_1) {
    if (*(ushort *)(iVar1 + 8) == 0x40) {
      thunk_ClearTimeOut();
    }
    if (param_1 == 0) {
      thunk_WShutdown();
    }
    else if (param_1 == 0x10) {
      thunk_WSetForcePowerState(0);
      Wl_ResetMacState();
      thunk_WWakeUp();
    }
    else if (param_1 == 0x40) {
      if (*(short *)(iVar1 + 0xc) == 2) {
        thunk_WEnableTmpttPowerSave();
      }
      thunk_SetupPeriodicTimeOut(100,DAT_037fbedc);
    }
    *(short *)(iVar1 + 8) = (short)param_1;
  }
  return;
}

/* ---------------------------------------------------------- */

void Wl_DispatchMacInterrupts(void)

{
  ushort uVar1;
  ushort *puVar2;
  ushort *puVar3;
  uint uVar4;

  puVar3 = DAT_037fc004/*MREG_IMR*/;
  puVar2 = DAT_037fc000/*MREG_ISR*/;
  while( true ) {
    uVar1 = *puVar2 & *puVar3;
    uVar4 = (uint)uVar1;
    if (uVar4 == 0) break;
    if ((uVar1 & 0x80) != 0) {
      Wl_HandleTimingInterrupt();
    }
    if ((uVar1 & 0x40) != 0) {
      Wl_HandleBeaconMatchInterrupt();
    }
    if ((uVar4 & DAT_037fc008) != 0) {
      Wl_HandleBeaconInterrupt();
    }
    if ((uVar4 & DAT_037fc00c) != 0) {
      Wl_HandleTbttInterrupt();
    }
    if ((uVar4 & DAT_037fc010) != 0) {
      Wl_HandleConnPhaseInterrupt();
    }
    if ((uVar4 & DAT_037fc014) != 0) {
      thunk_WlIntrRfWakeup();
    }
    if ((uVar1 & 8) != 0) {
      Wl_HandleTxEndInterrupt();
    }
    if ((uVar1 & 4) != 0) {
      Wl_HandleMpTxInterrupt();
    }
    if ((uVar1 & 1) != 0) {
      Wl_ProcessRxBuffer();
    }
    if ((uVar1 & 0x30) != 0) {
      Wl_HandlePreTbttInterrupt();
    }
    if ((uVar1 & 2) != 0) {
      Wl_HandleRxEndInterrupt();
    }
    if ((uVar4 & DAT_037fc018) != 0) {
      Wl_SendMpReply(1);
    }
  }
  *DAT_037fc01c = *DAT_037fc01c | DAT_037fc020;
  return;
}

void Wl_HandleBeaconInterrupt(void)

{
  int iVar1;

  iVar1 = *DAT_037fc09c + DAT_037fc0a0;
  *DAT_037fc0a8/*MREG_ISR*/ = (short)DAT_037fc0a4;
  if ((((*(short *)(iVar1 + 8) == 0x40) && (*(short *)(iVar1 + 0x7e) != 0)) &&
      (*(short *)(iVar1 + 0x72) == *(short *)(iVar1 + 0x70))) &&
     (*(short *)(iVar1 + 0x80) = *(short *)(iVar1 + 0x80) + 1,
     *(ushort *)(iVar1 + 0x7e) < *(ushort *)(iVar1 + 0x80))) {
    *(undefined2 *)(iVar1 + 0x80) = 0;
    Wl_PostTask(1,0xd);
  }
  *(undefined2 *)(iVar1 + 0x10) = 1;
  return;
}

/* ---------------------------------------------------------- */

void Wl_HandleTbttInterrupt(void)

{
  short sVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  bool bVar8;

  iVar4 = *DAT_037fc2a0;
  iVar5 = iVar4 + DAT_037fc2a4;
  iVar6 = iVar4 + DAT_037fc2a8;
  iVar4 = iVar4 + DAT_037fc2ac;
  *DAT_037fc2b4/*MREG_ISR*/ = (short)DAT_037fc2b0;
  sVar1 = *(short *)(iVar5 + 0xc);
  if (sVar1 == 1) {
    iVar3 = *(int *)(iVar4 + 0x80) + (uint)*(ushort *)(iVar5 + 0x96);
    uVar2 = *DAT_037fc2b8;
    thunk_WL_WriteByte(iVar3 + 0x2c,uVar2 & 0xff);
    thunk_WL_WriteByte(iVar3 + 0x2d,uVar2 >> 8);
    if (*(short *)(iVar5 + 0xe) == 1) {
      *DAT_037fc2bc/*MREG_ACTZONE*/ = *(short *)(iVar6 + 0x20) + *DAT_037fc2bc + 1;
    }
    iVar5 = *DAT_037fc2a0;
    *(ushort *)(iVar5 + DAT_037fc2c8) =
         ~*(ushort *)(iVar5 + DAT_037fc2c0) | *(ushort *)(iVar5 + DAT_037fc2c4);
    if (((*DAT_037fc2cc/*MREG_TXQ_CURR*/ & 0x18) == 0) && ((*DAT_037fc2cc & 6) != 2)) {
      *(uint *)(iVar4 + 0x8c) = *(uint *)(iVar4 + 0x8c) | 2;
    }
    else {
      *(uint *)(iVar4 + 0x8c) = *(uint *)(iVar4 + 0x8c) & 0xfffffffd;
      Wl_FlushTxQueues();
    }
  }
  else {
    if (sVar1 == 2) {
      if (*(short *)(iVar5 + 0x12) == 0) {
        *DAT_037fc2bc = (short)DAT_037fc2d0;
      }
      else {
        *DAT_037fc2bc = *(short *)(iVar6 + 0x20) + *DAT_037fc2bc + 1;
      }
      if (*(short *)(iVar5 + 0x1a) == 2) {
        thunk_WSetPowerState(2);
      }
    }
    else if (sVar1 != 3) {
      return;
    }
    if (*(short *)(iVar5 + 8) == 0x40) {
      bVar8 = *(short *)(iVar5 + 0x72) == 1;
      if ((*(short *)(iVar5 + 0x14) != 0) &&
         ((*(short *)(iVar5 + 0x76) == 1 ||
          ((*(short *)(iVar5 + 0x76) == 0 && (*(short *)(iVar5 + 0x74) == 1)))))) {
        bVar8 = true;
      }
    }
    else {
      bVar8 = true;
    }
    if (bVar8) {
      *DAT_037fc2d4/*MREG_WAKEUP_CTRL*/ = *DAT_037fc2d4 | 1;
    }
    else {
      *DAT_037fc2d4 = *DAT_037fc2d4 & 0xfffe;
    }
    if (10 < *DAT_037fc2d8/*MREG_MP_TMPTT*/) {
      *DAT_037fc2dc/*MREG_MP_POWER_SEQ*/ = 0;
    }
    *(short *)(iVar5 + 0x72) = *(short *)(iVar5 + 0x72) + -1;
    if (*(short *)(iVar5 + 0x72) == 0) {
      *(undefined2 *)(iVar5 + 0x72) = *(undefined2 *)(iVar5 + 0x70);
    }
    sVar1 = *(short *)(iVar5 + 0x76);
    *(short *)(iVar5 + 0x76) = *(short *)(iVar5 + 0x76) + -1;
    if (sVar1 == 0) {
      *(short *)(iVar5 + 0x76) = *(short *)(iVar5 + 0x74) + -1;
    }
    uVar7 = 0;
    do {
      iVar6 = iVar4 + uVar7 * 0x14;
      if (((*(short *)(iVar4 + uVar7 * 0x14) != 0) &&
          (iVar3 = *(int *)(iVar6 + 0xc), *(short *)(iVar3 + 8) == 0)) &&
         ((uint)*(ushort *)(iVar5 + 0x8c) <
          (*(int *)(iVar5 + 0xa8) - (uint)*(ushort *)(iVar3 + 4) & 0xffff))) {
        thunk_ResetTxqPri(uVar7);
        **(undefined2 **)(iVar6 + 8) = 2;
        Wl_PostTask(0,0xe);
        *(short *)(iVar4 + 0xb0) = *(short *)(iVar4 + 0xb0) + 1;
      }
      uVar7 = uVar7 + 1;
    } while (uVar7 < 2);
    *DAT_037fc2e0/*MREG_TXQ_OPEN*/ = 0xd;
  }
  return;
}

/* ---------------------------------------------------------- */

void Wl_HandleConnPhaseInterrupt(void)

{
  int iVar1;

  iVar1 = *DAT_037fc334 + DAT_037fc338;
  *DAT_037fc340/*MREG_ISR*/ = (short)DAT_037fc33c;
  *DAT_037fc344/*MREG_TXQ_CLOSE*/ = 0xd;
  if (*(short *)(iVar1 + 0x1a) == 1) {
    *(undefined2 *)(iVar1 + 0x1a) = 2;
    return;
  }
  if (*(short *)(iVar1 + 0x1a) == 2) {
    *(undefined2 *)(iVar1 + 0x1a) = 0;
    return;
  }
  if ((*(short *)(iVar1 + 0xc) == 2) && (*(short *)(iVar1 + 8) != 0x40)) {
    *DAT_037fc348/*MREG_MP_POWER_SEQ*/ = 0;
  }
  return;
}

/* ---------------------------------------------------------- */

void Wl_HandlePreTbttInterrupt(void)

{
  thunk_WUpdateCounter();
  *DAT_037fc36c/*MREG_CNTOVF_ISR*/ = (short)DAT_037fc368;
  *DAT_037fc370/*MREG_ISR*/ = 0x30;
  return;
}

/* ---------------------------------------------------------- */

void Wl_HandleTxEndInterrupt(void)

{
  undefined2 *puVar1;
  int iVar2;
  short *psVar3;
  int iVar4;
  int iVar5;
  uint uVar6;

  *DAT_037fc434/*MREG_ISR*/ = 8;
  if (((*(ushort *)(*DAT_037fc438 + DAT_037fc43c) & 0x1f) >> 4 != 0) && ((*DAT_037fc440/*MREG_SIGNAL_STATE*/ & 1) == 0))
  {
    *DAT_037fc444/*MREG_ANTENNA*/ = *DAT_037fc444 ^ 1;
  }
  puVar1 = DAT_037fc454/*MREG_WEP_CONFIG*/;
  iVar2 = *DAT_037fc438;
  if ((*(ushort *)(iVar2 + DAT_037fc448) & 8) != 0) {
    iVar5 = iVar2 + DAT_037fc44c;
    iVar2 = iVar2 + DAT_037fc450;
    uVar6 = 0;
    do {
      if ((((*(short *)(iVar2 + uVar6 * 0x14) != 0) &&
           (iVar4 = *(int *)(iVar2 + uVar6 * 0x14 + 8),
           (*(ushort *)(iVar4 + 0xc) & DAT_037fc458) != 0)) &&
          ((*(ushort *)(iVar4 + 4) & 0xff) != 0)) &&
         ((psVar3 = (short *)(iVar4 + (uint)*(ushort *)(iVar4 + 10) + 5 & 0xfffffffe), *psVar3 == 0
          && (psVar3[1] == 0)))) {
        *(undefined2 *)(iVar4 + 4) = 0;
        *puVar1 = 0;
        *puVar1 = (short)DAT_037fc45c;
        *(short *)(iVar5 + 0xba) = *(short *)(iVar5 + 0xba) + 1;
      }
      uVar6 = uVar6 + 1;
    } while (uVar6 < 3);
  }
  return;
}

/* ---------------------------------------------------------- */

void Wl_HandleMpTxInterrupt(void)

{
  ushort uVar1;
  ushort uVar2;
  int *piVar3;
  uint uVar4;
  undefined2 *puVar5;
  short *psVar6;
  int iVar7;
  longlong lVar8;

  uVar4 = DAT_037fc564;
  piVar3 = DAT_037fc55c;
  iVar7 = *DAT_037fc55c + DAT_037fc560;
  psVar6 = (short *)(*DAT_037fc55c + DAT_037fc564);
  *DAT_037fc568/*MREG_ISR*/ = 4;
  puVar5 = DAT_037fc57c/*MREG_WEP_CONFIG*/;
  uVar1 = *DAT_037fc56c/*MREG_CNTUP_ISR*/;
  if (((*(ushort *)(*piVar3 + DAT_037fc570) & 8) != 0) && ((uVar1 & uVar4) != 0)) {
    uVar2 = *DAT_037fc574/*MREG_TXQ_MAP*/;
    if ((((((uVar2 & 1) == 0) || (*psVar6 == 0)) && (((uVar2 & 4) == 0 || (psVar6[10] == 0)))) &&
        (((uVar2 & 8) == 0 || (psVar6[0x14] == 0)))) && ((*DAT_037fc578/*MREG_SIGNAL_STATE*/ & 1) == 0)) {
      *DAT_037fc57c = 0;
      *puVar5 = (short)DAT_037fc580;
      *(undefined2 *)(iVar7 + 2) = 0;
    }
    else {
      uVar2 = *(ushort *)(iVar7 + 2);
      *(ushort *)(iVar7 + 2) = uVar2 + 1;
      if (0xc < uVar2) {
        *(undefined2 *)(iVar7 + 2) = 0;
        puVar5 = DAT_037fc57c;
        *DAT_037fc57c = 0;
        *puVar5 = (short)DAT_037fc580;
        *(short *)(*DAT_037fc55c + DAT_037fc584) = *(short *)(*DAT_037fc55c + DAT_037fc584) + 1;
      }
    }
  }
  if (((*(ushort *)(*DAT_037fc55c + DAT_037fc570) & 1) != 0) && ((uVar1 & 0x60) != 0)) {
    uVar1 = *DAT_037fc588/*MREG_RXBUF_CUR*/;
    lVar8 = _s32_div((uint)*DAT_037fc58c/*MREG_RXBUF_END*/ - DAT_037fc590,2);
    if (((int)lVar8 <= (int)(uint)uVar1) ||
       (lVar8 = _s32_div((uint)*DAT_037fc594/*MREG_RXBUF_STR*/ - DAT_037fc590,2), (int)(uint)uVar1 < (int)lVar8)) {
      *DAT_037fc59c/*MREG_RXBUF_WCUR*/ = *DAT_037fc598/*MREG_RXBUF_BNR*/;
      lVar8 = CONCAT44(DAT_037fc5a0,DAT_037fc5a4/*MREG_MDP_CONFIG*/);
      *DAT_037fc5a4 = (short)DAT_037fc5a0;
    }
    thunk_WCheckTxBuf((int)lVar8,(int)((ulonglong)lVar8 >> 0x20));
  }
  return;
}

/* ---------------------------------------------------------- */

void Wl_HandleRxEndInterrupt(void)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;

  piVar1 = DAT_037fc748;
  iVar5 = *DAT_037fc748 + DAT_037fc74c;
  *DAT_037fc750/*MREG_ISR*/ = 2;
  if (*(short *)(*piVar1 + DAT_037fc754) == 0x12) {
    thunk_IntrCarrierSuppresionSignal();
  }
  else {
    uVar4 = *DAT_037fc758/*MREG_TXSTATUS*/ & DAT_037fc75c;
    if (uVar4 == DAT_037fc760) {
      if ((*(uint *)(iVar5 + 0x8c) & 2) != 0) {
        Wl_FlushTxQueues();
      }
      *(int *)(*DAT_037fc748 + DAT_037fc76c) = *(int *)(*DAT_037fc748 + DAT_037fc76c) + 1;
      Wl_PostTask(0,8);
    }
    else if (uVar4 == DAT_037fc764) {
      if (*(ushort *)(iVar5 + 0x9e) <= (*(ushort *)(*(int *)(iVar5 + 0x44) + 4) & 0xff)) {
        *DAT_037fc770/*MREG_TXQ_CLOSE*/ = 2;
        *(short *)(iVar5 + 0xaa) = *(short *)(iVar5 + 0xaa) + 1;
      }
      *(short *)(*(int *)(iVar5 + 0x90) + 0x18) = *(short *)(*(int *)(iVar5 + 0x90) + 0x18) + 1;
    }
    else if (uVar4 == DAT_037fc768) {
      uVar6 = (uint)*(ushort *)(iVar5 + 0x98);
      uVar3 = (uint)*(ushort *)(*(int *)(iVar5 + 0x44) + 2);
      iVar2 = *(int *)(iVar5 + 0x90) + 0x1a;
      if (((1 < uVar3) && ((*(ushort *)(*piVar1 + DAT_037fc774) & 0x1f) >> 4 != 0)) &&
         ((*DAT_037fc778/*MREG_SIGNAL_STATE*/ & 1) == 0)) {
        *DAT_037fc77c/*MREG_ANTENNA*/ = *DAT_037fc77c ^ 1;
      }
      if ((*(ushort *)(*DAT_037fc748 + DAT_037fc780) & 0x40) != 0) {
        while (1 < uVar3) {
          uVar3 = uVar3 >> 1;
          if ((uVar3 & 1) != 0) {
            *(short *)(iVar2 + 6) = *(short *)(iVar2 + 6) + 1;
          }
          uVar6 = uVar6 >> 1;
          if ((uVar6 & 1) != 0) {
            iVar2 = iVar2 + (uint)*(ushort *)(*(int *)(iVar5 + 0x90) + 0x16);
          }
        }
      }
    }
    if ((uVar4 != DAT_037fc764) && ((*DAT_037fc784/*MREG_TXQ_MAP*/ & 2) == 0)) {
      if (*(short *)(iVar5 + 0x3c) != 0) {
        *DAT_037fc788/*MREG_TXQ_RESET*/ = 2;
        *DAT_037fc78c/*MREG_MP_POWER_SEQ*/ = 0;
        if ((*DAT_037fc750 & DAT_037fc790) == 0) {
          Wl_SendMpReply();
        }
        else {
          *(short *)(iVar5 + 0xae) = *(short *)(iVar5 + 0xae) + 1;
        }
        *(short *)(iVar5 + 0xac) = *(short *)(iVar5 + 0xac) + 1;
      }
      *DAT_037fc794/*MREG_TXQ_OPEN*/ = 2;
    }
    Wl_PostTask(0,0xe);
  }
  return;
}

/* ---------------------------------------------------------- */

void Wl_ProcessRxBuffer(void)

{
  ushort uVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  ushort *puVar6;
  ushort *puVar7;
  ushort *puVar8;
  ushort *puVar9;
  int iVar10;
  uint uVar11;
  ushort uVar12;
  int iVar13;

  iVar10 = *DAT_037fc944;
  iVar13 = iVar10 + DAT_037fc948;
  iVar3 = iVar10 + DAT_037fc94c;
  uVar2 = *(ushort *)(iVar10 + DAT_037fc950);
  *DAT_037fc954/*MREG_ISR*/ = 1;
  do {
    uVar4 = (uint)*(ushort *)(iVar3 + 4);
    uVar1 = *DAT_037fc958/*MREG_RXBUF_CUR*/;
    uVar5 = (uint)uVar1;
    if (uVar4 == uVar5) {
LAB_037fc90a:
      if ((uVar2 & 1) != 0) {
        uVar2 = *DAT_037fc958;
        iVar3 = Wl_RxCheckPending();
        if ((iVar3 != 0) && (uVar2 == *DAT_037fc958)) {
          thunk_SetFatalErr(0x20);
        }
      }
      if (*DAT_037fc988/*MREG_RXBUF_BNR*/ != *DAT_037fc958) {
        Wl_PostTask(0,0xf);
      }
      return;
    }
    if (*DAT_037fc95c/*MREG_TSF*/ < *DAT_037fc95c) {
      uVar12 = *DAT_037fc95c >> 4 | *DAT_037fc960/*MREG_TSF1*/ << 0xc;
    }
    else {
      uVar12 = *DAT_037fc95c >> 4 | *DAT_037fc960 << 0xc;
    }
    iVar10 = uVar4 * 2;
    puVar6 = (ushort *)(iVar10 + DAT_037fc964);
    puVar7 = (ushort *)Wl_WrapRxBufferOffset(puVar6 + 1);
    puVar8 = (ushort *)Wl_WrapRxBufferOffset(puVar7 + 1);
    puVar9 = (ushort *)Wl_WrapRxBufferOffset(puVar8 + 2);
    *(ushort *)(iVar10 + DAT_037fc964) =
         *(ushort *)(iVar10 + DAT_037fc964) | *puVar7 << 1 & (ushort)DAT_037fc968;
    *puVar8 = uVar12;
    uVar11 = (uint)*puVar9;
    uVar4 = (uVar11 + uVar4 * 2 + 0xf >> 2) * 2;
    if (DAT_037fc96c <= uVar4) {
      uVar4 = uVar4 - (*(ushort *)(iVar13 + 0x9a) >> 1);
    }
    if (DAT_037fc970 < uVar11) {
      *puVar6 = (ushort)DAT_037fc974;
      *(short *)(iVar13 + 0xb4) = *(short *)(iVar13 + 0xb4) + 1;
      uVar4 = uVar5;
    }
    else if (((uVar2 & 1) != 0) && (uVar4 != uVar5)) {
      uVar5 = uVar4 * 2 + DAT_037fc964;
      if (uVar5 < DAT_037fc978) {
        uVar12 = *(ushort *)(uVar5 + 6) & 0xff;
      }
      else {
        uVar12 = *(ushort *)((uVar5 - *(ushort *)(iVar13 + 0x9a)) + 6);
      }
      if (((*(ushort *)(uVar4 * 2 + DAT_037fc964) & DAT_037fc97c) != 0) ||
         (((uVar12 != 10 && (uVar12 != 0x14)) || (DAT_037fc980 < uVar11)))) {
        *(short *)(iVar13 + 0xb4) = *(short *)(iVar13 + 0xb4) + 1;
        *puVar6 = (ushort)DAT_037fc974;
        *(ushort *)(iVar3 + 4) = uVar1;
        *puVar7 = uVar1;
        goto LAB_037fc90a;
      }
    }
    if (((*puVar6 & 0xf) == 0xc) && (iVar10 = Wl_RxCheckPending(), iVar10 == 0)) {
      *(int *)(*DAT_037fc944 + DAT_037fc984) = *(int *)(*DAT_037fc944 + DAT_037fc984) + 1;
    }
    *(ushort *)(iVar3 + 4) = (ushort)uVar4;
    *puVar7 = (ushort)uVar4;
  } while( true );
}

/* ---------------------------------------------------------- */

void Wl_SendMpReply(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  uint uVar4;

  piVar1 = DAT_037fca28;
  iVar2 = *DAT_037fca28 + DAT_037fca2c;
  *DAT_037fca34/*MREG_ISR*/ = (short)DAT_037fca30;
  if (*(short *)(iVar2 + 0x3c) != 0) {
    if (((*(ushort *)(*piVar1 + DAT_037fca38) & 0x10) != 0) && (param_1 != 0)) {
      if (((*DAT_037fca40/*MREG_MAC_STATE*/ == 3) || (*DAT_037fca40 == 5)) && (*DAT_037fca3c/*MREG_TXQ_CURR*/ == 0)) {
        iVar3 = *(int *)(iVar2 + 0x44);
        iVar2 = 0;
        for (uVar4 = (uint)*(ushort *)(iVar3 + 2); uVar4 != 0; uVar4 = uVar4 >> 1) {
          iVar2 = iVar2 + (uVar4 & 1);
        }
        thunk_SetupUsTimeOut
                  ((uint)*(ushort *)(iVar3 + 10) * 4 +
                   (*(ushort *)(iVar3 + 0x24) + 10) * iVar2 + 0xc0 & 0xffff,DAT_037fca44);
        *(short *)(*DAT_037fca28 + DAT_037fca48) = *(short *)(*DAT_037fca28 + DAT_037fca48) + 1;
        return;
      }
    }
    Wl_PostTask(0,0x10);
  }
  return;
}

/* ---------------------------------------------------------- */

void Wl_HandleTimingInterrupt(void)

{
  int *piVar1;
  ushort *puVar2;
  int iVar3;

  piVar1 = DAT_037fcabc;
  iVar3 = *DAT_037fcabc + DAT_037fcac0;
  *DAT_037fcac4/*MREG_ISR*/ = 0x80;
  puVar2 = DAT_037fcad8/*MREG_JUMP_TST*/;
  if ((*(ushort *)(*piVar1 + DAT_037fcac8) & 0x20) != 0) {
    if ((((2 < (*DAT_037fcacc/*MREG_MAC_STATE*/ & 0xff)) && ((*DAT_037fcacc & 0xff) < 6)) &&
        ((*(uint *)(iVar3 + 0x58) >> 1 & DAT_037fcad4) <= (uint)*DAT_037fcad0/*MREG_WDP_CUR_BUF_ADRS*/)) &&
       ((uint)*DAT_037fcad0 <= (*(uint *)(iVar3 + 0x30) >> 1 & DAT_037fcad4))) {
      *DAT_037fcad8 = *DAT_037fcad8 | 0x80;
      *puVar2 = *puVar2 & 0xff7f;
    }
  }
  return;
}

/* ---------------------------------------------------------- */

void Wl_HandleBeaconMatchInterrupt(void)

{
  int *piVar1;
  undefined2 *puVar2;
  uint uVar3;
  int iVar4;
  ushort *puVar5;
  short *psVar6;
  short *psVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;

  piVar1 = DAT_037fcc5c;
  iVar9 = *DAT_037fcc5c + DAT_037fcc60;
  iVar10 = *DAT_037fcc5c + DAT_037fcc64;
  *DAT_037fcc68/*MREG_ISR*/ = 0x40;
  if ((*(ushort *)(*piVar1 + DAT_037fcc6c) & 0x20) == 0) {
    return;
  }
  if (*(ushort *)(iVar10 + 0xa6) != DAT_037fcc70) {
    return;
  }
  if ((*DAT_037fcc74/*MREG_SIGNAL_STATE*/ & 3) != 3) {
    return;
  }
  if ((uint)*DAT_037fcc78/*MREG_WDP_CUR_BUF_ADRS*/ < (*DAT_037fcc7c/*MREG_RXBUF_STR*/ >> 1 & DAT_037fcc80)) {
    return;
  }
  uVar3 = (uint)*DAT_037fcc84/*MREG_RXBUF_CUR*/;
  iVar4 = Wl_WrapRxBufferOffset(uVar3 * 2 + DAT_037fcc88 + 8);
  puVar5 = (ushort *)Wl_WrapRxBufferOffset(iVar4 + 4);
  if ((*puVar5 & DAT_037fcc8c) != DAT_037fcc90) {
    return;
  }
  iVar4 = Wl_WrapRxBufferOffset(puVar5 + 1);
  iVar11 = (uint)*DAT_037fcc94/*MREG_TSF*/ - DAT_037fcc98;
  while( true ) {
    uVar8 = *DAT_037fcc78 - uVar3 & 0xffff;
    if ((uVar8 & DAT_037fcc9c) != 0) {
      uVar8 = uVar8 + (*(ushort *)(iVar9 + 0x9a) >> 1) & 0xffff;
    }
    if (0xe < uVar8) break;
    if (0x40 < ((uint)*DAT_037fcc94 - iVar11 & 0xffff)) {
      return;
    }
  }
  psVar7 = (short *)(iVar4 + 8);
  uVar8 = 0;
  while( true ) {
    if (2 < uVar8) {
      puVar5 = (ushort *)Wl_WrapRxBufferOffset(psVar7 + 5);
      while( true ) {
        uVar8 = *DAT_037fcc78 - uVar3 & 0xffff;
        if ((uVar8 & DAT_037fcc9c) != 0) {
          uVar8 = uVar8 + (*(ushort *)(iVar9 + 0x9a) >> 1) & 0xffff;
        }
        if (0x14 < uVar8) break;
        if (0x70 < ((uint)*DAT_037fcc94 - iVar11 & 0xffff)) {
          return;
        }
      }
      if ((*puVar5 & *(ushort *)(iVar10 + 0xa2)) != 0) {
        return;
      }
      *(undefined2 *)(iVar10 + 0xa6) = *DAT_037fcca0/*MREG_KEYOUT_ADRS*/;
      *DAT_037fcca4/*MREG_TXQ_RESET*/ = 0x40;
      *(short *)(iVar9 + 0xbe) = *(short *)(iVar9 + 0xbe) + 1;
      puVar5 = DAT_037fcca8/*MREG_JUMP_TST*/;
      do {
      } while ((*DAT_037fcc74 & 3) == 3);
      *DAT_037fcca8 = *DAT_037fcca8 | 0x40;
      *puVar5 = *puVar5 & 0xffbf;
      puVar2 = DAT_037fccac/*MREG_MAIN_ST*/;
      *DAT_037fccac = 8;
      *puVar2 = 0;
      thunk_MultiPollRevicedClearSeq();
      return;
    }
    psVar6 = (short *)Wl_WrapRxBufferOffset(psVar7);
    psVar7 = psVar6 + 1;
    if (*psVar6 != *(short *)(iVar9 + uVar8 * 2 + 100)) break;
    uVar8 = uVar8 + 1;
  }
  return;
}

/* ---------------------------------------------------------- */

void Wl_FlushTxQueues(void)

{
  short sVar1;
  short sVar2;
  undefined2 *puVar3;

  puVar3 = (undefined2 *)(*DAT_037fcd18 + DAT_037fcd1c);
  thunk_ResetTxqPri(1);
  thunk_ResetTxqPri(0);
  sVar1 = **(short **)(puVar3 + 0xe);
  if (sVar1 == 0) {
    puVar3[10] = 0;
  }
  sVar2 = **(short **)(puVar3 + 4);
  if (sVar2 == 0) {
    *puVar3 = 0;
  }
  if (sVar2 != 0 || sVar1 != 0) {
    Wl_PostTask(0,0xe);
  }
  Wl_PostTask(0,0x14);
  return;
}

/* ---------------------------------------------------------- */

void Wl_PollAndSendMpReply(void)

{
  short sVar1;
  short *psVar2;
  uint intr;
  int iVar3;

  intr = OS_DisableIrqMask(DAT_037fcd6c);
  psVar2 = DAT_037fcd70/*MREG_CURR_SEQCTRL*/;
  sVar1 = *DAT_037fcd70;
  *DAT_037fcd78/*MREG_JUMP_TST*/ = (short)DAT_037fcd74;
  iVar3 = 100;
  while ((iVar3 != 0 && (sVar1 == *psVar2))) {
    iVar3 = iVar3 + -1;
  }
  *DAT_037fcd78 = 0;
  Wl_SendMpReply();
  OS_EnableIrqMask(intr);
  return;
}

/* ---------------------------------------------------------- */

uint Wl_WrapRxBufferOffset(uint param_1)

{
  if (DAT_037fcd90/*W_RAM_MAC_WORK*/ <= param_1) {
    param_1 = param_1 - *(ushort *)(*DAT_037fcd94 + DAT_037fcd98);
  }
  return param_1;
}

/* ---------------------------------------------------------- */

undefined4 Wl_RxCheckPending(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;

  iVar3 = *DAT_037fcdd0 + DAT_037fcdd4;
  iVar1 = thunk_CheckKeyTxEndMain(iVar3 + 0x50);
  if (iVar1 == 0) {
    iVar1 = thunk_CheckKeyTxEndMain(iVar3 + 100);
    if (iVar1 == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

/* ---------------------------------------------------------- */

void Wl_RxNotifyArm9(void)

{
  if (*(short *)(*DAT_037fce18 + DAT_037fce1c) != 0) {
    thunk_UpdateGameInfoElement();
  }
  if ((*(ushort *)(*DAT_037fce18 + DAT_037fce20) & 0x7f) >> 6 != 0) {
    thunk_MLME_IssueBeaconSendIndication();
  }
  return;
}

/* ---------------------------------------------------------- */

void Wl_ConfigMacPhyByMode(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  void *destp;
  int iVar4;
  int iVar5;
  int iVar6;

  iVar5 = *DAT_037fd608;
  destp = (void *)(iVar5 + DAT_037fd60c);
  iVar4 = iVar5 + DAT_037fd610;
  iVar6 = iVar5 + DAT_037fd614;
  MIi_CpuClear32(0,destp,0xb4);
  *(undefined2 *)(iVar5 + DAT_037fd60c) = 0;
  *(undefined4 *)((int)destp + 0xc) = 0;
  *(undefined2 *)((int)destp + 0x14) = 0;
  *(undefined4 *)((int)destp + 0x20) = 0;
  *(undefined2 *)((int)destp + 0x28) = 0;
  *(undefined4 *)((int)destp + 0x34) = 0;
  uVar1 = (undefined2)DAT_037fd618;
  *(undefined2 *)((int)destp + 0xa4) = uVar1;
  *(undefined2 *)((int)destp + 0xa6) = uVar1;
  switch(*(undefined2 *)(iVar4 + 0xc)) {
  case 0:
    *(undefined4 *)((int)destp + 8) = DAT_037fd61c;
    *(undefined4 *)((int)destp + 0x1c) = DAT_037fd620;
    *(undefined4 *)((int)destp + 0x30) = DAT_037fd624;
    *(undefined4 *)((int)destp + 0x10) = DAT_037fd628;
    *(undefined4 *)((int)destp + 0x24) = DAT_037fd62c;
    *(undefined4 *)((int)destp + 0x38) = DAT_037fd630;
    uVar1 = (undefined2)DAT_037fd634;
    *DAT_037fd638 = uVar1;
    uVar2 = (undefined2)DAT_037fd63c;
    *DAT_037fd640 = uVar2;
    *DAT_037fd644 = uVar1;
    *DAT_037fd648 = uVar2;
    *DAT_037fd64c = uVar1;
    *DAT_037fd650 = uVar2;
    *(undefined2 *)(iVar4 + 0x8a) = 8;
    *DAT_037fd654/*MREG_TXQ_OPEN*/ = 1;
    break;
  case 1:
    *(undefined4 *)((int)destp + 8) = DAT_037fd658;
    *(undefined4 *)((int)destp + 0x1c) = DAT_037fd65c;
    *(undefined4 *)((int)destp + 0x30) = DAT_037fd660;
    *(undefined4 *)((int)destp + 0x10) = DAT_037fd628;
    *(undefined4 *)((int)destp + 0x24) = DAT_037fd62c;
    *(undefined4 *)((int)destp + 0x38) = DAT_037fd664;
    uVar3 = DAT_037fd668;
    *(undefined4 *)((int)destp + 0x80) = DAT_037fd668;
    *(undefined4 *)((int)destp + 0x44) = DAT_037fd624;
    uVar1 = (undefined2)DAT_037fd634;
    *DAT_037fd66c = uVar1;
    uVar2 = (undefined2)DAT_037fd63c;
    *DAT_037fd670 = uVar2;
    *DAT_037fd674 = uVar1;
    *DAT_037fd678 = uVar2;
    *DAT_037fd67c = uVar1;
    *DAT_037fd680 = uVar2;
    *DAT_037fd684 = uVar1;
    *DAT_037fd688 = uVar2;
    *DAT_037fd68c = uVar1;
    *DAT_037fd690 = uVar2;
    *(short *)(iVar4 + 0x8a) = (short)DAT_037fd694;
    *(undefined4 *)((int)destp + 0x80) = uVar3;
    thunk_MakeBeaconFrame();
    break;
  case 2:
    *(undefined4 *)((int)destp + 8) = DAT_037fd698;
    *(undefined4 *)((int)destp + 0x1c) = DAT_037fd69c;
    *(undefined4 *)((int)destp + 0x30) = DAT_037fd6a0;
    *(undefined4 *)((int)destp + 0x10) = DAT_037fd628;
    *(undefined4 *)((int)destp + 0x24) = DAT_037fd62c;
    *(undefined4 *)((int)destp + 0x38) = DAT_037fd630;
    *(undefined4 *)((int)destp + 0x58) = DAT_037fd624;
    *(undefined2 **)((int)destp + 0x6c) = DAT_037fd66c;
    uVar1 = (undefined2)DAT_037fd634;
    *DAT_037fd6a4 = uVar1;
    uVar2 = (undefined2)DAT_037fd63c;
    *DAT_037fd6a8 = uVar2;
    *DAT_037fd6ac = uVar1;
    *DAT_037fd6b0 = uVar2;
    *DAT_037fd6b4 = uVar1;
    *DAT_037fd6b8 = uVar2;
    *DAT_037fd6bc = uVar1;
    *DAT_037fd6c0 = uVar2;
    *DAT_037fd6c4 = uVar1;
    *DAT_037fd6c8 = uVar2;
    *(short *)(iVar4 + 0x8a) = (short)DAT_037fd6cc;
    *DAT_037fd654 = 0xd;
    break;
  case 3:
    *(undefined4 *)((int)destp + 8) = DAT_037fd61c;
    *(undefined4 *)((int)destp + 0x1c) = DAT_037fd620;
    *(undefined4 *)((int)destp + 0x30) = DAT_037fd624;
    *(undefined4 *)((int)destp + 0x10) = DAT_037fd628;
    *(undefined4 *)((int)destp + 0x24) = DAT_037fd62c;
    *(undefined4 *)((int)destp + 0x38) = DAT_037fd630;
    uVar1 = (undefined2)DAT_037fd634;
    *DAT_037fd638 = uVar1;
    uVar2 = (undefined2)DAT_037fd63c;
    *DAT_037fd640 = uVar2;
    *DAT_037fd644 = uVar1;
    *DAT_037fd648 = uVar2;
    *DAT_037fd64c = uVar1;
    *DAT_037fd650 = uVar2;
    *(short *)(iVar4 + 0x8a) = (short)DAT_037fd6cc;
    *DAT_037fd654 = 0xd;
  }
  if (*(short *)(iVar6 + 0x18) != 0) {
    *(ushort *)(iVar4 + 0x8a) = *(ushort *)(iVar4 + 0x8a) | (ushort)DAT_037fd6d0;
  }
  return;
}

/* ---------------------------------------------------------- */

void Wl_ConfigTimingByMode(void)

{
  undefined2 uVar1;
  undefined2 *destp;
  uint unaff_r5;
  int iVar2;

  iVar2 = *DAT_037fd780 + DAT_037fd784;
  destp = (undefined2 *)(*DAT_037fd780 + DAT_037fd788);
  MIi_CpuClear32(0,destp,0x50);
  *DAT_037fd790/*MREG_MDP_CONFIG*/ = (short)DAT_037fd78c;
  switch(*(undefined2 *)(*DAT_037fd780 + DAT_037fd794)) {
  case 0:
    unaff_r5 = DAT_037fd798;
    break;
  case 1:
    unaff_r5 = DAT_037fd79c;
    break;
  case 2:
    unaff_r5 = DAT_037fd7a0;
    break;
  case 3:
    unaff_r5 = DAT_037fd798;
  }
  *DAT_037fd7a8/*MREG_RXBUF_STR*/ = (short)unaff_r5 + (short)DAT_037fd7a4;
  uVar1 = (undefined2)((unaff_r5 & 0x1ffff) >> 1);
  *DAT_037fd7ac/*MREG_RXBUF_WCUR*/ = uVar1;
  *DAT_037fd7b4/*MREG_RXBUF_END*/ = (short)DAT_037fd7b0;
  *DAT_037fd7b8/*MREG_RXBUF_BNR*/ = uVar1;
  destp[2] = uVar1;
  *destp = (short)DAT_037fd7bc;
  *(short *)(iVar2 + 0x9a) = (short)DAT_037fd7c0 - (short)unaff_r5;
  *DAT_037fd7c8/*MREG_RDMA_JUMP*/ = (short)DAT_037fd7c4;
  *DAT_037fd790 = (short)DAT_037fd7cc;
  return;
}
