/* arm7boot (Part 2) -- sdk/os_alarm.c  [NitroSDK SDK CODE (to be LINKED via lib*_sp.a, do not reimplement)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


void OSi_EnterTimerCallback(int timerNo,void *func,void *arg)

{
  int iVar1;

  iVar1 = timerNo * 0xc;
  *(void **)(DAT_037fdb08 + iVar1) = func;
  *(void **)(DAT_037fdb0c + iVar1) = arg;
  OS_EnableIrqMask(1 << (timerNo + 3U & 0xff));
  *(undefined4 *)(DAT_037fdb10 + iVar1) = 1;
  return;
}

/* ---------------------------------------------------------- */

void OSi_SetTimerReserved(int timerNo)

{
  *DAT_037fe864 = *DAT_037fe864 | (ushort)(1 << (timerNo & 0xffU));
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

ulonglong OS_GetTick(void)

{
  ushort uVar1;
  uint state;
  bool bVar2;
  uint local_14;
  uint local_10;

  state = thunk_OS_DisableInterrupts();
  uVar1 = *DAT_037fe8d0/*REG_TM0CNT_L*/;
  local_14 = *DAT_037fe8d4;
  local_10 = DAT_037fe8d4[1] & DAT_037fe8d8;
  if (((*DAT_037fe8dc/*REG_IF*/ & 8) != 0) && ((uVar1 & DAT_037fe8e0) == 0)) {
    bVar2 = 0xfffffffe < local_14;
    local_14 = local_14 + 1;
    local_10 = local_10 + bVar2;
  }
  thunk_OS_RestoreInterrupts(state);
  return CONCAT44(local_10 << 0x10 | local_14 >> 0x10,local_14 << 0x10 | (uint)uVar1);
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void OSi_CountUpTick(void)

{
  uint *puVar1;
  uint *puVar2;
  int *piVar3;
  undefined2 *puVar4;
  uint uVar5;

  puVar2 = DAT_037fe920;
  uVar5 = *DAT_037fe920;
  puVar1 = DAT_037fe920 + 1;
  *DAT_037fe920 = uVar5 + 1;
  puVar2[1] = *puVar1 + (uint)(0xfffffffe < uVar5);
  puVar4 = DAT_037fe928/*REG_TM0CNT_H*/;
  piVar3 = DAT_037fe924;
  if (*DAT_037fe924 != 0) {
    *DAT_037fe928 = 0;
    *DAT_037fe92c/*REG_TM0CNT_L*/ = 0;
    *puVar4 = 0xc1;
    *piVar3 = 0;
  }
  OSi_EnterTimerCallback(0,DAT_037fe930,(void *)0x0);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

ushort OS_GetTickLo(void)

{
  return *DAT_037fe93c;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void OS_InitTick(void)

{
  undefined4 *puVar1;
  undefined2 *puVar2;

  if (*DAT_037fe984 == 0) {
    *DAT_037fe984 = 1;
    OSi_SetTimerReserved(0);
    puVar1 = DAT_037fe988;
    *DAT_037fe988 = 0;
    puVar1[1] = 0;
    puVar2 = DAT_037fe98c/*REG_TM0CNT_H*/;
    *DAT_037fe98c = 0;
    *DAT_037fe990/*REG_TM0CNT_L*/ = 0;
    *puVar2 = 0xc1;
    OS_SetIrqFunction(8,DAT_037fe994);
    OS_EnableIrqMask(8);
    *DAT_037fe998 = 0;
  }
  return;
}

/* ---------------------------------------------------------- */

void OS_CancelAlarm(OSAlarm *alarm)

{
  uint state;
  OSAlarm *alarm_00;

  state = thunk_OS_DisableInterrupts();
  if (alarm->pHandler == (undefined *)0x0) {
    thunk_OS_RestoreInterrupts(state);
  }
  else {
    alarm_00 = alarm->pNext;
    if (alarm_00 == (OSAlarm *)0x0) {
      DAT_037feab4[1] = alarm->pPrev;
    }
    else {
      alarm_00->pPrev = alarm->pPrev;
    }
    if (alarm->pPrev == (OSAlarm *)0x0) {
      *DAT_037feab4 = alarm_00;
      if (alarm_00 != (OSAlarm *)0x0) {
        OSi_SetTimer(alarm_00);
      }
    }
    else {
      alarm->pPrev->pNext = alarm_00;
    }
    alarm->pHandler = (undefined *)0x0;
    alarm->pPeriod[0] = 0;
    alarm->pPeriod[1] = 0;
    thunk_OS_RestoreInterrupts(state);
  }
  return;
}

/* ---------------------------------------------------------- */

void OS_SetPeriodicAlarm(OSAlarm *alarm,ulonglong start,ulonglong period,void *handler,void *arg)

{
  uint state;
  uint in_r3;
  uint uVar1;

  uVar1 = (uint)start;
  if ((alarm == (OSAlarm *)0x0) || (alarm->pHandler != (undefined *)0x0)) {
    OS_Terminate();
  }
  state = thunk_OS_DisableInterrupts();
  alarm->pPeriod[0] = in_r3;
  alarm->pPeriod[1] = uVar1;
  alarm->pStart[0] = (uint)handler;
  alarm->pStart[1] = (uint)arg;
  alarm->pHandler = start._4_4_;
  alarm->pArg = (undefined *)period;
  OSi_InsertAlarm(alarm,CONCAT44(uVar1,in_r3));
  thunk_OS_RestoreInterrupts(state);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void OS_SetAlarm(OSAlarm *alarm,ulonglong tick,void *handler,void *arg)

{
  uint state;
  undefined *in_r3;
  undefined4 unaff_r4;

  if ((alarm == (OSAlarm *)0x0) || (alarm->pHandler != (undefined *)0x0)) {
    OS_Terminate();
  }
  state = thunk_OS_DisableInterrupts();
  alarm->pPeriod[0] = 0;
  alarm->pPeriod[1] = 0;
  alarm->pHandler = in_r3;
  alarm->pArg = (undefined *)tick;
  OS_GetTick();
  OSi_InsertAlarm(alarm,CONCAT44(unaff_r4,state));
  thunk_OS_RestoreInterrupts(state);
  return;
}

/* ---------------------------------------------------------- */

/* OSi_InsertAlarm (NitroSDK os_alarm.c): inserts an OSAlarm into the queue (DAT_037fec18 =
   head/tail) sorted by fire time (alarm+0xc = fireTime). Computes fireTime via
   OS_GetTick + periodic alignment (thunk__ll_udiv/03804b54 = 64-bit math). Links:
   +0x14=next, +0x18=prev. If inserted at the head, arms the HW timer via OSi_SetTimer (~OSi_SetTimer).
    */

void OSi_InsertAlarm(OSAlarm *alarm,ulonglong fire)

{
  longlong lVar1;
  undefined4 *puVar2;
  undefined4 in_r1;
  undefined4 in_r2;
  uint uVar3;
  uint den_hi;
  OSAlarm *pOVar4;
  ulonglong uVar5;
  longlong lVar6;

  lVar1 = CONCAT44(in_r2,in_r1);
  if (alarm->pPeriod[1] != 0 || alarm->pPeriod[0] != 0) {
    uVar5 = OS_GetTick();
    uVar3 = (uint)(uVar5 >> 0x20);
    lVar1 = *(longlong *)alarm->pStart;
    if (alarm->pStart[1] <= uVar3 &&
        (uint)((uint)uVar5 <= alarm->pStart[0]) <= alarm->pStart[1] - uVar3) {
      uVar3 = alarm->pPeriod[0];
      den_hi = alarm->pPeriod[1];
      lVar6 = _ull_div((uint)(uVar5 - lVar1),(uint)(uVar5 - lVar1 >> 0x20),uVar3,den_hi);
      lVar6 = _ll_mul(uVar3,den_hi,(uint)(lVar6 + 1),(int)((ulonglong)(lVar6 + 1) >> 0x20));
      lVar1 = lVar6 + lVar1;
    }
  }
  *(longlong *)alarm->pFire = lVar1;
  pOVar4 = (OSAlarm *)*DAT_037fec18;
  while( true ) {
    if (pOVar4 == (OSAlarm *)0x0) {
      alarm->pNext = (OSAlarm *)0x0;
      puVar2 = DAT_037fec18;
      pOVar4 = (OSAlarm *)DAT_037fec18[1];
      DAT_037fec18[1] = alarm;
      alarm->pPrev = pOVar4;
      if (pOVar4 == (OSAlarm *)0x0) {
        puVar2[1] = alarm;
        *puVar2 = alarm;
        OSi_SetTimer(alarm);
      }
      else {
        pOVar4->pNext = alarm;
      }
      return;
    }
    if (lVar1 - *(longlong *)pOVar4->pFire < 0) break;
    pOVar4 = pOVar4->pNext;
  }
  alarm->pPrev = pOVar4->pPrev;
  pOVar4->pPrev = alarm;
  alarm->pNext = pOVar4;
  if (alarm->pPrev != (OSAlarm *)0x0) {
    alarm->pPrev->pNext = alarm;
    return;
  }
  *DAT_037fec18 = alarm;
  OSi_SetTimer(alarm);
  return;
}

/* ---------------------------------------------------------- */

/* OS_CreateAlarm(OSAlarm* alarm) (NitroSDK os_alarm.c): alarm->handler=0 (offset 0), alarm->tag=0
   (offset 8). Initializes an alarm before OS_SetPeriodicAlarm. OSAlarm layout: +0 handler, +8 tag,
   +0xc fire(64-bit), +0x14 next, +0x18 prev. */

void OS_CreateAlarm(OSAlarm *alarm)

{
  alarm->pHandler = (undefined *)0x0;
  alarm->dwTag = 0;
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int OSi_IsAlarmInitialized(void)

{
  return (uint)*DAT_037fec44;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void OS_InitAlarm(void)

{
  undefined4 *puVar1;

  if (*DAT_037fec70 == 0) {
    *DAT_037fec70 = 1;
    OSi_SetTimerReserved(1);
    puVar1 = DAT_037fec74;
    *DAT_037fec74 = 0;
    puVar1[1] = 0;
    OS_DisableIrqMask(0x10);
  }
  return;
}

/* ---------------------------------------------------------- */

/* OSi_SetTimer (NitroSDK os_alarm.c, static): programs the hardware alarm timer for the
   next deadline. time=OS_GetTick(); delta = alarm->fire(+0xc/+0x10) - time; writes the counter
   (DAT_037fece0/*REG_TM1CNT_L*/) and the control 0xc1 = OSi_ALARM_TIMERCONTROL (enable|IRQ|prescaler 64). Called by
   OSi_InsertAlarm when the alarm becomes the head of the queue. */

void OSi_SetTimer(OSAlarm *alarm)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  ulonglong uVar4;

  uVar4 = OS_GetTick();
  *DAT_037fecd0/*REG_TM1CNT_H*/ = 0;
  uVar3 = alarm->pFire[0] - (uint)uVar4;
  iVar2 = (alarm->pFire[1] - (int)(uVar4 >> 0x20)) - (uint)(alarm->pFire[0] < (uint)uVar4);
  OSi_EnterTimerCallback(1,DAT_037fecd4,(void *)0x0);
  if (iVar2 < 0) {
    uVar1 = (ushort)DAT_037fecd8;
  }
  else if (iVar2 < (int)(uint)(uVar3 < DAT_037fecdc)) {
    uVar1 = ~(ushort)uVar3;
  }
  else {
    uVar1 = 0;
  }
  *DAT_037fece0 = uVar1;
  *DAT_037fecd0 = 0xc1;
  OS_EnableIrqMask(0x10);
  return;
}

/* ---------------------------------------------------------- */

int OSi_UpdateAlarmTick(uint tick)

{
  uint state;

  state = thunk_OS_DisableInterrupts();
  if (tick < *DAT_037fed10) {
    *DAT_037fed14 = *DAT_037fed14 + 1;
  }
  *DAT_037fed10 = tick;
  thunk_OS_RestoreInterrupts(state);
  return *DAT_037fed14;
}

/* ---------------------------------------------------------- */

int OSi_CompareAlarmFireTime(OSAlarm *alarm,uint tickLo,uint vcount)

{
  int iVar1;

  iVar1 = vcount - (int)(short)alarm->pFire[1];
  if (((int)(tickLo - alarm->pFire[0]) < 0) || ((tickLo == alarm->pFire[0] && (iVar1 < 0)))) {
    return 0;
  }
  if (iVar1 < 0) {
    iVar1 = iVar1 + DAT_037fed4c;
  }
  if (iVar1 <= *(short *)((int)alarm->pFire + 6)) {
    return 1;
  }
  return 2;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void OSi_VCountAlarmHandler(void)

{
  ushort *puVar1;
  uint tickLo;
  int iVar2;
  uint tick;
  undefined *puVar3;
  OSAlarm *alarm;

  OS_DisableIrqMask(4);
  puVar1 = DAT_037fee30/*REG_DISPSTAT*/;
  *DAT_037fee30 = *DAT_037fee30 & 0xffdf;
  *DAT_037fee34 = *DAT_037fee34 | 4;
  OSi_UpdateAlarmTick(((int)(uint)*puVar1 >> 8 | (uint)*puVar1 << 1 & DAT_037fee38) - 1);
  puVar1 = DAT_037fee3c/*REG_VCOUNT*/;
LAB_037fee20:
  do {
    alarm = (OSAlarm *)*DAT_037fee44;
    if (alarm == (OSAlarm *)0x0) {
      return;
    }
    tick = (uint)*puVar1;
    tickLo = OSi_UpdateAlarmTick(tick);
    iVar2 = OSi_CompareAlarmFireTime(alarm,tickLo,tick);
    if (iVar2 == 0) {
      OSi_SetAlarmVCountReg(alarm);
      if ((int)(short)alarm->pFire[1] != (uint)*puVar1) {
        return;
      }
      if (alarm->pFire[0] != tickLo) {
        return;
      }
      OS_DisableIrqMask(4);
      *DAT_037fee30 = *DAT_037fee30 & 0xffdf;
      OS_SetIrqMask(4);
    }
    else if (iVar2 != 1) {
      if (iVar2 == 2) {
        OSi_RemoveAlarmFromQueue(alarm);
        OSi_AppendAlarmToQueue(alarm);
        alarm->pFire[0] = *DAT_037fee40 + 1;
      }
      goto LAB_037fee20;
    }
    puVar3 = alarm->pHandler;
    OSi_RemoveAlarmFromQueue(alarm);
    alarm->pHandler = (undefined *)0x0;
    if (puVar3 != (undefined *)0x0) {
      _call_via_r4();
    }
    if ((alarm->pPeriod[0] != 0) && (alarm->pStart[0] == 0)) {
      alarm->pHandler = puVar3;
      alarm->pFire[0] = *DAT_037fee40 + 1;
      OSi_AppendAlarmToQueue(alarm);
    }
  } while( true );
}

/* ---------------------------------------------------------- */

void OS_CancelAlarms(uint tag)

{
  uint state;
  OSAlarm *pOVar1;
  OSAlarm *pOVar2;

  state = thunk_OS_DisableInterrupts();
  if (tag == 0) {
    OS_Terminate();
  }
  pOVar1 = (OSAlarm *)*DAT_037fee98;
  if (pOVar1 == (OSAlarm *)0x0) {
    pOVar2 = (OSAlarm *)0x0;
  }
  else {
    pOVar2 = pOVar1->pNext;
  }
  while (pOVar1 != (OSAlarm *)0x0) {
    if (pOVar1->dwTag == tag) {
      OS_CancelAlarm(pOVar1);
    }
    pOVar1 = pOVar2;
    if (pOVar2 == (OSAlarm *)0x0) {
      pOVar2 = (OSAlarm *)0x0;
    }
    else {
      pOVar2 = pOVar2->pNext;
    }
  }
  thunk_OS_RestoreInterrupts(state);
  return;
}

/* ---------------------------------------------------------- */

void OS_CancelAlarm(OSAlarm *alarm)

{
  uint state;

  state = thunk_OS_DisableInterrupts();
  alarm->pStart[0] = 1;
  if (alarm->pHandler == (undefined *)0x0) {
    thunk_OS_RestoreInterrupts(state);
  }
  else {
    OSi_RemoveAlarmFromQueue(alarm);
    alarm->pHandler = (undefined *)0x0;
    thunk_OS_RestoreInterrupts(state);
  }
  return;
}

/* ---------------------------------------------------------- */

void OS_SetAlarmTag(OSAlarm *alarm,uint tag)

{
  if (tag == 0) {
    OS_Terminate();
  }
  if (alarm != (OSAlarm *)0x0) {
    alarm->dwTag = tag;
  }
  return;
}

/* ---------------------------------------------------------- */

void OSi_SetAlarmVCountReg(OSAlarm *alarm)

{
  ushort *puVar1;
  uint uVar2;

  OS_SetIrqFunction(4,DAT_037fef30);
  puVar1 = DAT_037fef38/*REG_DISPSTAT*/;
  uVar2 = (uint)(short)alarm->pFire[1];
  *DAT_037fef38 =
       (ushort)((int)(uVar2 & DAT_037fef34) >> 1) |
       *DAT_037fef38 & 0x3f | (ushort)((uVar2 & 0xff) << 8);
  *puVar1 = *puVar1 | 0x20;
  OS_EnableIrqMask(4);
  return;
}

/* ---------------------------------------------------------- */

void OS_SetPeriodicAlarm(OSAlarm *alarm,int tick,ushort vcount,void *handler,void *arg)

{
  ushort uVar1;
  uint state;
  uint uVar2;

  state = thunk_OS_DisableInterrupts();
  if ((alarm == (OSAlarm *)0x0) || (alarm->pHandler != (undefined *)0x0)) {
    OS_Terminate();
  }
  uVar1 = *DAT_037fef98/*REG_VCOUNT*/;
  uVar2 = OSi_UpdateAlarmTick((uint)uVar1);
  alarm->pPeriod[0] = 1;
  *(short *)(alarm->pFire + 1) = (short)tick;
  if (tick <= (int)(uint)uVar1) {
    uVar2 = uVar2 + 1;
  }
  alarm->pFire[0] = uVar2;
  *(ushort *)((int)alarm->pFire + 6) = vcount;
  alarm->pHandler = handler;
  alarm->pArg = arg;
  alarm->pStart[0] = 0;
  OSi_InsertAlarm(alarm);
  thunk_OS_RestoreInterrupts(state);
  return;
}

/* ---------------------------------------------------------- */

void OS_SetAlarm(OSAlarm *alarm,int tick,ushort vcount,void *handler,void *arg)

{
  ushort uVar1;
  uint state;
  uint uVar2;

  state = thunk_OS_DisableInterrupts();
  if ((alarm == (OSAlarm *)0x0) || (alarm->pHandler != (undefined *)0x0)) {
    OS_Terminate();
  }
  uVar1 = *DAT_037feff8/*REG_VCOUNT*/;
  uVar2 = OSi_UpdateAlarmTick((uint)uVar1);
  alarm->pPeriod[0] = 0;
  *(short *)(alarm->pFire + 1) = (short)tick;
  if (tick <= (int)(uint)uVar1) {
    uVar2 = uVar2 + 1;
  }
  alarm->pFire[0] = uVar2;
  *(ushort *)((int)alarm->pFire + 6) = vcount;
  alarm->pHandler = handler;
  alarm->pArg = arg;
  alarm->pStart[0] = 0;
  OSi_InsertAlarm(alarm);
  thunk_OS_RestoreInterrupts(state);
  return;
}

/* ---------------------------------------------------------- */

void OS_CreateAlarm(OSAlarm *alarm)

{
  alarm->pHandler = (undefined *)0x0;
  alarm->dwTag = 0;
  alarm->pPeriod[1] = 0;
  return;
}

/* ---------------------------------------------------------- */

void OSi_RemoveAlarmFromQueue(OSAlarm *alarm)

{
  OSAlarm *pOVar1;
  OSAlarm *pOVar2;

  if (alarm != (OSAlarm *)0x0) {
    pOVar2 = alarm->pPrev;
    pOVar1 = alarm->pNext;
    if (pOVar1 == (OSAlarm *)0x0) {
      DAT_037ff02c[1] = pOVar2;
    }
    else {
      pOVar1->pPrev = pOVar2;
    }
    if (pOVar2 != (OSAlarm *)0x0) {
      pOVar2->pNext = pOVar1;
      return;
    }
    *DAT_037ff02c = pOVar1;
  }
  return;
}

/* ---------------------------------------------------------- */

void OSi_AppendAlarmToQueue(OSAlarm *alarm)

{
  undefined4 *puVar1;
  OSAlarm *pOVar2;

  puVar1 = DAT_037ff054;
  pOVar2 = (OSAlarm *)DAT_037ff054[1];
  alarm->pPrev = pOVar2;
  alarm->pNext = (OSAlarm *)0x0;
  puVar1[1] = alarm;
  if (pOVar2 == (OSAlarm *)0x0) {
    *puVar1 = alarm;
    OSi_SetAlarmVCountReg(alarm);
  }
  else {
    pOVar2->pNext = alarm;
  }
  return;
}

/* ---------------------------------------------------------- */

void OSi_InsertAlarm(OSAlarm *alarm)

{
  OSAlarm *pOVar1;
  OSAlarm *pOVar2;

  pOVar1 = (OSAlarm *)*DAT_037ff0a0;
  while( true ) {
    if (pOVar1 == (OSAlarm *)0x0) {
      OSi_AppendAlarmToQueue(alarm);
      return;
    }
    if ((alarm->pFire[0] <= pOVar1->pFire[0]) &&
       ((pOVar1->pFire[0] != alarm->pFire[0] || ((short)alarm->pFire[1] < (short)pOVar1->pFire[1])))
       ) break;
    pOVar1 = pOVar1->pNext;
  }
  pOVar2 = pOVar1->pPrev;
  alarm->pPrev = pOVar2;
  alarm->pNext = pOVar1;
  pOVar1->pPrev = alarm;
  if (pOVar2 != (OSAlarm *)0x0) {
    pOVar2->pNext = alarm;
    return;
  }
  *DAT_037ff0a0 = alarm;
  OSi_SetAlarmVCountReg(alarm);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

ushort OSi_GetAlarmVCount(void)

{
  return *DAT_037ff0ac;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void OS_InitAlarm(void)

{
  undefined4 *puVar1;

  if (*DAT_037ff0e0 == 0) {
    *DAT_037ff0e0 = 1;
    puVar1 = DAT_037ff0e4;
    *DAT_037ff0e4 = 0;
    puVar1[1] = 0;
    OS_DisableIrqMask(4);
    *DAT_037ff0e8 = 0;
    *DAT_037ff0ec = 0;
  }
  return;
}

/* ---------------------------------------------------------- */

void AlarmHandler(uint alarmId)

{
  int iVar1;

  do {
    iVar1 = PXI_SendWordByFifo(7,alarmId,0);
  } while (iVar1 < 0);
  return;
}

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

uint OSi_StartTickPeriodicAlarm(void)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  uint unaff_r4;
  ulonglong uVar4;

  uVar1 = OS_GetTickLo();
  if ((uVar1 == 0) || (iVar2 = OSi_IsAlarmInitialized(), iVar2 == 0)) {
    uVar3 = 0;
  }
  else if (*DAT_03802134 == 0) {
    OS_CreateAlarm(DAT_03802138);
    uVar4 = OS_GetTick();
    OS_SetPeriodicAlarm(DAT_03802138,(ulonglong)DAT_0380213c << 0x20,(ulonglong)unaff_r4 << 0x20,
                        (void *)(uVar4 + DAT_03802140),(void *)(uVar4 + DAT_03802140 >> 0x20));
    uVar3 = 1;
    *DAT_03802134 = 1;
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}

