/* ARM7 GUI/WiFi code - arm7gui.bin @ 0x037F8000 */
/* Function names and addresses: real (rebased) Ghidra names, set by tools/progress/rename_legacy.py (2026-10-10). */
/* ARM7TDMI: WiFi stack, sound mixer, SPI, power mgmt, IPC */

/* InitializeAllocateSystem @ 0x02300200 */



int InitializeAllocateSystem(void)



{

  undefined4 uVar1;

  undefined4 uVar2;

  int iVar3;

  

  uVar1 = thunk_OS_GetArenaHi(8);

  uVar2 = thunk_OS_GetArenaLo(8);

  uVar1 = thunk_OS_InitAlloc(8,uVar2,uVar1,1);

  thunk_OS_SetArenaLo(8,uVar1);

  uVar1 = thunk_OS_GetArenaHi(8);

  uVar2 = thunk_OS_GetArenaLo(8);

  iVar3 = thunk_OS_CreateHeap(8,uVar2,uVar1);

  if (iVar3 < 0) {

    thunk_OS_Terminate();

  }

  thunk_OS_SetCurrentHeap(8,iVar3);

  return iVar3;

}





/* thunk_OS_GetArenaHi @ 0x02300280 */



void thunk_OS_GetArenaHi(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8084. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8088/* 0x037FE55D = OS_GetArenaHi */)();

  return;

}





/* thunk_OS_GetArenaLo @ 0x0230028C */



void thunk_OS_GetArenaLo(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8090. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8094/* 0x037FE551 = OS_GetArenaLo */)();

  return;

}





/* thunk_OS_InitAlloc @ 0x02300298 */



void thunk_OS_InitAlloc(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f809c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f80a0/* 0x037FE62D = OS_InitAlloc */)();

  return;

}





/* thunk_OS_SetArenaLo @ 0x023002A4 */



void thunk_OS_SetArenaLo(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f80a8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f80ac/* 0x037FE4B1 = OS_SetArenaLo */)();

  return;

}





/* thunk_OS_GetArenaHi @ 0x023002B0 */



void thunk_OS_GetArenaHi(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f80b4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f80b8/* 0x037FE55D = OS_GetArenaHi */)();

  return;

}





/* thunk_OS_GetArenaLo @ 0x023002BC */



void thunk_OS_GetArenaLo(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f80c0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f80c4/* 0x037FE551 = OS_GetArenaLo */)();

  return;

}





/* thunk_OS_CreateHeap @ 0x023002C8 */



void thunk_OS_CreateHeap(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f80cc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f80d0/* 0x037FE5B9 = OS_CreateHeap */)();

  return;

}





/* thunk_OS_Terminate @ 0x023002D4 */



void thunk_OS_Terminate(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f80d8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f80dc/* 0x037FF1D5 = OS_Terminate */)();

  return;

}





/* thunk_OS_SetCurrentHeap @ 0x023002E0 */



void thunk_OS_SetCurrentHeap(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f80e4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f80e8/* 0x037FE6A9 = OS_SetCurrentHeap */)();

  return;

}





/* gui_Startup @ 0x023002EC */



void gui_Startup(void)



{

  undefined4 local_48;

  undefined4 local_44;

  undefined4 local_40;

  undefined4 local_3c;

  undefined4 local_38;

  undefined4 local_28;

  undefined4 local_24;

  undefined4 local_20;

  undefined4 local_1c;

  undefined4 local_18;

  undefined4 local_14;

  undefined4 local_10;

  undefined4 local_c;

  undefined4 local_8;

  

  if (DAT_037f81a8 != 0) {

    local_48 = 0;

    thunk_SVC_CpuSetFast(&local_48,DAT_037f81ac,DAT_037f81b0 & DAT_037f81a8 >> 2 | 0x1000000);

  }

  local_44 = DAT_037f81b4;

  local_40 = DAT_037f81b8;

  local_3c = 0x600;

  local_38 = 10;

  local_24 = 0;

  local_20 = 8;

  local_1c = InitializeAllocateSystem();

  local_18 = DAT_037f81bc;

  local_14 = 0x1c0;

  local_10 = 3;

  local_28 = 0x40;

  local_c = 9;

  local_8 = 0xb;

  thunk_WM_sp_init(&local_44,&local_10);

  thunk_boot_SetStatusFlag(0x40000000);

  return;

}





/* thunk_SVC_CpuSetFast @ 0x023003C0 */



void thunk_SVC_CpuSetFast(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f81c4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f81c8/* 0x03804919 = SVC_CpuSetFast */)();

  return;

}





/* thunk_WM_sp_init @ 0x023003CC */



void thunk_WM_sp_init(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f81d0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f81d4)();

  return;

}





/* thunk_boot_SetStatusFlag @ 0x023003D8 */



void thunk_boot_SetStatusFlag(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f81dc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f81e0/* 0x037FAD41 = boot_SetStatusFlag */)();

  return;

}





/* WmspError @ 0x023003E4 */



void WmspError(undefined2 param_1,undefined2 param_2,undefined2 param_3)



{

  undefined2 *puVar1;

  

  puVar1 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

  *puVar1 = param_1;

  puVar1[1] = 1;

  puVar1[2] = param_2;

  puVar1[3] = param_3;

  thunk_WMSP_ReturnResult2Wm9();

  return;

}





/* thunk_WMSP_GetBuffer4Callback2Wm9 @ 0x02300404 */



void thunk_WMSP_GetBuffer4Callback2Wm9(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f820c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8210/* 0x037F8371 = WMSP_GetBuffer4Callback2Wm9 */)();

  return;

}





/* thunk_WMSP_GetBuffer4Callback2Wm9 @ 0x02300408 */



void thunk_WMSP_GetBuffer4Callback2Wm9(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f820c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8210)();

  return;

}





/* thunk_WMSP_ReturnResult2Wm9 @ 0x02300414 */



void thunk_WMSP_ReturnResult2Wm9(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f821c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8220/* 0x037F83ED = WMSP_ReturnResult2Wm9 */)();

  return;

}





/* thunk_WMSP_ReturnResult2Wm9 @ 0x02300418 */



void thunk_WMSP_ReturnResult2Wm9(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f821c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8220)();

  return;

}





/* WMSP_GetLinkLevel @ 0x02300424 */



undefined4 WMSP_GetLinkLevel(uint param_1)



{

  if (param_1 < 8) {

    return 0;

  }

  if (param_1 < 0xe) {

    return 1;

  }

  if (param_1 < 0x14) {

    return 2;

  }

  return 3;

}





/* WMSP_GetAverageLinkLevel @ 0x02300440 */



void WMSP_GetAverageLinkLevel(void)



{

  uint uVar1;

  int i;

  

  uVar1 = 0;

  i = 0;

  do {

    uVar1 = uVar1 + *(byte *)(DAT_037f8264 + i + DAT_037f8268);

    i = i + 1;

  } while (i < 0x10);

  WMSP_GetLinkLevel(uVar1 >> 4);

  return;

}





/* WMSP_AddRssiToList @ 0x02300498 */



void WMSP_AddRssiToList(undefined1 param_1)



{

  int iVar1;

  

  iVar1 = DAT_037f82ac;

  *(undefined1 *)(DAT_037f82b0 + *(int *)(DAT_037f82ac + 0x2c)) = param_1;

  *(uint *)(iVar1 + 0x2c) = *(int *)(iVar1 + 0x2c) + 1U & 0xf;

  return;

}





/* WMSP_GetRssi8 @ 0x023004B4 */



uint WMSP_GetRssi8(uint param_1)



{

  if ((param_1 & 2) != 0) {

    return (param_1 << 0x16) >> 0x18;

  }

  return ((int)param_1 >> 2) + 0x19U & 0xff;

}





/* WMSP_GetAllowedChannel @ 0x023004D0 */



uint WMSP_GetAllowedChannel(uint param_1)



{

  uint uVar1;

  uint uVar2;

  int extraout_r1;

  uint j;

  uint uVar4;

  int i;

  

  uVar1 = param_1 & DAT_037f8394 & 0xffff;

  if (uVar1 == 0) {

    uVar1 = 0;

  }

  else {

    for (j = 0; ((int)j < 0x10 && ((uVar1 & 1 << (j & 0xff)) == 0)); j = j + 1)

    {

    }

    for (uVar4 = 0xf; (uVar4 != 0 && ((uVar1 & 1 << (uVar4 & 0xff)) == 0)); uVar4 = uVar4 - 1) {

    }

    if ((int)(uVar4 - j) < 5) {

      uVar1 = 1 << (j & 0xff) & 0xffff;

    }

    else {

      uVar2 = thunk__s32_div_f(uVar4 + j,2);

      for (i = 0; i < (int)(uVar4 - j); i = i + 1) {

        thunk__s32_div_f(i,2);

        uVar2 = uVar2 + (extraout_r1 * 2 + -1) * i;

        if ((uVar1 & 1 << (uVar2 & 0xff)) != 0) break;

      }

      if (((int)(uVar4 - uVar2) < 5) || ((int)(uVar2 - j) < 5)) {

        uVar1 = (1 << (j & 0xff) | 1 << (uVar4 & 0xff)) & 0xffff;

      }

      else {

        uVar1 = (1 << (j & 0xff) | 1 << (uVar4 & 0xff) | 1 << (uVar2 & 0xff)) & 0xffff;

      }

    }

  }

  return uVar1;

}





/* thunk__s32_div_f @ 0x02300598 */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f839c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f83a0/* 0x03804BA4 = _s32_div_f */)();

  return;

}





/* thunk__s32_div_f @ 0x0230059C */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f839c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f83a0)();

  return;

}





/* thunk__s32_div_f @ 0x023005A4 */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f83a8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f83ac/* 0x03804BA4 = _s32_div_f */)();

  return;

}





/* thunk__s32_div_f @ 0x023005A8 */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f83a8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f83ac)();

  return;

}





/* WMSP_SetAllParams @ 0x023005B0 */



bool WMSP_SetAllParams(undefined4 param_1,int param_2)



{

  int iVar1;

  undefined4 uVar2;

  int *piVar3;

  bool bVar4;

  

  iVar1 = WMSP_GetSystemWork();

  piVar3 = *(int **)(iVar1 + DAT_037f84c4);

  WMSP_CopyMacAddressSwap(param_2 + 0x10,*piVar3 + 0xe0);

  *(undefined2 *)(param_2 + 0x16) = 7;

  *(undefined2 *)(param_2 + 0x18) = *(undefined2 *)(*piVar3 + DAT_037f84c8);

  *(undefined2 *)(param_2 + 0x1e) = *(undefined2 *)(*piVar3 + DAT_037f84cc);

  *(undefined2 *)(param_2 + 0x1c) = *(undefined2 *)(*piVar3 + 0xe6);

  if (*(int *)(*piVar3 + DAT_037f84d0) == 0) {

    *(undefined2 *)(param_2 + 0x20) = 0;

    *(undefined2 *)(param_2 + 0x22) = 0;

    thunk_MIi_CpuClear16(0,param_2 + 0x24,0x50);

    *(undefined2 *)(param_2 + 0x9e) = 0;

  }

  else {

    iVar1 = WMSP_GetSystemWork();

    uVar2 = *(undefined4 *)(iVar1 + DAT_037f84d4);

    *(undefined2 *)(param_2 + 0x20) = *(undefined2 *)(*piVar3 + DAT_037f84d8);

    *(undefined2 *)(param_2 + 0x22) = 0;

    thunk_MI_DmaCopy16(uVar2,*piVar3 + DAT_037f84dc,param_2 + 0x24,0x50);

    *(undefined2 *)(param_2 + 0x9e) = 1;

  }

  *(undefined2 *)(param_2 + 0x74) = 1;

  *(undefined2 *)(param_2 + 0x76) = 1;

  if (*(short *)(*piVar3 + 0xe6) == 1) {

    *(undefined2 *)(param_2 + 0x78) = 0;

  }

  else {

    *(undefined2 *)(param_2 + 0x78) = 0x10;

  }

  *(undefined2 *)(param_2 + 0x7a) = 10;

  thunk_MIi_CpuClear16(0,param_2 + 0x7c,8);

  thunk_MIi_CpuClear16(DAT_037f84e0 & 0xffff,param_2 + 0x84,0x18);

  *(undefined2 *)(param_2 + 0x9c) = *(undefined2 *)(*piVar3 + DAT_037f84e4);

  iVar1 = WMSP_WL_ParamSetAll(param_2);

  bVar4 = *(short *)(iVar1 + 4) == 0;

  if (!bVar4) {

    WmspError(param_1,DAT_037f84e8);

  }

  return bVar4;

}





/* WMSP_SetAllParams_part_4 @ 0x023005B4 */



bool WMSP_SetAllParams_part_4(undefined4 param_1,int param_2)



{

  int iVar1;

  undefined4 uVar2;

  int *piVar3;

  bool bVar4;

  undefined2 uStack00000002;

  

  iVar1 = WMSP_GetSystemWork();

  piVar3 = *(int **)(iVar1 + DAT_037f84c4);

  WMSP_CopyMacAddressSwap(param_2 + 0x10,*piVar3 + 0xe0);

  *(undefined2 *)(param_2 + 0x16) = 7;

  *(undefined2 *)(param_2 + 0x18) = *(undefined2 *)(*piVar3 + DAT_037f84c8);

  *(undefined2 *)(param_2 + 0x1e) = *(undefined2 *)(*piVar3 + DAT_037f84cc);

  *(undefined2 *)(param_2 + 0x1c) = *(undefined2 *)(*piVar3 + 0xe6);

  if (*(int *)(*piVar3 + DAT_037f84d0) == 0) {

    *(undefined2 *)(param_2 + 0x20) = 0;

    *(undefined2 *)(param_2 + 0x22) = 0;

    thunk_MIi_CpuClear16(0,param_2 + 0x24,0x50);

    *(undefined2 *)(param_2 + 0x9e) = 0;

  }

  else {

    iVar1 = WMSP_GetSystemWork();

    uVar2 = *(undefined4 *)(iVar1 + DAT_037f84d4);

    *(undefined2 *)(param_2 + 0x20) = *(undefined2 *)(*piVar3 + DAT_037f84d8);

    *(undefined2 *)(param_2 + 0x22) = 0;

    thunk_MI_DmaCopy16(uVar2,*piVar3 + DAT_037f84dc,param_2 + 0x24,0x50);

    *(undefined2 *)(param_2 + 0x9e) = 1;

  }

  *(undefined2 *)(param_2 + 0x74) = 1;

  *(undefined2 *)(param_2 + 0x76) = 1;

  if (*(short *)(*piVar3 + 0xe6) == 1) {

    *(undefined2 *)(param_2 + 0x78) = 0;

  }

  else {

    *(undefined2 *)(param_2 + 0x78) = 0x10;

  }

  *(undefined2 *)(param_2 + 0x7a) = 10;

  uStack00000002 = 0;

  thunk_MIi_CpuClear16(0,param_2 + 0x7c,8);

  thunk_MIi_CpuClear16(DAT_037f84e0 & 0xffff,param_2 + 0x84,0x18);

  *(undefined2 *)(param_2 + 0x9c) = *(undefined2 *)(*piVar3 + DAT_037f84e4);

  iVar1 = WMSP_WL_ParamSetAll(param_2);

  bVar4 = *(short *)(iVar1 + 4) == 0;

  if (!bVar4) {

    WmspError(param_1,DAT_037f84e8);

  }

  return bVar4;

}





/* WMSP_SetAllParams_part_3C @ 0x023005EC */



bool WMSP_SetAllParams_part_3C(int param_1,int param_2)



{

  undefined4 uVar1;

  int iVar2;

  int *unaff_r4;

  int unaff_r5;

  undefined4 unaff_r6;

  bool bVar3;

  undefined2 uStack00000002;

  

  if (*(int *)(param_2 + param_1) == 0) {

    *(undefined2 *)(unaff_r5 + 0x20) = 0;

    *(undefined2 *)(unaff_r5 + 0x22) = 0;

    thunk_MIi_CpuClear16(0,unaff_r5 + 0x24,0x50);

    *(undefined2 *)(unaff_r5 + 0x9e) = 0;

  }

  else {

    iVar2 = WMSP_GetSystemWork();

    uVar1 = *(undefined4 *)(iVar2 + DAT_037f84d4);

    *(undefined2 *)(unaff_r5 + 0x20) = *(undefined2 *)(*unaff_r4 + DAT_037f84d8);

    *(undefined2 *)(unaff_r5 + 0x22) = 0;

    thunk_MI_DmaCopy16(uVar1,*unaff_r4 + DAT_037f84dc,unaff_r5 + 0x24,0x50);

    *(undefined2 *)(unaff_r5 + 0x9e) = 1;

  }

  *(undefined2 *)(unaff_r5 + 0x74) = 1;

  *(undefined2 *)(unaff_r5 + 0x76) = 1;

  if (*(short *)(*unaff_r4 + 0xe6) == 1) {

    *(undefined2 *)(unaff_r5 + 0x78) = 0;

  }

  else {

    *(undefined2 *)(unaff_r5 + 0x78) = 0x10;

  }

  *(undefined2 *)(unaff_r5 + 0x7a) = 10;

  uStack00000002 = 0;

  thunk_MIi_CpuClear16(0,unaff_r5 + 0x7c,8);

  thunk_MIi_CpuClear16(DAT_037f84e0 & 0xffff,unaff_r5 + 0x84,0x18);

  *(undefined2 *)(unaff_r5 + 0x9c) = *(undefined2 *)(*unaff_r4 + DAT_037f84e4);

  iVar2 = WMSP_WL_ParamSetAll(unaff_r5);

  bVar3 = *(short *)(iVar2 + 4) == 0;

  if (!bVar3) {

    WmspError(unaff_r6,DAT_037f84e8);

  }

  return bVar3;

}





/* thunk_MIi_CpuClear16 @ 0x023006EC */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f84f0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f84f4/* 0x037FF31C = MIi_CpuClear16 */)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x023006F0 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f84f0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f84f4)();

  return;

}





/* thunk_MI_DmaCopy16 @ 0x023006F8 */



void thunk_MI_DmaCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8500. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8504/* 0x037FF245 = MI_DmaCopy16 */)();

  return;

}





/* thunk_MI_DmaCopy16 @ 0x023006FC */



void thunk_MI_DmaCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8500. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8504)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02300708 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f850c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8510/* 0x037FF31C = MIi_CpuClear16 */)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x0230070C */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f850c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8510)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02300714 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8518. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f851c/* 0x037FF31C = MIi_CpuClear16 */)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02300718 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8518. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f851c)();

  return;

}





/* WMSP_CopyParentParam @ 0x02300720 */



void WMSP_CopyParentParam(undefined2 *param_1,undefined4 *param_2)



{

  byte bVar1;

  byte bVar2;

  byte bVar3;

  

  param_1[2] = *(undefined2 *)((int)param_2 + 6);

  param_1[3] = *(undefined2 *)(param_2 + 2);

  param_1[4] = *(undefined2 *)((int)param_2 + 10);

  if (*(short *)(param_2 + 4) == 0) {

    bVar2 = 0;

  }

  else {

    bVar2 = 2;

  }

  if (*(short *)((int)param_2 + 0x12) == 0) {

    bVar3 = 0;

  }

  else {

    bVar3 = 4;

  }

  if (*(short *)(param_2 + 5) == 0) {

    bVar1 = 0;

  }

  else {

    bVar1 = 8;

  }

  *(byte *)((int)param_1 + 0xb) = bVar1 | bVar3 | *(short *)(param_2 + 3) != 0 | bVar2;

  *(char *)(param_1 + 5) = (char)*(undefined2 *)(param_2 + 1);

  *param_1 = 1;

  param_1[6] = *(undefined2 *)((int)param_2 + 0x32);

  param_1[7] = *(undefined2 *)(param_2 + 0xd);

  if (*(byte *)(param_1 + 5) != 0) {

    thunk_MI_DmaCopy16(*(undefined4 *)(DAT_037f8598 + 0xc),*param_2,param_1 + 8,

                       *(byte *)(param_1 + 5) + 1 & 0xfffffffe);

  }

  return;

}





/* WMSP_CheckMacAddress @ 0x0230079C */



undefined4 WMSP_CheckMacAddress(ushort *param_1)



{

  undefined4 uVar1;

  int iVar2;

  

  iVar2 = **(int **)(DAT_037f85fc + 0x18);

  if ((((uint)*param_1 ==

        ((int)(uint)*(ushort *)(iVar2 + 0xe0) >> 8 | (*(ushort *)(iVar2 + 0xe0) & 0xff) << 8)) &&

      ((uint)param_1[1] ==

       ((int)(uint)*(ushort *)(iVar2 + 0xe2) >> 8 | (*(ushort *)(iVar2 + 0xe2) & 0xff) << 8))) &&

     ((uint)param_1[2] ==

      ((int)(uint)*(ushort *)(iVar2 + 0xe4) >> 8 | (*(ushort *)(iVar2 + 0xe4) & 0xff) << 8))) {

    uVar1 = 1;

  }

  else {

    uVar1 = 0;

  }

  return uVar1;

}





/* WMSP_CopyMacAddressSwap @ 0x02300800 */



void WMSP_CopyMacAddressSwap(ushort *param_1,ushort *param_2)



{

  int iVar1;

  

  i = 0;

  do {

    *param_1 = *param_2 >> 8 | *param_2 << 8;

    param_1 = param_1 + 1;

    param_2 = param_2 + 1;

    i = i + 1;

  } while (i < 3);

  return;

}





/* thunk_OS_SendMessage @ 0x02300868 */



void thunk_OS_SendMessage(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8670. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8674/* 0x037FE301 = OS_SendMessage */)();

  return;

}





/* thunk_OS_SendMessage @ 0x0230086C */



void thunk_OS_SendMessage(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8670. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8674)();

  return;

}





/* WMSP_WlRequest @ 0x02300878 */



int WMSP_WlRequest(undefined4 param_1)



{

  undefined2 *puVar1;

  int local_8 [2];

  

  thunk_OS_SendMessage(DAT_037f86c0,param_1,1);

  thunk_OS_ReceiveMessage(DAT_037f86c4,local_8,1);

  if (*(short *)(local_8[0] + (uint)*(ushort *)(local_8[0] + 0xe) * 2 + 0x14) == 0xe) {

    puVar1 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

    *puVar1 = 0x80;

    puVar1[1] = 0x13;

    thunk_WMSP_ReturnResult2Wm9();

    thunk_SND_BeginSleep();

    thunk_OS_Terminate();

  }

  return local_8[0];

}





/* thunk_OS_ReceiveMessage @ 0x023008C8 */



void thunk_OS_ReceiveMessage(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f86d0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f86d4/* 0x037FE289 = OS_ReceiveMessage */)();

  return;

}





/* thunk_OS_ReceiveMessage @ 0x023008CC */



void thunk_OS_ReceiveMessage(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f86d0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f86d4)();

  return;

}





/* thunk_SND_BeginSleep @ 0x023008D8 */



void thunk_SND_BeginSleep(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f86e0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f86e4/* 0x037FF479 = SND_BeginSleep */)();

  return;

}





/* thunk_SND_BeginSleep @ 0x023008DC */



void thunk_SND_BeginSleep(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f86e0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f86e4)();

  return;

}





/* thunk_OS_Terminate @ 0x023008E8 */



void thunk_OS_Terminate(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f86f0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f86f4/* 0x037FF1D5 = OS_Terminate */)();

  return;

}





/* thunk_OS_Terminate @ 0x023008EC */



void thunk_OS_Terminate(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f86f0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f86f4)();

  return;

}





/* WMSP_GetSystemWork @ 0x023008F8 */



undefined4 WMSP_GetSystemWork(void)



{

  return DAT_037f86fc;

}





/* WM_sp_init @ 0x02300900 */



void WM_sp_init(int param_1,undefined4 *param_2)



{

  int iVar1;

  int iVar2;

  int i;

  

  iVar1 = DAT_037f87b8;

  *(undefined4 *)(DAT_037f87b8 + 0xc) = *param_2;

  *(undefined4 *)(iVar1 + 0x10) = *(undefined4 *)(param_1 + 0x24);

  *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(param_1 + 0x28);

  *(undefined4 *)(iVar1 + 0x18) = 0;

  thunk_OS_InitMessageQueue(DAT_037f87bc,DAT_037f87c0,2);

  thunk_OS_InitMessageQueue(DAT_037f87c4,DAT_037f87c8,4);

  thunk_OS_InitMessageQueue(DAT_037f87cc,DAT_037f87d0,4);

  thunk_OS_InitMessageQueue(DAT_037f87d4,DAT_037f87d8,0x20);

  *(int *)(param_1 + 0x10) = DAT_037f87bc;

  *(undefined4 *)(param_1 + 0x14) = DAT_037f87c4;

  thunk_OS_InitMutex(DAT_037f87dc);

  thunk_OS_CreateThread(DAT_037f87e4/*0x037F82F8*/,DAT_037f87e8,0,DAT_037f87dc,DAT_037f87e0,param_2[1]);

  thunk_OS_WakeupThreadDirect(DAT_037f87e4);

  thunk_OS_CreateThread(DAT_037f87f0/*0x037F8280*/,DAT_037f87f4,0,DAT_037f87f8,DAT_037f87ec,param_2[2]);

  thunk_OS_WakeupThreadDirect(DAT_037f87f0);

  iVar2 = DAT_037f87fc;

  iVar1 = DAT_037f87bc;

  i = 0;

  do {

    *(undefined1 *)(iVar1 + i + iVar2) = 0;

    i = i + 1;

  } while (i < 0x10);

  *(undefined4 *)(DAT_037f87b8 + 0x2c) = 0;

  thunk_PXI_InitFifo();

  thunk_PXI_SetFifoRecvCallback(10,DAT_037f8800);

  *(undefined4 *)(param_1 + 0x18) = 2;

  WL_InitDriver(param_1);

  return;

}





/* thunk_OS_InitMessageQueue @ 0x02300A04 */



void thunk_OS_InitMessageQueue(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f880c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8810/* 0x037FE35D = OS_InitMessageQueue */)();

  return;

}





/* thunk_OS_InitMessageQueue @ 0x02300A08 */



void thunk_OS_InitMessageQueue(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f880c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8810)();

  return;

}





/* thunk_OS_InitMutex @ 0x02300A14 */



void thunk_OS_InitMutex(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f881c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8820/* 0x037FE479 = OS_InitMutex */)();

  return;

}





/* thunk_OS_InitMutex @ 0x02300A18 */



void thunk_OS_InitMutex(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f881c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8820)();

  return;

}





/* thunk_OS_CreateThread @ 0x02300A24 */



void thunk_OS_CreateThread(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f882c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8830/* 0x037FDFCD = OS_CreateThread */)();

  return;

}





/* thunk_OS_CreateThread @ 0x02300A28 */



void thunk_OS_CreateThread(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f882c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8830)();

  return;

}





/* thunk_OS_WakeupThreadDirect @ 0x02300A34 */



void thunk_OS_WakeupThreadDirect(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f883c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8840/* 0x037FDEE1 = OS_WakeupThreadDirect */)();

  return;

}





/* thunk_OS_WakeupThreadDirect @ 0x02300A38 */



void thunk_OS_WakeupThreadDirect(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f883c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8840)();

  return;

}





/* thunk_PXI_InitFifo @ 0x02300A44 */



void thunk_PXI_InitFifo(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f884c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8850/* 0x03801E51 = PXI_InitFifo */)();

  return;

}





/* thunk_PXI_InitFifo @ 0x02300A48 */



void thunk_PXI_InitFifo(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f884c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8850)();

  return;

}





/* thunk_PXI_SetFifoRecvCallback @ 0x02300A54 */



void thunk_PXI_SetFifoRecvCallback(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f885c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8860/* 0x03801FB9 = PXI_SetFifoRecvCallback */)();

  return;

}





/* thunk_PXI_SetFifoRecvCallback @ 0x02300A58 */



void thunk_PXI_SetFifoRecvCallback(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f885c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8860)();

  return;

}





/* WmspIndicateMlmeAuthenticate @ 0x02300A64 */



void WmspIndicateMlmeAuthenticate(void)



{

  undefined2 *puVar1;

  

  puVar1 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

  *puVar1 = 0x80;

  puVar1[1] = 0;

  puVar1[2] = 0x13;

  thunk_WMSP_ReturnResult2Wm9();

  return;

}





/* WmspIndicateMlmeDeAuthenticate @ 0x02300A84 */



void WmspIndicateMlmeDeAuthenticate(int param_1)



{

  ushort uVar1;

  int iVar2;

  undefined2 *puVar3;

  short *psVar4;

  uint uVar5;

  short local_20;

  short local_1e;

  short local_1c;

  

  i = WMSP_GetSystemWork();

  psVar4 = (short *)**(undefined4 **)(i + DAT_037f8974);

  if ((*psVar4 == 7) || (*psVar4 == 9)) {

    WMSP_CopyMacAddressSwap(&local_20,param_1 + 0x10);

    uVar5 = 0;

    for (i = 0; i < 0xf; i = i + 1) {

      if (((local_20 == *(short *)((int)psVar4 + DAT_037f8978 + i * 6)) &&

          (local_1e == *(short *)((int)psVar4 + DAT_037f897c + i * 6))) &&

         (local_1c == *(short *)((int)psVar4 + DAT_037f8980 + i * 6))) {

        uVar5 = i + 1U & 0xffff;

        uVar1 = (ushort)(1 << (i + 1U & 0xff));

        *(ushort *)((int)psVar4 + DAT_037f8984) = *(ushort *)((int)psVar4 + DAT_037f8984) & ~uVar1;

        psVar4[0x45] = psVar4[0x45] & ~uVar1;

        *(undefined2 *)((int)psVar4 + DAT_037f8978 + i * 6) = 0;

        *(undefined2 *)((int)psVar4 + DAT_037f897c + i * 6) = 0;

        *(undefined2 *)((int)psVar4 + DAT_037f8980 + i * 6) = 0;

        break;

      }

    }

    if (uVar5 != 0) {

      puVar3 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

      *puVar3 = 8;

      puVar3[1] = 0;

      puVar3[4] = 9;

      puVar3[9] = *(undefined2 *)(param_1 + 0x16);

      puVar3[8] = (short)uVar5;

      WMSP_CopyMacAddressSwap(puVar3 + 5,param_1 + 0x10);

      thunk_WMSP_ReturnResult2Wm9(puVar3);

    }

  }

  else {

    puVar3 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

    *puVar3 = 0xc;

    puVar3[1] = 0;

    puVar3[4] = 9;

    puVar3[6] = *(undefined2 *)(param_1 + 0x16);

    puVar3[5] = *(undefined2 *)((int)psVar4 + DAT_037f8988);

    *(undefined2 *)((int)psVar4 + DAT_037f898c) = 0;

    *(undefined2 *)((int)psVar4 + DAT_037f8990) = 0;

    thunk_WMSP_ReturnResult2Wm9();

  }

  return;

}





/* WmspIndicateMlmeAssociate @ 0x02300B94 */



void WmspIndicateMlmeAssociate(int param_1)



{

  ushort uVar1;

  int i;

  undefined2 *puVar3;

  uint uVar4;

  

  iVar2 = WMSP_GetSystemWork();

  iVar2 = **(int **)(iVar2 + DAT_037f8a6c);

  uVar1 = *(ushort *)(param_1 + 0x16);

  uVar4 = (uint)uVar1;

  if ((uVar4 != 0) && (uVar4 < 0x10)) {

    if (*(short *)(iVar2 + 0xf4) == 0) {

      *DAT_037f8a70 = 0x22;

      thunk_MIi_CpuCopy16(param_1 + 0x10,DAT_037f8a74,6);

      iVar2 = WMSP_GetSystemWork();

      iVar2 = thunk_OS_SendMessage(iVar2 + 100,DAT_037f8a70,0);

      if (iVar2 == 0) {

        puVar3 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

        *puVar3 = 0x80;

        puVar3[1] = 8;

        puVar3[2] = 0x16;

        puVar3[3] = 0x22;

        thunk_WMSP_ReturnResult2Wm9();

      }

    }

    else {

      WMSP_CopyMacAddressSwap(iVar2 + DAT_037f8a78 + (uVar4 - 1) * 6,param_1 + 0x10);

      *(ushort *)(iVar2 + DAT_037f8a7c) =

           *(ushort *)(iVar2 + DAT_037f8a7c) | (ushort)(1 << (uVar4 & 0xff));

      thunk_MIi_CpuClear16(1,iVar2 + DAT_037f8a80 + uVar4 * 0x10,0x10);

      puVar3 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

      *puVar3 = 8;

      puVar3[1] = 0;

      puVar3[4] = 7;

      WMSP_CopyMacAddressSwap(puVar3 + 5,param_1 + 0x10);

      puVar3[8] = uVar1;

      thunk_MI_CpuCopy8(param_1 + 0x22,puVar3 + 10,0x18);

      thunk_WMSP_ReturnResult2Wm9(puVar3);

    }

  }

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02300C84 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8a88. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8a8c/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02300C88 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8a88. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8a8c)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02300C90 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8a94. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8a98/* 0x037FF31C = MIi_CpuClear16 */)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02300C94 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8a94. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8a98)();

  return;

}





/* thunk_MI_CpuCopy8 @ 0x02300C9C */



void thunk_MI_CpuCopy8(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8aa0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8aa4/* 0x037FF3E0 = MI_CpuCopy8 */)();

  return;

}





/* thunk_MI_CpuCopy8 @ 0x02300CA0 */



void thunk_MI_CpuCopy8(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8aa0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8aa4)();

  return;

}





/* WmspIndicateMlmeReAssociate @ 0x02300CA8 */



void WmspIndicateMlmeReAssociate(void)



{

  undefined2 *puVar1;

  

  puVar1 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

  *puVar1 = 0x80;

  puVar1[1] = 0;

  puVar1[2] = 0x12;

  thunk_WMSP_ReturnResult2Wm9();

  return;

}





/* WmspIndicateMlmeDisAssociate @ 0x02300CC8 */



void WmspIndicateMlmeDisAssociate(void)



{

  undefined2 *puVar1;

  

  puVar1 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

  *puVar1 = 0x80;

  puVar1[1] = 0;

  puVar1[2] = 0x11;

  thunk_WMSP_ReturnResult2Wm9();

  return;

}





/* WmspIndicateMaFatalErr @ 0x02300CE8 */



void WmspIndicateMaFatalErr(void)



{

  short sVar1;

  int iVar2;

  undefined2 *puVar3;

  int *piVar4;

  

  iVar2 = WMSP_GetSystemWork();

  piVar4 = *(int **)(iVar2 + DAT_037f8b58);

  if (*(short *)(*piVar4 + 0xde) != 1) {

    *DAT_037f8b5c = 0x24;

    sVar1 = *(short *)*piVar4;

    if ((sVar1 == 9) || (sVar1 == 7)) {

      DAT_037f8b5c[1] = DAT_037f8b60;

    }

    else if ((sVar1 == 10) || (sVar1 == 8)) {

      DAT_037f8b5c[1] = 1;

    }

    iVar2 = WMSP_GetSystemWork();

    iVar2 = thunk_OS_SendMessage(iVar2 + 100,DAT_037f8b5c,0);

    if (iVar2 == 0) {

      puVar3 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

      *puVar3 = 0x80;

      puVar3[1] = 8;

      puVar3[2] = 0x16;

      puVar3[3] = 0x24;

      thunk_WMSP_ReturnResult2Wm9();

    }

  }

  return;

}





/* WmspIndicateMaData @ 0x02300D64 */



void WmspIndicateMaData(int param_1)



{

  undefined2 uVar1;

  int iVar2;

  undefined2 *puVar3;

  int iVar4;

  

  iVar2 = WMSP_GetSystemWork();

  iVar4 = **(int **)(iVar2 + DAT_037f8c04);

  WMSP_GetSystemWork();

  WMSP_GetRssi8(*(undefined1 *)(param_1 + 0x1f));

  WMSP_AddRssiToList();

  uVar1 = WMSP_GetAverageLinkLevel();

  *(undefined2 *)(iVar4 + 0xbc) = uVar1;

  iVar2 = WMSP_CheckMacAddress(param_1 + 0x2e);

  if (iVar2 != 1) {

    *(ushort *)(iVar4 + 0xae) = *(ushort *)(iVar4 + 0xae) ^ 1;

    iVar4 = *(int *)(iVar4 + (uint)*(ushort *)(iVar4 + 0xae) * 4 + 0xb0);

    iVar2 = WMSP_GetSystemWork();

    thunk_MI_DmaCopy16(*(undefined4 *)(iVar2 + DAT_037f8c08),param_1 + 0x10,iVar4,

                       *(ushort *)(param_1 + 0x16) + 0x2d & 0xfffffffe);

    WMSP_CopyMacAddressSwap(iVar4 + 0x18,param_1 + 0x28);

    WMSP_CopyMacAddressSwap(iVar4 + 0x1e,param_1 + 0x2e);

    puVar3 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

    *puVar3 = 0x11;

    puVar3[1] = 0;

    puVar3[2] = 0xf;

    *(int *)(puVar3 + 4) = iVar4;

    thunk_WMSP_ReturnResult2Wm9();

  }

  return;

}





/* WmspIndicateMaMultiPollAck @ 0x02300E0C */



void WmspIndicateMaMultiPollAck(int param_1)



{

  ushort uVar1;

  short sVar2;

  int iVar3;

  undefined4 uVar4;

  undefined2 *puVar5;

  undefined1 uVar6;

  int iVar7;

  int local_20;

  

  iVar3 = WMSP_GetSystemWork();

  iVar3 = **(int **)(iVar3 + DAT_037f8dcc);

  local_20 = 0;

  if (*(int *)(iVar3 + 0x10) != 0) {

    if (*(short *)(param_1 + 0xe) == 0) {

      i = 1;

      uVar1 = *DAT_037f8dd4/*HW_0x048080FA*/;

      if ((uint)*DAT_037f8dd0/*HW_0x048080F8*/ < (uint)*DAT_037f8dd0) {

        uVar1 = *DAT_037f8dd4;

      }

      if ((int)((((uVar1 & 0xf) << 0xc | (int)(uint)*DAT_037f8dd0 >> 4) -

                (uint)*(ushort *)(iVar3 + 0x5a)) * 0x10000) >> 0x10 < 1) {

        return;

      }

    }

    else {

      i = 0;

    }

    uVar4 = thunk_OS_DisableInterrupts();

    if (*(short *)(iVar3 + 0x88) == 0) {

      thunk_OS_RestoreInterrupts();

    }

    else {

      *(undefined2 *)(iVar3 + 0x88) = 0;

      sVar2 = *(short *)(iVar3 + 0x94);

      thunk_OS_CancelAlarm(iVar3 + 0x5c);

      thunk_OS_RestoreInterrupts(uVar4);

      uVar6 = 1;

      if ((*(short *)(iVar3 + 0x90) != 0) &&

         ((i != 0 ||

          (((uint)*(ushort *)(param_1 + 0x3e) & 1 << (*(ushort *)(iVar3 + DAT_037f8dd8) & 0xff)) ==

           0)))) {

        uVar6 = 0;

      }

      if (*(short *)(iVar3 + 0x90) != 0) {

        *(undefined2 *)(iVar3 + 0x90) = 0;

      }

      if (*(short *)(iVar3 + 0x92) != 0) {

        *(undefined2 *)(iVar3 + 0x92) = 0;

        local_20 = WMSP_FlushSendQueue(i,uVar6);

      }

      puVar5 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

      *puVar5 = 0xe;

      if (sVar2 == 0) {

        puVar5[1] = 0xd;

      }

      else if (i == 0) {

        if (((uint)*(ushort *)(param_1 + 0x3e) & 1 << (*(ushort *)(iVar3 + DAT_037f8dd8) & 0xff)) ==

            0) {

          puVar5[1] = 0;

        }

        else {

          puVar5[1] = 0xf;

        }

      }

      else {

        puVar5[1] = 9;

      }

      puVar5[2] = 0xd;

      *(undefined4 *)(puVar5 + 4) = 0;

      if (i == 0) {

        puVar5[6] = *(undefined2 *)(param_1 + 0x1c);

        puVar5[7] = *(undefined2 *)(param_1 + 0x1e);

        WMSP_CopyMacAddressSwap(puVar5 + 8,param_1 + 0x28);

        WMSP_CopyMacAddressSwap(puVar5 + 0xb,param_1 + 0x2e);

        puVar5[0xe] = *(undefined2 *)(param_1 + 0x3a);

        puVar5[0xf] = *(undefined2 *)(param_1 + 0x3c);

        puVar5[0x10] = *(undefined2 *)(param_1 + 0x3e);

      }

      thunk_WMSP_ReturnResult2Wm9(puVar5);

      if (sVar2 != 0) {

        if ((local_20 == 1) || (*(short *)(iVar3 + 0x38) == 0)) {

          i = WMSP_GetSystemWork();

          *DAT_037f8ddc = 0x26;

          *(undefined2 *)(iVar3 + 0x38) = 0;

          *(undefined2 *)(iVar3 + 0x3a) = 0;

          *(undefined2 *)(iVar3 + 0x8c) = 0;

          iVar3 = thunk_OS_SendMessage(i + 100);

          if ((iVar3 == 0) && (*(int *)(i + DAT_037f8dcc) != 0)) {

            puVar5 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

            *puVar5 = 0x80;

            puVar5[1] = 8;

            puVar5[2] = 0x16;

            puVar5[3] = 0x26;

            thunk_WMSP_ReturnResult2Wm9();

          }

        }

        else {

          *(undefined2 *)(iVar3 + 0x38) = 0;

          *(undefined2 *)(iVar3 + 0x3a) = 1;

          *(undefined2 *)(iVar3 + 0x8c) = 0;

        }

      }

    }

  }

  return;

}





/* thunk_OS_DisableInterrupts @ 0x02300FE0 */



void thunk_OS_DisableInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8de4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8de8/* 0x037FF104 = OS_DisableInterrupts */)();

  return;

}





/* thunk_OS_DisableInterrupts @ 0x02300FE4 */



void thunk_OS_DisableInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8de4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8de8)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x02300FEC */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8df0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8df4/* 0x037FF118 = OS_RestoreInterrupts */)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x02300FF0 */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8df0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8df4)();

  return;

}





/* thunk_OS_CancelAlarm @ 0x02300FF8 */



void thunk_OS_CancelAlarm(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8e00. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8e04/* 0x037FEA5D = OS_CancelAlarm */)();

  return;

}





/* thunk_OS_CancelAlarm @ 0x02300FFC */



void thunk_OS_CancelAlarm(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8e00. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8e04)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x02301008 */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8e0c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8e10/* 0x037FF118 = OS_RestoreInterrupts */)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x0230100C */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f8e0c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f8e10)();

  return;

}





/* WmspIndicateMaMultiPoll @ 0x02301084 */



void WmspIndicateMaMultiPoll(int param_1)



{

  short sVar1;

  undefined2 uVar2;

  int iVar3;

  int iVar4;

  undefined4 uVar5;

  undefined4 uVar6;

  undefined2 *puVar7;

  int iVar8;

  bool bVar9;

  bool bVar10;

  bool bVar11;

  bool bVar12;

  

  iVar3 = WMSP_GetSystemWork();

  iVar3 = **(int **)(iVar3 + DAT_037f908c);

  WMSP_GetRssi8(*(undefined1 *)(param_1 + 0x1f));

  WMSP_AddRssiToList();

  uVar2 = WMSP_GetAverageLinkLevel();

  *(undefined2 *)(iVar3 + 0xbc) = uVar2;

  if (*(int *)(iVar3 + 0x10) != 0) {

    if (*(short *)(iVar3 + 0x3a) == 1) {

      *(undefined2 *)(iVar3 + 0x3a) = 0;

    }

    sVar1 = *(short *)(iVar3 + 0x92);

    *(ushort *)(iVar3 + 0x46) = *(ushort *)(iVar3 + 0x46) ^ 1;

    iVar8 = *(int *)(iVar3 + (uint)*(ushort *)(iVar3 + 0x46) * 4 + 0x4c);

    iVar4 = WMSP_GetSystemWork();

    thunk_MI_DmaCopy16(*(undefined4 *)(iVar4 + DAT_037f9090),param_1 + 0x10,iVar8,

                       *(undefined2 *)(iVar3 + 0x4a));

    uVar5 = thunk_OS_DisableInterrupts();

    bVar9 = *(short *)(iVar3 + 0x88) == 1;

    if (bVar9) {

      thunk_OS_CancelAlarm(iVar3 + 0x5c);

    }

    *(undefined2 *)(iVar3 + 0x88) = 1;

    *(undefined2 *)(iVar3 + 0x5a) = *(undefined2 *)(iVar8 + 10);

    bVar10 = ((uint)*(ushort *)(iVar8 + 0x2e) & 1 << (*(ushort *)(iVar3 + DAT_037f9094) & 0xff)) !=

             0;

    *(ushort *)(iVar3 + 0x94) = (ushort)bVar10;

    uVar6 = thunk__s32_div_f(DAT_037f9098 *

                               (((uint)*(ushort *)(iVar8 + 10) - (uint)*(ushort *)(iVar8 + 0xc) &

                                0xffff) + 0x60) * 0x10,0x40);

    iVar4 = thunk__s32_div_f(uVar6,DAT_037f909c);

    thunk_OS_SetAlarm(iVar3 + 0x5c,iVar4,iVar4 >> 0x1f,DAT_037f90a0,0);

    bVar11 = (*(ushort *)(param_1 + 0x18) & DAT_037f90a4) == DAT_037f90a4;

    bVar12 = (*(ushort *)(param_1 + 0x18) & DAT_037f90a8) == DAT_037f90a8;

    if (bVar11) {

      *(undefined2 *)(iVar3 + 0x8e) = 0;

    }

    *(ushort *)(iVar3 + 0x92) = (ushort)bVar11;

    *(ushort *)(iVar3 + 0x90) = (ushort)bVar12;

    thunk_OS_RestoreInterrupts(uVar5);

    if (bVar9) {

      if (sVar1 == 1) {

        WMSP_FlushSendQueue(1,0);

      }

      puVar7 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

      *puVar7 = 0xe;

      puVar7[1] = 9;

      puVar7[2] = 0xd;

      *(undefined4 *)(puVar7 + 4) = 0;

      thunk_WMSP_ReturnResult2Wm9();

    }

    WMSP_CopyMacAddressSwap(iVar8 + 0x18,param_1 + 0x28);

    WMSP_CopyMacAddressSwap(iVar8 + 0x18,param_1 + 0x2e);

    if (*(ushort *)(iVar8 + 6) < 2) {

      *(undefined2 *)(iVar8 + 6) = 0;

      *(undefined2 *)(iVar3 + 0x38) = 0;

      puVar7 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

      *puVar7 = 0xe;

      if (bVar10) {

        puVar7[1] = 0xe;

      }

      else {

        puVar7[1] = 0xd;

      }

      puVar7[2] = 0xc;

      *(int *)(puVar7 + 4) = iVar8;

      thunk_WMSP_ReturnResult2Wm9();

      thunk_WMSP_Wait4Wm9();

    }

    else {

      *(ushort *)(iVar8 + 6) = *(ushort *)(iVar8 + 6) - 2;

      *(ushort *)(iVar3 + 0x38) = (ushort)((*(ushort *)(iVar8 + 0x30) & DAT_037f90ac) != 0);

      puVar7 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

      *puVar7 = 0xe;

      if (bVar10) {

        puVar7[1] = 0;

      }

      else {

        puVar7[1] = 0xd;

      }

      puVar7[2] = 0xc;

      *(int *)(puVar7 + 4) = iVar8;

      thunk_WMSP_ReturnResult2Wm9();

      if (*(short *)(iVar8 + 6) != 0) {

        WMSP_ParsePortPacket(0,*(undefined2 *)(iVar8 + 0x30),iVar8 + 0x32,*(short *)(iVar8 + 6),iVar8);

        thunk_WMSP_Wait4Wm9();

      }

    }

  }

  return;

}





/* thunk_OS_DisableInterrupts @ 0x023012B0 */



void thunk_OS_DisableInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f90b4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f90b8/* 0x037FF104 = OS_DisableInterrupts */)();

  return;

}





/* thunk_OS_DisableInterrupts @ 0x023012B4 */



void thunk_OS_DisableInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f90b4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f90b8)();

  return;

}





/* thunk__s32_div_f @ 0x023012BC */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f90c0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f90c4/* 0x03804BA4 = _s32_div_f */)();

  return;

}





/* thunk__s32_div_f @ 0x023012C0 */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f90c0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f90c4)();

  return;

}





/* thunk__s32_div_f @ 0x023012C8 */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f90cc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f90d0/* 0x03804BA4 = _s32_div_f */)();

  return;

}





/* thunk__s32_div_f @ 0x023012CC */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f90cc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f90d0)();

  return;

}





/* thunk_OS_SetAlarm @ 0x023012D4 */



void thunk_OS_SetAlarm(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f90dc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f90e0/* 0x037FEB09 = OS_SetAlarm */)();

  return;

}





/* thunk_OS_SetAlarm @ 0x023012D8 */



void thunk_OS_SetAlarm(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f90dc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f90e0)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x023012E4 */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f90e8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f90ec/* 0x037FF118 = OS_RestoreInterrupts */)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x023012E8 */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f90e8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f90ec)();

  return;

}





/* thunk_WMSP_Wait4Wm9 @ 0x023012F0 */



void thunk_WMSP_Wait4Wm9(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f90f8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f90fc/* 0x037F83B5 = WMSP_Wait4Wm9 */)();

  return;

}





/* thunk_WMSP_Wait4Wm9 @ 0x023012F4 */



void thunk_WMSP_Wait4Wm9(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f90f8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f90fc)();

  return;

}





/* WmspSetRssi @ 0x02301300 */



void WmspSetRssi(int param_1,int param_2)



{

  uint uVar1;

  int iVar2;

  uint uVar3;

  

  WMSP_GetSystemWork();

  uVar3 = 0xff;

  if (param_2 == 0) {

    if (*(short *)(param_1 + 0x14) == 0) {

      return;

    }

    for (i = 0; i < (int)(uint)*(ushort *)(param_1 + 0x14); i = i + 1) {

      uVar1 = WMSP_GetRssi8(*(undefined1 *)

                            (param_1 + i * (uint)*(ushort *)(param_1 + 0x16) + 0x1d));

      if (uVar1 < uVar3) {

        uVar3 = uVar1;

      }

    }

  }

  else {

    uVar3 = 4;

  }

  WMSP_AddRssiToList(uVar3 & 0xff);

  return;

}





/* WmspIndicateMaMultiPollEnd @ 0x02301350 */



void WmspIndicateMaMultiPollEnd(int param_1)



{

  ushort uVar1;

  short sVar2;

  bool bVar3;

  undefined4 *puVar4;

  undefined2 uVar5;

  ushort uVar6;

  int iVar7;

  undefined2 *puVar8;

  int iVar9;

  short *psVar10;

  uint uVar11;

  ushort *puVar12;

  

  iVar7 = WMSP_GetSystemWork();

  puVar4 = DAT_037f9304;

  iVar7 = **(int **)(iVar7 + DAT_037f9300);

  bVar3 = false;

  if (*(int *)(iVar7 + 0x10) != 0) {

    if (*(short *)(param_1 + 0x12) == 0) {

      psVar10 = *(short **)(iVar7 + (uint)*(ushort *)(iVar7 + 0x46) * 4 + 0x4c);

      iVar9 = WMSP_GetSystemWork();

      thunk_MI_DmaCopy16(*(undefined4 *)(iVar9 + DAT_037f9308),param_1 + 0x10,psVar10,

                         *(undefined2 *)(iVar7 + 0x4a));

      WmspSetRssi(param_1,*psVar10,*(undefined2 *)(iVar7 + 0x96));

      uVar5 = WMSP_GetAverageLinkLevel();

      *(undefined2 *)(iVar7 + 0xbc) = uVar5;

      puVar12 = (ushort *)(psVar10 + 5);

      for (i = 0; i < (ushort)psVar10[2]; i = i + 1) {

        uVar1 = *puVar12;

        if ((1 < uVar1) && (uVar1 != DAT_037f930c)) {

          *puVar12 = uVar1 - 2;

          *(ushort *)(iVar7 + 0x8a) = *(ushort *)(iVar7 + 0x8a) | (ushort)(1 << (puVar12[2] & 0xff))

          ;

          if (*puVar12 != 0) {

            WMSP_ParsePortPacket(puVar12[2],puVar12[4],puVar12 + 5,*puVar12,psVar10);

          }

        }

        puVar12 = (ushort *)((int)puVar12 + (uint)(ushort)psVar10[3]);

      }

      WMSP_FlushSendQueue(0,*psVar10);

      if (((*psVar10 != 0) && (*(short *)(iVar7 + 0x9a) == 0)) && (*(short *)(iVar7 + 0x3c) != 0)) {

        bVar3 = true;

      }

      puVar8 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

      *puVar8 = 0xe;

      puVar8[1] = 0;

      puVar8[2] = 0xb;

      *(short **)(puVar8 + 4) = psVar10;

      thunk_WMSP_ReturnResult2Wm9();

      thunk_WMSP_Wait4Wm9();

      *(ushort *)(iVar7 + 0x46) = *(ushort *)(iVar7 + 0x46) ^ 1;

      thunk_OS_DisableInterrupts();

      if (!bVar3) {

        *(short *)(iVar7 + 0x3e) = *(short *)(iVar7 + 0x3e) + -1;

      }

      sVar2 = *(short *)(iVar7 + 0x3e);

      thunk_OS_RestoreInterrupts();

      if (sVar2 != 0) {

        uVar11 = DAT_037f930c;

        if (bVar3) {

          uVar11 = (uint)*(ushort *)(param_1 + 0x10);

        }

        iVar7 = WMSP_GetSystemWork();

        puVar4 = DAT_037f9310;

        *DAT_037f9310 = 0x25;

        puVar4[1] = uVar11;

        iVar9 = thunk_OS_SendMessage(iVar7 + 100,puVar4,0);

        if ((iVar9 == 0) && (*(int *)(iVar7 + DAT_037f9300) != 0)) {

          puVar8 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

          *puVar8 = 0x80;

          puVar8[1] = 8;

          puVar8[2] = 0x16;

          puVar8[3] = 0x25;

          thunk_WMSP_ReturnResult2Wm9();

        }

      }

    }

    else {

      *DAT_037f9304 = 0x27;

      puVar4[1] = (uint)*(ushort *)(iVar7 + 0x42);

      iVar7 = WMSP_GetSystemWork();

      iVar7 = thunk_OS_SendMessage(iVar7 + 100,DAT_037f9304,0);

      if (iVar7 == 0) {

        puVar8 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

        *puVar8 = 0x80;

        puVar8[1] = 8;

        puVar8[2] = 0x16;

        puVar8[3] = 0x27;

        thunk_WMSP_ReturnResult2Wm9();

      }

    }

  }

  return;

}





/* thunk_OS_DisableInterrupts @ 0x02301514 */



void thunk_OS_DisableInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9318. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f931c/* 0x037FF104 = OS_DisableInterrupts */)();

  return;

}





/* thunk_OS_DisableInterrupts @ 0x02301518 */



void thunk_OS_DisableInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9318. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f931c)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x02301520 */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9324. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9328/* 0x037FF118 = OS_RestoreInterrupts */)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x02301524 */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9324. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9328)();

  return;

}





/* WmspIndicateMlmeBeaconLost @ 0x0230152C */



void WmspIndicateMlmeBeaconLost(void)



{

  undefined2 *puVar1;

  

  puVar1 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

  *puVar1 = 0xc;

  puVar1[1] = 0;

  puVar1[4] = 8;

  thunk_WMSP_ReturnResult2Wm9();

  return;

}





/* WmspIndicateMlmeBeaconRecv @ 0x0230154C */



void WmspIndicateMlmeBeaconRecv(int param_1)



{

  short sVar1;

  undefined4 *puVar2;

  int iVar3;

  undefined2 *puVar4;

  short *psVar5;

  undefined4 *puVar6;

  

  iVar3 = WMSP_GetSystemWork();

  puVar2 = DAT_037f93fc;

  puVar6 = *(undefined4 **)(iVar3 + DAT_037f93f8);

  psVar5 = (short *)*puVar6;

  sVar1 = *psVar5;

  if ((sVar1 == 8) || (sVar1 == 10)) {

    if (psVar5[0x5d] == *(short *)(param_1 + 0x44)) {

      puVar4 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

      *puVar4 = 0x80;

      puVar4[1] = 0;

      puVar4[2] = 0x10;

      puVar4[3] = *(undefined2 *)(param_1 + 0x44);

      puVar4[4] = *(undefined2 *)*puVar6;

      puVar4[5] = *(undefined2 *)(param_1 + 0x16);

      if ((ushort)puVar4[5] < 0x81) {

        thunk_MI_DmaCopy16(*(undefined4 *)(iVar3 + DAT_037f9400),param_1 + 0x3c,puVar4 + 6,

                           (ushort)puVar4[5] + 1 & 0xfffffffe);

      }

      thunk_WMSP_ReturnResult2Wm9(puVar4);

    }

    else {

      *DAT_037f93fc = 0x24;

      puVar2[1] = 1;

      iVar3 = WMSP_GetSystemWork();

      iVar3 = thunk_OS_SendMessage(iVar3 + 100,DAT_037f93fc,0);

      if (iVar3 == 0) {

        puVar4 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

        *puVar4 = 0x80;

        puVar4[1] = 8;

        puVar4[2] = 0x16;

        puVar4[3] = 0x24;

        thunk_WMSP_ReturnResult2Wm9();

      }

    }

  }

  return;

}





/* WmspIndicateMlmeBeaconSend @ 0x02301604 */



void WmspIndicateMlmeBeaconSend(void)



{

  undefined2 *puVar1;

  

  puVar1 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

  *puVar1 = 8;

  puVar1[1] = 0;

  puVar1[4] = 2;

  thunk_WMSP_ReturnResult2Wm9();

  return;

}





/* WmspIndicateFuncDummy @ 0x02301624 */



void WmspIndicateFuncDummy(void)



{

  return;

}





/* WmspFreeBufOfWL @ 0x02301628 */



void WmspFreeBufOfWL(undefined4 param_1)



{

  int iVar1;

  undefined4 uVar2;

  

  iVar1 = WMSP_GetSystemWork();

  uVar2 = thunk_OS_DisableInterrupts();

  thunk_OS_FreeToHeap(*(undefined4 *)(iVar1 + DAT_037f9454),*(undefined4 *)(iVar1 + DAT_037f9458),

                     param_1);

  thunk_OS_RestoreInterrupts(uVar2);

  return;

}





/* thunk_OS_DisableInterrupts @ 0x0230165C */



void thunk_OS_DisableInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9460. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9464/* 0x037FF104 = OS_DisableInterrupts */)();

  return;

}





/* thunk_OS_DisableInterrupts @ 0x02301660 */



void thunk_OS_DisableInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9460. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9464)();

  return;

}





/* thunk_OS_FreeToHeap @ 0x02301668 */



void thunk_OS_FreeToHeap(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9470. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9474/* 0x037FE6D1 = OS_FreeToHeap */)();

  return;

}





/* thunk_OS_FreeToHeap @ 0x0230166C */



void thunk_OS_FreeToHeap(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9470. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9474)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x02301678 */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f947c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9480/* 0x037FF118 = OS_RestoreInterrupts */)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x0230167C */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f947c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9480)();

  return;

}





/* WmspIndicate @ 0x02301684 */



void WmspIndicate(int param_1)



{

  int iVar1;

  uint uVar2;

  

  iVar1 = WMSP_GetSystemWork();

  if (*(int *)(iVar1 + DAT_037f957c) == 0) {

    return;

  }

  iVar1 = WMSP_GetSystemWork();

  if (*(short *)**(undefined4 **)(iVar1 + DAT_037f957c) == 1) {

    return;

  }

  uVar2 = (uint)*(ushort *)(param_1 + 0xc);

  if (DAT_037f9580 < (int)uVar2) {

    if (DAT_037f9588 < (int)uVar2) {

      if (uVar2 == DAT_037f9590) {

        WmspIndicateMaFatalErr(param_1);

        goto LAB_037f956e;

      }

    }

    else {

      if (DAT_037f9588 <= (int)uVar2) {

        WmspIndicateMaMultiPollAck(param_1);

        goto LAB_037f956e;

      }

      if (uVar2 == DAT_037f958c) {

        WmspIndicateMaMultiPollEnd(param_1);

        goto LAB_037f956e;

      }

    }

    goto switchD_037f94c8_caseD_89;

  }

  if (DAT_037f9580 <= (int)uVar2) {

    WmspIndicateMaMultiPoll(param_1);

    goto LAB_037f956e;

  }

  if (uVar2 < 0x8e) {

    switch(uVar2) {

    case 0x84:

      WmspIndicateMlmeAuthenticate(param_1);

      break;

    case 0x85:

      WmspIndicateMlmeDeAuthenticate(param_1);

      break;

    case 0x86:

      WmspIndicateMlmeAssociate(param_1);

      break;

    case 0x87:

      WmspIndicateMlmeReAssociate(param_1);

      break;

    case 0x88:

      WmspIndicateMlmeDisAssociate(param_1);

      break;

    default:

      goto switchD_037f94c8_caseD_89;

    case 0x8b:

      WmspIndicateMlmeBeaconLost(param_1);

      break;

    case 0x8c:

      WmspIndicateMlmeBeaconSend(param_1);

      break;

    case 0x8d:

      WmspIndicateMlmeBeaconRecv(param_1);

    }

  }

  else {

    if (uVar2 == DAT_037f9584) {

      WmspIndicateMaData(param_1);

      goto LAB_037f956e;

    }

switchD_037f94c8_caseD_89:

    WmspIndicateFuncDummy(param_1);

  }

LAB_037f956e:

  WmspFreeBufOfWL(param_1);

  return;

}





/* WMSP_IndicateThread @ 0x02301794 */



void WMSP_IndicateThread(void)



{

  uint uVar1;

  int iVar2;

  uint uVar3;

  int local_18;

  

  iVar2 = WMSP_GetSystemWork();

  uVar1 = DAT_037f95ec;

  do {

    while( true ) {

      thunk_OS_ReceiveMessage(iVar2 + 0x1c,&local_18,1);

      uVar3 = *(ushort *)(local_18 + 0xc) & uVar1;

      if (((uVar3 != 0) && (uVar3 != DAT_037f95f0)) || ((*(ushort *)(local_18 + 0xc) & 0x80) == 0))

      break;

      WmspIndicate(local_18);

    }

    thunk_OS_SendMessage(iVar2 + 0x40,local_18,1);

  } while( true );

}





/* WMSP_RequestThread @ 0x023017F8 */



void WMSP_RequestThread(void)



{

  ushort uVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  ushort *local_18;

  

  iVar4 = WMSP_GetSystemWork();

  iVar3 = DAT_037f9640;

  iVar2 = DAT_037f963c;

  do {

    do {

      thunk_OS_ReceiveMessage(iVar4 + 100,&local_18,1);

      uVar1 = *local_18;

    } while (0x27 < uVar1);

    *(undefined4 *)(**(int **)(iVar4 + iVar3) + 4) = 1;

    *(ushort *)(**(int **)(iVar4 + iVar3) + 2) = uVar1;

    thunk___call_via_r1(local_18,*(undefined4 *)(iVar2 + (uint)uVar1 * 4));

    *(undefined4 *)(**(int **)(iVar4 + iVar3) + 4) = 0;

  } while( true );

}





/* thunk___call_via_r1 @ 0x02301844 */



void thunk___call_via_r1(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f964c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9650/* 0x03805089 = __call_via_r1 */)();

  return;

}





/* thunk___call_via_r1 @ 0x02301848 */



void thunk___call_via_r1(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f964c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9650)();

  return;

}





/* WMSP_WL_ParamSetGameInfo @ 0x02301980 */



undefined2 * WMSP_WL_ParamSetGameInfo(undefined2 *param_1,int param_2,undefined4 param_3)



{

  ushort uVar1;

  short sVar2;

  

  WMSP_GetSystemWork();

  *param_1 = 0;

  param_1[1] = 0;

  param_1[2] = 0;

  param_1[3] = 0;

  param_1[4] = 0;

  param_1[5] = 0;

  param_1[6] = (short)DAT_037f97d8;

  sVar2 = thunk__s32_div_f(param_2 + 1,2);

  param_1[7] = sVar2 + 1;

  param_1[8] = (short)param_2;

  thunk_MIi_CpuCopy16(param_3,param_1 + 9,param_2);

  uVar1 = param_1[7];

  param_1[uVar1 + 8] = param_1[6];

  param_1[uVar1 + 9] = 1;

  WMSP_WlRequest(param_1);

  return param_1 + uVar1 + 8;

}





/* thunk__s32_div_f @ 0x023019DC */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f97e0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f97e4/* 0x03804BA4 = _s32_div_f */)();

  return;

}





/* thunk__s32_div_f @ 0x023019E0 */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f97e0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f97e4)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x023019E8 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f97ec. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f97f0/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x023019EC */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f97ec. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f97f0)();

  return;

}





/* WMSP_WL_ParamSetAll @ 0x02301AAC */



undefined2 * WMSP_WL_ParamSetAll(undefined2 *param_1)



{

  ushort uVar1;

  

  *param_1 = 0;

  param_1[1] = 0;

  param_1[2] = 0;

  param_1[3] = 0;

  param_1[4] = 0;

  param_1[5] = 0;

  param_1[6] = (short)DAT_037f98e4;

  param_1[7] = 0x48;

  uVar1 = param_1[7];

  param_1[uVar1 + 8] = param_1[6];

  param_1[uVar1 + 9] = 1;

  WMSP_WlRequest();

  return param_1 + uVar1 + 8;

}





/* WMSP_WL_MaMp @ 0x02301AE8 */



undefined2 *

WMSP_WL_MaMp(undefined2 *param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)



{

  ushort uVar1;

  int iVar2;

  undefined4 in_stack_00000014;

  

  *param_1 = 0;

  param_1[1] = 0;

  param_1[2] = 0;

  param_1[3] = 0;

  param_1[4] = 0;

  param_1[5] = 0;

  param_1[6] = (short)DAT_037f9940;

  param_1[7] = 10;

  param_1[8] = param_2;

  param_1[9] = param_3;

  param_1[10] = param_4;

  iVar2 = DAT_037f9944;

  param_1[0xb] = *(undefined2 *)(&stack0x00000008 + DAT_037f9944);

  param_1[0xc] = *(undefined2 *)(&stack0x0000000c + iVar2);

  param_1[0xd] = *(undefined2 *)(&stack0x00000010 + iVar2);

  param_1[0xe] = *(undefined2 *)((int)&stack0x00000014 + iVar2);

  param_1[0xf] = *(undefined2 *)(&stack0x00000018 + iVar2);

  *(undefined4 *)(param_1 + 0x10) = in_stack_00000014;

  uVar1 = param_1[7];

  param_1[uVar1 + 8] = param_1[6];

  param_1[uVar1 + 9] = 1;

  WMSP_WlRequest();

  return param_1 + uVar1 + 8;

}





/* WMSP_WL_MaKeyData @ 0x02301B48 */



undefined2 *

WMSP_WL_MaKeyData(undefined2 *param_1,undefined2 param_2,undefined2 param_3,undefined4 param_4)



{

  ushort uVar1;

  

  *param_1 = 0;

  param_1[1] = 0;

  param_1[2] = 0;

  param_1[3] = 0;

  param_1[4] = 0;

  param_1[5] = 0;

  param_1[6] = (short)DAT_037f9984;

  param_1[7] = 4;

  param_1[8] = param_2;

  param_1[9] = param_3;

  *(undefined4 *)(param_1 + 10) = param_4;

  uVar1 = param_1[7];

  param_1[uVar1 + 8] = param_1[6];

  param_1[uVar1 + 9] = 1;

  WMSP_WlRequest();

  return param_1 + uVar1 + 8;

}





/* WMSP_WL_MlmeMeasureChannel @ 0x02301B88 */



undefined2 *

WMSP_WL_MlmeMeasureChannel(undefined2 *param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4,

            undefined4 param_5)



{

  ushort uVar1;

  

  *param_1 = 0;

  param_1[1] = 0;

  param_1[2] = 0;

  param_1[3] = 0;

  param_1[4] = 0;

  param_1[5] = 0;

  param_1[6] = 10;

  param_1[7] = 0xc;

  param_1[8] = 0;

  param_1[9] = param_2;

  param_1[10] = param_3;

  param_1[0xb] = param_4;

  thunk_MIi_CpuCopy16(param_5,param_1 + 0xc,0x10);

  uVar1 = param_1[7];

  param_1[uVar1 + 8] = param_1[6];

  param_1[uVar1 + 9] = 0x12;

  WMSP_WlRequest(param_1);

  return param_1 + uVar1 + 8;

}





/* thunk_MIi_CpuCopy16 @ 0x02301BDC */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f99e0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f99e4/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02301BE0 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f99e0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f99e4)();

  return;

}





/* WMSP_WL_MlmeStart @ 0x02301BE8 */



undefined2 *

WMSP_WL_MlmeStart(undefined2 *param_1,undefined2 param_2,undefined4 param_3,undefined2 param_4,

            undefined2 param_5,undefined2 param_6,undefined2 param_7,undefined2 param_8,

            ushort param_9,undefined4 param_10)



{

  ushort uVar1;

  short sVar2;

  

  *param_1 = 0;

  param_1[1] = 0;

  param_1[2] = 0;

  param_1[3] = 0;

  param_1[4] = 0;

  param_1[5] = 0;

  param_1[6] = 9;

  sVar2 = thunk__s32_div_f(param_9 + 1,2);

  param_1[7] = sVar2 + 0x17;

  param_1[8] = param_2;

  thunk_MIi_CpuCopy16(param_3,param_1 + 9,0x20);

  param_1[0x19] = param_4;

  param_1[0x1a] = param_5;

  param_1[0x1b] = param_6;

  param_1[0x1c] = param_7;

  param_1[0x1d] = param_8;

  param_1[0x1e] = param_9;

  thunk_MIi_CpuCopy16(param_10,param_1 + 0x1f);

  uVar1 = param_1[7];

  param_1[uVar1 + 8] = param_1[6];

  param_1[uVar1 + 9] = 1;

  WMSP_WlRequest(param_1);

  return param_1 + uVar1 + 8;

}





/* thunk__s32_div_f @ 0x02301C68 */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9a6c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9a70/* 0x03804BA4 = _s32_div_f */)();

  return;

}





/* thunk__s32_div_f @ 0x02301C6C */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9a6c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9a70)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02301C74 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9a78. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9a7c/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02301C78 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9a78. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9a7c)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02301C80 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9a84. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9a88/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02301C84 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9a84. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9a88)();

  return;

}





/* WMSP_WL_MlmeAssociate @ 0x02301C8C */



undefined2 *

WMSP_WL_MlmeAssociate(undefined2 *param_1,undefined4 param_2,undefined2 param_3,undefined2 param_4)



{

  ushort uVar1;

  

  *param_1 = 0;

  param_1[1] = 0;

  param_1[2] = 0;

  param_1[3] = 0;

  param_1[4] = 0;

  param_1[5] = 0;

  param_1[6] = 6;

  param_1[7] = 5;

  thunk_MIi_CpuCopy16(param_2,param_1 + 8);

  param_1[0xb] = param_3;

  param_1[0xc] = param_4;

  uVar1 = param_1[7];

  param_1[uVar1 + 8] = param_1[6];

  param_1[uVar1 + 9] = 3;

  WMSP_WlRequest(param_1);

  return param_1 + uVar1 + 8;

}





/* thunk_MIi_CpuCopy16 @ 0x02301CD8 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9adc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9ae0/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02301CDC */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9adc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9ae0)();

  return;

}





/* WMSP_WL_MlmeDeAuthenticate @ 0x02301CE4 */



undefined2 * WMSP_WL_MlmeDeAuthenticate(undefined2 *param_1,undefined4 param_2,undefined2 param_3)



{

  ushort uVar1;

  

  *param_1 = 0;

  param_1[1] = 0;

  param_1[2] = 0;

  param_1[3] = 0;

  param_1[4] = 0;

  param_1[5] = 0;

  param_1[6] = 5;

  param_1[7] = 4;

  thunk_MIi_CpuCopy16(param_2,param_1 + 8,6);

  param_1[0xb] = param_3;

  uVar1 = param_1[7];

  param_1[uVar1 + 8] = param_1[6];

  param_1[uVar1 + 9] = 4;

  WMSP_WlRequest(param_1);

  return param_1 + uVar1 + 8;

}





/* thunk_MIi_CpuCopy16 @ 0x02301D34 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9b38. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9b3c/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02301D38 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9b38. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9b3c)();

  return;

}





/* WMSP_WL_MlmeAuthenticate @ 0x02301D40 */



undefined2 *

WMSP_WL_MlmeAuthenticate(undefined2 *param_1,undefined4 param_2,undefined2 param_3,undefined2 param_4)



{

  ushort uVar1;

  

  *param_1 = 0;

  param_1[1] = 0;

  param_1[2] = 0;

  param_1[3] = 0;

  param_1[4] = 0;

  param_1[5] = 0;

  param_1[6] = 4;

  param_1[7] = 5;

  thunk_MIi_CpuCopy16(param_2,param_1 + 8,6);

  param_1[0xb] = param_3;

  param_1[0xc] = param_4;

  uVar1 = param_1[7];

  param_1[uVar1 + 8] = param_1[6];

  param_1[uVar1 + 9] = 6;

  WMSP_WlRequest(param_1);

  return param_1 + uVar1 + 8;

}





/* thunk_MIi_CpuCopy16 @ 0x02301D90 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9b94. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9b98/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02301D94 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9b94. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9b98)();

  return;

}





/* WMSP_WL_MlmeJoin @ 0x02301D9C */



undefined2 * WMSP_WL_MlmeJoin(undefined2 *param_1,undefined2 param_2,undefined4 param_3)



{

  ushort uVar1;

  

  *param_1 = 0;

  param_1[1] = 0;

  param_1[2] = 0;

  param_1[3] = 0;

  param_1[4] = 0;

  param_1[5] = 0;

  param_1[6] = 3;

  param_1[7] = 0x22;

  param_1[8] = param_2;

  param_1[9] = 0;

  thunk_MIi_CpuCopy16(param_3,param_1 + 10,0x44);

  uVar1 = param_1[7];

  param_1[uVar1 + 8] = param_1[6];

  param_1[uVar1 + 9] = 5;

  WMSP_WlRequest(param_1);

  return param_1 + uVar1 + 8;

}





/* thunk_MIi_CpuCopy16 @ 0x02301DEC */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9bf0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9bf4/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02301DF0 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9bf0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9bf4)();

  return;

}





/* WMSP_WL_MlmeScan @ 0x02301DF8 */



undefined2 *

WMSP_WL_MlmeScan(undefined2 *param_1,uint param_2,undefined4 param_3,undefined2 param_4,

            undefined4 param_5,undefined2 param_6,undefined4 param_7,undefined2 param_8)



{

  ushort uVar1;

  

  *param_1 = 0;

  param_1[1] = 0;

  param_1[2] = 0;

  param_1[3] = 0;

  param_1[4] = 0;

  param_1[5] = 0;

  param_1[6] = 2;

  param_1[7] = 0x1f;

  thunk_MIi_CpuCopy16(param_3,param_1 + 8,6);

  param_1[0xb] = param_4;

  thunk_MIi_CpuCopy16(param_5,param_1 + 0xc,0x20);

  param_1[0x1c] = param_6;

  thunk_MIi_CpuCopy16(param_7,param_1 + 0x1d,0x10);

  param_1[0x25] = param_8;

  param_1[0x26] = 0;

  uVar1 = param_1[7];

  param_1[uVar1 + 8] = param_1[6];

  param_1[uVar1 + 9] = (short)(param_2 >> 1) + -0x2c;

  WMSP_WlRequest(param_1);

  return param_1 + uVar1 + 8;

}





/* thunk_MIi_CpuCopy16 @ 0x02301E78 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9c7c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9c80/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02301E7C */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9c7c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9c80)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02301E84 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9c88. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9c8c/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02301E88 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9c88. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9c8c)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02301E90 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9c94. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9c98/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02301E94 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9c94. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9c98)();

  return;

}





/* WMSP_WL_MlmePowerManagement @ 0x02301E9C */



undefined2 *

WMSP_WL_MlmePowerManagement(undefined2 *param_1,undefined2 param_2,undefined2 param_3,undefined2 param_4)



{

  ushort uVar1;

  

  *param_1 = 0;

  param_1[1] = 0;

  param_1[2] = 0;

  param_1[3] = 0;

  param_1[4] = 0;

  param_1[5] = 0;

  param_1[6] = 1;

  param_1[7] = 3;

  param_1[8] = param_2;

  param_1[9] = param_3;

  param_1[10] = param_4;

  uVar1 = param_1[7];

  param_1[uVar1 + 8] = param_1[6];

  param_1[uVar1 + 9] = 1;

  WMSP_WlRequest();

  return param_1 + uVar1 + 8;

}





/* thunk_PM_SetLEDPattern @ 0x02301F88 */



void thunk_PM_SetLEDPattern(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9d90. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9d94/* 0x038047BD = PM_SetLEDPattern */)();

  return;

}





/* thunk_PM_SetLEDPattern @ 0x02301F8C */



void thunk_PM_SetLEDPattern(void)



{

                    /* WARNING: Could not recover jumptable at 0x037f9d90. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037f9d94)();

  return;

}





/* WmspError @ 0x02301F98 */



void WmspError(undefined2 param_1,undefined2 param_2)



{

  undefined2 *puVar1;

  

  puVar1 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

  *puVar1 = 1;

  puVar1[1] = 1;

  puVar1[2] = param_1;

  puVar1[3] = param_2;

  thunk_WMSP_ReturnResult2Wm9();

  return;

}





/* WMSP_EndMP_part_20 @ 0x02302F40 */



void WMSP_EndMP_part_20(undefined4 param_1,undefined2 *param_2)



{

  undefined2 *puVar1;

  char in_ZR;

  code *UNRECOVERED_JUMPTABLE;

  

  if (in_ZR != '\0') {

    *param_2 = 7;

  }

  puVar1 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

  *puVar1 = 0x10;

  puVar1[1] = 0;

  thunk_WMSP_ReturnResult2Wm9();

                    /* WARNING: Could not recover jumptable at 0x037fad5a. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* WmspVAlarmHook @ 0x02303338 */



void WmspVAlarmHook(void)



{

  return;

}





/* WmspFromVAlarmToWmspThread @ 0x0230333C */



void WmspFromVAlarmToWmspThread(void)



{

  undefined4 *puVar1;

  int iVar2;

  

  iVar2 = WMSP_GetSystemWork();

  puVar1 = DAT_037fb158;

  *DAT_037fb158 = 0x1c;

  thunk_OS_SendMessage(iVar2 + 100,puVar1,0);

  return;

}





/* WmspParentVAlarmMP @ 0x0230335C */



void WmspParentVAlarmMP(void)



{

  int iVar1;

  

  iVar1 = WMSP_GetSystemWork();

  if (*(int *)(**(int **)(iVar1 + DAT_037fb188) + 0x10) == 1) {

    thunk_OS_SetVAlarm(*(int **)(iVar1 + DAT_037fb188) + 0x34,0xd3,10,DAT_037fb18c,0xd3);

    WmspFromVAlarmToWmspThread();

  }

  return;

}





/* thunk_OS_SetVAlarm @ 0x02303390 */



void thunk_OS_SetVAlarm(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fb198. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fb19c/* 0x037FEF9D = OS_SetVAlarm */)();

  return;

}





/* thunk_OS_SetVAlarm @ 0x02303394 */



void thunk_OS_SetVAlarm(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fb198. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fb19c)();

  return;

}





/* WmspParentAdjustVSync @ 0x023033A0 */



void WmspParentAdjustVSync(void)



{

  int iVar1;

  int *piVar2;

  

  iVar1 = WMSP_GetSystemWork();

  piVar2 = *(int **)(iVar1 + DAT_037fb1f8);

  iVar1 = *piVar2;

  if (*(ushort *)(iVar1 + 0xdc) < 0x3c) {

    *(short *)(iVar1 + 0xdc) = *(short *)(iVar1 + 0xdc) + 1;

  }

  else {

    if (*DAT_037fb1fc/*HW_0x04000006*/ == 0xd3) {

      *DAT_037fb1fc = 0xd3;

    }

    *(undefined2 *)(*piVar2 + 0xdc) = 0;

  }

  WmspSetVTSF();

  thunk_OS_SetVAlarm(piVar2 + 0x34,DAT_037fb200,10,DAT_037fb204,DAT_037fb200);

  return;

}





/* WmspChildVAlarmMP @ 0x02303408 */



void WmspChildVAlarmMP(void)



{

  int iVar1;

  

  iVar1 = WMSP_GetSystemWork();

  if (*(int *)(**(int **)(iVar1 + DAT_037fb234) + 0x10) == 1) {

    thunk_OS_SetVAlarm(*(int **)(iVar1 + DAT_037fb234) + 0x34,200,10,DAT_037fb238,200);

    WmspFromVAlarmToWmspThread();

  }

  return;

}





/* WmspChildAdjustVSync2 @ 0x0230343C */



void WmspChildAdjustVSync2(void)



{

  int iVar1;

  int *piVar2;

  

  iVar1 = WMSP_GetSystemWork();

  piVar2 = *(int **)(iVar1 + DAT_037fb278);

  iVar1 = *piVar2;

  if (DAT_037fb27c < *(uint *)(iVar1 + 0xd8)) {

    *(undefined4 *)(iVar1 + 0x24) = 0;

  }

  WmspExpendVRemain();

  thunk_OS_SetVAlarm(piVar2 + 0x34,0xf0,10,DAT_037fb280,0xf0);

  return;

}





/* WmspChildAdjustVSync1 @ 0x02303484 */



void WmspChildAdjustVSync1(void)



{

  int iVar1;

  int *piVar2;

  

  iVar1 = WMSP_GetSystemWork();

  piVar2 = *(int **)(iVar1 + DAT_037fb2f0);

  *(uint *)(*piVar2 + 0xd0) = (uint)*DAT_037fb2f4/*0x0380FFF0*/;

  iVar1 = *piVar2;

  if (*(int *)(iVar1 + 0xd4) != *(int *)(iVar1 + 0xd0)) {

    *(int *)(iVar1 + 0xd4) = *(int *)(iVar1 + 0xd0);

    WmspCalcVRemain();

  }

  if (*(uint *)(*piVar2 + 0xd8) < 0x8d) {

    *(undefined4 *)(*piVar2 + 0x24) = 1;

    thunk_OS_SetVAlarm(piVar2 + 0x34,0xf0,10,DAT_037fb2f8,0xf0);

  }

  else {

    thunk_OS_SetVAlarm(piVar2 + 0x34,0xd2,10,DAT_037fb2f8,0xd2);

  }

  return;

}





/* WmspExpendVRemain @ 0x023034FC */



void WmspExpendVRemain(void)



{

  int iVar1;

  uint uVar2;

  int *piVar3;

  

  iVar1 = WMSP_GetSystemWork();

  piVar3 = *(int **)(iVar1 + DAT_037fb39c);

  uVar2 = *(uint *)(*piVar3 + 0xd8);

  if ((uVar2 < 0x8d) || (DAT_037fb3a0 < uVar2)) {

    if ((DAT_037fb3a0 < uVar2) && (uVar2 <= DAT_037fb3a8)) {

      *DAT_037fb3a4/*HW_0x04000006*/ = 0xd1;

      *(int *)(*piVar3 + 0xd8) = *(int *)(*piVar3 + 0xd8) + -0x82;

    }

    else if ((DAT_037fb3a8 < uVar2) && (uVar2 <= DAT_037fb3ac)) {

      *DAT_037fb3a4 = 0xd0;

      *(int *)(*piVar3 + 0xd8) = *(int *)(*piVar3 + 0xd8) + -0xc3;

    }

    else if ((DAT_037fb3ac < uVar2) && (uVar2 <= DAT_037fb3b0)) {

      *DAT_037fb3a4 = 0xca;

      *(int *)(*piVar3 + 0xd8) = *(int *)(*piVar3 + 0xd8) - DAT_037fb3b4;

    }

  }

  else {

    *DAT_037fb3a4 = 0xd2;

    *(int *)(*piVar3 + 0xd8) = *(int *)(*piVar3 + 0xd8) + -0x41;

  }

  return;

}





/* WmspCalcVRemain @ 0x023035B8 */



void WmspCalcVRemain(void)



{

  undefined2 uVar1;

  int iVar2;

  int iVar3;

  uint uVar4;

  int *piVar5;

  int iVar6;

  code *UNRECOVERED_JUMPTABLE;

  

  iVar2 = WMSP_GetSystemWork();

  piVar5 = *(int **)(iVar2 + DAT_037fb45c);

  *(int *)(*piVar5 + 0xd0) = *(int *)(*piVar5 + 0xd0) << 6;

  iVar2 = DAT_037fb474;

  uVar1 = *DAT_037fb464/*HW_0x048080FA*/;

  if (*DAT_037fb460/*HW_0x048080F8*/ < *DAT_037fb460) {

    uVar1 = *DAT_037fb464;

  }

  uVar4 = (CONCAT22(uVar1,*DAT_037fb460) & DAT_037fb46c) * 2 +

          (DAT_037fb470 - (uint)*DAT_037fb468/*HW_0x04000006*/) * 0x7f >> 1 & DAT_037fb46c;

  if (uVar4 < *(uint *)(*piVar5 + 0xd0)) {

    *(undefined4 *)(*piVar5 + 0xd8) = 0;

  }

  else {

    for (iVar6 = 1; iVar6 < 0x1e; iVar6 = iVar6 + 1) {

      iVar3 = *piVar5;

      if (uVar4 < *(uint *)(iVar3 + 0xd0)) {

        *(uint *)(iVar3 + 0xd8) = *(uint *)(iVar3 + 0xd0) - uVar4;

        if (DAT_037fb478 < *(uint *)(*piVar5 + 0xd8)) {

          *(undefined4 *)(*piVar5 + 0xd8) = 0;

        }

        break;

      }

      *(int *)(iVar3 + 0xd0) = *(int *)(iVar3 + 0xd0) + iVar2;

    }

  }

                    /* WARNING: Could not recover jumptable at 0x037fb458. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* WmspCalcVRemain_part_C @ 0x023035C4 */



void WmspCalcVRemain_part_C(undefined4 param_1,undefined4 param_2,int *param_3)



{

  undefined2 uVar1;

  int iVar2;

  int iVar3;

  uint uVar4;

  int iVar5;

  code *UNRECOVERED_JUMPTABLE;

  

  *(int *)(*param_3 + 0xd0) = *(int *)(*param_3 + 0xd0) << 6;

  iVar2 = DAT_037fb474;

  uVar1 = *DAT_037fb464;

  if (*DAT_037fb460 < *DAT_037fb460) {

    uVar1 = *DAT_037fb464;

  }

  uVar4 = (CONCAT22(uVar1,*DAT_037fb460) & DAT_037fb46c) * 2 +

          (DAT_037fb470 - (uint)*DAT_037fb468) * 0x7f >> 1 & DAT_037fb46c;

  if (uVar4 < *(uint *)(*param_3 + 0xd0)) {

    *(undefined4 *)(*param_3 + 0xd8) = 0;

  }

  else {

    for (iVar5 = 1; iVar5 < 0x1e; iVar5 = iVar5 + 1) {

      iVar3 = *param_3;

      if (uVar4 < *(uint *)(iVar3 + 0xd0)) {

        *(uint *)(iVar3 + 0xd8) = *(uint *)(iVar3 + 0xd0) - uVar4;

        if (DAT_037fb478 < *(uint *)(*param_3 + 0xd8)) {

          *(undefined4 *)(*param_3 + 0xd8) = 0;

        }

        break;

      }

      *(int *)(iVar3 + 0xd0) = *(int *)(iVar3 + 0xd0) + iVar2;

    }

  }

                    /* WARNING: Could not recover jumptable at 0x037fb458. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* WmspSetVTSF @ 0x0230367C */



void WmspSetVTSF(void)



{

  undefined2 uVar1;

  

  uVar1 = *DAT_037fb4b4/*HW_0x048080FA*/;

  if (*DAT_037fb4b0/*HW_0x048080F8*/ < *DAT_037fb4b0) {

    uVar1 = *DAT_037fb4b4;

  }

  *DAT_037fb4b8/*0x0380FFF0*/ = (short)(CONCAT22(uVar1,*DAT_037fb4b0) * 2 + (uint)*DAT_037fb4ac/*HW_0x04000006*/ * -0x7f >> 7);

  return;

}





/* WMSP_VAlarmIntr @ 0x023036BC */



void WMSP_VAlarmIntr(uint param_1)



{

  if (param_1 < 0xd4) {

    if (param_1 < 0xd2) {

      if (param_1 == 200) {

        WmspVAlarmHook();

        WmspChildAdjustVSync1();

      }

    }

    else if (param_1 == 0xd2) {

      WmspChildAdjustVSync2();

    }

    else if (param_1 == 0xd3) {

      WmspVAlarmHook();

      WmspParentAdjustVSync();

    }

  }

  else if (param_1 < 0xf1) {

    if (param_1 == 0xf0) {

      WmspChildVAlarmMP();

    }

  }

  else if (param_1 == DAT_037fb514) {

    WmspParentVAlarmMP();

  }

  return;

}





/* WMSP_SetVAlarm @ 0x02303718 */



void WMSP_SetVAlarm(void)



{

  short sVar1;

  int iVar2;

  int *piVar3;

  

  iVar2 = WMSP_GetSystemWork();

  piVar3 = *(int **)(iVar2 + DAT_037fb56c);

  sVar1 = *(short *)(*piVar3 + 0xe6);

  if (sVar1 == 1) {

    thunk_OS_SetVAlarm(piVar3 + 0x34,0xd3,10,DAT_037fb570,0xd3);

  }

  else if (sVar1 == 2) {

    *(undefined4 *)(*piVar3 + 0x24) = 0;

    thunk_OS_SetVAlarm(piVar3 + 0x34,200,10,DAT_037fb570,200);

    *(undefined4 *)(*piVar3 + 0xd8) = 0;

  }

  return;

}





/* WMSP_SetVAlarm_part_38 @ 0x02303750 */



void WMSP_SetVAlarm_part_38(int param_1,undefined4 param_2)



{

  int *unaff_r4;

  

  thunk_OS_SetVAlarm(param_1 + 0xd0,param_2,10,DAT_037fb570);

  *(undefined4 *)(*unaff_r4 + 0xd8) = 0;

  return;

}





/* WMSP_InitVAlarm @ 0x02303774 */



void WMSP_InitVAlarm(void)



{

  int iVar1;

  

  iVar1 = WMSP_GetSystemWork();

  thunk_OS_CreateVAlarm(*(int *)(iVar1 + DAT_037fb58c) + 0xd0);

  return;

}





/* thunk_OS_CreateVAlarm @ 0x02303790 */



void thunk_OS_CreateVAlarm(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fb598. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fb59c/* 0x037FEFFD = OS_CreateVAlarm */)();

  return;

}





/* thunk_OS_CreateVAlarm @ 0x02303794 */



void thunk_OS_CreateVAlarm(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fb598. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fb59c)();

  return;

}





/* WMSP_KickNextMP_Resume @ 0x023037A0 */



void WMSP_KickNextMP_Resume(int param_1)



{

  int iVar1;

  

  iVar1 = WMSP_GetSystemWork();

  if (*(short *)**(undefined4 **)(iVar1 + DAT_037fb5c4) == 9) {

    WMSP_ResumeMaMP(*(uint *)(param_1 + 4) & 0xffff);

  }

  return;

}





/* WMSP_KickNextMP_Child @ 0x023037C8 */



void WMSP_KickNextMP_Child(void)



{

  int iVar1;

  

  iVar1 = WMSP_GetSystemWork();

  if (*(short *)**(undefined4 **)(iVar1 + DAT_037fb5e8) == 10) {

    WMSP_SendMaKeyData();

  }

  return;

}





/* WMSP_KickNextMP_Child_part_14 @ 0x023037DC */



void WMSP_KickNextMP_Child_part_14(void)



{

  WMSP_SendMaKeyData();

  return;

}





/* WMSP_KickNextMP_Parent @ 0x023037EC */



void WMSP_KickNextMP_Parent(int param_1)



{

  int iVar1;

  

  iVar1 = WMSP_GetSystemWork();

  if (*(short *)**(undefined4 **)(iVar1 + DAT_037fb610) == 9) {

    WMSP_SendMaMP(*(uint *)(param_1 + 4) & 0xffff);

  }

  return;

}





/* WMSP_VAlarmSetMPData @ 0x02303814 */



void WMSP_VAlarmSetMPData(void)



{

  short sVar1;

  bool bVar2;

  int iVar3;

  short *psVar4;

  

  iVar3 = WMSP_GetSystemWork();

  psVar4 = (short *)**(undefined4 **)(iVar3 + DAT_037fb6d4);

  psVar4[0x46] = 1;

  if (*psVar4 == 9) {

    thunk_OS_DisableInterrupts();

    sVar1 = psVar4[0x1f];

    psVar4[0x1f] = psVar4[0x1f] + psVar4[0x1e];

    if (DAT_037fb6d8 < (ushort)psVar4[0x1f]) {

      psVar4[0x1f] = (short)DAT_037fb6d8;

    }

    if ((sVar1 == 0) && (psVar4[0x1f] != 0)) {

      bVar2 = true;

    }

    else {

      bVar2 = false;

    }

    thunk_OS_RestoreInterrupts();

    if (bVar2) {

      WMSP_SendMaMP(DAT_037fb6dc);

    }

    if ((psVar4[0x4b] == 1) && (psVar4[0x50] = psVar4[0x50] + -1, psVar4[0x50] == 0)) {

      psVar4[0x4f] = 1;

      psVar4[0x50] = 0x3c;

    }

  }

  else if (*psVar4 == 10) {

    bVar2 = false;

    thunk_OS_DisableInterrupts();

    if ((psVar4[0x1d] == 1) && (*(int *)((int)psVar4 + DAT_037fb6e0) != 1)) {

      bVar2 = true;

      psVar4[0x1d] = 0;

    }

    thunk_OS_RestoreInterrupts();

    if (bVar2) {

      WMSP_SendMaKeyData();

    }

  }

  return;

}





/* WMSP_VAlarmSetMPData_part_34 @ 0x02303848 */



void WMSP_VAlarmSetMPData_part_34(undefined4 param_1,int param_2)



{

  bool bVar1;

  int unaff_r5;

  

  if (DAT_037fb6d8 < *(ushort *)(unaff_r5 + 0x3e)) {

    *(short *)(unaff_r5 + 0x3e) = (short)DAT_037fb6d8;

  }

  if ((param_2 == 0) || (*(short *)(unaff_r5 + 0x3e) == 0)) {

    bVar1 = false;

  }

  else {

    bVar1 = true;

  }

  thunk_OS_RestoreInterrupts();

  if (bVar1) {

    WMSP_SendMaMP(DAT_037fb6dc);

  }

  if ((*(short *)(unaff_r5 + 0x96) == 1) &&

     (*(short *)(unaff_r5 + 0xa0) = *(short *)(unaff_r5 + 0xa0) + -1,

     *(short *)(unaff_r5 + 0xa0) == 0)) {

    *(undefined2 *)(unaff_r5 + 0x9e) = 1;

    *(undefined2 *)(unaff_r5 + 0xa0) = 0x3c;

  }

  return;

}





/* thunk_OS_DisableInterrupts @ 0x023038E4 */



void thunk_OS_DisableInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fb6e8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fb6ec/* 0x037FF104 = OS_DisableInterrupts */)();

  return;

}





/* thunk_OS_DisableInterrupts @ 0x023038E8 */



void thunk_OS_DisableInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fb6e8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fb6ec)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x023038F0 */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fb6f4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fb6f8/* 0x037FF118 = OS_RestoreInterrupts */)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x023038F4 */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fb6f4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fb6f8)();

  return;

}





/* thunk_OS_DisableInterrupts @ 0x023038FC */



void thunk_OS_DisableInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fb700. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fb704/* 0x037FF104 = OS_DisableInterrupts */)();

  return;

}





/* thunk_OS_DisableInterrupts @ 0x02303900 */



void thunk_OS_DisableInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fb700. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fb704)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x02303908 */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fb70c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fb710/* 0x037FF118 = OS_RestoreInterrupts */)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x0230390C */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fb70c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fb710)();

  return;

}





/* WmspGetTmptt @ 0x02303914 */



void WmspGetTmptt(int param_1,int param_2,uint param_3)



{

  int iVar1;

  int iVar2;

  uint uVar3;

  uint i;

  code *UNRECOVERED_JUMPTABLE;

  

  i = 0;

  uVar3 = 0;

  do {

    if ((param_3 & 1 << (uVar3 & 0xff)) != 0) {

      i = i + 1 & 0xffff;

    }

    i = i + 1;

  } while ((int)i < 0x10);

  iVar1 = i * param_2 + DAT_037fb77c;

  iVar2 = DAT_037fb784 - (uint)*DAT_037fb780/*HW_0x04000006*/;

  if (iVar2 < 0) {

    iVar2 = iVar2 + DAT_037fb788;

  }

  i = thunk__s32_div_f(iVar2 * 0x7f,0x14);

  if (i * 10 < (uint)((param_1 + 0x22) * 4 + 0x60 + iVar1)) {

    i = 0;

  }

                    /* WARNING: Could not recover jumptable at 0x037fb77a. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)(i & 0xffff);

  return;

}





/* WmspGetTmptt_part_40 @ 0x02303954 */



void WmspGetTmptt_part_40(int param_1)



{

  uint uVar1;

  uint unaff_r4;

  char in_NG;

  char in_OV;

  code *UNRECOVERED_JUMPTABLE;

  

  if (in_NG != in_OV) {

    param_1 = param_1 + DAT_037fb788;

  }

  uVar1 = thunk__s32_div_f(param_1 * 0x7f,0x14);

  if (uVar1 * 10 < unaff_r4) {

    uVar1 = 0;

  }

                    /* WARNING: Could not recover jumptable at 0x037fb77a. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)(uVar1 & 0xffff);

  return;

}





/* thunk__s32_div_f @ 0x0230398C */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fb790. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fb794/* 0x03804BA4 = _s32_div_f */)();

  return;

}





/* thunk__s32_div_f @ 0x02303990 */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fb790. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fb794)();

  return;

}





/* WMSP_ParsePortPacket @ 0x02303998 */



void WMSP_ParsePortPacket(uint param_1,undefined4 param_2,ushort *param_3,uint param_4,undefined4 param_5)



{

  ushort uVar1;

  ushort uVar2;

  bool bVar3;

  int iVar4;

  int iVar5;

  int iVar6;

  undefined2 *puVar7;

  uint uVar8;

  uint uVar10;

  ushort *puVar11;

  int iVar12;

  ushort uVar13;

  int iVar14;

  bool bVar15;

  bool bVar16;

  ushort *local_54;

  undefined4 local_c;

  ushort *puStack_8;

  uint uStack_4;

  ushort *puVar9;

  

  local_c = param_2;

  puStack_8 = param_3;

  uStack_4 = param_4;

  iVar4 = WMSP_GetSystemWork();

  iVar4 = **(int **)(iVar4 + DAT_037fb918);

  if (((((param_4 != 0) && (param_4 <= *(ushort *)(iVar4 + DAT_037fb91c))) &&

       (param_1 != *(ushort *)(iVar4 + DAT_037fb920))) &&

      ((param_1 < 0x10 && (bVar3 = true, (param_4 & 1) == 0)))) && (0 < (int)param_4)) {

    iVar5 = iVar4 + DAT_037fb924 + param_1 * 0x10;

    local_54 = param_3;

    do {

      uVar13 = (ushort)DAT_037fb928;

      if (bVar3) {

        bVar3 = false;

        puVar9 = (ushort *)&local_c;

      }

      else {

        param_4 = param_4 - 2;

        puVar9 = local_54;

        local_54 = local_54 + 1;

      }

      uVar1 = *puVar9;

      uVar8 = (uint)uVar1;

      iVar14 = (uVar8 & 0xff) * 2;

      bVar15 = (uVar8 & DAT_037fb92c) == 0;

      bVar16 = (uVar8 & DAT_037fb930) == 0;

      if (bVar15) {

        iVar12 = 0;

      }

      else {

        iVar12 = 2;

      }

      if (bVar16) {

        iVar6 = 0;

      }

      else {

        iVar6 = 2;

      }

      iVar12 = iVar14 + iVar6 + iVar12;

      param_4 = param_4 - iVar12;

      if ((int)param_4 < 0) {

        return;

      }

      uVar10 = uVar8 & DAT_037fb934;

      puVar9 = local_54 + (uVar8 & 0xff);

      if (bVar16) {

LAB_037fb8ba:

        if (((bVar15) || (((uint)*puVar9 & 1 << (*(ushort *)(iVar4 + DAT_037fb920) & 0xff)) != 0))

           && ((uVar1 & 0xff) != 0)) {

          puVar7 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

          *puVar7 = 0x82;

          puVar7[1] = 0;

          puVar7[2] = 0x15;

          puVar7[3] = (short)(uVar10 >> 8);

          *(undefined4 *)(puVar7 + 4) = param_5;

          *(ushort **)(puVar7 + 6) = local_54;

          puVar7[8] = (short)iVar14;

          puVar7[9] = (short)param_1;

          puVar7[0x10] = *(undefined2 *)(iVar4 + DAT_037fb920);

          puVar7[0xd] = uVar13;

          thunk_WMSP_ReturnResult2Wm9();

        }

      }

      else {

        iVar6 = ((uVar10 << 8) >> 0x10 & 7) * 2;

        puVar11 = (ushort *)(iVar5 + iVar6);

        uVar2 = *(ushort *)(iVar5 + iVar6);

        uVar13 = *puVar9;

        uVar8 = (uint)uVar13;

        puVar9 = puVar9 + 1;

        if ((uVar2 & 1) != 0) {

          *puVar11 = uVar13 << 1;

          goto LAB_037fb8ba;

        }

        uVar13 = (ushort)((uVar8 << 0x11) >> 0x10);

        if (0x7f < ((uint)uVar2 - ((uVar8 << 0x11) >> 0x10) & 0xffff)) {

          *puVar11 = uVar13;

          goto LAB_037fb8ba;

        }

      }

      local_54 = (ushort *)((int)local_54 + iVar12);

    } while (0 < (int)param_4);

  }

  return;

}





/* WMSP_FlushSendQueue @ 0x02303B38 */



undefined4 WMSP_FlushSendQueue(int param_1,ushort param_2)



{

  ushort uVar1;

  bool bVar2;

  uint uVar3;

  uint uVar4;

  int iVar5;

  uint uVar6;

  ushort uVar7;

  int iVar8;

  short *psVar9;

  undefined2 *puVar10;

  ushort uVar11;

  ushort *puVar12;

  ushort *puVar13;

  int local_38;

  undefined4 local_34;

  uint local_30;

  uint local_2c;

  short *local_28;

  

  iVar8 = WMSP_GetSystemWork();

  iVar5 = DAT_037fbb50;

  psVar9 = (short *)**(undefined4 **)(iVar8 + DAT_037fbb4c);

  local_34 = 0;

  if (*psVar9 == 9) {

    bVar2 = true;

  }

  else {

    if (*psVar9 != 10) {

      return 0;

    }

    bVar2 = false;

  }

  thunk_OS_LockMutex((int)psVar9 + DAT_037fbb54);

  uVar6 = DAT_037fbb60;

  if (*(int *)((int)psVar9 + DAT_037fbb58) == 0) {

    thunk_OS_UnlockMutex((int)psVar9 + DAT_037fbb54);

    return 0;

  }

  if (bVar2) {

    uVar11 = psVar9[0x45];

  }

  else {

    uVar11 = 1;

  }

  local_38 = 0;

  puVar13 = (ushort *)((int)psVar9 + DAT_037fbb5c);

  local_28 = psVar9;

  do {

    local_2c._0_2_ = (ushort)uVar6;

    uVar7 = (ushort)local_2c;

    uVar1 = *puVar13;

    uVar3 = uVar6;

    uVar4 = uVar6;

    while (local_30 = (uint)uVar1, local_30 != uVar6) {

      puVar12 = (ushort *)((int)psVar9 + local_30 * 0x18 + iVar5);

      if ((((puVar12[2] & uVar11) == 0) || ((param_1 == 0 && ((param_2 & puVar12[2]) == 0)))) ||

         (((puVar12[1] & 8) == 0 && (puVar12[5] == 0)))) {

        puVar10 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

        *puVar10 = 0x81;

        if ((puVar12[2] & uVar11) == 0) {

          puVar10[1] = 0;

          puVar12[2] = 0;

        }

        else if ((param_1 == 0) && ((param_2 & puVar12[2]) == 0)) {

          puVar10[1] = 0;

        }

        else {

          if (param_1 == 0) {

            puVar12[2] = puVar12[2] & param_2 & uVar11;

          }

          puVar10[1] = 0xf;

        }

        puVar10[4] = 0x14;

        puVar10[5] = puVar12[1];

        puVar10[6] = puVar12[2];

        puVar10[7] = puVar12[3];

        *(undefined4 *)(puVar10 + 8) = *(undefined4 *)(puVar12 + 6);

        *(undefined4 *)(puVar10 + 10) = *(undefined4 *)(puVar12 + 8);

        *(undefined4 *)(puVar10 + 0xc) = *(undefined4 *)(puVar12 + 10);

        puVar10[0xe] = puVar12[4];

        thunk_WMSP_ReturnResult2Wm9(puVar10);

        if (*puVar12 == uVar6) {

          puVar13[1] = uVar7;

        }

        *puVar13 = *puVar12;

        *puVar12 = uVar7;

        if (*(ushort *)((int)psVar9 + DAT_037fbb64) == uVar6) {

          *(ushort *)((int)psVar9 + DAT_037fbb68) = uVar1;

        }

        else {

          *(ushort *)((int)psVar9 + (uint)*(ushort *)((int)psVar9 + DAT_037fbb64) * 0x18 + iVar5) =

               uVar1;

        }

        *(ushort *)((int)psVar9 + DAT_037fbb64) = uVar1;

        local_30 = uVar3;

        local_2c = uVar4;

      }

      else {

        local_34 = 1;

        if (puVar12[5] != 0) {

          puVar12[5] = puVar12[5] - 1;

        }

        if (param_1 == 0) {

          puVar12[2] = puVar12[2] & param_2;

        }

        if (*puVar12 == uVar6) {

          puVar13[1] = uVar7;

        }

        *puVar13 = *puVar12;

        *puVar12 = uVar7;

        local_2c = local_30;

        if (uVar3 != uVar6) {

          *(ushort *)((int)psVar9 + uVar3 * 0x18 + iVar5) = uVar1;

          local_2c = uVar4;

        }

      }

      uVar3 = local_30;

      uVar4 = local_2c;

      uVar1 = *puVar13;

    }

    if (uVar3 != uVar6) {

      *(undefined2 *)((int)psVar9 + uVar3 * 0x18 + iVar5) =

           *(undefined2 *)((int)local_28 + DAT_037fbb6c);

      if (*(ushort *)((int)local_28 + DAT_037fbb70) == uVar6) {

        *(short *)((int)local_28 + DAT_037fbb70) = (short)uVar3;

      }

      *(ushort *)((int)local_28 + DAT_037fbb6c) = (ushort)local_2c;

    }

    puVar13 = puVar13 + 2;

    local_28 = local_28 + 2;

    local_38 = local_38 + 1;

  } while (local_38 < 4);

  *(undefined4 *)((int)psVar9 + DAT_037fbb58) = 0;

  thunk_OS_UnlockMutex((int)psVar9 + DAT_037fbb54);

  return local_34;

}





/* thunk_OS_LockMutex @ 0x02303D74 */



void thunk_OS_LockMutex(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fbb7c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fbb80/* 0x037FE425 = OS_LockMutex */)();

  return;

}





/* thunk_OS_LockMutex @ 0x02303D78 */



void thunk_OS_LockMutex(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fbb7c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fbb80)();

  return;

}





/* thunk_OS_UnlockMutex @ 0x02303D84 */



void thunk_OS_UnlockMutex(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fbb8c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fbb90/* 0x037FE3E1 = OS_UnlockMutex */)();

  return;

}





/* thunk_OS_UnlockMutex @ 0x02303D88 */



void thunk_OS_UnlockMutex(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fbb8c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fbb90)();

  return;

}





/* WMSP_PutSendQueue @ 0x02303D94 */



undefined4

WMSP_PutSendQueue(int param_1,ushort param_2,undefined2 param_3,undefined4 param_4,ushort param_5,

            undefined4 param_6,undefined4 param_7)



{

  ushort uVar1;

  undefined2 uVar2;

  int iVar3;

  uint uVar4;

  int iVar5;

  undefined2 *puVar6;

  ushort *puVar7;

  int iVar8;

  

  iVar3 = WMSP_GetSystemWork();

  iVar3 = **(int **)(iVar3 + DAT_037fbc7c);

  iVar8 = iVar3 + DAT_037fbc80;

  puVar7 = (ushort *)(iVar3 + DAT_037fbc84 + param_1 * 4);

  if (param_5 == 0) {

    return 6;

  }

  if ((param_2 & 8) == 0) {

    iVar5 = 0;

  }

  else {

    iVar5 = 2;

  }

  if ((uint)*(ushort *)(iVar3 + DAT_037fbc88) < (uint)param_5 + iVar5) {

    return 6;

  }

  thunk_OS_LockMutex(iVar3 + DAT_037fbc8c);

  uVar1 = *(ushort *)(iVar3 + DAT_037fbc90);

  uVar4 = (uint)uVar1;

  if (uVar4 == DAT_037fbc94) {

    thunk_OS_UnlockMutex(iVar3 + DAT_037fbc8c);

    return 10;

  }

  puVar6 = (undefined2 *)(iVar8 + uVar4 * 0x18);

  *(ushort *)(iVar3 + DAT_037fbc90) = *(ushort *)(iVar8 + uVar4 * 0x18);

  if (*(ushort *)(iVar3 + DAT_037fbc98) == uVar4) {

    *(ushort *)(iVar3 + DAT_037fbc98) = (ushort)DAT_037fbc94;

  }

  puVar6[1] = param_2;

  puVar6[2] = param_3;

  *(undefined4 *)(puVar6 + 6) = param_4;

  puVar6[3] = param_5;

  *(undefined4 *)(puVar6 + 8) = param_6;

  *(undefined4 *)(puVar6 + 10) = param_7;

  uVar4 = DAT_037fbc94;

  uVar2 = (undefined2)DAT_037fbc94;

  *puVar6 = uVar2;

  puVar6[4] = uVar2;

  puVar6[5] = *(undefined2 *)(iVar3 + 0x9c);

  if (puVar7[1] == uVar4) {

    *puVar7 = uVar1;

  }

  else {

    *(ushort *)(iVar8 + (uint)puVar7[1] * 0x18) = uVar1;

  }

  puVar7[1] = uVar1;

  thunk_OS_UnlockMutex(iVar3 + DAT_037fbc8c);

  return 2;

}





/* WmspMakePortPacket @ 0x02303E9C */



undefined4

WmspMakePortPacket(uint param_1,int param_2,ushort *param_3,ushort *param_4,ushort *param_5,

            undefined2 *param_6)



{

  undefined2 uVar1;

  bool bVar2;

  bool bVar3;

  bool bVar4;

  int iVar5;

  ushort uVar6;

  int iVar7;

  short *psVar8;

  uint uVar9;

  uint uVar10;

  uint uVar11;

  int iVar12;

  int iVar13;

  ushort uVar14;

  ushort *puVar15;

  undefined2 *puVar16;

  int iVar17;

  uint uVar18;

  ushort *puVar19;

  uint uVar20;

  ushort *puVar21;

  bool bVar22;

  ushort *local_80;

  uint local_6c;

  uint local_58;

  uint local_50;

  ushort *local_44;

  uint local_40;

  int local_28;

  int local_24;

  int local_20;

  

  iVar7 = WMSP_GetSystemWork();

  psVar8 = (short *)**(undefined4 **)(iVar7 + DAT_037fbff8);

  if (*psVar8 == 9) {

    bVar2 = true;

  }

  else {

    if (*psVar8 != 10) {

      return 1;

    }

    bVar2 = false;

  }

  uVar6 = 0;

  *param_3 = 0;

  *param_5 = 0;

  *param_6 = 0;

  local_58 = 0;

  if (bVar2) {

    uVar9 = (uint)(ushort)psVar8[0x45];

  }

  else {

    uVar9 = 1;

  }

  if (param_2 < 0) {

    return 1;

  }

  local_6c = 0;

  bVar3 = true;

  thunk_OS_LockMutex((int)psVar8 + DAT_037fbffc);

  if (*(int *)((int)psVar8 + DAT_037fc000) == 1) {

    thunk_OS_UnlockMutex((int)psVar8 + DAT_037fbffc);

    return 1;

  }

  *(int *)((int)psVar8 + DAT_037fc000) = 1;

  iVar5 = DAT_037fc004;

  local_50 = 0;

  local_28 = 0;

  local_24 = 0;

  local_20 = 0;

  local_80 = param_3;

  while ((local_50 < 4 && (2 < param_2))) {

    iVar12 = local_50 * 4;

    puVar15 = (ushort *)((int)psVar8 + iVar12 + DAT_037fc008);

    puVar16 = (undefined2 *)((int)psVar8 + iVar12 + DAT_037fc00c);

    local_40 = DAT_037fc010;

    uVar10 = (uint)*(ushort *)((int)psVar8 + iVar12 + DAT_037fc008);

    local_44 = puVar15;

    while ((uVar20 = uVar10, uVar20 != DAT_037fc010 && (2 < param_2))) {

      puVar19 = (ushort *)((int)psVar8 + uVar20 * 0x18 + iVar5);

      uVar10 = 1 << (puVar19[1] & 0xff) & 0xffff;

      if ((local_6c & uVar10) == 0) {

        local_6c = local_6c | uVar10;

        uVar18 = puVar19[2] & uVar9;

        if ((!bVar2) || ((uVar18 & ~(uVar9 & param_1) & 0xfffffffe) == 0)) {

          bVar22 = (puVar19[1] & 8) != 0;

          if ((bVar2) && ((puVar19[2] | 1) != DAT_037fc010)) {

            bVar4 = true;

          }

          else {

            bVar4 = false;

          }

          if ((puVar19[3] & 1) == 1) {

            puVar19[3] = puVar19[3] + 1;

          }

          iVar12 = local_28;

          if (bVar22) {

            iVar12 = 2;

          }

          iVar13 = local_24;

          if (!bVar3) {

            iVar13 = 2;

          }

          iVar17 = local_20;

          if (bVar4) {

            iVar17 = 2;

          }

          if ((int)(iVar17 + (uint)puVar19[3] + iVar13 + iVar12) <= param_2) {

            puVar21 = param_4;

            if (!bVar3) {

              *param_4 = 0;

              puVar21 = param_4 + 1;

              local_58 = local_58 + 2 & 0xffff;

              param_2 = param_2 + -2;

              local_80 = param_4;

            }

            *local_80 = *local_80 | puVar19[1] << 8 & (ushort)DAT_037fc014 | puVar19[3] >> 1 & 0xff;

            thunk_MI_DmaCopy16(*(undefined4 *)(iVar7 + DAT_037fc018),*(undefined4 *)(puVar19 + 6),

                               puVar21,puVar19[3]);

            uVar11 = (uint)puVar19[3];

            param_4 = (ushort *)((int)puVar21 + (uVar11 & 0xfffffffe));

            local_58 = local_58 + uVar11 & 0xffff;

            param_2 = param_2 - uVar11;

            if (bVar22) {

              if ((puVar19[4] & 1) == 0) {

                uVar14 = (ushort)((int)(uint)puVar19[4] >> 1) & (ushort)DAT_037fc024;

              }

              else {

                iVar12 = (puVar19[1] & 7) * 2 + (uint)*(ushort *)((int)psVar8 + DAT_037fc01c) * 0x10

                ;

                uVar14 = *(ushort *)((int)psVar8 + DAT_037fc020 + iVar12);

                *(ushort *)((int)psVar8 + DAT_037fc020 + iVar12) = uVar14 + 1;

                puVar19[4] = uVar14 << 1;

              }

              *param_4 = uVar14;

              param_4 = param_4 + 1;

              local_58 = local_58 + 2 & 0xffff;

              param_2 = param_2 + -2;

            }

            if (bVar4) {

              *local_80 = *local_80 | (ushort)DAT_037fc028;

              *param_4 = (ushort)uVar18;

              param_4 = param_4 + 1;

              local_58 = local_58 + 2 & 0xffff;

              param_2 = param_2 + -2;

            }

            if (bVar3) {

              bVar3 = false;

            }

            if (puVar15[1] == uVar20) {

              puVar15[1] = (ushort)local_40;

            }

            *local_44 = *puVar19;

            *puVar19 = (ushort)DAT_037fc010;

            uVar1 = (undefined2)uVar20;

            if ((ushort)puVar16[1] == DAT_037fc010) {

              *puVar16 = uVar1;

            }

            else {

              *(undefined2 *)((int)psVar8 + (uint)(ushort)puVar16[1] * 0x18 + iVar5) = uVar1;

            }

            puVar16[1] = uVar1;

            local_6c = local_6c & ~uVar10;

            uVar6 = uVar6 | puVar19[2];

            uVar20 = local_40;

            if (psVar8[0x4c] == 1) goto LAB_037fbfd8;

          }

        }

      }

      local_40 = uVar20;

      if (uVar20 == DAT_037fc010) {

        uVar10 = (uint)*puVar15;

        local_44 = puVar15;

      }

      else {

        uVar10 = (uint)*(ushort *)((int)psVar8 + uVar20 * 0x18 + iVar5);

        local_44 = (ushort *)((int)psVar8 + uVar20 * 0x18 + iVar5);

      }

    }

    local_50 = local_50 + 1 & 0xffff;

  }

LAB_037fbfd8:

  *param_5 = uVar6;

  *param_6 = (undefined2)local_58;

  thunk_OS_UnlockMutex((int)psVar8 + DAT_037fbffc);

  return 0;

}





/* WMSP_ResumeMaMP @ 0x0230422C */



void WMSP_ResumeMaMP(undefined4 param_1)



{

  int iVar1;

  undefined1 auStack_208 [512];

  

  iVar1 = WMSP_GetSystemWork();

  WMSP_WL_MaMp(auStack_208,DAT_037fc070,0,0,param_1,0,*DAT_037fc068/*HW_0x048080F8*/,0,

               *(undefined2 *)(**(int **)(iVar1 + DAT_037fc06c) + 0x44),0);

  return;

}





/* WMSP_SendMaMP @ 0x02304274 */



void WMSP_SendMaMP(uint param_1)



{

  uint uVar1;

  short sVar2;

  int iVar3;

  int iVar4;

  undefined4 uVar5;

  undefined2 uVar6;

  undefined4 uVar7;

  bool bVar8;

  ushort local_21c;

  undefined2 local_21a;

  ushort local_218 [2];

  undefined1 auStack_214 [512];

  

  iVar3 = WMSP_GetSystemWork();

  uVar1 = DAT_037fc188;

  iVar3 = **(int **)(iVar3 + DAT_037fc180);

  uVar7 = *(undefined4 *)(iVar3 + 0x54);

  uVar6 = *(undefined2 *)(iVar3 + DAT_037fc184);

  if (*(short *)(iVar3 + 0x8c) == 1) {

    *(undefined2 *)(iVar3 + 0x8c) = 0;

    param_1 = uVar1;

  }

  uVar1 = DAT_037fc188;

  bVar8 = *(short *)(iVar3 + 0x9e) == 1;

  if (bVar8) {

    uVar6 = 0;

    *(undefined2 *)(iVar3 + 0x9e) = 0;

    param_1 = uVar1;

  }

  iVar4 = WmspMakePortPacket(param_1,uVar6,local_218,uVar7,&local_21c,&local_21a);

  if (iVar4 != 1) {

    sVar2 = *(short *)(iVar3 + DAT_037fc18c) + 2;

    uVar6 = *DAT_037fc190/*HW_0x048080F8*/;

    if (*(short *)(iVar3 + 0x3e) == 1) {

      uVar5 = WmspGetTmptt(local_21a,sVar2,param_1);

      local_218[0] = local_218[0] | (ushort)DAT_037fc194;

    }

    else {

      uVar5 = 0;

    }

    if (*(short *)(iVar3 + 0x96) == 1) {

      if (bVar8) {

        param_1 = (uint)*(ushort *)(iVar3 + DAT_037fc198);

        uVar5 = 0;

        sVar2 = 0;

        *(short *)(iVar3 + 0x3e) = *(short *)(iVar3 + 0x3e) + 1;

        local_218[0] = local_218[0] & (ushort)DAT_037fc19c;

      }

      else {

        param_1 = (uint)(local_21c & *(ushort *)(iVar3 + DAT_037fc198));

      }

    }

    else {

      param_1 = param_1 & *(ushort *)(iVar3 + DAT_037fc198);

    }

    WMSP_WL_MaMp(auStack_214,0,0,sVar2,param_1,uVar5,uVar6,local_21a,local_218[0],uVar7);

    *(short *)(iVar3 + 0x42) = (short)param_1;

    *(ushort *)(iVar3 + 0x44) = local_218[0];

  }

  return;

}





/* WMSP_SendMaKeyData @ 0x023043A0 */



void WMSP_SendMaKeyData(void)



{

  int iVar1;

  undefined4 uVar2;

  int iVar3;

  undefined1 auStack_218 [2];

  undefined2 local_216;

  ushort local_214 [2];

  undefined1 auStack_210 [516];

  

  iVar1 = WMSP_GetSystemWork();

  iVar3 = **(int **)(iVar1 + DAT_037fc204);

  uVar2 = *(undefined4 *)(iVar3 + 0x54);

  iVar1 = WmspMakePortPacket(1,*(undefined2 *)(iVar3 + DAT_037fc208),local_214,uVar2,auStack_218,

                       &local_216);

  if (iVar1 == 0) {

    if (*(int *)(iVar3 + 0x24) == 1) {

      local_214[0] = local_214[0] | (ushort)DAT_037fc20c;

    }

    iVar1 = WMSP_WL_MaKeyData(auStack_210,local_216,local_214[0],uVar2);

    if (*(short *)(iVar1 + 4) == 0) {

      *(undefined2 *)(iVar3 + 0x8e) = 1;

    }

  }

  return;

}





/* WMSP_InitSendQueue @ 0x02304410 */



void WMSP_InitSendQueue(void)



{

  undefined2 uVar1;

  undefined2 uVar2;

  int iVar3;

  int iVar4;

  int iVar5;

  int iVar6;

  uint uVar7;

  uint uVar8;

  int iVar9;

  int iVar10;

  

  iVar6 = WMSP_GetSystemWork();

  iVar9 = **(int **)(iVar6 + DAT_037fc298);

  thunk_OS_LockMutex(iVar9 + DAT_037fc29c);

  thunk_MIi_CpuClear16(0,iVar9 + DAT_037fc2a0,DAT_037fc2a4);

  iVar6 = DAT_037fc2a0;

  i = 0;

  do {

    uVar8 = i + 1 & 0xffff;

    uVar1 = (undefined2)(i + 1);

    *(undefined2 *)(iVar9 + i * 0x18 + iVar6) = uVar1;

    i = uVar8;

  } while (uVar8 < 0x3f);

  uVar2 = (undefined2)DAT_037fc2a8;

  *(undefined2 *)(iVar9 + uVar8 * 0x18 + DAT_037fc2a0) = uVar2;

  i = 0;

  *(undefined2 *)(iVar9 + DAT_037fc2ac) = 0;

  *(undefined2 *)(iVar9 + DAT_037fc2b0) = uVar1;

  iVar5 = DAT_037fc2c0;

  iVar4 = DAT_037fc2bc;

  iVar3 = DAT_037fc2b8;

  iVar6 = DAT_037fc2b4;

  do {

    iVar10 = iVar9 + i * 4;

    *(undefined2 *)(iVar10 + iVar6) = uVar2;

    *(undefined2 *)(iVar10 + iVar3) = uVar2;

    *(undefined2 *)(iVar10 + iVar4) = uVar2;

    *(undefined2 *)(iVar10 + iVar5) = uVar2;

    i = i + 1 & 0xffff;

  } while (i < 4);

  thunk_OS_UnlockMutex(iVar9 + DAT_037fc29c);

  return;

}





/* thunk_MIi_CpuClear16 @ 0x023044C4 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fc2c8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fc2cc/* 0x037FF31C = MIi_CpuClear16 */)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x023044C8 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fc2c8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fc2cc)();

  return;

}





/* WMSP_SetEntry @ 0x023044D0 */



void WMSP_SetEntry(int param_1)



{

  int iVar1;

  undefined2 *puVar2;

  undefined1 auStack_290 [512];

  undefined1 auStack_90 [132];

  

  iVar1 = WMSP_GetSystemWork();

  iVar1 = **(int **)(iVar1 + DAT_037fc338);

  *(short *)(iVar1 + 0xf4) = (short)*(undefined4 *)(param_1 + 4);

  WMSP_CopyParentParam(auStack_90,iVar1 + 0xe8);

  iVar1 = WMSP_WL_ParamSetGameInfo(auStack_290,*(short *)(iVar1 + 0xec) + 0x10,auStack_90);

  puVar2 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

  *puVar2 = 0x21;

  if (*(short *)(iVar1 + 4) == 0) {

    puVar2[1] = 0;

  }

  else {

    puVar2[1] = 1;

    puVar2[2] = (short)DAT_037fc33c;

    puVar2[3] = *(undefined2 *)(iVar1 + 4);

  }

  thunk_WMSP_ReturnResult2Wm9();

  return;

}





/* WMSP_AutoDeAuth @ 0x02304540 */



void WMSP_AutoDeAuth(int param_1)



{

  int iVar1;

  undefined2 *puVar2;

  undefined1 auStack_210 [8];

  undefined1 auStack_208 [512];

  

  thunk_MIi_CpuCopy16(param_1 + 4,auStack_210,6);

  iVar1 = WMSP_WL_MlmeDeAuthenticate(auStack_208,auStack_210,0x13);

  puVar2 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

  *puVar2 = 0x22;

  if (*(short *)(iVar1 + 4) == 0) {

    puVar2[1] = 0;

  }

  else {

    puVar2[1] = 1;

    puVar2[2] = 5;

    puVar2[3] = *(undefined2 *)(iVar1 + 4);

  }

  thunk_WMSP_ReturnResult2Wm9();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x0230458C */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fc390. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fc394/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02304590 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fc390. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fc394)();

  return;

}





/* WMSPi_CommonInit @ 0x02304598 */



void WMSPi_CommonInit(void)



{

  int iVar1;

  int *piVar2;

  

  iVar1 = WMSP_GetSystemWork();

  piVar2 = *(int **)(iVar1 + DAT_037fc404);

  *(undefined4 *)(*piVar2 + 0x10) = 0;

  *(undefined4 *)(*piVar2 + 0x18) = 0;

  *(undefined4 *)(*piVar2 + 0x14) = 0;

  *(undefined2 *)(*piVar2 + 0x96) = 0;

  *(undefined2 *)(*piVar2 + 0x98) = 0;

  *(undefined2 *)(*piVar2 + 0x9a) = 0;

  *(undefined2 *)(*piVar2 + DAT_037fc408) = 0;

  *(undefined2 *)(*piVar2 + DAT_037fc40c) = 0;

  thunk_MIi_CpuClear16(1,*piVar2 + DAT_037fc410,DAT_037fc414);

  thunk_OS_CreateAlarm(*piVar2 + 0x5c);

  thunk_OS_InitMutex(*piVar2 + DAT_037fc418);

  WMSP_InitVAlarm();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x0230461C */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fc420. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fc424/* 0x037FF31C = MIi_CpuClear16 */)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02304620 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fc420. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fc424)();

  return;

}





/* thunk_OS_CreateAlarm @ 0x02304628 */



void thunk_OS_CreateAlarm(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fc430. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fc434/* 0x037FEC35 = OS_CreateAlarm */)();

  return;

}





/* thunk_OS_CreateAlarm @ 0x0230462C */



void thunk_OS_CreateAlarm(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fc430. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fc434)();

  return;

}





/* WMSP_Enable @ 0x02304638 */



void WMSP_Enable(int param_1)



{

  int iVar1;

  undefined4 *puVar2;

  undefined2 *puVar3;

  

  iVar1 = WMSP_GetSystemWork();

  puVar2 = (undefined4 *)(iVar1 + DAT_037fc47c);

  *puVar2 = *(undefined4 *)(param_1 + 4);

  puVar2 = (undefined4 *)*puVar2;

  *puVar2 = *(undefined4 *)(param_1 + 8);

  puVar2[2] = *(undefined4 *)(param_1 + 0xc);

  WMSPi_CommonInit();

  thunk_PM_SetLEDPattern(0xf);

  *(undefined2 *)*puVar2 = 1;

  puVar3 = (undefined2 *)thunk_WMSP_GetBuffer4Callback2Wm9();

  *puVar3 = 3;

  puVar3[1] = 0;

  thunk_WMSP_ReturnResult2Wm9();

  return;

}





/* WL_InitDriver @ 0x023049A4 */



undefined2 WL_InitDriver(int *param_1)



{

  int *piVar1;

  undefined4 uVar2;

  int iVar3;

  undefined1 auStack_18 [4];

  undefined4 local_14;

  

  iVar3 = *param_1;

  *DAT_037fc8e0/*0x0380FFF4*/ = iVar3;

  local_14 = 0;

  thunk_MIi_CpuClearFast(0,iVar3,DAT_037fc8e4);

  uVar2 = thunk_OS_GetLockID();

  piVar1 = DAT_037fc8e0;

  *(undefined4 *)(*DAT_037fc8e0 + DAT_037fc8e8) = uVar2;

  *(int *)(*piVar1 + DAT_037fc8ec) = param_1[6];

  iVar3 = DAT_037fc8f0;

  *(uint *)(*piVar1 + DAT_037fc8f0) = (uint)param_1[7] >> 1;

  if (*(int *)(*piVar1 + iVar3) == 0) {

    *(int *)(*piVar1 + iVar3) = -1;

  }

  InitializeHeapBuf(param_1 + 8);

  FLASH_MakeImage();

  *DAT_037fc8f4/*REG_POWCNT2*/ = *DAT_037fc8f4 | 2;

  *DAT_037fc8f8/*HW_0x04000206*/ = 0x30;

  piVar1 = DAT_037fc8e0;

  *(undefined4 *)(*DAT_037fc8e0 + DAT_037fc8fc) = 3;

  FLASH_Read(0x3c,2,*piVar1 + DAT_037fc900);

  FLASH_Read(0x3e,2,*DAT_037fc8e0 + DAT_037fc904);

  piVar1 = DAT_037fc8e0;

  *(int *)(*DAT_037fc8e0 + DAT_037fc908) = param_1[4];

  *(int *)(*piVar1 + DAT_037fc90c) = param_1[5];

  uVar2 = thunk__u32_div_f(param_1[0xc],0x1c);

  InitializeParam(param_1[0xb],uVar2);

  InitializeTask();

  InitializeCmdIf();

  InitializeMLME();

  InitializeCAM();

  InitializeAlarm();

  iVar3 = FLASH_VerifyCheckSum(auStack_18);

  if (iVar3 == 0) {

    WConfigDevice();

    DiagMacRegister();

    WWakeUp();

    InitMac();

    InitRF();

    DiagMacMemory();

    DiagMacDma();

    DiagBaseBand();

    InitBaseBand();

    WSetDefaultParameters();

    WShutdown();

  }

  else {

    *(ushort *)(*DAT_037fc8e0 + DAT_037fc910) = *(ushort *)(*DAT_037fc8e0 + DAT_037fc910) | 0x80;

  }

  thunk_OS_CreateThread(*DAT_037fc8e0 + 0x18,DAT_037fc914/*0x037FB34D*/,0,param_1[1],param_1[2],param_1[3]);

  thunk_OS_WakeupThreadDirect(*DAT_037fc8e0 + 0x18);

  InitializeIntr();

  return *(undefined2 *)(*DAT_037fc8e0 + DAT_037fc910);

}





/* thunk_MIi_CpuClearFast @ 0x02304B18 */



void thunk_MIi_CpuClearFast(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fc91c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fc920/* 0x037FF37C = MIi_CpuClearFast */)();

  return;

}





/* thunk_MIi_CpuClearFast @ 0x02304B1C */



void thunk_MIi_CpuClearFast(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fc91c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fc920)();

  return;

}





/* thunk_OS_GetLockID @ 0x02304B24 */



void thunk_OS_GetLockID(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fc928. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fc92c/* 0x037FDBA8 = OS_GetLockID */)();

  return;

}





/* thunk_OS_GetLockID @ 0x02304B28 */



void thunk_OS_GetLockID(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fc928. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fc92c)();

  return;

}





/* thunk__u32_div_f @ 0x02304B30 */



void thunk__u32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fc934. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fc938/* 0x03804DB0 = _u32_div_f */)();

  return;

}





/* thunk__u32_div_f @ 0x02304B34 */



void thunk__u32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fc934. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fc938)();

  return;

}





/* WlessLibReboot @ 0x02304B3C */



void WlessLibReboot(void)



{

  ClearTimeOut();

  WShutdown();

  InitMac();

  ReleaseAllWlHeapBuf();

  InitializeTask();

  InitializeParam(*(undefined4 *)(*DAT_037fc97c/*0x0380FFF4*/ + DAT_037fc980),

               *(undefined2 *)(*DAT_037fc97c + DAT_037fc984));

  InitializeCmdIf();

  InitializeMLME();

  InitializeCAM();

  WSetDefaultParameters();

  return;

}





/* InitializeTask @ 0x02304B88 */



void InitializeTask(void)



{

  undefined4 uVar1;

  undefined4 uVar2;

  int iVar3;

  uint uVar4;

  int iVar5;

  int ctx;

  

  ctx = *DAT_037fc9dc/*0x0380FFF4*/;

  uVar4 = 0;

  *(undefined2 *)(ctx + 0x10) = 0;

  *(undefined2 *)(ctx + 0x12) = 0;

  uVar1 = DAT_037fc9e0;

  do {

    iVar3 = ctx + i * 2;

    *(short *)(iVar3 + 8) = (short)uVar1;

    *(undefined2 *)(ctx + i * 2) = *(undefined2 *)(iVar3 + 8);

    iVar3 = DAT_037fc9e4;

    uVar2 = DAT_037fc9e0;

    i = i + 1;

  } while (i < 4);

  i = 0;

  do {

    iVar5 = ctx + i * 8;

    *(short *)(iVar5 + 0x90) = (short)uVar2;

    *(undefined2 *)(iVar5 + 0x92) = 0;

    *(undefined4 *)(iVar5 + 0x94) = *(undefined4 *)(iVar3 + i * 4);

    i = i + 1;

  } while (i < 0x18);

  thunk_AddTask(3,0xc);

  return;

}





/* thunk_AddTask @ 0x02304BE8 */



void thunk_AddTask(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fc9f0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fc9f4/* 0x037FB3C5 = AddTask */)();

  return;

}





/* thunk_AddTask @ 0x02304BEC */



void thunk_AddTask(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fc9f0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fc9f4)();

  return;

}





/* ReleaseAllHeapBuf @ 0x02304BF8 */



void ReleaseAllHeapBuf(int *param_1)



{

  int iVar1;

  int iVar2;

  

  iVar2 = *param_1;

  if ((short)param_1[2] != 0) {

    while (iVar2 != -1) {

      iVar1 = thunk_GetHeapBufNextAdrs(iVar2);

      thunk_ReleaseHeapBuf(param_1,iVar2);

      iVar2 = iVar1;

    }

  }

  return;

}





/* thunk_GetHeapBufNextAdrs @ 0x02304C2C */



void thunk_GetHeapBufNextAdrs(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fca34. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fca38/* 0x037FB755 = GetHeapBufNextAdrs */)();

  return;

}





/* thunk_GetHeapBufNextAdrs @ 0x02304C30 */



void thunk_GetHeapBufNextAdrs(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fca34. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fca38)();

  return;

}





/* thunk_ReleaseHeapBuf @ 0x02304C3C */



void thunk_ReleaseHeapBuf(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fca44. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fca48/* 0x037FB649 = ReleaseHeapBuf */)();

  return;

}





/* thunk_ReleaseHeapBuf @ 0x02304C40 */



void thunk_ReleaseHeapBuf(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fca44. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fca48)();

  return;

}





/* ReleaseAllWlHeapBuf @ 0x02304C4C */



void ReleaseAllWlHeapBuf(void)



{

  int iVar1;

  

  iVar1 = *DAT_037fca9c/*0x0380FFF4*/ + DAT_037fcaa0;

  ReleaseAllHeapBuf(iVar1 + 0x18);

  ReleaseAllHeapBuf(iVar1 + 0x24);

  ReleaseAllHeapBuf(iVar1 + 0x30);

  ReleaseAllHeapBuf(iVar1 + 0x3c);

  ReleaseAllHeapBuf(iVar1 + 0x48);

  ReleaseAllHeapBuf(iVar1 + 0x54);

  ReleaseAllHeapBuf(iVar1 + 0x60);

  ReleaseAllHeapBuf(iVar1 + 0x6c);

  return;

}





/* InitializeHeapBuf @ 0x02304CA4 */



void InitializeHeapBuf(undefined4 *param_1)



{

  int iVar1;

  int iVar2;

  undefined4 *puVar3;

  

  puVar3 = (undefined4 *)(*DAT_037fcb54/*0x0380FFF4*/ + DAT_037fcb58);

  iVar2 = *DAT_037fcb54 + DAT_037fcb5c;

  *puVar3 = *param_1;

  puVar3[1] = param_1[1];

  puVar3[2] = param_1[2];

  InitHeapBufMan(puVar3 + 3,2);

  InitHeapBufMan(puVar3 + 6,3);

  InitHeapBufMan(puVar3 + 9,4);

  InitHeapBufMan(puVar3 + 0xc,5);

  InitHeapBufMan(puVar3 + 0xf,6);

  InitHeapBufMan(puVar3 + 0x12,7);

  InitHeapBufMan(puVar3 + 0x15,8);

  InitHeapBufMan(puVar3 + 0x18,9);

  InitHeapBufMan(puVar3 + 0x1b,10);

  InitHeapBufMan(puVar3 + 0x1e,0xb);

  InitHeapBufMan(puVar3 + 0x21,0xc);

  iVar1 = thunk_AllocateHeapBuf(puVar3 + 3,0x81);

  *(int *)(iVar2 + 0x9c) = iVar1 + 0xc;

  *(undefined2 *)(iVar2 + 0xa0) = 0;

  *(undefined2 *)(iVar2 + 0xa4) = 0;

  return;

}





/* thunk_AllocateHeapBuf @ 0x02304D60 */



void thunk_AllocateHeapBuf(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fcb68. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fcb6c/* 0x037FB5DD = AllocateHeapBuf */)();

  return;

}





/* thunk_AllocateHeapBuf @ 0x02304D64 */



void thunk_AllocateHeapBuf(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fcb68. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fcb6c)();

  return;

}





/* InitHeapBufMan @ 0x02304D70 */



void InitHeapBufMan(undefined4 *param_1,undefined2 param_2)



{

  *param_1 = 0xffffffff;

  param_1[1] = 0xffffffff;

  *(undefined2 *)(param_1 + 2) = 0;

  *(undefined2 *)((int)param_1 + 10) = param_2;

  return;

}





/* thunk_OS_DisableIrqMask @ 0x02304EE8 */



void thunk_OS_DisableIrqMask(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fccf0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fccf4/* 0x037FDA65 = OS_DisableIrqMask */)();

  return;

}





/* thunk_OS_DisableIrqMask @ 0x02304EEC */



void thunk_OS_DisableIrqMask(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fccf0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fccf4)();

  return;

}





/* thunk_OS_EnableIrqMask @ 0x02304EF8 */



void thunk_OS_EnableIrqMask(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fcd00. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fcd04/* 0x037FDA91 = OS_EnableIrqMask */)();

  return;

}





/* thunk_OS_EnableIrqMask @ 0x02304EFC */



void thunk_OS_EnableIrqMask(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fcd00. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fcd04)();

  return;

}





/* thunk_SendMessageToWmDirect @ 0x02304F08 */



void thunk_SendMessageToWmDirect(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fcd10. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fcd14/* 0x037FB961 = SendMessageToWmDirect */)();

  return;

}





/* thunk_SendMessageToWmDirect @ 0x02304F0C */



void thunk_SendMessageToWmDirect(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fcd10. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fcd14)();

  return;

}





/* SetFatalErr @ 0x02304F18 */



void SetFatalErr(ushort param_1)



{

  thunk_OS_DisableIrqMask(DAT_037fcd44);

  *(ushort *)(*DAT_037fcd48/*0x0380FFF4*/ + DAT_037fcd4c) = *(ushort *)(*DAT_037fcd48 + DAT_037fcd4c) | param_1;

  thunk_OS_EnableIrqMask();

  thunk_AddTask(2,0x15);

  return;

}





/* WCheckTxBuf @ 0x02304F50 */



void WCheckTxBuf(void)



{

  int ctx;

  int iVar2;

  int iVar3;

  

  ctx = *DAT_037fce08/*0x0380FFF4*/;

  iVar3 = ctx + DAT_037fce0c;

  iVar2 = ctx + DAT_037fce10;

  if (*(short *)(ctx + DAT_037fce14) == 1) {

    ctx = WCheckTxBufIdBeforeFrame(iVar2 + 0x78);

    if (ctx != 0) {

      WaitMacStop();

      MakeBeaconFrame();

    }

    ctx = WCheckTxBufIdBeforeFrame(iVar2 + 0x28);

    if (ctx != 0) {

      RestoreTxFrame(iVar2 + 0x28);

    }

  }

  else if (*(short *)(ctx + DAT_037fce14) == 2) {

    WCheckTxBufIdBeforeFrame(iVar2 + 100);

    ctx = WCheckTxBufIdBeforeFrame(iVar2 + 0x28);

    if (ctx != 0) {

      if (*(short *)(iVar2 + 0x28) != 0) {

        WaitMacStop();

      }

      MakePsPollFrame(*(undefined2 *)(iVar3 + 0x6a));

      *(short *)(iVar3 + 0xb8) = *(short *)(iVar3 + 0xb8) + 1;

    }

  }

  ctx = WCheckTxBufIdBeforeFrame(iVar2 + 0x14);

  if (ctx != 0) {

    RestoreTxFrame(iVar2 + 0x14);

  }

  ctx = WCheckTxBufIdBeforeFrame(iVar2);

  if (ctx != 0) {

    RestoreTxFrame(iVar2);

  }

  if (*DAT_037fce18/*HW_0x04808004*/ == 0) {

    *DAT_037fce18 = 1;

  }

  return;

}





/* RestoreTxFrame @ 0x0230501C */



void RestoreTxFrame(short *param_1)



{

  if (*param_1 != 0) {

    WaitMacStop();

    CopyTxFrmToMacBuf(*(undefined4 *)(param_1 + 4),*(int *)(param_1 + 6) + -0x10);

    *(short *)(*DAT_037fce48/*0x0380FFF4*/ + DAT_037fce4c) = *(short *)(*DAT_037fce48 + DAT_037fce4c) + 1;

  }

  return;

}





/* WaitMacStop @ 0x02305050 */



void WaitMacStop(void)



{

  int iVar1;

  

  *DAT_037fce70/*HW_0x04808004*/ = 0;

  iVar1 = 0x10;

  while (((iVar1 != 0 && (*DAT_037fce74/*HW_0x04808214*/ != 0)) && (*DAT_037fce74 != 9))) {

    iVar1 = iVar1 + -1;

  }

  return;

}





/* WCheckTxBufIdBeforeFrame @ 0x02305078 */



undefined4 WCheckTxBufIdBeforeFrame(int param_1)



{

  ushort uVar1;

  undefined2 uVar2;

  undefined4 result;

  int iVar4;

  

  iVar4 = *(int *)(param_1 + 8);

  if ((*(ushort *)(iVar4 + -4) == DAT_037fcec0) && (*(ushort *)(iVar4 + -2) == DAT_037fcec4)) {

    result = 0;

  }

  else {

    *(undefined2 *)(iVar4 + 10) = 1;

    uVar1 = (ushort)DAT_037fcec0;

    *(ushort *)(iVar4 + -4) = uVar1;

    uVar2 = (undefined2)DAT_037fcec4;

    *(undefined2 *)(iVar4 + -2) = uVar2;

    iVar4 = *(int *)(param_1 + 8);

    *(ushort *)(iVar4 + 0xc) = uVar1;

    *(undefined2 *)(iVar4 + 0xe) = uVar2;

    *(short *)(*DAT_037fcec8/*0x0380FFF4*/ + DAT_037fcecc) = *(short *)(*DAT_037fcec8 + DAT_037fcecc) + 1;

    result = 1;

  }

  return result;

}





/* calc_NextCRC @ 0x023050D0 */



uint calc_NextCRC(uint param_1,uint param_2)



{

  uint uVar1;

  

  uVar1 = (int)param_2 >> 4 & DAT_037fcf24 & 0xffff ^

          (uint)*(ushort *)(DAT_037fcf20 + (param_2 & 0xf) * 2) ^

          (uint)*(ushort *)(DAT_037fcf20 + (param_1 & 0xf) * 2);

  return (int)uVar1 >> 4 & DAT_037fcf24 ^ (uint)*(ushort *)(DAT_037fcf20 + (uVar1 & 0xf) * 2) ^

         (uint)*(ushort *)(DAT_037fcf20 + ((int)param_1 >> 4 & 0xfU) * 2);

}





/* RND_rand @ 0x02305128 */



short RND_rand(void)



{

  short *psVar1;

  

  psVar1 = (short *)(*DAT_037fcf40/*0x0380FFF4*/ + DAT_037fcf44);

  psVar1[2] = psVar1[1] + *psVar1 * psVar1[2];

  return psVar1[2];

}





/* RND_seed @ 0x02305148 */



void RND_seed(undefined2 param_1)



{

  *(undefined2 *)(*DAT_037fcf54/*0x0380FFF4*/ + DAT_037fcf58) = param_1;

  return;

}





/* RND_init @ 0x0230515C */



void RND_init(ushort param_1,ushort param_2)



{

  short *psVar1;

  

  psVar1 = (short *)(*DAT_037fcf74/*0x0380FFF4*/ + DAT_037fcf78);

  *psVar1 = (param_1 & (ushort)DAT_037fcf7c) + 5;

  psVar1[1] = param_2 | 1;

  return;

}





/* WL_ReadByte @ 0x02305180 */



uint WL_ReadByte(ushort *param_1)



{

  uint uVar1;

  

  if (((uint)param_1 & 1) == 0) {

    uVar1 = *param_1 & 0xff;

  }

  else {

    uVar1 = (int)(uint)*(ushort *)((int)param_1 + -1) >> 8;

  }

  return uVar1;

}





/* WL_WriteByte @ 0x023051A4 */



void WL_WriteByte(ushort *param_1,ushort param_2)



{

  if (((uint)param_1 & 1) != 0) {

    *(ushort *)((int)param_1 + -1) = *(ushort *)((int)param_1 + -1) & 0xff | param_2 << 8;

    return;

  }

  *param_1 = *param_1 & (ushort)DAT_037fcfd0 | param_2 & 0xff;

  return;

}





/* DMA_WepWriteHeaderData @ 0x023051D4 */



void DMA_WepWriteHeaderData(int param_1,undefined4 param_2,undefined4 param_3,int param_4)



{

  DMA_WriteCore(param_1,param_2,0x12);

  if (param_4 != 0) {

    DMA_WriteCore(param_1 + 0x28,param_3,param_4 + 1U >> 1);

  }

  return;

}





/* DMA_WriteHeaderData @ 0x023051FC */



void DMA_WriteHeaderData(int param_1,undefined4 param_2,undefined4 param_3,int param_4)



{

  DMA_WriteCore(param_1,param_2,0x12);

  if (param_4 != 0) {

    DMA_WriteCore(param_1 + 0x24,param_3,param_4 + 1U >> 1);

  }

  return;

}





/* DMA_Write @ 0x02305224 */



void DMA_Write(undefined4 param_1,undefined4 param_2,int param_3)



{

                    /* WARNING: Could not recover jumptable at 0x037fd02a. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fd02c)(param_1,param_2,param_3 + 1U >> 1);

  return;

}





/* DMA_WriteCore @ 0x02305230 */



void DMA_WriteCore(int param_1,int param_2,uint param_3)



{

  undefined4 uVar1;

  uint uVar2;

  uint uVar3;

  int *piVar4;

  

  piVar4 = (int *)(*(int *)(*DAT_037fd094/*0x0380FFF4*/ + DAT_037fd098) * 0xc + DAT_037fd09c/*HW_0x040000B0*/);

  uVar1 = thunk_OS_DisableIrqMask(DAT_037fd0a0);

  for (uVar2 = 0; uVar2 < param_3; uVar2 = uVar2 + uVar3) {

    uVar3 = param_3 - uVar2;

    if (*(uint *)(*DAT_037fd094 + DAT_037fd0a4) < param_3 - uVar2) {

      uVar3 = *(uint *)(*DAT_037fd094 + DAT_037fd0a4);

    }

    *DAT_037fd0a8/*HW_0x04808068*/ = (short)param_1;

    *piVar4 = param_2;

    piVar4[1] = DAT_037fd0ac/*HW_0x04808070*/;

    piVar4[2] = uVar3 | DAT_037fd0b0;

    param_2 = param_2 + uVar3 * 2;

    param_1 = param_1 + uVar3 * 2;

  }

  thunk_OS_EnableIrqMask(uVar1);

  return;

}





/* DMA_Read @ 0x023052B4 */



void DMA_Read(int param_1,uint param_2,int param_3)



{

  uint uVar1;

  undefined4 *puVar2;

  uint uVar3;

  uint uVar4;

  

  uVar1 = param_3 + 1U >> 1;

  puVar2 = (undefined4 *)(*(int *)(*DAT_037fd130/*0x0380FFF4*/ + DAT_037fd134) * 0xc + DAT_037fd138/*HW_0x040000B0*/);

  for (uVar4 = 0; uVar4 < uVar1; uVar4 = uVar4 + uVar3) {

    uVar3 = uVar1 - uVar4;

    if (*(uint *)(*DAT_037fd130 + DAT_037fd13c) < uVar3) {

      uVar3 = *(uint *)(*DAT_037fd130 + DAT_037fd13c);

    }

    thunk_OS_DisableIrqMask(DAT_037fd140);

    *DAT_037fd144/*HW_0x04808058*/ = (short)param_2;

    *puVar2 = DAT_037fd148/*HW_0x04808060*/;

    puVar2[1] = param_1;

    puVar2[2] = uVar3 | DAT_037fd14c;

    thunk_OS_EnableIrqMask();

    param_1 = param_1 + uVar3 * 2;

    param_2 = param_2 + uVar3 * 2;

    if (DAT_037fd150/*HW_0x04805F60*/ <= param_2) {

      param_2 = param_2 - *(ushort *)(*DAT_037fd130 + DAT_037fd154);

    }

  }

  return;

}





/* ClearTimeOut @ 0x02305358 */



void ClearTimeOut(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fd162. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fd16c/*0x037FEA5D*/)(*DAT_037fd164/*0x0380FFF4*/ + DAT_037fd168);

  return;

}





/* SetupUsTimeOut @ 0x02305370 */



void SetupUsTimeOut(int param_1,undefined4 param_2)



{

  undefined4 uVar1;

  

  thunk_OS_CancelAlarm(*DAT_037fd1ac/*0x0380FFF4*/ + DAT_037fd1b0);

  uVar1 = thunk__u32_div_f((uint)(DAT_037fd1b4 * param_1) >> 6,DAT_037fd1b8);

  thunk_OS_SetAlarm(*DAT_037fd1ac + DAT_037fd1b0,uVar1,0,param_2,0);

  return;

}





/* thunk__u32_div_f @ 0x023053BC */



void thunk__u32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fd1c0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fd1c4/* 0x03804DB0 = _u32_div_f */)();

  return;

}





/* thunk__u32_div_f @ 0x023053C0 */



void thunk__u32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fd1c0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fd1c4)();

  return;

}





/* SetupTimeOut @ 0x023053C8 */



void SetupTimeOut(int param_1,undefined4 param_2)



{

  thunk_OS_CancelAlarm(*DAT_037fd1fc/*0x0380FFF4*/ + DAT_037fd200);

  thunk_OS_SetAlarm(*DAT_037fd1fc + DAT_037fd200,(uint)(DAT_037fd204 * param_1) >> 6,0,param_2,0);

  return;

}





/* WIntervalTimer @ 0x02305408 */



void WIntervalTimer(void)



{

  int ctx;

  

  ctx = *DAT_037fd258/*0x0380FFF4*/;

  *(int *)(ctx + DAT_037fd25c) = *(int *)(ctx + DAT_037fd25c) + 1;

  thunk_AddTask(1,10);

  thunk_AddTask(2,0x12);

  thunk_AddTask(1,0x11);

  if (*(short *)(ctx + DAT_037fd260) != 0) {

    thunk_AddTask(2,0x13);

  }

  if (*(short *)(ctx + DAT_037fd264) != 0) {

    thunk_AddTask(2,0x15);

  }

  return;

}





/* SetupPeriodicTimeOut_part_8 @ 0x02305488 */



void SetupPeriodicTimeOut_part_8(void)



{

  int unaff_r5;

  uint uVar1;

  longlong lVar2;

  code *UNRECOVERED_JUMPTABLE;

  

  thunk_OS_CancelAlarm(*DAT_037fd2c4/*0x0380FFF4*/ + DAT_037fd2c8);

  uVar1 = (uint)(DAT_037fd2cc * unaff_r5) >> 6;

  lVar2 = thunk_OS_GetTick();

  lVar2 = lVar2 + (ulonglong)uVar1;

  thunk_OS_SetPeriodicAlarm(*DAT_037fd2c4 + DAT_037fd2c8,(int)lVar2,(int)((ulonglong)lVar2 >> 0x20),uVar1);

                    /* WARNING: Could not recover jumptable at 0x037fd2c2. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* thunk_OS_GetTick @ 0x023054D0 */



void thunk_OS_GetTick(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fd2d8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fd2dc/* 0x037FE869 = OS_GetTick */)();

  return;

}





/* thunk_OS_GetTick @ 0x023054D4 */



void thunk_OS_GetTick(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fd2d8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fd2dc)();

  return;

}





/* thunk_OS_SetPeriodicAlarm @ 0x023054E0 */



void thunk_OS_SetPeriodicAlarm(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fd2e8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fd2ec/* 0x037FEAB9 = OS_SetPeriodicAlarm */)();

  return;

}





/* thunk_OS_SetPeriodicAlarm @ 0x023054E4 */



void thunk_OS_SetPeriodicAlarm(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fd2e8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fd2ec)();

  return;

}





/* WWait @ 0x02305500 */



void WWait(int param_1)



{

                    /* WARNING: Could not recover jumptable at 0x037fd306. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fd30c)(DAT_037fd308 * param_1);

  return;

}





/* InitializeAlarm @ 0x02305518 */



void InitializeAlarm(void)



{

  int iVar1;

  int ctx;

  

  ctx = *DAT_037fd34c/*0x0380FFF4*/;

  iVar1 = thunk_OS_IsAlarmAvailable();

  if (iVar1 == 0) {

    *(ushort *)(ctx + DAT_037fd358) = *(ushort *)(ctx + DAT_037fd358) | 0x40;

  }

  else {

    thunk_OS_CreateAlarm(ctx + DAT_037fd350);

    thunk_OS_CreateAlarm(ctx + DAT_037fd354);

  }

  return;

}





/* thunk_OS_IsAlarmAvailable @ 0x0230555C */



void thunk_OS_IsAlarmAvailable(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fd364. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fd368/* 0x037FEC3D = OS_IsAlarmAvailable */)();

  return;

}





/* thunk_OS_IsAlarmAvailable @ 0x02305560 */



void thunk_OS_IsAlarmAvailable(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fd364. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fd368)();

  return;

}





/* InitRF @ 0x0230556C */



/* WARNING: Type propagation algorithm not settling */



void InitRF(void)



{

  int iVar1;

  short *psVar2;

  uint uVar3;

  uint i;

  int iVar5;

  uint local_20 [3];

  

  iVar1 = DAT_037fd444;

  psVar2 = (short *)(*DAT_037fd43c/*0x0380FFF4*/ + DAT_037fd440);

  i = 0;

  local_20[1] = 0;

  do {

    FLASH_Read(i * 2 + 0x44,2,local_20 + 1);

    *(short *)((uint)*(ushort *)(iVar1 + i * 2) + DAT_037fd448/*HW_0x04808000*/) = (short)local_20[1];

    i = i + 1;

  } while (i < 0x10);

  local_20[0] = (uint)((ushort)psVar2[1] >> 7) << 8 | (ushort)psVar2[1] & 0x7f;

  *DAT_037fd44c/*HW_0x04808184*/ = (short)local_20[0];

  iVar5 = 0xce;

  iVar1 = thunk__s32_div_f((psVar2[1] & 0x7fU) + 7,8);

  i = (uint)(ushort)psVar2[2];

  if (*psVar2 == 3) {

    FLASH_Read(i + 0xce,1,psVar2 + 4);

    for (i = 0; i < i; i = i + 1) {

      local_20[0] = 0;

      FLASH_Read(iVar5,1,local_20);

      local_20[0] = local_20[0] | i * 0x100 + DAT_037fd450;

      RF_Write();

      iVar5 = iVar5 + 1;

    }

  }

  else {

    local_20[0] = 0;

    for (; i != 0; i = i - 1) {

      FLASH_Read(iVar5,iVar1,local_20);

      RF_Write(local_20[0]);

      if ((*psVar2 == 2) && (local_20[0] >> 0x12 == 9)) {

        *(uint *)(psVar2 + 6) = local_20[0] & DAT_037fd454;

      }

      iVar5 = iVar5 + iVar1;

    }

  }

  return;

}





/* thunk__s32_div_f @ 0x02305658 */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fd45c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fd460/* 0x03804BA4 = _s32_div_f */)();

  return;

}





/* thunk__s32_div_f @ 0x0230565C */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fd45c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fd460)();

  return;

}





/* InitBaseBand @ 0x02305664 */



void InitBaseBand(void)



{

  int iVar1;

  uint uVar2;

  undefined4 local_18;

  

  *DAT_037fd4a0/*HW_0x04808160*/ = (short)DAT_037fd49c;

  iVar1 = 100;

  i = 0;

  local_18 = 0;

  do {

    FLASH_Read(iVar1,1,&local_18);

    BBP_Write(i,local_18);

    iVar1 = iVar1 + 1;

    i = i + 1;

  } while (i < 0x69);

  return;

}





/* InitMac @ 0x023056A4 */



void InitMac(void)



{

  int iVar1;

  int iVar2;

  uint i;

  

  iVar2 = DAT_037fd4c8/*HW_0x04808000*/;

  iVar1 = DAT_037fd4c4;

  i = 0;

  do {

    *(undefined2 *)((uint)*(ushort *)(iVar1 + i * 4) + iVar2) =

         *(undefined2 *)(iVar1 + i * 4 + 2);

    i = i + 1;

  } while (i < 0x19);

  return;

}





/* WConfigDevice @ 0x023056CC */



void WConfigDevice(void)



{

  int iVar1;

  

  iVar1 = *DAT_037fd518/*0x0380FFF4*/ + DAT_037fd51c;

  thunk_MIi_CpuClear16(0,iVar1,0x10);

  FLASH_Read(0x40,1,iVar1);

  FLASH_Read(0x41,1,iVar1 + 2);

  FLASH_Read(0x42,1,iVar1 + 4);

  FLASH_Read(0x43,1,iVar1 + 6);

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02305720 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fd524. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fd528/* 0x037FF31C = MIi_CpuClear16 */)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02305724 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fd524. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fd528)();

  return;

}





/* CalcBbpCRC @ 0x0230572C */



void CalcBbpCRC(void)



{

  uint uVar1;

  int iVar2;

  undefined4 uVar3;

  uint local_18;

  

  iVar2 = 100;

  uVar3 = 0;

  local_18 = 0;

  i = 0;

  do {

    FLASH_Read(iVar2,1,&local_18);

    if (i == 1) {

      local_18 = local_18 & 0x80;

    }

    uVar3 = calc_NextCRC(local_18 & 0xff,uVar3);

    iVar2 = iVar2 + 1;

    i = i + 1;

  } while (i < 0x69);

  return;

}





/* RF_Write @ 0x0230576C */



void RF_Write(undefined4 param_1)



{

  *DAT_037fd57c/*HW_0x0480817E*/ = (short)param_1;

  *DAT_037fd580/*HW_0x0480817C*/ = (short)((uint)param_1 >> 0x10);

                    /* WARNING: Could not recover jumptable at 0x037fd578. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fd584)();

  return;

}





/* BBP_Write @ 0x02305788 */



undefined4 BBP_Write(ushort param_1,undefined2 param_2)



{

  int iVar1;

  undefined4 result;

  

  *DAT_037fd5b0/*HW_0x0480815A*/ = param_2;

  *DAT_037fd5b8/*HW_0x04808158*/ = param_1 | (ushort)DAT_037fd5b4;

  iVar1 = WaitLoop_BbpAccess();

  if (iVar1 == 0) {

    result = 0;

  }

  else {

    result = 0xffffffff;

  }

  return result;

}





/* BBP_Read @ 0x023057BC */



undefined2 BBP_Read(ushort param_1)



{

  *DAT_037fd5dc/*HW_0x04808158*/ = param_1 | (ushort)DAT_037fd5d8;

  WaitLoop_BbpAccess();

  return *DAT_037fd5e0/*HW_0x0480815C*/;

}





/* WCalcManRate @ 0x023057E4 */



undefined4 WCalcManRate(void)



{

  short sVar1;

  

  sVar1 = *(short *)(*DAT_037fd610/*0x0380FFF4*/ + DAT_037fd614);

  if (sVar1 == 0) {

    if ((*(ushort *)(*DAT_037fd610 + DAT_037fd618) & 1) != 0) {

      return 10;

    }

  }

  else if (sVar1 == 1) {

    return 10;

  }

  return 0x14;

}





/* WElement2RateSet @ 0x0230581C */



void WElement2RateSet(int param_1,ushort *param_2)



{

  ushort uVar1;

  uint uVar2;

  uint uVar3;

  uint uVar4;

  uint i;

  

  *param_2 = 0;

  param_2[1] = 0;

  uVar2 = WL_ReadByte(param_1 + 1);

  for (i = 0; i < uVar2; i = i + 1) {

    uVar3 = WL_ReadByte(param_1 + 2 + i);

    uVar4 = (uVar3 & 0x7f) - 1;

    if ((uVar4 < 0x78) && (uVar4 = (uint)*(ushort *)(DAT_037fd694 + uVar4 * 2), uVar4 != 0xff)) {

      uVar1 = (ushort)(1 << (uVar4 & 0xff));

      param_2[1] = param_2[1] | uVar1;

      if ((uVar3 & 0x80) != 0) {

        *param_2 = *param_2 | uVar1;

      }

    }

    else {

      param_2[1] = param_2[1] | (ushort)DAT_037fd698;

      if ((uVar3 & 0x80) != 0) {

        *param_2 = *param_2 | (ushort)DAT_037fd698;

      }

    }

  }

  return;

}





/* CheckEnableChannel @ 0x0230589C */



uint CheckEnableChannel(uint param_1)



{

  return 1 << (param_1 & 0xff) & (uint)*(ushort *)(*DAT_037fd6b0/*0x0380FFF4*/ + DAT_037fd6b4);

}





/* MatchMacAdrs @ 0x023058B8 */



undefined4 MatchMacAdrs(short *param_1,short *param_2)



{

  if (((param_1[2] == param_2[2]) && (param_1[1] == param_2[1])) && (*param_1 == *param_2)) {

    return 1;

  }

  return 0;

}





/* WCheckSSID @ 0x023058D8 */



undefined4 WCheckSSID(uint param_1,int param_2)



{

  undefined4 uVar1;

  uint uVar2;

  uint uVar3;

  uint uVar4;

  int iVar5;

  uint uVar6;

  int iVar7;

  int local_20;

  

  iVar5 = *DAT_037fd750/*0x0380FFF4*/ + DAT_037fd754;

  if (param_1 < 0x21) {

    if (*(ushort *)(iVar5 + 0x1e) == 0) {

      uVar1 = 1;

    }

    else if (param_1 == *(ushort *)(iVar5 + 0x1e)) {

      iVar7 = iVar5 + 0x20;

      iVar5 = iVar5 + 0x40;

      local_20 = param_2;

      for (i = 0; i < param_1; i = i + 1) {

        uVar2 = WL_ReadByte(iVar5);

        iVar5 = iVar5 + 1;

        uVar3 = WL_ReadByte(local_20);

        local_20 = local_20 + 1;

        uVar4 = WL_ReadByte(iVar7);

        iVar7 = iVar7 + 1;

        if ((uVar3 | uVar2) != (uVar4 | uVar2)) {

          return 0;

        }

      }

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





/* WUpdateCounter @ 0x02305958 */



void WUpdateCounter(void)



{

  ushort uVar1;

  ushort *puVar2;

  int iVar3;

  

  puVar2 = DAT_037fd8f8/*HW_0x048081B0*/;

  iVar3 = *DAT_037fd8f0/*0x0380FFF4*/ + DAT_037fd8f4;

  *(uint *)(iVar3 + 0x50) = *(int *)(iVar3 + 0x50) + (*DAT_037fd8f8 & 0xff);

  uVar1 = puVar2[1];

  *(int *)(iVar3 + 0x4c) = *(int *)(iVar3 + 0x4c) + ((int)(uint)uVar1 >> 8);

  *(uint *)(iVar3 + 0x5c) = *(int *)(iVar3 + 0x5c) + (uVar1 & 0xff);

  uVar1 = puVar2[2];

  *(int *)(iVar3 + 0x58) = *(int *)(iVar3 + 0x58) + ((int)(uint)uVar1 >> 8);

  *(uint *)(iVar3 + 0x54) = *(int *)(iVar3 + 0x54) + (uVar1 & 0xff);

  uVar1 = puVar2[3];

  *(int *)(iVar3 + 0x60) = *(int *)(iVar3 + 0x60) + ((int)(uint)uVar1 >> 8);

  *(uint *)(iVar3 + 0x38) = *(int *)(iVar3 + 0x38) + (uVar1 & 0xff);

  *(uint *)(iVar3 + 0x48) = *(int *)(iVar3 + 0x48) + (puVar2[4] & 0xff);

  *(uint *)(iVar3 + 0x20) = *(int *)(iVar3 + 0x20) + (puVar2[5] & 0xff);

  uVar1 = puVar2[6];

  *(int *)(iVar3 + 0x30) = *(int *)(iVar3 + 0x30) + ((int)(uint)uVar1 >> 8);

  *(uint *)(iVar3 + 0x44) = *(int *)(iVar3 + 0x44) + (uVar1 & 0xff);

  uVar1 = puVar2[7];

  *(uint *)(iVar3 + 0x3c) = *(int *)(iVar3 + 0x3c) + (uVar1 & 0xff);

  *(int *)(iVar3 + 0x40) = *(int *)(iVar3 + 0x40) + ((int)(uint)uVar1 >> 8);

  *(uint *)(iVar3 + 0xc) = *(int *)(iVar3 + 0xc) + (puVar2[8] & 0xff);

  *(int *)(iVar3 + 0x78) = *(int *)(iVar3 + 0x78) + ((int)(uint)puVar2[0x10] >> 8);

  uVar1 = puVar2[0x11];

  *(uint *)(iVar3 + 0x7c) = *(int *)(iVar3 + 0x7c) + (uVar1 & 0xff);

  *(int *)(iVar3 + 0x80) = *(int *)(iVar3 + 0x80) + ((int)(uint)uVar1 >> 8);

  uVar1 = puVar2[0x12];

  *(uint *)(iVar3 + 0x84) = *(int *)(iVar3 + 0x84) + (uVar1 & 0xff);

  *(int *)(iVar3 + 0x88) = *(int *)(iVar3 + 0x88) + ((int)(uint)uVar1 >> 8);

  uVar1 = puVar2[0x13];

  *(uint *)(iVar3 + 0x8c) = *(int *)(iVar3 + 0x8c) + (uVar1 & 0xff);

  *(int *)(iVar3 + 0x90) = *(int *)(iVar3 + 0x90) + ((int)(uint)uVar1 >> 8);

  uVar1 = puVar2[0x14];

  *(uint *)(iVar3 + 0x94) = *(int *)(iVar3 + 0x94) + (uVar1 & 0xff);

  *(int *)(iVar3 + 0x98) = *(int *)(iVar3 + 0x98) + ((int)(uint)uVar1 >> 8);

  uVar1 = puVar2[0x15];

  *(uint *)(iVar3 + 0x9c) = *(int *)(iVar3 + 0x9c) + (uVar1 & 0xff);

  *(int *)(iVar3 + 0xa0) = *(int *)(iVar3 + 0xa0) + ((int)(uint)uVar1 >> 8);

  uVar1 = puVar2[0x16];

  *(uint *)(iVar3 + 0xa4) = *(int *)(iVar3 + 0xa4) + (uVar1 & 0xff);

  *(int *)(iVar3 + 0xa8) = *(int *)(iVar3 + 0xa8) + ((int)(uint)uVar1 >> 8);

  uVar1 = puVar2[0x17];

  *(uint *)(iVar3 + 0xac) = *(int *)(iVar3 + 0xac) + (uVar1 & 0xff);

  *(int *)(iVar3 + 0xb0) = *(int *)(iVar3 + 0xb0) + ((int)(uint)uVar1 >> 8);

  return;

}





/* WInitCounter @ 0x02305AFC */



void WInitCounter(void)



{

  WUpdateCounter();

  thunk_MIi_CpuClear32(0,*DAT_037fd920/*0x0380FFF4*/ + DAT_037fd924,0xb4);

  return;

}





/* thunk_MIi_CpuClear32 @ 0x02305B28 */



void thunk_MIi_CpuClear32(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fd92c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fd930/* 0x037FF350 = MIi_CpuClear32 */)();

  return;

}





/* thunk_MIi_CpuClear32 @ 0x02305B2C */



void thunk_MIi_CpuClear32(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fd92c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fd930)();

  return;

}





/* WSetMacAdrs3 @ 0x02305B34 */



void WSetMacAdrs3(undefined2 *param_1,undefined2 *param_2,undefined2 *param_3,undefined2 *param_4)



{

  *param_1 = *param_2;

  param_1[1] = param_2[1];

  param_1[2] = param_2[2];

  param_1[3] = *param_3;

  param_1[4] = param_3[1];

  param_1[5] = param_3[2];

  param_1[6] = *param_4;

  param_1[7] = param_4[1];

  param_1[8] = param_4[2];

  return;

}





/* WSetMacAdrs1 @ 0x02305B7C */



void WSetMacAdrs1(undefined2 *param_1,undefined2 *param_2)



{

  *param_1 = *param_2;

  param_1[1] = param_2[1];

  param_1[2] = param_2[2];

  return;

}





/* WClearAids @ 0x02305B8C */



void WClearAids(void)



{

  int *ctx;

  int iVar2;

  

  ctx = DAT_037fd9d8/*0x0380FFF4*/;

  iVar2 = *DAT_037fd9d8 + DAT_037fd9dc;

  *(undefined2 *)(iVar2 + 0x6a) = 0;

  *(undefined2 *)(*piVar1 + DAT_037fd9e0) = 0;

  WaitLoop_ClrAid();

  *DAT_037fd9e4/*HW_0x04808028*/ = 0;

  *DAT_037fd9e8/*HW_0x0480802A*/ = 0;

  if (*(short *)(iVar2 + 0x88) != 0) {

    DeleteTxFrames();

    CAM_SetStaState(*(undefined2 *)(iVar2 + 0x88),0x20);

    *(undefined2 *)(iVar2 + 0x88) = 0;

  }

  return;

}





/* WSetAids @ 0x02305BEC */



void WSetAids(uint param_1)



{

  undefined2 uVar1;

  int *piVar2;

  

  piVar2 = DAT_037fda10/*0x0380FFF4*/;

  uVar1 = (undefined2)param_1;

  *(undefined2 *)(*DAT_037fda10 + DAT_037fda14) = uVar1;

  *(short *)(*piVar2 + DAT_037fda18) = (short)(1 << (param_1 & 0xff));

  *DAT_037fda1c/*HW_0x0480802A*/ = uVar1;

  *DAT_037fda20/*HW_0x04808028*/ = uVar1;

  return;

}





/* WSetGameInfo @ 0x02305C24 */



undefined4 WSetGameInfo(uint param_1,int param_2)



{

  undefined4 uVar1;

  int iVar2;

  int iVar3;

  uint uVar4;

  undefined4 local_18;

  

  iVar2 = *DAT_037fdaa4/*0x0380FFF4*/ + DAT_037fdaa8;

  if (param_1 < 0x81) {

    if (param_1 != 0) {

      if ((*(ushort *)(iVar2 + 0xa2) & 1) == 0) {

        thunk_MIi_CpuCopy16(param_2,*(undefined4 *)(iVar2 + 0x9c),param_1 + 1);

      }

      else {

        iVar3 = *(int *)(iVar2 + 0x9c);

        WL_WriteByte(iVar3,0xff);

        local_18 = param_2;

        for (i = 0; iVar3 = iVar3 + 1, i < param_1; i = i + 1) {

          uVar1 = WL_ReadByte(local_18);

          WL_WriteByte(iVar3,uVar1);

          local_18 = local_18 + 1;

        }

      }

    }

    *(short *)(iVar2 + 0xa0) = (short)param_1;

    *(undefined2 *)(iVar2 + 0xa4) = 1;

    uVar1 = 0;

  }

  else {

    uVar1 = 4;

  }

  return uVar1;

}





/* WSetGameInfo_part_40 @ 0x02305C64 */



undefined4 WSetGameInfo_part_40(int param_1)



{

  undefined4 uVar1;

  int unaff_r4;

  uint unaff_r5;

  int unaff_r6;

  uint unaff_r7;

  int in_stack_00000000;

  

  do {

    uVar1 = WL_ReadByte(param_1);

    WL_WriteByte(unaff_r6,uVar1);

    unaff_r6 = unaff_r6 + 1;

    param_1 = in_stack_00000000 + 1;

    unaff_r7 = unaff_r7 + 1;

    in_stack_00000000 = param_1;

  } while (unaff_r7 < unaff_r5);

  *(short *)(unaff_r4 + 0xa0) = (short)unaff_r5;

  *(undefined2 *)(unaff_r4 + 0xa4) = 1;

  return 0;

}





/* thunk_MIi_CpuCopy16 @ 0x02305CAC */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fdab0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fdab4/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02305CB0 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fdab0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fdab4)();

  return;

}





/* WInitGameInfo @ 0x02305CB8 */



undefined4 WInitGameInfo(uint param_1,undefined4 param_2)



{

  undefined4 uVar1;

  int iVar2;

  

  iVar2 = *DAT_037fdaec/*0x0380FFF4*/ + DAT_037fdaf0;

  if (param_1 < 0x81) {

    thunk_MIi_CpuCopy16(param_2,*(undefined4 *)(iVar2 + 0x9c),param_1 + 1);

    *(short *)(iVar2 + 0xa0) = (short)param_1;

    result = 0;

  }

  else {

    result = 4;

  }

  return result;

}





/* thunk_MIi_CpuCopy16 @ 0x02305CF4 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fdaf8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fdafc/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x02305CF8 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fdaf8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fdafc)();

  return;

}





/* WEnableTmpttPowerSave_part_14 @ 0x02305D14 */



void WEnableTmpttPowerSave_part_14(void)



{

  return;

}





/* WDisableTmpttPowerSave @ 0x02305D24 */



void WDisableTmpttPowerSave(void)



{

  int *ctx;

  

  ctx = DAT_037fdb4c/*0x0380FFF4*/;

  *(undefined2 *)(*DAT_037fdb4c + DAT_037fdb50) = 1;

  if (*(short *)(*piVar1 + DAT_037fdb54) == 0) {

    *DAT_037fdb58/*HW_0x04808038*/ = *DAT_037fdb58 & 0xfffd;

    *DAT_037fdb5c/*HW_0x04808048*/ = 0;

  }

  return;

}





/* WSetFrameLifeTime @ 0x02305D60 */



undefined4 WSetFrameLifeTime(int param_1)



{

  int iVar1;

  uint uVar2;

  int iVar3;

  int iVar4;

  

  iVar1 = DAT_037fdbb4;

  iVar3 = *LAB_037fdba8 + DAT_037fdbac;

  iVar4 = *LAB_037fdba8 + DAT_037fdbb0;

  if (param_1 == DAT_037fdbb4) {

    *(undefined2 *)(iVar4 + 0x1c) = 0xff;

    *(short *)(iVar3 + 0x8c) = (short)iVar1;

  }

  else {

    uVar2 = thunk__u32_div_f((uint)*(ushort *)(iVar3 + 0x6e) * param_1,100);

    if (DAT_037fdbb8 < uVar2) {

      return 5;

    }

    *(short *)(iVar4 + 0x1c) = (short)param_1;

    *(short *)(iVar3 + 0x8c) = (short)uVar2;

  }

  return 0;

}





/* thunk__u32_div_f @ 0x02305DBC */



void thunk__u32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fdbc0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fdbc4/* 0x03804DB0 = _u32_div_f */)();

  return;

}





/* thunk__u32_div_f @ 0x02305DC0 */



void thunk__u32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fdbc0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fdbc4)();

  return;

}





/* WWakeUp @ 0x02305DC8 */



void WWakeUp(void)



{

  uint uVar1;

  

  *DAT_037fdc20/*HW_0x04808036*/ = 0;

  WWait(8);

  *DAT_037fdc24/*HW_0x04808168*/ = 0;

  if (*(short *)(*DAT_037fdc28/*0x0380FFF4*/ + DAT_037fdc2c) == 2) {

    uVar1 = BBP_Read(1);

    BBP_Write(1,uVar1 & 0x7f);

    BBP_Write(1,uVar1);

    WWait(0x28);

    InitRF();

  }

  else if (*(short *)(*DAT_037fdc28 + DAT_037fdc2c) == 3) {

    InitRF();

  }

  return;

}





/* WShutdown @ 0x02305E30 */



void WShutdown(void)



{

  uint uVar1;

  

  if (*(short *)(*DAT_037fdc6c/*0x0380FFF4*/ + DAT_037fdc70) == 2) {

    RF_Write(DAT_037fdc74);

  }

  uVar1 = BBP_Read(0x1e);

  BBP_Write(0x1e,uVar1 | 0x3f);

  *DAT_037fdc7c/*HW_0x04808168*/ = (short)DAT_037fdc78;

  *DAT_037fdc80/*HW_0x04808036*/ = 1;

  return;

}





/* WSetPowerState @ 0x02305E90 */



undefined4 WSetPowerState(uint param_1)



{

  *(short *)(*DAT_037fdca4/*0x0380FFF4*/ + DAT_037fdca8) = (short)(param_1 >> 1);

  *DAT_037fdcac/*HW_0x0480803C*/ = (short)param_1;

  return 0;

}





/* WSetPowerMgtMode @ 0x02305EB0 */



undefined4 WSetPowerMgtMode(int param_1)



{

  int iVar1;

  

  iVar1 = *DAT_037fdcf0/*0x0380FFF4*/ + DAT_037fdcf4;

  *(short *)(*DAT_037fdcf0 + DAT_037fdcf8) = (short)param_1;

  if ((param_1 == 0) || (*(short *)(iVar1 + 0x12) == 1)) {

    *DAT_037fdcfc/*HW_0x04808006*/ = *DAT_037fdcfc & 0xffbf;

    WSetActiveZoneTime(*(undefined2 *)(iVar1 + 0x20),0);

  }

  else {

    *DAT_037fdcfc = *DAT_037fdcfc | 0x40;

  }

  return 0;

}





/* WSetTxTimeStampOffset @ 0x02305F00 */



void WSetTxTimeStampOffset(void)



{

  int iVar1;

  int local_8 [2];

  

  local_8[0] = DAT_037fdd48;

  FLASH_Read(0x58,2,local_8);

  local_8[0] = local_8[0] + DAT_037fdd4c;

  iVar1 = WCalcManRate();

  if (iVar1 == 0x14) {

    local_8[0] = local_8[0] - DAT_037fdd50;

    if ((*DAT_037fdd54/*HW_0x048080BC*/ & 2) != 0) {

      local_8[0] = local_8[0] - DAT_037fdd58;

    }

  }

  *DAT_037fdd5c/*HW_0x04808140*/ = (short)local_8[0];

  return;

}





/* WSetRateSet @ 0x02305F60 */



undefined4 WSetRateSet(ushort *param_1)



{

  ushort *puVar1;

  

  puVar1 = (ushort *)(*DAT_037fdd84/*0x0380FFF4*/ + DAT_037fdd88);

  *puVar1 = *param_1;

  puVar1[1] = param_1[1] | *param_1;

  WSetTxTimeStampOffset();

  return 0;

}





/* WSetChannel @ 0x02305F8C */



undefined4 WSetChannel(int param_1)



{

  undefined2 uVar1;

  short sVar2;

  int iVar3;

  uint uVar4;

  uint local_1c;

  undefined4 local_18;

  

  iVar3 = CheckEnableChannel(param_1);

  if (iVar3 == 0) {

    return 5;

  }

  uVar1 = *DAT_037fdf10/*HW_0x04808040*/;

  *DAT_037fdf10 = (short)DAT_037fdf14;

  do {

    do {

    } while ((int)(uint)*DAT_037fdf18/*HW_0x0480803C*/ >> 8 != 2);

  } while ((*DAT_037fdf1c/*HW_0x04808214*/ != 0) && (*DAT_037fdf1c != 9));

  *(short *)(*DAT_037fdf20/*0x0380FFF4*/ + DAT_037fdf24) = (short)param_1;

  sVar2 = *(short *)(*DAT_037fdf20 + DAT_037fdf28);

  if (sVar2 != 2) {

    if (sVar2 == 3) {

      iVar3 = *(ushort *)(*DAT_037fdf20 + DAT_037fdf40) + 0xcf;

      for (i = 0; i < *(ushort *)(*DAT_037fdf20 + DAT_037fdf44); i = i + 1) {

        local_1c = 0;

        local_18 = 0;

        thunk___call_via_r5(iVar3,1,&local_18);

        thunk___call_via_r5(iVar3 + param_1,1,&local_1c);

        BBP_Write(local_18,local_1c);

        iVar3 = iVar3 + 0xf;

      }

      for (i = 0; i < *(ushort *)(*DAT_037fdf20 + DAT_037fdf4c); i = i + 1) {

        local_1c = 0;

        thunk___call_via_r5(iVar3,1,&local_1c);

        local_1c = local_1c << 8;

        thunk___call_via_r5(iVar3 + param_1,1,&local_1c);

        local_1c = local_1c | DAT_037fdf48;

        RF_Write();

        iVar3 = iVar3 + 0xf;

      }

      goto LAB_037fdef0;

    }

    if (sVar2 != 5) goto LAB_037fdef0;

  }

  local_1c = 0;

  param_1 = param_1 + -1;

  thunk___call_via_r5(param_1 * 6 + 0xf2,3,&local_1c);

  RF_Write(local_1c);

  thunk___call_via_r5(param_1 * 6 + 0xf5,3,&local_1c);

  RF_Write(local_1c);

  local_1c = 0;

  if ((*(uint *)(*DAT_037fdf20 + DAT_037fdf2c) & DAT_037fdf30) == 0) {

    thunk___call_via_r5(param_1 + DAT_037fdf3c,1,&local_1c);

    BBP_Write(0x1e,local_1c);

  }

  else if ((*(uint *)(*DAT_037fdf20 + DAT_037fdf2c) & DAT_037fdf34) == 0) {

    thunk___call_via_r5(param_1 + DAT_037fdf38,1,&local_1c);

    local_1c = *(uint *)(*DAT_037fdf20 + DAT_037fdf2c) | (local_1c & 0x1f) << 10;

    RF_Write();

  }

LAB_037fdef0:

  *DAT_037fdf10 = uVar1;

  *DAT_037fdf50/*HW_0x04808048*/ = 3;

  return 0;

}





/* WSetChannel_part_154 @ 0x023060E0 */



undefined4 WSetChannel_part_154(void)



{

  int unaff_r4;

  int unaff_r6;

  uint unaff_r7;

  undefined2 in_stack_00000000;

  int in_stack_00000008;

  uint uStack0000000c;

  

  while( true ) {

    unaff_r4 = unaff_r4 + 0xf;

    unaff_r7 = unaff_r7 + 1;

    if (*(ushort *)(*DAT_037fdf20 + DAT_037fdf4c) <= unaff_r7) break;

    uStack0000000c = in_stack_00000008;

    thunk___call_via_r5(unaff_r4,1,&stack0x0000000c);

    uStack0000000c = uStack0000000c << 8;

    thunk___call_via_r5(unaff_r4 + unaff_r6,1,&stack0x0000000c);

    uStack0000000c = uStack0000000c | DAT_037fdf48;

    RF_Write();

  }

  *DAT_037fdf10 = in_stack_00000000;

  *DAT_037fdf50 = 3;

  return 0;

}





/* thunk___call_via_r5 @ 0x02306154 */



void thunk___call_via_r5(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fdf5c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fdf60/* 0x03805099 = __call_via_r5 */)();

  return;

}





/* thunk___call_via_r5 @ 0x02306158 */



void thunk___call_via_r5(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fdf5c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fdf60)();

  return;

}





/* WSetDefaultParameters @ 0x02306164 */



void WSetDefaultParameters(void)



{

  ushort local_10;

  undefined1 auStack_e [14];

  

  FLASH_Read(0x36,6,auStack_e);

  FLASH_Read(0x3c,2,&local_10);

  WSetMacAdrs(auStack_e);

  WSetRetryLimit(7);

  WSetEnableChannel(local_10 & DAT_037fe034);

  WSetMode(2);

  WSetRate(0);

  WSetWepMode(0);

  WSetWepKeyId(0);

  WSetWepKey(DAT_037fe038);

  WSetBeaconPeriod(DAT_037fe03c);

  WSetBeaconType(0);

  WSetBcSsidResponse(0);

  WSetBeaconLostThreshold(0x10);

  WSetActiveZoneTime(DAT_037fe040,0);

  WSetSsidMask(DAT_037fe044);

  WSetPreambleType(1);

  WSetAuthAlgo(0);

  WSetRateSet(DAT_037fe048);

  WSetCCA_ED(0,0x1f);

  WSetFrameLifeTime(5);

  WSetDiversity(0,0);

  WSetMainAntenna(0);

  WSetBeaconSendRecvIndicate(0);

  RND_init((uint)*DAT_037fe04c/*HW_0x04808044*/ + (uint)*DAT_037fe04c * 0x100,*DAT_037fe04c);

  *(undefined2 *)(*DAT_037fe050/*0x0380FFF4*/ + DAT_037fe054) = 1;

  return;

}





/* WSetDTIMPeriod @ 0x02306258 */



undefined4 WSetDTIMPeriod(uint param_1)



{

  if ((param_1 != 0) && (param_1 < 0x100)) {

    *(short *)(*DAT_037fe078/*0x0380FFF4*/ + DAT_037fe07c) = (short)param_1;

    *DAT_037fe080/*HW_0x0480808E*/ = (short)param_1;

    *DAT_037fe084/*HW_0x04808088*/ = 0;

    return 0;

  }

  return 5;

}





/* WSetBeaconPeriod @ 0x02306288 */



undefined4 WSetBeaconPeriod(uint param_1)



{

  int *piVar1;

  undefined4 uVar2;

  

  piVar1 = DAT_037fe0bc/*0x0380FFF4*/;

  if ((param_1 < 10) || (DAT_037fe0b8 < param_1)) {

    uVar2 = 5;

  }

  else {

    *(short *)(*DAT_037fe0bc + DAT_037fe0c0) = (short)param_1;

    *DAT_037fe0c4/*HW_0x0480808C*/ = (short)param_1;

    WSetFrameLifeTime(*(undefined2 *)(*piVar1 + DAT_037fe0c8));

    result = 0;

  }

  return result;

}





/* WSetSsid @ 0x023062CC */



undefined4 WSetSsid(uint param_1,int param_2)



{

  ushort uVar1;

  bool bVar2;

  undefined4 uVar3;

  int iVar4;

  int iVar5;

  uint uVar6;

  

  iVar5 = *DAT_037fe180/*0x0380FFF4*/ + DAT_037fe184;

  bVar2 = false;

  if (param_1 < 0x21) {

    if ((*(short *)(iVar5 + 8) == 0x40) && (*(short *)(*DAT_037fe180 + DAT_037fe188) == 1)) {

      if (*(ushort *)(iVar5 + 0x1e) != param_1) {

        return 6;

      }

      if (*(short *)(iVar5 + 0x92) != 0) {

        bVar2 = true;

      }

    }

    for (i = 0; i < param_1; i = i + 1) {

      uVar3 = WL_ReadByte(param_2);

      WL_WriteByte(iVar5 + 0x20 + i,uVar3);

      param_2 = param_2 + 1;

    }

    for (; i < 0x20; i = i + 1) {

      WL_WriteByte(iVar5 + 0x20 + i,0);

    }

    *(short *)(iVar5 + 0x1e) = (short)param_1;

    if (bVar2) {

      iVar4 = *(int *)(*DAT_037fe180 + DAT_037fe18c);

      uVar1 = *(ushort *)(iVar5 + 0x92);

      for (i = 0; i < param_1; i = i + 1) {

        uVar3 = WL_ReadByte(iVar5 + 0x20 + i);

        WL_WriteByte(iVar4 + 0x26 + (uint)uVar1 + i,uVar3);

      }

    }

    uVar3 = 0;

  }

  else {

    uVar3 = 5;

  }

  return uVar3;

}





/* WSetBssid @ 0x02306390 */



undefined4 WSetBssid(ushort *param_1)



{

  WSetMacAdrs1(*DAT_037fe1d4/*0x0380FFF4*/ + DAT_037fe1d8,param_1);

  WSetMacAdrs1(DAT_037fe1dc/*HW_0x04808020*/,param_1);

  if ((*param_1 & 1) == 0) {

    *DAT_037fe1e0/*HW_0x048080D0*/ = *DAT_037fe1e0 | (ushort)DAT_037fe1e8;

  }

  else {

    *DAT_037fe1e0 = *DAT_037fe1e0 & (ushort)DAT_037fe1e4;

  }

  return 0;

}





/* WSetBeaconSendRecvIndicate @ 0x023063EC */



undefined4 WSetBeaconSendRecvIndicate(uint param_1)



{

  if (1 < param_1) {

    return 5;

  }

  *(ushort *)(*DAT_037fe214/*0x0380FFF4*/ + DAT_037fe218) =

       *(ushort *)(*DAT_037fe214 + DAT_037fe218) & 0xffbf | (ushort)((param_1 & 1) << 6);

  return 0;

}





/* WSetDiversity @ 0x0230641C */



void WSetDiversity(uint param_1,uint param_2)



{

  int *piVar1;

  int iVar2;

  undefined4 uVar3;

  ushort *puVar4;

  code *UNRECOVERED_JUMPTABLE;

  

  if ((param_1 < 2) && (param_2 < 2)) {

    if (param_1 == 0) {

      *(ushort *)(*DAT_037fe2a8/*0x0380FFF4*/ + DAT_037fe2ac) =

           *(ushort *)(*DAT_037fe2a8 + DAT_037fe2ac) & 0xffdf | (ushort)((param_2 & 1) << 5);

    }

    else if (param_1 == 1) {

      if (*(short *)(*DAT_037fe2a8 + DAT_037fe2b0) != 1) {

        uVar3 = 0xb;

        goto LAB_037fe2a0;

      }

      puVar4 = (ushort *)(*DAT_037fe2a8 + DAT_037fe2ac);

      *puVar4 = *puVar4 & 0xffdf;

    }

    iVar2 = DAT_037fe2ac;

    piVar1 = DAT_037fe2a8;

    *(ushort *)(*DAT_037fe2a8 + DAT_037fe2ac) =

         *(ushort *)(*DAT_037fe2a8 + DAT_037fe2ac) & 0xffef | (ushort)((param_1 & 1) << 4);

    *DAT_037fe2b4/*HW_0x04808290*/ =

         (ushort)((ushort)(((uint)*(ushort *)(*piVar1 + iVar2) << 0x1a) >> 0x10) ^

                 (ushort)(((uint)*(ushort *)(*piVar1 + iVar2) << 0x1c) >> 0x10)) >> 0xf;

    uVar3 = 0;

  }

  else {

    uVar3 = 5;

  }

LAB_037fe2a0:

                    /* WARNING: Could not recover jumptable at 0x037fe2a6. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)(uVar3);

  return;

}





/* WSetDiversity_part_6C @ 0x02306488 */



void WSetDiversity_part_6C(ushort param_1,ushort param_2,int *param_3)



{

  ushort *unaff_r4;

  int unaff_r5;

  code *UNRECOVERED_JUMPTABLE;

  

  *unaff_r4 = param_2 | param_1;

  *DAT_037fe2b4 =

       (ushort)((ushort)(((uint)*(ushort *)(*param_3 + unaff_r5) << 0x1a) >> 0x10) ^

               (ushort)(((uint)*(ushort *)(*param_3 + unaff_r5) << 0x1c) >> 0x10)) >> 0xf;

                    /* WARNING: Could not recover jumptable at 0x037fe2a6. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)(0);

  return;

}





/* WSetMainAntenna @ 0x023064B8 */



/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */



undefined4 WSetMainAntenna(uint param_1)



{

  int *ctx;

  int iVar2;

  undefined4 result;

  

  iVar2 = _wifi_util_37;

  ctx = DAT_037fe2fc/*0x0380FFF4*/;

  if (param_1 < 2) {

    *(ushort *)(*DAT_037fe2fc + _wifi_util_37) =

         *(ushort *)(*DAT_037fe2fc + _wifi_util_37) & 0xfff7 | (ushort)((param_1 & 1) << 3);

    *puRam037fe304 =

         (ushort)((ushort)(((uint)*(ushort *)(*ctx + iVar2) << 0x1a) >> 0x10) ^

                 (ushort)(((uint)*(ushort *)(*ctx + iVar2) << 0x1c) >> 0x10)) >> 0xf;

    result = 0;

  }

  else {

    result = 5;

  }

  return result;

}





/* WSetMainAntenna_part_48 @ 0x02306500 */



undefined4 WSetMainAntenna_part_48(int param_1,uint param_2,int param_3)



{

  undefined4 result;

  

  *(short *)(param_3 + 0x14) = (short)param_1;

  if ((uint)(param_1 * 0x40000) < 4) {

    if (param_2 < 0x40) {

      BBP_Write(0x13,param_1 * 0x40000);

      BBP_Write(0x35,param_2);

      result = 0;

    }

    else {

      result = 5;

    }

  }

  else {

    result = 5;

  }

  return result;

}





/* WSetCCA_ED @ 0x02306508 */



undefined4 WSetCCA_ED(uint param_1,uint param_2)



{

  undefined4 result;

  

  if (param_1 < 4) {

    if (param_2 < 0x40) {

      BBP_Write(0x13,param_1);

      BBP_Write(0x35,param_2);

      result = 0;

    }

    else {

      result = 5;

    }

  }

  else {

    result = 5;

  }

  return result;

}





/* WSetAuthAlgo @ 0x02306538 */



undefined4 WSetAuthAlgo(uint param_1)



{

  if (1 < param_1) {

    return 5;

  }

  *(short *)(*DAT_037fe34c/*0x0380FFF4*/ + DAT_037fe350) = (short)param_1;

  return 0;

}





/* WSetPreambleType @ 0x02306554 */



void WSetPreambleType(uint param_1)



{

  undefined4 uVar1;

  int iVar2;

  ushort *puVar3;

  code *UNRECOVERED_JUMPTABLE;

  

  iVar2 = *DAT_037fe3e8/*0x0380FFF4*/ + DAT_037fe3ec;

  if (param_1 < 2) {

    puVar3 = (ushort *)(*DAT_037fe3e8 + DAT_037fe3f0);

    *puVar3 = *puVar3 & 0xfffb | (ushort)((param_1 & 1) << 2);

    if (param_1 == 0) {

      *(ushort *)(iVar2 + 0x7c) = *(ushort *)(iVar2 + 0x7c) & 0xffdf;

    }

    else {

      *(ushort *)(iVar2 + 0x7c) = *(ushort *)(iVar2 + 0x7c) | 0x20;

    }

    if ((*(short *)(iVar2 + 8) == 0x40) && (*(short *)(*DAT_037fe3e8 + DAT_037fe3f4) == 1)) {

      *(undefined2 *)(*(int *)(*DAT_037fe3e8 + DAT_037fe3f8) + 0x2e) = *(undefined2 *)(iVar2 + 0x7c)

      ;

    }

    if (param_1 == 0) {

      *DAT_037fe3fc/*HW_0x048080BC*/ = *DAT_037fe3fc & 0xfff9;

    }

    else {

      *DAT_037fe3fc = *DAT_037fe3fc | 6;

    }

    WSetTxTimeStampOffset();

    uVar1 = 0;

  }

  else {

    uVar1 = 5;

  }

                    /* WARNING: Could not recover jumptable at 0x037fe3e6. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)(uVar1);

  return;

}





/* WSetPreambleType_part_8C @ 0x023065E0 */



void WSetPreambleType_part_8C(void)



{

  code *UNRECOVERED_JUMPTABLE;

  

                    /* WARNING: Could not recover jumptable at 0x037fe3e6. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* WSetSsidMask @ 0x02306600 */



undefined4 WSetSsidMask(undefined2 *param_1)



{

  undefined2 uVar1;

  undefined2 *puVar2;

  uint uVar3;

  

  puVar2 = (undefined2 *)(*DAT_037fe41c/*0x0380FFF4*/ + DAT_037fe420);

  i = 0;

  do {

    uVar1 = *param_1;

    param_1 = param_1 + 1;

    *puVar2 = uVar1;

    puVar2 = puVar2 + 1;

    i = i + 1;

  } while (i < 0x10);

  return 0;

}





/* WSetActiveZoneTime @ 0x02306624 */



/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */



undefined4 WSetActiveZoneTime(uint param_1,int param_2)



{

  undefined4 uVar1;

  int iVar2;

  int iVar3;

  

  if (param_1 < 10) {

    uVar1 = 5;

  }

  else {

    *(short *)(*DAT_037fe498/*0x0380FFF4*/ + DAT_037fe49c) = (short)param_1;

    if (param_2 != 0) {

      *DAT_037fe4a0/*HW_0x04808134*/ = (short)param_1;

    }

    iVar2 = *DAT_037fe498;

    if (*(short *)(iVar2 + DAT_037fe4a4) != 0) {

      iVar3 = *(int *)(iVar2 + DAT_037fe4a8) + 0x24 + (uint)*(ushort *)(iVar2 + DAT_037fe4ac);

      if (*(short *)(iVar2 + _wifi_util_40) == 1) {

        WL_WriteByte(iVar3 + 6,param_1 & 0xff);

        WL_WriteByte(iVar3 + 7,(int)param_1 >> 8 & 0xff);

      }

      else {

        WL_WriteByte(iVar3 + 6,0xff);

        WL_WriteByte(iVar3 + 7,0xff);

      }

    }

    result = 0;

  }

  return result;

}





/* WSetActiveZoneTime_part_8C @ 0x023066B0 */



undefined4 WSetActiveZoneTime_part_8C(uint param_1)



{

  int *ctx;

  undefined4 uVar2;

  

  ctx = DAT_037fe4d8/*0x0380FFF4*/;

  if (param_1 < 0x100) {

    *(undefined2 *)(*DAT_037fe4d8 + DAT_037fe4dc) = 0;

    *(short *)(*piVar1 + DAT_037fe4e0) = (short)param_1;

    result = 0;

  }

  else {

    result = 5;

  }

  return result;

}





/* WSetBeaconLostThreshold @ 0x023066B4 */



undefined4 WSetBeaconLostThreshold(uint param_1)



{

  int *piVar1;

  undefined4 result;

  

  piVar1 = DAT_037fe4d8;

  if (param_1 < 0x100) {

    *(undefined2 *)(*DAT_037fe4d8 + DAT_037fe4dc) = 0;

    *(short *)(*piVar1 + DAT_037fe4e0) = (short)param_1;

    result = 0;

  }

  else {

    result = 5;

  }

  return result;

}





/* WSetBcSsidResponse @ 0x023066E4 */



undefined4 WSetBcSsidResponse(uint param_1)



{

  if (1 < param_1) {

    return 5;

  }

  *(ushort *)(*DAT_037fe508/*0x0380FFF4*/ + DAT_037fe50c) =

       *(ushort *)(*DAT_037fe508 + DAT_037fe50c) & 0xfffd | (ushort)((param_1 & 1) << 1);

  return 0;

}





/* WSetBeaconType @ 0x02306710 */



undefined4 WSetBeaconType(uint param_1)



{

  if (1 < param_1) {

    return 5;

  }

  *(ushort *)(*DAT_037fe530/*0x0380FFF4*/ + DAT_037fe534) =

       *(ushort *)(*DAT_037fe530 + DAT_037fe534) & 0xfffe | (ushort)param_1 & 1;

  return 0;

}





/* WSetWepKey @ 0x02306738 */



void WSetWepKey(int param_1)



{

  code *UNRECOVERED_JUMPTABLE;

  

  DMA_Write(DAT_037fe574/*HW_0x04805F80*/,param_1,0x14);

  DMA_Write(DAT_037fe578/*HW_0x04805FA0*/,param_1 + 0x14,0x14);

  DMA_Write(DAT_037fe57c/*HW_0x04805FC0*/,param_1 + 0x28,0x14);

  DMA_Write(DAT_037fe580/*HW_0x04805FE0*/,param_1 + 0x3c,0x14);

                    /* WARNING: Could not recover jumptable at 0x037fe570. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)(0);

  return;

}





/* WSetWepKey_part_18 @ 0x02306750 */



void WSetWepKey_part_18(void)



{

  int unaff_r4;

  int in_lr;

  code *UNRECOVERED_JUMPTABLE;

  

  (*(code *)(in_lr + 0xad2))();

  DMA_Write(DAT_037fe57c,unaff_r4 + 0x28,0x14);

  DMA_Write(DAT_037fe580,unaff_r4 + 0x3c,0x14);

                    /* WARNING: Could not recover jumptable at 0x037fe570. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)(0);

  return;

}





/* WSetWepKey_part_24 @ 0x0230675C */



void WSetWepKey_part_24(void)



{

  int unaff_r4;

  int in_lr;

  code *UNRECOVERED_JUMPTABLE;

  

  (*(code *)(in_lr + 0xac6))();

  DMA_Write(DAT_037fe580,unaff_r4 + 0x3c,0x14);

                    /* WARNING: Could not recover jumptable at 0x037fe570. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)(0);

  return;

}





/* WSetWepKeyId @ 0x02306784 */



undefined4 WSetWepKeyId(uint param_1)



{

  if (3 < param_1) {

    return 5;

  }

  *(short *)(*DAT_037fe598/*0x0380FFF4*/ + DAT_037fe59c) = (short)param_1;

  return 0;

}





/* WSetWepMode @ 0x023067A0 */



/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */



undefined4 WSetWepMode(uint param_1)



{

  int iVar1;

  

  iVar1 = *_wifi_set_6 + iRam037fe630;

  if (3 < param_1) {

    return 5;

  }

  *(short *)(*_wifi_set_6 + iRam037fe634) = (short)param_1;

  if (param_1 == 0) {

    *(ushort *)(iVar1 + 0x7c) = *(ushort *)(iVar1 + 0x7c) & 0xffef;

    *(ushort *)(iVar1 + 0x8a) = *(ushort *)(iVar1 + 0x8a) & (ushort)DAT_037fe638;

  }

  else {

    *(ushort *)(iVar1 + 0x7c) = *(ushort *)(iVar1 + 0x7c) | 0x10;

    *(ushort *)(iVar1 + 0x8a) = *(ushort *)(iVar1 + 0x8a) | (ushort)DAT_037fe63c;

  }

  if ((*(short *)(iVar1 + 8) == 0x40) && (param_1 == 1)) {

    *(undefined2 *)(*(int *)(*_wifi_set_6 + DAT_037fe640) + 0x2e) = *(undefined2 *)(iVar1 + 0x7c);

  }

  if (param_1 == 0) {

    param_1 = 1;

  }

  *DAT_037fe644/*HW_0x04808006*/ = *DAT_037fe644 & (ushort)DAT_037fe648 | (ushort)(param_1 << 3);

  return 0;

}





/* WSetWepMode_part_18 @ 0x023067B8 */



/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */



undefined4 WSetWepMode_part_18(int param_1,int param_2)



{

  *(ushort *)(param_2 + 0x7c) = *(ushort *)(param_2 + 0x7c) & 0xffef;

  *(ushort *)(param_2 + 0x8a) = *(ushort *)(param_2 + 0x8a) & (ushort)DAT_037fe638;

  if ((*(short *)(param_2 + 8) == 0x40) && (param_1 == 1)) {

    *(undefined2 *)(*(int *)(*_wifi_set_6 + DAT_037fe640) + 0x2e) =

         *(undefined2 *)(param_2 + 0x7c);

  }

  if (param_1 == 0) {

    param_1 = 1;

  }

  *DAT_037fe644 = *DAT_037fe644 & (ushort)DAT_037fe648 | (ushort)(param_1 << 3);

  return 0;

}





/* WSetWepMode_part_8C @ 0x0230682C */



/* WARNING: Control flow encountered bad instruction data */



void WSetWepMode_part_8C(void)



{

  int in_lr;

  

  (*(code *)(in_lr + 0xfe8))();

                    /* WARNING: Bad instruction - Truncating control flow here */

  halt_baddata();

}





/* WSetRate @ 0x0230684C */



undefined4 WSetRate(uint param_1)



{

  undefined4 result;

  

  if (param_1 < 3) {

    *(short *)(*DAT_037fe66c/*0x0380FFF4*/ + DAT_037fe670) = (short)param_1;

    WSetTxTimeStampOffset();

    result = 0;

  }

  else {

    result = 5;

  }

  return result;

}





/* WSetMode @ 0x02306874 */



/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */



void WSetMode(uint param_1)



{

  ushort uVar1;

  int *ctx;

  undefined4 uVar3;

  code *UNRECOVERED_JUMPTABLE;

  

  ctx = DAT_037fe6bc/*0x0380FFF4*/;

  if (param_1 < 4) {

    uVar1 = (ushort)param_1;

    *(ushort *)(*DAT_037fe6bc + DAT_037fe6c0) = uVar1;

    *(ushort *)(*ctx + DAT_037fe6c4) = uVar1;

    *DAT_037fe6c8/*HW_0x04808006*/ = *DAT_037fe6c8 & (ushort)DAT_037fe6cc | uVar1;

    WSetPowerMgtMode(*(undefined2 *)(*ctx + _wifi_util_49));

    *(uint *)(*DAT_037fe6bc + iRam037fe6d4) = *(uint *)(*DAT_037fe6bc + iRam037fe6d4) | 8;

    uVar3 = 0;

  }

  else {

    uVar3 = 5;

  }

                    /* WARNING: Could not recover jumptable at 0x037fe6b8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)(uVar3);

  return;

}





/* WSetMode_part_34 @ 0x023068A8 */



void WSetMode_part_34(int param_1,int param_2)



{

  code *UNRECOVERED_JUMPTABLE;

  

  *(uint *)(param_2 + param_1) = *(uint *)(param_2 + param_1) | 8;

                    /* WARNING: Could not recover jumptable at 0x037fe6b8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)(0);

  return;

}





/* WSetMode_part_5C @ 0x023068D0 */



undefined4 WSetMode_part_5C(uint param_1)



{

  int *ctx;

  

  ctx = DAT_037fe704/*0x0380FFF4*/;

  if ((param_1 & DAT_037fe700) == 0) {

    return 5;

  }

  *(short *)(*DAT_037fe704 + DAT_037fe708) = (short)param_1;

  *(uint *)(*piVar1 + DAT_037fe70c) = *(uint *)(*piVar1 + DAT_037fe70c) | 4;

  return 0;

}





/* WSetEnableChannel @ 0x023068D8 */



undefined4 WSetEnableChannel(uint param_1)



{

  int *piVar1;

  

  piVar1 = DAT_037fe704;

  if ((param_1 & DAT_037fe700) == 0) {

    return 5;

  }

  *(short *)(*DAT_037fe704 + DAT_037fe708) = (short)param_1;

  *(uint *)(*piVar1 + DAT_037fe70c) = *(uint *)(*piVar1 + DAT_037fe70c) | 4;

  return 0;

}





/* WSetRetryLimit @ 0x02306910 */



undefined4 WSetRetryLimit(uint param_1)



{

  if (0xff < param_1) {

    return 5;

  }

  *(short *)(*DAT_037fe728/*0x0380FFF4*/ + DAT_037fe72c) = (short)param_1;

  *DAT_037fe730/*HW_0x0480802C*/ = (short)param_1;

  return 0;

}





/* WSetMacAdrs @ 0x02306934 */



undefined4 WSetMacAdrs(ushort *param_1)



{

  undefined4 uVar1;

  

  if ((*param_1 & 1) == 0) {

    WSetMacAdrs1(*DAT_037fe774/*0x0380FFF4*/ + DAT_037fe778,param_1);

    WSetMacAdrs1(DAT_037fe77c/*HW_0x04808018*/,param_1);

    *(uint *)(*DAT_037fe774 + DAT_037fe780) = *(uint *)(*DAT_037fe774 + DAT_037fe780) | 2;

    result = 0;

  }

  else {

    result = 5;

  }

  return result;

}





/* InitializeParam @ 0x02306984 */



void InitializeParam(undefined4 param_1,undefined2 param_2)



{

  int *piVar1;

  undefined4 uVar2;

  

  uVar2 = *(undefined4 *)(*DAT_037fe7e4/*0x0380FFF4*/ + DAT_037fe7e8);

  thunk_MIi_CpuClear16(0,*DAT_037fe7e4 + DAT_037fe7ec,0x28);

  thunk_MIi_CpuClear16(0,*DAT_037fe7e4 + DAT_037fe7f0,0xc0);

  piVar1 = DAT_037fe7e4;

  *(undefined4 *)(*DAT_037fe7e4 + DAT_037fe7ec) = param_1;

  *(undefined2 *)(*piVar1 + DAT_037fe7f4) = param_2;

  *(undefined2 *)(*piVar1 + DAT_037fe7f8) = param_2;

  *(undefined4 *)(*piVar1 + DAT_037fe7e8) = uVar2;

  return;

}





/* thunk_MIi_CpuClear16 @ 0x023069FC */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fe800. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fe804/* 0x037FF31C = MIi_CpuClear16 */)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02306A00 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fe800. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fe804)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02306A08 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fe80c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fe810/* 0x037FF31C = MIi_CpuClear16 */)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02306A0C */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fe80c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fe810)();

  return;

}





/* DiagBaseBand @ 0x02306A14 */



void DiagBaseBand(void)



{

  short sVar1;

  short sVar2;

  uint uVar3;

  uint uVar4;

  int iVar5;

  uint uVar6;

  int local_18;

  

  if (*(short *)(*DAT_037fe89c/*0x0380FFF4*/ + DAT_037fe8a0) == 5) {

    local_18 = DAT_037fe8a4;

  }

  else {

    local_18 = DAT_037fe8a8;

  }

  sVar1 = 0xff;

  j = 0;

  do {

    BBP_Write(j,sVar1);

    j = j + 1;

    sVar1 = sVar1 + -1;

  } while (j < 0x69);

  sVar1 = 0xff;

  i = 0;

  j = 0;

  for (i = 0; uVar6 = j, i < 0x69; i = i + 1) {

    if (uVar3 == *(ushort *)(local_18 + i * 2)) {

      i = i + 1;

    }

    else {

      sVar2 = BBP_Read(uVar3);

      if ((sVar2 != sVar1) && (uVar6 = uVar4 + 1, 0x20 < uVar4)) break;

    }

    sVar1 = sVar1 + -1;

    uVar4 = uVar6;

  }

  if (uVar6 != 0) {

    *(ushort *)(*DAT_037fe89c + DAT_037fe8ac) = *(ushort *)(*DAT_037fe89c + DAT_037fe8ac) | 8;

  }

  return;

}





/* DiagMacDmaMain @ 0x02306AB0 */



uint DiagMacDmaMain(short *param_1,uint param_2)



{

  uint uVar1;

  uint uVar2;

  short sVar3;

  short *psVar4;

  short *psVar5;

  uint uVar6;

  uint uVar7;

  uint local_18;

  

  uVar6 = 0;

  if (DAT_037fe9bc <= param_2) {

    param_2 = DAT_037fe9bc;

  }

  *DAT_037fe9c4/*HW_0x04808050*/ = (short)DAT_037fe9c0;

  *DAT_037fe9cc/*HW_0x04808052*/ = (short)DAT_037fe9c8;

  *DAT_037fe9d4/*HW_0x04808062*/ = (short)DAT_037fe9d0;

  psVar5 = param_1;

  sVar3 = 0;

  for (uVar2 = 0; psVar4 = DAT_037fe9d8/*HW_0x04804000*/, uVar1 = param_2, uVar2 < param_2; uVar2 = uVar2 + 2) {

    *psVar5 = sVar3;

    psVar5 = psVar5 + 1;

    sVar3 = sVar3 + -1;

  }

  while (uVar2 = DAT_037fe9bc, psVar4 < DAT_037fe9dc/*HW_0x04806000*/) {

    if (DAT_037fe9dc < (short *)((int)psVar4 + param_2)) {

      i = (int)DAT_037fe9dc - (int)psVar4;

    }

    DMA_Write(psVar4,param_1,i);

    sVar3 = 0;

    psVar5 = psVar4;

    for (uVar2 = 0; uVar2 < i; uVar2 = uVar2 + 2) {

      uVar7 = uVar6;

      if ((sVar3 != *psVar5) && (uVar7 = uVar6 + 1, 0x20 < uVar6)) goto LAB_037fe99e;

      psVar5 = psVar5 + 1;

      sVar3 = sVar3 + -1;

      uVar6 = uVar7;

    }

    psVar4 = (short *)((int)psVar4 + i);

  }

  i = 0;

  psVar5 = DAT_037fe9d8;

  sVar3 = 0;

  do {

    *psVar5 = sVar3;

    psVar5 = psVar5 + 1;

    i = i + 2;

    sVar3 = sVar3 + -1;

  } while (i < uVar2);

  sVar3 = 0;

  local_18 = 0;

  uVar2 = param_2;

  uVar7 = uVar6;

  for (psVar5 = DAT_037fe9d8; psVar5 < DAT_037fe9dc; psVar5 = (short *)((int)psVar5 + uVar2)) {

    if (DAT_037fe9dc < (short *)((int)psVar5 + param_2)) {

      uVar2 = (int)DAT_037fe9dc - (int)psVar5;

    }

    DMA_Read(param_1,psVar5,uVar2);

    psVar4 = param_1;

    i = uVar7;

    for (uVar6 = local_18; uVar7 = i, uVar6 < uVar2; uVar6 = uVar6 + 2) {

      if ((*psVar4 != sVar3) && (uVar7 = i + 1, 0x20 < i)) goto LAB_037fe99e;

      sVar3 = sVar3 + -1;

      psVar4 = psVar4 + 1;

      i = uVar7;

    }

  }

LAB_037fe99e:

  if (uVar7 != 0) {

    *(ushort *)(*DAT_037fe9e0/*0x0380FFF4*/ + DAT_037fe9e4) = *(ushort *)(*DAT_037fe9e0 + DAT_037fe9e4) | 4;

  }

  return uVar7;

}





/* DiagMacDma @ 0x02306BE8 */



void DiagMacDma(void)



{

  int iVar1;

  int iVar2;

  

  iVar1 = thunk_AllocateHeapBuf(*DAT_037fea30/*0x0380FFF4*/ + DAT_037fea34,DAT_037fea38);

  if (iVar1 != 0) {

    iVar2 = DiagMacDmaMain(iVar1 + 0x10,0xf6);

    if (iVar2 == 0) {

      thunk_ReleaseHeapBuf(*DAT_037fea30 + DAT_037fea34,iVar1);

    }

    else {

      thunk_ReleaseHeapBuf(*DAT_037fea30 + DAT_037fea34,iVar1);

    }

  }

  return;

}





/* DiagMacMemory @ 0x02306C3C */



void DiagMacMemory(void)



{

  uint i;

  uint uVar2;

  ushort *puVar3;

  uint uVar4;

  uint uVar5;

  

  uVar2 = DAT_037feaa8;

  uVar5 = 0;

  uVar4 = DAT_037feaa4;

  puVar3 = DAT_037feaa0/*HW_0x04804000*/;

  do {

    *puVar3 = (ushort)uVar4;

    puVar3 = puVar3 + 1;

    uVar5 = uVar5 + 2;

    uVar4 = uVar4 - 1 & 0xffff;

  } while (uVar5 < i);

  uVar5 = 0;

  i = 0;

  uVar4 = DAT_037feaa4;

  puVar3 = DAT_037feaa0;

  while ((uVar1 = i, uVar5 < DAT_037feaa8 &&

         ((*puVar3 == uVar4 || (uVar1 = i + 1, i < 0x21))))) {

    uVar5 = uVar5 + 2;

    puVar3 = puVar3 + 1;

    uVar4 = uVar4 - 1 & 0xffff;

    uVar2 = uVar1;

  }

  if (uVar1 != 0) {

    *(ushort *)(*DAT_037feaac/*0x0380FFF4*/ + DAT_037feab0) = *(ushort *)(*DAT_037feaac + DAT_037feab0) | 2;

  }

  return;

}





/* DiagMacRegister @ 0x02306CB4 */



void DiagMacRegister(void)



{

  int iVar1;

  int iVar2;

  int iVar3;

  uint i;

  uint uVar5;

  uint uVar6;

  uint uVar7;

  

  iVar1 = DAT_037feb54;

  uVar6 = DAT_037feb50;

  i = 0;

  uVar5 = DAT_037feb50;

  do {

    *(ushort *)((uint)*(ushort *)(iVar1 + i * 4) + DAT_037feb58/*HW_0x04808000*/) =

         (ushort)uVar5 & *(ushort *)(iVar1 + i * 4 + 2);

    iVar3 = DAT_037feb58;

    iVar2 = DAT_037feb54;

    uVar5 = uVar5 + uVar6 & 0xffff;

    i = i + 1;

  } while (i < 5);

  uVar6 = DAT_037feb50;

  uVar5 = 0;

  for (i = 0; i < 5; i = i + 1) {

    uVar7 = uVar5;

    if (((uint)*(ushort *)((uint)*(ushort *)(DAT_037feb54 + uVar4 * 4) + DAT_037feb58) !=

         (i & *(ushort *)(DAT_037feb54 + uVar4 * 4 + 2))) && (uVar7 = uVar5 + 1, 0x20 < uVar5))

    goto LAB_037feb34;

    i = i + DAT_037feb50 & 0xffff;

    uVar5 = uVar7;

  }

  i = 0;

  while ((uVar7 = uVar5, i < 5 &&

         ((uVar4 = (uint)*(ushort *)(iVar2 + i * 4), *(undefined2 *)(uVar4 + iVar3) = 0,

          *(short *)(uVar4 + iVar3) == 0 || (uVar7 = uVar5 + 1, uVar5 < 0x21))))) {

    i = i + 1;

    uVar5 = uVar7;

  }

LAB_037feb34:

  if (uVar7 != 0) {

    *(ushort *)(*DAT_037feb5c/*0x0380FFF4*/ + DAT_037feb60) = *(ushort *)(*DAT_037feb5c + DAT_037feb60) | 1;

  }

  return;

}





/* ReleaseIntr @ 0x02306D64 */



void ReleaseIntr(void)



{

  thunk_OS_DisableIrqMask(DAT_037feb7c);

  thunk_OS_SetIrqFunction(DAT_037feb7c,0);

  return;

}





/* thunk_OS_SetIrqFunction @ 0x02306D80 */



void thunk_OS_SetIrqFunction(void)



{

                    /* WARNING: Could not recover jumptable at 0x037feb88. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037feb8c/* 0x037FDB15 = OS_SetIrqFunction */)();

  return;

}





/* thunk_OS_SetIrqFunction @ 0x02306D84 */



void thunk_OS_SetIrqFunction(void)



{

                    /* WARNING: Could not recover jumptable at 0x037feb88. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037feb8c)();

  return;

}





/* InitializeIntr @ 0x02306D90 */



void InitializeIntr(void)



{

  thunk_OS_SetIrqFunction(DAT_037feba8,DAT_037febac/*0x037FBF31*/);

  thunk_OS_EnableIrqMask(DAT_037feba8);

  return;

}





/* CheckKeyTxEndMain @ 0x02306DB0 */



undefined4 CheckKeyTxEndMain(short *param_1)



{

  if (((*param_1 != 0) && ((**(ushort **)(param_1 + 4) & 1) != 0)) &&

     ((((uint)*(ushort **)(param_1 + 4) & DAT_037febe8) >> 1 | DAT_037febec) != (uint)*DAT_037febf0/*HW_0x04808098*/)

     ) {

    TxEndKeyData();

    return 1;

  }

  return 0;

}





/* MultiPollRevicedClearSeq @ 0x02306DF4 */



/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */



void MultiPollRevicedClearSeq(void)



{

  ushort uVar1;

  ushort uVar2;

  uint uVar3;

  ushort *puVar4;

  int iVar5;

  

  puVar4 = _wifi_util_56;

  uVar3 = DAT_037fec30;

  iVar5 = *DAT_037fec28/*0x0380FFF4*/ + DAT_037fec2c;

  uVar1 = *(ushort *)(iVar5 + 0xa6);

  if (uVar1 != DAT_037fec30) {

    uVar2 = *_wifi_util_56;

    *_wifi_util_56 = uVar1;

    *puRam037fec38 = *puRam037fec38 | 0x80;

    *puVar4 = uVar2;

    *(short *)(iVar5 + 0xa6) = (short)uVar3;

  }

  return;

}





/* MultiPollRevicedClearSeq_part_40 @ 0x02306E34 */



void MultiPollRevicedClearSeq_part_40(undefined4 param_1,undefined4 param_2,int param_3)



{

  undefined2 unaff_r4;

  undefined2 *unaff_r6;

  

  *(undefined2 *)(param_3 + 4) = unaff_r4;

  *unaff_r6 = 0;

  *DAT_037fec48/*HW_0x04808010*/ = (short)DAT_037fec44;

  return;

}





/* CAM_InitElement @ 0x02306E4C */



void CAM_InitElement(uint param_1,undefined4 param_2)



{

  short *psVar1;

  int iVar2;

  int iVar3;

  

  iVar2 = *(int *)(*DAT_037fecc0/*0x0380FFF4*/ + DAT_037fecc4);

  iVar3 = iVar2 + param_1 * 0x1c;

  if (*(short *)(iVar2 + param_1 * 0x1c) == 0) {

    psVar1 = (short *)(*DAT_037fecc0 + DAT_037fecc8);

    *psVar1 = *psVar1 + 1;

  }

  thunk_MIi_CpuClear16(0,iVar3,0x1a);

  CAM_SetPowerMgtMode(param_1 & 0xffff,0);

  CAM_SetAwake(param_1);

  WSetMacAdrs1(iVar3 + 4,param_2);

  *(short *)(iVar3 + 0x14) = (short)DAT_037feccc;

  *(undefined2 *)(iVar3 + 0x10) = *(undefined2 *)(*DAT_037fecc0 + DAT_037fecd0);

  *(undefined2 *)(iVar3 + 0x18) = *(undefined2 *)(iVar3 + 0x1a);

  CAM_SetStaState(param_1 & 0xffff,0x20);

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02306ED4 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fecd8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fecdc/* 0x037FF31C = MIi_CpuClear16 */)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02306ED8 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fecd8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fecdc)();

  return;

}





/* InitCAM @ 0x02306EE0 */



void InitCAM(void)



{

  ushort uVar1;

  int ctx;

  uint uVar3;

  undefined2 *puVar4;

  int iVar5;

  

  ctx = *DAT_037fed30/*0x0380FFF4*/;

  iVar5 = *(int *)(iVar2 + DAT_037fed34);

  puVar4 = (undefined2 *)(iVar2 + DAT_037fed38);

  uVar1 = *(ushort *)(iVar2 + DAT_037fed3c);

  for (uVar3 = 1; uVar3 < uVar1; uVar3 = uVar3 + 1) {

    thunk_MIi_CpuClear16(0,iVar5 + uVar3 * 0x1c,0x1a);

  }

  *puVar4 = 1;

  puVar4[1] = 0;

  puVar4[2] = 1;

  puVar4[3] = (short)DAT_037fed40;

  puVar4[4] = 0;

  puVar4[5] = 1;

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02306F44 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fed48. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fed4c/* 0x037FF31C = MIi_CpuClear16 */)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02306F48 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fed48. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fed4c)();

  return;

}





/* InitializeCAM @ 0x02306F50 */



void InitializeCAM(void)



{

  undefined2 uVar1;

  uint uVar2;

  uint uVar3;

  int iVar4;

  

  iVar4 = *(int *)(*DAT_037fedbc/*0x0380FFF4*/ + DAT_037fedc0);

  uVar3 = (uint)*(ushort *)(*DAT_037fedbc + DAT_037fedc4);

  thunk_MIi_CpuClear16(0,iVar4,uVar3 * 0x1c);

  thunk_MIi_CpuClear16(0,*DAT_037fedbc + DAT_037fedc8,0xc);

  uVar1 = (undefined2)DAT_037fedcc;

  *(undefined2 *)(iVar4 + 0x1a) = uVar1;

  for (uVar2 = 1; uVar2 < uVar3; uVar2 = uVar2 + 1) {

    *(undefined2 *)(iVar4 + uVar2 * 0x1c + 0x1a) = uVar1;

  }

  CAM_InitElement(0,DAT_037fedd0);

  CAM_SetStaState(0,0x40);

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02306FD4 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fedd8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037feddc/* 0x037FF31C = MIi_CpuClear16 */)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02306FD8 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fedd8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037feddc)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02306FE0 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fede4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fede8/* 0x037FF31C = MIi_CpuClear16 */)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02306FE4 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037fede4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037fede8)();

  return;

}





/* CAM_TimerTask @ 0x02306FEC */



void CAM_TimerTask(void)



{

  ushort uVar1;

  ushort uVar2;

  ushort *puVar3;

  ushort *puVar4;

  int iVar5;

  uint uVar6;

  uint uVar7;

  

  iVar5 = *DAT_037fee9c/*0x0380FFF4*/;

  uVar2 = *(ushort *)(iVar5 + DAT_037feea4);

  i = 0;

  uVar6 = 1;

  puVar4 = *(ushort **)(iVar5 + DAT_037feea0);

  do {

    puVar3 = puVar4 + 0xe;

    if (*(ushort *)(iVar5 + DAT_037feeb4) <= uVar6) {

      return;

    }

    if (*puVar3 != 0) {

      uVar1 = puVar4[0x1a];

      if (((uVar1 != 0) && (uVar1 != DAT_037feea8)) && (puVar4[0x1a] = uVar1 - 1, puVar4[0x1a] == 0)

         ) {

        if (0x1f < *puVar3) {

          DeleteTxFrames(uVar6);

          if (*(short *)(iVar5 + DAT_037feeac) == 1) {

            if (0x20 < *puVar3) {

              MLME_IssueDeAuthIndication(puVar4 + 0x10,1);

            }

          }

          else if (uVar6 == *(ushort *)(iVar5 + DAT_037feeb0)) {

            thunk_WSetStaState(0x20);

            WClearAids();

            MLME_IssueDeAuthIndication(puVar4 + 0x10,1);

          }

          CAM_SetStaState(uVar6 & 0xffff,0x20);

        }

        *puVar3 = 0;

        *(short *)(iVar5 + DAT_037feea4) = *(short *)(iVar5 + DAT_037feea4) + -1;

      }

      i = i + 1;

      if (uVar2 <= i) {

        return;

      }

    }

    uVar6 = uVar6 + 1;

    puVar4 = puVar3;

  } while( true );

}





/* thunk_WSetStaState @ 0x023070B8 */



void thunk_WSetStaState(void)



{

                    /* WARNING: Could not recover jumptable at 0x037feec0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037feec4/* 0x037FBE79 = WSetStaState */)();

  return;

}





/* thunk_WSetStaState @ 0x023070BC */



void thunk_WSetStaState(void)



{

                    /* WARNING: Could not recover jumptable at 0x037feec0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037feec4)();

  return;

}





/* CAM_ClrTIMElementBitmap @ 0x023070C8 */



void CAM_ClrTIMElementBitmap(int param_1)



{

  int iVar1;

  undefined4 uVar2;

  uint uVar3;

  uint uVar4;

  

  iVar1 = CAM_GetStaState();

  if (iVar1 == 0x40) {

    iVar1 = (uint)*(ushort *)(*DAT_037fef3c/*0x0380FFF4*/ + DAT_037fef40) + DAT_037fef44/*HW_0x0480425C*/;

    uVar2 = thunk_OS_DisableIrqMask(DAT_037fef48);

    if (param_1 == 0) {

      uVar3 = WL_ReadByte(iVar1 + 4);

      WL_WriteByte(iVar1 + 4,uVar3 & 0xfe);

    }

    else {

      uVar3 = CAM_GetAID(param_1);

      iVar1 = iVar1 + 5 + (uVar3 >> 3);

      uVar4 = WL_ReadByte(iVar1);

      WL_WriteByte(iVar1,~(1 << (uVar3 & 7)) & uVar4 & 0xff);

    }

    thunk_OS_EnableIrqMask(uVar2);

  }

  return;

}





/* CAM_SetTIMElementBitmap @ 0x0230714C */



void CAM_SetTIMElementBitmap(int param_1)



{

  byte bVar1;

  int iVar2;

  undefined4 uVar3;

  uint uVar4;

  uint uVar5;

  

  iVar2 = CAM_GetStaState();

  if (iVar2 == 0x40) {

    iVar2 = (uint)*(ushort *)(*DAT_037fefbc/*0x0380FFF4*/ + DAT_037fefc0) + DAT_037fefc4/*HW_0x0480425C*/;

    uVar3 = thunk_OS_DisableIrqMask(DAT_037fefc8);

    if (param_1 == 0) {

      bVar1 = WL_ReadByte(iVar2 + 4);

      WL_WriteByte(iVar2 + 4,bVar1 | 1);

    }

    else {

      uVar4 = CAM_GetAID(param_1);

      iVar2 = iVar2 + 5 + (uVar4 >> 3);

      uVar5 = WL_ReadByte(iVar2);

      WL_WriteByte(iVar2,(1 << (uVar4 & 7) | uVar5) & 0xff);

    }

    thunk_OS_EnableIrqMask(uVar3);

  }

  return;

}





/* CAM_GetTbl @ 0x023071CC */



int CAM_GetTbl(int param_1)



{

  return *(int *)(*DAT_037fefdc/*0x0380FFF4*/ + DAT_037fefe0) + param_1 * 0x1c;

}





/* CAM_GetFrameCount @ 0x023071E4 */



undefined2 CAM_GetFrameCount(void)



{

  int iVar1;

  

  iVar1 = CAM_GetTbl();

  return *(undefined2 *)(iVar1 + 0x16);

}





/* CAM_GetAID @ 0x023071F4 */



undefined2 CAM_GetAID(void)



{

  int iVar1;

  

  iVar1 = CAM_GetTbl();

  return *(undefined2 *)(iVar1 + 2);

}





/* CAM_GetTxRate @ 0x02307204 */



undefined4 CAM_GetTxRate(void)



{

  int iVar1;

  undefined4 uVar2;

  

  iVar1 = CAM_GetTbl();

  if ((*(ushort *)(iVar1 + 0x10) & 2) == 0) {

    uVar2 = 10;

  }

  else {

    uVar2 = 0x14;

  }

  return uVar2;

}





/* CAM_GetLastSeqCtrl @ 0x02307224 */



undefined2 CAM_GetLastSeqCtrl(void)



{

  int iVar1;

  

  iVar1 = CAM_GetTbl();

  return *(undefined2 *)(iVar1 + 0x14);

}





/* CAM_GetAuthSeed @ 0x02307234 */



undefined2 CAM_GetAuthSeed(void)



{

  int iVar1;

  

  iVar1 = CAM_GetTbl();

  return *(undefined2 *)(iVar1 + 0xe);

}





/* CAM_GetMacAdrs @ 0x02307244 */



int CAM_GetMacAdrs(void)



{

  int iVar1;

  

  iVar1 = CAM_GetTbl();

  return iVar1 + 4;

}





/* CAM_GetPowerMgtMode @ 0x02307254 */



uint CAM_GetPowerMgtMode(uint param_1)



{

  return (int)(uint)*(ushort *)(*DAT_037ff068/*0x0380FFF4*/ + DAT_037ff06c) >> (param_1 & 0xff) & 1;

}





/* CAM_IsActive @ 0x02307270 */



uint CAM_IsActive(uint param_1)



{

  return (int)(uint)*(ushort *)(*DAT_037ff084/*0x0380FFF4*/ + DAT_037ff088) >> (param_1 & 0xff) & 1;

}





/* CAM_GetStaState @ 0x0230728C */



undefined2 CAM_GetStaState(void)



{

  undefined2 *puVar1;

  

  puVar1 = (undefined2 *)CAM_GetTbl();

  return *puVar1;

}





/* CAM_ReleaseAID @ 0x0230729C */



void CAM_ReleaseAID(undefined4 param_1)



{

  uint uVar1;

  int iVar2;

  ushort *puVar3;

  short *psVar4;

  int ctx;

  

  ctx = *DAT_037ff0e4/*0x0380FFF4*/;

  CAM_ClrTIMElementBitmap();

  uVar1 = CAM_GetAID(param_1);

  iVar2 = CAM_GetTbl(param_1);

  *(undefined2 *)(iVar2 + 2) = 0;

  puVar3 = (ushort *)(iVar5 + DAT_037ff0e8);

  *puVar3 = *puVar3 & ~(ushort)(1 << (uVar1 & 0xff));

  psVar4 = (short *)(iVar5 + DAT_037ff0ec);

  *psVar4 = *psVar4 + -1;

  if (*psVar4 == 0) {

    WDisableTmpttPowerSave();

  }

  return;

}





/* CAM_AllocateAID @ 0x023072F0 */



void CAM_AllocateAID(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)



{

  int *extraout_r1;

  uint uVar1;

  uint unaff_r4;

  int iVar2;

  undefined4 unaff_r6;

  int unaff_r8;

  uint unaff_r9;

  code *UNRECOVERED_JUMPTABLE;

  bool ctx;

  

  ctx = CARRY4(*DAT_037ff154/*0x0380FFF4*/,DAT_037ff158);

  iVar2 = *DAT_037ff154 + DAT_037ff158;

  thunk_OS_DisableIrqMask(DAT_037ff15c);

  if (ctx) {

    *extraout_r1 = (int)extraout_r1 + -0xc06;

  }

  uVar1 = unaff_r9 & param_3 << 4;

  do {

    if ((*(ushort *)(iVar2 + 10) & uVar1) == 0) {

      uVar1 = *(ushort *)(iVar2 + 10) | uVar1;

      if (uVar1 != 0) {

        *(undefined4 *)(unaff_r8 + -4) = 0x37ff120;

        *(int *)(unaff_r8 + -8) = unaff_r8;

        *(undefined4 *)(unaff_r8 + -0xc) = unaff_r6;

        *(int *)(unaff_r8 + -0x10) = iVar2;

        *(undefined4 *)(unaff_r8 + -0x14) = param_4;

      }

      *(short *)(iVar2 + 8) = (short)uVar1 + 1;

      if (*(short *)(iVar2 + 8) == 1) {

        func_0x037fdb00();

      }

      iVar2 = CAM_GetTbl(param_1);

      *(short *)(iVar2 + 2) = (short)unaff_r4;

      thunk_OS_EnableIrqMask(unaff_r6);

      goto code_r0x037ff14c;

    }

    unaff_r4 = unaff_r4 + 1;

    uVar1 = uVar1 << 1;

  } while (unaff_r4 < 0x10);

  thunk_OS_EnableIrqMask(unaff_r6);

  unaff_r4 = 0;

code_r0x037ff14c:

                    /* WARNING: Could not recover jumptable at 0x037ff152. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)(unaff_r4);

  return;

}





/* CAM_AllocateAID_part_14 @ 0x02307304 */



/* WARNING: Control flow encountered bad instruction data */



void CAM_AllocateAID_part_14(undefined4 param_1,int *param_2)



{

  bool in_CY;

  

  if (in_CY) {

    *param_2 = (int)param_2 + -0xc06;

  }

                    /* WARNING: Bad instruction - Truncating control flow here */

  halt_baddata();

}





/* CAM_AllocateAID_part_28 @ 0x02307318 */



/* WARNING: Control flow encountered bad instruction data */



void CAM_AllocateAID_part_28(void)



{

  undefined4 in_r3;

  undefined4 unaff_r5;

  undefined4 unaff_r6;

  int unaff_r8;

  bool in_ZR;

  bool in_CY;

  

  if (in_CY && !in_ZR) {

    *(undefined4 *)(unaff_r8 + -4) = 0x37ff120;

    *(int *)(unaff_r8 + -8) = unaff_r8;

    *(undefined4 *)(unaff_r8 + -0xc) = unaff_r6;

    *(undefined4 *)(unaff_r8 + -0x10) = unaff_r5;

    *(undefined4 *)(unaff_r8 + -0x14) = in_r3;

  }

                    /* WARNING: Bad instruction - Truncating control flow here */

  halt_baddata();

}





/* CAM_UpdateLifeTime @ 0x02307360 */



void CAM_UpdateLifeTime(int param_1)



{

  int iVar1;

  

  iVar1 = *(int *)(*DAT_037ff174/*0x0380FFF4*/ + DAT_037ff178) + param_1 * 0x1c;

  *(undefined2 *)(iVar1 + 0x18) = *(undefined2 *)(iVar1 + 0x1a);

  return;

}





/* CAM_SetAuthSeed @ 0x0230737C */



void CAM_SetAuthSeed(undefined4 param_1,undefined2 param_2)



{

  int iVar1;

  

  iVar1 = CAM_GetTbl();

  *(undefined2 *)(iVar1 + 0xe) = param_2;

  return;

}





/* CAM_SetLastSeqCtrl @ 0x0230738C */



void CAM_SetLastSeqCtrl(undefined4 param_1,undefined2 param_2)



{

  int iVar1;

  

  iVar1 = CAM_GetTbl();

  *(undefined2 *)(iVar1 + 0x14) = param_2;

  return;

}





/* CAM_SetSupRate @ 0x0230739C */



void CAM_SetSupRate(undefined4 param_1,undefined2 param_2)



{

  int iVar1;

  

  iVar1 = CAM_GetTbl();

  *(undefined2 *)(iVar1 + 0x10) = param_2;

  return;

}





/* CAM_SetCapaInfo @ 0x023073AC */



void CAM_SetCapaInfo(undefined4 param_1,undefined2 param_2)



{

  int iVar1;

  

  iVar1 = CAM_GetTbl();

  *(undefined2 *)(iVar1 + 0xc) = param_2;

  return;

}





/* CAM_SetAwake @ 0x023073BC */



/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */



void CAM_SetAwake(uint param_1)



{

  *(ushort *)(*DAT_037ff1d0/*0x0380FFF4*/ + _wifi_util_59) =

       *(ushort *)(*DAT_037ff1d0 + _wifi_util_59) | (ushort)(1 << (param_1 & 0xff));

  return;

}





/* CAM_SetAwake_part_18 @ 0x023073D4 */



void CAM_SetAwake_part_18(void)



{

  int iVar1;

  

  iVar1 = CAM_GetStaState();

  if (iVar1 == 0x40) {

    *(ushort *)(*DAT_037ff1fc/*0x0380FFF4*/ + DAT_037ff200) = *(ushort *)(*DAT_037ff1fc + DAT_037ff200) & 0xfffe;

  }

  return;

}





/* CAM_SetDoze @ 0x023073D8 */



void CAM_SetDoze(uint param_1)



{

  int iVar1;

  

  iVar1 = CAM_GetStaState();

  if (iVar1 == 0x40) {

    *(ushort *)(*DAT_037ff1fc + DAT_037ff200) =

         *(ushort *)(*DAT_037ff1fc + DAT_037ff200) & ~(ushort)(1 << (param_1 & 0xff));

  }

  return;

}





/* CAM_SetPowerMgtMode @ 0x02307404 */



/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */



void CAM_SetPowerMgtMode(uint param_1,int param_2)



{

  int iVar1;

  

  iVar1 = *DAT_037ff23c/*0x0380FFF4*/ + DAT_037ff240;

  *(ushort *)(iVar1 + 2) =

       *(ushort *)(iVar1 + 2) & ~(ushort)(1 << (param_1 & 0xff)) |

       (ushort)(param_2 << (param_1 & 0xff));

  if ((*(ushort *)(iVar1 + 2) & ~*(ushort *)(iVar1 + 6)) == 0) {

    *puRam037ff248 = 8;

  }

  else {

    *_wifi_util_61 = 8;

  }

  return;

}





/* CAM_SetPowerMgtMode_part_40 @ 0x02307444 */



void CAM_SetPowerMgtMode_part_40(undefined4 param_1,undefined2 param_2)



{

  int iVar1;

  undefined2 unaff_r4;

  int unaff_r5;

  undefined2 unaff_r6;

  

  *(undefined2 *)(unaff_r5 + 4) = unaff_r4;

  *(undefined2 *)(unaff_r5 + 4) = unaff_r6;

  iVar1 = CAM_GetTbl(0);

  *(undefined2 *)(iVar1 + 10) = param_2;

  return;

}





/* CAM_SetRSSI @ 0x0230744C */



void CAM_SetRSSI(undefined4 param_1,undefined2 param_2)



{

  int iVar1;

  

  iVar1 = CAM_GetTbl();

  *(undefined2 *)(iVar1 + 10) = param_2;

  return;

}





/* CAM_SetStaState @ 0x0230745C */



void CAM_SetStaState(uint param_1,uint param_2)



{

  int *piVar1;

  undefined4 uVar2;

  int iVar3;

  undefined2 *puVar4;

  

  uVar2 = thunk_OS_DisableIrqMask(DAT_037ff2d8);

  if (param_2 < 0x40) {

    CAM_SetAwake(param_1);

    ctx = DAT_037ff2dc/*0x0380FFF4*/;

    *(ushort *)(*DAT_037ff2dc + DAT_037ff2e0) =

         *(ushort *)(*DAT_037ff2dc + DAT_037ff2e0) | (ushort)(1 << (param_1 & 0xff));

    if ((*(short *)(*ctx + DAT_037ff2e4) == 1) && (iVar3 = CAM_GetStaState(param_1), iVar3 == 0x40))

    {

      CAM_ReleaseAID(param_1);

    }

  }

  else {

    *(ushort *)(*DAT_037ff2dc + DAT_037ff2e0) =

         *(ushort *)(*DAT_037ff2dc + DAT_037ff2e0) & ~(ushort)(1 << (param_1 & 0xff));

    iVar3 = CAM_GetPowerMgtMode(param_1);

    if (iVar3 != 0) {

      CAM_SetDoze(param_1);

    }

  }

  puVar4 = (undefined2 *)CAM_GetTbl(param_1);

  *puVar4 = (short)param_2;

  thunk_OS_EnableIrqMask(uVar2);

  return;

}





/* CAM_DecFrameCount @ 0x023074E8 */



void CAM_DecFrameCount(int param_1)



{

  undefined2 uVar1;

  int iVar2;

  undefined4 uVar3;

  

  uVar1 = *(undefined2 *)(param_1 + 2);

  iVar2 = CAM_GetTbl(uVar1);

  uVar3 = thunk_OS_DisableIrqMask(DAT_037ff328);

  if ((*(short *)(*DAT_037ff32c/*0x0380FFF4*/ + DAT_037ff330) == 1) && (*(short *)(iVar2 + 0x16) == 1)) {

    CAM_ClrTIMElementBitmap(uVar1);

  }

  *(short *)(iVar2 + 0x16) = *(short *)(iVar2 + 0x16) + -1;

  thunk_OS_EnableIrqMask(uVar3);

  return;

}





/* CAM_IncFrameCount @ 0x02307534 */



/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */



void CAM_IncFrameCount(int param_1)



{

  undefined2 uVar1;

  int iVar2;

  undefined4 uVar3;

  

  uVar1 = *(undefined2 *)(param_1 + 2);

  iVar2 = CAM_GetTbl(uVar1);

  uVar3 = thunk_OS_DisableIrqMask(DAT_037ff378);

  if ((*(short *)(*_wifi_set_14 + iRam037ff380) == 1) && (*(short *)(iVar2 + 0x16) == 0)) {

    CAM_SetTIMElementBitmap(uVar1);

  }

  *(short *)(iVar2 + 0x16) = *(short *)(iVar2 + 0x16) + 1;

  thunk_OS_EnableIrqMask(uVar3);

  *(undefined2 *)(iVar2 + 0x18) = *(undefined2 *)(iVar2 + 0x1a);

  return;

}





/* CAM_IncFrameCount_part_48 @ 0x0230757C */



/* WARNING: Removing unreachable block (ram,0x037ff380) */



void CAM_IncFrameCount_part_48(uint param_1,undefined4 param_2)



{

  undefined4 uVar1;

  int iVar2;

  bool in_ZR;

  

                    /* WARNING: Could not recover jumptable at 0x037ff37c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  if (!in_ZR) {

    iVar2 = *DAT_037ff3c0/*0x0380FFF4*/ + DAT_037ff3c4;

    uVar1 = thunk_OS_DisableIrqMask(DAT_037ff3c8);

    if (*(short *)(iVar2 + 8) == 0) {

      CAM_SetTIMElementBitmap(0);

    }

    thunk_MoveHeapBuf(param_1,iVar2,param_2);

    thunk_OS_EnableIrqMask(uVar1);

    return;

  }

  (*(code *)(param_1 | 0x3d0))();

  return;

}





/* CAM_AddBcFrame @ 0x02307584 */



void CAM_AddBcFrame(undefined4 param_1,undefined4 param_2)



{

  undefined4 uVar1;

  int iVar2;

  

  iVar2 = *DAT_037ff3c0 + DAT_037ff3c4;

  uVar1 = thunk_OS_DisableIrqMask(DAT_037ff3c8);

  if (*(short *)(iVar2 + 8) == 0) {

    CAM_SetTIMElementBitmap(0);

  }

  thunk_MoveHeapBuf(param_1,iVar2,param_2);

  thunk_OS_EnableIrqMask(uVar1);

  return;

}





/* thunk_MoveHeapBuf @ 0x023075CC */



void thunk_MoveHeapBuf(void)



{

                    /* WARNING: Could not recover jumptable at 0x037ff3d4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037ff3d8/* 0x037FB6A1 = MoveHeapBuf */)();

  return;

}





/* thunk_MoveHeapBuf @ 0x023075D0 */



void thunk_MoveHeapBuf(void)



{

                    /* WARNING: Could not recover jumptable at 0x037ff3d4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037ff3d8)();

  return;

}





/* CAM_SearchAdd @ 0x023075DC */



undefined4 CAM_SearchAdd(uint param_1,undefined4 *param_2,uint param_3,uint param_4)



{

  int iVar1;

  uint uVar2;

  undefined4 uVar3;

  undefined4 *puVar4;

  uint uVar5;

  uint unaff_r4;

  short *unaff_r5;

  int *unaff_r6;

  uint uVar6;

  undefined4 unaff_r8;

  undefined4 unaff_r9;

  uint *unaff_r11;

  undefined4 in_r12;

  undefined4 *puVar7;

  uint in_lr;

  bool in_NG;

  bool in_ZR;

  bool in_CY;

  bool in_OV;

  undefined1 auStack_20 [12];

  

  puVar7 = (undefined4 *)auStack_20;

  if (in_NG) {

    puRam037ff3e0 = unaff_r11;

    puRam037ff3e4 = auStack_20;

    uRam037ff3e8 = in_lr;

  }

  if (!in_CY || in_ZR) {

    *(undefined4 *)(param_1 - 4) = in_r12;

    *(uint **)(param_1 - 8) = unaff_r11;

    *(int **)(param_1 - 0xc) = unaff_r6;

    *(uint *)(param_1 - 0x10) = param_3;

    *(undefined4 **)(param_1 - 0x14) = param_2;

  }

  puVar4 = param_2;

  if (in_CY) {

    puVar4 = (undefined4 *)((int)param_2 - 0x809);

    *param_2 = unaff_r8;

    *(uint *)(param_1 - 4) = in_lr;

    *(short **)(param_1 - 8) = unaff_r5;

    *(uint *)(param_1 - 0xc) = param_1;

    puVar7 = (undefined4 *)(param_1 & (uint)puVar4);

  }

  if (in_NG) {

    unaff_r11[-1] = 0x37ff400;

    unaff_r11[-2] = in_lr;

    unaff_r11[-3] = (uint)puVar7;

    unaff_r11[-4] = (uint)unaff_r6;

    unaff_r11[-5] = param_4;

    unaff_r11[-6] = param_3;

    unaff_r11 = unaff_r11 + -7;

    *unaff_r11 = (uint)puVar4;

  }

  if (in_CY) {

    puVar4[-1] = in_lr;

    puVar4[-2] = in_r12;

    puVar4[-3] = unaff_r11;

    puVar4[-4] = unaff_r9;

    puVar4[-5] = unaff_r6;

    puVar4[-6] = param_1;

  }

  if (in_OV) {

    return *(undefined4 *)(unaff_r5 + -0xe);

  }

  uVar6 = 0;

  puVar7[1] = 0;

  for (; unaff_r4 < *(ushort *)((int)unaff_r6 + 6); unaff_r4 = unaff_r4 + 1) {

    if (unaff_r5[0xe] == 0) {

      if (uVar6 == 0) {

        uVar6 = unaff_r4;

      }

    }

    else {

      iVar1 = MatchMacAdrs(unaff_r5 + 0x10,*puVar7);

      if (iVar1 != 0) goto LAB_037ff498;

      puVar7[1] = puVar7[1] + 1;

      param_1 = *puRam037ff4a0;

      if ((uint)*(ushort *)(param_1 + iRam037ff4a8) <= (uint)puVar7[1]) break;

    }

    unaff_r5 = unaff_r5 + 0xe;

  }

  if (uVar6 != 0) {

    unaff_r4 = uVar6;

  }

  if (*(ushort *)(param_1 + iRam037ff4ac) <= unaff_r4) {

    unaff_r4 = 0;

    uVar6 = uRam037ff4b0;

    for (uVar5 = 1; uVar5 < *(ushort *)((int)unaff_r6 + 6); uVar5 = uVar5 + 1) {

      iVar1 = *unaff_r6 + uVar5 * 0x1c;

      if (((*(ushort *)(*unaff_r6 + uVar5 * 0x1c) < 0x30) && (*(short *)(iVar1 + 0x16) == 0)) &&

         (uVar2 = (uint)*(ushort *)(iVar1 + 0x18), uVar2 < uVar6)) {

        unaff_r4 = uVar5;

        uVar6 = uVar2;

      }

    }

    if (unaff_r4 == 0) {

      unaff_r4 = 0xff;

      goto LAB_037ff498;

    }

  }

  CAM_InitElement(unaff_r4,*puVar7);

LAB_037ff498:

                    /* WARNING: Could not recover jumptable at 0x037ff49e. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  uVar3 = (*(code *)puVar7[7])(unaff_r4);

  return uVar3;

}





/* CAM_SearchAdd_part_4 @ 0x023075E0 */



/* WARNING: Control flow encountered bad instruction data */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */



undefined4 CAM_SearchAdd_part_4(uint param_1,undefined4 *param_2,uint param_3,uint param_4)



{

  undefined4 *puVar1;

  int unaff_r5;

  uint unaff_r6;

  undefined4 unaff_r8;

  undefined4 unaff_r9;

  uint *unaff_r11;

  undefined4 in_r12;

  uint in_lr;

  bool in_NG;

  bool in_ZR;

  bool in_CY;

  bool in_OV;

  

  if (in_NG) {

    _wifi_set_15 = unaff_r11;

    puRam037ff3e4 = (undefined1 *)register0x00000054;

    uRam037ff3e8 = in_lr;

  }

  if (!in_CY || in_ZR) {

    *(undefined4 *)(param_1 - 4) = in_r12;

    *(uint **)(param_1 - 8) = unaff_r11;

    *(uint *)(param_1 - 0xc) = unaff_r6;

    *(uint *)(param_1 - 0x10) = param_3;

    *(undefined4 **)(param_1 - 0x14) = param_2;

  }

  puVar1 = param_2;

  if (in_CY) {

    puVar1 = (undefined4 *)((int)param_2 - 0x809);

    *param_2 = unaff_r8;

    *(uint *)(param_1 - 4) = in_lr;

    *(int *)(param_1 - 8) = unaff_r5;

    *(uint *)(param_1 - 0xc) = param_1;

    register0x00000054 = (BADSPACEBASE *)(param_1 & (uint)puVar1);

  }

  if (in_NG) {

    unaff_r11[-1] = 0x37ff400;

    unaff_r11[-2] = in_lr;

    unaff_r11[-3] = (uint)register0x00000054;

    unaff_r11[-4] = unaff_r6;

    unaff_r11[-5] = param_4;

    unaff_r11[-6] = param_3;

    unaff_r11 = unaff_r11 + -7;

    *unaff_r11 = (uint)puVar1;

  }

  if (in_CY) {

    puVar1[-1] = in_lr;

    puVar1[-2] = in_r12;

    puVar1[-3] = unaff_r11;

    puVar1[-4] = unaff_r9;

    puVar1[-5] = unaff_r6;

    puVar1[-6] = param_1;

  }

  if (!in_OV) {

                    /* WARNING: Bad instruction - Truncating control flow here */

    halt_baddata();

  }

  return *(undefined4 *)(unaff_r5 + -0x1c);

}





/* CAM_SearchAdd_part_9C @ 0x02307678 */



void CAM_SearchAdd_part_9C(uint param_1,uint param_2,int param_3,uint param_4,undefined4 param_5)



{

  int iVar1;

  uint unaff_r4;

  uint unaff_r5;

  int unaff_r7;

  code *UNRECOVERED_JUMPTABLE;

  

  do {

    if (param_1 < unaff_r5) {

      unaff_r4 = param_2;

      unaff_r5 = param_1;

    }

    do {

      param_2 = param_2 + 1;

      if (param_4 <= param_2) {

        if (unaff_r4 == 0) {

          unaff_r4 = 0xff;

        }

        else {

          CAM_InitElement(unaff_r4,param_5);

        }

                    /* WARNING: Could not recover jumptable at 0x037ff49e. Too many branches */

                    /* WARNING: Treating indirect jump as call */

        (*UNRECOVERED_JUMPTABLE)(unaff_r4);

        return;

      }

      iVar1 = param_3 + unaff_r7 * param_2;

    } while ((0x2f < *(ushort *)(param_3 + unaff_r7 * param_2)) || (*(short *)(iVar1 + 0x16) != 0));

    param_1 = (uint)*(ushort *)(iVar1 + 0x18);

  } while( true );

}





/* CAM_Search @ 0x023076B4 */



uint CAM_Search(ushort *param_1)



{

  int iVar1;

  uint uVar2;

  short *psVar3;

  uint i;

  

  uVar2 = 1;

  if ((*param_1 & 1) == 0) {

    iVar1 = *DAT_037ff518/*0x0380FFF4*/;

    if (1 < *(ushort *)(iVar1 + DAT_037ff51c)) {

      i = 0;

      psVar3 = *(short **)(iVar1 + DAT_037ff520);

      for (; uVar2 < *(ushort *)(iVar1 + DAT_037ff524); uVar2 = uVar2 + 1) {

        if (psVar3[0xe] != 0) {

          iVar1 = MatchMacAdrs(psVar3 + 0x10,param_1);

          if (iVar1 != 0) {

            return uVar2;

          }

          i = i + 1;

          iVar1 = *DAT_037ff518;

          if (*(ushort *)(iVar1 + DAT_037ff51c) <= i) break;

        }

        psVar3 = psVar3 + 0xe;

      }

    }

    uVar2 = 0xff;

  }

  else {

    result = 0;

  }

  return result;

}





/* WaitLoop_BbpAccess @ 0x02307758 */



undefined4 WaitLoop_BbpAccess(void)



{

  uint i;

  

  i = 0;

  while( true ) {

    if (DAT_037ff584 <= i) {

      return 1;

    }

    if ((*DAT_037ff580/*HW_0x0480815E*/ & 1) == 0) break;

    i = i + 1;

  }

  return 0;

}





/* WaitLoop_ClrAid @ 0x02307788 */



void WaitLoop_ClrAid(void)



{

  do {

    do {

    } while ((*DAT_037ff5b4/*HW_0x0480819C*/ & 1) != 0);

  } while ((((*DAT_037ff5b0/*HW_0x04808214*/ == 6) || (*DAT_037ff5b0 == 5)) || (*DAT_037ff5b0 == 7)) ||

          (*DAT_037ff5b0 == 8));

  return;

}





/* WaitLoop_Waitus @ 0x023077B8 */



void WaitLoop_Waitus(int param_1,undefined4 param_2)



{

  undefined4 i;

  int local_c;

  

  local_c = 1;

  i = thunk__u32_div_f((uint)(DAT_037ff5f4 * param_1) >> 6,DAT_037ff5f8);

  thunk_OS_SetAlarm(*DAT_037ff5fc/*0x0380FFF4*/ + DAT_037ff600,uVar1,0,param_2,&local_c);

  do {

  } while (local_c != 0);

  return;

}





/* thunk__u32_div_f @ 0x02307804 */



void thunk__u32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037ff608. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037ff60c/* 0x03804DB0 = _u32_div_f */)();

  return;

}





/* thunk__u32_div_f @ 0x02307808 */



void thunk__u32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037ff608. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037ff60c)();

  return;

}





/* InitializeCmdIf @ 0x02307830 */



void InitializeCmdIf(void)



{

  *(undefined2 *)(*DAT_037ff63c/*0x0380FFF4*/ + DAT_037ff640) = 0;

  return;

}





/* SendMessageToWmTask @ 0x02307844 */



void SendMessageToWmTask(void)



{

  int *piVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  

  iVar2 = DAT_037ff684;

  ctx = DAT_037ff680/*0x0380FFF4*/;

  iVar3 = *DAT_037ff680;

  iVar4 = *(int *)(iVar3 + DAT_037ff684);

  while ((iVar4 != -1 &&

         (iVar3 = thunk_OS_SendMessage(*(undefined4 *)(iVar3 + DAT_037ff688),iVar4,0), iVar3 != 0))) {

    thunk_DeleteHeapBuf(*piVar1 + iVar2,iVar4);

    iVar3 = *piVar1;

    iVar4 = *(int *)(iVar3 + iVar2);

  }

  return;

}





/* thunk_DeleteHeapBuf @ 0x0230788C */



void thunk_DeleteHeapBuf(void)



{

                    /* WARNING: Could not recover jumptable at 0x037ff694. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037ff698/* 0x037FB551 = DeleteHeapBuf */)();

  return;

}





/* thunk_DeleteHeapBuf @ 0x02307890 */



void thunk_DeleteHeapBuf(void)



{

                    /* WARNING: Could not recover jumptable at 0x037ff694. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037ff698)();

  return;

}





/* InitializeMLME @ 0x023078A0 */



void InitializeMLME(void)



{

  thunk_MIi_CpuClear16(0,*DAT_037ff6c0/*0x0380FFF4*/ + DAT_037ff6c4,0x20);

  return;

}





/* thunk_MIi_CpuClear16 @ 0x023078C8 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037ff6cc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037ff6d0/* 0x037FF31C = MIi_CpuClear16 */)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x023078CC */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037ff6cc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037ff6d0)();

  return;

}





/* MLME_IssueBeaconRecvIndication @ 0x023078D4 */



undefined4 MLME_IssueBeaconRecvIndication(int param_1)



{

  short sVar1;

  undefined4 uVar2;

  int ctx;

  int iVar4;

  uint uVar5;

  int iVar6;

  

  ctx = *DAT_037ff7ac/*0x0380FFF4*/;

  iVar4 = ctx + DAT_037ff7b0;

  iVar3 = thunk_AllocateHeapBuf(iVar3 + DAT_037ff7b4,*(ushort *)(iVar3 + DAT_037ff7b8) + 0x3e);

  if (iVar3 == 0) {

    SetFatalErr(1);

    result = 0;

  }

  else {

    *(undefined2 *)(iVar3 + 0xc) = 0x8d;

    sVar1 = thunk__s32_div_f(*(ushort *)(iVar4 + 0xa0) + 1,2);

    *(short *)(iVar3 + 0xe) = sVar1 + 0x16;

    WL_WriteByte(iVar3 + 0x1f,*(ushort *)(param_1 + 0x12) & 0xff);

    WL_WriteByte(iVar3 + 0x1e,*(ushort *)(param_1 + 0xe) & 0xff);

    WSetMacAdrs1(iVar3 + 0x2e,param_1 + 0x1e);

    *(undefined2 *)(iVar3 + 0x16) = *(undefined2 *)(iVar4 + 0xa0);

    if (*(ushort *)(iVar3 + 0x16) != 0) {

      if ((*(ushort *)(iVar4 + 0xa2) & 1) == 0) {

        thunk_MIi_CpuCopy16(*(undefined4 *)(iVar4 + 0x9c),iVar3 + 0x3c,*(ushort *)(iVar3 + 0x16) + 1)

        ;

      }

      else {

        iVar4 = *(int *)(iVar4 + 0x9c);

        iVar6 = iVar3 + 0x3c;

        for (i = 0; iVar4 = iVar4 + 1, i < *(ushort *)(iVar3 + 0x16); i = i + 1) {

          result = WL_ReadByte(iVar4);

          WL_WriteByte(iVar6,result);

          iVar6 = iVar6 + 1;

        }

      }

    }

    thunk_SendMessageToWmDirect(*DAT_037ff7ac + DAT_037ff7b4,iVar3);

    result = 1;

  }

  return result;

}





/* thunk__s32_div_f @ 0x023079BC */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037ff7c0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037ff7c4/* 0x03804BA4 = _s32_div_f */)();

  return;

}





/* thunk__s32_div_f @ 0x023079C0 */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x037ff7c0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037ff7c4)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x023079C8 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037ff7cc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037ff7d0/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x023079CC */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x037ff7cc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_037ff7d0)();

  return;

}





/* MLME_IssueBeaconSendIndication @ 0x023079D4 */



bool MLME_IssueBeaconSendIndication(void)



{

  int iVar1;

  

  iVar1 = thunk_AllocateHeapBuf(*DAT_037ff814/*0x0380FFF4*/ + DAT_037ff818,0x10);

  if (iVar1 != 0) {

    *(undefined2 *)(iVar1 + 0xc) = 0x8c;

    *(undefined2 *)(iVar1 + 0xe) = 0;

    thunk_SendMessageToWmDirect(*DAT_037ff814 + DAT_037ff818);

  }

  else {

    SetFatalErr(1);

  }

  return iVar1 != 0;

}





/* MLME_IssueBeaconLostIndication @ 0x02307A1C */



bool MLME_IssueBeaconLostIndication(undefined4 param_1)



{

  int iVar1;

  

  iVar1 = thunk_AllocateHeapBuf(*DAT_037ff86c/*0x0380FFF4*/ + DAT_037ff870,0x16);

  if (iVar1 != 0) {

    *(undefined2 *)(iVar1 + 0xc) = 0x8b;

    *(undefined2 *)(iVar1 + 0xe) = 3;

    WSetMacAdrs1(iVar1 + 0x10,param_1);

    thunk_SendMessageToWmDirect(*DAT_037ff86c + DAT_037ff870,iVar1);

  }

  else {

    SetFatalErr(1);

  }

  return iVar1 != 0;

}





/* MLME_IssueDisAssIndication @ 0x02307A74 */



bool MLME_IssueDisAssIndication(undefined4 param_1,undefined2 param_2)



{

  int iVar1;

  

  iVar1 = thunk_AllocateHeapBuf(*DAT_037ff8c4/*0x0380FFF4*/ + DAT_037ff8c8,0x18);

  if (iVar1 != 0) {

    *(undefined2 *)(iVar1 + 0xc) = 0x88;

    *(undefined2 *)(iVar1 + 0xe) = 4;

    WSetMacAdrs1(iVar1 + 0x10,param_1);

    *(undefined2 *)(iVar1 + 0x16) = param_2;

    thunk_SendMessageToWmDirect(*DAT_037ff8c4 + DAT_037ff8c8,iVar1);

  }

  else {

    SetFatalErr(1);

  }

  return iVar1 != 0;

}





/* MLME_IssueReAssIndication @ 0x02307ACC */



undefined4 MLME_IssueReAssIndication(undefined4 param_1,undefined2 param_2,int param_3)



{

  undefined2 uVar1;

  int iVar2;

  undefined4 uVar3;

  uint uVar4;

  

  iVar2 = thunk_AllocateHeapBuf(*DAT_037ff960/*0x0380FFF4*/ + DAT_037ff964,0x3a);

  if (iVar2 == 0) {

    SetFatalErr(1);

    result = 0;

  }

  else {

    *(undefined2 *)(iVar2 + 0xc) = 0x87;

    *(undefined2 *)(iVar2 + 0xe) = 0x15;

    WSetMacAdrs1(iVar2 + 0x10,param_1);

    *(undefined2 *)(iVar2 + 0x16) = param_2;

    uVar1 = WL_ReadByte(param_3 + 1);

    *(undefined2 *)(iVar2 + 0x18) = uVar1;

    for (i = 0; (i < *(ushort *)(iVar2 + 0x18) && (i < 0x20)); i = i + 1) {

      result = WL_ReadByte(param_3 + 2 + i);

      WL_WriteByte(iVar2 + 0x1a + i,result);

    }

    for (; i < 0x20; i = i + 1) {

      WL_WriteByte(iVar2 + 0x1a + uVar4,0);

    }

    thunk_SendMessageToWmDirect(*DAT_037ff960 + DAT_037ff964,iVar2);

    result = 1;

  }

  return result;

}





/* MLME_IssueAssIndication @ 0x02307B68 */



undefined4 MLME_IssueAssIndication(undefined4 param_1,ushort param_2,int param_3)



{

  undefined2 uVar1;

  int iVar2;

  undefined4 result;

  uint i;

  

  iVar2 = thunk_AllocateHeapBuf(*DAT_037ffa00/*0x0380FFF4*/ + DAT_037ffa04,0x3a);

  if (iVar2 == 0) {

    SetFatalErr(1);

    result = 0;

  }

  else {

    *(undefined2 *)(iVar2 + 0xc) = 0x86;

    *(undefined2 *)(iVar2 + 0xe) = 0x15;

    WSetMacAdrs1(iVar2 + 0x10,param_1);

    *(ushort *)(iVar2 + 0x16) = param_2 & (ushort)DAT_037ffa08;

    uVar1 = WL_ReadByte(param_3 + 1);

    *(undefined2 *)(iVar2 + 0x18) = uVar1;

    for (i = 0; (i < *(ushort *)(iVar2 + 0x18) && (i < 0x20)); i = i + 1) {

      result = WL_ReadByte(param_3 + 2 + i);

      WL_WriteByte(iVar2 + 0x1a + i,result);

    }

    for (; i < 0x20; i = i + 1) {

      WL_WriteByte(iVar2 + 0x1a + uVar4,0);

    }

    thunk_SendMessageToWmDirect(*DAT_037ffa00 + DAT_037ffa04,iVar2);

    result = 1;

  }

  return result;

}





/* MLME_IssueDeAuthIndication @ 0x02307C0C */



bool MLME_IssueDeAuthIndication(undefined4 param_1,undefined2 param_2)



{

  int iVar1;

  

  iVar1 = thunk_AllocateHeapBuf(*DAT_037ffa5c/*0x0380FFF4*/ + DAT_037ffa60,0x18);

  if (iVar1 != 0) {

    *(undefined2 *)(iVar1 + 0xc) = 0x85;

    *(undefined2 *)(iVar1 + 0xe) = 4;

    WSetMacAdrs1(iVar1 + 0x10,param_1);

    *(undefined2 *)(iVar1 + 0x16) = param_2;

    thunk_SendMessageToWmDirect(*DAT_037ffa5c + DAT_037ffa60,iVar1);

  }

  else {

    SetFatalErr(1);

  }

  return iVar1 != 0;

}





/* MLME_IssueAuthIndication @ 0x02307C64 */



bool MLME_IssueAuthIndication(undefined4 param_1,undefined2 param_2)



{

  int iVar1;

  

  iVar1 = thunk_AllocateHeapBuf(*DAT_037ffab4/*0x0380FFF4*/ + DAT_037ffab8,0x18);

  if (iVar1 != 0) {

    *(undefined2 *)(iVar1 + 0xc) = 0x84;

    *(undefined2 *)(iVar1 + 0xe) = 4;

    WSetMacAdrs1(iVar1 + 0x10,param_1);

    *(undefined2 *)(iVar1 + 0x16) = param_2;

    thunk_SendMessageToWmDirect(*DAT_037ffab4 + DAT_037ffab8,iVar1);

  }

  else {

    SetFatalErr(1);

  }

  return iVar1 != 0;

}





/* IssueMlmeConfirm @ 0x02307CBC */



void IssueMlmeConfirm(void)



{

  undefined4 *puVar1;

  int iVar2;

  

  iVar2 = *DAT_037ffaf4/*0x0380FFF4*/ + DAT_037ffaf8;

  puVar1 = (undefined4 *)(*DAT_037ffaf4 + DAT_037ffafc);

  *(ushort *)(puVar1 + 1) = *(ushort *)(puVar1 + 1) & 0xfffe;

  thunk_SendMessageToWmDirect(iVar2 + 0x84,*puVar1);

  if (*(short *)(iVar2 + 0x8c) != 0) {

    thunk_AddTask(2,0xb);

  }

  return;

}





/* IssueMaDataConfirm @ 0x02309134 */



void IssueMaDataConfirm(undefined4 param_1,int param_2)



{

  int iVar1;

  

  iVar1 = param_2 + (uint)*(ushort *)(param_2 + 0xe) * 2;

  *(undefined2 *)(param_2 + 0xc) = *(undefined2 *)(iVar1 + 0x10);

  *(undefined2 *)(iVar1 + 0x12) = 2;

  *(undefined2 *)(iVar1 + 0x14) = 0;

  *(undefined2 *)(iVar1 + 0x16) = *(undefined2 *)(param_2 + 0x18);

                    /* WARNING: Could not recover jumptable at 0x03800f50. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03800f54/*0x037FB961*/)();

  return;

}





/* MA_ClrDataReqCmd @ 0x02309158 */



undefined4 MA_ClrDataReqCmd(int param_1,int param_2)



{

  *(undefined2 *)(param_2 + 2) = 1;

  if ((*(ushort *)(param_1 + 0x10) & 1) != 0) {

    ClearTxKeyData();

  }

  if ((*(ushort *)(param_1 + 0x10) & 2) != 0) {

    ClearTxMp();

  }

  if ((*(ushort *)(param_1 + 0x10) & 4) != 0) {

    ClearTxData();

  }

  return 0;

}





/* MA_TestDataReqCmd @ 0x02309190 */



undefined4 MA_TestDataReqCmd(int param_1,int param_2)



{

  *(undefined2 *)(param_2 + 2) = 1;

  *(short *)(param_1 + 0xc) = (short)DAT_03800fcc;

  *(undefined2 *)(param_1 + 0x12) = 0;

  *(undefined2 *)(param_1 + 0x22) = *(undefined2 *)(param_1 + 0x16);

  CAM_IncFrameCount();

  thunk_MoveHeapBuf(*DAT_03800fd0/*0x0380FFF4*/ + DAT_03800fd4,*DAT_03800fd0 + DAT_03800fd8,param_1);

  TxqPri(0);

  return 0;

}





/* MA_MpReqCmd @ 0x023091DC */



undefined4 MA_MpReqCmd(int param_1,int param_2,undefined4 param_3,undefined4 param_4)



{

  ushort uVar1;

  ushort uVar2;

  bool bVar3;

  short sVar4;

  int iVar5;

  undefined4 uVar6;

  uint uVar7;

  undefined2 *puVar8;

  int iVar9;

  int iVar10;

  int iVar11;

  undefined2 *puVar12;

  int iVar13;

  uint uVar14;

  bool bVar15;

  ushort local_28;

  int local_24;

  

  ctx = *DAT_03801330/*0x0380FFF4*/;

  iVar9 = ctx + DAT_03801334;

  iVar10 = ctx + DAT_03801338;

  iVar11 = ctx + DAT_0380133c;

  iVar13 = ctx + DAT_03801340;

  uVar2 = *(ushort *)(ctx + DAT_03801344);

  bVar3 = true;

  *(undefined2 *)(param_2 + 2) = 1;

  if (*(short *)(iVar10 + 0x12) == 1) {

    if (*(short *)(iVar13 + 0x3c) == 0) {

      puVar12 = *(undefined2 **)(iVar13 + 0x44);

      if ((*(ushort *)(param_1 + 0x10) & DAT_03801348) != 0) {

        if ((*(ushort *)(param_1 + 0x10) & 2) == 0) {

          *(undefined2 *)(param_1 + 0x14) = *(undefined2 *)(iVar13 + 0x94);

        }

        if ((*(ushort *)(param_1 + 0x10) & 4) == 0) {

          *(undefined2 *)(param_1 + 0x16) = *(undefined2 *)(iVar13 + 0xa0);

        }

        if ((*(ushort *)(param_1 + 0x10) & 8) == 0) {

          *(undefined2 *)(param_1 + 0x18) = *(undefined2 *)(iVar13 + 0x96);

        }

        if ((*(ushort *)(param_1 + 0x10) & 0x10) == 0) {

          *(undefined2 *)(param_1 + 0x1c) = *(undefined2 *)(iVar13 + 0x9c);

          bVar3 = false;

        }

      }

      if (DAT_0380134c < *(ushort *)(param_1 + 0x1c)) {

        uVar6 = 5;

      }

      else {

        local_24 = 0;

        for (uVar7 = 2; uVar7 != 0; uVar7 = (uVar7 << 0x11) >> 0x10) {

          if ((*(ushort *)(param_1 + 0x16) & uVar7) != 0) {

            local_24 = local_24 + 1;

          }

        }

        *(undefined2 *)(iVar13 + 0x94) = *(undefined2 *)(param_1 + 0x14);

        uVar1 = *(ushort *)(param_1 + 0x14);

        uVar7 = uVar1 & DAT_03801348;

        if (uVar7 == 0) {

          param_4 = 2;

          bVar15 = (uVar2 & 2) == 0;

          if (bVar15) {

            param_4 = 0;

            i = 0;

          }

          else {

            i = 6;

          }

          uVar7 = (uint)!bVar15;

          uVar14 = uVar1 + uVar7;

          if (uVar7 + DAT_03801358 < uVar14) {

            return 5;

          }

          *(short *)(param_1 + 0x14) = (short)param_4 + (short)uVar14 * 4 + 0xd0;

          puVar12[7] = i + 0xea;

        }

        else {

          *(ushort *)(param_1 + 0x14) = uVar1 & (ushort)DAT_03801350;

          uVar14 = *(ushort *)(param_1 + 0x14) - 0xd0 >> 2;

          puVar12[7] = 0xea;

          if (DAT_03801354 < uVar14) {

            return 5;

          }

        }

        uVar14 = uVar14 + 9 & 0xfffffffe;

        uVar6 = thunk_AllocateHeapBuf(iVar11 + 0xc,local_24 * uVar14 + 0x1a,uVar7,param_4,iVar9);

        *(undefined4 *)(iVar13 + 0x90) = uVar6;

        if (*(int *)(iVar13 + 0x90) == 0) {

          uVar6 = 8;

        }

        else {

          *(undefined2 *)(iVar13 + 0x3c) = 1;

          *(short *)(iVar13 + 0x3e) = *(short *)(iVar13 + 0x3e) + 1;

          *(undefined2 *)(iVar13 + 0x96) = *(undefined2 *)(param_1 + 0x18);

          *(undefined2 *)(iVar13 + 0x98) = *(undefined2 *)(param_1 + 0x16);

          *(undefined2 *)(iVar13 + 0x9a) = 0;

          *(undefined2 *)(iVar13 + 0x9c) = *(undefined2 *)(param_1 + 0x1c);

          *(undefined2 *)(iVar13 + 0x9e) = *(undefined2 *)(param_1 + 0x12);

          *puVar12 = 0;

          puVar12[1] = *(undefined2 *)(param_1 + 0x16);

          puVar12[2] = 0;

          puVar12[4] = 0x14;

          puVar12[5] = *(short *)(param_1 + 0x1c) + 0x22;

          puVar12[6] = (short)DAT_0380135c;

          puVar12[7] = puVar12[7] + (short)local_24 * (*(short *)(param_1 + 0x14) + 10);

          WSetMacAdrs3(puVar12 + 8,DAT_03801360,iVar9 + 100,iVar10 + 8,iVar9 + 100,iVar10 + 8);

          if (((*(ushort *)(param_1 + 0x10) & DAT_03801348) == 0) ||

             ((ushort)puVar12[0x11] == DAT_03801364)) {

            local_28 = 0;

            puVar12[0x11] = (short)DAT_03801364;

          }

          else {

            local_28 = (ushort)DAT_03801368;

          }

          puVar12[0x12] = *(undefined2 *)(param_1 + 0x14);

          puVar12[0x13] = *(undefined2 *)(param_1 + 0x16);

          puVar12[0x14] = *(undefined2 *)(param_1 + 0x1e);

          if ((bVar3) && (*(short *)(param_1 + 0x1c) != 0)) {

            DMA_Write(puVar12 + 0x15,*(undefined4 *)(param_1 + 0x20));

          }

          if ((uVar2 & 4) != 0) {

            puVar8 = (undefined2 *)((int)puVar12 + *(ushort *)(param_1 + 0x1c) + 0x2d & 0xfffffffc);

            *puVar8 = (short)DAT_0380136c;

            puVar8[1] = (short)DAT_03801370;

          }

          *(short *)(*(int *)(iVar13 + 0x90) + 0xc) = (short)DAT_03801374;

          *(short *)(*(int *)(iVar13 + 0x90) + 0xe) = (short)(local_24 * uVar14 + 0xb >> 1);

          *(undefined2 *)(*(int *)(iVar13 + 0x90) + 0x10) = *(undefined2 *)(param_1 + 0x16);

          *(short *)(*(int *)(iVar13 + 0x90) + 0x14) = (short)local_24;

          *(short *)(*(int *)(iVar13 + 0x90) + 0x16) = (short)uVar14;

          *(undefined2 *)(*(int *)(iVar13 + 0x90) + 0x18) = 0;

          puVar8 = (undefined2 *)(*(int *)(iVar13 + 0x90) + 0x1a);

          i = 1;

          for (uVar7 = 2; uVar7 != 0; uVar7 = (uVar7 << 0x11) >> 0x10) {

            if ((*(ushort *)(param_1 + 0x16) & uVar7) != 0) {

              *puVar8 = (short)DAT_03801364;

              puVar8[1] = 0;

              puVar8[3] = 0;

              puVar8[2] = i;

              puVar8 = (undefined2 *)((int)puVar8 + uVar14);

            }

            i = i + 1;

          }

          *DAT_03801378/*HW_0x048080C4*/ = *(undefined2 *)(param_1 + 0x14);

          *DAT_0380137c/*HW_0x048080C0*/ = puVar12[7];

          ctx = DAT_03801354 - *(ushort *)(param_1 + 0x1a);

          if (*(short *)(param_1 + 0x18) == 0) {

            i = thunk__u32_div_f((*(ushort *)(param_1 + 0x1c) + 0x22) * 4 +

                                       local_24 * (uint)*(ushort *)(param_1 + 0x14) + DAT_03801380 +

                                       0x92,10);

            thunk_OS_DisableInterrupts();

            *DAT_03801384/*HW_0x04808118*/ = i;

            *DAT_0380138c/*HW_0x04808090*/ =

                 (ushort)(((uint)puVar12 & DAT_03801388) >> 1) | (ushort)DAT_03801348 | local_28;

            thunk_OS_RestoreInterrupts();

          }

          else {

            uVar6 = thunk_OS_DisableInterrupts();

            ctx = thunk__u32_div_f(ctx + (uint)*DAT_03801390/*HW_0x048080F8*/ & DAT_03801364,10);

            if ((uint)*(ushort *)(param_1 + 0x18) <= ctx + 3U) {

              thunk_OS_RestoreInterrupts(uVar6);

              thunk_ReleaseHeapBuf(iVar11 + 0xc,*(undefined4 *)(iVar13 + 0x90));

              *(undefined2 *)(iVar13 + 0x3c) = 0;

              *(short *)(iVar13 + 0x3e) = *(short *)(iVar13 + 0x3e) + -1;

              return 5;

            }

            *DAT_03801384 = (*(ushort *)(param_1 + 0x18) - (short)ctx) + -1;

            *DAT_0380138c =

                 (ushort)(((uint)puVar12 & DAT_03801388) >> 1) | (ushort)DAT_03801348 | local_28;

            thunk_OS_RestoreInterrupts(uVar6);

          }

          uVar6 = 0;

        }

      }

    }

    else {

      uVar6 = 8;

    }

  }

  else {

    uVar6 = 0xb;

  }

  return uVar6;

}





/* thunk__u32_div_f @ 0x02309594 */



void thunk__u32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x03801398. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0380139c/* 0x03804DB0 = _u32_div_f */)();

  return;

}





/* thunk__u32_div_f @ 0x02309598 */



void thunk__u32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x03801398. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0380139c)();

  return;

}





/* thunk_OS_DisableInterrupts @ 0x023095A0 */



void thunk_OS_DisableInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x038013a4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038013a8/* 0x037FF104 = OS_DisableInterrupts */)();

  return;

}





/* thunk_OS_DisableInterrupts @ 0x023095A4 */



void thunk_OS_DisableInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x038013a4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038013a8)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x023095AC */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x038013b0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038013b4/* 0x037FF118 = OS_RestoreInterrupts */)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x023095B0 */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x038013b0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038013b4)();

  return;

}





/* thunk_OS_DisableInterrupts @ 0x023095B8 */



void thunk_OS_DisableInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x038013bc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038013c0/* 0x037FF104 = OS_DisableInterrupts */)();

  return;

}





/* thunk_OS_DisableInterrupts @ 0x023095BC */



void thunk_OS_DisableInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x038013bc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038013c0)();

  return;

}





/* thunk__u32_div_f @ 0x023095C4 */



void thunk__u32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x038013c8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038013cc/* 0x03804DB0 = _u32_div_f */)();

  return;

}





/* thunk__u32_div_f @ 0x023095C8 */



void thunk__u32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x038013c8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038013cc)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x023095D0 */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x038013d4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038013d8/* 0x037FF118 = OS_RestoreInterrupts */)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x023095D4 */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x038013d4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038013d8)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x023095DC */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x038013e0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038013e4/* 0x037FF118 = OS_RestoreInterrupts */)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x023095E0 */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x038013e0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038013e4)();

  return;

}





/* MA_KeyDataReqCmd @ 0x023095E8 */



undefined4 MA_KeyDataReqCmd(int param_1,int param_2)



{

  ushort uVar1;

  int ctx;

  undefined4 uVar3;

  undefined2 *puVar4;

  int iVar5;

  int iVar6;

  undefined2 *puVar7;

  int iVar8;

  

  ctx = *DAT_038014d8/*0x0380FFF4*/;

  iVar6 = ctx + DAT_038014dc;

  iVar5 = iVar2 + DAT_038014e0;

  iVar8 = iVar2 + DAT_038014e4;

  uVar1 = *(ushort *)(iVar2 + DAT_038014e8);

  *(undefined2 *)(param_2 + 2) = 1;

  if (*(short *)(iVar5 + 0x12) == 2) {

    if (DAT_038014ec < *(ushort *)(param_1 + 0x10)) {

      uVar3 = 5;

    }

    else {

      iVar2 = (uint)(*(short *)(iVar8 + 0x50) != 0) * 0x14;

      if (*(short *)(iVar8 + 0x50 + iVar2) == 0) {

        if ((*DAT_038014f0/*HW_0x04808094*/ & DAT_038014f4) == 0) {

          puVar7 = *(undefined2 **)(iVar8 + iVar2 + 0x58);

          *puVar7 = 0;

          puVar7[2] = 0;

          puVar7[4] = 0x14;

          puVar7[5] = *(short *)(param_1 + 0x10) + 0x1e;

          puVar7[6] = (short)DAT_038014f8;

          WSetMacAdrs3(puVar7 + 8,iVar6 + 100,iVar5 + 8,DAT_038014fc);

          puVar7[0x12] = *(undefined2 *)(param_1 + 0x12);

          if (*(short *)(param_1 + 0x10) != 0) {

            DMA_Write(puVar7 + 0x13,*(undefined4 *)(param_1 + 0x14));

          }

          if ((uVar1 & 4) != 0) {

            puVar4 = (undefined2 *)((int)puVar7 + *(ushort *)(param_1 + 0x10) + 0x29 & 0xfffffffc);

            *puVar4 = (short)DAT_03801500;

            puVar4[1] = (short)DAT_03801504;

          }

          *(undefined2 *)(iVar8 + 0x50 + iVar2) = 1;

          *(short *)(iVar8 + 0x52 + iVar2) = *(short *)(iVar8 + 0x52 + iVar2) + 1;

          *DAT_038014f0 = (ushort)(((uint)puVar7 & DAT_03801508) >> 1) | (ushort)DAT_038014f4;

          result = 0;

        }

        else {

          result = 8;

        }

      }

      else {

        result = 8;

      }

    }

  }

  else {

    result = 0xb;

  }

  return result;

}





/* MA_DataReqCmd @ 0x0230970C */



undefined4 MA_DataReqCmd(int param_1)



{

  short sVar1;

  undefined2 uVar2;

  undefined4 result;

  int iVar4;

  int iVar5;

  int iVar6;

  int iVar7;

  uint local_1c;

  

  iVar5 = *DAT_03801668/*0x0380FFF4*/;

  iVar6 = iVar5 + DAT_0380166c;

  iVar7 = iVar5 + DAT_03801670;

  iVar5 = iVar5 + DAT_03801674;

  if (DAT_03801678 < *(ushort *)(param_1 + 0x16)) {

    result = 5;

  }

  else {

    if (*(short *)(iVar7 + 0x12) == 1) {

      local_1c = CAM_Search(param_1 + 0x28);

      if ((local_1c == 0xff) || (iVar4 = CAM_GetStaState(), iVar4 != 0x40)) {

        return 10;

      }

    }

    else {

      local_1c = (uint)*(ushort *)(iVar6 + 0x88);

    }

    *(short *)(param_1 + 0x12) = (short)local_1c;

    *(short *)(param_1 + 0x14) = (short)*(undefined4 *)(*DAT_03801668 + DAT_0380167c);

    if ((*(ushort *)(param_1 + 0x1e) & 0xff) == 0) {

      uVar2 = CAM_GetTxRate(local_1c);

      *(undefined2 *)(param_1 + 0x20) = uVar2;

    }

    else {

      *(ushort *)(param_1 + 0x20) = *(ushort *)(param_1 + 0x1e);

      *(undefined2 *)(param_1 + 0x1e) = 0;

    }

    if (*(short *)(param_1 + 0x16) == 0) {

      *(ushort *)(param_1 + 0x24) = (*(ushort *)(iVar6 + 0x8a) | 0x40) & (ushort)DAT_03801680;

      *(undefined2 *)(param_1 + 0x22) = 0x1c;

    }

    else {

      *(undefined2 *)(param_1 + 0x24) = *(undefined2 *)(iVar6 + 0x8a);

      if (*(short *)(iVar7 + 0x18) == 0) {

        *(short *)(param_1 + 0x22) = *(short *)(param_1 + 0x16) + 0x1c;

      }

      else {

        *(short *)(param_1 + 0x22) = *(short *)(param_1 + 0x16) + 0x24;

      }

    }

    sVar1 = *(short *)(iVar7 + 0x12);

    if (sVar1 == 1) {

      WSetMacAdrs1(param_1 + 0x34,param_1 + 0x2e);

      WSetMacAdrs1(param_1 + 0x2e,iVar6 + 100);

      if (local_1c == 0) {

        CAM_AddBcFrame(iVar5 + 0x84,param_1);

        if ((*(ushort *)(*DAT_03801668 + DAT_03801684) & ~*(ushort *)(*DAT_03801668 + DAT_03801688))

            == 0) {

          TxqBroadCast();

        }

      }

      else {

        CAM_IncFrameCount(param_1 + 0x10);

        thunk_MoveHeapBuf(iVar5 + 0x84,iVar5 + 0x18,param_1);

        TxqPri(0);

      }

    }

    else if ((sVar1 == 2) || (sVar1 == 3)) {

      WSetMacAdrs1(param_1 + 0x34,param_1 + 0x28);

      WSetMacAdrs1(param_1 + 0x28,iVar6 + 100);

      CAM_IncFrameCount(param_1 + 0x10);

      thunk_MoveHeapBuf(iVar5 + 0x84,iVar5 + 0x18,param_1);

      TxqPri(0);

    }

    uVar3 = 0x81;

  }

  return uVar3;

}





/* SetGameInfoElement @ 0x0230988C */



int SetGameInfoElement(int param_1)



{

  ushort uVar1;

  undefined4 uVar2;

  int iVar3;

  int iVar4;

  int iVar5;

  uint uVar6;

  

  iVar3 = *DAT_03801764/*0x0380FFF4*/ + DAT_03801768;

  iVar4 = *DAT_03801764 + DAT_0380176c;

  WL_WriteByte(param_1,0xdd);

  WL_WriteByte(param_1 + 1,*(short *)(*DAT_03801764 + DAT_03801770) + 8U & 0xff);

  WL_WriteByte(param_1 + 2,0);

  WL_WriteByte(param_1 + 3,9);

  WL_WriteByte(param_1 + 4,0xbf);

  WL_WriteByte(param_1 + 5,0);

  WL_WriteByte(param_1 + 6,*(ushort *)(iVar4 + 0x20) & 0xff);

  WL_WriteByte(param_1 + 7,(int)(uint)*(ushort *)(iVar4 + 0x20) >> 8);

  ctx = *DAT_03801774/*0x0380FFF0*/;

  WL_WriteByte(param_1 + 8,ctx & 0xff);

  WL_WriteByte(param_1 + 9,ctx >> 8);

  iVar4 = 10;

  if (*(short *)(iVar3 + 0xa0) != 0) {

    iVar5 = *(int *)(iVar3 + 0x9c);

    if ((*(ushort *)(iVar3 + 0xa2) & 1) != 0) {

      iVar5 = iVar5 + 1;

    }

    for (j = 0; j < *(ushort *)(iVar3 + 0xa0); j = j + 1) {

      i = WL_ReadByte(iVar5);

      WL_WriteByte(param_1 + iVar4,i);

      iVar4 = iVar4 + 1;

      iVar5 = iVar5 + 1;

    }

  }

  return iVar4;

}





/* SetDSParamSet @ 0x02309978 */



undefined4 SetDSParamSet(int param_1)



{

  WL_WriteByte(param_1,3);

  WL_WriteByte(param_1 + 1,1);

  WL_WriteByte(param_1 + 2,*(ushort *)(*DAT_038017a4/*0x0380FFF4*/ + DAT_038017a8) & 0xff);

  return 3;

}





/* SetSupRateSet @ 0x023099AC */



int SetSupRateSet(int param_1)



{

  uint uVar1;

  uint i;

  int iVar3;

  int iVar4;

  

  iVar4 = *DAT_03801828/*0x0380FFF4*/ + DAT_0380182c;

  WL_WriteByte(param_1,1);

  iVar3 = 2;

  i = 0;

  do {

    uVar1 = 1 << (i & 0xff);

    if ((*(ushort *)(iVar4 + 0x62) & uVar1) != 0) {

      if ((*(ushort *)(iVar4 + 0x60) & uVar1) == 0) {

        WL_WriteByte(param_1 + iVar3,*(ushort *)(DAT_03801830 + i * 2) & 0xff);

      }

      else {

        WL_WriteByte(param_1 + iVar3,*(ushort *)(DAT_03801830 + i * 2) & 0xff | 0x80);

      }

      iVar3 = iVar3 + 1;

    }

    i = i + 1;

  } while (i < 0x10);

  WL_WriteByte(param_1 + 1,iVar3 - 2U & 0xff);

  return iVar3;

}





/* SetSSIDElement @ 0x02309A34 */



int SetSSIDElement(int param_1)



{

  undefined4 uVar1;

  int iVar2;

  uint uVar3;

  int iVar4;

  uint uVar5;

  

  iVar2 = *DAT_03801884/*0x0380FFF4*/ + DAT_03801888;

  uVar5 = (uint)*(ushort *)(iVar2 + 0x1e);

  WL_WriteByte(param_1,0);

  WL_WriteByte(param_1 + 1,uVar5 & 0xff);

  iVar4 = 2;

  for (i = 0; i < uVar5; i = i + 1) {

    uVar1 = WL_ReadByte(iVar2 + 0x20 + i);

    WL_WriteByte(param_1 + iVar4,uVar1);

    iVar4 = iVar4 + 1;

  }

  return iVar4;

}





/* InitManHeader @ 0x02309A8C */



void InitManHeader(int param_1,undefined4 param_2)



{

  undefined2 uVar1;

  

  thunk_MIi_CpuClear16(0,param_1,0x2c);

  uVar1 = WCalcManRate();

  *(undefined2 *)(param_1 + 0x10) = uVar1;

  WSetMacAdrs3(param_1 + 0x18,param_2,*DAT_038018c8/*0x0380FFF4*/ + DAT_038018cc,*DAT_038018c8 + DAT_038018d0);

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02309AD4 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x038018d8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038018dc/* 0x037FF31C = MIi_CpuClear16 */)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x02309AD8 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x038018d8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038018dc)();

  return;

}





/* MakePsPollFrame @ 0x02309AE0 */



void MakePsPollFrame(ushort param_1)



{

  int *ctx;

  undefined2 *puVar2;

  

  ctx = DAT_03801910/*0x0380FFF4*/;

  puVar2 = *(undefined2 **)(*DAT_03801910 + DAT_03801914);

  *puVar2 = 0;

  puVar2[1] = 0;

  puVar2[2] = 0;

  puVar2[5] = 0x14;

  puVar2[6] = 0xa4;

  puVar2[7] = param_1 | (ushort)DAT_03801918;

                    /* WARNING: Could not recover jumptable at 0x0380190e. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03801924)(puVar2 + 8,*piVar1 + DAT_0380191c,*piVar1 + DAT_03801920);

  return;

}





/* MakeDeAuthFrame @ 0x02309B28 */



int MakeDeAuthFrame(undefined4 param_1,undefined2 param_2)



{

  int iVar1;

  int iVar2;

  

  iVar1 = thunk_AllocateHeapBuf(*DAT_03801974/*0x0380FFF4*/ + DAT_03801978,0x36);

  if (iVar1 == 0) {

    SetFatalErr(2);

    iVar2 = 0;

  }

  else {

    *(short *)(iVar1 + 0xc) = (short)DAT_0380197c;

    iVar2 = iVar1 + 0x10;

    InitManHeader(iVar2,param_1);

    *(undefined2 *)(iVar1 + 0x3c) = param_2;

    *(undefined2 *)(iVar1 + 0x16) = 2;

    *(short *)(iVar1 + 0x22) = *(short *)(iVar1 + 0x16) + 0x1c;

    *(undefined2 *)(iVar1 + 0x24) = 0xc0;

  }

  return result;

}





/* MakeAuthFrame @ 0x02309B80 */



int MakeAuthFrame(undefined4 param_1,uint param_2)



{

  int iVar1;

  int result;

  short sVar3;

  

  iVar1 = thunk_AllocateHeapBuf(*DAT_038019ec/*0x0380FFF4*/ + DAT_038019f0,param_2 + DAT_038019f4);

  if (iVar1 == 0) {

    SetFatalErr(2);

    result = 0;

  }

  else {

    *(short *)(iVar1 + 0xc) = (short)DAT_038019f8;

    result = iVar1 + 0x10;

    InitManHeader(iVar2,param_1);

    sVar3 = 0;

    if (param_2 != 0) {

      WL_WriteByte(iVar1 + 0x42,0x10);

      WL_WriteByte(iVar1 + 0x43,param_2 & 0xff);

      sVar3 = (short)param_2 + 2;

    }

    *(short *)(iVar1 + 0x16) = sVar3 + 6;

    *(short *)(iVar1 + 0x22) = *(short *)(iVar1 + 0x16) + 0x1c;

    *(undefined2 *)(iVar1 + 0x24) = 0xb0;

  }

  return iVar2;

}





/* MakeProbeResFrame @ 0x02309BFC */



int MakeProbeResFrame(undefined4 param_1)



{

  short sVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  int iVar5;

  int iVar6;

  

  iVar6 = *DAT_03801a88/*0x0380FFF4*/ + DAT_03801a8c;

  iVar2 = thunk_AllocateHeapBuf(*DAT_03801a88 + DAT_03801a90,*(ushort *)(iVar6 + 0xa0) + 0x78);

  if (iVar2 == 0) {

    SetFatalErr(2);

    result = 0;

  }

  else {

    *(short *)(iVar2 + 0xc) = (short)DAT_03801a94;

    result = iVar2 + 0x10;

    InitManHeader(result,param_1);

    *(undefined2 *)(iVar2 + 0x44) = *(undefined2 *)(iVar6 + 0x6e);

    *(undefined2 *)(iVar2 + 0x46) = *(undefined2 *)(iVar6 + 0x7c);

    iVar6 = SetSSIDElement(iVar2 + 0x48);

    iVar3 = SetSupRateSet(iVar2 + 0x48 + iVar6);

    iVar4 = SetDSParamSet(iVar2 + 0x48 + iVar6 + iVar3);

    iVar4 = iVar6 + iVar3 + iVar4;

    sVar1 = SetGameInfoElement(iVar2 + 0x48 + iVar4);

    *(short *)(iVar2 + 0x16) = (short)iVar4 + sVar1 + 0xc;

    *(short *)(iVar2 + 0x22) = *(short *)(iVar2 + 0x16) + 0x1c;

    *(undefined2 *)(iVar2 + 0x24) = 0x50;

  }

  return result;

}





/* MakeProbeReqFrame @ 0x02309C98 */



int MakeProbeReqFrame(undefined4 param_1)



{

  short sVar1;

  int iVar2;

  int iVar3;

  int result;

  

  iVar2 = thunk_AllocateHeapBuf(*DAT_03801af4/*0x0380FFF4*/ + DAT_03801af8,0x5a);

  if (iVar2 == 0) {

    SetFatalErr(2);

    result = 0;

  }

  else {

    *(short *)(iVar2 + 0xc) = (short)DAT_03801afc;

    result = iVar2 + 0x10;

    InitManHeader(result,param_1);

    iVar3 = SetSSIDElement(iVar2 + 0x3c);

    sVar1 = SetSupRateSet(iVar2 + 0x3c + iVar3);

    sVar1 = (short)iVar3 + sVar1;

    *(short *)(iVar2 + 0x16) = sVar1;

    *(short *)(iVar2 + 0x22) = sVar1 + 0x1c;

    *(undefined2 *)(iVar2 + 0x24) = 0x40;

  }

  return result;

}





/* MakeReAssResFrame @ 0x02309D00 */



int MakeReAssResFrame(undefined4 param_1,int param_2,int param_3)



{

  short sVar1;

  int iVar2;

  int iVar3;

  undefined4 uVar4;

  uint uVar5;

  int iVar6;

  uint uVar7;

  

  iVar2 = thunk_AllocateHeapBuf(*DAT_03801be4/*0x0380FFF4*/ + DAT_03801be8,0x60);

  if (iVar2 == 0) {

    SetFatalErr(2);

    iVar6 = 0;

  }

  else {

    *(short *)(iVar2 + 0xc) = (short)DAT_03801bec;

    iVar6 = iVar2 + 0x10;

    if (param_2 == 0) {

      iVar3 = CAM_AllocateAID(param_1);

      if (iVar3 == 0) {

        param_2 = 0x13;

      }

    }

    else {

      iVar3 = 0;

    }

    uVar4 = CAM_GetMacAdrs(param_1);

    InitManHeader(iVar6,uVar4);

    *(undefined2 *)(iVar2 + 0x3c) = *(undefined2 *)(*DAT_03801be4 + DAT_03801bf0);

    *(short *)(iVar2 + 0x3e) = (short)param_2;

    *(ushort *)(iVar2 + 0x40) = (ushort)iVar3 | (ushort)DAT_03801bf4;

    sVar1 = SetSupRateSet(iVar2 + 0x42);

    *(short *)(iVar2 + 0x16) = sVar1 + 6;

    *(short *)(iVar2 + 0x22) = *(short *)(iVar2 + 0x16) + 0x1c;

    *(undefined2 *)(iVar2 + 0x24) = 0x30;

    iVar2 = iVar2 + 0x24 + (uint)*(ushort *)(iVar2 + 0x22);

    if (param_3 == 0) {

      WL_WriteByte(iVar2,0);

      WL_WriteByte(iVar2 + 1,0);

    }

    else {

      uVar5 = WL_ReadByte(param_3 + 1);

      uVar4 = WL_ReadByte(param_3);

      WL_WriteByte(iVar2,uVar4);

      WL_WriteByte(iVar2 + 1,uVar5 & 0xff);

      iVar2 = iVar2 + 2;

      for (i = 0; i < uVar5; i = i + 1) {

        uVar4 = WL_ReadByte(param_3 + 2 + i);

        WL_WriteByte(iVar2,uVar4);

        iVar2 = iVar2 + 1;

      }

    }

  }

  return result;

}





/* MakeAssResFrame @ 0x02309DF8 */



int MakeAssResFrame(undefined4 param_1,int param_2,int param_3)



{

  short sVar1;

  int iVar2;

  int iVar3;

  undefined4 uVar4;

  uint uVar5;

  int result;

  uint i;

  

  iVar2 = thunk_AllocateHeapBuf(*DAT_03801ce4/*0x0380FFF4*/ + DAT_03801ce8,0x60);

  if (iVar2 == 0) {

    SetFatalErr(2);

    result = 0;

  }

  else {

    *(short *)(iVar2 + 0xc) = (short)DAT_03801cec;

    result = iVar2 + 0x10;

    if (param_2 == 0) {

      iVar3 = CAM_AllocateAID(param_1);

      if (iVar3 == 0) {

        param_2 = 0x13;

      }

    }

    else {

      iVar3 = 0;

    }

    uVar4 = CAM_GetMacAdrs(param_1);

    InitManHeader(result,uVar4);

    *(undefined2 *)(iVar2 + 0x3c) = *(undefined2 *)(*DAT_03801ce4 + DAT_03801cf0);

    *(short *)(iVar2 + 0x3e) = (short)param_2;

    *(short *)(iVar2 + 0x40) = (short)iVar3;

    if (iVar3 != 0) {

      *(ushort *)(iVar2 + 0x40) = *(ushort *)(iVar2 + 0x40) | (ushort)DAT_03801cf4;

    }

    sVar1 = SetSupRateSet(iVar2 + 0x42);

    *(short *)(iVar2 + 0x16) = sVar1 + 6;

    *(short *)(iVar2 + 0x22) = *(short *)(iVar2 + 0x16) + 0x1c;

    *(undefined2 *)(iVar2 + 0x24) = 0x10;

    iVar2 = iVar2 + 0x24 + (uint)*(ushort *)(iVar2 + 0x22);

    if (param_3 == 0) {

      WL_WriteByte(iVar2,0);

      WL_WriteByte(iVar2 + 1,0);

    }

    else {

      uVar5 = WL_ReadByte(param_3 + 1);

      uVar4 = WL_ReadByte(param_3);

      WL_WriteByte(iVar2,uVar4);

      i = iVar2 + 2;

      WL_WriteByte(iVar2 + 1,uVar5 & 0xff);

      for (j = 0; j < uVar5; j = j + 1) {

        uVar4 = WL_ReadByte(param_3 + 2 + j);

        WL_WriteByte(i,uVar4);

        i = i + 1;

      }

    }

  }

  return iVar6;

}





/* MakeAssReqFrame @ 0x02309EF8 */



int MakeAssReqFrame(undefined4 param_1)



{

  short sVar1;

  int iVar2;

  int i;

  int iVar4;

  

  iVar4 = *DAT_03801d68/*0x0380FFF4*/ + DAT_03801d6c;

  iVar2 = thunk_AllocateHeapBuf(*DAT_03801d68 + DAT_03801d70,0x5e);

  if (iVar2 == 0) {

    SetFatalErr(2);

    i = 0;

  }

  else {

    *(short *)(iVar2 + 0xc) = (short)DAT_03801d74;

    i = iVar2 + 0x10;

    InitManHeader(i,param_1);

    *(undefined2 *)(iVar2 + 0x3c) = *(undefined2 *)(iVar4 + 0x7c);

    *(undefined2 *)(iVar2 + 0x3e) = *(undefined2 *)(iVar4 + 0x70);

    iVar4 = SetSSIDElement(iVar2 + 0x40);

    sVar1 = SetSupRateSet(iVar2 + 0x40 + iVar4);

    *(short *)(iVar2 + 0x16) = (short)iVar4 + sVar1 + 4;

    *(short *)(iVar2 + 0x22) = *(short *)(iVar2 + 0x16) + 0x1c;

    *(undefined2 *)(iVar2 + 0x24) = 0;

  }

  return i;

}





/* MakeDisAssFrame @ 0x02309F78 */



int MakeDisAssFrame(undefined4 param_1,undefined2 param_2)



{

  int iVar1;

  int iVar2;

  

  iVar1 = thunk_AllocateHeapBuf(*DAT_03801dc4/*0x0380FFF4*/ + DAT_03801dc8,0x36);

  if (iVar1 == 0) {

    SetFatalErr(2);

    result = 0;

  }

  else {

    *(short *)(iVar1 + 0xc) = (short)DAT_03801dcc;

    result = iVar1 + 0x10;

    InitManHeader(result,param_1);

    *(undefined2 *)(iVar1 + 0x3c) = param_2;

    *(undefined2 *)(iVar1 + 0x16) = 2;

    *(short *)(iVar1 + 0x22) = *(short *)(iVar1 + 0x16) + 0x1c;

    *(undefined2 *)(iVar1 + 0x24) = 0xa0;

  }

  return result;

}





/* UpdateGameInfoElement @ 0x02309FD0 */



void UpdateGameInfoElement(void)



{

  undefined2 *puVar1;

  uint uVar2;

  int iVar3;

  int iVar4;

  

  iVar4 = *DAT_03801e98/*0x0380FFF4*/ + DAT_03801e9c;

  iVar3 = *(int *)(*DAT_03801e98 + DAT_03801ea0) + 0x24 + (uint)*(ushort *)(iVar4 + 0x96);

  uVar2 = (uint)*(ushort *)(iVar4 + 0xa0);

  if (uVar2 != 0) {

    if ((*(ushort *)(iVar4 + 0xa2) & 1) == 0) {

      DMA_Write(iVar3 + 10,*(undefined4 *)(iVar4 + 0x9c),uVar2 + 1);

    }

    else {

      DMA_Write(iVar3 + 9,*(undefined4 *)(iVar4 + 0x9c),uVar2 + 2);

      WL_WriteByte(iVar3 + 9,(int)(uint)*DAT_03801ea4/*0x0380FFF0*/ >> 8);

    }

  }

  *(short *)(*(int *)(*DAT_03801e98 + DAT_03801ea0) + 10) =

       *(short *)(iVar4 + 0x96) + 0x26 + *(short *)(iVar4 + 0xa0);

  WL_WriteByte(iVar3 + 1,*(short *)(iVar4 + 0xa0) + 8U & 0xff);

  if ((*(ushort *)(*DAT_03801e98 + DAT_03801ea8) & 4) != 0) {

    puVar1 = (undefined2 *)(iVar3 + 0xd + (uint)*(ushort *)(iVar4 + 0xa0) & 0xfffffffc);

    *puVar1 = (short)DAT_03801eac;

    puVar1[1] = (short)DAT_03801eb0;

  }

  *(undefined2 *)(iVar4 + 0xa4) = 0;

  return;

}





/* UpdateGameInfoElement_part_80 @ 0x0230A050 */



void UpdateGameInfoElement_part_80(int param_1,undefined4 param_2,undefined2 param_3)



{

  undefined2 *puVar1;

  int unaff_r4;

  int unaff_r5;

  

  *(undefined2 *)(param_1 + 10) = param_3;

  WL_WriteByte(unaff_r4 + 1,*(short *)(unaff_r5 + 0xa0) + 8U & 0xff);

  if ((*(ushort *)(*DAT_03801e98 + DAT_03801ea8) & 4) != 0) {

    puVar1 = (undefined2 *)(unaff_r4 + 0xd + (uint)*(ushort *)(unaff_r5 + 0xa0) & 0xfffffffc);

    *puVar1 = (short)DAT_03801eac;

    puVar1[1] = (short)DAT_03801eb0;

  }

  *(undefined2 *)(unaff_r5 + 0xa4) = 0;

  return;

}





/* MakeBeaconFrame @ 0x0230A0B4 */



void MakeBeaconFrame(void)



{

  ushort uVar1;

  short sVar2;

  undefined2 uVar3;

  int iVar4;

  int iVar5;

  undefined4 uVar6;

  int iVar7;

  undefined2 *puVar8;

  undefined2 *puVar9;

  code *UNRECOVERED_JUMPTABLE;

  int iStack_2c;

  uint local_28;

  uint uStack_20;

  uint uStack_1c;

  int iStack_18;

  

  ctx = *DAT_03802170/*0x0380FFF4*/;

  puVar9 = *(undefined2 **)(ctx + DAT_03802174);

  iVar4 = ctx + DAT_03802178;

  ctx = ctx + DAT_0380217c;

  *puVar9 = 0;

  puVar9[1] = 0;

  puVar9[2] = 0;

  puVar9[3] = 0;

  uVar3 = WCalcManRate();

  puVar9[4] = uVar3;

  puVar9[6] = 0x80;

  puVar9[7] = 0;

  WSetMacAdrs3(puVar9 + 8,DAT_03802180,iVar4 + 8,iVar4 + 8);

  puVar9[0x11] = 0;

  sVar2 = (short)puVar9 + 0x24;

  *(undefined4 *)(puVar9 + 0x12) = 0;

  *(undefined4 *)(puVar9 + 0x14) = 0;

  puVar9[0x16] = *(undefined2 *)(ctx + 0x6e);

  puVar9[0x17] = *(undefined2 *)(ctx + 0x7c);

  puVar8 = puVar9 + 0x18;

  if ((*(ushort *)(iVar4 + 0x1e) & 1) == 0) {

    *(short *)(ctx + 0x92) = (short)puVar8 - sVar2;

    WL_WriteByte(puVar8);

    puVar8 = puVar9 + 0x19;

    WL_WriteByte((int)puVar9 + 0x31,*(ushort *)(ctx + 0x1e) & 0xff);

    for (local_28 = 0; local_28 < *(ushort *)(ctx + 0x1e); local_28 = local_28 + 1) {

      uVar6 = WL_ReadByte(ctx + 0x20 + local_28);

      WL_WriteByte(puVar8,uVar6);

      puVar8 = (undefined2 *)((int)puVar8 + 1);

    }

    WL_WriteByte((int)puVar8 + (-1 - local_28),local_28 & 0xff);

  }

  else {

    *(undefined2 *)(ctx + 0x92) = 0;

  }

  iVar5 = SetSupRateSet(puVar8);

  iVar5 = (int)puVar8 + iVar5;

  WL_WriteByte(iVar5,3);

  WL_WriteByte(iVar5 + 1,1);

  WL_WriteByte(iVar5 + 2,*(ushort *)(ctx + 0x7a) & 0xff);

  *(short *)(ctx + 0x94) = (short)(iVar5 + 3) - sVar2;

  *DAT_03802184/*HW_0x04808084*/ = *(short *)(ctx + 0x94) + 2;

  WL_WriteByte(iVar5 + 3,5);

  WL_WriteByte(iVar5 + 4,5);

  WL_WriteByte(iVar5 + 5,0);

  WL_WriteByte(iVar5 + 6,*(ushort *)(ctx + 0x74) & 0xff);

  WL_WriteByte(iVar5 + 7,0);

  WL_WriteByte(iVar5 + 8,0);

  WL_WriteByte(iVar5 + 9,0);

  *(short *)(ctx + 0x96) = (short)(iVar5 + 10) - sVar2;

  *(ushort *)(ctx + 0xa2) = *(ushort *)(ctx + 0x96) & 1;

  WL_WriteByte(iVar5 + 10,0xdd);

  WL_WriteByte(iVar5 + 0xb,*(short *)(ctx + 0xa0) + 8U & 0xff);

  WL_WriteByte(iVar5 + 0xc,0);

  WL_WriteByte(iVar5 + 0xd,9);

  WL_WriteByte(iVar5 + 0xe,0xbf);

  WL_WriteByte(iVar5 + 0xf,0);

  if (*(short *)(ctx + 0xe) == 1) {

    WL_WriteByte(iVar5 + 0x10,*(ushort *)(iVar4 + 0x20) & 0xff);

    WL_WriteByte(iVar5 + 0x11,(int)(uint)*(ushort *)(iVar4 + 0x20) >> 8);

  }

  else {

    WL_WriteByte(iVar5 + 0x10,0xff);

    WL_WriteByte(iVar5 + 0x11,0xff);

  }

  base = *DAT_03802188/*0x0380FFF0*/;

  WL_WriteByte(iVar5 + 0x12,base & 0xff);

  iVar4 = iVar5 + 0x14;

  WL_WriteByte(iVar5 + 0x13,base >> 8);

  iStack_2c = *(int *)(ctx + 0x9c);

  uStack_1c = 0;

  while( true ) {

    if (*(ushort *)(ctx + 0xa0) <= uStack_1c) break;

    uVar6 = WL_ReadByte(iStack_2c);

    WL_WriteByte(iVar4,uVar6);

    iVar4 = iVar4 + 1;

    iStack_2c = iStack_2c + 1;

    uStack_1c = uStack_1c + 1;

  }

  if (*(short *)(ctx + 0xa2) != 0) {

    iVar5 = *(int *)(ctx + 0x9c) + (uint)*(ushort *)(ctx + 0xa0);

    for (uStack_20 = 0; iStack_18 = iVar5 + -1, uStack_20 < *(ushort *)(ctx + 0xa0);

        uStack_20 = uStack_20 + 1) {

      uVar6 = WL_ReadByte(iStack_18);

      WL_WriteByte(iVar5,uVar6);

      iVar5 = iStack_18;

    }

  }

  if ((*(ushort *)(*DAT_03802170 + DAT_0380218c) & 4) != 0) {

    puVar8 = (undefined2 *)(iVar4 + 3U & 0xfffffffc);

    *puVar8 = (short)DAT_03802190;

    puVar8[1] = (short)DAT_03802194;

  }

  *(undefined2 *)(ctx + 0xa4) = 0;

  puVar9[5] = ((short)iVar4 + 0x1c) - sVar2;

                    /* WARNING: Could not recover jumptable at 0x0380216c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* MakeBeaconFrame_part_104 @ 0x0230A1B8 */



void MakeBeaconFrame_part_104(undefined4 param_1,short param_2,undefined4 param_3,undefined4 param_4,int param_5

                 )



{

  ushort base;

  int iVar2;

  undefined4 uVar3;

  undefined2 *puVar4;

  int unaff_r4;

  int iVar5;

  int unaff_r5;

  int unaff_r6;

  short unaff_r7;

  int iStack00000004;

  uint uStack00000010;

  uint uStack00000014;

  int iStack00000018;

  code *UNRECOVERED_JUMPTABLE;

  

  *DAT_03802184 = param_2 + 2;

  WL_WriteByte(param_1,5);

  WL_WriteByte(unaff_r4 + 4,5);

  WL_WriteByte(unaff_r4 + 5,0);

  WL_WriteByte(unaff_r4 + 6,*(ushort *)(unaff_r5 + 0x74) & 0xff);

  WL_WriteByte(unaff_r4 + 7,0);

  WL_WriteByte(unaff_r4 + 8,0);

  WL_WriteByte(unaff_r4 + 9,0);

  *(short *)(unaff_r5 + 0x96) = (short)(unaff_r4 + 10) - unaff_r7;

  *(ushort *)(unaff_r5 + 0xa2) = *(ushort *)(unaff_r5 + 0x96) & 1;

  WL_WriteByte(unaff_r4 + 10,0xdd);

  WL_WriteByte(unaff_r4 + 0xb,*(short *)(unaff_r5 + 0xa0) + 8U & 0xff);

  WL_WriteByte(unaff_r4 + 0xc,0);

  WL_WriteByte(unaff_r4 + 0xd,9);

  WL_WriteByte(unaff_r4 + 0xe,0xbf);

  WL_WriteByte(unaff_r4 + 0xf,0);

  if (*(short *)(unaff_r5 + 0xe) == 1) {

    WL_WriteByte(unaff_r4 + 0x10,*(ushort *)(param_5 + 0x20) & 0xff);

    WL_WriteByte(unaff_r4 + 0x11,(int)(uint)*(ushort *)(param_5 + 0x20) >> 8);

  }

  else {

    WL_WriteByte(unaff_r4 + 0x10,0xff);

    WL_WriteByte(unaff_r4 + 0x11,0xff);

  }

  uVar1 = *DAT_03802188;

  WL_WriteByte(unaff_r4 + 0x12,uVar1 & 0xff);

  iVar5 = unaff_r4 + 0x14;

  WL_WriteByte(unaff_r4 + 0x13,uVar1 >> 8);

  iStack00000004 = *(int *)(unaff_r5 + 0x9c);

  uStack00000014 = 0;

  while( true ) {

    if (*(ushort *)(unaff_r5 + 0xa0) <= uStack00000014) break;

    uVar3 = WL_ReadByte(iStack00000004);

    WL_WriteByte(iVar5,uVar3);

    iVar5 = iVar5 + 1;

    iStack00000004 = iStack00000004 + 1;

    uStack00000014 = uStack00000014 + 1;

  }

  if (*(short *)(unaff_r5 + 0xa2) != 0) {

    iVar2 = *(int *)(unaff_r5 + 0x9c) + (uint)*(ushort *)(unaff_r5 + 0xa0);

    for (uStack00000010 = 0; iStack00000018 = iVar2 + -1,

        uStack00000010 < *(ushort *)(unaff_r5 + 0xa0); uStack00000010 = uStack00000010 + 1) {

      uVar3 = WL_ReadByte(iStack00000018);

      WL_WriteByte(iVar2,uVar3);

      iVar2 = iStack00000018;

    }

  }

  if ((*(ushort *)(*DAT_03802170 + DAT_0380218c) & 4) != 0) {

    puVar4 = (undefined2 *)(iVar5 + 3U & 0xfffffffc);

    *puVar4 = (short)DAT_03802190;

    puVar4[1] = (short)DAT_03802194;

  }

  *(undefined2 *)(unaff_r5 + 0xa4) = 0;

  *(short *)(unaff_r6 + 10) = ((short)iVar5 + 0x1c) - unaff_r7;

                    /* WARNING: Could not recover jumptable at 0x0380216c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* TxPsPollFrame @ 0x0230A3E8 */



void TxPsPollFrame(void)



{

  undefined2 uVar1;

  short *psVar2;

  

  psVar2 = (short *)(*DAT_03802234/*0x0380FFF4*/ + DAT_03802238);

  psVar2[1] = psVar2[1] + 1;

  if (*psVar2 == 0) {

    *psVar2 = 1;

    **(undefined2 **)(psVar2 + 4) = 0;

    *(undefined2 *)(*(int *)(psVar2 + 4) + 4) = 0;

    uVar1 = WCalcManRate();

    *(undefined2 *)(*(int *)(psVar2 + 4) + 8) = uVar1;

    *DAT_03802244/*HW_0x048080A8*/ =

         (ushort)(((*(uint *)(psVar2 + 4) & DAT_0380223c) << 0xf) >> 0x10) | (ushort)DAT_03802240;

  }

  else {

    *(undefined2 *)(*(int *)(psVar2 + 4) + 4) = 0;

  }

  return;

}





/* SetManCtrlFrame @ 0x0230A448 */



void SetManCtrlFrame(int param_1)



{

  undefined2 uVar1;

  

  uVar1 = CAM_Search(param_1 + 0x18);

  *(undefined2 *)(param_1 + 2) = uVar1;

  if (*(short *)(param_1 + 2) == 0xff) {

    *(undefined2 *)(param_1 + 2) = 0;

  }

  *(short *)(param_1 + 4) = (short)*(undefined4 *)(*DAT_038022a0/*0x0380FFF4*/ + DAT_038022a4);

  if ((*(ushort *)(param_1 + 0x14) & DAT_038022a8) != 0) {

    *(short *)(param_1 + 0x12) = *(short *)(param_1 + 0x12) + 8;

  }

  CAM_IncFrameCount(param_1);

  thunk_MoveHeapBuf(*DAT_038022a0 + DAT_038022ac,*DAT_038022a0 + DAT_038022b0,param_1 + -0x10);

  TxqPri(1);

  return;

}





/* MessageDeleteTx @ 0x0230A4B4 */



void MessageDeleteTx(int param_1,int param_2)



{

  int iVar1;

  int iVar2;

  

  iVar2 = *(int *)(*DAT_03802318/*0x0380FFF4*/ + param_1 * 0xc + DAT_0380231c);

  while (iVar1 = iVar2, iVar1 != -1) {

    iVar2 = thunk_GetHeapBufNextAdrs(iVar1);

    if (param_1 != 2) {

      CAM_DecFrameCount(iVar1 + 0x10);

    }

    *(undefined2 *)(iVar1 + 0x18) = 2;

    if (param_2 != 0) {

      IssueMaDataConfirm(*DAT_03802318 + DAT_0380231c + param_1 * 0xc,iVar1);

    }

  }

  return;

}





/* DeleteAllTxFrames @ 0x0230A520 */



void DeleteAllTxFrames(void)



{

  short sVar1;

  int iVar2;

  

  iVar2 = *DAT_038023b0/*0x0380FFF4*/ + DAT_038023b4;

  sVar1 = *(short *)(*DAT_038023b0 + DAT_038023b8);

  if (sVar1 == 1) {

    MessageDeleteTx(0,1);

    MessageDeleteTx(1,0);

    MessageDeleteTx(2,1);

    if (*(short *)(iVar2 + 0x3c) != 0) {

      *(undefined2 *)(iVar2 + 0x3c) = 0;

      *(short *)(iVar2 + 0x3e) = *(short *)(iVar2 + 0x3e) + -1;

      thunk_ReleaseHeapBuf(*DAT_038023b0 + DAT_038023bc,*(undefined4 *)(iVar2 + 0x90));

    }

  }

  else if ((sVar1 == 2) || (sVar1 == 3)) {

    MessageDeleteTx(0,1);

    MessageDeleteTx(1,0);

    MessageDeleteTx(2,0);

  }

  else {

    MessageDeleteTx(0,0);

    MessageDeleteTx(1,0);

    MessageDeleteTx(2,0);

  }

  return;

}





/* DeleteTxFrames @ 0x0230A600 */



void DeleteTxFrames(uint param_1)



{

  bool bVar1;

  int iVar2;

  int iVar3;

  uint uVar4;

  

  bVar1 = false;

  iVar2 = CAM_GetFrameCount();

  if (iVar2 != 0) {

    uVar4 = 0;

    do {

      iVar2 = *(int *)(*DAT_03802498/*0x0380FFF4*/ + uVar4 * 0xc + DAT_0380249c);

      if (iVar2 != -1) {

        do {

          iVar3 = thunk_GetHeapBufNextAdrs(iVar2);

          if ((*(ushort *)(iVar2 + 0x12) == param_1) &&

             (iVar2 + 0x10 != *(int *)(uVar4 * 0x14 + *DAT_03802498 + DAT_038024a0))) {

            *(undefined2 *)(iVar2 + 0x18) = 2;

            CAM_DecFrameCount();

            IssueMaDataConfirm(*DAT_03802498 + DAT_0380249c + uVar4 * 0xc,iVar2);

            if (!bVar1) {

              bVar1 = true;

            }

          }

          iVar2 = iVar3;

        } while (iVar3 != -1);

      }

      uVar4 = uVar4 + 2;

    } while (uVar4 < 3);

  }

  return;

}





/* ResetTxqPri @ 0x0230A6A4 */



void ResetTxqPri(int param_1)



{

  int iVar1;

  int iVar2;

  

  iVar1 = *DAT_038024f8/*0x0380FFF4*/ + DAT_038024fc;

  iVar2 = iVar1 + param_1 * 0x14;

  thunk_OS_DisableIrqMask(DAT_03802500);

  *DAT_03802508/*HW_0x048080B4*/ = *(undefined2 *)(DAT_03802504 + param_1 * 2);

  if (*(short *)(iVar1 + param_1 * 0x14) != 0) {

    if ((*(ushort *)(*(int *)(iVar2 + 0xc) + 0x14) & DAT_0380250c) == 0) {

      *(undefined2 *)(*(int *)(iVar2 + 0xc) + 0xc) = *(undefined2 *)(*(int *)(iVar2 + 8) + 4);

    }

    *(undefined2 *)(*(int *)(iVar2 + 0xc) + 0x2a) = *(undefined2 *)(*(int *)(iVar2 + 8) + 0x22);

  }

  thunk_OS_EnableIrqMask();

  return;

}





/* ClearQueuedPri @ 0x0230A710 */



void ClearQueuedPri(int param_1)



{

  int iVar1;

  

  iVar1 = *DAT_0380254c/*0x0380FFF4*/ + DAT_03802550 + param_1 * 0x14;

  if (*(short *)(*DAT_0380254c + DAT_03802550 + param_1 * 0x14) != 0) {

    if (**(short **)(iVar1 + 8) == 0) {

      *(undefined2 *)(*(int *)(iVar1 + 0xc) + 8) = 2;

    }

    else {

      *(short *)(*(int *)(iVar1 + 0xc) + 8) = **(short **)(iVar1 + 8);

    }

    thunk___call_via_r2(*(undefined4 *)(iVar1 + 0xc),0,*(undefined4 *)(iVar1 + 0x10));

  }

  return;

}





/* thunk___call_via_r2 @ 0x0230A754 */



void thunk___call_via_r2(void)



{

                    /* WARNING: Could not recover jumptable at 0x0380255c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03802560/* 0x0380508D = __call_via_r2 */)();

  return;

}





/* thunk___call_via_r2 @ 0x0230A758 */



void thunk___call_via_r2(void)



{

                    /* WARNING: Could not recover jumptable at 0x0380255c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03802560)();

  return;

}





/* ClearTxData @ 0x0230A764 */



void ClearTxData(void)



{

  undefined4 uVar1;

  short *psVar2;

  

  psVar2 = (short *)(*DAT_038025c8/*0x0380FFF4*/ + DAT_038025cc);

  uVar1 = thunk_OS_DisableIrqMask(DAT_038025d0);

  if (*(short *)(*DAT_038025c8 + DAT_038025d4) == 1) {

    *DAT_038025d8/*HW_0x048080B4*/ = 9;

    if (psVar2[0x14] != 0) {

      ClearQueuedPri(2);

    }

    MessageDeleteTx(2,1);

  }

  else {

    *DAT_038025d8 = 1;

  }

  if (*psVar2 != 0) {

    ClearQueuedPri(0);

  }

  MessageDeleteTx(0,1);

  thunk_OS_EnableIrqMask(uVar1);

  return;

}





/* ClearTxMp @ 0x0230A7DC */



void ClearTxMp(void)



{

  undefined4 uVar1;

  int iVar2;

  

  iVar2 = *DAT_03802610/*0x0380FFF4*/ + DAT_03802614;

  uVar1 = thunk_OS_DisableIrqMask(DAT_03802618);

  *DAT_0380261c/*HW_0x048080B4*/ = 2;

  if (*(short *)(iVar2 + 0x3c) != 0) {

    thunk_WlIntrMpEndTask();

  }

  thunk_OS_EnableIrqMask(uVar1);

  return;

}





/* thunk_WlIntrMpEndTask @ 0x0230A820 */



void thunk_WlIntrMpEndTask(void)



{

                    /* WARNING: Could not recover jumptable at 0x03802628. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0380262c/* 0x037FD289 = WlIntrMpEndTask */)();

  return;

}





/* thunk_WlIntrMpEndTask @ 0x0230A824 */



void thunk_WlIntrMpEndTask(void)



{

                    /* WARNING: Could not recover jumptable at 0x03802628. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0380262c)();

  return;

}





/* ClearTxKeyData @ 0x0230A830 */



void ClearTxKeyData(void)



{

  int iVar1;

  

  iVar1 = *DAT_0380265c/*0x0380FFF4*/ + DAT_03802660;

  thunk_OS_DisableIrqMask(DAT_03802664);

  *DAT_03802668/*HW_0x048080B4*/ = 0xc0;

  *(undefined2 *)(iVar1 + 0x50) = 0;

  *(undefined2 *)(iVar1 + 100) = 0;

  thunk_OS_EnableIrqMask();

  return;

}





/* TxEndKeyData @ 0x0230A86C */



void TxEndKeyData(undefined2 *param_1)



{

  int iVar1;

  

  iVar1 = *DAT_0380269c/*0x0380FFF4*/ + DAT_038026a0;

  if ((*(ushort *)(*(int *)(param_1 + 4) + 4) & 0xff) == 0) {

    *(int *)(iVar1 + 0x6c) = *(int *)(iVar1 + 0x6c) + 1;

  }

  else {

    *(uint *)(iVar1 + 0x68) =

         *(int *)(iVar1 + 0x68) + (*(ushort *)(*(int *)(param_1 + 4) + 4) & 0xff);

  }

  param_1[2] = param_1[2] + 1;

  *param_1 = 0;

  return;

}





/* TxqEndBroadCast @ 0x0230A8A4 */



void TxqEndBroadCast(int param_1,int param_2)



{

  int *piVar1;

  int iVar2;

  

  iVar2 = *DAT_03802754/*0x0380FFF4*/ + DAT_03802758;

  piVar1 = (int *)(*DAT_03802754 + DAT_0380275c);

  *piVar1 = *piVar1 + 1;

  if (((uint)*(ushort *)(param_1 + 0x14) << 0x1c) >> 0x1e == 0) {

    CAM_IncFrameCount();

    thunk_MoveHeapBuf(iVar2 + 0x30,iVar2 + 0x24,param_1 + -0x10);

    TxqEndManCtrl(param_1,0);

  }

  else {

    IssueMaDataConfirm(iVar2 + 0x30,param_1 + -0x10);

  }

  piVar1 = DAT_03802754;

  *(undefined2 *)(*DAT_03802754 + DAT_03802760) = 0;

  if (-1 < (int)((uint)*(ushort *)(*(int *)(*piVar1 + DAT_03802764) + 0xc) << 0x12)) {

    *DAT_03802768/*HW_0x048080AC*/ = 8;

    *DAT_0380276c/*HW_0x048080AE*/ = 5;

    if (param_2 != 0) {

      if (*(short *)(iVar2 + 0x2c) != 0) {

        TxqPri(1);

      }

      if (*(short *)(iVar2 + 0x20) != 0) {

        TxqPri(0);

      }

    }

  }

  if (*(short *)(iVar2 + 0x38) == 0) {

    CAM_ClrTIMElementBitmap(0);

  }

  else if (param_2 != 0) {

    TxqPri(2);

  }

  return;

}





/* TxqEndPsPoll @ 0x0230A970 */



void TxqEndPsPoll(ushort *param_1)



{

  int *piVar1;

  

  piVar1 = (int *)(*DAT_038027b4/*0x0380FFF4*/ + DAT_038027b8);

  piVar1[2] = piVar1[2] + (param_1[2] & 0xff);

  if ((*param_1 & 2) == 0) {

    *piVar1 = *piVar1 + 1;

    piVar1[4] = piVar1[4] + 1;

  }

  else {

    piVar1[1] = piVar1[1] + 1;

  }

  *(undefined2 *)(*DAT_038027b4 + DAT_038027bc) = 0;

  return;

}





/* TxqEndManCtrl @ 0x0230A9C0 */



void TxqEndManCtrl(int param_1,int param_2)



{

  short sVar1;

  int ctx;

  int iVar3;

  uint uVar4;

  uint uVar5;

  int iVar6;

  ushort uVar7;

  int *piVar8;

  short *psVar9;

  

  ctx = *DAT_03802a50/*0x0380FFF4*/;

  iVar6 = ctx + DAT_03802a54;

  psVar9 = (short *)(ctx + DAT_03802a58);

  piVar8 = (int *)(ctx + DAT_03802a5c);

  iVar2 = iVar2 + DAT_03802a60;

  sVar1 = *(short *)(param_1 + 2);

  if ((*(ushort *)(param_1 + 8) & 2) == 0) {

    *piVar8 = *piVar8 + 1;

    if ((*(ushort *)(param_1 + 0x18) & 1) == 0) {

      piVar8[4] = piVar8[4] + 1;

    }

    else {

      piVar8[5] = piVar8[5] + 1;

    }

    iVar3 = CAM_GetPowerMgtMode(sVar1);

    if ((iVar3 != 0) && ((*(ushort *)(param_1 + 0x14) & DAT_03802a64) == 0)) {

      CAM_SetDoze(sVar1);

    }

  }

  else {

    piVar8[1] = piVar8[1] + 1;

  }

  if ((int)((uint)*(ushort *)(param_1 + 0x14) << 0x11) < 0) {

    piVar8[6] = piVar8[6] + 1;

  }

  piVar8[2] = piVar8[2] + (*(ushort *)(param_1 + 0xc) & 0xff);

  piVar8 = DAT_03802a50;

  uVar7 = *(ushort *)(param_1 + 0x14) & 0xfc;

  if (uVar7 < 0xa1) {

    if (uVar7 < 0xa0) {

      if (uVar7 < 0x11) {

        if (uVar7 != 0x10) goto LAB_03802a18;

      }

      else if (uVar7 != 0x30) goto LAB_03802a18;

      if ((*(ushort *)(param_1 + 8) & 2) == 0) {

        if (*(short *)(param_1 + 0x2e) == 0) {

          CAM_SetStaState(sVar1,0x40);

          if (uVar7 == 0x10) {

            MLME_IssueAssIndication(param_1 + 0x18,*(undefined2 *)(param_1 + 0x30),

                         param_1 + 0x14 + (uint)*(ushort *)(param_1 + 0x12));

          }

          else {

            MLME_IssueReAssIndication(param_1 + 0x18,*(undefined2 *)(param_1 + 0x30),

                         param_1 + 0x14 + (uint)*(ushort *)(param_1 + 0x12));

          }

        }

      }

      else {

        CAM_ReleaseAID(sVar1);

      }

    }

    else {

      if (*(short *)(iVar6 + 0xc) == 1) {

        if (sVar1 == 0) {

          uVar4 = 1;

          if ((*(ushort *)(param_1 + 0x18) & 1) != 0) {

            for (; uVar4 < *(ushort *)(*piVar8 + DAT_03802a68); uVar4 = uVar4 + 1) {

              uVar5 = CAM_GetStaState(uVar4);

              if (0x30 < uVar5) {

                CAM_SetStaState(uVar4 & 0xffff,0x30);

              }

            }

          }

        }

        else {

          uVar4 = CAM_GetStaState(sVar1);

          if (0x30 < uVar4) {

            CAM_SetStaState(sVar1,0x30);

          }

        }

      }

      else if (0x30 < *(ushort *)(iVar6 + 8)) {

        thunk_WSetStaState(0x30);

        WClearAids();

      }

      if (*psVar9 == 0x71) {

        *(undefined2 *)(*(int *)(psVar9 + 0xe) + 4) = 0;

        *psVar9 = 0;

        IssueMlmeConfirm();

      }

    }

  }

  else if (uVar7 < 0xb1) {

    if ((uVar7 == 0xb0) && ((*(ushort *)(param_1 + 8) & 2) == 0)) {

      if ((*(short *)(param_1 + 0x2c) == 0) &&

         ((*(short *)(param_1 + 0x2e) == 2 && (*(short *)(param_1 + 0x30) == 0)))) {

        CAM_SetStaState(sVar1,0x30);

        MLME_IssueAuthIndication(param_1 + 0x18,*(undefined2 *)(param_1 + 0x2c));

      }

      else if ((*(short *)(param_1 + 0x2c) == 1) &&

              ((*(short *)(param_1 + 0x2e) == 4 && (*(short *)(param_1 + 0x30) == 0)))) {

        CAM_SetStaState(sVar1,0x30);

        MLME_IssueAuthIndication(param_1 + 0x18,*(undefined2 *)(param_1 + 0x2c));

      }

    }

  }

  else if (uVar7 == 0xc0) {

    if (*(short *)(iVar6 + 0xc) == 1) {

      if (sVar1 == 0) {

        uVar4 = 1;

        if ((*(ushort *)(param_1 + 0x18) & 1) != 0) {

          for (; uVar4 < *(ushort *)(*piVar8 + DAT_03802a68); uVar4 = uVar4 + 1) {

            uVar5 = CAM_GetStaState(uVar4);

            if (0x20 < uVar5) {

              CAM_SetStaState(uVar4 & 0xffff,0x20);

            }

          }

        }

      }

      else {

        uVar4 = CAM_GetStaState(sVar1);

        if (0x20 < uVar4) {

          CAM_SetStaState(sVar1,0x20);

        }

      }

    }

    else if (0x20 < *(ushort *)(iVar6 + 8)) {

      thunk_WSetStaState(0x20);

      WClearAids();

    }

    if (*psVar9 == 0x41) {

      *(undefined2 *)(*(int *)(psVar9 + 0xe) + 4) = 0;

      *psVar9 = 0;

      IssueMlmeConfirm();

    }

  }

LAB_03802a18:

  CAM_DecFrameCount(param_1);

  thunk_ReleaseHeapBuf(iVar2,param_1 + -0x10);

  *(undefined2 *)(*DAT_03802a50 + DAT_03802a6c) = 0;

  if ((param_2 != 0) && (*(short *)(iVar2 + 8) != 0)) {

    TxqPri(1);

  }

  return;

}





/* TxqEndData @ 0x0230AC70 */



void TxqEndData(int param_1,int param_2)



{

  int ctx;

  int *piVar2;

  int iVar3;

  int iVar4;

  

  ctx = *DAT_03802b78/*0x0380FFF4*/;

  iVar4 = ctx + DAT_03802b7c;

  iVar3 = ctx + DAT_03802b80;

  piVar2 = (int *)(ctx + DAT_03802b84);

  CAM_DecFrameCount();

  if ((*(ushort *)(param_1 + 8) & 2) == 0) {

    *piVar2 = *piVar2 + 1;

    if ((int)((uint)*(ushort *)(param_1 + 0x14) << 0x17) < 0) {

      if ((*(ushort *)(param_1 + 0x24) & 1) == 0) {

        piVar2[4] = piVar2[4] + 1;

      }

      else {

        piVar2[5] = piVar2[5] + 1;

      }

    }

    else if ((*(ushort *)(param_1 + 0x18) & 1) == 0) {

      piVar2[4] = piVar2[4] + 1;

    }

    else {

      piVar2[5] = piVar2[5] + 1;

    }

  }

  else {

    piVar2[1] = piVar2[1] + 1;

  }

  if ((int)((uint)*(ushort *)(param_1 + 0x14) << 0x11) < 0) {

    piVar2[6] = piVar2[6] + 1;

  }

  IssueMaDataConfirm(iVar4,param_1 + -0x10);

  *(undefined2 *)(*DAT_03802b78 + DAT_03802b88) = 0;

  iVar1 = CAM_GetPowerMgtMode(*(undefined2 *)(param_1 + 2));

  if ((iVar1 != 0) && ((*(ushort *)(param_1 + 0x14) & DAT_03802b8c) == 0)) {

    CAM_SetDoze(*(undefined2 *)(param_1 + 2));

  }

  if (param_2 != 0) {

    if (*(short *)(iVar4 + 8) == 0) {

      if ((((((uint)*(ushort *)(iVar3 + 0xc) + DAT_03802b90 & 0xffff) < 2) &&

           (*(short *)(iVar3 + 8) == 0x40)) && (*(short *)(iVar3 + 0xe) != 0)) &&

         ((iVar1 = CAM_GetFrameCount(*(undefined2 *)(iVar3 + 0x88)), iVar1 == 0 &&

          (*(short *)(iVar3 + 0x8e) == 0)))) {

        WSetPowerState(1);

      }

    }

    else {

      TxqPri(0);

    }

  }

  return;

}





/* CopyTxFrmToMacBuf @ 0x0230AD94 */



void CopyTxFrmToMacBuf(int param_1,int param_2)



{

  ushort *puVar1;

  int *piVar2;

  undefined2 *puVar3;

  

  if ((*(ushort *)(param_2 + 0x24) & DAT_03802c60) == 0) {

    if (*(ushort *)(param_2 + 0xc) == DAT_03802c64) {

      DMA_Write(param_1,param_2 + 0x18,*(ushort *)(param_2 + 0x16) + 0x24);

    }

    else {

      DMA_WriteHeaderData(param_1,param_2 + 0x18,*(undefined4 *)(param_2 + 0x3c),

                   *(undefined2 *)(param_2 + 0x16));

    }

  }

  else {

    if (*(ushort *)(param_2 + 0xc) == DAT_03802c64) {

      DMA_WepWriteHeaderData(param_1,param_2 + 0x18,param_2 + 0x3c,*(undefined2 *)(param_2 + 0x16));

    }

    else {

      DMA_WepWriteHeaderData(param_1,param_2 + 0x18,*(undefined4 *)(param_2 + 0x3c),

                   *(undefined2 *)(param_2 + 0x16));

    }

    puVar1 = DAT_03802c68/*HW_0x04808044*/;

    *(ushort *)(param_1 + 0x24) = *DAT_03802c68 + *DAT_03802c68 * 0x100;

    ctx = DAT_03802c6c/*0x0380FFF4*/;

    *(ushort *)(param_1 + 0x26) = *puVar1 & 0xff | *(short *)(*DAT_03802c6c + DAT_03802c70) << 0xe;

    if ((*(ushort *)(*ctx + DAT_03802c74) & 8) != 0) {

      puVar3 = (undefined2 *)(param_1 + (uint)*(ushort *)(param_2 + 0x22) + 5 & 0xfffffffe);

      *puVar3 = 0;

      puVar3[1] = 0;

    }

  }

  if ((*(ushort *)(*DAT_03802c6c + DAT_03802c74) & 4) != 0) {

    puVar3 = (undefined2 *)(param_1 + (uint)*(ushort *)(param_2 + 0x22) + 0xb & 0xfffffffc);

    *puVar3 = (short)DAT_03802c78;

    puVar3[1] = (short)DAT_03802c7c;

  }

  return;

}





/* TxqBroadCast @ 0x0230AE80 */



void TxqBroadCast(void)



{

  ushort uVar1;

  undefined4 uVar2;

  short *psVar3;

  int *piVar4;

  uint uVar5;

  

  psVar3 = (short *)(*DAT_03802cec/*0x0380FFF4*/ + DAT_03802cf0);

  piVar4 = (int *)(*DAT_03802cec + DAT_03802cf4);

  uVar1 = *(ushort *)(piVar4 + 2);

  if (uVar1 != 0) {

    uVar2 = thunk_OS_DisableIrqMask(DAT_03802cf8);

    if (*psVar3 == 0) {

      *psVar3 = 1;

      psVar3[1] = psVar3[1] + 1;

      uVar5 = *(uint *)(psVar3 + 4);

      *(int *)(psVar3 + 6) = *piVar4 + 0x10;

      CopyTxFrmToMacBuf(uVar5);

      if (1 < uVar1) {

        *(ushort *)(uVar5 + 0xc) = *(ushort *)(uVar5 + 0xc) | (ushort)DAT_03802cfc;

      }

      *DAT_03802d08/*HW_0x048080A8*/ = (ushort)((uVar5 & DAT_03802d00) >> 1) | (ushort)DAT_03802d04;

      thunk_OS_EnableIrqMask(uVar2);

    }

    else {

      thunk_OS_EnableIrqMask();

    }

  }

  return;

}





/* TxqPri @ 0x0230AF0C */



void TxqPri(int param_1)



{

  undefined2 uVar1;

  ushort uVar2;

  int ctx;

  int *piVar4;

  undefined4 uVar5;

  int iVar6;

  uint uVar7;

  ushort *puVar8;

  int iVar9;

  short *psVar10;

  uint uVar11;

  int iVar12;

  int iVar13;

  int local_24;

  

  ctx = *DAT_03802e80/*0x0380FFF4*/;

  iVar13 = ctx + DAT_03802e84;

  iVar9 = iVar3 + DAT_03802e88;

  psVar10 = (short *)(iVar9 + param_1 * 0x14);

  piVar4 = (int *)(iVar3 + DAT_03802e8c + param_1 * 0xc);

  if ((short)piVar4[2] != 0) {

    uVar5 = thunk_OS_DisableIrqMask(DAT_03802e90);

    if (*psVar10 == 0) {

      iVar3 = *piVar4;

      while (local_24 = iVar3, local_24 != -1) {

        iVar3 = thunk_GetHeapBufNextAdrs();

        iVar12 = local_24 + 0x10;

        uVar1 = *(undefined2 *)(local_24 + 0x12);

        if ((uint)*(ushort *)(iVar13 + 0x8c) <

            (*(int *)(iVar13 + 0xa8) - (uint)*(ushort *)(local_24 + 0x14) & 0xffff)) {

          *(short *)(iVar9 + 0xb0) = *(short *)(iVar9 + 0xb0) + 1;

          *(undefined2 *)(local_24 + 0x18) = 2;

          psVar10[2] = psVar10[2] + 1;

          thunk___call_via_r2(iVar12,0,*(undefined4 *)(psVar10 + 8));

        }

        else {

          if ((param_1 != 0) && ((param_1 != 1 || (iVar6 = CAM_GetStaState(uVar1), iVar6 != 0x40))))

          goto LAB_03802df4;

          iVar6 = CAM_IsActive(uVar1);

          if (iVar6 != 0) {

            iVar6 = CAM_GetStaState(uVar1);

            if (iVar6 == 0x40) {

LAB_03802df4:

              *psVar10 = 1;

              psVar10[1] = psVar10[1] + 1;

              *(int *)(psVar10 + 6) = iVar12;

              uVar11 = *(uint *)(psVar10 + 4);

              if (*(short *)(iVar13 + 0x10) == 0) {

                WSetPowerState(2);

              }

              CopyTxFrmToMacBuf(uVar11,local_24);

              if ((*(short *)(iVar13 + 0xc) == 1) && (uVar7 = CAM_GetFrameCount(uVar1), 1 < uVar7)) {

                *(ushort *)(uVar11 + 0xc) = *(ushort *)(uVar11 + 0xc) | (ushort)DAT_03802e94;

              }

              puVar8 = (ushort *)(param_1 * 4 + DAT_03802e98/*HW_0x048080A0*/);

              uVar2 = (ushort)((uVar11 & DAT_03802e9c) >> 1);

              if ((*(ushort *)(local_24 + 0x24) & 0xc) == 4) {

                *puVar8 = uVar2 | (ushort)DAT_03802ea0;

              }

              else if ((*(ushort *)(local_24 + 0x24) & 0xfc) == 0x50) {

                *puVar8 = uVar2 | (ushort)DAT_03802ea4;

              }

              else {

                *puVar8 = uVar2 | (ushort)DAT_03802ea8;

              }

              thunk_OS_EnableIrqMask(uVar5);

              return;

            }

            *(undefined2 *)(local_24 + 0x18) = 2;

            IssueMaDataConfirm(piVar4,local_24);

            CAM_DecFrameCount(iVar12);

          }

        }

      }

      thunk_OS_EnableIrqMask(uVar5);

    }

    else {

      thunk_OS_EnableIrqMask();

    }

  }

  return;

}





/* DefragTimerTask @ 0x0230B0AC */



/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */



void DefragTimerTask(void)



{

  short sVar1;

  int *ctx;

  short *psVar3;

  uint i;

  int iVar5;

  

  ctx = DAT_03802eec/*0x0380FFF4*/;

  iVar5 = *DAT_03802eec + _spi_handler_11;

  i = 0;

  do {

    psVar3 = (short *)(iVar5 + i * 0x18);

    sVar1 = *(short *)(iVar5 + i * 0x18);

    if ((sVar1 != 0) && (*psVar3 = sVar1 + -1, *psVar3 == 0)) {

      thunk_ReleaseHeapBuf(*piVar2 + iRam03802ef4,*(undefined4 *)(psVar3 + 10));

    }

    i = i + 1;

  } while (i < 3);

  return;

}





/* DefragTimerTask_part_44 @ 0x0230B0F0 */



void DefragTimerTask_part_44(ushort *param_1,int param_2)



{

  int iVar1;

  int iVar2;

  undefined2 *puVar3;

  uint i;

  int iVar5;

  int iVar6;

  int iVar7;

  uint uStack_24;

  int iStack_20;

  uint uStack_1c;

  

  iVar7 = *DAT_03803098/*0x0380FFF4*/ + DAT_0380309c;

  iVar1 = *DAT_03803098 + DAT_038030a0;

  param_1[4] = param_1[4] - 0x18;

  i = 0;

  do {

    if (2 < uVar4) {

LAB_03802f9a:

      if (uVar4 != 3) {

        iVar5 = uVar4 * 0x18;

        iVar6 = *(int *)(iVar1 + iVar5 + 0x14);

        uVar4 = *(ushort *)(iVar6 + 0x20) + uStack_1c;

        if (DAT_038030a8 < uVar4) {

          thunk_ReleaseHeapBuf(iVar7 + 0xc,iVar6);

          *(undefined2 *)(iVar1 + iVar5) = 0;

        }

        else {

          thunk_MIi_CpuCopy16((int)param_1 + iStack_20 + 0x24,

                             iVar6 + 0x3c + (uint)*(ushort *)(iVar6 + 0x20),uStack_1c + 1);

          *(short *)(iVar6 + 0x20) = (short)uVar4;

          iVar2 = thunk__s32_div_f(*param_1 & 0xf0,0x10);

          puVar3 = (undefined2 *)(iVar1 + iVar5);

          puVar3[8] = puVar3[8] & 0xfff0 |

                      (puVar3[8] & 0xf) + ((short)iVar2 - (short)uStack_24) & 0xf;

          *(int *)(*DAT_03803098 + DAT_038030ac) = *(int *)(*DAT_03803098 + DAT_038030ac) + iVar2;

          if ((*param_1 & DAT_038030b0) == 0) {

            *puVar3 = 0;

            *(ushort *)(iVar6 + 0x18) = (*(ushort *)(iVar6 + 0x18) & 0xff0f) + 0x10;

            *(short *)(iVar6 + 0x20) = *(short *)(iVar6 + 0x20) + 0x18;

            if ((*(ushort *)(iVar6 + 0x18) & 0xf) == 0) {

              thunk_MoveHeapBuf(iVar7 + 0xc,iVar7 + 0x60,iVar6);

              thunk_AddTask(1,7);

            }

            else if ((*(ushort *)(iVar6 + 0x18) & 0xf) == 8) {

              thunk_MoveHeapBuf(iVar7 + 0xc,iVar7 + 0x48,iVar6);

              thunk_AddTask(2,6);

            }

            else {

              thunk_ReleaseHeapBuf(iVar7 + 0xc,iVar6);

            }

          }

        }

      }

      return;

    }

    iVar5 = i * 0x18;

    iVar6 = iVar1 + iVar5;

    if ((((*(short *)(iVar1 + iVar5) != 0) && (iVar2 = MatchMacAdrs(iVar6 + 4,param_2), iVar2 != 0))

        && (iVar2 = MatchMacAdrs(iVar6 + 10,param_2 + 6), iVar2 != 0)) &&

       (((uint)*(ushort *)(param_2 + 0xc) << 0x10) >> 0x14 ==

        ((uint)*(ushort *)(iVar6 + 0x10) << 0x10) >> 0x14)) {

      uStack_24 = (uint)*(ushort *)(iVar1 + iVar5 + 0x10) - (uint)*(ushort *)(param_2 + 0xc);

      if ((uStack_24 & DAT_038030a4) != 0) {

        return;

      }

      iStack_20 = *(ushort *)(iVar1 + iVar5 + 2) * uStack_24;

      uStack_1c = (uint)param_1[4] - iStack_20;

      if (uStack_1c == 0) {

        return;

      }

      if ((uStack_1c & DAT_038030a4) != 0) {

        return;

      }

      goto LAB_03802f9a;

    }

    i = i + 1;

  } while( true );

}





/* MoreDefragment @ 0x0230B0F8 */



void MoreDefragment(ushort *param_1,int param_2)



{

  int iVar1;

  int iVar2;

  undefined2 *puVar3;

  uint i;

  int iVar5;

  int iVar6;

  int iVar7;

  uint uStack_24;

  int iStack_20;

  uint uStack_1c;

  

  iVar7 = *DAT_03803098 + DAT_0380309c;

  iVar1 = *DAT_03803098 + DAT_038030a0;

  param_1[4] = param_1[4] - 0x18;

  i = 0;

  do {

    if (2 < i) {

LAB_03802f9a:

      if (i != 3) {

        iVar5 = i * 0x18;

        iVar6 = *(int *)(iVar1 + iVar5 + 0x14);

        i = *(ushort *)(iVar6 + 0x20) + uStack_1c;

        if (DAT_038030a8 < i) {

          thunk_ReleaseHeapBuf(iVar7 + 0xc,iVar6);

          *(undefined2 *)(iVar1 + iVar5) = 0;

        }

        else {

          thunk_MIi_CpuCopy16((int)param_1 + iStack_20 + 0x24,

                             iVar6 + 0x3c + (uint)*(ushort *)(iVar6 + 0x20),uStack_1c + 1);

          *(short *)(iVar6 + 0x20) = (short)i;

          iVar2 = thunk__s32_div_f(*param_1 & 0xf0,0x10);

          puVar3 = (undefined2 *)(iVar1 + iVar5);

          puVar3[8] = puVar3[8] & 0xfff0 |

                      (puVar3[8] & 0xf) + ((short)iVar2 - (short)uStack_24) & 0xf;

          *(int *)(*DAT_03803098 + DAT_038030ac) = *(int *)(*DAT_03803098 + DAT_038030ac) + iVar2;

          if ((*param_1 & DAT_038030b0) == 0) {

            *puVar3 = 0;

            *(ushort *)(iVar6 + 0x18) = (*(ushort *)(iVar6 + 0x18) & 0xff0f) + 0x10;

            *(short *)(iVar6 + 0x20) = *(short *)(iVar6 + 0x20) + 0x18;

            if ((*(ushort *)(iVar6 + 0x18) & 0xf) == 0) {

              thunk_MoveHeapBuf(iVar7 + 0xc,iVar7 + 0x60,iVar6);

              thunk_AddTask(1,7);

            }

            else if ((*(ushort *)(iVar6 + 0x18) & 0xf) == 8) {

              thunk_MoveHeapBuf(iVar7 + 0xc,iVar7 + 0x48,iVar6);

              thunk_AddTask(2,6);

            }

            else {

              thunk_ReleaseHeapBuf(iVar7 + 0xc,iVar6);

            }

          }

        }

      }

      return;

    }

    iVar5 = uVar4 * 0x18;

    iVar6 = iVar1 + iVar5;

    if ((((*(short *)(iVar1 + iVar5) != 0) && (iVar2 = MatchMacAdrs(iVar6 + 4,param_2), iVar2 != 0))

        && (iVar2 = MatchMacAdrs(iVar6 + 10,param_2 + 6), iVar2 != 0)) &&

       (((uint)*(ushort *)(param_2 + 0xc) << 0x10) >> 0x14 ==

        ((uint)*(ushort *)(iVar6 + 0x10) << 0x10) >> 0x14)) {

      uStack_24 = (uint)*(ushort *)(iVar1 + iVar5 + 0x10) - (uint)*(ushort *)(param_2 + 0xc);

      if ((uStack_24 & DAT_038030a4) != 0) {

        return;

      }

      iStack_20 = *(ushort *)(iVar1 + iVar5 + 2) * uStack_24;

      uStack_1c = (uint)param_1[4] - iStack_20;

      if (uStack_1c == 0) {

        return;

      }

      if ((uStack_1c & DAT_038030a4) != 0) {

        return;

      }

      goto LAB_03802f9a;

    }

    uVar4 = uVar4 + 1;

  } while( true );

}





/* MoreDefragment_part_40 @ 0x0230B138 */



void MoreDefragment_part_40(int param_1)



{

  int iVar1;

  uint uVar2;

  int iVar3;

  undefined2 *puVar4;

  uint unaff_r4;

  int unaff_r5;

  int iVar5;

  ushort *unaff_r6;

  int unaff_r7;

  int in_stack_00000000;

  int in_stack_00000004;

  uint in_stack_0000000c;

  int in_stack_00000010;

  uint in_stack_00000014;

  int in_stack_00000018;

  

  while (((param_1 == 0 || (iVar1 = MatchMacAdrs(unaff_r5 + 10,in_stack_00000000 + 6), iVar1 == 0))

         || (((uint)*(ushort *)(in_stack_00000000 + 0xc) << 0x10) >> 0x14 !=

             ((uint)*(ushort *)(unaff_r5 + 0x10) << 0x10) >> 0x14))) {

    do {

      unaff_r4 = unaff_r4 + 1;

      if (2 < unaff_r4) goto LAB_03802f9a;

      in_stack_00000018 = unaff_r4 * 0x18;

      unaff_r5 = in_stack_00000004 + in_stack_00000018;

    } while (*(short *)(in_stack_00000004 + in_stack_00000018) == 0);

    param_1 = MatchMacAdrs(unaff_r5 + 4,in_stack_00000000);

  }

  in_stack_0000000c =

       (uint)*(ushort *)(in_stack_00000004 + in_stack_00000018 + 0x10) -

       (uint)*(ushort *)(in_stack_00000000 + 0xc);

  if ((in_stack_0000000c & DAT_038030a4) == 0) {

    in_stack_00000010 = *(ushort *)(in_stack_00000004 + in_stack_00000018 + 2) * in_stack_0000000c;

    in_stack_00000014 = (uint)unaff_r6[4] - in_stack_00000010;

    if ((in_stack_00000014 != 0) && ((in_stack_00000014 & DAT_038030a4) == 0)) {

LAB_03802f9a:

      if (unaff_r4 != 3) {

        iVar1 = unaff_r4 * 0x18;

        iVar5 = *(int *)(in_stack_00000004 + iVar1 + 0x14);

        uVar2 = *(ushort *)(iVar5 + 0x20) + in_stack_00000014;

        if (DAT_038030a8 < uVar2) {

          thunk_ReleaseHeapBuf(unaff_r7 + 0xc,iVar5);

          *(undefined2 *)(in_stack_00000004 + iVar1) = 0;

        }

        else {

          thunk_MIi_CpuCopy16((int)unaff_r6 + in_stack_00000010 + 0x24,

                             iVar5 + 0x3c + (uint)*(ushort *)(iVar5 + 0x20),in_stack_00000014 + 1);

          *(short *)(iVar5 + 0x20) = (short)uVar2;

          iVar3 = thunk__s32_div_f(*unaff_r6 & 0xf0,0x10);

          puVar4 = (undefined2 *)(in_stack_00000004 + iVar1);

          puVar4[8] = puVar4[8] & 0xfff0 |

                      (puVar4[8] & 0xf) + ((short)iVar3 - (short)in_stack_0000000c) & 0xf;

          *(int *)(*DAT_03803098 + DAT_038030ac) = *(int *)(*DAT_03803098 + DAT_038030ac) + iVar3;

          if ((*unaff_r6 & DAT_038030b0) == 0) {

            *puVar4 = 0;

            *(ushort *)(iVar5 + 0x18) = (*(ushort *)(iVar5 + 0x18) & 0xff0f) + 0x10;

            *(short *)(iVar5 + 0x20) = *(short *)(iVar5 + 0x20) + 0x18;

            if ((*(ushort *)(iVar5 + 0x18) & 0xf) == 0) {

              thunk_MoveHeapBuf(unaff_r7 + 0xc,unaff_r7 + 0x60,iVar5);

              thunk_AddTask(1,7);

            }

            else if ((*(ushort *)(iVar5 + 0x18) & 0xf) == 8) {

              thunk_MoveHeapBuf(unaff_r7 + 0xc,unaff_r7 + 0x48,iVar5);

              thunk_AddTask(2,6);

            }

            else {

              thunk_ReleaseHeapBuf(unaff_r7 + 0xc,iVar5);

            }

          }

        }

      }

    }

  }

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x0230B2B4 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x038030b8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038030bc/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x0230B2B8 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x038030b8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038030bc)();

  return;

}





/* thunk__s32_div_f @ 0x0230B2C0 */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x038030c4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038030c8/* 0x03804BA4 = _s32_div_f */)();

  return;

}





/* thunk__s32_div_f @ 0x0230B2C4 */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x038030c4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038030c8)();

  return;

}





/* NewDefragment @ 0x0230B2CC */



void NewDefragment(ushort *param_1,int param_2)



{

  undefined2 uVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  uint uVar5;

  int iVar6;

  int iVar7;

  uint uVar8;

  uint local_24;

  

  iVar7 = *DAT_03803254/*0x0380FFF4*/ + DAT_03803258;

  local_24 = 0;

  uVar5 = 0xffffffff;

  while( true ) {

    if (2 < local_24) {

      if (uVar5 != 0xffffffff) {

        iVar2 = thunk_AllocateHeapBuf(*DAT_03803254 + DAT_03803264,DAT_03803268);

        if (iVar2 == 0) {

          SetFatalErr(4);

        }

        else {

          iVar6 = uVar5 * 0x18;

          iVar3 = iVar7 + iVar6;

          thunk_MIi_CpuCopy16(param_2,iVar3 + 4,0x10);

          *(undefined2 *)(iVar7 + iVar6) = 5;

          *(int *)(iVar7 + iVar6 + 0x14) = iVar2;

          thunk_MIi_CpuCopy16(param_1,iVar2 + 0x18,param_1[4] + 0xc);

          thunk_MI_WaitDma(*(undefined4 *)(*DAT_03803254 + DAT_0380326c));

          iVar4 = thunk__s32_div_f(*(ushort *)(iVar2 + 0x18) & 0xf0,0x10);

          *(ushort *)(iVar3 + 0x10) = *(ushort *)(iVar3 + 0x10) & 0xfff0 | (ushort)iVar4 & 0xf;

          *(int *)(*DAT_03803254 + DAT_03803260) = *(int *)(*DAT_03803254 + DAT_03803260) + iVar4;

          *(ushort *)(iVar2 + 0x20) = param_1[4] - 0x18;

          uVar1 = thunk__u32_div_f(*(undefined2 *)(iVar2 + 0x20));

          *(undefined2 *)(iVar7 + iVar6 + 2) = uVar1;

        }

      }

      return;

    }

    iVar2 = local_24 * 0x18;

    iVar3 = iVar7 + iVar2;

    uVar8 = local_24;

    if ((((*(short *)(iVar7 + iVar2) != 0) &&

         (iVar4 = MatchMacAdrs(iVar3 + 4,param_2), uVar8 = uVar5, iVar4 != 0)) &&

        (iVar4 = MatchMacAdrs(iVar3 + 10,param_2 + 6), iVar4 != 0)) &&

       (((uint)*(ushort *)(param_2 + 0xc) << 0x10) >> 0x14 ==

        ((uint)*(ushort *)(iVar3 + 0x10) << 0x10) >> 0x14)) break;

    local_24 = local_24 + 1;

    uVar5 = uVar8;

  }

  iVar4 = thunk__s32_div_f(*param_1 & 0xf0,0x10);

  uVar5 = iVar4 - (*(ushort *)(iVar3 + 0x10) & 0xf);

  if (uVar5 == 0) {

    return;

  }

  if ((uVar5 & DAT_0380325c) != 0) {

    return;

  }

  iVar7 = *(int *)(iVar7 + iVar2 + 0x14);

  uVar5 = (uint)*(ushort *)(iVar7 + 0x20);

  uVar8 = (param_1[4] - uVar5) - 0x18;

  if (uVar8 == 0) {

    return;

  }

  if ((uVar8 & DAT_0380325c) != 0) {

    return;

  }

  thunk_MIi_CpuCopy16((int)param_1 + uVar5 + 0x24,iVar7 + 0x3c + uVar5,uVar8);

  *(short *)(iVar7 + 0x20) = *(short *)(iVar7 + 0x20) + (short)uVar8;

  *(ushort *)(iVar3 + 0x10) = *(ushort *)(iVar3 + 0x10) & 0xfff0 | (ushort)iVar4 & 0xf;

  *(int *)(*DAT_03803254 + DAT_03803260) = *(int *)(*DAT_03803254 + DAT_03803260) + iVar4;

  return;

}





/* thunk__s32_div_f @ 0x0230B470 */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x03803274. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03803278/* 0x03804BA4 = _s32_div_f */)();

  return;

}





/* thunk__s32_div_f @ 0x0230B474 */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x03803274. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03803278)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x0230B47C */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x03803280. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03803284/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x0230B480 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x03803280. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03803284)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x0230B488 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x0380328c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03803290/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x0230B48C */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x0380328c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03803290)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x0230B494 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x03803298. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0380329c/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x0230B498 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x03803298. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0380329c)();

  return;

}





/* thunk_MI_WaitDma @ 0x0230B4A0 */



void thunk_MI_WaitDma(void)



{

                    /* WARNING: Could not recover jumptable at 0x038032a8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038032ac/* 0x037FF225 = MI_WaitDma */)();

  return;

}





/* thunk_MI_WaitDma @ 0x0230B4A4 */



void thunk_MI_WaitDma(void)



{

                    /* WARNING: Could not recover jumptable at 0x038032a8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038032ac)();

  return;

}





/* thunk__s32_div_f @ 0x0230B4B0 */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x038032b4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038032b8/* 0x03804BA4 = _s32_div_f */)();

  return;

}





/* thunk__s32_div_f @ 0x0230B4B4 */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x038032b4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038032b8)();

  return;

}





/* thunk__u32_div_f @ 0x0230B4BC */



void thunk__u32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x038032c0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038032c4/* 0x03804DB0 = _u32_div_f */)();

  return;

}





/* thunk__u32_div_f @ 0x0230B4C0 */



void thunk__u32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x038032c0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038032c4)();

  return;

}





/* DefragTask @ 0x0230B4C8 */



void DefragTask(void)



{

  int iVar1;

  int iVar2;

  uint uVar3;

  undefined1 auStack_28 [6];

  undefined1 auStack_22 [6];

  undefined2 local_1c;

  

  iVar1 = *DAT_038033a0/*0x0380FFF4*/ + DAT_038033a4;

  iVar2 = *(int *)(iVar1 + 0x6c);

  if (iVar2 == -1) {

    return;

  }

  if ((*(short *)(*DAT_038033a0 + DAT_038033a8) == 0x40) &&

     (*(ushort *)(iVar2 + 0x20) <= DAT_038033ac)) {

    uVar3 = (uint)*(ushort *)(iVar2 + 0x24);

    if ((uVar3 & DAT_038033b0) == 0) {

      WSetMacAdrs1(auStack_28,iVar2 + 0x28);

      if ((uVar3 & DAT_038033b4) == 0) {

        WSetMacAdrs1(auStack_22,iVar2 + 0x2e);

      }

      else {

        WSetMacAdrs1(auStack_22,iVar2 + 0x34);

      }

    }

    else {

      WSetMacAdrs1(auStack_28,iVar2 + 0x34);

      if ((uVar3 & DAT_038033b4) != 0) goto LAB_0380337c;

      WSetMacAdrs1(auStack_22,iVar2 + 0x2e);

    }

    local_1c = *(undefined2 *)(iVar2 + 0x3a);

    if (((uVar3 & DAT_038033b8) == 0) || ((*(ushort *)(iVar2 + 0x3a) & 0xf) != 0)) {

      MoreDefragment(iVar2 + 0x18,auStack_28);

    }

    else {

      NewDefragment(iVar2 + 0x18,auStack_28);

    }

  }

LAB_0380337c:

  thunk_ReleaseHeapBuf(iVar1 + 0x6c,iVar2);

  if (*(short *)(iVar1 + 0x74) != 0) {

    thunk_AddTask(2,9);

  }

  return;

}





/* CheckChallengeText @ 0x0230B5BC */



undefined4 CheckChallengeText(int param_1)



{

  ushort uVar1;

  uint uVar2;

  uint uVar3;

  undefined4 uVar4;

  ushort *puVar5;

  uint i;

  

  CAM_GetAuthSeed(*(undefined2 *)(param_1 + 2));

  RND_seed();

  puVar5 = (ushort *)(param_1 + 0x34);

  uVar2 = WL_ReadByte(param_1 + 0x33);

  i = 0;

  while( true ) {

    if (uVar2 >> 1 <= i) {

      if (((uVar2 & 1) == 0) || (uVar1 = RND_rand(), (*puVar5 & 0xff) == (uVar1 & 0xff))) {

        uVar4 = 1;

      }

      else {

        uVar4 = 0;

      }

      return uVar4;

    }

    uVar3 = RND_rand();

    uVar1 = *puVar5;

    puVar5 = puVar5 + 1;

    if (uVar1 != uVar3) break;

    i = i + 1;

  }

  return 0;

}





/* SetChallengeText @ 0x0230B61C */



void SetChallengeText(undefined4 param_1,int param_2)



{

  short sVar1;

  undefined2 uVar2;

  uint uVar3;

  undefined2 *puVar4;

  uint uVar5;

  

  sVar1 = *DAT_0380346c/*HW_0x04808044*/ + *DAT_0380346c * 0x100;

  if (sVar1 == 0) {

    sVar1 = 1;

  }

  RND_seed(sVar1);

  CAM_SetAuthSeed(param_1,sVar1);

  puVar4 = (undefined2 *)(param_2 + 0x34);

  uVar3 = WL_ReadByte(param_2 + 0x33);

  for (uVar5 = 0; uVar5 < uVar3; uVar5 = uVar5 + 2) {

    uVar2 = RND_rand();

    *puVar4 = uVar2;

    puVar4 = puVar4 + 1;

  }

  return;

}





/* RxManCtrlTask @ 0x0230B670 */



void RxManCtrlTask(void)



{

  ushort uVar1;

  short sVar2;

  int iVar3;

  int iVar4;

  uint uVar5;

  uint uVar6;

  int ctx;

  int iVar8;

  uint uVar9;

  int iVar10;

  uint uVar11;

  

  ctx = *DAT_038036a4/*0x0380FFF4*/;

  iVar3 = ctx + DAT_038036a8;

  iVar10 = ctx + DAT_038036ac;

  sVar2 = *(short *)(ctx + DAT_038036b0);

  ctx = *(int *)(iVar3 + 0x60);

  if (iVar7 == -1) {

    return;

  }

  iVar8 = iVar7 + 0x10;

  if ((*(ushort *)(iVar7 + 0x28) & 1) == 0) {

    *(int *)(iVar10 + 0x28) = *(int *)(iVar10 + 0x28) + 1;

  }

  else {

    *(int *)(iVar10 + 0x2c) = *(int *)(iVar10 + 0x2c) + 1;

  }

  iVar4 = thunk__s32_div_f(*(ushort *)(iVar7 + 0x18) & 0xf0,0x10);

  *(int *)(iVar10 + 0x24) = *(int *)(iVar10 + 0x24) + iVar4 + -1;

  uVar5 = (uint)*(ushort *)(iVar7 + 0x24);

  uVar11 = (uVar5 << 0x1c) >> 0x1e;

  uVar9 = (uVar5 << 0x18) >> 0x1c;

  uVar5 = CAM_SearchAdd(iVar7 + 0x2e);

  *(short *)(iVar7 + 0x12) = (short)uVar5;

  if (uVar5 == 0xff) {

    *(undefined2 *)(iVar7 + 0x12) = 0;

    if ((sVar2 == 1) && (uVar11 == 0)) {

      if (uVar9 == 0) {

        RxAssReqFrame(iVar8);

      }

      else if (uVar9 == 4) {

        RxProbeReqFrame(iVar8);

      }

      else if (uVar9 == 0xb) {

        RxAuthFrame(iVar8);

      }

    }

  }

  else {

    CAM_SetRSSI(uVar5 & 0xffff,*(ushort *)(iVar7 + 0x22) & 0xff);

    if (uVar11 == 0) {

      uVar1 = *(ushort *)(iVar7 + 0x3a);

      uVar6 = CAM_GetLastSeqCtrl(uVar5);

      if (uVar1 == uVar6) {

        *(int *)(iVar10 + 0x3c) = *(int *)(iVar10 + 0x3c) + 1;

        goto switchD_03803614_caseD_0;

      }

      CAM_SetLastSeqCtrl(uVar5);

    }

    if (sVar2 == 1) {

      CAM_SetPowerMgtMode(uVar5 & 0xffff,((uint)*(ushort *)(iVar7 + 0x24) << 0x13) >> 0x1f);

      if (uVar11 == 0) {

        switch(uVar9) {

        case 0:

          RxAssReqFrame(iVar8);

          break;

        case 2:

          RxReAssReqFrame(iVar8);

          break;

        case 4:

          RxProbeReqFrame(iVar8);

          break;

        case 5:

          RxProbeResFrame(iVar8,0);

          break;

        case 8:

          RxBeaconFrame(iVar8);

          break;

        case 10:

          RxDisAssFrame(iVar8);

          break;

        case 0xb:

          RxAuthFrame(iVar8);

          break;

        case 0xc:

          RxDeAuthFrame(iVar8);

        }

      }

      else if ((uVar11 == 1) && (uVar9 == 10)) {

        RxPsPollFrame(iVar8);

      }

    }

    else if ((sVar2 == 2) || (sVar2 == 3)) {

      if (uVar11 == 0) {

        switch(uVar9) {

        case 1:

          RxAssResFrame(iVar8);

          break;

        case 3:

          RxReAssResFrame(iVar8);

          break;

        case 5:

          RxProbeResFrame(iVar8,0);

          break;

        case 8:

          RxBeaconFrame(iVar8);

          break;

        case 10:

          RxDisAssFrame(iVar8);

          break;

        case 0xb:

          RxAuthFrame(iVar8);

          break;

        case 0xc:

          RxDeAuthFrame(iVar8);

        }

      }

      else if ((uVar11 == 1) && ((uVar9 == 0xe || (uVar9 == 0xf)))) {

        RxCfEndFrame(iVar8);

      }

    }

  }

switchD_03803614_caseD_0:

  thunk_ReleaseHeapBuf(iVar3 + 0x60,iVar7);

  if (*(short *)(iVar3 + 0x68) != 0) {

    thunk_AddTask(1,7);

  }

  return;

}





/* thunk__s32_div_f @ 0x0230B8B4 */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x038036b8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038036bc/* 0x03804BA4 = _s32_div_f */)();

  return;

}





/* thunk__s32_div_f @ 0x0230B8B8 */



void thunk__s32_div_f(void)



{

                    /* WARNING: Could not recover jumptable at 0x038036b8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038036bc)();

  return;

}





/* ElementChecker @ 0x0230B8C0 */



void ElementChecker(int *param_1)



{

  ushort uVar1;

  undefined2 uVar2;

  int iVar3;

  int iVar4;

  uint uVar5;

  int iVar6;

  int iVar7;

  uint local_1c;

  

  iVar3 = *DAT_038038e8/*0x0380FFF4*/ + DAT_038038ec;

  iVar6 = *param_1;

  *(undefined2 *)((int)param_1 + 0x12) = *(undefined2 *)(iVar3 + 0x7a);

  if ((*(ushort *)(param_1 + 3) & DAT_038038f0) != 0) {

    *(ushort *)((int)param_1 + 10) = *(ushort *)((int)param_1 + 10) | 1;

  }

  for (local_1c = (uint)*(ushort *)(param_1 + 2); 0 < (int)local_1c;

      local_1c = local_1c - (uVar5 + 2)) {

    iVar4 = WL_ReadByte(iVar6);

    iVar7 = iVar6 + 2;

    uVar5 = WL_ReadByte(iVar6 + 1);

    switch(iVar4) {

    case 0:

      if (uVar5 < 0x21) {

        *(ushort *)(param_1 + 3) = *(ushort *)(param_1 + 3) | 1;

        param_1[6] = iVar6;

        if ((uVar5 == 0) && ((*(ushort *)(param_1 + 3) & DAT_038038f0) != 0)) {

          *(ushort *)((int)param_1 + 10) = *(ushort *)((int)param_1 + 10) | 1;

        }

        else {

          *(ushort *)((int)param_1 + 10) = *(ushort *)((int)param_1 + 10) & 0xfffe;

          iVar6 = WCheckSSID(uVar5 & 0xffff,iVar7);

          if (iVar6 != 0) {

            *(ushort *)((int)param_1 + 10) = *(ushort *)((int)param_1 + 10) | 1;

          }

        }

      }

      else {

        *(ushort *)(param_1 + 3) = *(ushort *)(param_1 + 3) & 0xfffe;

        param_1[6] = 0;

      }

      break;

    case 1:

      if (uVar5 != 0) {

        *(ushort *)(param_1 + 3) = *(ushort *)(param_1 + 3) | 4;

        WElement2RateSet(iVar6,param_1 + 5);

        uVar1 = *(ushort *)(iVar3 + 0x60);

        if (((*(ushort *)(param_1 + 5) & ~(uVar1 | *(ushort *)(iVar3 + 0x62))) == 0) &&

           (uVar1 == (uVar1 & (*(ushort *)(param_1 + 5) | *(ushort *)((int)param_1 + 0x16))))) {

          *(ushort *)((int)param_1 + 10) = *(ushort *)((int)param_1 + 10) | 4;

        }

        else {

          *(ushort *)((int)param_1 + 10) = *(ushort *)((int)param_1 + 10) & 0xfffb;

        }

      }

      break;

    case 2:

      break;

    case 3:

      if (uVar5 != 0) {

        *(ushort *)(param_1 + 3) = *(ushort *)(param_1 + 3) | 2;

        uVar2 = WL_ReadByte(iVar7);

        *(undefined2 *)((int)param_1 + 0x12) = uVar2;

        if (*(short *)((int)param_1 + 0x12) ==

            *(short *)(*(int *)(*DAT_038038e8 + DAT_038038f4) + 0x4a)) {

          *(ushort *)((int)param_1 + 10) = *(ushort *)((int)param_1 + 10) | 2;

        }

        else {

          *(ushort *)((int)param_1 + 10) = *(ushort *)((int)param_1 + 10) & 0xfffd;

        }

      }

      break;

    case 4:

      if (5 < uVar5) {

        *(ushort *)(param_1 + 3) = *(ushort *)(param_1 + 3) | (ushort)DAT_038038fc;

        param_1[7] = iVar6;

      }

      break;

    case 5:

      if (2 < uVar5) {

        *(ushort *)(param_1 + 3) = *(ushort *)(param_1 + 3) | (ushort)DAT_038038f8;

        param_1[8] = iVar6;

      }

      break;

    default:

      if (((((iVar4 == 0xdd) && (7 < uVar5)) && (iVar4 = WL_ReadByte(iVar7), iVar4 == 0)) &&

          ((iVar4 = WL_ReadByte(iVar6 + 3), iVar4 == 9 &&

           (iVar4 = WL_ReadByte(iVar6 + 4), iVar4 == 0xbf)))) &&

         (iVar4 = WL_ReadByte(iVar6 + 5), iVar4 == 0)) {

        *(ushort *)(param_1 + 3) = *(ushort *)(param_1 + 3) | (ushort)DAT_03803900;

        param_1[9] = iVar6;

      }

    }

    iVar6 = iVar7 + uVar5;

  }

  if (((*(ushort *)(param_1 + 3) & 8) != 0) &&

     (((*(ushort *)(iVar3 + 100) & 1) != 0 || ((*(ushort *)(param_1 + 1) & DAT_03803904) != 0)))) {

    *(ushort *)((int)param_1 + 10) = *(ushort *)((int)param_1 + 10) | 8;

  }

  if ((*(ushort *)(param_1 + 3) & 0x30) != 0) {

    if ((*(ushort *)((int)param_1 + 6) & 3) == (*(ushort *)(iVar3 + 0x7c) & 3)) {

      *(ushort *)((int)param_1 + 10) = *(ushort *)((int)param_1 + 10) | 0x10;

    }

    if ((*(ushort *)((int)param_1 + 6) & 0x10) == (*(ushort *)(iVar3 + 0x7c) & 0x10)) {

      *(ushort *)((int)param_1 + 10) = *(ushort *)((int)param_1 + 10) | 0x20;

    }

  }

  return;

}





/* RxCfEndFrame @ 0x0230BB08 */



void RxCfEndFrame(void)



{

  return;

}





/* RxPsPollFrame @ 0x0230BB0C */



void RxPsPollFrame(int param_1)



{

  undefined2 uVar1;

  int iVar2;

  int iVar3;

  

  iVar3 = *DAT_0380394c/*0x0380FFF4*/ + DAT_03803950;

  uVar1 = *(undefined2 *)(param_1 + 2);

  iVar2 = CAM_GetStaState(uVar1);

  if (iVar2 == 0x40) {

    CAM_SetAwake(uVar1);

    if (*(short *)(iVar3 + 0x2c) != 0) {

      TxqPri(1);

    }

    if (*(short *)(iVar3 + 0x20) != 0) {

      TxqPri(0);

    }

  }

  return;

}





/* RxDeAuthFrame @ 0x0230BB54 */



void RxDeAuthFrame(int param_1)



{

  undefined2 uVar1;

  short sVar2;

  uint uVar3;

  int iVar4;

  

  iVar4 = *DAT_038039cc/*0x0380FFF4*/ + DAT_038039d0;

  uVar1 = *(undefined2 *)(param_1 + 2);

  sVar2 = *(short *)(iVar4 + 0xc);

  if (sVar2 == 1) {

    uVar3 = CAM_GetStaState(uVar1);

    if (0x20 < uVar3) {

      CAM_SetStaState(uVar1,0x20);

      MLME_IssueDeAuthIndication(param_1 + 0x1e,*(undefined2 *)(param_1 + 0x2c));

      DeleteTxFrames(uVar1);

    }

  }

  else if ((((sVar2 == 2) || (sVar2 == 3)) && (0x20 < *(ushort *)(iVar4 + 8))) &&

          (iVar4 = MatchMacAdrs(param_1 + 0x1e,iVar4 + 0x82), iVar4 != 0)) {

    thunk_WSetStaState(0x20);

    WClearAids();

    MLME_IssueDeAuthIndication(param_1 + 0x1e,*(undefined2 *)(param_1 + 0x2c));

  }

  return;

}





/* RxAuthFrame @ 0x0230BBD4 */



void RxAuthFrame(int param_1)



{

  ushort uVar1;

  short sVar2;

  bool bVar3;

  undefined2 *puVar4;

  short sVar5;

  int ctx;

  uint uVar7;

  undefined4 uVar8;

  int iVar9;

  short *psVar10;

  short *psVar11;

  short *psVar12;

  undefined2 local_1c;

  

  puVar4 = DAT_03803d0c/*HW_0x04808032*/;

  ctx = *DAT_03803cf0/*0x0380FFF4*/;

  iVar9 = ctx + DAT_03803cf4;

  psVar12 = (short *)(iVar6 + DAT_03803cf8);

  psVar11 = (short *)(param_1 + 0x2c);

  if ((*(ushort *)(iVar6 + DAT_03803cfc) & 8) != 0) {

    psVar10 = (short *)(iVar6 + DAT_03803d00);

    uVar1 = *DAT_03803d04/*HW_0x048080B0*/;

    if (((((uVar1 & 1) == 0) || (*psVar10 == 0)) && (((uVar1 & 4) == 0 || (psVar10[10] == 0)))) &&

       ((((uVar1 & 8) == 0 || (psVar10[0x14] == 0)) && ((*DAT_03803d08/*HW_0x0480819C*/ & 1) == 0)))) {

      *DAT_03803d0c = 0;

      *puVar4 = (short)DAT_03803d10;

      *(undefined2 *)(*DAT_03803cf0 + DAT_03803d14) = 0;

    }

  }

  bVar3 = false;

  sVar5 = *(short *)(param_1 + 0x2e) + 1;

  sVar2 = *(short *)(param_1 + 2);

  if (sVar2 == 0) {

    local_1c = 0x13;

    bVar3 = true;

  }

  else {

    if (*(short *)(iVar9 + 0xc) == 1) {

      uVar7 = CAM_GetStaState(sVar2);

      if (0x20 < uVar7) {

        CAM_SetStaState(sVar2,0x20);

        MLME_IssueDeAuthIndication(param_1 + 0x1e,1);

      }

      if (((*(ushort *)(param_1 + 8) & DAT_03803d00) != 0) &&

         (iVar6 = CAM_GetAuthSeed(sVar2), iVar6 != 0)) {

        bVar3 = true;

        *psVar11 = 1;

        local_1c = 0xf;

        sVar5 = 4;

        CAM_SetAuthSeed(sVar2,0);

        goto LAB_03803d30;

      }

    }

    if (*psVar11 == 0) {

      sVar2 = *(short *)(iVar9 + 0xc);

      if ((sVar2 == 1) && (*(short *)(*DAT_03803cf0 + DAT_03803d18) == 1)) {

        local_1c = 0xd;

        bVar3 = true;

      }

      else if (sVar2 == 1) {

        if (*(short *)(param_1 + 0x2e) == 1) {

          local_1c = 0;

          bVar3 = true;

        }

        else {

          local_1c = 0xe;

          sVar5 = 2;

          bVar3 = true;

        }

      }

      else if ((((sVar2 != 1) && (*(short *)(param_1 + 0x2e) == 2)) &&

               (*(short *)(*(int *)(psVar12 + 0xc) + 0x16) == 0)) &&

              ((iVar6 = MatchMacAdrs(*(int *)(psVar12 + 0xc) + 0x10,param_1 + 0x1e), iVar6 != 0 &&

               (*psVar12 == 0x31)))) {

        ClearTimeOut();

        if (*(short *)(param_1 + 0x30) == 0) {

          thunk_WSetStaState(0x30);

          *(undefined2 *)(*(int *)(psVar12 + 0xe) + 4) = 0;

          *(undefined2 *)(*(int *)(psVar12 + 0xe) + 6) = 0;

        }

        else {

          *(undefined2 *)(*(int *)(psVar12 + 0xe) + 4) = 0xc;

          *(undefined2 *)(*(int *)(psVar12 + 0xe) + 6) = *(undefined2 *)(param_1 + 0x30);

        }

        *psVar12 = 0x35;

        thunk_AddTask(2,2);

      }

    }

    else if (*psVar11 == 1) {

      if (*(short *)(iVar9 + 0xc) == 1) {

        CAM_SetStaState(sVar2,0x20);

        if (*(short *)(param_1 + 0x2e) == 1) {

          iVar6 = MakeAuthFrame(param_1 + 0x1e,0x80);

          if (iVar6 != 0) {

            *(short *)(iVar6 + 0x2c) = *psVar11;

            *(short *)(iVar6 + 0x2e) = sVar5;

            *(undefined2 *)(iVar6 + 0x30) = 0;

            SetChallengeText(sVar2,iVar6);

            SetManCtrlFrame(iVar6);

          }

        }

        else if (*(short *)(param_1 + 0x2e) == 3) {

          iVar6 = CAM_GetStaState(sVar2);

          if ((iVar6 == 0x20) && (iVar6 = CAM_GetAuthSeed(sVar2), iVar6 != 0)) {

            iVar6 = CheckChallengeText(param_1);

            if (iVar6 == 0) {

              local_1c = 0xf;

              bVar3 = true;

              CAM_SetAuthSeed(sVar2,0);

            }

            else {

              CAM_SetAuthSeed(sVar2,0);

              local_1c = 0;

              bVar3 = true;

            }

          }

          else {

            local_1c = 1;

            bVar3 = true;

          }

        }

        else {

          CAM_SetAuthSeed(sVar2,0);

          local_1c = 0xe;

          sVar5 = 2;

          bVar3 = true;

        }

      }

      else if ((*(short *)(*(int *)(psVar12 + 0xc) + 0x16) == 1) &&

              (iVar6 = MatchMacAdrs(*(int *)(psVar12 + 0xc) + 0x10,param_1 + 0x1e), iVar6 != 0)) {

        if (*(short *)(param_1 + 0x2e) == 2) {

          if (*psVar12 == 0x31) {

            if (*(short *)(param_1 + 0x30) == 0) {

              *psVar12 = 0x33;

              uVar8 = WL_ReadByte(param_1 + 0x33);

              iVar6 = MakeAuthFrame(param_1 + 0x1e,uVar8);

              if (iVar6 != 0) {

                *(ushort *)(iVar6 + 0x14) = *(ushort *)(iVar6 + 0x14) | (ushort)DAT_03803d1c;

                thunk_MIi_CpuCopy16(param_1 + 0x2c,iVar6 + 0x2c,*(ushort *)(param_1 + 6) + 1);

                *(short *)(iVar6 + 0x2c) = *psVar11;

                *(undefined2 *)(iVar6 + 0x2e) = 3;

                *(undefined2 *)(iVar6 + 0x30) = 0;

                SetManCtrlFrame(iVar6);

              }

            }

            else {

              ClearTimeOut();

              *psVar12 = 0x35;

              *(undefined2 *)(*(int *)(psVar12 + 0xe) + 4) = 0xc;

              *(undefined2 *)(*(int *)(psVar12 + 0xe) + 6) = *(undefined2 *)(param_1 + 0x30);

              thunk_AddTask(2,2);

              thunk_WSetStaState(0x20);

            }

          }

        }

        else if ((*(short *)(param_1 + 0x2e) == 4) && (*psVar12 == 0x33)) {

          ClearTimeOut();

          if (*(short *)(param_1 + 0x30) == 0) {

            thunk_WSetStaState(0x30);

            *(undefined2 *)(*(int *)(psVar12 + 0xe) + 4) = 0;

            *(undefined2 *)(*(int *)(psVar12 + 0xe) + 6) = 0;

          }

          else {

            *(undefined2 *)(*(int *)(psVar12 + 0xe) + 4) = 0xc;

            *(undefined2 *)(*(int *)(psVar12 + 0xe) + 6) = *(undefined2 *)(param_1 + 0x30);

          }

          *psVar12 = 0x35;

          thunk_AddTask(2,2);

        }

      }

    }

    else if (*(short *)(iVar9 + 0xc) == 1) {

      local_1c = 0xd;

      bVar3 = true;

    }

  }

LAB_03803d30:

  if ((bVar3) && (iVar6 = MakeAuthFrame(param_1 + 0x1e,0), iVar6 != 0)) {

    *(short *)(iVar6 + 0x2c) = *psVar11;

    *(short *)(iVar6 + 0x2e) = sVar5;

    *(undefined2 *)(iVar6 + 0x30) = local_1c;

    SetManCtrlFrame();

  }

  return;

}





/* RxAuthFrame_part_268 @ 0x0230BE3C */



void RxAuthFrame_part_268(void)



{

  undefined4 uVar1;

  int iVar2;

  undefined2 *unaff_r4;

  undefined2 *unaff_r5;

  int unaff_r6;

  int in_stack_00000004;

  undefined2 in_stack_00000008;

  undefined2 in_stack_0000000c;

  

  if (unaff_r4[2] == 0) {

    *unaff_r5 = 0x33;

    uVar1 = WL_ReadByte(unaff_r6 + 0x33);

    iVar2 = MakeAuthFrame(unaff_r6 + 0x1e,uVar1);

    if (iVar2 != 0) {

      *(ushort *)(iVar2 + 0x14) = *(ushort *)(iVar2 + 0x14) | (ushort)DAT_03803d1c;

      thunk_MIi_CpuCopy16(unaff_r6 + 0x2c,iVar2 + 0x2c,*(ushort *)(unaff_r6 + 6) + 1);

      *(undefined2 *)(iVar2 + 0x2c) = *unaff_r4;

      *(undefined2 *)(iVar2 + 0x2e) = 3;

      *(undefined2 *)(iVar2 + 0x30) = 0;

      SetManCtrlFrame(iVar2);

    }

  }

  else {

    ClearTimeOut();

    *unaff_r5 = 0x35;

    *(undefined2 *)(*(int *)(unaff_r5 + 0xe) + 4) = 0xc;

    *(undefined2 *)(*(int *)(unaff_r5 + 0xe) + 6) = unaff_r4[2];

    thunk_AddTask(2,2);

    thunk_WSetStaState(0x20);

  }

  if ((in_stack_00000004 != 0) && (iVar2 = MakeAuthFrame(unaff_r6 + 0x1e,0), iVar2 != 0)) {

    *(undefined2 *)(iVar2 + 0x2c) = *unaff_r4;

    *(undefined2 *)(iVar2 + 0x2e) = in_stack_00000008;

    *(undefined2 *)(iVar2 + 0x30) = in_stack_0000000c;

    SetManCtrlFrame();

  }

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x0230BF5C */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x03803d60. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03803d64/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x0230BF60 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x03803d60. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03803d64)();

  return;

}





/* RxProbeResFrame @ 0x0230BF68 */



void RxProbeResFrame(int param_1,int *param_2)



{

  short sVar1;

  ushort uVar2;

  int iVar3;

  undefined4 uVar4;

  uint uVar5;

  ushort *puVar6;

  int iVar7;

  short *psVar8;

  uint local_5c;

  int local_58;

  uint local_54;

  uint local_50;

  uint local_4c;

  int local_3c;

  undefined2 local_38;

  undefined2 local_36;

  short local_34;

  undefined2 local_32;

  undefined2 local_30;

  

  psVar8 = (short *)(*DAT_03803f9c/*0x0380FFF4*/ + DAT_03803fa0);

  if (*psVar8 == 0x13) {

    iVar7 = *(int *)(psVar8 + 0xe);

    local_58 = *(int *)(psVar8 + 0xc) + 0x4e;

    for (i = 0; i < *(ushort *)(*(int *)(psVar8 + 0xc) + 0x4c); i = i + 1) {

      iVar3 = MatchMacAdrs(local_58,param_1 + 0x24);

      if (iVar3 != 0) {

        *(ushort *)(iVar7 + 6) = *(ushort *)(iVar7 + 6) | (ushort)(1 << (i & 0xff));

        return;

      }

      local_58 = local_58 + 6;

    }

    puVar6 = (ushort *)(iVar7 + 10);

    for (local_54 = 0; local_54 < *(ushort *)(iVar7 + 8); local_54 = local_54 + 1) {

      iVar3 = MatchMacAdrs(param_1 + 0x24,puVar6 + 2);

      if (iVar3 != 0) {

        return;

      }

      puVar6 = puVar6 + *puVar6;

    }

    thunk_MIi_CpuClear16(0,puVar6,0x44);

    uVar2 = *(ushort *)(param_1 + 6);

    if (0xc < uVar2) {

      if (param_2 == (int *)0x0) {

        thunk_MIi_CpuClear32(0,&local_3c,0x28);

        local_3c = param_1 + 0x38;

        local_34 = uVar2 - 0xc;

        local_32 = 3;

        local_30 = 0x38;

        local_38 = *(undefined2 *)(param_1 + 8);

        local_36 = *(undefined2 *)(param_1 + 0x36);

        ElementChecker(&local_3c);

        param_2 = &local_3c;

      }

      if (param_2[9] != 0) {

        sVar1 = WL_ReadByte(param_2[9] + 1);

        puVar6[0x1e] = sVar1 - 8;

      }

      if (((*(ushort *)((int)param_2 + 10) & 1) == 1) &&

         (puVar6[0x1e] + 0x41 >> 1 <= (uint)*(ushort *)(*DAT_03803f9c + DAT_03803fa4))) {

        puVar6[0x16] = *(ushort *)(param_1 + 0x36);

        WSetMacAdrs1(puVar6 + 2,param_1 + 0x24);

        puVar6[0x19] = *(ushort *)(param_1 + 0x34);

        puVar6[1] = *(ushort *)(param_1 + 0x12) & 0xff;

        if (param_2[9] != 0) {

          for (local_5c = 0; local_5c < puVar6[0x1e]; local_5c = local_5c + 1) {

            uVar4 = WL_ReadByte(param_2[9] + 10 + local_5c);

            WL_WriteByte((int)puVar6 + local_5c + 0x40,uVar4);

          }

        }

        if (param_2[6] == 0) {

          local_50 = 0;

          puVar6[5] = 0;

          do {

            WL_WriteByte((int)puVar6 + local_50 + 0xc,0);

            local_50 = local_50 + 1;

          } while (local_50 < 0x20);

        }

        else {

          uVar2 = WL_ReadByte(param_2[6] + 1);

          puVar6[5] = uVar2;

          for (local_4c = 0; local_4c < puVar6[5]; local_4c = local_4c + 1) {

            uVar4 = WL_ReadByte(param_2[6] + 2 + local_4c);

            WL_WriteByte((int)puVar6 + local_4c + 0xc,uVar4);

          }

        }

        puVar6[0x17] = *(ushort *)(param_2 + 5);

        puVar6[0x18] = *(ushort *)((int)param_2 + 0x16);

        puVar6[0x1b] = *(ushort *)((int)param_2 + 0x12);

        if (param_2[7] != 0) {

          uVar2 = WL_ReadByte(param_2[7] + 3);

          puVar6[0x1c] = uVar2;

        }

        if (param_2[8] != 0) {

          uVar2 = WL_ReadByte(param_2[8] + 3);

          puVar6[0x1a] = uVar2;

        }

        *puVar6 = (ushort)(puVar6[0x1e] + 0x41 >> 1);

        *(ushort *)(iVar7 + 2) = *(short *)(iVar7 + 2) + *puVar6;

        *(short *)(iVar7 + 8) = *(short *)(iVar7 + 8) + 1;

        psVar8[2] = psVar8[2] - *puVar6;

        if ((ushort)psVar8[2] < 0x20) {

          ClearTimeOut();

          *psVar8 = 0x15;

          thunk_AddTask(2,0);

        }

      }

      else {

        WSetMacAdrs1(puVar6 + 2,DAT_03803fa8);

      }

    }

  }

  return;

}





/* RxProbeResFrame_part_1EC @ 0x0230C154 */



void RxProbeResFrame_part_1EC(void)



{

  short *unaff_r4;

  int unaff_r6;

  undefined2 *unaff_r7;

  

  *unaff_r4 = (short)((ushort)unaff_r4[0x1e] + 0x41 >> 1);

  *(short *)(unaff_r6 + 2) = *(short *)(unaff_r6 + 2) + *unaff_r4;

  *(short *)(unaff_r6 + 8) = *(short *)(unaff_r6 + 8) + 1;

  unaff_r7[2] = unaff_r7[2] - *unaff_r4;

  if ((ushort)unaff_r7[2] < 0x20) {

    ClearTimeOut();

    *unaff_r7 = 0x15;

    thunk_AddTask(2,0);

  }

  return;

}





/* thunk_MIi_CpuClear16 @ 0x0230C1AC */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x03803fb0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03803fb4/* 0x037FF31C = MIi_CpuClear16 */)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x0230C1B0 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x03803fb0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03803fb4)();

  return;

}





/* thunk_MIi_CpuClear32 @ 0x0230C1B8 */



void thunk_MIi_CpuClear32(void)



{

                    /* WARNING: Could not recover jumptable at 0x03803fbc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03803fc0/* 0x037FF350 = MIi_CpuClear32 */)();

  return;

}





/* thunk_MIi_CpuClear32 @ 0x0230C1BC */



void thunk_MIi_CpuClear32(void)



{

                    /* WARNING: Could not recover jumptable at 0x03803fbc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03803fc0)();

  return;

}





/* RxProbeReqFrame @ 0x0230C1C4 */



void RxProbeReqFrame(int param_1)



{

  int iVar1;

  int local_34 [2];

  undefined2 local_2c;

  ushort local_2a;

  undefined2 local_28;

  

  if (((*(ushort *)(param_1 + 0x24) & 1) != 0) || ((*(ushort *)(param_1 + 8) & DAT_03804038) != 0))

  {

    thunk_MIi_CpuClear32(0,local_34,0x28);

    local_34[0] = param_1 + 0x2c;

    local_2c = *(undefined2 *)(param_1 + 6);

    if (-1 < (int)((uint)*(ushort *)(*DAT_0380403c/*0x0380FFF4*/ + DAT_03804040) << 0x1e)) {

      local_28 = (undefined2)DAT_03804044;

    }

    ElementChecker(local_34);

    if (((local_2a & 1) == 1) && (iVar1 = MakeProbeResFrame(param_1 + 0x1e), iVar1 != 0)) {

      SetManCtrlFrame();

    }

  }

  return;

}





/* thunk_MIi_CpuClear32 @ 0x0230C248 */



/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */



void thunk_MIi_CpuClear32(void)



{

                    /* WARNING: Could not recover jumptable at 0x0380404c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*_sound_proc_7)();

  return;

}





/* thunk_MIi_CpuClear32 @ 0x0230C24C */



/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */



void thunk_MIi_CpuClear32(void)



{

                    /* WARNING: Could not recover jumptable at 0x0380404c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*_sound_proc_7)();

  return;

}





/* thunk_MIi_CpuClear32_part_4 @ 0x0230C250 */



void thunk_MIi_CpuClear32_part_4(int param_1)



{

  undefined2 uVar1;

  int iVar2;

  short *psVar3;

  int iVar4;

  

  iVar4 = *DAT_03804118/* 0x0380FFF4 = ? */ + DAT_0380411c;

  psVar3 = (short *)(*DAT_03804118 + DAT_03804120);

  if ((((*(short *)(iVar4 + 0xc) == 2) || (*(short *)(iVar4 + 0xc) == 3)) && (*psVar3 == 0x61)) &&

     (iVar2 = MatchMacAdrs(*(int *)(psVar3 + 0xc) + 0x10,param_1 + 0x1e), iVar2 != 0)) {

    ClearTimeOut();

    if (*(short *)(param_1 + 0x2e) == 0) {

      WSetAids(*(ushort *)(param_1 + 0x30) & DAT_03804124);

      MakePsPollFrame(*(undefined2 *)(iVar4 + 0x6a));

      WSetMacAdrs1(iVar4 + 0x82,param_1 + 0x1e);

      uVar1 = CAM_Search(param_1 + 0x1e);

      *(undefined2 *)(iVar4 + 0x88) = uVar1;

      CAM_SetStaState(*(undefined2 *)(iVar4 + 0x88),0x40);

      thunk_WSetStaState(0x40);

    }

    if (*(short *)(param_1 + 0x2e) == 0) {

      *(undefined2 *)(*(int *)(psVar3 + 0xe) + 4) = 0;

      *(undefined2 *)(*(int *)(psVar3 + 0xe) + 6) = 0;

      thunk_WSetStaState(0x40);

    }

    else {

      *(undefined2 *)(*(int *)(psVar3 + 0xe) + 4) = 0xc;

      *(undefined2 *)(*(int *)(psVar3 + 0xe) + 6) = *(undefined2 *)(param_1 + 0x2e);

    }

    *(undefined2 *)(*(int *)(psVar3 + 0xe) + 8) = *(undefined2 *)(iVar4 + 0x6a);

    *psVar3 = 99;

    thunk_AddTask(2,4);

  }

                    /* WARNING: Could not recover jumptable at 0x03804116. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*(code *)&LAB_03b54054)();

  return;

}





/* RxReAssResFrame @ 0x0230C254 */



void RxReAssResFrame(int param_1)



{

  undefined2 uVar1;

  int iVar2;

  short *psVar3;

  int iVar4;

  code *UNRECOVERED_JUMPTABLE;

  

  iVar4 = *DAT_03804118 + DAT_0380411c;

  psVar3 = (short *)(*DAT_03804118 + DAT_03804120);

  if ((((*(short *)(iVar4 + 0xc) == 2) || (*(short *)(iVar4 + 0xc) == 3)) && (*psVar3 == 0x61)) &&

     (iVar2 = MatchMacAdrs(*(int *)(psVar3 + 0xc) + 0x10,param_1 + 0x1e), iVar2 != 0)) {

    ClearTimeOut();

    if (*(short *)(param_1 + 0x2e) == 0) {

      WSetAids(*(ushort *)(param_1 + 0x30) & DAT_03804124);

      MakePsPollFrame(*(undefined2 *)(iVar4 + 0x6a));

      WSetMacAdrs1(iVar4 + 0x82,param_1 + 0x1e);

      uVar1 = CAM_Search(param_1 + 0x1e);

      *(undefined2 *)(iVar4 + 0x88) = uVar1;

      CAM_SetStaState(*(undefined2 *)(iVar4 + 0x88),0x40);

      thunk_WSetStaState(0x40);

    }

    if (*(short *)(param_1 + 0x2e) == 0) {

      *(undefined2 *)(*(int *)(psVar3 + 0xe) + 4) = 0;

      *(undefined2 *)(*(int *)(psVar3 + 0xe) + 6) = 0;

      thunk_WSetStaState(0x40);

    }

    else {

      *(undefined2 *)(*(int *)(psVar3 + 0xe) + 4) = 0xc;

      *(undefined2 *)(*(int *)(psVar3 + 0xe) + 6) = *(undefined2 *)(param_1 + 0x2e);

    }

    *(undefined2 *)(*(int *)(psVar3 + 0xe) + 8) = *(undefined2 *)(iVar4 + 0x6a);

    *psVar3 = 99;

    thunk_AddTask(2,4);

  }

                    /* WARNING: Could not recover jumptable at 0x03804116. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* RxReAssReqFrame @ 0x0230C328 */



void RxReAssReqFrame(int param_1)



{

  ushort uVar1;

  undefined2 uVar2;

  short sVar3;

  uint uVar4;

  int iVar5;

  undefined4 uVar6;

  int ctx;

  int local_40 [2];

  short local_38;

  ushort local_36;

  undefined2 local_34;

  undefined2 local_2a;

  undefined4 local_28;

  

  ctx = *DAT_03804214/*0x0380FFF4*/;

  uVar1 = *(ushort *)(param_1 + 6);

  if ((10 < uVar1) && (*(short *)(iVar7 + DAT_03804218) == 1)) {

    uVar2 = *(undefined2 *)(param_1 + 2);

    uVar4 = CAM_GetStaState();

    if (uVar4 < 0x30) {

      iVar7 = MakeDeAuthFrame(param_1 + 0x1e,6);

      if (iVar7 != 0) {

        SetManCtrlFrame();

      }

    }

    else {

      iVar5 = CAM_GetStaState(uVar2);

      if (iVar5 == 0x40) {

        CAM_SetStaState(uVar2,0x30);

        MLME_IssueDisAssIndication(param_1 + 0x1e,1);

      }

      thunk_MIi_CpuClear32(0,local_40,0x28);

      local_40[0] = param_1 + 0x36;

      local_38 = uVar1 - 10;

      local_34 = (undefined2)DAT_0380421c;

      ElementChecker(local_40);

      uVar4 = (uint)*(ushort *)(param_1 + 0x2c);

      if ((((uVar4 & DAT_03804220) == 0) &&

          ((sVar3 = *(short *)(iVar7 + DAT_03804224), sVar3 != 0 || (-1 < (int)(uVar4 << 0x1b)))))

         && ((sVar3 == 0 || ((int)((uint)*(ushort *)(param_1 + 0x2c) << 0x1b) < 0)))) {

        CAM_SetCapaInfo(uVar2);

        uVar6 = 1;

        if ((local_36 & 1) != 0) {

          if ((local_36 & 4) == 0) {

            uVar6 = 0x12;

          }

          else {

            CAM_SetSupRate(uVar2,local_2a);

            uVar6 = 0;

          }

        }

      }

      else {

        uVar6 = 10;

      }

      iVar7 = MakeReAssResFrame(uVar2,uVar6,local_28);

      if (iVar7 != 0) {

        SetManCtrlFrame();

      }

    }

  }

  return;

}





/* thunk_MIi_CpuClear32 @ 0x0230C428 */



void thunk_MIi_CpuClear32(void)



{

                    /* WARNING: Could not recover jumptable at 0x0380422c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03804230/* 0x037FF350 = MIi_CpuClear32 */)();

  return;

}





/* thunk_MIi_CpuClear32 @ 0x0230C42C */



void thunk_MIi_CpuClear32(void)



{

                    /* WARNING: Could not recover jumptable at 0x0380422c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03804230)();

  return;

}





/* RxAssResFrame @ 0x0230C434 */



void RxAssResFrame(int param_1)



{

  undefined2 uVar1;

  int iVar2;

  short *psVar3;

  int iVar4;

  

  iVar4 = *DAT_038042f4/*0x0380FFF4*/ + DAT_038042f8;

  psVar3 = (short *)(*DAT_038042f4 + DAT_038042fc);

  if ((((*(short *)(iVar4 + 0xc) == 2) || (*(short *)(iVar4 + 0xc) == 3)) && (*psVar3 == 0x51)) &&

     (iVar2 = MatchMacAdrs(*(int *)(psVar3 + 0xc) + 0x10,param_1 + 0x1e), iVar2 != 0)) {

    ClearTimeOut();

    if (*(short *)(param_1 + 0x2e) == 0) {

      WSetAids(*(ushort *)(param_1 + 0x30) & DAT_03804300);

      MakePsPollFrame(*(undefined2 *)(iVar4 + 0x6a));

      WSetMacAdrs1(iVar4 + 0x82,param_1 + 0x1e);

      uVar1 = CAM_Search(param_1 + 0x1e);

      *(undefined2 *)(iVar4 + 0x88) = uVar1;

      CAM_SetStaState(*(undefined2 *)(iVar4 + 0x88),0x40);

    }

    if (*(short *)(param_1 + 0x2e) == 0) {

      *(undefined2 *)(*(int *)(psVar3 + 0xe) + 4) = 0;

      *(undefined2 *)(*(int *)(psVar3 + 0xe) + 6) = 0;

      thunk_WSetStaState(0x40);

    }

    else {

      *(undefined2 *)(*(int *)(psVar3 + 0xe) + 4) = 0xc;

      *(undefined2 *)(*(int *)(psVar3 + 0xe) + 6) = *(undefined2 *)(param_1 + 0x2e);

    }

    *(undefined2 *)(*(int *)(psVar3 + 0xe) + 8) = *(undefined2 *)(iVar4 + 0x6a);

    *psVar3 = 0x53;

    thunk_AddTask(2,3);

  }

  return;

}





/* RxAssReqFrame @ 0x0230C504 */



void RxAssReqFrame(int param_1)



{

  ushort uVar1;

  short sVar2;

  short sVar3;

  uint uVar4;

  int iVar5;

  undefined4 uVar6;

  ushort *puVar7;

  int iVar8;

  int local_40 [2];

  short local_38;

  ushort local_36;

  undefined2 local_2a;

  undefined4 local_28;

  

  iVar8 = *DAT_03804410/*0x0380FFF4*/ + DAT_03804414;

  uVar1 = *(ushort *)(param_1 + 6);

  puVar7 = (ushort *)(param_1 + 0x2c);

  if ((4 < uVar1) && (*(short *)(*DAT_03804410 + DAT_03804418) == 1)) {

    sVar2 = *(short *)(param_1 + 2);

    if ((sVar2 == 0) || (uVar4 = CAM_GetStaState(sVar2), uVar4 < 0x30)) {

      iVar8 = MakeDeAuthFrame(param_1 + 0x1e,6);

      if (iVar8 != 0) {

        SetManCtrlFrame();

      }

    }

    else {

      iVar5 = CAM_GetStaState(sVar2);

      if (iVar5 == 0x40) {

        CAM_SetStaState(sVar2,0x30);

        MLME_IssueDisAssIndication(param_1 + 0x1e,1);

      }

      thunk_MIi_CpuClear32(0,local_40,0x28);

      local_40[0] = param_1 + 0x30;

      local_38 = uVar1 - 4;

      ElementChecker(local_40);

      uVar1 = *puVar7;

      if ((((((uVar1 & DAT_0380441c) == 0) && ((uVar1 & 1) != 0)) &&

           ((sVar3 = *(short *)(iVar8 + 0x18), sVar3 != 0 || (-1 < (int)((uint)uVar1 << 0x1b))))) &&

          ((sVar3 == 0 || ((int)((uint)*puVar7 << 0x1b) < 0)))) &&

         ((-1 < (int)((uint)*(ushort *)(iVar8 + 0x1e) << 0x1d) || ((int)((uint)*puVar7 << 0x1a) < 0)

          ))) {

        CAM_SetCapaInfo(sVar2);

        uVar6 = 1;

        if ((local_36 & 1) != 0) {

          if ((local_36 & 4) == 0) {

            uVar6 = 0x12;

          }

          else {

            CAM_SetSupRate(sVar2,local_2a);

            uVar6 = 0;

          }

        }

      }

      else {

        uVar6 = 10;

      }

      iVar8 = MakeAssResFrame(sVar2,uVar6,local_28);

      if (iVar8 != 0) {

        SetManCtrlFrame();

      }

    }

  }

  return;

}





/* thunk_MIi_CpuClear32 @ 0x0230C620 */



void thunk_MIi_CpuClear32(void)



{

                    /* WARNING: Could not recover jumptable at 0x03804424. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03804428/* 0x037FF350 = MIi_CpuClear32 */)();

  return;

}





/* thunk_MIi_CpuClear32 @ 0x0230C624 */



void thunk_MIi_CpuClear32(void)



{

                    /* WARNING: Could not recover jumptable at 0x03804424. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03804428)();

  return;

}





/* RxDisAssFrame @ 0x0230C62C */



void RxDisAssFrame(int param_1)



{

  undefined2 uVar1;

  short sVar2;

  int iVar3;

  

  iVar3 = *DAT_038044c8/*0x0380FFF4*/ + DAT_038044cc;

  uVar1 = *(undefined2 *)(param_1 + 2);

  sVar2 = *(short *)(iVar3 + 0xc);

  if (sVar2 == 1) {

    iVar3 = CAM_GetStaState(uVar1);

    if (iVar3 == 0x40) {

      CAM_SetStaState(uVar1,0x30);

      MLME_IssueDisAssIndication(param_1 + 0x1e,*(undefined2 *)(param_1 + 0x2c));

      DeleteTxFrames(uVar1);

    }

    else {

      if (iVar3 == 0x30) {

        iVar3 = MakeDisAssFrame(param_1 + 0x1e,7);

      }

      else {

        iVar3 = MakeDeAuthFrame(param_1 + 0x1e,7);

      }

      if (iVar3 != 0) {

        SetManCtrlFrame();

      }

    }

  }

  else if ((((sVar2 == 2) || (sVar2 == 3)) && (*(short *)(iVar3 + 8) == 0x40)) &&

          (iVar3 = MatchMacAdrs(param_1 + 0x1e,iVar3 + 0x82), iVar3 != 0)) {

    thunk_WSetStaState(0x30);

    WClearAids();

    MLME_IssueDisAssIndication(param_1 + 0x1e,*(undefined2 *)(param_1 + 0x2c));

  }

  return;

}





/* RxBeaconFrame @ 0x0230C6D0 */



void RxBeaconFrame(int param_1)



{

  ushort uVar1;

  ushort uVar2;

  short sVar3;

  short sVar4;

  undefined2 uVar5;

  int iVar6;

  uint uVar7;

  uint uVar8;

  int iVar9;

  int iVar10;

  short *psVar11;

  int iVar12;

  code *UNRECOVERED_JUMPTABLE;

  longlong lVar13;

  undefined8 uVar14;

  undefined2 uStack_56;

  undefined2 local_54;

  undefined2 uStack_52;

  undefined4 uStack_50;

  uint uStack_4c;

  undefined4 uStack_48;

  uint uStack_44;

  int local_3c;

  undefined2 local_38;

  undefined2 local_36;

  short local_34;

  ushort local_32;

  ushort local_30;

  undefined2 local_2a;

  undefined2 local_26;

  int iStack_24;

  int local_20;

  int local_1c;

  uint local_18;

  

  ctx = *DAT_0380483c/*0x0380FFF4*/;

  iVar12 = ctx + DAT_03804840;

  psVar11 = (short *)(ctx + DAT_03804844);

  iVar9 = ctx + DAT_03804848;

  iVar10 = ctx + DAT_0380484c;

  *(int *)(ctx + DAT_03804850) = *(int *)(ctx + DAT_03804850) + 1;

  uVar7 = CAM_SearchAdd(param_1 + 0x1e);

  *(short *)(param_1 + 2) = (short)uVar7;

  if (uVar7 == 0xff) goto LAB_038049cc;

  CAM_SetRSSI(uVar7 & 0xffff,*(undefined2 *)(param_1 + 0x12));

  uVar1 = *(ushort *)(param_1 + 6);

  if (uVar1 < 0xd) goto LAB_038049cc;

  thunk_MIi_CpuClear32(0,&local_3c,0x28);

  local_3c = param_1 + 0x38;

  local_34 = uVar1 - 0xc;

  local_32 = 2;

  if (*(short *)(iVar12 + 0x1e) == 0) {

    local_32 = 3;

  }

  local_30 = 0x38;

  local_38 = *(undefined2 *)(param_1 + 8);

  local_36 = *(undefined2 *)(param_1 + 0x36);

  ElementChecker(&local_3c);

  if ((local_20 != 0) && ((*(ushort *)(param_1 + 0x16) & DAT_03804854) != 0)) {

    sVar3 = WL_ReadByte(local_20 + 6);

    sVar4 = WL_ReadByte(local_20 + 7);

    *DAT_03804858/*HW_0x0480810C*/ = sVar3 + sVar4 * 0x100;

  }

  if ((*psVar11 == 0x13) && (*(short *)(*(int *)(psVar11 + 0xc) + 0x38) == 1)) {

    if ((local_32 & 9) == 9) {

      RxProbeResFrame(param_1,&local_3c);

    }

  }

  else if (((local_32 & 8) != 0) &&

          (((local_30 & 1) == 0 || (((local_30 & 1) != 0 && ((local_32 & 1) != 0)))))) {

    if (*psVar11 == 0x21) {

      ClearTimeOut();

      if ((local_32 & 0x30) == 0x30) {

        if ((local_32 & 4) == 0) {

          psVar11[2] = 0xc;

          psVar11[3] = 0x12;

        }

        else if (DAT_0380485c < *(ushort *)(param_1 + 0x34)) {

          psVar11[2] = 0xc;

          psVar11[3] = 1;

        }

        else {

          psVar11[2] = 0;

          if (((local_30 & 2) != 0) && ((local_32 & 2) == 0)) {

            WSetChannel(local_2a);

          }

          CAM_SetSupRate(uVar7,local_26);

          uVar8 = local_18;

          if (*(short *)(iVar12 + 0xc) == 2) {

            if (local_18 == 0) {

              WSetActiveZoneTime(DAT_03804864,1);

              *DAT_03804860/*0x0380FFF0*/ = 0;

            }

            else {

              sVar3 = WL_ReadByte(local_18 + 6);

              sVar4 = WL_ReadByte(uVar8 + 7);

              WSetActiveZoneTime(sVar3 + sVar4 * 0x100,1);

              sVar3 = WL_ReadByte(local_18 + 8);

              sVar4 = WL_ReadByte(local_18 + 9);

              *DAT_03804860 = sVar3 + sVar4 * 0x100;

            }

          }

          WL_ReadByte(local_1c + 3);

          WSetDTIMPeriod();

          uVar5 = WL_ReadByte(local_1c + 2);

          *(undefined2 *)(iVar12 + 0x76) = uVar5;

          WSetBeaconPeriod(*(undefined2 *)(param_1 + 0x34));

          *(undefined2 *)(iVar12 + 0x12) = 1;

          *(undefined2 *)(iVar12 + 0x1a) = 1;

          if (*(short *)(iVar12 + 0xc) == 2) {

            *DAT_03804868/*HW_0x04808048*/ = 3;

          }

          *DAT_0380486c/*HW_0x04808038*/ = *DAT_0380486c | 1;

        }

      }

      else {

        psVar11[2] = 0xc;

        psVar11[3] = 10;

      }

      WSetMacAdrs1(*(int *)(psVar11 + 0xe) + 8,param_1 + 0x1e);

      *psVar11 = 0x25;

      thunk_AddTask(2,1);

    }

    uVar8 = local_18;

    if (*(short *)(iVar12 + 0xc) == 2) {

      if (local_18 != 0) {

        sVar3 = WL_ReadByte(local_18 + 6);

        sVar4 = WL_ReadByte(uVar8 + 7);

        WSetActiveZoneTime(sVar3 + sVar4 * 0x100,0);

        sVar3 = WL_ReadByte(local_18 + 8);

        sVar4 = WL_ReadByte(local_18 + 9);

        *DAT_03804860 = sVar3 + sVar4 * 0x100;

        sVar3 = WL_ReadByte(local_18 + 1);

        *(short *)(iVar12 + 0xa0) = sVar3 + -8;

        uVar8 = (uint)*(ushort *)(iVar12 + 0xa0);

        if (uVar8 != 0) {

          if ((local_18 & 1) == 0) {

            thunk_MIi_CpuCopy16(local_18 + 10,*(undefined4 *)(iVar12 + 0x9c),uVar8 + 1);

            *(undefined2 *)(iVar12 + 0xa2) = 0;

          }

          else {

            thunk_MIi_CpuCopy16(local_18 + 9,*(undefined4 *)(iVar12 + 0x9c),uVar8 + 2);

            *(undefined2 *)(iVar12 + 0xa2) = 1;

          }

        }

      }

LAB_0380478e:

      *(undefined2 *)(iVar12 + 0x80) = 0;

      CAM_UpdateLifeTime(uVar7);

      uVar1 = *(ushort *)(iVar12 + 0x6e);

      uVar7 = (uint)uVar1 * 0x400;

      lVar13 = thunk__ll_udiv(*(undefined4 *)(param_1 + 0x2c),*(undefined4 *)(param_1 + 0x30),

                                  uVar7,0);

      uVar14 = thunk__ll_mul((int)(lVar13 + 1),(int)((ulonglong)(lVar13 + 1) >> 0x20),uVar7);

      uStack_52 = (undefined2)((ulonglong)uVar14 >> 0x30);

      *DAT_03804870/*HW_0x048080F6*/ = uStack_52;

      local_54 = (undefined2)((ulonglong)uVar14 >> 0x20);

      *DAT_03804874/*HW_0x048080F4*/ = local_54;

      uStack_56 = (undefined2)((ulonglong)uVar14 >> 0x10);

      *DAT_03804878/*HW_0x048080F2*/ = uStack_56;

      *DAT_0380487c/*HW_0x048080F0*/ = (ushort)uVar14 | 1;

      if ((*(short *)(iVar12 + 0xc) == 2) && (*(short *)(iVar12 + 0x1a) != 0)) {

        uVar8 = (uint)uVar14 + (uint)uVar1 * -0x400;

        ctx = (int)((ulonglong)uVar14 >> 0x20) - (uint)((uint)uVar14 < uVar7);

        thunk_OS_DisableInterrupts();

        uVar1 = *DAT_03804880/*HW_0x048080F8*/;

        uStack_50 = CONCAT22(*DAT_03804884/*HW_0x048080FA*/,uVar1);

        uStack_4c = (uint)*DAT_03804888/*HW_0x048080FC*/;

        uVar2 = *DAT_03804880;

        uStack_48 = CONCAT22(*DAT_03804884,uVar2);

        uStack_44 = (uint)*DAT_03804888;

        thunk_OS_RestoreInterrupts();

        if (uVar1 < uVar2) {

          uVar7 = uStack_50 - uVar8 >> 10 |

                  ((uStack_4c - ctx) - (uint)(uStack_50 < uVar8)) * 0x400000;

        }

        else {

          uVar7 = uStack_48 - uVar8 >> 10 |

                  ((uStack_44 - ctx) - (uint)(uStack_48 < uVar8)) * 0x400000;

        }

        uVar1 = *(ushort *)(iVar9 + 0x20);

        if (uVar7 < uVar1) {

          *DAT_038049d4/*HW_0x04808134*/ = uVar1 - (short)uVar7;

        }

        else {

          *DAT_038049d4 = 0;

        }

      }

      if (((*(short *)(iVar12 + 8) == 0x40) && (local_1c != 0)) && (*(short *)(iVar12 + 0xe) == 1))

      {

        uVar7 = WL_ReadByte(local_1c + 2);

        if (*(ushort *)(iVar12 + 0x76) != uVar7) {

          *(short *)(iVar12 + 0x76) = (short)uVar7;

        }

        *(undefined2 *)(iVar12 + 0x8e) = 0;

        if ((uVar7 == 0) && (uVar7 = WL_ReadByte(local_1c + 4), (uVar7 & 1) != 0)) {

          *(ushort *)(iVar12 + 0x8e) = *(ushort *)(iVar12 + 0x8e) | 1;

        }

        uVar7 = WL_ReadByte(local_1c + 4);

        uVar7 = uVar7 & 0xfe;

        ctx = WL_ReadByte(local_1c + 1);

        uVar8 = (uint)*(ushort *)(iVar12 + 0x6a);

        if (((uVar7 * 8 < uVar8 || uVar7 * 8 - uVar8 == 0) && (uVar8 <= (uVar7 + ctx + -3) * 8))

           && (uVar8 = uVar8 + uVar7 * -8, uVar7 = WL_ReadByte(local_1c + 5 + (uVar8 >> 3)),

              (1 << (uVar8 & 7) & uVar7) != 0)) {

          *(ushort *)(iVar12 + 0x8e) = *(ushort *)(iVar12 + 0x8e) | 2;

          TxPsPollFrame();

        }

        if (((*(short *)(iVar10 + 0x20) == 0) && (*(short *)(iVar10 + 0x2c) == 0)) &&

           (*(short *)(iVar12 + 0x8e) == 0)) {

          WSetPowerState(1);

        }

      }

    }

    else if (*(short *)(iVar12 + 0xc) == 3) goto LAB_0380478e;

    if ((int)((uint)*(ushort *)(iVar9 + 0x1e) << 0x19) < 0) {

      MLME_IssueBeaconRecvIndication(param_1);

    }

  }

  if (iStack_24 != 0) {

    UpdateApList(local_2a,param_1);

  }

LAB_038049cc:

                    /* WARNING: Could not recover jumptable at 0x038049d2. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* RxBeaconFrame_part_2EC @ 0x0230C9BC */



void RxBeaconFrame_part_2EC(uint param_1,int param_2,undefined4 param_3,undefined4 param_4,int param_5,

                 int param_6)



{

  ushort uVar1;

  ushort uVar2;

  int iVar3;

  uint uVar4;

  uint uVar5;

  undefined4 unaff_r4;

  int unaff_r5;

  undefined4 unaff_r6;

  int unaff_r7;

  longlong lVar6;

  uint uStack00000018;

  undefined2 uStack0000001c;

  undefined2 uStack0000001e;

  uint uStack00000020;

  uint uStack00000024;

  uint uStack00000028;

  uint uStack0000002c;

  undefined4 in_stack_00000044;

  int in_stack_0000004c;

  int in_stack_00000054;

  code *UNRECOVERED_JUMPTABLE;

  

  uStack00000018 = param_1 + 1;

  _uStack0000001c = param_2 + unaff_r7 + (uint)(0xfffffffe < param_1);

  lVar6 = thunk__ll_mul(uStack00000018,_uStack0000001c,unaff_r4);

  uStack0000001e = (undefined2)((ulonglong)lVar6 >> 0x30);

  *DAT_03804870 = uStack0000001e;

  uStack0000001c = (undefined2)((ulonglong)lVar6 >> 0x20);

  *DAT_03804874 = uStack0000001c;

  uStack00000018._2_2_ = (undefined2)((ulonglong)lVar6 >> 0x10);

  *DAT_03804878 = uStack00000018._2_2_;

  *DAT_0380487c = (ushort)lVar6 | 1;

  _uStack00000018 = lVar6;

  if ((*(short *)(unaff_r5 + 0xc) == 2) && (*(short *)(unaff_r5 + 0x1a) != 0)) {

    _uStack00000018 = lVar6 - CONCAT44(unaff_r7,unaff_r4);

    thunk_OS_DisableInterrupts();

    uVar1 = *DAT_03804880;

    uStack00000020 = CONCAT22(*DAT_03804884,uVar1);

    uStack00000024 = (uint)*DAT_03804888;

    uVar2 = *DAT_03804880;

    uStack00000028 = CONCAT22(*DAT_03804884,uVar2);

    uStack0000002c = (uint)*DAT_03804888;

    thunk_OS_RestoreInterrupts();

    if (uVar1 < uVar2) {

      uVar5 = uStack00000020 - uStack00000018 >> 10 |

              ((uStack00000024 - _uStack0000001c) - (uint)(uStack00000020 < uStack00000018)) *

              0x400000;

    }

    else {

      uVar5 = uStack00000028 - uStack00000018 >> 10 |

              ((uStack0000002c - _uStack0000001c) - (uint)(uStack00000028 < uStack00000018)) *

              0x400000;

    }

    if (uVar5 < *(ushort *)(param_5 + 0x20)) {

      *DAT_038049d4 = *(ushort *)(param_5 + 0x20) - (short)uVar5;

    }

    else {

      *DAT_038049d4 = 0;

    }

  }

  if (((*(short *)(unaff_r5 + 8) == 0x40) && (in_stack_00000054 != 0)) &&

     (*(short *)(unaff_r5 + 0xe) == 1)) {

    uVar5 = WL_ReadByte(in_stack_00000054 + 2);

    if (*(ushort *)(unaff_r5 + 0x76) != uVar5) {

      *(short *)(unaff_r5 + 0x76) = (short)uVar5;

    }

    *(undefined2 *)(unaff_r5 + 0x8e) = 0;

    if (uVar5 == 0) {

      uVar5 = WL_ReadByte(in_stack_00000054 + 4);

      if ((uVar5 & 1) != 0) {

        *(ushort *)(unaff_r5 + 0x8e) = *(ushort *)(unaff_r5 + 0x8e) | 1;

      }

    }

    uVar5 = WL_ReadByte(in_stack_00000054 + 4);

    uVar5 = uVar5 & 0xfe;

    iVar3 = WL_ReadByte(in_stack_00000054 + 1);

    uVar4 = (uint)*(ushort *)(unaff_r5 + 0x6a);

    if ((uVar5 * 8 < uVar4 || uVar5 * 8 - uVar4 == 0) && (uVar4 <= (uVar5 + iVar3 + -3) * 8)) {

      uVar4 = uVar4 + uVar5 * -8;

      uVar5 = WL_ReadByte(in_stack_00000054 + 5 + (uVar4 >> 3));

      if ((1 << (uVar4 & 7) & uVar5) != 0) {

        *(ushort *)(unaff_r5 + 0x8e) = *(ushort *)(unaff_r5 + 0x8e) | 2;

        TxPsPollFrame();

      }

    }

    if (((*(short *)(param_6 + 0x20) == 0) && (*(short *)(param_6 + 0x2c) == 0)) &&

       (*(short *)(unaff_r5 + 0x8e) == 0)) {

      WSetPowerState(1);

    }

  }

  if ((int)((uint)*(ushort *)(param_5 + 0x1e) << 0x19) < 0) {

    MLME_IssueBeaconRecvIndication(unaff_r6);

  }

  if (in_stack_0000004c != 0) {

    UpdateApList(in_stack_00000044._2_2_,unaff_r6);

  }

                    /* WARNING: Could not recover jumptable at 0x038049d2. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* RxBeaconFrame_part_448 @ 0x0230CB18 */



void RxBeaconFrame_part_448(uint param_1,short param_2,int param_3,int param_4,int param_5,int param_6)



{

  int6 iVar1;

  uint uVar2;

  int iVar3;

  uint uVar4;

  int unaff_r5;

  undefined4 unaff_r6;

  undefined4 in_stack_00000044;

  int in_stack_0000004c;

  int in_stack_00000054;

  code *UNRECOVERED_JUMPTABLE;

  

  iVar1 = (int6)param_4 * (int6)param_2 + (int6)param_3 * 0x10000;

  if ((param_1 & (uint)((uint6)iVar1 >> 0x10)) != 0) {

    *(ushort *)(unaff_r5 + 0x8e) = *(ushort *)(unaff_r5 + 0x8e) | (ushort)((uint6)iVar1 >> 0x10);

  }

  uVar2 = WL_ReadByte(in_stack_00000054 + 4);

  uVar2 = uVar2 & 0xfe;

  iVar3 = WL_ReadByte(in_stack_00000054 + 1);

  uVar4 = (uint)*(ushort *)(unaff_r5 + 0x6a);

  if ((uVar2 * 8 < uVar4 || uVar2 * 8 - uVar4 == 0) && (uVar4 <= (uVar2 + iVar3 + -3) * 8)) {

    uVar4 = uVar4 + uVar2 * -8;

    uVar2 = WL_ReadByte(in_stack_00000054 + 5 + (uVar4 >> 3));

    if ((1 << (uVar4 & 7) & uVar2) != 0) {

      *(ushort *)(unaff_r5 + 0x8e) = *(ushort *)(unaff_r5 + 0x8e) | 2;

      TxPsPollFrame();

    }

  }

  if (((*(short *)(param_6 + 0x20) == 0) && (*(short *)(param_6 + 0x2c) == 0)) &&

     (*(short *)(unaff_r5 + 0x8e) == 0)) {

    WSetPowerState(1);

  }

  if ((int)((uint)*(ushort *)(param_5 + 0x1e) << 0x19) < 0) {

    MLME_IssueBeaconRecvIndication(unaff_r6);

  }

  if (in_stack_0000004c != 0) {

    UpdateApList(in_stack_00000044._2_2_,unaff_r6);

  }

                    /* WARNING: Could not recover jumptable at 0x038049d2. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* thunk_MIi_CpuClear32 @ 0x0230CBD8 */



void thunk_MIi_CpuClear32(void)



{

                    /* WARNING: Could not recover jumptable at 0x038049dc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038049e0/* 0x037FF350 = MIi_CpuClear32 */)();

  return;

}





/* thunk_MIi_CpuClear32 @ 0x0230CBDC */



void thunk_MIi_CpuClear32(void)



{

                    /* WARNING: Could not recover jumptable at 0x038049dc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038049e0)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x0230CBE4 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x038049e8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038049ec/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x0230CBE8 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x038049e8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038049ec)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x0230CBF0 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x038049f4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038049f8/* 0x037FF334 = MIi_CpuCopy16 */)();

  return;

}





/* thunk_MIi_CpuCopy16 @ 0x0230CBF4 */



void thunk_MIi_CpuCopy16(void)



{

                    /* WARNING: Could not recover jumptable at 0x038049f4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038049f8)();

  return;

}





/* thunk__ll_udiv @ 0x0230CBFC */



void thunk__ll_udiv(void)



{

                    /* WARNING: Could not recover jumptable at 0x03804a00. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03804a04/* 0x0380494C = _ll_udiv */)();

  return;

}





/* thunk__ll_udiv @ 0x0230CC00 */



void thunk__ll_udiv(void)



{

                    /* WARNING: Could not recover jumptable at 0x03804a00. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03804a04)();

  return;

}





/* thunk__ll_mul @ 0x0230CC08 */



void thunk__ll_mul(void)



{

                    /* WARNING: Could not recover jumptable at 0x03804a0c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03804a10/* 0x03804B54 = _ll_mul */)();

  return;

}





/* thunk__ll_mul @ 0x0230CC0C */



void thunk__ll_mul(void)



{

                    /* WARNING: Could not recover jumptable at 0x03804a0c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03804a10)();

  return;

}





/* thunk_OS_DisableInterrupts @ 0x0230CC14 */



void thunk_OS_DisableInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x03804a18. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03804a1c/* 0x037FF104 = OS_DisableInterrupts */)();

  return;

}





/* thunk_OS_DisableInterrupts @ 0x0230CC18 */



void thunk_OS_DisableInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x03804a18. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03804a1c)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x0230CC20 */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x03804a24. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03804a28/* 0x037FF118 = OS_RestoreInterrupts */)();

  return;

}





/* thunk_OS_RestoreInterrupts @ 0x0230CC24 */



void thunk_OS_RestoreInterrupts(void)



{

                    /* WARNING: Could not recover jumptable at 0x03804a24. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03804a28)();

  return;

}





/* RxMpAckFrame @ 0x0230CC2C */



undefined4 RxMpAckFrame(int param_1)



{

  int *piVar1;

  undefined4 uVar2;

  int iVar3;

  int iVar4;

  

  iVar4 = *DAT_03804ab0/*0x0380FFF4*/ + DAT_03804ab4;

  if (*(short *)(*DAT_03804ab0 + DAT_03804ab8) == 0x40) {

    iVar3 = MatchMacAdrs(param_1 + 0x1e,iVar4 + 100);

    if ((iVar3 == 0) || (iVar4 = MatchMacAdrs(param_1 + 0x24,iVar4 + 0x82), iVar4 == 0)) {

      uVar2 = 1;

    }

    else {

      *(short *)(param_1 + 6) = *(short *)(param_1 + 0x10) + -0x1c;

      *(short *)(param_1 + -4) = (short)DAT_03804abc;

      *(undefined2 *)(param_1 + -2) = 0x18;

      piVar1 = DAT_03804ab0;

      *(ushort *)(param_1 + 8) =

           *(ushort *)(param_1 + 8) |

           (ushort)((int)(*DAT_03804ac0/*HW_0x04808094*/ & DAT_03804ac4) >> 3) |

           *(ushort *)(*DAT_03804ab0 + DAT_03804ac8) |

           (ushort)((int)(*DAT_03804acc/*HW_0x04808098*/ & DAT_03804ac4) >> 4);

      thunk_SendMessageToWmDirect(*piVar1 + DAT_03804ad0,param_1 + -0x10);

      result = 0;

    }

  }

  else {

    result = 1;

  }

  return result;

}





/* RxKeyDataFrame @ 0x0230CCD4 */



void RxKeyDataFrame(int param_1)



{

  int iVar1;

  uint uVar2;

  uint extraout_r1;

  ushort *puVar3;

  int iVar4;

  int iVar5;

  

  iVar5 = *DAT_03804bf4/*0x0380FFF4*/ + DAT_03804bf8;

  iVar4 = *(int *)(iVar5 + 0x90);

  if ((((*(short *)(iVar5 + 0x3c) != 0) &&

       (iVar1 = MatchMacAdrs(param_1 + 0x18,*DAT_03804bf4 + DAT_03804bfc), iVar1 != 0)) &&

      ((int)(*(ushort *)(param_1 + 0x10) - 0x18) <= (int)(*(ushort *)(iVar4 + 0x16) - 8))) &&

     ((uVar2 = CAM_Search(param_1 + 0x1e), uVar2 != 0xff && (uVar2 != 0)))) {

    iVar1 = CAM_GetStaState();

    if (iVar1 == 0x40) {

      CAM_SetPowerMgtMode(uVar2 & 0xffff,((uint)*(ushort *)(param_1 + 0x14) << 0x13) >> 0x1f);

      CAM_UpdateLifeTime(uVar2);

      CAM_GetAID();

      uVar2 = extraout_r1 & 0xffff;

      if (((uVar2 & *(ushort *)(iVar5 + 0x9a)) == 0) && ((uVar2 & *(ushort *)(iVar5 + 0x98)) != 0))

      {

        *(ushort *)(iVar5 + 0x9a) = *(ushort *)(iVar5 + 0x9a) | (ushort)extraout_r1;

        *(ushort *)(iVar4 + 0x10) = *(ushort *)(iVar4 + 0x10) & ~(ushort)extraout_r1;

        puVar3 = (ushort *)(iVar4 + 0x1a);

        while (uVar2 = (uVar2 << 0xf) >> 0x10, uVar2 != 1) {

          if ((uVar2 & *(ushort *)(iVar5 + 0x98)) != 0) {

            puVar3 = (ushort *)((int)puVar3 + (uint)*(ushort *)(iVar4 + 0x16));

          }

        }

        *puVar3 = *(short *)(param_1 + 0x10) - 0x18;

        WL_WriteByte((int)puVar3 + 3,*(ushort *)(param_1 + 0x12) & 0xff);

        WL_WriteByte(puVar3 + 1,*(ushort *)(param_1 + 0xe) & 0xff);

        if (*puVar3 != 0) {

          func_0x03804c00(param_1 + 0x2c,puVar3 + 4,*puVar3 + 1);

        }

      }

    }

    else {

      iVar4 = MakeDeAuthFrame(param_1 + 0x1e,7);

      if (iVar4 != 0) {

        SetManCtrlFrame();

      }

    }

  }

  return;

}





/* RxKeyDataFrame_part_80 @ 0x0230CD54 */



/* WARNING: Control flow encountered bad instruction data */



void RxKeyDataFrame_part_80(void)



{

                    /* WARNING: Bad instruction - Truncating control flow here */

  halt_baddata();

}





/* RxDataFrameTask_part_5C @ 0x0230CFB0 */



/* WARNING: Control flow encountered bad instruction data */



void RxDataFrameTask_part_5C(void)



{

  bool in_ZR;

  bool in_CY;

  

  if (in_CY && !in_ZR) {

    func_0x0427cde4();

  }

                    /* WARNING: Bad instruction - Truncating control flow here */

  halt_baddata();

}





/* UpdateApList @ 0x0230D1FC */



void UpdateApList(undefined2 param_1,int param_2,int param_3)



{

  uint uVar1;

  undefined2 uVar2;

  uint i;

  int iVar4;

  undefined4 uVar5;

  short *psVar6;

  int iVar7;

  code *UNRECOVERED_JUMPTABLE;

  uint local_2c;

  uint local_28;

  uint local_24;

  

  psVar6 = (short *)(*DAT_038050d8/*0x0380FFF4*/ + DAT_038050dc);

  i = WL_ReadByte(param_3 + 1);

  if (i < 0x21) {

    local_2c = 4;

    local_28 = 4;

    local_24 = DAT_038050e0;

    for (i = 0; i < 4; i = i + 1) {

      uVar1 = i;

      if (*psVar6 != 0) {

        iVar4 = MatchMacAdrs(psVar6 + 3,param_2 + 0x24);

        if (iVar4 != 0) goto LAB_03805064;

        uVar1 = local_2c;

        if ((ushort)psVar6[0x18] < local_24) {

          local_28 = uVar3;

          local_24 = (uint)(ushort)psVar6[0x18];

        }

      }

      local_2c = uVar1;

      psVar6 = psVar6 + 0x19;

    }

    uVar3 = local_2c;

    if ((local_2c != 4) || (uVar3 = local_28, local_28 != 4)) {

LAB_03805064:

      iVar4 = *DAT_038050d8 + DAT_038050dc;

      iVar7 = iVar4 + uVar3 * 0x32;

      thunk_MIi_CpuClear16(0,iVar7);

      *(short *)(iVar7 + 0x30) = (short)DAT_038050e0;

      *(ushort *)(iVar4 + i * 0x32) = *(ushort *)(param_2 + 0x12) & 0xff;

      *(undefined2 *)(iVar7 + 2) = param_1;

      WSetMacAdrs1(iVar7 + 6,param_2 + 0x24);

      uVar2 = WL_ReadByte(param_3 + 1);

      *(undefined2 *)(iVar7 + 0xc) = uVar2;

      for (i = 0; i < *(ushort *)(iVar7 + 0xc); i = i + 1) {

        uVar5 = WL_ReadByte(param_3 + 2 + i);

        WL_WriteByte(iVar7 + 0xe + i,uVar5);

      }

      *(undefined2 *)(iVar7 + 0x2e) = *(undefined2 *)(param_2 + 0x34);

      *(undefined2 *)(iVar7 + 4) = *(undefined2 *)(param_2 + 0x36);

    }

  }

                    /* WARNING: Could not recover jumptable at 0x038050d4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* UpdateApList_part_8C @ 0x0230D288 */



void UpdateApList_part_8C(undefined4 param_1,ushort param_2,undefined4 param_3,undefined4 param_4,

                 undefined2 param_5)



{

  undefined2 uVar1;

  undefined4 uVar2;

  int unaff_r4;

  int unaff_r5;

  uint i;

  int unaff_r6;

  int unaff_r7;

  int in_stack_00000010;

  code *UNRECOVERED_JUMPTABLE;

  

  *(ushort *)(in_stack_00000010 + unaff_r5) = param_2 & 0xff;

  *(undefined2 *)(unaff_r4 + 2) = param_5;

  WSetMacAdrs1(unaff_r4 + 6,unaff_r6 + 0x24);

  uVar1 = WL_ReadByte(unaff_r7 + 1);

  *(undefined2 *)(unaff_r4 + 0xc) = uVar1;

  for (i = 0; i < *(ushort *)(unaff_r4 + 0xc); i = i + 1) {

    uVar2 = WL_ReadByte(unaff_r7 + 2 + i);

    WL_WriteByte(unaff_r4 + 0xe + i,uVar2);

  }

  *(undefined2 *)(unaff_r4 + 0x2e) = *(undefined2 *)(unaff_r6 + 0x34);

  *(undefined2 *)(unaff_r4 + 4) = *(undefined2 *)(unaff_r6 + 0x36);

                    /* WARNING: Could not recover jumptable at 0x038050d4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x0230D2E4 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x038050e8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038050ec/* 0x037FF31C = MIi_CpuClear16 */)();

  return;

}





/* thunk_MIi_CpuClear16 @ 0x0230D2E8 */



void thunk_MIi_CpuClear16(void)



{

                    /* WARNING: Could not recover jumptable at 0x038050e8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038050ec)();

  return;

}





/* FLASH_MakeImage @ 0x0230D2F0 */



undefined4 FLASH_MakeImage(void)



{

  int *piVar1;

  undefined4 uVar2;

  int *piVar3;

  int iVar4;

  uint local_8 [2];

  

  thunk_SPI_Lock(*(undefined4 *)(*DAT_0380518c/*0x0380FFF4*/ + DAT_03805190));

  FLASH_Wait();

  local_8[0] = 0;

  thunk_NVRAM_ReadDataBytes(0x2c,2,local_8);

  thunk_SPI_Unlock(*(undefined4 *)(*DAT_0380518c + DAT_03805190));

  if ((local_8[0] < 0xa4) || (DAT_03805194 < local_8[0])) {

    result = 0;

  }

  else {

    local_8[0] = local_8[0] + 2;

    result = thunk_AllocateHeapBuf(*DAT_0380518c + DAT_03805198);

    iVar4 = DAT_0380519c;

    piVar1 = DAT_0380518c;

    *(undefined4 *)(*DAT_0380518c + DAT_0380519c) = result;

    piVar3 = (int *)(*piVar1 + iVar4);

    iVar4 = *piVar3;

    if (iVar4 == 0) {

      result = 0;

    }

    else {

      *piVar3 = iVar4 + 0xc;

      thunk_SPI_Lock(*(undefined4 *)(*piVar1 + DAT_03805190));

      FLASH_Wait();

      thunk_NVRAM_ReadDataBytes(0x2a,local_8[0],*(undefined4 *)(*DAT_0380518c + DAT_0380519c));

      thunk_SPI_Unlock(*(undefined4 *)(*DAT_0380518c + DAT_03805190));

      result = 1;

    }

  }

  return result;

}





/* thunk_SPI_Lock @ 0x0230D3A0 */



void thunk_SPI_Lock(void)



{

                    /* WARNING: Could not recover jumptable at 0x038051a8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038051ac/* 0x03802F39 = SPI_Lock */)();

  return;

}





/* thunk_SPI_Lock @ 0x0230D3A4 */



void thunk_SPI_Lock(void)



{

                    /* WARNING: Could not recover jumptable at 0x038051a8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038051ac)();

  return;

}





/* thunk_NVRAM_ReadDataBytes @ 0x0230D3B0 */



void thunk_NVRAM_ReadDataBytes(void)



{

                    /* WARNING: Could not recover jumptable at 0x038051b8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038051bc/* 0x03803F55 = NVRAM_ReadDataBytes */)();

  return;

}





/* thunk_NVRAM_ReadDataBytes @ 0x0230D3B4 */



void thunk_NVRAM_ReadDataBytes(void)



{

                    /* WARNING: Could not recover jumptable at 0x038051b8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038051bc)();

  return;

}





/* thunk_SPI_Unlock @ 0x0230D3C0 */



void thunk_SPI_Unlock(void)



{

                    /* WARNING: Could not recover jumptable at 0x038051c8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038051cc/* 0x03802EF1 = SPI_Unlock */)();

  return;

}





/* thunk_SPI_Unlock @ 0x0230D3C4 */



void thunk_SPI_Unlock(void)



{

                    /* WARNING: Could not recover jumptable at 0x038051c8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_038051cc)();

  return;

}





/* FLASH_DirectRead @ 0x0230D3D0 */



void FLASH_DirectRead(undefined4 param_1,undefined4 param_2,undefined4 param_3)



{

  thunk_SPI_Lock(*(undefined4 *)(*DAT_03805204/*0x0380FFF4*/ + DAT_03805208));

  FLASH_Wait();

  thunk_NVRAM_ReadDataBytes(param_1,param_2,param_3);

  thunk_SPI_Unlock(*(undefined4 *)(*DAT_03805204 + DAT_03805208));

  return;

}





/* FLASH_Read @ 0x0230D40C */



void FLASH_Read(int param_1,int param_2,int param_3)



{

  undefined4 uVar1;

  int iVar2;

  

  if (*(int *)(*DAT_03805244/*0x0380FFF4*/ + DAT_03805248) != 0) {

    iVar2 = *(int *)(*DAT_03805244 + DAT_03805248) + param_1 + -0x2a;

    for (; param_2 != 0; param_2 = param_2 + -1) {

      uVar1 = WL_ReadByte(iVar2);

      iVar2 = iVar2 + 1;

      WL_WriteByte(param_3,uVar1);

      param_3 = param_3 + 1;

    }

  }

  return;

}





/* FLASH_Wait @ 0x0230D44C */



void FLASH_Wait(void)



{

  uint local_18 [2];

  

  do {

    while( true ) {

      thunk_NVRAM_ReadStatusRegister(local_18);

      if ((local_18[0] & 0x20) == 0) break;

      thunk_NVRAM_SoftwareReset();

    }

  } while ((local_18[0] & 1) != 0);

  return;

}





/* thunk_NVRAM_ReadStatusRegister @ 0x0230D47C */



void thunk_NVRAM_ReadStatusRegister(void)



{

                    /* WARNING: Could not recover jumptable at 0x03805284. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03805288/* 0x03804051 = NVRAM_ReadStatusRegister */)();

  return;

}





/* thunk_NVRAM_ReadStatusRegister @ 0x0230D480 */



void thunk_NVRAM_ReadStatusRegister(void)



{

                    /* WARNING: Could not recover jumptable at 0x03805284. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03805288)();

  return;

}





/* thunk_NVRAM_SoftwareReset @ 0x0230D48C */



void thunk_NVRAM_SoftwareReset(void)



{

                    /* WARNING: Could not recover jumptable at 0x03805294. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03805298/* 0x03803C3D = NVRAM_SoftwareReset */)();

  return;

}





/* thunk_NVRAM_SoftwareReset @ 0x0230D490 */



void thunk_NVRAM_SoftwareReset(void)



{

                    /* WARNING: Could not recover jumptable at 0x03805294. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_03805298)();

  return;

}





/* FLASH_VerifyCheckSum @ 0x0230D49C */



undefined4 FLASH_VerifyCheckSum(uint *param_1)



{

  ushort uVar1;

  undefined1 uVar2;

  undefined4 uVar3;

  uint uVar4;

  uint uVar5;

  int iVar6;

  

  uVar4 = (uint)*(ushort *)(*(int *)(*DAT_03805304/*0x0380FFF4*/ + DAT_03805308) + 2);

  if ((uVar4 < 0xa4) || (DAT_0380530c < uVar4)) {

    uVar3 = 2;

  }

  else {

    iVar6 = *(int *)(*DAT_03805304 + DAT_03805308) + 2;

    uVar5 = 0;

    for (; uVar4 != 0; uVar4 = uVar4 - 1) {

      uVar2 = WL_ReadByte(iVar6);

      iVar6 = iVar6 + 1;

      uVar5 = calc_NextCRC(uVar2,uVar5 & 0xffff);

    }

    uVar1 = **(ushort **)(*DAT_03805304 + DAT_03805308);

    if (param_1 != (uint *)0x0) {

      *param_1 = uVar5 << 0x10 | (uint)uVar1;

    }

    if (uVar5 == uVar1) {

      result = 0;

    }

    else {

      result = 1;

    }

  }

  return result;

}




