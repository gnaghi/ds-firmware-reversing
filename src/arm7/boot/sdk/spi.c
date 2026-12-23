/* arm7boot (Part 2) -- sdk/spi.c  [NitroSDK SDK CODE (to be LINKED via lib*_sp.a, do not reimplement)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


void Spi_WriteMaskedReg(ushort mask,ushort value)

{
  *DAT_03802168/*REG_RCNT*/ = value | ~mask & *DAT_03802168;
  return;
}

/* ---------------------------------------------------------- */

void Spi_PxiRecvDispatch(int tag,uint data,int err)

{
  if (err == 0) {
    if (tag == 4) {
      NVRAM_AnalyzeCommand(data);
    }
    else if (tag == 6) {
      TP_AnalyzeCommand(data);
    }
    else if (tag == 8) {
      Pm_PxiRecvCallback(data);
    }
  }
  return;
}

/* ---------------------------------------------------------- */

int Spi_SendCommandToThread(uint device,uint command,uint argc,uint arg0,uint arg1)

{
  int iVar1;
  uint state;
  uint *puVar2;
  uint local_8;
  uint local_4;

  local_8._0_2_ = (ushort)argc;
  if ((ushort)local_8 < 5) {
    local_8 = argc;
    local_4 = arg0;
    state = thunk_OS_DisableInterrupts();
    *(uint *)(DAT_03802e24 + *(int *)(DAT_03802e20 + 0x54) * 0x18) = device;
    *(uint *)(DAT_03802e28 + *(int *)(DAT_03802e20 + 0x54) * 0x18) = command;
    puVar2 = &local_8;
    for (iVar1 = 0; puVar2 = puVar2 + 1, iVar1 < (int)(local_8 & 0xffff); iVar1 = iVar1 + 1) {
      *(uint *)(iVar1 * 4 + DAT_03802e2c + *(int *)(DAT_03802e20 + 0x54) * 0x18 + DAT_03802e30) =
           *puVar2;
    }
    iVar1 = *(int *)(DAT_03802e20 + 0x54);
    *(uint *)(DAT_03802e20 + 0x54) = iVar1 + 1U & 0xf;
    thunk_OS_RestoreInterrupts(state);
    iVar1 = OS_SendMessage(DAT_03802e34,(void *)(DAT_03802e24 + iVar1 * 0x18),0);
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}

/* ---------------------------------------------------------- */

void Tp_NotifyCommandDone(int command)

{
  undefined4 *puVar1;

  puVar1 = DAT_03802e58;
  if (DAT_03802e58[1] == command) {
    DAT_03802e58[1] = 5;
    *puVar1 = 0;
    OS_WakeupThread(DAT_03802e5c);
  }
  return;
}

/* ---------------------------------------------------------- */

void Spi_SetDeviceBusy(uint device)

{
  undefined4 *puVar1;

  puVar1 = DAT_03802e6c;
  *DAT_03802e6c = 1;
  puVar1[1] = device;
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int Spi_IsDeviceFree(void)

{
  if (*DAT_03802e80 == 0) {
    return 1;
  }
  return 0;
}

/* ---------------------------------------------------------- */

/* WARNING: Removing unreachable block (ram,0x03802e9c) */

void SPIi_ReturnResult(uint command,uint data)

{
  int iVar1;
  uint uVar2;
  int unaff_r5;

  uVar2 = command & 0x70;
  if (uVar2 < 0x21) {
    if (uVar2 < 0x20) {
      if ((uVar2 == 0) || (uVar2 == 0x10)) {
        unaff_r5 = 6;
      }
      goto LAB_03802ec2;
    }
LAB_03802ec0:
    unaff_r5 = 4;
  }
  else {
    if (uVar2 < 0x61) {
      if (uVar2 < 0x60) {
        if (uVar2 != 0x30) goto LAB_03802ec2;
        goto LAB_03802ec0;
      }
    }
    else if (uVar2 != 0x70) goto LAB_03802ec2;
    unaff_r5 = 8;
  }
LAB_03802ec2:
  uVar2 = (command & 0xff | 0x80) << 8 | DAT_03802eec;
  do {
    iVar1 = PXI_SendWordByFifo(unaff_r5,uVar2 | data & 0xff,0);
  } while (iVar1 < 0);
  return;
}

/* ---------------------------------------------------------- */

void Nvram_NotifyCommandDone(int command)

{
  int *piVar1;
  uint state;

  if (((*DAT_03802f2c != 0) && (DAT_03802f2c[1] == 4)) && (*(int *)(DAT_03802f30 + 0x5c) == command)
     ) {
    state = thunk_OS_DisableInterrupts();
    piVar1 = DAT_03802f2c;
    DAT_03802f2c[1] = 5;
    *piVar1 = 0;
    *(undefined4 *)(DAT_03802f30 + 0x5c) = 0;
    thunk_OS_RestoreInterrupts(state);
    OS_WakeupThread(DAT_03802f34);
  }
  return;
}

/* ---------------------------------------------------------- */

/* SPI_Init (NitroSDK): ARM7 SPI bus init. Singleton (DAT_03803014). Registers a shared PXI
   callback (DAT_0380301c) for the 3 devices of the SPI bus: PXI tags 6=TOUCHPANEL, 8=PM (power mgmt),
   4=NVRAM (firmware flash). Creates the context (table 0x10 x 0x18) and a service thread
   (OS_CreateThread via OS_CreateThread->...). See include/nitro/spi. */

void SPI_Init(uint priority)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;

  if (*DAT_03803014 == 0) {
    *DAT_03803014 = 1;
    puVar1 = DAT_03803018;
    *DAT_03803018 = 0;
    puVar1[1] = 5;
    TP_Init();
    NVRAM_Init();
    Pm_ResetPxiState();
    PXI_Init();
    PXI_SetFifoRecvCallback(6,DAT_0380301c);
    PXI_SetFifoRecvCallback(8,DAT_0380301c);
    PXI_SetFifoRecvCallback(4,DAT_0380301c);
    OS_InitMessageQueue(DAT_03803020,DAT_03803024,0x10);
    iVar2 = DAT_03803028;
    iVar3 = 0;
    do {
      MI_CpuFill8((void *)(iVar2 + iVar3 * 0x18),'\0',0x18);
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0x10);
    *(undefined4 *)(DAT_0380302c + 0x54) = 0;
    *(undefined2 *)(DAT_03803030 + 0x18) = 0;
    OS_CreateThread(DAT_03803038,DAT_0380303c,(void *)0x0,DAT_03803020,DAT_03803034,priority);
    OS_WakeupThreadDirect(DAT_03803038);
  }
  return;
}

/* ---------------------------------------------------------- */

void Tp_CmdSetupStability(int retry,int range)

{
  int iVar1;

  iVar1 = DAT_03803080;
  if (retry == 0) {
    SPIi_ReturnResult(3,2);
  }
  else if (range == 0) {
    SPIi_ReturnResult(3,2);
  }
  else {
    *(int *)(DAT_03803080 + 0x24) = retry;
    *(int *)(iVar1 + 0x28) = range;
    SPIi_ReturnResult(3,0);
  }
  return;
}

/* ---------------------------------------------------------- */

void Nvram_CmdReadStatus(uint command)

{
  int iVar1;
  uint uVar2;
  uint in_stack_fffffff0;

  iVar1 = Spi_SendCommandToThread(0,0x10,1,command,in_stack_fffffff0);
  if (iVar1 == 0) {
    uVar2 = in_stack_fffffff0 & DAT_038030cc | DAT_038030d0;
    *DAT_038030d4 = (short)uVar2;
    *DAT_038030d8 = (short)(uVar2 >> 0x10);
    SPIi_ReturnResult(0x10,command & 0xff);
  }
  return;
}

/* ---------------------------------------------------------- */

void TP_ExecuteProcess(uint *cmd)

{
  uint uVar1;
  void *arg;
  int iVar2;
  longlong lVar3;
  undefined2 local_1c;
  undefined2 local_1a;

  uVar1 = cmd[1];
  if (uVar1 < 3) {
    if (uVar1 != 0) {
      if (uVar1 == 1) {
        if (*(int *)(DAT_03803220 + 0x20) == 1) {
          for (arg = (void *)0x0; arg < (void *)cmd[2]; arg = (void *)((int)arg + 1)) {
            iVar2 = DAT_03803220 + (int)arg * 2;
            lVar3 = _u32_div(DAT_0380322c * (int)arg,cmd[2]);
            lVar3 = _u32_div(cmd[3] + (int)lVar3,DAT_0380322c);
            *(short *)(iVar2 + 0xcc) = (short)((ulonglong)lVar3 >> 0x20);
            OS_SetPeriodicAlarm((OSAlarm *)(DAT_03803230 + (int)arg * 0x28),
                                (int)*(short *)(iVar2 + 0xcc),0,DAT_03803234,arg);
          }
          SPIi_ReturnResult(cmd[1] & 0xffff,0);
          *(undefined4 *)(DAT_03803220 + 0x20) = 2;
          return;
        }
        SPIi_ReturnResult(1,3);
        return;
      }
      if (uVar1 != 2) {
        return;
      }
      if (*(int *)(DAT_03803220 + 0x20) == 3) {
        OS_CancelAlarms(DAT_03803238);
        SPIi_ReturnResult(cmd[1] & 0xffff,0);
        *(undefined4 *)(DAT_03803220 + 0x20) = 0;
        return;
      }
      SPIi_ReturnResult(2,3);
      return;
    }
  }
  else {
    if (uVar1 != 0x10) {
      return;
    }
    if (*(int *)(DAT_03803220 + 0x20) != 2) {
      return;
    }
  }
  uVar1 = thunk_OS_DisableInterrupts();
  iVar2 = Spi_IsDeviceFree();
  if (iVar2 == 0) {
    thunk_OS_RestoreInterrupts(uVar1);
    SPIi_ReturnResult(cmd[1] & 0xffff,4);
  }
  else {
    Spi_SetDeviceBusy(0);
    thunk_OS_RestoreInterrupts(uVar1);
    TP_ExecSampling((uint *)&local_1c,*(int *)(DAT_03803220 + 0x28),*(uint *)(DAT_03803220 + 0x24));
    *DAT_03803224 = local_1c;
    *DAT_03803228 = local_1a;
    if (cmd[1] == 0) {
      SPIi_ReturnResult(0,0);
    }
    else {
      SPIi_ReturnResult(cmd[1] & 0xffff,cmd[2] & 0xff);
    }
    Tp_NotifyCommandDone(0);
  }
  return;
}

/* ---------------------------------------------------------- */

void TP_AnalyzeCommand(uint command)

{
  ushort *puVar1;
  uint uVar2;
  uint arg0;
  int iVar3;
  uint command_00;
  uint in_stack_fffffff0;

  puVar1 = DAT_0380336c;
  if ((command & DAT_03803368) != 0) {
    iVar3 = 0;
    do {
      puVar1[iVar3] = 0;
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0x10);
  }
  puVar1 = DAT_0380336c;
  DAT_0380336c[(command & DAT_03803370) >> 0x10] = (ushort)command;
  if ((command & DAT_03803374) != 0) {
    uVar2 = (uint)*puVar1;
    arg0 = uVar2 & DAT_03803378;
    command_00 = arg0 >> 8;
    switch(command_00) {
    case 0:
      iVar3 = Spi_SendCommandToThread(0,command_00,0,arg0,in_stack_fffffff0);
      if (iVar3 == 0) {
        SPIi_ReturnResult(command_00,4);
      }
      break;
    case 1:
      if (*(int *)(puVar1 + 0x10) == 0) {
        if (((*puVar1 & 0xff) == 0) || (4 < (uVar2 & 0xff))) {
          SPIi_ReturnResult(command_00,2);
        }
        else if (puVar1[1] < DAT_0380337c) {
          iVar3 = Spi_SendCommandToThread(0,command_00,2,uVar2 & 0xff,(uint)puVar1[1]);
          if (iVar3 == 0) {
            SPIi_ReturnResult(command_00,4);
          }
          else {
            puVar1 = DAT_0380336c;
            puVar1[0x10] = 1;
            puVar1[0x11] = 0;
          }
        }
        else {
          SPIi_ReturnResult(command_00,2);
        }
      }
      else {
        SPIi_ReturnResult(command_00,3);
      }
      break;
    case 2:
      if (*(int *)(puVar1 + 0x10) == 2) {
        iVar3 = Spi_SendCommandToThread(0,command_00,0,arg0,in_stack_fffffff0);
        if (iVar3 == 0) {
          SPIi_ReturnResult(command_00,4);
        }
        else {
          puVar1 = DAT_0380336c;
          puVar1[0x10] = 3;
          puVar1[0x11] = 0;
        }
      }
      else {
        SPIi_ReturnResult(command_00,3);
      }
      break;
    case 3:
      Tp_CmdSetupStability(uVar2 & 0xff,(uint)puVar1[1]);
      break;
    default:
      SPIi_ReturnResult(command_00,1);
    }
  }
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void TP_Init(void)

{
  int iVar1;
  ushort *puVar2;
  ushort uVar3;
  int iVar4;
  OSAlarm *alarm;

  iVar1 = DAT_03803444;
  iVar4 = 0;
  *(undefined4 *)(DAT_03803444 + 0x20) = 0;
  *(undefined4 *)(iVar1 + 0x28) = 0x1e;
  *(undefined4 *)(iVar1 + 0x24) = 5;
  do {
    *(undefined2 *)(iVar1 + iVar4 * 2) = 0;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x10);
  uVar3 = OSi_GetAlarmVCount();
  if (uVar3 == 0) {
    OS_InitAlarm();
  }
  iVar1 = DAT_03803448;
  iVar4 = 0;
  do {
    alarm = (OSAlarm *)(iVar1 + iVar4 * 0x28);
    OS_CreateAlarm(alarm);
    OS_SetAlarmTag(alarm,DAT_0380344c);
    puVar2 = DAT_03803450/*REG_SPICNT*/;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 4);
  while ((*puVar2 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *puVar2 = (ushort)DAT_03803454;
  *DAT_03803458/*REG_SPIDATA*/ = 0x84;
  puVar2 = DAT_03803450;
  while ((*puVar2 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *DAT_03803458 = 0;
  puVar2 = DAT_03803450;
  while ((*puVar2 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *puVar2 = (ushort)DAT_0380345c;
  *DAT_03803458 = 0;
  puVar2 = DAT_03803450;
  while ((*puVar2 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  return;
}

/* ---------------------------------------------------------- */

void TP_ExecSampling(uint *result,int range,uint avg)

{
  ushort *puVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  ushort local_18 [2];

  if (range < 0) {
    range = -range;
  }
  iVar2 = TPi_DetectTouch();
  if (iVar2 == 0) {
    *result = *result & DAT_038035c8;
    *result = *result & DAT_038035cc;
    *result = *result & DAT_038035d0;
    *result = *result & DAT_038035d4 | DAT_038035d8;
    *DAT_038035dc = 0;
  }
  else {
    uVar3 = TPi_DetectPos(local_18,range,avg,0);
    *result = *result & DAT_038035d4 | (uVar3 & 3) << 0x19;
    *result = *result & DAT_038035c8 | local_18[0] & DAT_038035e0;
    iVar4 = TPi_DetectPos(local_18,range,avg,1);
    if (iVar4 == 2) {
      uVar3 = *result;
      if ((uVar3 & 0x7ffffff) >> 0x19 == 1) {
        *result = uVar3 & DAT_038035d4 | DAT_038035d8;
      }
      else {
        *result = uVar3 & DAT_038035d4 | DAT_038035e4/*REG_DISPCNT*/;
      }
    }
    *result = *result & DAT_038035cc | (local_18[0] & DAT_038035e0) << 0xc;
    *DAT_038035ec/*REG_SPICNT*/ = (ushort)DAT_038035e8;
    iVar4 = 0;
    do {
      *DAT_038035f0/*REG_SPIDATA*/ = 0;
      while ((*DAT_038035ec & 0x80) != 0) {
        SVC_WaitByLoop(1);
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < 0xc);
    *DAT_038035ec = (ushort)DAT_038035f4;
    *DAT_038035f0 = 0;
    puVar1 = DAT_038035ec;
    while ((*puVar1 & 0x80) != 0) {
      SVC_WaitByLoop(1);
    }
    if (iVar2 == 2) {
      *result = *result & DAT_038035d4 | DAT_038035d8;
    }
    iVar2 = TPi_DetectTouch();
    if (iVar2 == 0) {
      *result = *result & DAT_038035d0;
      *DAT_038035dc = 0;
    }
    else if (iVar2 == 1) {
      *result = *result | DAT_038035f8;
      *DAT_038035dc = 1;
    }
    else if (iVar2 == 2) {
      *result = *result | DAT_038035f8;
      *result = *result & DAT_038035d4 | DAT_038035d8;
      *DAT_038035dc = 0;
    }
    else {
      OS_Terminate();
    }
  }
  return;
}

/* ---------------------------------------------------------- */

int TPi_DetectPos(ushort *out,int range,int avg,int axis)

{
  ushort uVar1;
  ushort *puVar2;
  uint uVar3;
  ushort uVar4;
  int num;
  int iVar5;
  longlong lVar6;
  uint local_20 [3];

  if (axis == 0) {
    uVar4 = 0xd1;
    iVar5 = 1;
  }
  else {
    uVar4 = 0x91;
    iVar5 = 2;
  }
  while (puVar2 = DAT_03803800/*REG_SPICNT*/, (*DAT_03803800 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *DAT_03803800 = (ushort)DAT_03803804;
  *DAT_03803808/*REG_SPIDATA*/ = uVar4;
  while ((*puVar2 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *DAT_03803808 = 0;
  puVar2 = DAT_03803800;
  while ((*puVar2 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  local_20[0] = (*DAT_03803808 & 0xff) << 8;
  *DAT_03803808 = uVar4;
  puVar2 = DAT_03803800;
  while ((*puVar2 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  local_20[0] = (int)((local_20[0] | *DAT_03803808 & 0xff) & DAT_0380380c) >> 3;
  *DAT_03803808 = 0;
  puVar2 = DAT_03803800;
  while ((*puVar2 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  local_20[1] = (*DAT_03803808 & 0xff) << 8;
  *DAT_03803808 = uVar4;
  puVar2 = DAT_03803800;
  while ((*puVar2 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  local_20[1] = (int)((local_20[1] | *DAT_03803808 & 0xff) & DAT_0380380c) >> 3;
  if (avg == 0) {
    *out = (ushort)((int)(local_20[0] + local_20[1]) >> 1);
    iVar5 = 0;
  }
  num = 0;
  do {
    if (avg <= num) {
LAB_038037c0:
      if (iVar5 != 0) {
        *out = (ushort)((int)(local_20[0] + local_20[1]) >> 1);
      }
      puVar2 = DAT_03803800;
      *DAT_03803800 = (ushort)DAT_03803810;
      *DAT_03803808 = 0;
      while ((*puVar2 & 0x80) != 0) {
        SVC_WaitByLoop(1);
      }
      *out = *out & 0xfff8;
      return iVar5;
    }
    *DAT_03803808 = 0;
    while ((*DAT_03803800 & 0x80) != 0) {
      SVC_WaitByLoop(1);
    }
    uVar1 = *DAT_03803808;
    *DAT_03803808 = uVar4;
    while ((*DAT_03803800 & 0x80) != 0) {
      SVC_WaitByLoop(1);
    }
    uVar3 = (int)(((uVar1 & 0xff) << 8 | *DAT_03803808 & 0xff) & DAT_0380380c) >> 3;
    if ((((-range <= (int)(local_20[0] - uVar3)) && ((int)(local_20[0] - uVar3) <= range)) &&
        (-range <= (int)(local_20[1] - uVar3))) && ((int)(local_20[1] - uVar3) <= range)) {
      lVar6 = _s32_div(num + 1,2);
      *out = (ushort)((int)(uVar3 + local_20[(int)((ulonglong)lVar6 >> 0x20)]) >> 1);
      iVar5 = 0;
      goto LAB_038037c0;
    }
    lVar6 = _s32_div(num,2);
    local_20[(int)((ulonglong)lVar6 >> 0x20)] = uVar3;
    num = num + 1;
  } while( true );
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int TPi_DetectTouch(void)

{
  ushort *puVar1;
  int iVar2;

  RtcWaitReady((ushort)DAT_03803930);
  puVar1 = DAT_03803934/*REG_SPICNT*/;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *puVar1 = (ushort)DAT_03803938;
  *DAT_0380393c/*REG_SPIDATA*/ = 0x84;
  puVar1 = DAT_03803934;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *DAT_0380393c = 0;
  puVar1 = DAT_03803934;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  *puVar1 = (ushort)DAT_03803940;
  *DAT_0380393c = 0;
  puVar1 = DAT_03803934;
  while ((*puVar1 & 0x80) != 0) {
    SVC_WaitByLoop(1);
  }
  if (*DAT_03803944 == 0) {
    if ((*DAT_03803948/*REG_EXTKEYIN*/ & 0x40) == 0) {
      iVar2 = 1;
    }
    else {
      iVar2 = 0;
    }
  }
  else if ((*DAT_03803948 & 0x40) == 0) {
    iVar2 = 1;
  }
  else {
    *puVar1 = (ushort)DAT_03803938;
    *DAT_0380393c = 0x84;
    puVar1 = DAT_03803934;
    while ((*puVar1 & 0x80) != 0) {
      SVC_WaitByLoop(1);
    }
    *DAT_0380393c = 0;
    puVar1 = DAT_03803934;
    while ((*puVar1 & 0x80) != 0) {
      SVC_WaitByLoop(1);
    }
    *puVar1 = (ushort)DAT_03803940;
    *DAT_0380393c = 0;
    puVar1 = DAT_03803934;
    while ((*puVar1 & 0x80) != 0) {
      SVC_WaitByLoop(1);
    }
    if ((*DAT_03803948 & 0x40) == 0) {
      iVar2 = 2;
    }
    else {
      iVar2 = 0;
    }
  }
  return iVar2;
}

/* ---------------------------------------------------------- */

undefined8 SVC_SetSoundBias(undefined4 param_1)

{
  software_interrupt(8);
  return CONCAT44(param_1,1);
}

/* ---------------------------------------------------------- */

void SVC_CpuSetFast(void *srcp,void *destp,uint dmaCntData)

{
  software_interrupt(0xc);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Removing unreachable block (ram,0x03804af4) */
/* WARNING: Removing unreachable block (ram,0x03804af8) */
/* WARNING: Removing unreachable block (ram,0x03804afc) */
/* WARNING: Removing unreachable block (ram,0x03804b00) */
/* WARNING: Removing unreachable block (ram,0x03804b2c) */
/* WARNING: Removing unreachable block (ram,0x03804984) */

longlong _ull_div(uint num_lo,uint num_hi,uint den_lo,uint den_hi)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  bool bVar10;
  bool bVar11;
  ulonglong uVar12;

  if (den_hi == 0 && den_lo == 0) {
    return CONCAT44(num_hi,num_lo);
  }
  if (num_hi == 0 && den_hi == 0) {
    uVar12 = _u32_div_nocheck(num_lo,den_lo);
    return uVar12 & 0xffffffff;
  }
  if (num_hi == 0 && num_lo == 0) {
    return 0;
  }
  iVar6 = 1;
  iVar7 = 0;
  if (-1 < (int)den_hi) {
    do {
      iVar6 = iVar7;
      bVar10 = CARRY4(den_lo,den_lo);
      den_lo = den_lo * 2;
      den_hi = den_hi * 2 + (uint)bVar10;
      iVar7 = iVar6 + 1;
    } while (-1 < (int)den_hi);
    iVar6 = iVar6 + 2;
  }
  for (; (-1 < (int)num_hi && (iVar6 != 1)); iVar6 = iVar6 + -1) {
    bVar10 = CARRY4(num_lo,num_lo);
    num_lo = num_lo * 2;
    num_hi = num_hi * 2 + (uint)bVar10;
  }
  iVar7 = 0;
  uVar9 = 0;
  iVar8 = 0;
  while( true ) {
    uVar3 = num_lo - den_lo;
    uVar4 = num_hi - (den_hi + (den_lo > num_lo));
    iVar8 = iVar8 * 2 + (uint)CARRY4(uVar9,uVar9);
    for (iVar7 = iVar7 - (uint)(num_hi <= den_hi && (uint)(den_lo <= num_lo) <= num_hi - den_hi);
        uVar9 = uVar9 * 2, iVar7 < 0;
        iVar7 = iVar7 * 2 + (uint)(bVar10 || CARRY4(uVar2,(uint)bVar11)) +
                (uint)(CARRY4(uVar5,den_hi) || CARRY4(uVar5 + den_hi,(uint)CARRY4(uVar1,den_lo)))) {
      iVar6 = iVar6 + -1;
      if (iVar6 == 0) goto LAB_03804ae4;
      bVar11 = CARRY4(uVar3,uVar3);
      uVar1 = uVar3 * 2;
      uVar2 = uVar4 * 2;
      bVar10 = CARRY4(uVar4,uVar4);
      uVar5 = uVar4 * 2 + (uint)bVar11;
      uVar3 = uVar1 + den_lo;
      uVar4 = uVar5 + den_hi + (uint)CARRY4(uVar1,den_lo);
      iVar8 = iVar8 * 2 + (uint)CARRY4(uVar9,uVar9);
    }
    uVar9 = uVar9 | 1;
    iVar6 = iVar6 + -1;
    if (iVar6 == 0) break;
    num_lo = uVar3 * 2;
    num_hi = uVar4 * 2 + (uint)CARRY4(uVar3,uVar3);
    iVar7 = iVar7 * 2 + (uint)(CARRY4(uVar4,uVar4) || CARRY4(uVar4 * 2,(uint)CARRY4(uVar3,uVar3)));
  }
LAB_03804ae4:
  return CONCAT44(iVar8,uVar9);
}

/* ---------------------------------------------------------- */

/* WARNING: Removing unreachable block (ram,0x03804af4) */
/* WARNING: Removing unreachable block (ram,0x03804af8) */
/* WARNING: Removing unreachable block (ram,0x03804afc) */
/* WARNING: Removing unreachable block (ram,0x03804b00) */
/* WARNING: Removing unreachable block (ram,0x038049e8) */

longlong _ll_sdiv(uint num_lo,uint num_hi,uint den_lo,uint den_hi)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  bool bVar11;
  bool bVar12;
  longlong lVar13;

  iVar1 = ((int)(num_hi ^ den_hi) >> 1) * 2;
  if (den_hi == 0 && den_lo == 0) {
    return CONCAT44(num_hi,num_lo);
  }
  if (num_hi == (int)num_lo >> 0x1f && den_hi == (int)den_lo >> 0x1f) {
    lVar13 = _s32_div(num_lo,den_lo);
    return (longlong)(int)lVar13;
  }
  if ((int)num_hi < 0) {
    bVar11 = num_lo != 0;
    num_lo = -num_lo;
    num_hi = -(num_hi + bVar11);
  }
  if ((int)den_hi < 0) {
    bVar11 = den_lo != 0;
    den_lo = -den_lo;
    den_hi = -(den_hi + bVar11);
  }
  if (num_hi == 0 && num_lo == 0) {
    uVar10 = 0;
    iVar9 = 0;
    if (-1 < iVar1) {
      return 0;
    }
  }
  else {
    iVar7 = 1;
    iVar9 = 0;
    if (-1 < (int)den_hi) {
      do {
        iVar7 = iVar9;
        bVar11 = CARRY4(den_lo,den_lo);
        den_lo = den_lo * 2;
        den_hi = den_hi * 2 + (uint)bVar11;
        iVar9 = iVar7 + 1;
      } while (-1 < (int)den_hi);
      iVar7 = iVar7 + 2;
    }
    for (; (-1 < (int)num_hi && (iVar7 != 1)); iVar7 = iVar7 + -1) {
      bVar11 = CARRY4(num_lo,num_lo);
      num_lo = num_lo * 2;
      num_hi = num_hi * 2 + (uint)bVar11;
    }
    iVar8 = 0;
    uVar10 = 0;
    iVar9 = 0;
    while( true ) {
      uVar4 = num_lo - den_lo;
      uVar5 = num_hi - (den_hi + (den_lo > num_lo));
      iVar9 = iVar9 * 2 + (uint)CARRY4(uVar10,uVar10);
      for (iVar8 = iVar8 - (uint)(num_hi <= den_hi && (uint)(den_lo <= num_lo) <= num_hi - den_hi);
          uVar10 = uVar10 * 2, iVar8 < 0;
          iVar8 = iVar8 * 2 + (uint)(bVar11 || CARRY4(uVar3,(uint)bVar12)) +
                  (uint)(CARRY4(uVar6,den_hi) || CARRY4(uVar6 + den_hi,(uint)CARRY4(uVar2,den_lo))))
      {
        iVar7 = iVar7 + -1;
        if (iVar7 == 0) goto LAB_03804ae4;
        bVar12 = CARRY4(uVar4,uVar4);
        uVar2 = uVar4 * 2;
        uVar3 = uVar5 * 2;
        bVar11 = CARRY4(uVar5,uVar5);
        uVar6 = uVar5 * 2 + (uint)bVar12;
        uVar4 = uVar2 + den_lo;
        uVar5 = uVar6 + den_hi + (uint)CARRY4(uVar2,den_lo);
        iVar9 = iVar9 * 2 + (uint)CARRY4(uVar10,uVar10);
      }
      uVar10 = uVar10 | 1;
      iVar7 = iVar7 + -1;
      if (iVar7 == 0) break;
      num_lo = uVar4 * 2;
      num_hi = uVar5 * 2 + (uint)CARRY4(uVar4,uVar4);
      iVar8 = iVar8 * 2 + (uint)(CARRY4(uVar5,uVar5) || CARRY4(uVar5 * 2,(uint)CARRY4(uVar4,uVar4)))
      ;
    }
LAB_03804ae4:
    if (-1 < iVar1) {
      return CONCAT44(iVar9,uVar10);
    }
  }
  return CONCAT44(-(iVar9 + (uint)(uVar10 != 0)),-uVar10);
}

/* ---------------------------------------------------------- */

longlong _ll_mul(uint a_lo,int a_hi,uint b_lo,int b_hi)

{
  return CONCAT44(b_lo * a_hi + a_lo * b_hi + (int)((ulonglong)b_lo * (ulonglong)a_lo >> 0x20),
                  (int)((ulonglong)b_lo * (ulonglong)a_lo));
}

/* ---------------------------------------------------------- */

longlong _ll_shift_l(uint val_lo,int val_hi,uint shift)

{
  uint uVar1;

  uVar1 = shift & 0x3f;
  if (uVar1 == 0) {
    return CONCAT44(val_hi,val_lo);
  }
  if (uVar1 < 0x20) {
    return CONCAT44(val_hi << uVar1 | val_lo >> (0x20 - uVar1 & 0xff),val_lo << uVar1);
  }
  return (ulonglong)(val_lo << (uVar1 - 0x20 & 0xff)) << 0x20;
}

/* ---------------------------------------------------------- */

longlong _s32_div(int num,int den)

{
  uint uVar1;
  uint uVar2;
  bool bVar3;
  bool bVar4;
  longlong lVar5;

  uVar2 = (num ^ den) & 0x80000000;
  bVar3 = num < 0;
  if (bVar3) {
    num = -num;
    uVar2 = uVar2 + 1;
  }
  bVar4 = den != 0;
  if (den < 0) {
    den = -den;
  }
  uVar1 = num;
  if (bVar4) {
    if ((uint)den <= (uint)num) {
      uVar1 = 0x1c;
      uVar2 = (uint)num >> 4;
      if (den <= (int)((uint)num >> 0x10)) {
        uVar1 = 0xc;
        uVar2 = (uint)num >> 0x14;
      }
      if (den <= (int)(uVar2 >> 4)) {
        uVar1 = uVar1 - 8;
        uVar2 = uVar2 >> 8;
      }
      if (den <= (int)uVar2) {
        uVar1 = uVar1 - 4;
        uVar2 = uVar2 >> 4;
      }
                    /* WARNING: Could not recover jumptable at 0x03804c10. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      lVar5 = (*(code *)(uVar1 * 0xc + 0x3804c18))((num << (uVar1 & 0xff)) * 2,-den,uVar1 * 3,uVar2)
      ;
      return lVar5;
    }
    uVar1 = 0;
    den = num;
  }
  if ((uVar2 & 0x80000000) != 0) {
    uVar1 = -uVar1;
  }
  if (bVar3) {
    den = -den;
  }
  return CONCAT44(den,uVar1);
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

longlong _u32_div(uint num,uint den)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;

  if (den == 0) {
    return (longlong)num;
  }
  if (den <= num) {
    uVar1 = 0x1c;
    uVar2 = num >> 4;
    if ((int)den <= (int)(num >> 0x10)) {
      uVar1 = 0xc;
      uVar2 = num >> 0x14;
    }
    if ((int)den <= (int)(uVar2 >> 4)) {
      uVar1 = uVar1 - 8;
      uVar2 = uVar2 >> 8;
    }
    if ((int)den <= (int)uVar2) {
      uVar1 = uVar1 - 4;
      uVar2 = uVar2 >> 4;
    }
                    /* WARNING: Could not recover jumptable at 0x03804e04. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    lVar3 = (*(code *)(&LAB_03804e0c + uVar1 * 0xc))
                      ((num << (uVar1 & 0xff)) * 2,-den,uVar1 * 3,uVar2);
    return lVar3;
  }
  return (ulonglong)num << 0x20;
}

/* ---------------------------------------------------------- */

longlong _u32_div_nocheck(uint num,uint den)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;

  if (den <= num) {
    uVar1 = 0x1c;
    uVar2 = num >> 4;
    if ((int)den <= (int)(num >> 0x10)) {
      uVar1 = 0xc;
      uVar2 = num >> 0x14;
    }
    if ((int)den <= (int)(uVar2 >> 4)) {
      uVar1 = uVar1 - 8;
      uVar2 = uVar2 >> 8;
    }
    if ((int)den <= (int)uVar2) {
      uVar1 = uVar1 - 4;
      uVar2 = uVar2 >> 4;
    }
                    /* WARNING: Could not recover jumptable at 0x03804e04. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    lVar3 = (*(code *)(&LAB_03804e0c + uVar1 * 0xc))
                      ((num << (uVar1 & 0xff)) * 2,-den,uVar1 * 3,uVar2);
    return lVar3;
  }
  return (ulonglong)num << 0x20;
}

/* ---------------------------------------------------------- */

longlong _ll_ushift_r(uint val_lo,uint val_hi,uint shift)

{
  uint uVar1;

  uVar1 = shift & 0x3f;
  if (uVar1 == 0) {
    return CONCAT44(val_hi,val_lo);
  }
  if (uVar1 < 0x20) {
    return CONCAT44(val_hi >> uVar1,val_lo >> uVar1 | val_hi << (0x20 - uVar1 & 0xff));
  }
  return (longlong)(val_hi >> (uVar1 - 0x20 & 0xff));
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void _call_via_r0(void)

{
  code *UNRECOVERED_JUMPTABLE;

                    /* WARNING: Could not recover jumptable at 0x03805084. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void _call_via_r1(void)

{
  code *UNRECOVERED_JUMPTABLE;

                    /* WARNING: Could not recover jumptable at 0x03805088. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void _call_via_r2(void)

{
  code *UNRECOVERED_JUMPTABLE;

                    /* WARNING: Could not recover jumptable at 0x0380508c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void _call_via_r2(void)

{
  code *UNRECOVERED_JUMPTABLE;

                    /* WARNING: Could not recover jumptable at 0x0380508c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void _call_via_r3(void)

{
  code *UNRECOVERED_JUMPTABLE;

                    /* WARNING: Could not recover jumptable at 0x03805090. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void _call_via_r4(void)

{
  code *UNRECOVERED_JUMPTABLE;

                    /* WARNING: Could not recover jumptable at 0x03805094. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}

