/* arm7boot (Part 2) -- sdk/rtc.c  [NitroSDK SDK CODE (to be LINKED via lib*_sp.a, do not reimplement)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


void RtcWaitReady(ushort cmd)

{
                    /* WARNING: Could not recover jumptable at 0x0380214e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_03802154)(DAT_03802150,cmd);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void RtcInitialize(void)

{
  ushort local_8;
  ushort local_6 [3];

  RTCi_ReadRawStatus1(&local_8);
  RTCi_ReadRawStatus2(local_6);
  if ((((local_8 & 0xff) >> 7 != 0) || ((local_8 & 0x7f) >> 6 != 0)) ||
     ((local_6[0] & 0xff) >> 7 != 0)) {
    local_8 = local_8 & 0xfffe | 1;
    RTCi_WriteRawStatus1(&local_8);
  }
  RTCi_SetHourFormat(1);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void RtcPollingThread(void)

{
  int iVar1;
  uint result;
  bool bVar2;
  ushort local_20;
  ushort local_1e;
  ushort local_1c [4];

  iVar1 = DAT_03802260;
  local_1e = local_1e & 0xffcf;
  do {
    do {
      OS_SleepThread(DAT_03802264);
    } while (*(int *)(iVar1 + 0x1c) != 0);
    RTCi_ReadRawStatus1(&local_20);
    if ((((local_20 & 0x1f) >> 4) - ((local_1e & 0x1f) >> 4) == 1) ||
       (((local_20 & 0x3f) >> 5) - ((local_1e & 0x3f) >> 5) == 1)) {
      RTCi_ReadRawStatus2(local_1c);
      bVar2 = (local_20 & 0x1f) >> 4 != 0;
      if (bVar2) {
        local_1c[0] = local_1c[0] & 0xfff0;
      }
      result = (uint)bVar2;
      if ((local_20 & 0x3f) >> 5 != 0) {
        result = result | 2;
        local_1c[0] = local_1c[0] & 0xffbf;
      }
      RTCi_WriteRawStatus2(local_1c);
      RtcReturnResult(0x30,result);
    }
    local_1e = local_20;
  } while( true );
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void RtcThread(void)

{
  ushort *data;
  int iVar1;
  uint command;
  int iVar2;
  ushort *puVar3;
  ushort *data_00;
  void *pvStack_18;

  iVar1 = DAT_03802454;
  data = DAT_03802450;
  data_00 = DAT_03802450 + 2;
LAB_03802274:
  do {
    while( true ) {
      OS_ReceiveMessage(DAT_03802458,&pvStack_18,1);
      command = (uint)*(ushort *)(iVar1 + 0x20);
      if (command < 0x11) break;
      switch(command) {
      case 0x14:
        iVar2 = RTCi_ReadRawAlarm1(data + 2);
        if (iVar2 == 0) {
          *(undefined4 *)(iVar1 + 0x1c) = 0;
          RtcReturnResult(0x14,2);
        }
        else {
          *(undefined4 *)(iVar1 + 0x1c) = 0;
          RtcReturnResult(0x14,0);
        }
        break;
      case 0x15:
        iVar2 = RTCi_ReadRawAlarm2(data_00);
        if (iVar2 == 0) {
          *(undefined4 *)(iVar1 + 0x1c) = 0;
          RtcReturnResult(0x15,2);
        }
        else {
          *(undefined4 *)(iVar1 + 0x1c) = 0;
          RtcReturnResult(0x15,0);
        }
        break;
      case 0x16:
        RTCi_ReadRawStatus1(data);
        *(undefined4 *)(iVar1 + 0x1c) = 0;
        RtcReturnResult(0x16,0);
        break;
      case 0x17:
        RTCi_ReadRawStatus2(data + 1);
        *(undefined4 *)(iVar1 + 0x1c) = 0;
        RtcReturnResult(0x17,0);
        break;
      case 0x18:
        RTCi_ReadRawAdjust(data + 2);
        *(undefined4 *)(iVar1 + 0x1c) = 0;
        RtcReturnResult(0x18,0);
        break;
      case 0x19:
        RTCi_ReadRawFree(data + 2);
        *(undefined4 *)(iVar1 + 0x1c) = 0;
        RtcReturnResult(0x19,0);
        break;
      default:
switchD_038022b4_caseD_1a:
        *(undefined4 *)(iVar1 + 0x1c) = 0;
        RtcReturnResult(command,1);
        break;
      case 0x20:
        RTCi_WriteRawDateTime(data);
        *(undefined4 *)(iVar1 + 0x1c) = 0;
        RtcReturnResult(0x20,0);
        break;
      case 0x24:
        iVar2 = RTCi_WriteRawAlarm1(data_00);
        if (iVar2 == 0) {
          *(undefined4 *)(iVar1 + 0x1c) = 0;
          RtcReturnResult(0x24,2);
        }
        else {
          *(undefined4 *)(iVar1 + 0x1c) = 0;
          RtcReturnResult(0x24,0);
        }
        break;
      case 0x25:
        puVar3 = data_00;
        RTCi_WriteRawAlarm2(data_00);
        if (puVar3 == (ushort *)0x0) {
          *(undefined4 *)(iVar1 + 0x1c) = 0;
          RtcReturnResult(0x25,2);
        }
        else {
          *(undefined4 *)(iVar1 + 0x1c) = 0;
          RtcReturnResult(0x25,0);
        }
        break;
      case 0x26:
        RTCi_WriteRawStatus1(data);
        *(undefined4 *)(iVar1 + 0x1c) = 0;
        RtcReturnResult(0x26,0);
        break;
      case 0x27:
        RTCi_WriteRawStatus2(data + 1);
        *(undefined4 *)(iVar1 + 0x1c) = 0;
        RtcReturnResult(0x27,0);
        break;
      case 0x28:
        RTCi_WriteRawAdjust(data + 2);
        *(undefined4 *)(iVar1 + 0x1c) = 0;
        RtcReturnResult(0x28,0);
        break;
      case 0x29:
        RTCi_WriteRawFree(data + 2);
        *(undefined4 *)(iVar1 + 0x1c) = 0;
        RtcReturnResult(0x29,0);
      }
    }
    if (0xf < command) {
      RTCi_ReadRawDateTime(data);
      *(undefined4 *)(iVar1 + 0x1c) = 0;
      RtcReturnResult(0x10,0);
      goto LAB_03802274;
    }
    if (1 < command) goto switchD_038022b4_caseD_1a;
    if (command == 0) {
      RTCi_Reset();
      *(undefined4 *)(iVar1 + 0x1c) = 0;
      RtcReturnResult(0,0);
    }
    else {
      if (command != 1) goto switchD_038022b4_caseD_1a;
      RTCi_SetHourFormat((ushort)((*data & 3) >> 1));
      *(undefined4 *)(iVar1 + 0x1c) = 0;
      RtcReturnResult(1,0);
    }
  } while( true );
}

/* ---------------------------------------------------------- */

void RtcReturnResult(int command,uint result)

{
                    /* WARNING: Could not recover jumptable at 0x03802476. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_03802480)(5,command << 8 & DAT_03802478 | DAT_0380247c | result & 0xff,0);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* RTC_Init (NitroSDK): ARM7 RTC subsystem init. Registers the PXI callback tag 5=RTC
   (DAT_038025dc), creates a service thread and arms a periodic alarm (OS_SetPeriodicAlarm). The
   RTC is on the dedicated bus 0x04000138 (see rtc_transaction), separate from the SPI bus. */

void RTC_Init(uint priority)

{
  int iVar1;
  ulonglong uVar2;
  uint in_stack_fffffff4;

  *DAT_038025d4 = 1;
  *(undefined4 *)(DAT_038025d8 + 0x1c) = 1;
  RtcInitialize();
  *(undefined4 *)(DAT_038025d8 + 0x1c) = 0;
  PXI_Init();
  PXI_SetFifoRecvCallback(5,DAT_038025dc);
  OS_InitMessageQueue(DAT_038025e0,DAT_038025e4,4);
  OS_CreateThread(DAT_038025ec,DAT_038025f0,(void *)0x0,DAT_038025f4,DAT_038025e8,priority);
  OS_WakeupThreadDirect(DAT_038025ec);
  *(undefined2 *)(DAT_038025f8 + 0x1c) = 0;
  OS_CreateThread(DAT_038025fc,DAT_03802600,(void *)0x0,DAT_03802604,DAT_038025e8,priority - 1);
  OS_WakeupThreadDirect(DAT_038025fc);
  iVar1 = OSi_IsAlarmInitialized();
  if (iVar1 == 0) {
    OS_InitAlarm();
  }
  OS_CreateAlarm(DAT_03802604);
  uVar2 = OS_GetTick();
  OS_SetPeriodicAlarm(DAT_03802604,(ulonglong)DAT_03802608 << 0x20,
                      (ulonglong)in_stack_fffffff4 << 0x20,(void *)uVar2,(void *)(uVar2 >> 0x20));
  return;
}

/* ---------------------------------------------------------- */

/* rtc_transaction(cmd, addr, data, len): RTC access by bit-banging bus 0x04000138 (RTC
   Realtime Clock Bus, GBATEK). rtc_bus_strobe() for the strobe, RTCi_GpioSendCommand sends cmd+addr, then
   cmd 6 = write (RTCi_GpioSendData) / cmd 0x86 = read (RTCi_GpioReceiveData). NB: formerly misnamed
   spi_transaction (it really is the RTC, not generic SPI). */

void rtc_transaction(int cmd,uint addr,void *data,uint len)

{
  rtc_bus_strobe();
  RTCi_WriteSerialByte(cmd,addr);
  if (cmd == 6) {
    RTCi_WriteSerialBuffer(data,len);
  }
  else if (cmd == 0x86) {
    RTCi_WriteRawRcnt(data,len);
  }
  RTCi_DeselectChip();
  return;
}

/* ---------------------------------------------------------- */

void RtcChangeAlarmFormat12to24(uint *alarm)

{
  uint uVar1;
  uint uVar2;

  uVar1 = *alarm;
  uVar2 = (uVar1 & 0x3fff) >> 8;
  switch(uVar2) {
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
  case 0x10:
  case 0x11:
    if ((uVar1 & 0x7fff) >> 0xe != 0) {
      *alarm = uVar1 & DAT_0380273c | (uVar2 + 0x12 & 0x3f) << 8;
      return;
    }
    break;
  case 8:
  case 9:
    if ((uVar1 & 0x7fff) >> 0xe != 0) {
      *alarm = uVar1 & DAT_0380273c | (uVar2 + 0x18 & 0x3f) << 8;
      return;
    }
    break;
  default:
    *alarm = *alarm & DAT_03802744;
    *alarm = *alarm & DAT_0380273c;
    break;
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x16:
  case 0x17:
  case 0x18:
  case 0x19:
  case 0x20:
  case 0x21:
  case 0x22:
  case 0x23:
    *alarm = uVar1 | DAT_03802740;
    return;
  }
  return;
}

/* ---------------------------------------------------------- */

void RtcChangeAlarmFormat24to12(uint *alarm)

{
  uint uVar1;

  uVar1 = *alarm;
  switch((uVar1 & 0x3fff) >> 8) {
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
  case 9:
  case 0x10:
  case 0x11:
    *alarm = uVar1 & DAT_03802804;
    return;
  default:
    *alarm = *alarm & DAT_03802804;
    *alarm = *alarm & DAT_0380280c;
    return;
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x16:
  case 0x17:
  case 0x18:
  case 0x19:
  case 0x22:
  case 0x23:
    *alarm = uVar1 | DAT_03802808;
    *alarm = *alarm & DAT_0380280c | (((*alarm & 0x3fff) >> 8) - 0x12 & 0x3f) << 8;
    return;
  case 0x20:
  case 0x21:
    *alarm = uVar1 | DAT_03802808;
    *alarm = *alarm & DAT_0380280c | (((*alarm & 0x3fff) >> 8) - 0x18 & 0x3f) << 8;
    return;
  }
}

/* ---------------------------------------------------------- */

void RTCi_WriteRawFree(void *data)

{
  RtcWaitReady((ushort)DAT_0380282c);
  rtc_transaction(6,0x70,data,1);
  return;
}

/* ---------------------------------------------------------- */

void RTCi_ReadRawFree(void *data)

{
  RtcWaitReady((ushort)DAT_0380284c);
  rtc_transaction(0x86,0x70,data,1);
  return;
}

/* ---------------------------------------------------------- */

void RTCi_WriteRawAdjust(void *data)

{
  RtcWaitReady((ushort)DAT_0380286c);
  rtc_transaction(6,0x30,data,1);
  return;
}

/* ---------------------------------------------------------- */

void RTCi_ReadRawAdjust(void *data)

{
  RtcWaitReady((ushort)DAT_0380288c);
  rtc_transaction(0x86,0x30,data,1);
  return;
}

/* ---------------------------------------------------------- */

void RTCi_WriteRawStatus2(void *data)

{
  RtcWaitReady((ushort)DAT_038028ac);
  rtc_transaction(6,0x40,data,1);
  return;
}

/* ---------------------------------------------------------- */

void RTCi_ReadRawStatus2(void *data)

{
  RtcWaitReady((ushort)DAT_038028cc);
  rtc_transaction(0x86,0x40,data,1);
  return;
}

/* ---------------------------------------------------------- */

void RTCi_WriteRawStatus1(void *data)

{
  RtcWaitReady((ushort)DAT_038028ec);
  rtc_transaction(6,0,data,1);
  return;
}

/* ---------------------------------------------------------- */

void RTCi_ReadRawStatus1(void *data)

{
  RtcWaitReady((ushort)DAT_0380290c);
  rtc_transaction(0x86,0,data,1);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void RTCi_WriteRawAlarm2(void *data)

{
  ushort local_10 [4];

  RTCi_ReadRawStatus2(local_10);
  if ((local_10[0] & 0x7f) >> 6 != 0) {
    rtc_transaction(6,0x50,data,3);
  }
  return;
}

/* ---------------------------------------------------------- */

int RTCi_ReadRawAlarm2(ushort *data)

{
  bool bVar1;
  ushort local_10 [4];

  RTCi_ReadRawStatus2(local_10);
  bVar1 = (local_10[0] & 0x7f) >> 6 != 0;
  if (bVar1) {
    rtc_transaction(0x86,0x50,data,3);
  }
  return (uint)bVar1;
}

/* ---------------------------------------------------------- */

int RTCi_WriteRawAlarm1(ushort *data)

{
  bool bVar1;
  ushort local_10 [4];

  RTCi_ReadRawStatus2(local_10);
  bVar1 = (local_10[0] & 0xf) == 4;
  if (bVar1) {
    rtc_transaction(6,0x10,data,3);
  }
  return (uint)bVar1;
}

/* ---------------------------------------------------------- */

int RTCi_ReadRawAlarm1(ushort *data)

{
  bool bVar1;
  ushort local_10 [4];

  RTCi_ReadRawStatus2(local_10);
  bVar1 = (local_10[0] & 0xf) == 4;
  if (bVar1) {
    rtc_transaction(0x86,0x10,data,3);
  }
  return (uint)bVar1;
}

/* ---------------------------------------------------------- */

void RTCi_WriteRawDateTime(ushort *data)

{
  RtcWaitReady((ushort)DAT_038029fc);
  rtc_transaction(6,0x20,data,7);
  return;
}

/* ---------------------------------------------------------- */

void RTCi_ReadRawDateTime(ushort *data)

{
  RtcWaitReady((ushort)DAT_03802a1c);
  rtc_transaction(0x86,0x20,data,7);
  return;
}

/* ---------------------------------------------------------- */

void RTCi_SetHourFormat(ushort format)

{
  ushort local_18 [2];
  uint auStack_14 [2];

  if ((format & 1) == 1) {
    RTCi_ReadRawStatus1(local_18);
    if ((local_18[0] & 3) >> 1 != 1) {
      local_18[0] = local_18[0] & 0xfffd | (format & 1) << 1;
      RTCi_WriteRawStatus1(local_18);
      rtc_transaction(0x86,0x10,auStack_14,3);
      if ((format & 1) == 0) {
        RtcChangeAlarmFormat24to12(auStack_14);
      }
      else {
        RtcChangeAlarmFormat12to24(auStack_14);
      }
      rtc_transaction(6,0x10,auStack_14,3);
      rtc_transaction(0x86,0x50,auStack_14,3);
      if ((format & 1) == 0) {
        RtcChangeAlarmFormat24to12(auStack_14);
      }
      else {
        RtcChangeAlarmFormat12to24(auStack_14);
      }
      rtc_transaction(6,0x50,auStack_14,3);
    }
  }
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void RTCi_Reset(void)

{
  ushort local_8 [4];

  RtcWaitReady((ushort)DAT_03802af0);
  local_8[0] = local_8[0] & 0xfffe | 1;
  rtc_transaction(6,0,local_8,1);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void rtc_bus_strobe(void)

{
  int iVar1;

  iVar1 = 2;
  do {
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  _DAT_04000138 = _DAT_04000138 & 0xff88 | 0x76;
  iVar1 = 2;
  do {
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void RTCi_DeselectChip(void)

{
  int iVar1;

  iVar1 = 2;
  do {
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  _DAT_04000138 = _DAT_04000138 & 0xfffb;
  iVar1 = 2;
  do {
    iVar1 = iVar1 + -1;
  } while (iVar1 != 0);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void RTCi_WriteSerialByte(uint value,uint mask)

{
  uint uVar1;
  int iVar2;

  _DAT_04000138 = _DAT_04000138 & 0xff88 | 0x74;
  uVar1 = 0;
  do {
    iVar2 = 9;
    do {
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
    _DAT_04000138 =
         _DAT_04000138 & 0xfffc | (ushort)(((value | mask) >> (uVar1 & 0xff) & 1) != 0) | 2;
    iVar2 = 9;
    do {
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
    uVar1 = uVar1 + 1;
  } while (uVar1 != 8);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void RTCi_WriteSerialBuffer(ushort *buf,int count)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;

  do {
    if (((uint)buf & 1) == 0) {
      uVar1 = *buf;
    }
    else {
      uVar1 = *(ushort *)((int)buf + -1) >> 8;
    }
    _DAT_04000138 = _DAT_04000138 & 0xff88 | 0x74;
    uVar2 = 0;
    do {
      iVar3 = 9;
      do {
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
      _DAT_04000138 = _DAT_04000138 & 0xfffc | (ushort)((uVar1 >> (uVar2 & 0xff) & 1) != 0) | 2;
      iVar3 = 9;
      do {
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
      uVar2 = uVar2 + 1;
    } while (uVar2 != 8);
    buf = (ushort *)((int)buf + 1);
    count = count + -1;
  } while (count != 0);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Removing unreachable block (ram,0x03802cac) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void RTCi_WriteRawRcnt(ushort *buf,int count)

{
  int iVar1;
  int iVar2;

  do {
    _DAT_04000138 = _DAT_04000138 & 0xff88 | 100;
    iVar1 = 0;
    do {
      iVar2 = 9;
      do {
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
      _DAT_04000138 = _DAT_04000138 & 0xfffc | 2;
      iVar2 = 9;
      do {
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
      iVar1 = iVar1 + 1;
    } while (iVar1 != 8);
    if (((uint)buf & 1) == 0) {
      *buf = *buf & 0xff00;
    }
    else {
      *(ushort *)((int)buf + -1) = *(ushort *)((int)buf + -1) & 0xff;
    }
    buf = (ushort *)((int)buf + 1);
    count = count + -1;
  } while (count != 0);
  return;
}
