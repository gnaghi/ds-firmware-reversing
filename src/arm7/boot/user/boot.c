/* arm7boot (Part 2) -- user/boot.c  [USER FIRMWARE CODE (to be RECONSTRUCTED)]
 * Typed Ghidra decompilation of arm7boot_rebased.bin (base 0x037FA800).
 * Generated on 2026-06-01. See arm7boot.sym.txt (CLASS/COMPONENT columns).
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ARM7 entry point / reset handler (crt0), ARM mode. Sequence:
    1. r12 = 0x04000000; IME = 0 (interrupts off).
    2. Zero-clear [0x03807A94 (clamp 0x03800000)..0x0380FF00[ (stack/BSS).
    3. Per-mode stacks: SVC sp=0x0380FFC0, IRQ sp=0x0380FF80 (size 0x200), System.
    4. boot_init_data_segments(): copy .data + clear .bss.
    5. boot_detect_ram_mirror(); install the IRQ handler (arm7_irq_handler=0x037FD7DC) at
   0x0380FFFC.
    6. boot_zero_state_blocks(), boot_stub_empty(), thunk 0x0380509C.
    7. bx to arm7_main (0x037FAD69, THUMB).
   Original: reset @ 0x037FA800 (Part 2). */

void arm7_boot_entry(void)

{
  int iVar1;
  undefined4 *puVar2;

  iVar1 = DAT_037fa88c;
  _DAT_04000208 = 0x4000000;
  puVar2 = DAT_037fa888;
  if (-1 < 0x3800000 - (int)DAT_037fa888) {
    puVar2 = (undefined4 *)0x3800000;
  }
  for (; (int)puVar2 < iVar1; puVar2 = puVar2 + 1) {
    *puVar2 = 0;
  }
  boot_init_data_segments(0x1f);
  boot_detect_ram_mirror();
  *DAT_037fa89c = DAT_037fa8a0;
  boot_zero_state_blocks();
  boot_stub_empty();
  boot_SpinWaitWhileFlagNonZero();
                    /* WARNING: Could not recover jumptable at 0x037fa884. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_037fa8a4)();
  return;
}

/* ---------------------------------------------------------- */

/* C runtime init: walks a copy table {dest, copy_len, zero_len, src} at DAT_037fa924,
   copies the initialized data segments then zeroes the BSS. Called early in the ARM7 reset
   handler ARM7. */

void boot_init_data_segments(void)

{
  undefined4 *puVar1;
  int *piVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int iVar7;
  undefined4 *puVar8;

  puVar6 = DAT_037fa924;
  puVar1 = (undefined4 *)*DAT_037fa924;
  puVar3 = (undefined4 *)DAT_037fa924[1];
  puVar4 = (undefined4 *)DAT_037fa924[2];
  do {
    if (puVar1 == puVar3) break;
    puVar5 = (undefined4 *)*puVar1;
    piVar2 = puVar1 + 2;
    iVar7 = (int)puVar5 + puVar1[1];
    for (; (int)puVar5 - iVar7 < 0; puVar5 = puVar5 + 1) {
      *puVar5 = *puVar4;
      puVar4 = puVar4 + 1;
    }
    puVar1 = puVar1 + 3;
    puVar8 = (undefined4 *)((int)puVar5 + *piVar2);
    for (; puVar5 < puVar8; puVar5 = puVar5 + 1) {
      *puVar5 = 0;
    }
  } while (puVar5 == puVar8);
  puVar4 = (undefined4 *)puVar6[4];
  for (puVar6 = (undefined4 *)puVar6[3]; puVar6 < puVar4; puVar6 = puVar6 + 1) {
    *puVar6 = 0;
  }
  return;
}

/* ---------------------------------------------------------- */

/* Main RAM detection (2 MB mirror). Writes 0 then 1 at X and compares with X-0x200000; if both
   match -> mirrored memory (code 1), otherwise code 2. Result (1/2) stored at X. Called by
   arm7_boot_entry right after the stack init. */

void boot_detect_ram_mirror(void)

{
  undefined2 *puVar1;
  undefined2 uVar2;
  uint uVar3;
  ushort *puVar4;

  puVar1 = DAT_037fa964;
  uVar2 = 1;
  uVar3 = 0;
  puVar4 = DAT_037fa964 + -0x200000;
  do {
    *puVar1 = (short)uVar3;
    if (uVar3 != *puVar4) {
      uVar2 = 2;
      break;
    }
    uVar3 = uVar3 + 1;
  } while (uVar3 != 2);
  *puVar1 = uVar2;
  return;
}

/* ---------------------------------------------------------- */

void boot_stub_empty(void)

{
  return;
}

/* ---------------------------------------------------------- */

void boot_GetBiosProcs(uint param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;

  software_interrupt(0x1d);
  uVar1 = *DAT_037fa988;
  *DAT_037fa98c = param_2 ^ uVar1;
  param_1 = param_2 ^ uVar1 ^ param_1;
  *DAT_037fa990 = param_1;
  *DAT_037fa994 = param_1 ^ param_4;
  return;
}

/* ---------------------------------------------------------- */

void boot_SyncJumpThread(void)

{
  code *pcVar1;

  pcVar1 = (code *)*DAT_037fa9d8;
  *DAT_037fa9dc = 10;
  do {
  } while (*DAT_037fa9e0/*REG_VCOUNT*/ != 200);
  (*pcVar1)();
  return;
}

/* ---------------------------------------------------------- */

void boot_Arm7Finalize(void)

{
  uint dmaNo;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;

  local_18 = 0;
  SVC_CpuSetFast(&local_18,DAT_037faa58,
                   (uint)(DAT_037faa5c - (int)DAT_037faa58) >> 2 & DAT_037faa60 | DAT_037faa64);
  dmaNo = 0;
  do {
    MIi_StopDmaChannel(dmaNo);
    dmaNo = dmaNo + 1;
  } while ((int)dmaNo < 4);
  local_14 = 0;
  SVC_CpuSetFast(&local_14,DAT_037faa68/*REG_DMA0SAD*/,DAT_037faa6c);
  local_10 = 0;
  SVC_CpuSetFast(&local_10,DAT_037faa70/*REG_SOUND0CNT*/,DAT_037faa74);
  local_c = 0;
  SVC_CpuSetFast(&local_c,DAT_037faa78/*REG_SNDCAP0CNT*/,DAT_037faa7c);
  *DAT_037faa80/*REG_DISPSTAT*/ = 0;
  *DAT_037faa84/*REG_SPICNT*/ = 0;
  *DAT_037faa8c/*REG_IPCFIFOCNT*/ = (short)DAT_037faa88;
  OS_SetIrqMask(0xffffffff);
  return;
}

/* ---------------------------------------------------------- */

void boot_LoadArm9Parts(void)

{
  ushort uVar1;
  ushort uVar2;
  int *piVar3;

  uVar1 = *DAT_037faaf4;
  uVar2 = DAT_037faaf4[1];
  *DAT_037faaf8 = DAT_037faaf4[2];
  *DAT_037fab00 = DAT_037faafc;
  Nvram_PostCommandAndWakeup((uint)uVar1 << 3,DAT_037fab04,0,DAT_037fab08,1);
  piVar3 = DAT_037fab10;
  *DAT_037fab10 = *(int *)(DAT_037fab0c + 0xc) + DAT_037fab04;
  Nvram_PostCommandAndWakeup((uint)uVar2 * 8,*piVar3,0,DAT_037fab14 - *piVar3,1);
  *DAT_037fab18 = *DAT_037fab10 + *(int *)(DAT_037fab0c + 0xc);
  boot_SetStatusFlag(DAT_037fab1c);
  return;
}

/* ---------------------------------------------------------- */

void boot_LoadGuiPart(void)

{
  ushort uVar1;

  uVar1 = *(ushort *)(DAT_037fab4c + 0x16);
  *DAT_037fab50 = *(undefined2 *)(DAT_037fab4c + 0x26);
  Nvram_PostCommandAndWakeup((uint)uVar1 << 3,DAT_037fab54,0,DAT_037fab58,1);
  boot_SetStatusFlag(DAT_037fab5c);
  return;
}

/* ---------------------------------------------------------- */

void boot_ClearUnusedRam(void)

{
  void *destp;
  uint uVar1;
  undefined4 local_10;
  undefined4 local_c [3];

  if ((DAT_037fabe4 < (void *)*DAT_037fabe8) &&
     (uVar1 = *DAT_037fabe8 - (int)DAT_037fabe4, uVar1 != 0)) {
    local_10 = 0;
    SVC_CpuSetFast(&local_10,DAT_037fabe4,uVar1 >> 2 & DAT_037fabec | DAT_037fabf0);
  }
  destp = (void *)(*DAT_037fabe8 + *DAT_037fabf4);
  if ((destp < DAT_037fabf8) && ((int)DAT_037fabf8 - (int)destp != 0)) {
    local_c[0] = 0;
    SVC_CpuSetFast(local_c,destp,
                     (uint)((int)DAT_037fabf8 - (int)destp) >> 2 & DAT_037fabec | DAT_037fabf0);
  }
  return;
}

/* ---------------------------------------------------------- */

void boot_SetStatusFlag(uint param_1)

{
  uint *lockp;

  OS_LockByWord(0xae,DAT_037fad64,(void *)0x0);
  lockp = DAT_037fad64;
  DAT_037fad64[2] = DAT_037fad64[2] | param_1;
  OS_UnlockByWord(0xae,lockp,(void *)0x0);
  return;
}

/* ---------------------------------------------------------- */

/* ARM7 main (THUMB), called by arm7_boot_entry. Three phases:
    1. INIT: ~20 subsystem inits (sound/SPI/RTC/power/IPC/WiFi) + HW register writes.
    2. SERVICE LOOP: state machine on *(ctx+0x24) (states 2..9), polling OS_WaitInterrupt; handles
   boot/IPC/power; runs until *DAT_037fafd0 == 7.
    3. SHUTDOWN: OS_SetIrqMask, func_0x037f8148, boot_Arm7Finalize, final write.
   To detail: the ~20 init functions and the loop states. */

void arm7_main(void)

{
  undefined4 *puVar1;
  int *piVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  undefined4 local_18;

  local_18 = 0;
  SVC_CpuSetFast(&local_18,DAT_037faf5c,DAT_037faf60);
  *DAT_037faf68 = (short)DAT_037faf64;
  puVar1 = DAT_037faf70/*REG_SIOCNT*/;
  *(short *)DAT_037faf70 = (short)DAT_037faf6c;
  *DAT_037faf74/*REG_SIODATA32*/ = 0;
  *puVar1 = 0;
  Pm_SetControlBits(1);
  *DAT_037faf78/*REG_POWCNT2*/ = 1;
  SVC_SetSoundBias(0x10);
  rtc_init_status_regs();
  arm7_init_subsystems();
  func_0x0380f618(DAT_037faf7c);
  wifi_load_calibration();
  OS_SetArenaHi(8,DAT_037faf80);
  OS_SetArenaLo(8,DAT_037faf84);
  OSi_StartTickPeriodicAlarm();
  SPI_Init(2);
  SND_Init(3);
  RTC_Init(8);
  iVar4 = OSi_AllocFromBitmap64();
  *DAT_037faf88 = iVar4;
  PXI_SetFifoRecvCallback(2,DAT_037faf8c);
  OS_CreateThread(DAT_037faf94,DAT_037faf98,(void *)0x0,DAT_037faf9c,DAT_037faf90,0xe);
  boot_GetBiosProcs();
  OS_SetIrqFunction(DAT_037fafa0,(void *)*DAT_037fafa4);
  OS_SetIrqFunction(1,DAT_037fafa8);
  OS_EnableIrqMask(1);
  OS_EnableInterrupts();
  *DAT_037fafac/*REG_DISPSTAT*/ = *DAT_037fafac | 8;
  *DAT_037fafb0/*REG_IME*/ = 1;
  boot_ReadFirmwareHeader();
  boot_LoadGuiPart();
  piVar2 = DAT_037fafb4;
  *DAT_037fafb4 = 3;
  iVar4 = DAT_037fafbc;
  puVar3 = DAT_037fafb8;
  do {
    while( true ) {
      while( true ) {
        while( true ) {
          while (OS_WaitIrq(1,1), *(int *)(iVar4 + 0x24) == 3) {
            if ((*puVar3 & DAT_037fafc0) != 0) {
              if (((*puVar3 & 2) == 0) || ((*puVar3 & 4) != 0)) {
                *piVar2 = 2;
              }
              else {
                boot_ClearUnusedRam();
                boot_IpcRegisterHandlerExit(0xac);
                *piVar2 = 4;
              }
            }
          }
          if (*(int *)(iVar4 + 0x24) != 4) break;
          iVar5 = *DAT_037fafc4;
          _call_via_r0();
          if (iVar5 == -2) {
            boot_IpcRegisterHandlerEnter(0xac);
            boot_SetStatusFlag(DAT_037fafc8);
            *piVar2 = 2;
          }
        }
        if ((*(int *)(iVar4 + 0x24) != 2) && (*(int *)(iVar4 + 0x24) != 7)) break;
        if (*DAT_037fafcc != 0) {
          *piVar2 = *DAT_037fafcc;
          *DAT_037fafcc = 0;
        }
      }
      if (*(int *)(iVar4 + 0x24) == 6) break;
      if (*(int *)(iVar4 + 0x24) == 5) {
        boot_LoadArm9Parts();
        *piVar2 = 7;
      }
      else if (*(int *)(iVar4 + 0x24) == 8) {
        *DAT_037fafdc = 6;
        _call_via_r0();
        thunk_gui_Startup();
        *piVar2 = 2;
      }
      else if ((*(int *)(iVar4 + 0x24) == 9) && (*DAT_037fafd0 == 9)) {
        *DAT_037fafb0 = 0;
        SVC_CpuSetFast(DAT_037fafe0,DAT_037fafe4,DAT_037fafe8);
        SVC_ResetSoundBias();
        SVC_WaitByLoop(DAT_037faf6c);
        _call_via_r0();
      }
    }
  } while (*DAT_037fafd0 != 7);
  *DAT_037fafb0 = 0;
  OS_SetIrqMask(0);
  func_0x037f8148();
  boot_Arm7Finalize();
  *DAT_037fafd8/*REG_IPCSYNC*/ = (short)DAT_037fafd4;
  return;
}

/* ---------------------------------------------------------- */

void boot_ClearSyncState(void)

{
  *DAT_037fdb98 = 0;
  *DAT_037fdb9c = 0;
  return;
}

/* ---------------------------------------------------------- */

void boot_SpinWaitDispatch(void)

{
                    /* WARNING: Could not recover jumptable at 0x037fdc44. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_037fdc4c)(DAT_037fdc48);
  return;
}

/* ---------------------------------------------------------- */

void boot_IpcRegisterHandlerEnter(undefined4 param_1)

{
                    /* WARNING: Could not recover jumptable at 0x037fdc5e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_037fdc68)(param_1,DAT_037fdc60,DAT_037fdc64);
  return;
}

/* ---------------------------------------------------------- */

void boot_IpcRegisterHandlerExit(undefined4 param_1)

{
                    /* WARNING: Could not recover jumptable at 0x037fdc72. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_037fdc7c)(param_1,DAT_037fdc74,DAT_037fdc78);
  return;
}

/* ---------------------------------------------------------- */

void boot_InitMsgQueueOnce(void)

{
  int iVar1;

  if (*DAT_037fddf8 == 0) {
    *DAT_037fddf8 = 1;
    iVar1 = DAT_037fddfc;
    *(undefined2 *)(DAT_037fddfc + 6) = 0;
    while (*(short *)(iVar1 + 4) != 0x7f) {
      boot_SpinWaitDispatch();
    }
    *DAT_037fde00 = 0xffffffff;
    *DAT_037fde08 = DAT_037fde04;
    *(undefined2 *)(iVar1 + 6) = 0xbf;
  }
  return;
}

/* ---------------------------------------------------------- */

/* ARM7 init aggregator: calls 8 sub-inits in sequence (OS_InitArena, thunk_PXI_InitFifo,
   OS_InitLock, OS_InitIrqTable, OS_InitTick, OS_InitAlarm, OS_InitThread, CTRDG_Init). Called by
   arm7_main (phase 1). To detail: role of each sub-init. */

void arm7_init_subsystems(void)

{
  OS_InitArena();
  PXI_Init();
  boot_InitMsgQueueOnce();
  boot_ClearSyncState();
  OS_InitTick();
  OS_InitAlarm();
  OS_InitThread();
  boot_InitBufferOnce();
  return;
}

/* ---------------------------------------------------------- */

void boot_CallIndirectVector(void)

{
                    /* WARNING: Could not recover jumptable at 0x037fe9b0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_037fe9b4)();
  return;
}

/* ---------------------------------------------------------- */

void boot_WaitByLoopScaled(uint param_1)

{
                    /* WARNING: Could not recover jumptable at 0x037ff1cc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_037ff1d0)(param_1 >> 2);
  return;
}

/* ---------------------------------------------------------- */

void boot_SystemCmd66_SetState(int param_1)

{
  if (param_1 < 0x10) {
    *DAT_038047cc = param_1;
    *DAT_038047d0 = 0;
  }
  return;
}

/* ---------------------------------------------------------- */

void boot_SystemCmd66_SendState(void)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint unaff_r4;
  int iVar5;
  int iVar6;
  longlong lVar7;

  iVar2 = DAT_0380487c;
  uVar4 = *DAT_03804874;
  if (uVar4 == 0) {
    iVar2 = Spi_SendCommandToThread(3,0x66,1,1,unaff_r4);
    if (iVar2 != 0) {
      boot_SystemCmd66_SetState(1);
    }
  }
  else if ((int)uVar4 < 4) {
    if (uVar4 != *DAT_03804878) {
      Spi_SendCommandToThread(3,0x66,1,uVar4,unaff_r4);
    }
  }
  else {
    iVar5 = (uVar4 - 4) * 0xc;
    iVar6 = DAT_0380487c + iVar5;
    lVar7 = _u32_div(*DAT_03804880,(uint)*(ushort *)(iVar6 + 10));
    lVar7 = _ll_ushift_r(0,DAT_03804884,(uint)lVar7);
    puVar1 = DAT_03804880;
    if ((*(uint *)(iVar6 + 4) & (uint)((ulonglong)lVar7 >> 0x20)) == 0 &&
        (*(uint *)(iVar2 + iVar5) & (uint)lVar7) == 0) {
      uVar4 = 2;
    }
    else {
      uVar4 = 1;
    }
    uVar3 = *DAT_03804880;
    *DAT_03804880 = uVar3 + 1;
    if ((uint)*(ushort *)(iVar6 + 10) * (uint)*(ushort *)(iVar6 + 8) <= uVar3 + 1) {
      *puVar1 = 0;
    }
    if (uVar4 != *DAT_03804878) {
      Spi_SendCommandToThread(3,0x66,1,uVar4,unaff_r4);
    }
  }
  return;
}

/* ---------------------------------------------------------- */

void boot_AllocSlotAndInitBuffer(void)

{
  int iVar1;
  undefined4 local_8 [2];

  local_8[0] = 0;
  SVC_CpuSet(local_8,DAT_038048a8,DAT_038048ac);
  iVar1 = OSi_AllocFromBitmap64();
  *(short *)((int)DAT_038048a8 + 2) = (short)iVar1;
  return;
}

/* ---------------------------------------------------------- */

void boot_InitBufferOnce(void)

{
  if (*DAT_038048cc == 0) {
    *DAT_038048cc = 1;
    boot_AllocSlotAndInitBuffer();
  }
  return;
}

/* ---------------------------------------------------------- */

void boot_zero_state_blocks(void)

{
  undefined4 *puVar1;
  int iVar2;

  puVar1 = (undefined4 *)boot_GetGlobal_3807a78();
  *puVar1 = 0;
  iVar2 = boot_GetGlobal_3807a7c();
  *(undefined4 *)(iVar2 + 4) = 0;
  *(undefined4 *)(iVar2 + 8) = 0;
  *(undefined4 *)(iVar2 + 0xc) = 0;
  *(undefined4 *)(iVar2 + 0x10) = 0;
  *(undefined4 *)(iVar2 + 0x14) = 0;
  return;
}

/* ---------------------------------------------------------- */

/* WARNING: Control flow encountered bad instruction data */

void boot_SpinWaitWhileFlagNonZero(void)

{
  if ((DAT_038050b8 != (int *)0x0) && (*DAT_038050b8 != 0)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  return;
}

/* ---------------------------------------------------------- */

undefined4 boot_GetGlobal_3807a78(void)

{
  return DAT_038050c0;
}

/* ---------------------------------------------------------- */

undefined4 boot_GetGlobal_3807a7c(void)

{
  return DAT_038050c8;
}
