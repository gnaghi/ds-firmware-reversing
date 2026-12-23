/* arm7boot (Part 2) -- sdk/snd.c  [NitroSDK SDK CODE (to be LINKED via lib*_sp.a, do not reimplement)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


void SND_SetSoundOutputControl
               (uchar masterVolume,uchar leftOutputFrom,uchar rightOutputFrom,uchar outputControl)

{
  *DAT_037ff434/*REG_SOUNDCNT+1*/ =
       masterVolume |
       leftOutputFrom << 2 |
       rightOutputFrom << 4 | ((*DAT_037ff434 & 0x80) != 0) << 7 | outputControl << 5;
  return;
}

/* ---------------------------------------------------------- */

void SND_SetMasterVolume(int volume)

{
  *DAT_037ff440/*REG_SOUNDCNT*/ = (char)volume;
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SndPowerOn(void)

{
  *DAT_037ff46c/*REG_POWCNT2*/ = *DAT_037ff46c | 1;
  Pm_SetControlBits();
  SVC_SetSoundBias(DAT_037ff470);
  boot_WaitByLoopScaled(DAT_037ff474);
  SndMasterEnable();
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SndPowerOff(void)

{
  SndMasterDisable();
  SVC_ResetSoundBias();
  boot_WaitByLoopScaled(DAT_037ff4a4);
  Pm_ClearControlBits(1);
  *DAT_037ff4a8/*REG_POWCNT2*/ = *DAT_037ff4a8 & 0xfffe;
  return;
}

/* ---------------------------------------------------------- */

void SndMasterDisable(void)

{
  *DAT_037ff4b8/*REG_SOUNDCNT+1*/ = *DAT_037ff4b8 & 0x7f;
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SndMasterEnable(void)

{
  *DAT_037ff4c8/*REG_SOUNDCNT+1*/ = *DAT_037ff4c8 | 0x80;
  return;
}

/* ---------------------------------------------------------- */

int SndCalcSurroundDecayPan(int pan,int decay)

{
  if (decay < 0x18) {
    pan = ((DAT_037ff50c - *DAT_037ff508) * 0x40 + (decay + 0x28) * *DAT_037ff508) * pan >> 0x15;
  }
  else if (0x68 < decay) {
    pan = ((*DAT_037ff508 + DAT_037ff50c) * 0x40 + (decay + -0x28) * -*DAT_037ff508) * pan >> 0x15;
  }
  return pan;
}

/* ---------------------------------------------------------- */

void SndApplySurroundDecay(int decay)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;

  *DAT_037ff548 = decay;
  uVar2 = DAT_037ff550;
  iVar1 = DAT_037ff54c;
  uVar4 = 0;
  do {
    if ((1 << (uVar4 & 0xff) & uVar2) != 0) {
      iVar3 = SndCalcSurroundDecayPan
                        ((uint)*(byte *)(iVar1 + uVar4),(uint)*(byte *)(uVar4 * 0x10 + DAT_037ff554/*REG_SOUND0CNT+2*/)
                        );
      *(char *)(uVar4 * 0x10 + DAT_037ff558/*REG_SOUND0CNT*/) = (char)iVar3;
    }
    uVar4 = uVar4 + 1;
  } while ((int)uVar4 < 0x10);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int SndChannelIsBusy(int chNo)

{
  if ((*(byte *)(chNo * 0x10 + DAT_037ff574/*REG_SOUND0CNT+3*/) & 0x80) != 0) {
    return 1;
  }
  return 0;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SndChannelSetPan(int chNo,uchar pan)

{
  int iVar1;

  *(uchar *)(chNo * 0x10 + DAT_037ff5a8/*REG_SOUND0CNT+2*/) = pan;
  if ((0 < *DAT_037ff5ac) && ((1 << (chNo & 0xffU) & DAT_037ff5b0) != 0)) {
    iVar1 = SndCalcSurroundDecayPan((uint)*(byte *)(DAT_037ff5b4 + chNo),(uint)pan);
    *(char *)(chNo * 0x10 + DAT_037ff5b8/*REG_SOUND0CNT*/) = (char)iVar1;
  }
  return;
}

/* ---------------------------------------------------------- */

void SndChannelSetTimer(int param_1,short param_2)

{
  *(short *)(param_1 * 0x10 + DAT_037ff5cc/*REG_SOUND0TMR*/) = (short)DAT_037ff5c8 - param_2;
  return;
}

/* ---------------------------------------------------------- */

void SND_SetChannelVolume(uint param_1,int param_2,short param_3)

{
  *(char *)(DAT_037ff614 + param_1) = (char)param_2;
  if ((0 < *DAT_037ff618) && ((1 << (param_1 & 0xff) & DAT_037ff61c) != 0)) {
    param_2 = SndCalcSurroundDecayPan(param_2,(uint)*(byte *)(param_1 * 0x10 + DAT_037ff620/*REG_SOUND0CNT+2*/));
  }
  *(ushort *)(param_1 * 0x10 + DAT_037ff624/*REG_SOUND0CNT*/) = param_3 << 8 | (ushort)param_2;
  return;
}

/* ---------------------------------------------------------- */

void SND_StopChannel(int chNo,int flags)

{
  uint uVar1;
  uint *puVar2;

  puVar2 = (uint *)(chNo * 0x10 + DAT_037ff644/*REG_SOUND0CNT*/);
  uVar1 = *puVar2 & DAT_037ff648;
  if ((flags & 1U) != 0) {
    uVar1 = uVar1 | DAT_037ff64c;
  }
  *puVar2 = uVar1;
  return;
}

/* ---------------------------------------------------------- */

void SND_SetupChannelNoise(int chNo,int volume,int shift,int timer,int pan)

{
  *(char *)(DAT_037ff69c + chNo) = (char)volume;
  if ((0 < *DAT_037ff6a0) && ((1 << (chNo & 0xffU) & DAT_037ff6a4) != 0)) {
    volume = SndCalcSurroundDecayPan(volume,pan);
  }
  *(uint *)(chNo * 0x10 + DAT_037ff6ac/*REG_SOUND0CNT*/) = volume | pan << 0x10 | DAT_037ff6a8 | shift << 8;
  *(short *)(chNo * 0x10 + DAT_037ff6b4/*REG_SOUND0TMR*/) = (short)DAT_037ff6b0 - (short)timer;
  return;
}

/* ---------------------------------------------------------- */

void SND_SetupChannelPsg(uint param_1,int param_2,uint param_3,int param_4,short param_5,int param_6
                        )

{
  *(char *)(DAT_037ff708 + param_1) = (char)param_3;
  if ((0 < *DAT_037ff70c) && ((1 << (param_1 & 0xff) & DAT_037ff710) != 0)) {
    param_3 = SndCalcSurroundDecayPan(param_3,param_6);
  }
  *(uint *)(param_1 * 0x10 + DAT_037ff718/*REG_SOUND0CNT*/) =
       param_3 | param_4 << 8 | param_2 << 0x18 | DAT_037ff714 | param_6 << 0x10;
  *(short *)(param_1 * 0x10 + DAT_037ff720/*REG_SOUND0TMR*/) = (short)DAT_037ff71c - param_5;
  return;
}

/* ---------------------------------------------------------- */

void SND_SetupChannelPcm(int chNo,void *dataaddr,int format,int loop,int loopStart,int loopLen,
                        int volume,int shift,int timer,int pan)

{
  int iVar1;

  iVar1 = chNo * 0x10;
  *(char *)(DAT_037ff790 + chNo) = (char)volume;
  if ((0 < *DAT_037ff794) && ((1 << (chNo & 0xffU) & DAT_037ff798) != 0)) {
    volume = SndCalcSurroundDecayPan(volume,pan);
  }
  *(int *)(iVar1 + DAT_037ff79c/*REG_SOUND0CNT*/) = volume | shift << 8 | pan << 0x10 | format << 0x1d | loop << 0x1b
  ;
  *(short *)(iVar1 + DAT_037ff7a4/*REG_SOUND0TMR*/) = (short)DAT_037ff7a0 - (short)timer;
  *(short *)(iVar1 + DAT_037ff7a8/*REG_SOUND0PNT*/) = (short)loopStart;
  *(int *)(iVar1 + DAT_037ff7ac/*REG_SOUND0LEN*/) = loopLen;
  *(void **)(iVar1 + DAT_037ff7b0/*REG_SOUND0SAD*/) = dataaddr;
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

ushort SND_CalcRandom(void)

{
  int iVar1;

  iVar1 = DAT_037ff7d0 * *DAT_037ff7cc + DAT_037ff7d4;
  *DAT_037ff7cc = iVar1;
  return (ushort)((uint)iVar1 >> 0x10);
}

/* ---------------------------------------------------------- */

char SND_SinIdx(int index)

{
  if (index < 0x20) {
    return *(char *)(DAT_037ff814 + index);
  }
  if (index < 0x40) {
    return *(char *)(DAT_037ff814 + (0x40 - index));
  }
  if (index < 0x60) {
    return -*(char *)(DAT_037ff814 + index + -0x40);
  }
  return -*(char *)(DAT_037ff814 + (0x20 - (index + -0x60)));
}

/* ---------------------------------------------------------- */

ushort SND_CalcChannelVolume(int dB)

{
  ushort uVar1;
  short sVar2;
  int iVar3;

  iVar3 = DAT_037ff868;
  if ((DAT_037ff868 <= dB) && (iVar3 = dB, 0 < dB)) {
    iVar3 = 0;
  }
  uVar1 = SVC_GetVolumeTable(iVar3 + DAT_037ff86c);
  if (iVar3 < -0xf0) {
    sVar2 = 3;
  }
  else if (iVar3 < -0x78) {
    sVar2 = 2;
  }
  else if (iVar3 < -0x3c) {
    sVar2 = 1;
  }
  else {
    sVar2 = 0;
  }
  return sVar2 << 8 | uVar1;
}

/* ---------------------------------------------------------- */

ushort SND_CalcTimer(int orgTimer,int pitch)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  ulonglong uVar5;
  longlong lVar6;
  ulonglong uVar7;

  iVar3 = 0;
  for (iVar2 = -pitch; iVar2 < 0; iVar2 = iVar2 + DAT_037ff91c) {
    iVar3 = iVar3 + -1;
  }
  for (; DAT_037ff91c <= iVar2; iVar2 = iVar2 - DAT_037ff91c) {
    iVar3 = iVar3 + 1;
  }
  uVar1 = SVC_GetPitchTable();
  uVar5 = _ll_mul(uVar1 + DAT_037ff920,(uint)CARRY4(uVar1,DAT_037ff920),orgTimer,orgTimer >> 0x1f);
  uVar1 = (uint)(uVar5 >> 0x20);
  iVar2 = iVar3 + -0x10;
  if (iVar2 < 1) {
    lVar6 = _ll_ushift_r((uint)uVar5,uVar1,-iVar2);
  }
  else {
    if (0x1f < iVar2) {
      return (ushort)DAT_037ff924;
    }
    uVar7 = _ll_shift_l(0xffffffff,-1,0x20 - iVar2);
    if ((uVar5 & uVar7) != 0) {
      return (ushort)DAT_037ff924;
    }
    lVar6 = _ll_shift_l((uint)uVar5,uVar1,iVar3 - 0x10);
  }
  uVar4 = (uint)((ulonglong)lVar6 >> 0x20);
  uVar1 = (uint)lVar6;
  if (uVar4 == 0 && (0xf < uVar1) <= uVar4) {
    uVar1 = 0x10;
  }
  else if ((uint)(uVar1 <= DAT_037ff924) <= -uVar4) {
    uVar1 = DAT_037ff924;
  }
  return (ushort)uVar1;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SndAlarmCallback(void)

{
                    /* WARNING: Could not recover jumptable at 0x037ff9d8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_037ff9e0)(DAT_037ff9dc,2,0);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

uint SND_WaitForIntervalTimer(void)

{
  void *local_8 [2];

  OS_ReceiveMessage(DAT_037ff9fc,local_8,1);
  return (uint)local_8[0];
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SND_StartIntervalTimer(void)

{
  uint unaff_r4;
  ulonglong uVar1;

  uVar1 = OS_GetTick();
  OS_SetPeriodicAlarm(DAT_037ffa38,(ulonglong)DAT_037ffa30 << 0x20,(ulonglong)unaff_r4 << 0x20,
                      (void *)(uVar1 + DAT_037ffa3c),(void *)(uVar1 + DAT_037ffa3c >> 0x20));
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SND_InitIntervalTimer(void)

{
  OS_InitMessageQueue(DAT_037ffa5c,DAT_037ffa60,8);
  OS_CreateAlarm(DAT_037ffa64);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SND_CreateThread(uint threadPrio)

{
  OS_CreateThread(DAT_037ffa90,DAT_037ffa94,(void *)0x0,DAT_037ffa98,DAT_037ffa8c,threadPrio);
  OS_WakeupThreadDirect(DAT_037ffa90);
  return;
}

/* ---------------------------------------------------------- */

void SND_Init(uint threadPrio)

{
  SND_CommandInit();
  SND_CreateThread(threadPrio);
  return;
}

/* ---------------------------------------------------------- */

int SndExChannelIsActive(SNDExChannel *ch_p)

{
  if (((&ch_p->bMyNo)[DAT_037ffac4/*REG_SNDCAP0CNT*/] & 0x80) != 0) {
    return 1;
  }
  return 0;
}

/* ---------------------------------------------------------- */

void SND_SetupCapture(int capture,int format,void *buffer_addr,int length,int repeat,int in,int out)

{
  *(byte *)(capture + DAT_037ffb04/*REG_SNDCAP0CNT*/) =
       (byte)out | (byte)(in << 1) | (byte)(format << 3) | (repeat == 0) << 2;
  *(void **)(capture * 8 + DAT_037ffb08/*REG_SNDCAP0DAD*/) = buffer_addr;
  *(short *)(capture * 8 + DAT_037ffb0c/*REG_SNDCAP0LEN*/) = (short)length;
  return;
}

/* ---------------------------------------------------------- */

int LfoMain(SNDExChannel *ch_p,int doPeriodicProc)

{
  uchar uVar1;
  uint a_lo;
  int a_hi;
  uint uVar2;
  longlong lVar3;

  a_lo = SND_GetLfoValue(&ch_p->lfo);
  a_hi = (int)a_lo >> 0x1f;
  lVar3 = (longlong)(int)a_lo;
  uVar2 = 0;
  if (a_lo != 0) {
    uVar1 = (ch_p->lfo).param.bTarget;
    if (uVar1 == '\0') {
      lVar3 = CONCAT44(a_hi << 6 | a_lo >> 0x1a,a_lo << 6);
    }
    else if (uVar1 == '\x01') {
      lVar3 = _ll_mul(a_lo,a_hi,0x3c,0);
    }
    else if (uVar1 == '\x02') {
      lVar3 = CONCAT44(a_hi << 6 | a_lo >> 0x1a,a_lo << 6);
    }
    uVar2 = (uint)lVar3 >> 0xe | (int)((ulonglong)lVar3 >> 0x20) << 0x12;
  }
  if (doPeriodicProc != 0) {
    SND_UpdateLfo(&ch_p->lfo);
  }
  return uVar2;
}

int SND_UpdateExChannelEnvelope(SNDExChannel *ch_p,int doPeriodicProc)

{
  int iVar1;

  if (doPeriodicProc != 0) {
    switch(ch_p->bEnv_status) {
    case '\0':
      ch_p->nEnv_decay = -((int)((uint)ch_p->bAttack * -ch_p->nEnv_decay) >> 8);
      if (ch_p->nEnv_decay == 0) {
        ch_p->bEnv_status = '\x01';
      }
      break;
    case '\x01':
      iVar1 = *(short *)(DAT_037ffc58 + (uint)ch_p->bSustain * 2) * 0x80;
      ch_p->nEnv_decay = ch_p->nEnv_decay - (uint)ch_p->wDecay;
      if (ch_p->nEnv_decay <= iVar1) {
        ch_p->nEnv_decay = iVar1;
        ch_p->bEnv_status = '\x02';
      }
      break;
    case '\x03':
      ch_p->nEnv_decay = ch_p->nEnv_decay - (uint)ch_p->wRelease;
    }
  }
  return ch_p->nEnv_decay >> 7;
}

/* ---------------------------------------------------------- */

int CompareExChannelVolume(SNDExChannel *a,SNDExChannel *b)

{
  int iVar1;
  int iVar2;

  iVar2 = (int)((a->wVolume & 0xff) << 4) >> *(sbyte *)(DAT_037ffc9c + ((int)(uint)a->wVolume >> 8))
  ;
  iVar1 = (int)((b->wVolume & 0xff) << 4) >> *(sbyte *)(DAT_037ffc9c + ((int)(uint)b->wVolume >> 8))
  ;
  if (iVar2 == iVar1) {
    iVar1 = 0;
  }
  else if (iVar2 < iVar1) {
    iVar1 = 1;
  }
  else {
    iVar1 = -1;
  }
  return iVar1;
}

/* ---------------------------------------------------------- */

uint CalcRelease(int release)

{
  uint uVar1;
  longlong lVar2;

  uVar1 = DAT_037ffcd8;
  if ((release != 0x7f) && (uVar1 = DAT_037ffcdc, release != 0x7e)) {
    if (release < 0x32) {
      uVar1 = release * 2 + 1U & 0xffff;
    }
    else {
      lVar2 = _s32_div(DAT_037ffce0,0x7e - release);
      uVar1 = (uint)lVar2 & 0xffff;
    }
  }
  return uVar1;
}

/* ---------------------------------------------------------- */

void StartExChannel(SNDExChannel *ch_p,int length)

{
  uchar *puVar1;

  ch_p->nEnv_decay = DAT_037ffd14;
  ch_p->bEnv_status = '\0';
  ch_p->nLength = length;
  SND_StartLfo(&ch_p->lfo);
  puVar1 = &ch_p->bFlags;
  *puVar1 = *puVar1 | 2;
  *puVar1 = *puVar1 & 0xfe | 1;
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void InitAllocExChannel(SNDExChannel *ch_p,void *callback,void *callbackData,uchar prio)

{
  ch_p->pNextLink = (undefined *)0x0;
  ch_p->pCallback = callback;
  ch_p->pCallback_data = callbackData;
  ch_p->nLength = 0;
  ch_p->bPrio = prio;
  ch_p->wVolume = 0x7f;
  ch_p->bFlags = ch_p->bFlags & 0xfd;
  ch_p->bKey = '<';
  ch_p->bOriginal_key = '<';
  ch_p->bVelocity = '\x7f';
  ch_p->cInit_pan = '\0';
  ch_p->nUser_decay = 0;
  ch_p->nUser_pitch = 0;
  ch_p->cUser_pan = '\0';
  ch_p->nSweep_pitch = 0;
  ch_p->nSweep_length = 0;
  ch_p->nSweep_counter = 0;
  ch_p->bAttack = '\x7f';
  ch_p->wDecay = 0x7f;
  ch_p->bSustain = '\x7f';
  ch_p->wRelease = 0x7f;
  SND_InitLfoParam(&(ch_p->lfo).param);
  return;
}

/* ---------------------------------------------------------- */

int SND_GetLfoValue(SNDLfo *lfo)

{
  char cVar1;
  int iVar2;

  if ((lfo->param).bDepth == '\0') {
    iVar2 = 0;
  }
  else if (lfo->wDelay_counter < (lfo->param).wDelay) {
    iVar2 = 0;
  }
  else {
    cVar1 = SND_SinIdx((uint)(lfo->wCounter >> 8));
    iVar2 = (int)cVar1 * (uint)(lfo->param).bDepth * (uint)(lfo->param).bRange;
  }
  return iVar2;
}

/* ---------------------------------------------------------- */

void SND_UpdateLfo(SNDLfo *lfo)

{
  ushort *puVar1;
  int iVar2;
  uint uVar3;

  if (lfo->wDelay_counter < (lfo->param).wDelay) {
    lfo->wDelay_counter = lfo->wDelay_counter + 1;
  }
  else {
    iVar2 = (uint)(lfo->param).bSpeed * 0x40;
    for (uVar3 = (uint)lfo->wCounter + iVar2 >> 8; 0x7f < uVar3; uVar3 = uVar3 - 0x80) {
    }
    puVar1 = &lfo->wCounter;
    *puVar1 = *puVar1 + (short)iVar2;
    *puVar1 = *puVar1 & 0xff;
    *puVar1 = *puVar1 | (ushort)(uVar3 << 8);
  }
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SND_StartLfo(SNDLfo *lfo)

{
  lfo->wCounter = 0;
  lfo->wDelay_counter = 0;
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SND_InitLfoParam(SNDLfoParam *lfo)

{
  lfo->bTarget = '\0';
  lfo->bDepth = '\0';
  lfo->bRange = '\x01';
  lfo->bSpeed = '\x10';
  lfo->wDelay = 0;
  return;
}

/* ---------------------------------------------------------- */

void SND_InvalidateWave(uint param_1,uint param_2)

{
  int iVar1;
  uint chNo;

  chNo = 0;
  do {
    iVar1 = DAT_037ffe48 + chNo * 0x54;
    if (((*(char *)(iVar1 + 1) == '\0') && (param_1 <= *(uint *)(iVar1 + 0x44))) &&
       (*(uint *)(iVar1 + 0x44) <= param_2)) {
      *(byte *)(iVar1 + 3) = *(byte *)(iVar1 + 3) & 0xfd;
      SND_StopChannel(chNo,0);
    }
    chNo = chNo + 1 & 0xff;
  } while (chNo < 0x10);
  return;
}

/* ---------------------------------------------------------- */

void SND_UnlockChannel(uint chBitMask,uint flags)

{
  if ((flags & 1) != 0) {
    *DAT_037ffe68 = *DAT_037ffe68 & ~chBitMask;
    return;
  }
  *DAT_037ffe6c = *DAT_037ffe6c & ~chBitMask;
  return;
}

/* ---------------------------------------------------------- */

void SND_LockChannel(uint chBitMask,uint flags)

{
  uint chNo;
  int iVar1;
  uint uVar2;

  chNo = 0;
  for (uVar2 = chBitMask; ((int)chNo < 0x10 && (uVar2 != 0)); uVar2 = uVar2 >> 1) {
    if (((uVar2 & 1) != 0) &&
       (iVar1 = DAT_037fff10 + chNo * 0x54, (*DAT_037fff14 & 1 << (chNo & 0xff)) == 0)) {
      if (*(int *)(iVar1 + 0x48) != 0) {
        _call_via_r3();
      }
      SND_StopChannel(chNo,0);
      *(undefined1 *)(iVar1 + 0x22) = 0;
      SND_FreeExChannel(iVar1);
      *(undefined1 *)(iVar1 + 4) = 0;
      *(byte *)(iVar1 + 3) = *(byte *)(iVar1 + 3) & 0xfe;
    }
    chNo = chNo + 1;
  }
  if ((flags & 1) == 0) {
    *DAT_037fff14 = *DAT_037fff14 | chBitMask;
  }
  else {
    *DAT_037fff18 = *DAT_037fff18 | chBitMask;
  }
  return;
}

/* ---------------------------------------------------------- */

void SND_StopUnlockedChannel(uint param_1)

{
  uint chNo;
  int iVar1;

  chNo = 0;
  for (; ((int)chNo < 0x10 && (param_1 != 0)); param_1 = param_1 >> 1) {
    if (((param_1 & 1) != 0) &&
       (iVar1 = DAT_037fff98 + chNo * 0x54, (*DAT_037fff9c & 1 << (chNo & 0xff)) == 0)) {
      if (*(int *)(iVar1 + 0x48) != 0) {
        _call_via_r3();
      }
      SND_StopChannel(chNo,0);
      *(undefined1 *)(iVar1 + 0x22) = 0;
      SND_FreeExChannel(iVar1);
      *(undefined1 *)(iVar1 + 4) = 0;
      *(byte *)(iVar1 + 3) = *(byte *)(iVar1 + 3) & 0xfe;
    }
    chNo = chNo + 1;
  }
  return;
}

/* ---------------------------------------------------------- */

void SND_FreeExChannel(int param_1)

{
  if (param_1 != 0) {
    *(undefined4 *)(param_1 + 0x48) = 0;
    *(undefined4 *)(param_1 + 0x4c) = 0;
  }
  return;
}

/* ---------------------------------------------------------- */

SNDExChannel * SND_AllocExChannel(uint param_1,int param_2,int param_3,void *param_4,void *param_5)

{
  int iVar1;
  SNDExChannel *ch_p;
  SNDExChannel *a;
  int iVar2;
  SNDExChannel *b;

  param_1 = param_1 & ~*DAT_03800060;
  if (param_3 == 0) {
    param_1 = param_1 & ~*DAT_03800064;
  }
  iVar2 = 0;
  a = (SNDExChannel *)0x0;
  do {
    ch_p = a;
    if (((param_1 & 1 << (uint)*(byte *)(DAT_03800068 + iVar2)) != 0) &&
       (b = (SNDExChannel *)(DAT_0380006c + (uint)*(byte *)(DAT_03800068 + iVar2) * 0x54), ch_p = b,
       a != (SNDExChannel *)0x0)) {
      ch_p = a;
      if ((b->bPrio <= a->bPrio) &&
         ((b->bPrio != a->bPrio || (iVar1 = CompareExChannelVolume(a,b), iVar1 < 0)))) {
        ch_p = b;
      }
    }
    iVar2 = iVar2 + 1;
    a = ch_p;
  } while (iVar2 < 0x10);
  if (ch_p == (SNDExChannel *)0x0) {
    ch_p = (SNDExChannel *)0x0;
  }
  else if (param_2 < (int)(uint)ch_p->bPrio) {
    ch_p = (SNDExChannel *)0x0;
  }
  else {
    if (ch_p->pCallback != (undefined *)0x0) {
      _call_via_r3();
    }
    ch_p->bPan_range = '\x02';
    ch_p->bFlags = ch_p->bFlags & 0xfe;
    InitAllocExChannel(ch_p,param_4,param_5,(uchar)param_2);
  }
  return ch_p;
}

/* ---------------------------------------------------------- */

int SND_IsExChannelActive(SNDExChannel *ch_p)

{
  return ch_p->bFlags & 1;
}

/* ---------------------------------------------------------- */

void SND_ReleaseExChannel(int param_1)

{
  *(undefined1 *)(param_1 + 2) = 3;
  return;
}

/* ---------------------------------------------------------- */

void SND_SetExChannelRelease(SNDExChannel *ch_p,int release)

{
  uint uVar1;

  uVar1 = CalcRelease(release);
  ch_p->wRelease = (ushort)uVar1;
  return;
}

/* ---------------------------------------------------------- */

void SND_SetExChannelSustain(SNDExChannel *ch_p,int sustain)

{
  ch_p->bSustain = (uchar)sustain;
  return;
}

/* ---------------------------------------------------------- */

void SND_SetExChannelDecay(SNDExChannel *ch_p,int decay)

{
  uint uVar1;

  uVar1 = CalcRelease(decay);
  ch_p->wDecay = (ushort)uVar1;
  return;
}

/* ---------------------------------------------------------- */

void SND_SetExChannelAttack(SNDExChannel *ch_p,int attack)

{
  if (attack < 0x6d) {
    ch_p->bAttack = 0xff - (char)attack;
    return;
  }
  ch_p->bAttack = *(uchar *)(DAT_038000c4 + (0x7f - attack));
  return;
}

/* ---------------------------------------------------------- */

int SND_StartExChannelNoise(SNDExChannel *ch_p,int length)

{
  int iVar1;

  if (ch_p->bMyNo < 0xe) {
    iVar1 = 0;
  }
  else if (ch_p->bMyNo < 0x10) {
    ch_p->bType = '\x02';
    (ch_p->wave).wTimer = (ushort)DAT_038000f4;
    StartExChannel(ch_p,length);
    iVar1 = 1;
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}

/* ---------------------------------------------------------- */

uint SND_StartExChannelPsg(SNDExChannel *ch_p,uint duty,int length)

{
  uint uVar1;

  if (ch_p->bMyNo < 8) {
    uVar1 = 0;
  }
  else if (ch_p->bMyNo < 0xe) {
    ch_p->bType = '\x01';
    ch_p->pData = (undefined *)duty;
    (ch_p->wave).wTimer = (ushort)DAT_03800128;
    StartExChannel(ch_p,length);
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* ---------------------------------------------------------- */

uint SND_StartExChannelPcm(SNDExChannel *ch_p,SNDWaveParam *wave,void *data,int length)

{
  uchar uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;

  ch_p->bType = '\0';
  uVar1 = wave->bLoopflag;
  uVar2 = wave->wRate;
  uVar3 = wave->wTimer;
  uVar4 = wave->wLoopstart;
  (ch_p->wave).bFormat = wave->bFormat;
  (ch_p->wave).bLoopflag = uVar1;
  (ch_p->wave).wRate = uVar2;
  (ch_p->wave).wTimer = uVar3;
  (ch_p->wave).wLoopstart = uVar4;
  (ch_p->wave).dwLooplen = wave->dwLooplen;
  ch_p->pData = data;
  StartExChannel(ch_p,length);
  return 1;
}

/* ---------------------------------------------------------- */

void SND_ExChannelMain(int doPeriodicProc)

{
  byte bVar1;
  byte bVar2;
  uchar uVar3;
  char cVar4;
  char cVar5;
  short sVar6;
  ushort uVar7;
  ushort uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  SNDExChannel *ch_p;
  int local_34;
  int local_30;
  uint local_1c;

  local_34 = 0;
  local_1c = 0;
  local_30 = 0;
  do {
    ch_p = (SNDExChannel *)(DAT_03800334 + local_34 * 0x54);
    if ((ch_p->bFlags & 1) != 0) {
      if ((ch_p->bFlags & 3) >> 1 == 0) {
        iVar11 = SndChannelIsBusy(local_34);
        if (iVar11 == 0) {
          if (ch_p->pCallback == (undefined *)0x0) {
            ch_p->bPrio = '\0';
          }
          else {
            _call_via_r3();
          }
          ch_p->wVolume = 0;
          ch_p->bFlags = ch_p->bFlags & 0xfe;
          goto LAB_03800320;
        }
      }
      else {
        ch_p->bPan_range = ch_p->bPan_range | 1;
        ch_p->bFlags = ch_p->bFlags & 0xfd;
      }
      sVar6 = *(short *)(DAT_03800338 + (uint)ch_p->bVelocity * 2);
      bVar1 = ch_p->bKey;
      bVar2 = ch_p->bOriginal_key;
      iVar9 = SND_UpdateExChannelEnvelope(ch_p,doPeriodicProc);
      iVar9 = sVar6 + iVar9;
      iVar10 = SweepMain(ch_p,doPeriodicProc);
      iVar10 = ((uint)bVar1 - (uint)bVar2) * 0x40 + iVar10;
      iVar11 = LfoMain(ch_p,doPeriodicProc);
      uVar3 = (ch_p->lfo).param.bTarget;
      if (uVar3 == '\0') {
        iVar10 = iVar10 + iVar11;
        iVar11 = 0;
      }
      else if (uVar3 == '\x01') {
        iVar9 = iVar9 + iVar11;
        iVar11 = local_30;
      }
      else if (uVar3 != '\x02') {
        iVar11 = local_30;
      }
      iVar9 = iVar9 + ch_p->nUser_decay;
      sVar6 = ch_p->nUser_pitch;
      cVar4 = ch_p->cUser_pan;
      cVar5 = ch_p->cInit_pan;
      if ((ch_p->bEnv_status == '\x03') && (iVar9 <= DAT_0380033c)) {
        ch_p->bPan_range = '\x02';
        if (ch_p->pCallback == (undefined *)0x0) {
          ch_p->bPrio = '\0';
        }
        else {
          _call_via_r3();
        }
        ch_p->wVolume = 0;
        ch_p->bFlags = ch_p->bFlags & 0xfe;
      }
      else {
        uVar7 = SND_CalcChannelVolume(iVar9);
        uVar8 = SND_CalcTimer((uint)(ch_p->wave).wTimer,iVar10 + sVar6);
        uVar12 = (uint)uVar8;
        if (ch_p->bType == '\x01') {
          uVar12 = uVar12 & DAT_03800340;
        }
        uVar13 = iVar11 + cVar4 + (int)cVar5 + 0x40;
        uVar14 = local_1c;
        if ((-1 < (int)uVar13) && (uVar14 = uVar13, 0x7f < (int)uVar13)) {
          uVar14 = 0x7f;
        }
        if (uVar7 != ch_p->wVolume) {
          ch_p->wVolume = uVar7;
          ch_p->bPan_range = ch_p->bPan_range | 8;
        }
        if (uVar12 != ch_p->wTimer) {
          ch_p->wTimer = (ushort)uVar12;
          ch_p->bPan_range = ch_p->bPan_range | 4;
        }
        if (uVar14 != ch_p->bPan) {
          ch_p->bPan = (uchar)uVar14;
          ch_p->bPan_range = ch_p->bPan_range | 0x10;
        }
        if (((doPeriodicProc != 0) && (0 < ch_p->nLength)) &&
           (ch_p->nLength = ch_p->nLength + -1, ch_p->nLength == 0)) {
          if (ch_p->pCallback == (undefined *)0x0) {
            ch_p->bPrio = '\x01';
          }
          else {
            _call_via_r3();
          }
          SND_ReleaseExChannel(ch_p);
        }
      }
    }
LAB_03800320:
    local_34 = local_34 + 1;
    if (0xf < local_34) {
      return;
    }
  } while( true );
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SND_UpdateExChannel(void)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  byte *pbVar6;

  iVar4 = 0;
  do {
    iVar5 = DAT_0380047c + iVar4 * 0x54;
    if (*(byte *)(iVar5 + 4) != 0) {
      if ((*(byte *)(iVar5 + 4) & 2) != 0) {
        SND_StopChannel(iVar4,0);
      }
      if ((*(byte *)(iVar5 + 4) & 1) == 0) {
        if ((*(byte *)(iVar5 + 4) & 4) != 0) {
          SndChannelSetTimer(iVar4,*(undefined2 *)(iVar5 + 0x26));
        }
        if ((*(byte *)(iVar5 + 4) & 8) != 0) {
          SND_SetChannelVolume
                    (iVar4,*(ushort *)(iVar5 + 0x24) & 0xff,
                     (int)(uint)*(ushort *)(iVar5 + 0x24) >> 8);
        }
        if ((*(byte *)(iVar5 + 4) & 0x10) != 0) {
          SndChannelSetPan(iVar4,*(uchar *)(iVar5 + 0x23));
        }
      }
      else {
        cVar1 = *(char *)(iVar5 + 1);
        if (cVar1 == '\0') {
          if (*(char *)(iVar5 + 0x39) == '\0') {
            iVar3 = 2;
          }
          else {
            iVar3 = 1;
          }
          SND_SetupChannelPcm(iVar4,*(void **)(iVar5 + 0x44),(uint)*(byte *)(iVar5 + 0x38),iVar3,
                              (uint)*(ushort *)(iVar5 + 0x3e),*(int *)(iVar5 + 0x40),
                              *(ushort *)(iVar5 + 0x24) & 0xff,
                              (int)(uint)*(ushort *)(iVar5 + 0x24) >> 8,
                              (uint)*(ushort *)(iVar5 + 0x26),(uint)*(byte *)(iVar5 + 0x23));
        }
        else if (cVar1 == '\x01') {
          SND_SetupChannelPsg(iVar4,*(undefined4 *)(iVar5 + 0x44),*(ushort *)(iVar5 + 0x24) & 0xff,
                              (int)(uint)*(ushort *)(iVar5 + 0x24) >> 8,
                              *(undefined2 *)(iVar5 + 0x26),*(undefined1 *)(iVar5 + 0x23));
        }
        else if (cVar1 == '\x02') {
          SND_SetupChannelNoise
                    (iVar4,*(ushort *)(iVar5 + 0x24) & 0xff,
                     (int)(uint)*(ushort *)(iVar5 + 0x24) >> 8,(uint)*(ushort *)(iVar5 + 0x26),
                     (uint)*(byte *)(iVar5 + 0x23));
        }
      }
    }
    iVar5 = DAT_0380047c;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x10);
  iVar4 = 0;
  do {
    iVar3 = iVar5 + iVar4 * 0x54;
    bVar2 = *(byte *)(iVar3 + 4);
    if (bVar2 != 0) {
      if ((bVar2 & 1) != 0) {
        pbVar6 = (byte *)(iVar4 * 0x10 + DAT_03800480/*REG_SOUND0CNT+3*/);
        *pbVar6 = *pbVar6 | 0x80;
      }
      *(undefined1 *)(iVar3 + 4) = 0;
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x10);
  return;
}

/* ---------------------------------------------------------- */

void SND_ExChannelInit(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  byte *pbVar4;

  iVar1 = DAT_038004b8;
  iVar2 = 0;
  do {
    iVar3 = iVar1 + iVar2 * 0x54;
    *(char *)(iVar1 + iVar2 * 0x54) = (char)iVar2;
    *(undefined1 *)(iVar3 + 4) = 0;
    pbVar4 = (byte *)(iVar3 + 3);
    *pbVar4 = *pbVar4 & 0xfe;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x10);
  *DAT_038004bc = 0;
  *DAT_038004c0 = 0;
  return;
}

/* ---------------------------------------------------------- */

int SndSeqAllocChannel(void)

{
  byte bVar1;
  int iVar2;

  iVar2 = 0;
  while( true ) {
    if (0x1f < iVar2) {
      return -1;
    }
    bVar1 = *(byte *)(DAT_038004f4 + iVar2 * 0x40);
    if ((bVar1 & 1) == 0) break;
    iVar2 = iVar2 + 1;
  }
  *(byte *)(DAT_038004f4 + iVar2 * 0x40) = bVar1 & 0xfe | 1;
  return iVar2;
}

/* ---------------------------------------------------------- */

short * SndSeqGetVariablePtr(SNDPlayer *player,int varNo)

{
  int iVar1;

  iVar1 = *DAT_03800524;
  if (iVar1 == 0) {
    return (short *)0x0;
  }
  if (varNo < 0x10) {
    return (short *)(iVar1 + 0x20 + (uint)player->bPad2_ * 0x24 + varNo * 2);
  }
  return (short *)(iVar1 + DAT_03800528 + (varNo + -0x10) * 2);
}

/* ---------------------------------------------------------- */

uint SndSeqPlayerSeqMain(SNDPlayer *player)

{
  bool bVar1;
  SNDTrack *track;
  int iVar2;
  int trackIndex;

  bVar1 = false;
  trackIndex = 0;
  do {
    track = SndSeqGetTrack(player,trackIndex);
    if ((track != (SNDTrack *)0x0) && (track->pCur != (undefined *)0x0)) {
      iVar2 = SndSeqTrackMain(track,player);
      if (iVar2 == 0) {
        bVar1 = true;
      }
      else {
        SndSeqPlayerFreeTrack(player,trackIndex);
      }
    }
    trackIndex = trackIndex + 1;
  } while (trackIndex < 0x10);
  return (uint)!bVar1;
}

int SndSeqTrackMain(SNDTrack *track,SNDPlayer *player)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  short sVar4;
  int iVar5;
  SNDTrack *track_00;
  uint uVar6;
  short *psVar7;
  uint uVar8;
  int key;
  bool bVar9;
  bool bVar10;
  longlong lVar11;
  uint local_30;
  uint local_2c;

  if ((track->bFlags & 0x1f) >> 4 != 0) {
    if (track->pChannel_list != (SNDExChannel *)0x0) {
      return 0;
    }
    track->bFlags = track->bFlags & 0xef;
  }
  if ((0 < track->nWait) && (track->nWait = track->nWait + -1, 0 < track->nWait)) {
    return 0;
  }
  InitCache((uint)track->pCur);
  do {
    while( true ) {
      while( true ) {
        while( true ) {
          if ((track->nWait != 0) || ((track->bFlags & 0x1f) >> 4 != 0)) {
            return 0;
          }
          local_2c = 1;
          bVar1 = ReadByte(track);
          uVar6 = (uint)bVar1;
          if (uVar6 == 0xa2) {
            bVar1 = ReadByte(track);
            uVar6 = (uint)bVar1;
            local_2c = (track->bFlags & 0x7f) >> 6;
          }
          bVar9 = uVar6 != 0xa0;
          if (!bVar9) {
            bVar1 = ReadByte(track);
            uVar6 = (uint)bVar1;
            local_30 = 3;
          }
          bVar10 = uVar6 != 0xa1;
          if (!bVar10) {
            bVar1 = ReadByte(track);
            uVar6 = (uint)bVar1;
            local_30 = 4;
          }
          if ((uVar6 & 0x80) != 0) break;
          bVar1 = ReadByte(track);
          uVar8 = local_30;
          if (bVar10 && bVar9) {
            uVar8 = 2;
          }
          iVar5 = ReadArg(track,player,uVar8);
          key = uVar6 + (int)track->cTranspose;
          if (local_2c != 0) {
            if (key < 0) {
              key = 0;
            }
            else if (0x7f < key) {
              key = 0x7f;
            }
            if ((track->bFlags & 7) >> 2 == 0) {
              SndSeqTrackNoteOn(track,player,key,(uint)bVar1,iVar5);
            }
            track->bPorta_key = (uchar)key;
            if (((track->bFlags & 3) >> 1 != 0) && (track->nWait = iVar5, iVar5 == 0)) {
              track->bFlags = track->bFlags | 0x10;
            }
          }
        }
        uVar8 = uVar6 & 0xf0;
        if (uVar8 < 0xc1) break;
        if (uVar8 < 0xe1) {
          if (uVar8 < 0xe0) {
            if (uVar8 == 0xd0) goto LAB_0380078a;
          }
          else {
            uVar8 = local_30;
            if (bVar10 && bVar9) {
              uVar8 = 1;
            }
            iVar5 = ReadArg(track,player,uVar8);
            uVar3 = (ushort)iVar5;
            if (local_2c != 0) {
              if (uVar6 == 0xe0) {
                (track->mod).wDelay = uVar3;
              }
              else if (uVar6 == 0xe1) {
                player->wTempo = uVar3;
              }
              else if (uVar6 == 0xe3) {
                track->nSweep_pitch = uVar3;
              }
            }
          }
        }
        else if ((uVar8 == 0xf0) && (local_2c != 0)) {
          switch(uVar6) {
          case 0xfc:
            uVar6 = (uint)track->bCall_stack_depth;
            if (uVar6 != 0) {
              cVar2 = *(char *)((int)track->pCall_stack + uVar6 + 0xb);
              if ((cVar2 == '\0') || (cVar2 = cVar2 + -1, cVar2 != '\0')) {
                *(char *)((int)track->pCall_stack + uVar6 + 0xb) = cVar2;
                track->pCur = track->pCall_stack[track->bCall_stack_depth - 1];
              }
              else {
                track->bCall_stack_depth = track->bCall_stack_depth + 0xff;
              }
            }
            break;
          case 0xfd:
            if (track->bCall_stack_depth != '\0') {
              track->bCall_stack_depth = track->bCall_stack_depth + 0xff;
              track->pCur = track->pCall_stack[track->bCall_stack_depth];
            }
            break;
          case 0xff:
            return -1;
          }
        }
      }
      if (0xbf < uVar8) break;
      if (uVar8 < 0x91) {
        if (uVar8 < 0x90) {
          if (uVar8 == 0x80) {
            uVar8 = local_30;
            if (bVar10 && bVar9) {
              uVar8 = 2;
            }
            iVar5 = ReadArg(track,player,uVar8);
            if (local_2c != 0) {
              if (uVar6 == 0x80) {
                track->nWait = iVar5;
              }
              else if ((uVar6 == 0x81) && (iVar5 < DAT_03800a28)) {
                track->wPrgNo = (ushort)iVar5;
              }
            }
          }
        }
        else if (uVar6 == 0x93) {
          bVar1 = ReadByte(track);
          uVar6 = Read24(track);
          if (((local_2c != 0) &&
              (track_00 = SndSeqGetTrack(player,(uint)bVar1), track_00 != (SNDTrack *)0x0)) &&
             (track_00 != track)) {
            SndSeqTrackStopChannel(track_00,player);
            StartTrack(track_00,track->pBase,uVar6);
          }
        }
        else if (uVar6 == 0x94) {
          uVar6 = Read24(track);
          if (local_2c != 0) {
            track->pCur = track->pBase + uVar6;
          }
        }
        else if (((uVar6 == 0x95) && (uVar6 = Read24(track), local_2c != 0)) &&
                (track->bCall_stack_depth < 3)) {
          track->pCall_stack[track->bCall_stack_depth] = track->pCur;
          track->bCall_stack_depth = track->bCall_stack_depth + '\x01';
          track->pCur = track->pBase + uVar6;
        }
      }
      else if (uVar8 == 0xb0) {
        bVar1 = ReadByte(track);
        uVar8 = local_30;
        if (bVar10 && bVar9) {
          uVar8 = 1;
        }
        iVar5 = ReadArg(track,player,uVar8);
        sVar4 = (short)iVar5;
        uVar8 = (uint)sVar4;
        psVar7 = SndSeqGetVariablePtr(player,(uint)bVar1);
        if ((local_2c != 0) && (psVar7 != (short *)0x0)) {
          switch(uVar6) {
          case 0xb0:
            *psVar7 = sVar4;
            break;
          case 0xb1:
            *psVar7 = *psVar7 + sVar4;
            break;
          case 0xb2:
            *psVar7 = *psVar7 - sVar4;
            break;
          case 0xb3:
            *psVar7 = sVar4 * *psVar7;
            break;
          case 0xb4:
            if (uVar8 != 0) {
              lVar11 = _s32_div((int)*psVar7,uVar8);
              *psVar7 = (short)lVar11;
            }
            break;
          case 0xb5:
            if ((int)uVar8 < 0) {
              *psVar7 = (short)((int)*psVar7 >> (-uVar8 & 0xff));
            }
            else {
              *psVar7 = (short)((int)*psVar7 << (uVar8 & 0xff));
            }
            break;
          case 0xb6:
            uVar3 = SND_CalcRandom();
            *psVar7 = (short)((uVar8 + 1) * (uint)uVar3 >> 0x10);
            break;
          case 0xb8:
            track->bFlags = track->bFlags & 0xbf | ((int)*psVar7 == uVar8) << 6;
            break;
          case 0xb9:
            track->bFlags = track->bFlags & 0xbf | ((int)uVar8 <= (int)*psVar7) << 6;
            break;
          case 0xba:
            track->bFlags = track->bFlags & 0xbf | ((int)uVar8 < (int)*psVar7) << 6;
            break;
          case 0xbb:
            track->bFlags = track->bFlags & 0xbf | ((int)*psVar7 <= (int)uVar8) << 6;
            break;
          case 0xbc:
            track->bFlags = track->bFlags & 0xbf | ((int)*psVar7 < (int)uVar8) << 6;
            break;
          case 0xbd:
            track->bFlags = track->bFlags & 0xbf | ((int)*psVar7 != uVar8) << 6;
          }
        }
      }
    }
LAB_0380078a:
    uVar8 = local_30;
    if (bVar10 && bVar9) {
      uVar8 = 0;
    }
    iVar5 = ReadArg(track,player,uVar8);
    bVar1 = (byte)iVar5;
    if (local_2c != 0) {
      switch(uVar6) {
      case 0xc0:
        track->cPan = bVar1 - 0x40;
        break;
      case 0xc1:
        track->bVolume = bVar1;
        break;
      case 0xc2:
        player->bVolume = bVar1;
        break;
      case 0xc3:
        track->cTranspose = bVar1;
        break;
      case 0xc4:
        track->cPitch_bend = bVar1;
        break;
      case 0xc5:
        track->bBend_range = bVar1;
        break;
      case 0xc6:
        track->bPrio = bVar1;
        break;
      case 199:
        track->bFlags = track->bFlags & 0xfd | (bVar1 & 1) << 1;
        break;
      case 200:
        track->bFlags = track->bFlags & 0xf7 | (bVar1 & 1) << 3;
        SndSeqTrackReleaseChannels(track,player,0xffffffff);
        break;
      case 0xc9:
        track->bPorta_key = bVar1 + track->cTranspose;
        track->bFlags = track->bFlags | 0x20;
        SndSeqTrackReleaseChannels(track,player,0xffffffff);
        break;
      case 0xca:
        (track->mod).bDepth = bVar1;
        break;
      case 0xcb:
        (track->mod).bSpeed = bVar1;
        break;
      case 0xcc:
        (track->mod).bTarget = bVar1;
        break;
      case 0xcd:
        (track->mod).bRange = bVar1;
        break;
      case 0xce:
        track->bFlags = track->bFlags & 0xdf | (bVar1 & 1) << 5;
        SndSeqTrackReleaseChannels(track,player,0xffffffff);
        break;
      case 0xcf:
        track->bPorta_time = bVar1;
        break;
      case 0xd0:
        track->bAttack = bVar1;
        break;
      case 0xd1:
        track->bDecay = bVar1;
        break;
      case 0xd2:
        track->bSustain = bVar1;
        break;
      case 0xd3:
        track->bRelease = bVar1;
        break;
      case 0xd4:
        if (track->bCall_stack_depth < 3) {
          track->pCall_stack[track->bCall_stack_depth] = track->pCur;
          track->pLoop_count[track->bCall_stack_depth] = bVar1;
          track->bCall_stack_depth = track->bCall_stack_depth + '\x01';
        }
        break;
      case 0xd5:
        track->bVolume2 = bVar1;
      }
    }
  } while( true );
}

/* ---------------------------------------------------------- */

void SndSeqTrackNoteOn(SNDTrack *track,SNDPlayer *player,int key,uint velocity,int length)

{
  uint uVar1;
  int iVar2;
  SNDExChannel *ch_p;
  longlong lVar3;
  undefined1 local_20 [12];

  ch_p = (SNDExChannel *)0x0;
  iVar2 = (int)((uint)player->wTempo_ratio * (uint)player->wTempo) >> 8;
  lVar3 = _s32_div(length * 0xf0 + iVar2 + -1,iVar2);
  if (((track->bFlags & 0xf) >> 3 != 0) &&
     (ch_p = track->pChannel_list, ch_p != (SNDExChannel *)0x0)) {
    ch_p->bKey = (uchar)key;
    ch_p->bVelocity = (uchar)velocity;
  }
  if (ch_p == (SNDExChannel *)0x0) {
    iVar2 = SND_ReadInstData(player->pBank,(uint)track->wPrgNo,key,local_20);
    if (iVar2 == 0) {
      return;
    }
    switch(local_20[0]) {
    case 0:
      return;
    case 1:
    case 4:
      uVar1 = DAT_03800d00;
      break;
    case 2:
      uVar1 = DAT_03800d04;
      break;
    case 3:
      uVar1 = DAT_03800d08;
      break;
    default:
      return;
    }
    ch_p = (SNDExChannel *)
           SND_AllocExChannel(uVar1 & track->wChannel_mask,(uint)player->bPrio + (uint)track->bPrio,
                              track->bFlags >> 7,DAT_03800d0c,track);
    if (ch_p == (SNDExChannel *)0x0) {
      return;
    }
    iVar2 = (int)lVar3;
    if ((track->bFlags & 0xf) >> 3 != 0) {
      iVar2 = 0;
    }
    iVar2 = SND_NoteOn(ch_p,key,velocity,iVar2,player->pBank,local_20);
    if (iVar2 == 0) {
      ch_p->bPrio = '\0';
      SND_FreeExChannel(ch_p);
      return;
    }
    ch_p->pNextLink = &track->pChannel_list->bMyNo;
    track->pChannel_list = ch_p;
  }
  if (track->bAttack != 0xff) {
    SND_SetExChannelAttack(ch_p,(uint)track->bAttack);
  }
  if (track->bDecay != 0xff) {
    SND_SetExChannelDecay(ch_p,(uint)track->bDecay);
  }
  if (track->bSustain != 0xff) {
    SND_SetExChannelSustain(ch_p,(uint)track->bSustain);
  }
  if (track->bRelease != 0xff) {
    SND_SetExChannelRelease(ch_p,(uint)track->bRelease);
  }
  ch_p->nSweep_pitch = track->nSweep_pitch;
  if ((track->bFlags & 0x3f) >> 5 != 0) {
    ch_p->nSweep_pitch =
         ch_p->nSweep_pitch + (short)(((uint)track->bPorta_key - key) * 0x400000 >> 0x10);
  }
  uVar1 = (uint)track->bPorta_time;
  if (uVar1 == 0) {
    ch_p->nSweep_length = (int)lVar3;
  }
  else {
    iVar2 = (int)ch_p->nSweep_pitch;
    if (iVar2 < 0) {
      iVar2 = -iVar2;
    }
    ch_p->nSweep_length = (int)(iVar2 * uVar1 * uVar1) >> 0xb;
  }
  ch_p->nSweep_counter = 0;
  return;
}

/* ---------------------------------------------------------- */

void SndSeqPlayerUpdateTracks(SNDPlayer *player)

{
  SNDTrack *track;
  int trackIndex;

  trackIndex = 0;
  do {
    track = SndSeqGetTrack(player,trackIndex);
    if (track != (SNDTrack *)0x0) {
      SndSeqTrackUpdateChannelParam(track,player);
    }
    trackIndex = trackIndex + 1;
  } while (trackIndex < 0x10);
  return;
}

/* ---------------------------------------------------------- */

void SndSeqTrackUpdateChannelParam(SNDTrack *track,SNDPlayer *player)

{
  byte bVar1;
  char cVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  uchar uVar9;
  SNDExChannel *pSVar10;
  int iVar11;
  int iVar12;

  pSVar10 = track->pChannel_list;
  sVar3 = player->nExtFader;
  sVar4 = track->nExtFader;
  sVar5 = *(short *)(DAT_03800db4 + (uint)player->bVolume * 2);
  sVar6 = *(short *)(DAT_03800db4 + (uint)track->bVolume * 2);
  sVar7 = *(short *)(DAT_03800db4 + (uint)track->bVolume2 * 2);
  iVar11 = (int)track->cPan + (int)track->cExt_pan;
  cVar2 = track->cPitch_bend;
  bVar1 = track->bBend_range;
  sVar8 = track->nExt_pitch;
  iVar12 = -0x80;
  if ((-0x81 < iVar11) && (iVar12 = iVar11, 0x7f < iVar11)) {
    iVar12 = 0x7f;
  }
  for (; pSVar10 != (SNDExChannel *)0x0; pSVar10 = (SNDExChannel *)pSVar10->pNextLink) {
    pSVar10->nUser_decay = sVar3 + sVar4 + sVar5 + sVar6 + sVar7;
    pSVar10->nUser_pitch = (short)((int)((uint)bVar1 * 0x40 * (int)cVar2) >> 7) + sVar8;
    pSVar10->cUser_pan = (char)iVar12;
    uVar9 = (track->mod).bSpeed;
    (pSVar10->lfo).param.bTarget = (track->mod).bTarget;
    (pSVar10->lfo).param.bSpeed = uVar9;
    uVar9 = (track->mod).bRange;
    (pSVar10->lfo).param.bDepth = (track->mod).bDepth;
    (pSVar10->lfo).param.bRange = uVar9;
    (pSVar10->lfo).param.wDelay = (track->mod).wDelay;
  }
  return;
}

/* ---------------------------------------------------------- */

void SndSeqTrackUnlinkChannel(SNDExChannel *ch_p,int status,SNDTrack *track)

{
  SNDExChannel *pSVar1;
  SNDExChannel *pSVar2;

  if (status == 1) {
    ch_p->bPrio = '\x01';
    SND_FreeExChannel();
  }
  else if (status == 2) {
    ch_p->bPrio = '\0';
    SND_FreeExChannel();
  }
  pSVar1 = track->pChannel_list;
  if (track->pChannel_list == ch_p) {
    track->pChannel_list = (SNDExChannel *)ch_p->pNextLink;
  }
  else {
    do {
      pSVar2 = pSVar1;
      pSVar1 = (SNDExChannel *)pSVar2->pNextLink;
      if (pSVar1 == (SNDExChannel *)0x0) {
        return;
      }
    } while (pSVar1 != ch_p);
    pSVar2->pNextLink = ch_p->pNextLink;
  }
  return;
}

/* ---------------------------------------------------------- */

void SndSeqPlayerFreeTracks(SNDPlayer *player)

{
  int trackIndex;

  trackIndex = 0;
  do {
    SndSeqPlayerFreeTrack(player,trackIndex);
    trackIndex = trackIndex + 1;
  } while (trackIndex < 0x10);
  player->bFlags = '\0';
  return;
}

/* ---------------------------------------------------------- */

void SndSeqPlayerFreeTrack(SNDPlayer *player,int trackIndex)

{
  SNDTrack *track;
  int iVar1;

  track = SndSeqGetTrack(player,trackIndex);
  if (track != (SNDTrack *)0x0) {
    SndSeqTrackStopChannel(track,player);
    iVar1 = (uint)player->pTracks[trackIndex] * 0x40;
    *(byte *)(DAT_03800e60 + iVar1) = *(byte *)(DAT_03800e60 + iVar1) & 0xfe;
    player->pTracks[trackIndex] = 0xff;
  }
  return;
}

/* ---------------------------------------------------------- */

void SndSeqTrackStopChannel(SNDTrack *track,SNDPlayer *player)

{
                    /* WARNING: Could not recover jumptable at 0x03800e6a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_03800e6c)(track,player,0xffffffff);
  return;
}

/* ---------------------------------------------------------- */

SNDTrack * SndSeqGetTrack(SNDPlayer *player,int trackIndex)

{
  if (0xf < trackIndex) {
    return (SNDTrack *)0x0;
  }
  if (player->pTracks[trackIndex] == 0xff) {
    return (SNDTrack *)0x0;
  }
  return (SNDTrack *)(DAT_03800e8c + (uint)player->pTracks[trackIndex] * 0x40);
}

/* ---------------------------------------------------------- */

void SndSeqPlayerTick(SNDPlayer *player)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;

  iVar4 = 0;
  while (0xef < player->wTempo_counter) {
    player->wTempo_counter = player->wTempo_counter - 0xf0;
    iVar4 = iVar4 + 1;
  }
  if (*DAT_03800ef4 != 0) {
    iVar3 = *DAT_03800ef4 + 0x40;
    iVar2 = (uint)player->bPad2_ * 0x24;
    *(int *)(iVar3 + iVar2) = *(int *)(iVar3 + iVar2) + iVar4;
  }
  do {
    if (iVar4 < 1) {
LAB_03800edc:
      player->wTempo_counter =
           player->wTempo_counter + (short)((uint)player->wTempo_ratio * (uint)player->wTempo >> 8);
      return;
    }
    uVar1 = SndSeqPlayerSeqMain(player);
    if (uVar1 != 0) {
      SndSeqPlayerFreeTracks(player);
      goto LAB_03800edc;
    }
    iVar4 = iVar4 + -1;
  } while( true );
}

/* ---------------------------------------------------------- */

void SndSeqTrackReleaseChannels(SNDTrack *track,SNDPlayer *player,uint release)

{
  int iVar1;
  SNDExChannel *ch_p;

  ch_p = track->pChannel_list;
  SndSeqTrackUpdateChannelParam(track,player);
  for (; ch_p != (SNDExChannel *)0x0; ch_p = (SNDExChannel *)ch_p->pNextLink) {
    iVar1 = SND_IsExChannelActive(ch_p);
    if (iVar1 != 0) {
      if (-1 < (int)release) {
        SND_SetExChannelRelease(ch_p,release & 0xff);
      }
      ch_p->bPrio = '\x01';
      SND_ReleaseExChannel(ch_p);
    }
    SND_FreeExChannel(ch_p);
  }
  track->pChannel_list = (SNDExChannel *)0x0;
  return;
}

/* ---------------------------------------------------------- */

void InitPlayer(SNDPlayer *player,void *bank)

{
  int *piVar1;
  int iVar2;

  iVar2 = 0;
  player->bMyNo = '\0';
  player->pBank = bank;
  player->wTempo = 0x78;
  player->wTempo_ratio = (ushort)DAT_03800fa4;
  player->wTempo_counter = 0;
  player->bVolume = '\x7f';
  player->nExtFader = 0;
  player->bPrio = '@';
  do {
    player->pTracks[iVar2] = 0xff;
    piVar1 = DAT_03800fa8;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x10);
  if (*DAT_03800fa8 != 0) {
    iVar2 = 0;
    *(undefined4 *)(*DAT_03800fa8 + (uint)player->bPad2_ * 0x24 + 0x40) = 0;
    do {
      *(undefined2 *)(iVar2 * 2 + *piVar1 + (uint)player->bPad2_ * 0x24 + 0x20) = 0xffff;
      iVar2 = iVar2 + 1;
    } while (iVar2 < 0x10);
  }
  return;
}

/* ---------------------------------------------------------- */

void StartTrack(SNDTrack *track,void *seqBase,uint seqOffset)

{
  track->pBase = seqBase;
  track->pCur = track->pBase + seqOffset;
  return;
}

/* ---------------------------------------------------------- */

void InitTrack(SNDTrack *track)

{
  track->pBase = (undefined *)0x0;
  track->pCur = (undefined *)0x0;
  track->bFlags = track->bFlags | 2;
  track->bFlags = track->bFlags & 0xfb;
  track->bFlags = track->bFlags & 0xf7;
  track->bFlags = track->bFlags & 0xef;
  track->bFlags = track->bFlags & 0xdf;
  track->bFlags = track->bFlags | 0x40;
  track->bFlags = track->bFlags & 0x7f;
  track->bCall_stack_depth = '\0';
  track->wPrgNo = 0;
  track->bPrio = '@';
  track->bVolume = '\x7f';
  track->bVolume2 = '\x7f';
  track->nExtFader = 0;
  track->cPan = '\0';
  track->cExt_pan = '\0';
  track->cPitch_bend = '\0';
  track->nExt_pitch = 0;
  track->bAttack = 0xff;
  track->bDecay = 0xff;
  track->bSustain = 0xff;
  track->bRelease = 0xff;
  track->bBend_range = '\x02';
  track->bPorta_key = '<';
  track->bPorta_time = '\0';
  track->nSweep_pitch = 0;
  track->cTranspose = '\0';
  track->wChannel_mask = (ushort)DAT_03801048;
  SND_InitLfoParam(&track->mod);
  track->nWait = 0;
  track->pChannel_list = (SNDExChannel *)0x0;
  return;
}

/* ---------------------------------------------------------- */

int ReadArg(SNDTrack *track,SNDPlayer *player,uint argType)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  short *psVar5;
  uint unaff_r5;

  switch(argType) {
  case 0:
    bVar1 = ReadByte(track);
    unaff_r5 = (uint)bVar1;
    break;
  case 1:
    uVar2 = Read16(track);
    unaff_r5 = (uint)uVar2;
    break;
  case 2:
    unaff_r5 = ReadVar(track);
    break;
  case 3:
    uVar2 = Read16(track);
    uVar3 = Read16(track);
    uVar4 = SND_CalcRandom();
    unaff_r5 = ((int)((((int)(short)uVar3 - (int)(short)uVar2) + 1) * (uint)uVar4) >> 0x10) +
               (int)(short)uVar2;
    break;
  case 4:
    bVar1 = ReadByte(track);
    psVar5 = SndSeqGetVariablePtr(player,(uint)bVar1);
    if (psVar5 != (short *)0x0) {
      unaff_r5 = (uint)*psVar5;
    }
  }
  return unaff_r5;
}

/* ---------------------------------------------------------- */

uint ReadVar(SNDTrack *track)

{
  byte bVar1;
  uint uVar2;

  uVar2 = 0;
  do {
    bVar1 = GetByteCache((uint)track->pCur);
    track->pCur = track->pCur + 1;
    uVar2 = uVar2 << 7 | bVar1 & 0x7f;
  } while ((bVar1 & 0x80) != 0);
  return uVar2;
}

/* ---------------------------------------------------------- */

uint Read24(SNDTrack *track)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;

  bVar1 = GetByteCache((uint)track->pCur);
  track->pCur = track->pCur + 1;
  bVar2 = GetByteCache((uint)track->pCur);
  track->pCur = track->pCur + 1;
  bVar3 = GetByteCache((uint)track->pCur);
  track->pCur = track->pCur + 1;
  return (uint)CONCAT12(bVar3,CONCAT11(bVar2,bVar1));
}

/* ---------------------------------------------------------- */

ushort Read16(SNDTrack *track)

{
  byte bVar1;
  byte bVar2;

  bVar1 = GetByteCache((uint)track->pCur);
  track->pCur = track->pCur + 1;
  bVar2 = GetByteCache((uint)track->pCur);
  track->pCur = track->pCur + 1;
  return CONCAT11(bVar2,bVar1);
}

/* ---------------------------------------------------------- */

byte ReadByte(SNDTrack *track)

{
  byte bVar1;

  bVar1 = GetByteCache((uint)track->pCur);
  track->pCur = track->pCur + 1;
  return bVar1;
}

/* ---------------------------------------------------------- */

byte GetByteCache(uint pos)

{
  if ((pos < *DAT_038011b8) || (DAT_038011b8[1] <= pos)) {
    InitCache(pos);
  }
  return *(byte *)(DAT_038011bc + (pos - *DAT_038011b8));
}

/* ---------------------------------------------------------- */

void InitCache(uint addr)

{
  uint *puVar1;
  uint *puVar2;

  puVar1 = DAT_038011e0;
  puVar2 = (uint *)(addr & 0xfffffffc);
  *DAT_038011e0 = (uint)puVar2;
  puVar1[1] = (uint)(puVar2 + 4);
  puVar1[2] = *puVar2;
  puVar1[3] = puVar2[1];
  puVar1[4] = puVar2[2];
  puVar1[5] = puVar2[3];
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SNDi_SetTrackParam(int playerNo,uint trackBitMask,uint offset,uint data,int size)

{
  SNDTrack *pSVar1;
  int trackIndex;
  SNDPlayer *player;

  player = (SNDPlayer *)(DAT_0380123c + playerNo * 0x24);
  trackIndex = 0;
  for (; (trackIndex < 0x10 && (trackBitMask != 0)); trackBitMask = trackBitMask >> 1) {
    if (((trackBitMask & 1) != 0) &&
       (pSVar1 = SndSeqGetTrack(player,trackIndex), pSVar1 != (SNDTrack *)0x0)) {
      if (size == 1) {
        *(char *)((int)pSVar1->pCall_stack + (offset - 0x2c)) = (char)data;
      }
      else if (size == 2) {
        *(short *)((int)pSVar1->pCall_stack + (offset - 0x2c)) = (short)data;
      }
      else if (size == 4) {
        *(uint *)((int)pSVar1->pCall_stack + (offset - 0x2c)) = data;
      }
    }
    trackIndex = trackIndex + 1;
  }
  return;
}

/* ---------------------------------------------------------- */

void SNDi_SetPlayerParam(int playerNo,uint offset,uint data,int size)

{
  int iVar1;

  iVar1 = DAT_0380126c + playerNo * 0x24;
  if (size == 1) {
    *(char *)(iVar1 + offset) = (char)data;
  }
  else if (size == 2) {
    *(short *)(iVar1 + offset) = (short)data;
  }
  else if (size == 4) {
    *(uint *)(iVar1 + offset) = data;
  }
  return;
}

/* ---------------------------------------------------------- */

void SND_InvalidateBank(void *start,void *end)

{
  int iVar1;
  SNDPlayer *player;
  undefined *puVar2;
  int iVar3;

  iVar1 = DAT_038012a8;
  iVar3 = 0;
  do {
    player = (SNDPlayer *)(iVar1 + iVar3 * 0x24);
    if (((*(char *)(iVar1 + iVar3 * 0x24) != '\0') && (puVar2 = player->pBank, start <= puVar2)) &&
       (puVar2 <= end)) {
      SndSeqPlayerFreeTracks(player);
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x10);
  return;
}

/* ---------------------------------------------------------- */

void SND_InvalidateSeq(void *start,void *end)

{
  SNDTrack *pSVar1;
  int trackIndex;
  SNDPlayer *player;
  int iVar2;

  iVar2 = 0;
  do {
    player = (SNDPlayer *)(DAT_03801300 + iVar2 * 0x24);
    if (*(char *)(DAT_03801300 + iVar2 * 0x24) != '\0') {
      for (trackIndex = 0; trackIndex < 0x10; trackIndex = trackIndex + 1) {
        pSVar1 = SndSeqGetTrack(player,trackIndex);
        if (((pSVar1 != (SNDTrack *)0x0) && (start <= pSVar1->pCur)) && (pSVar1->pCur <= end)) {
          SndSeqPlayerFreeTracks(player);
          break;
        }
      }
    }
    iVar2 = iVar2 + 1;
    if (0xf < iVar2) {
      return;
    }
  } while( true );
}

/* ---------------------------------------------------------- */

void SND_SetTrackAllocatableChannel(int playerNo,uint trackBitMask,uint chBitMask)

{
  SNDTrack *pSVar1;
  uint uVar2;
  int trackIndex;
  SNDPlayer *player;

  player = (SNDPlayer *)(DAT_03801350 + playerNo * 0x24);
  trackIndex = 0;
  uVar2 = chBitMask & 0xffff;
  for (; (trackIndex < 0x10 && (trackBitMask != 0)); trackBitMask = trackBitMask >> 1) {
    if (((trackBitMask & 1) != 0) &&
       (pSVar1 = SndSeqGetTrack(player,trackIndex), pSVar1 != (SNDTrack *)0x0)) {
      pSVar1->wChannel_mask = (ushort)uVar2;
      pSVar1->bFlags = pSVar1->bFlags | 0x80;
    }
    trackIndex = trackIndex + 1;
  }
  return;
}

/* ---------------------------------------------------------- */

void SND_SetTrackMute(int playerNo,uint trackBitMask,uint mute)

{
  SNDPlayer *player;
  SNDTrack *track;
  int trackIndex;

  player = (SNDPlayer *)(DAT_038013b8 + playerNo * 0x24);
  trackIndex = 0;
  for (; (trackIndex < 0x10 && (trackBitMask != 0)); trackBitMask = trackBitMask >> 1) {
    if (((trackBitMask & 1) != 0) &&
       (track = SndSeqGetTrack(player,trackIndex), track != (SNDTrack *)0x0)) {
      if (mute != 0) {
        SndSeqTrackReleaseChannels(track,player,0x7f);
      }
      track->bFlags = track->bFlags & 0xfb | (byte)((mute & 1) << 2);
    }
    trackIndex = trackIndex + 1;
  }
  return;
}

/* ---------------------------------------------------------- */

void SND_PauseSeq(int param_1,int param_2)

{
  SNDTrack *track;
  int trackIndex;
  SNDPlayer *player;

  player = (SNDPlayer *)(DAT_038013f0 + param_1 * 0x24);
  player->bMyNo = (uchar)param_2;
  if (param_2 != 0) {
    trackIndex = 0;
    do {
      track = SndSeqGetTrack(player,trackIndex);
      if (track != (SNDTrack *)0x0) {
        SndSeqTrackReleaseChannels(track,player,0x7f);
      }
      trackIndex = trackIndex + 1;
    } while (trackIndex < 0x10);
  }
  return;
}

/* ---------------------------------------------------------- */

void SND_StopSeq(uint param_1)

{
  uint *puVar1;

  if (*(char *)(DAT_03801428 + param_1 * 0x24) != '\0') {
    SndSeqPlayerFreeTracks((SNDPlayer *)(DAT_03801428 + param_1 * 0x24));
    if (*DAT_0380142c != 0) {
      puVar1 = (uint *)(*DAT_0380142c + 4);
      *puVar1 = *puVar1 & ~(1 << (param_1 & 0xff));
    }
  }
  return;
}

/* ---------------------------------------------------------- */

void SND_StartSeq(int playerNo,void *seqBase,uint seqOffset,void *bank_p)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  SNDTrack *track;
  uint uVar6;
  SNDPlayer *player;

  player = (SNDPlayer *)(DAT_038014f4 + playerNo * 0x24);
  if (*(char *)(DAT_038014f4 + playerNo * 0x24) != '\0') {
    SndSeqPlayerFreeTracks(player);
  }
  InitPlayer(player,bank_p);
  iVar3 = SndSeqAllocChannel();
  if (-1 < iVar3) {
    track = (SNDTrack *)(DAT_038014f8 + iVar3 * 0x40);
    InitTrack(track);
    StartTrack(track,seqBase,seqOffset);
    player->pTracks[0] = (uchar)iVar3;
    InitCache((uint)track->pCur);
    bVar1 = ReadByte(track);
    if (bVar1 == 0xfe) {
      uVar2 = Read16(track);
      uVar6 = (uint)uVar2;
      iVar3 = 1;
      while (uVar6 = uVar6 >> 1, uVar6 != 0) {
        if ((uVar6 & 1) != 0) {
          iVar4 = SndSeqAllocChannel();
          if (iVar4 < 0) break;
          InitTrack((SNDTrack *)(DAT_038014f8 + iVar4 * 0x40));
          player->pTracks[iVar3] = (uchar)iVar4;
        }
        iVar3 = iVar3 + 1;
      }
    }
    else {
      track->pCur = track->pCur + -1;
    }
    player->bFlags = '\x01';
    if (*DAT_038014fc != 0) {
      puVar5 = (uint *)(*DAT_038014fc + 4);
      *puVar5 = *puVar5 | 1 << (playerNo & 0xffU);
    }
  }
  return;
}

void SND_SeqMain(int doPeriodicProc)

{
  uint uVar1;
  SNDPlayer *player;
  uint uVar2;

  uVar2 = 0;
  uVar1 = 0;
  do {
    player = (SNDPlayer *)(DAT_03801554 + uVar1 * 0x24);
    if (*(char *)(DAT_03801554 + uVar1 * 0x24) != '\0') {
      if ((doPeriodicProc != 0) && (player->bMyNo == '\0')) {
        SndSeqPlayerTick(player);
      }
      SndSeqPlayerUpdateTracks(player);
      if (player->bFlags != '\0') {
        uVar2 = uVar2 | 1 << (uVar1 & 0xff);
      }
    }
    uVar1 = uVar1 + 1;
  } while ((int)uVar1 < 0x10);
  if (*DAT_03801558 != 0) {
    *(uint *)(*DAT_03801558 + 4) = uVar2;
  }
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SND_SeqInit(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;

  iVar1 = DAT_03801594;
  iVar4 = 0;
  iVar3 = 0;
  do {
    *(undefined1 *)(iVar1 + iVar4 * 0x24) = 0;
    *(char *)(iVar1 + iVar4 * 0x24 + 2) = (char)iVar4;
    iVar2 = DAT_03801598;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x10);
  do {
    *(byte *)(iVar2 + iVar3 * 0x40) = *(byte *)(iVar2 + iVar3 * 0x40) & 0xfe;
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x20);
  return;
}

/* ---------------------------------------------------------- */

void * GetWaveData(void *waveArc,int index,uint waveNo)

{
  int iVar1;

  iVar1 = *(int *)((int)waveArc + index * 8 + 0x18);
  if (iVar1 == 0) {
    return (void *)0x0;
  }
  if (*(uint *)(iVar1 + 0x38) <= waveNo) {
    return (void *)0x0;
  }
  return (void *)(iVar1 + *(int *)(iVar1 + waveNo * 4 + 0x3c));
}

/* ---------------------------------------------------------- */

bool SND_NoteOn(SNDExChannel *param_1,uchar param_2,uchar param_3,int param_4,void *param_5,
               char *param_6)

{
  SNDWaveParam *wave;
  uint uVar1;

  switch(*param_6) {
  default:
    uVar1 = 0;
    break;
  case '\x01':
  case '\x04':
    if (*param_6 == '\x01') {
      wave = GetWaveData(param_5,(uint)*(ushort *)(param_6 + 4),(uint)*(ushort *)(param_6 + 2));
    }
    else {
      wave = *(SNDWaveParam **)(param_6 + 2);
    }
    if (wave == (SNDWaveParam *)0x0) {
      uVar1 = 0;
    }
    else {
      uVar1 = SND_StartExChannelPcm(param_1,wave,wave + 1,param_4);
    }
    break;
  case '\x02':
    uVar1 = SND_StartExChannelPsg(param_1,(uint)*(ushort *)(param_6 + 2),param_4);
    break;
  case '\x03':
    uVar1 = SND_StartExChannelNoise(param_1,param_4);
  }
  if (uVar1 != 0) {
    param_1->bKey = param_2;
    param_1->bOriginal_key = param_6[6];
    param_1->bVelocity = param_3;
    SND_SetExChannelAttack(param_1,(uint)(byte)param_6[7]);
    SND_SetExChannelDecay(param_1,(uint)(byte)param_6[8]);
    SND_SetExChannelSustain(param_1,(uint)(byte)param_6[9]);
    SND_SetExChannelRelease(param_1,(uint)(byte)param_6[10]);
    param_1->cInit_pan = param_6[0xb] + -0x40;
  }
  return uVar1 != 0;
}

/* ---------------------------------------------------------- */

int SND_ReadInstData(void *bank,int prgNo,int key,void *inst)

{
  byte bVar1;
  undefined2 uVar2;
  undefined2 *puVar3;
  int iVar4;
  uint uVar5;

  if (prgNo < 0) {
    return 0;
  }
  if (*(uint *)((int)bank + 0x38) <= (uint)prgNo) {
    return 0;
  }
  uVar5 = *(uint *)((int)bank + prgNo * 4 + 0x3c);
  *(char *)inst = (char)uVar5;
  bVar1 = *(byte *)inst;
  if (bVar1 < 0x11) {
    if (bVar1 < 0x10) {
      switch(bVar1) {
      default:
        goto LAB_03801746;
      case 1:
      case 2:
      case 3:
      case 4:
        puVar3 = (undefined2 *)((int)bank + (uVar5 >> 8));
        iVar4 = 5;
        do {
          inst = (void *)((int)inst + 2);
          uVar2 = *puVar3;
          puVar3 = puVar3 + 1;
          *(undefined2 *)inst = uVar2;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
    }
    else {
      uVar5 = uVar5 >> 8;
      if (key < (int)(uint)*(byte *)((int)bank + uVar5)) {
        return 0;
      }
      if ((int)(uint)*(byte *)((int)bank + uVar5 + 1) < key) {
        return 0;
      }
      puVar3 = (undefined2 *)((int)bank + (key - (uint)*(byte *)((int)bank + uVar5)) * 0xc + uVar5);
      iVar4 = 6;
      do {
        puVar3 = puVar3 + 1;
        *(undefined2 *)inst = *puVar3;
        inst = (void *)((int)inst + 2);
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
  }
  else {
    if (bVar1 != 0x11) {
LAB_03801746:
      return 0;
    }
    iVar4 = 0;
    while ((int)(uint)*(byte *)((int)bank + iVar4 + (uVar5 >> 8)) < key) {
      iVar4 = iVar4 + 1;
      if (7 < iVar4) {
        return 0;
      }
    }
    puVar3 = (undefined2 *)((int)bank + iVar4 * 0xc + (uVar5 >> 8) + 8);
    iVar4 = 6;
    do {
      uVar2 = *puVar3;
      puVar3 = puVar3 + 1;
      *(undefined2 *)inst = uVar2;
      inst = (void *)((int)inst + 2);
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  return 1;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SND_UpdateSharedWork(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  ushort uVar4;
  uint uVar5;
  uint chNo;

  uVar5 = 0;
  if (*DAT_038017b4 != 0) {
    chNo = 0;
    do {
      iVar2 = SndChannelIsBusy(chNo);
      if (iVar2 != 0) {
        uVar5 = uVar5 | 1 << (chNo & 0xff) & 0xffffU;
      }
      chNo = chNo + 1;
    } while ((int)chNo < 0x10);
    iVar2 = SndExChannelIsActive((SNDExChannel *)0x0);
    uVar4 = (ushort)(iVar2 != 0);
    iVar3 = SndExChannelIsActive((SNDExChannel *)0x1);
    piVar1 = DAT_038017b4;
    if (iVar3 != 0) {
      uVar4 = iVar2 != 0 | 2;
    }
    *(short *)(*DAT_038017b4 + 8) = (short)uVar5;
    *(ushort *)(*piVar1 + 10) = uVar4;
  }
  return;
}

/* ---------------------------------------------------------- */

void SND_SetPlayerGlobalVariable(int varNo,short var)

{
  *(short *)(*DAT_038017c8 + varNo * 2 + DAT_038017cc) = var;
  return;
}

/* ---------------------------------------------------------- */

void SND_SetPlayerLocalVariable(int playerNo,int varNo,short var)

{
  *(short *)(*DAT_038017e8 + playerNo * 0x24 + varNo * 2 + 0x20) = var;
  return;
}

/* ---------------------------------------------------------- */

void SND_StopAlarm(int alarmNo)

{
  undefined1 *puVar1;

  puVar1 = (undefined1 *)(DAT_03801830 + alarmNo * 0x40);
  if (*(char *)(DAT_03801830 + alarmNo * 0x40) != '\0') {
    OS_CancelAlarm((OSAlarm *)(puVar1 + 0x14));
    puVar1[1] = puVar1[1] + '\x01';
    *puVar1 = 0;
  }
  return;
}

/* ---------------------------------------------------------- */

void SND_StartAlarm(int alarmNo)

{
  longlong lVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined1 *puVar5;
  void *handler;
  void *arg;
  ulonglong uVar6;
  undefined4 in_stack_ffffffd4;

  puVar5 = (undefined1 *)(DAT_038018c0 + alarmNo * 0x40);
  if (*(char *)(DAT_038018c0 + alarmNo * 0x40) != '\0') {
    OS_CancelAlarm((OSAlarm *)(puVar5 + 0x14));
    *puVar5 = 0;
  }
  handler = *(void **)(puVar5 + 4);
  arg = *(void **)(puVar5 + 8);
  lVar1 = *(longlong *)(puVar5 + 4);
  iVar2 = *(int *)(puVar5 + 0xc);
  iVar3 = *(int *)(puVar5 + 0x10);
  uVar4 = (uint)(byte)puVar5[1] << 8 | alarmNo;
  OS_CreateAlarm((OSAlarm *)(puVar5 + 0x14));
  if (iVar3 == 0 && iVar2 == 0) {
    OS_SetAlarm((OSAlarm *)(puVar5 + 0x14),CONCAT44(in_stack_ffffffd4,uVar4),handler,arg);
  }
  else {
    uVar6 = OS_GetTick();
    lVar1 = uVar6 + lVar1;
    OS_SetPeriodicAlarm((OSAlarm *)(puVar5 + 0x14),CONCAT44(DAT_038018c4,iVar3),
                        CONCAT44(alarmNo,uVar4),(void *)lVar1,(void *)((ulonglong)lVar1 >> 0x20));
  }
  *puVar5 = 1;
  return;
}

/* ---------------------------------------------------------- */

void SND_SetupAlarm(int alarmNo,ulonglong tick,ulonglong period,int id)

{
  undefined4 in_r2;
  undefined4 in_r3;
  undefined1 *puVar1;

  puVar1 = (undefined1 *)(DAT_03801908 + alarmNo * 0x40);
  if (*(char *)(DAT_03801908 + alarmNo * 0x40) != '\0') {
    OS_CancelAlarm((OSAlarm *)(puVar1 + 0x14));
    *puVar1 = 0;
  }
  *(int *)(puVar1 + 4) = id;
  *(undefined4 *)(puVar1 + 8) = in_r2;
  *(undefined4 *)(puVar1 + 0xc) = in_r3;
  *(undefined4 *)(puVar1 + 0x10) = (undefined4)tick;
  puVar1[1] = (char)(tick >> 0x20);
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SND_AlarmInit(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;

  iVar3 = DAT_03801938;
  iVar2 = DAT_03801934;
  iVar1 = DAT_03801930;
  iVar5 = 0;
  do {
    iVar4 = iVar1 + iVar5 * 0x40;
    *(undefined1 *)(iVar4 + iVar2) = 0;
    *(undefined1 *)(iVar4 + iVar3) = 0;
    iVar5 = iVar5 + 1;
  } while (iVar5 < 8);
  return;
}

/* ---------------------------------------------------------- */

void StopTimer(uint chBitMask,uint capBitMask,uint alarmBitMask,int flags)

{
  uint state;
  int iVar1;

  state = thunk_OS_DisableInterrupts();
  iVar1 = 0;
  for (; (iVar1 < 8 && (alarmBitMask != 0)); alarmBitMask = alarmBitMask >> 1) {
    if ((alarmBitMask & 1) != 0) {
      SND_StopAlarm(iVar1);
    }
    iVar1 = iVar1 + 1;
  }
  iVar1 = 0;
  for (; (iVar1 < 0x10 && (chBitMask != 0)); chBitMask = chBitMask >> 1) {
    if ((chBitMask & 1) != 0) {
      SND_StopChannel(iVar1,flags);
    }
    iVar1 = iVar1 + 1;
  }
  if ((capBitMask & 1) != 0) {
    *DAT_038019c0/*REG_SNDCAP0CNT*/ = 0;
  }
  if ((capBitMask & 2) != 0) {
    *DAT_038019c4/*REG_SNDCAP1CNT*/ = 0;
  }
  thunk_OS_RestoreInterrupts(state);
  SND_UpdateSharedWork();
  return;
}

/* ---------------------------------------------------------- */

void StartTimer(uint chBitMask,uint capBitMask,uint alarmBitMask)

{
  uint state;
  byte *pbVar1;
  int iVar2;

  state = thunk_OS_DisableInterrupts();
  iVar2 = 0;
  for (; (iVar2 < 0x10 && (chBitMask != 0)); chBitMask = chBitMask >> 1) {
    if ((chBitMask & 1) != 0) {
      pbVar1 = (byte *)(iVar2 * 0x10 + DAT_03801a70/*REG_SOUND0CNT+3*/);
      *pbVar1 = *pbVar1 | 0x80;
    }
    iVar2 = iVar2 + 1;
  }
  if ((capBitMask & 1) == 0) {
    if ((capBitMask & 2) != 0) {
      *DAT_03801a7c/*REG_SNDCAP1CNT*/ = *DAT_03801a7c | 0x80;
    }
  }
  else if ((capBitMask & 2) == 0) {
    *(byte *)DAT_03801a74/*REG_SNDCAP0CNT*/ = (byte)*DAT_03801a74 | 0x80;
  }
  else {
    *DAT_03801a74 = *DAT_03801a74 | (ushort)DAT_03801a78;
  }
  iVar2 = 0;
  for (; (iVar2 < 8 && (alarmBitMask != 0)); alarmBitMask = alarmBitMask >> 1) {
    if ((alarmBitMask & 1) != 0) {
      SND_StartAlarm(iVar2);
    }
    iVar2 = iVar2 + 1;
  }
  thunk_OS_RestoreInterrupts(state);
  SND_UpdateSharedWork();
  return;
}

/* ---------------------------------------------------------- */

void SetChannelPan(uint chBitMask,int pan)

{
  int chNo;

  chNo = 0;
  for (; (chNo < 0x10 && (chBitMask != 0)); chBitMask = chBitMask >> 1) {
    if ((chBitMask & 1) != 0) {
      SndChannelSetPan(chNo,(uchar)pan);
    }
    chNo = chNo + 1;
  }
  return;
}

/* ---------------------------------------------------------- */

void SetChannelVolume(uint chBitMask,int volume,int shift)

{
  int iVar1;

  iVar1 = 0;
  for (; (iVar1 < 0x10 && (chBitMask != 0)); chBitMask = chBitMask >> 1) {
    if ((chBitMask & 1) != 0) {
      SND_SetChannelVolume(iVar1,volume,shift);
    }
    iVar1 = iVar1 + 1;
  }
  return;
}

/* ---------------------------------------------------------- */

void SetChannelTimer(uint chBitMask,int timer)

{
  int iVar1;

  iVar1 = 0;
  for (; (iVar1 < 0x10 && (chBitMask != 0)); chBitMask = chBitMask >> 1) {
    if ((chBitMask & 1) != 0) {
      SndChannelSetTimer(iVar1,timer);
    }
    iVar1 = iVar1 + 1;
  }
  return;
}

/* ---------------------------------------------------------- */

void InitPXI(void)

{
                    /* WARNING: Could not recover jumptable at 0x03801b26. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_03801b2c)(7,DAT_03801b28);
  return;
}

/* ---------------------------------------------------------- */

void SND_CommandProc(void)

{
  void *pvVar1;
  int iVar2;
  void *pvVar3;
  void **ppvVar4;
  undefined4 *puVar5;
  uint in_stack_ffffffc0;
  uint in_stack_ffffffc4;
  undefined4 *local_30;
  void *local_2c [4];
  uint local_1c;
  void *local_18;

  while (iVar2 = OS_ReceiveMessage(DAT_03801e14,&local_30,0), puVar5 = local_30, iVar2 != 0) {
    while (puVar5 != (undefined4 *)0x0) {
      ppvVar4 = local_2c;
      iVar2 = 3;
      do {
        pvVar1 = (void *)*puVar5;
        pvVar3 = (void *)puVar5[1];
        puVar5 = puVar5 + 2;
        *ppvVar4 = pvVar1;
        ppvVar4[1] = pvVar3;
        ppvVar4 = ppvVar4 + 2;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
      puVar5 = local_2c[0];
      switch(local_2c[1]) {
      case (void *)0x0:
        SND_StartSeq((int)local_2c[2],local_2c[3],local_1c,local_18);
        puVar5 = local_2c[0];
        break;
      case (void *)0x1:
        SND_StopSeq(local_2c[2]);
        puVar5 = local_2c[0];
        break;
      case (void *)0x2:
        SND_PauseSeq(local_2c[2],local_2c[3]);
        puVar5 = local_2c[0];
        break;
      case (void *)0x3:
        SNDi_SetPlayerParam((int)local_2c[2],(uint)local_2c[3],local_1c,(int)local_18);
        puVar5 = local_2c[0];
        break;
      case (void *)0x4:
        SNDi_SetTrackParam((uint)local_2c[2] & DAT_03801df8,(uint)local_2c[3],local_1c,
                           (uint)local_18,(uint)local_2c[2] >> 0x18);
        puVar5 = local_2c[0];
        break;
      case (void *)0x5:
        SND_SetTrackMute((int)local_2c[2],(uint)local_2c[3],local_1c);
        puVar5 = local_2c[0];
        break;
      case (void *)0x6:
        SND_SetTrackAllocatableChannel((int)local_2c[2],(uint)local_2c[3],local_1c);
        puVar5 = local_2c[0];
        break;
      case (void *)0x7:
        SND_SetPlayerLocalVariable((int)local_2c[2],(int)local_2c[3],(short)local_1c);
        puVar5 = local_2c[0];
        break;
      case (void *)0x8:
        SND_SetPlayerGlobalVariable((int)local_2c[2],(short)local_2c[3]);
        puVar5 = local_2c[0];
        break;
      case (void *)0x9:
        StartTimer((uint)local_2c[2],(uint)local_2c[3],local_1c);
        puVar5 = local_2c[0];
        break;
      case (void *)0xa:
        StopTimer((uint)local_2c[2],(uint)local_2c[3],local_1c,(int)local_18);
        puVar5 = local_2c[0];
        break;
      case (void *)0xb:
        in_stack_ffffffc0 = local_1c >> 0x18 & 0x7f;
        in_stack_ffffffc4 = local_1c >> 0x16 & 3;
        SND_SetupChannelPcm((uint)local_2c[2] & DAT_03801dfc,
                            (void *)((uint)local_2c[3] & DAT_03801e04),(uint)local_18 >> 0x18 & 3,
                            (uint)local_18 >> 0x1a & 3,(uint)local_18 & DAT_03801dfc,
                            local_1c & DAT_03801e00,in_stack_ffffffc0,in_stack_ffffffc4,
                            (uint)local_2c[2] >> 0x10 & DAT_03801dfc,(uint)local_18 >> 0x10 & 0x7f);
        puVar5 = local_2c[0];
        break;
      case (void *)0xc:
        SND_SetupChannelPsg(local_2c[2],local_18,(uint)local_2c[3] & 0x7f,(uint)local_2c[3] >> 8 & 3
                            ,local_1c >> 8 & DAT_03801dfc,local_1c & 0x7f);
        puVar5 = local_2c[0];
        break;
      case (void *)0xd:
        SND_SetupChannelNoise
                  ((int)local_2c[2],(uint)local_2c[3] & 0x7f,(uint)local_2c[3] >> 8 & 3,
                   local_1c >> 8 & DAT_03801dfc,local_1c & 0x7f);
        puVar5 = local_2c[0];
        break;
      case (void *)0xe:
        in_stack_ffffffc0 = local_1c >> 0x1b & 1;
        SND_SetupCapture(local_1c >> 0x1f,local_1c >> 0x1e & 1,local_2c[2],(int)local_2c[3],
                         local_1c >> 0x1d & 1,local_1c >> 0x1c & 1,in_stack_ffffffc0);
        puVar5 = local_2c[0];
        break;
      case (void *)0xf:
        SND_SetupAlarm((int)local_2c[2],ZEXT48(local_18) << 0x20,
                       CONCAT44(in_stack_ffffffc4,in_stack_ffffffc0),(int)local_2c[3]);
        puVar5 = local_2c[0];
        break;
      case (void *)0x10:
        SetChannelTimer((uint)local_2c[2],(int)local_2c[3]);
        puVar5 = local_2c[0];
        break;
      case (void *)0x11:
        SetChannelVolume((uint)local_2c[2],(int)local_2c[3],local_1c);
        puVar5 = local_2c[0];
        break;
      case (void *)0x12:
        SetChannelPan((uint)local_2c[2],(int)local_2c[3]);
        puVar5 = local_2c[0];
        break;
      case (void *)0x13:
        SndApplySurroundDecay((int)local_2c[2]);
        puVar5 = local_2c[0];
        break;
      case (void *)0x14:
        SND_SetMasterVolume((int)local_2c[2]);
        puVar5 = local_2c[0];
        break;
      case (void *)0x15:
        SND_SetSoundOutputControl
                  ((uchar)local_2c[2],(uchar)local_2c[3],(uchar)local_1c,(uchar)local_18);
        puVar5 = local_2c[0];
        break;
      case (void *)0x16:
        SND_LockChannel((uint)local_2c[2],(uint)local_2c[3]);
        puVar5 = local_2c[0];
        break;
      case (void *)0x17:
        SND_UnlockChannel((uint)local_2c[2],(uint)local_2c[3]);
        puVar5 = local_2c[0];
        break;
      case (void *)0x18:
        SND_StopUnlockedChannel(local_2c[2],local_2c[3]);
        puVar5 = local_2c[0];
        break;
      case (void *)0x19:
        *DAT_03801e08 = local_2c[2];
        break;
      case (void *)0x1a:
        MIi_CpuCopy32(DAT_03801e0c,local_2c[2],DAT_03801e10);
        puVar5 = local_2c[0];
        break;
      case (void *)0x1b:
        SND_InvalidateSeq(local_2c[2],local_2c[3]);
        puVar5 = local_2c[0];
        break;
      case (void *)0x1c:
        SND_InvalidateBank(local_2c[2],local_2c[3]);
        puVar5 = local_2c[0];
        break;
      case (void *)0x1d:
        SND_InvalidateWave(local_2c[2],local_2c[3]);
        puVar5 = local_2c[0];
      }
    }
    *(int *)*DAT_03801e08 = *(int *)*DAT_03801e08 + 1;
  }
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void SND_CommandInit(void)

{
  OS_InitMessageQueue(DAT_03801e44,DAT_03801e48,8);
  InitPXI();
  *DAT_03801e4c = 0;
  return;
}
