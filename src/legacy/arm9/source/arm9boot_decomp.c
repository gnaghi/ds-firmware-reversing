/* ARM9 boot code - 744 functions @ 0x02321450 */
/* Function names and addresses: real (rebased) Ghidra names, set by tools/progress/rename_legacy.py (2026-10-10). */
/* Functions named, HW regs annotated, vars renamed */

/* _start @ 0x02320000 */



/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */



void _start(void)



{

  _DAT_04000208 = 0x4000000;

  init_cp15();

  do_autoload(0x1f);

  MIi_CpuClear32(0,DAT_023214dc,0x4000);

  *(undefined4 *)(DAT_023214dc + 0x3ffc) = DAT_023214e4;

  _fp_init();

  NitroStartUp();

  __call_static_initializers();

                    /* WARNING: Could not recover jumptable at 0x023214d8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_023214e8/*0x023200A1*/)();

  return;

}





/* NitroMain @ 0x023200A0 */



void NitroMain(void)



{

  bool bVar1;

  int has_game;

  int *piVar3;

  int iVar4;

  uint uVar5;

  

  bVar1 = false;

  iVar4 = 0;

  boot_init(DAT_02321684/*0x0232FE84*/);

  OS_Init();

  OS_InitTick();

  GX_Init();

  TP_Init();

  GX_SetBankForLCDC(DAT_02321688);

  MIi_CpuClearFast(0,DAT_0232168c/*VRAM_E*/,DAT_02321690);

  GX_DisableBankForLCDC();

  MIi_CpuClearFast(0xc0,DAT_02321694/*OAM_MAIN*/,DAT_02321698);

  MIi_CpuClearFast(0,DAT_0232169c/*BG_PAL_MAIN*/,DAT_02321698);

  OS_SetIrqFunction(1,DAT_023216a0/*0x02320265*/);

  OS_EnableIrqMask(1);

  *DAT_023216a4/*REG_IME*/ = 1;

  OS_EnableInterrupts();

  GX_VBlankIntr(1);

  RTC_Init();

  has_game = boot_wait_arm7();

  if (has_game == 0) {

    boot_update();

    power_init();

    rumble_pattern_init();

    font_init_all();

    msg_init();

    snd_init();

    boot_info_init();

    boot_info_compute();

    boot_info_check_agb_start();

    uVar5 = 2;

    sysinfo = (int *)boot_info_get();

    if (*piVar3 << 0x1b < 0) {

      uVar5 = ((uint)*DAT_023216a8/*FW_LANG_FLAGS*//*FW_LANG_FLAGS*/ << 0x1c) >> 0x1f;

    }

    PMi_WriteRegister(4,((uint)*DAT_023216a8 << 0x1a) >> 0x1e);

    PM_SetBackLight(uVar5,1);

    sysinfo = (int *)boot_info_get();

    if (*piVar3 << 0x1b < 0) {

      iVar4 = 5;

    }

    else {

      menu_init();

      bVar1 = true;

    }

    while( true ) {

      obj_end_frame();

      label_get_main_list();

      label_list_transfer();

      label_get_sub_list();

      label_list_transfer();

      system_update();

      vblank = boot_update();

      if (has_game != 0) break;

      if ((bVar1) && (iVar4 = menu_update(), iVar4 != 0)) {

        if (iVar4 == 1) {

          boot_select_settings();

        }

        else if (iVar4 == 2) {

          boot_select_pictochat();

        }

        else if (iVar4 == 3) {

          boot_select_download_play();

        }

        bVar1 = false;

      }

      switch(iVar4) {

      case 1:

      case 2:

      case 3:

        boot_check_gui_ready();

        break;

      case 4:

        GX_DispOff();

        *DAT_023216ac/*REG_SUB_DISPCNT*//*REG_SUB_DISPCNT*/ = *DAT_023216ac & DAT_023216b0;

        boot_select_card();

        break;

      case 5:

        GX_DispOff();

        *DAT_023216ac = *DAT_023216ac & DAT_023216b0;

        boot_select_agb();

      }

      snd_main();

    }

  }

  return;

}





/* menu_update @ 0x0232027C */



int menu_update(void)



{

  undefined4 ctx;

  undefined4 ctx;

  int iVar3;

  uint uVar4;

  int result;

  

  ctx = DAT_02321840/*0x0233127C*//*0x0233127C*/;

  ctx = DAT_0232183c/*0x02330914*/;

  result = 0;

  input_update();

  obj_begin_frame();

  if ((*(int *)(DAT_02321844/*0x02331AE0*//*0x02331AE0*/ + 0x68) << 0x1d < 0) && (-1 < *(int *)(DAT_02321844 + 0x68) << 0x14)) {

    top_update();

  }

  bar_update();

  popup_update();

  menu_touch_update(ctx);

  rtc_get_time(DAT_02321848/*0x02331290*/);

  switch(*(undefined4 *)(DAT_0232184c/*0x02331260*/ + 0x4c)) {

  case 0:

    switch(*(undefined4 *)(DAT_02321850/*0x023308E0*/ + 0x2c)) {

    case 0:

      startup_fade_in();

      break;

    case 1:

      startup_wait();

      break;

    case 2:

      result = startup_fade_out();

      break;

    case 3:

      menu_show_items();

      break;

    case 4:

      menu_fade_in_items();

      break;

    case 5:

      menu_input(ctx);

      break;

    case 6:

      result = menu_launch_selected();

      break;

    case 7:

      result = menu_fade_to_black();

      break;

    case 8:

      menu_scroll_down();

      break;

    case 9:

      menu_start_mode();

      break;

    case 10:

      menu_scroll_up();

    }

    break;

  case 1:

    mode_ask_confirm(ctx,ctx);

    break;

  case 2:

    alarm_ask_on_off(ctx,ctx);

    break;

  case 3:

    alarm_fade_in_planes(ctx);

    break;

  case 4:

    alarm_fade_in_message(ctx);

    break;

  case 5:

    alarm_waiting(ctx);

    break;

  case 6:

    alarm_ringing(ctx);

    break;

  case 7:

    alarm_fade_to_message(ctx);

    break;

  case 8:

    alarm_ring_input(ctx,ctx);

    break;

  case 9:

    mode_fade_out(ctx);

  }

  iVar3 = CTRDG_IsPulledOut();

  if (iVar3 != 0) {

    label_set_text(DAT_02321854/*0x0233082C*/,DAT_02321858/*0x023A584C*/,0x30);

    *(undefined2 *)(DAT_0232185c/*0x02330820*/ + 0x22) = 4;

    iVar3 = DAT_02321844;

    uVar4 = *(uint *)(DAT_02321844 + 0x68);

    *(uint *)(DAT_02321844 + 0x68) = uVar4 & 0xffffffdf;

    *(uint *)(iVar3 + 0x68) = uVar4 & 0xffffff9f;

  }

  alarm_update_elapsed(DAT_02321840);

  if (result != 0) {

    *(uint *)(DAT_02321844 + 0x68) = *(uint *)(DAT_02321844 + 0x68) & 0xfffffffd;

  }

  menu_draw();

  return result;

}





/* menu_scroll_up @ 0x02320410 */



void menu_scroll_up(void)



{

  if (*(int *)(DAT_02321880/*0x023312E0*//*0x023312E0*/ + 0x10) != 0) {

    *(int *)(DAT_02321880 + 0x10) = *(int *)(DAT_02321880 + 0x10) + -8;

    return;

  }

  *(uint *)(DAT_02321884/*0x02331AE0*//*0x02331AE0*/ + 0x68) = *(uint *)(DAT_02321884 + 0x68) & 0xffffff7f;

  *(undefined4 *)(DAT_02321888/*0x023308E0*/ + 0x2c) = 5;

  return;

}





/* menu_start_mode @ 0x0232043C */



void menu_start_mode(void)



{

  int ctx;

  int iVar2;

  

  ctx = DAT_0232192c/*0x02331260*//*0x02331260*/;

  if (*(int *)(DAT_02321928/*0x023308E0*//*0x023308E0*/ + 0x30) == 10) {

    bar_show();

    ctx = DAT_02321928;

    *(undefined4 *)(DAT_02321928 + 0x2c) = 10;

    *(undefined4 *)(ctx + 0x30) = 5;

  }

  else {

    iVar2 = *(int *)(DAT_0232192c + 0x50);

    if (iVar2 == 2) {

      *(undefined4 *)(DAT_0232192c + 0x50) = 0;

      *(undefined4 *)(ctx + 0x4c) = 2;

      popup_open(0x3a,1);

    }

    else if (iVar2 == 3) {

      bar_show();

      alarm_view_show(1);

      ctx = DAT_0232192c;

      *(undefined4 *)(DAT_0232192c + 0x50) = 0;

      *(undefined4 *)(ctx + 0x4c) = 3;

    }

    else if (iVar2 == 4) {

      bar_show();

      ctx = DAT_0232192c;

      *(undefined4 *)(DAT_0232192c + 0x50) = 0;

      *(undefined4 *)(ctx + 0x4c) = 4;

    }

    else if (iVar2 == 9) {

      *(undefined4 *)(DAT_0232192c + 0x50) = 0;

      *(undefined4 *)(ctx + 0x4c) = 9;

    }

    else if (iVar2 == 6) {

      bar_show();

      ctx = DAT_0232192c;

      *(undefined4 *)(DAT_0232192c + 0x50) = 0;

      *(undefined4 *)(ctx + 0x4c) = 6;

    }

    else if (iVar2 == 0) {

      bar_show();

      *(undefined4 *)(DAT_02321928 + 0x2c) = 10;

    }

  }

  return;

}





/* menu_scroll_down @ 0x023204E0 */



void menu_scroll_down(void)



{

  int ctx;

  

  if (*(int *)(DAT_02321964/*0x023312E0*//*0x023312E0*/ + 0x10) == 0xb0) {

    alarm_show_message(DAT_02321968/*0x0233127C*/);

    *(undefined4 *)(DAT_0232196c/*0x023308E0*/ + 0x2c) = 9;

    ctx = DAT_02321970/*0x02331260*//*0x02331260*/;

    *(uint *)(DAT_02321970 + 0x54) = *(uint *)(DAT_02321970 + 0x54) & 0xffffffdf;

    *(undefined4 *)(ctx + 0x4c) = 1;

  }

  else {

    *(int *)(DAT_02321964 + 0x10) = *(int *)(DAT_02321964 + 0x10) + 8;

  }

  return;

}





/* menu_fade_to_black @ 0x02320524 */



undefined4 menu_fade_to_black(void)



{

  int ctx;

  undefined4 uVar2;

  int iVar3;

  undefined4 result;

  

  ctx = DAT_023219bc/*0x023312E0*//*0x023312E0*/;

  result = 0;

  iVar3 = *(int *)(DAT_023219bc + 8) + 1;

  *(int *)(DAT_023219bc + 8) = iVar3;

  if (iVar3 < 0x1f) {

    uVar2 = _s32_div_f(iVar3 * 0x10,0x1e);

    GXx_SetMasterBrightness_(DAT_023219c0/*REG_MASTER_BRIGHT*/,uVar2);

    GXx_SetMasterBrightness_(DAT_023219c4/*REG_SUB_MASTER_BRIGHT*/,uVar2);

  }

  else if (*(int *)(ctx + 4) == 1) {

    result = 5;

  }

  else if (*(int *)(ctx + 4) == 4) {

    result = 4;

  }

  return result;

}





/* menu_launch_selected @ 0x02320578 */



undefined4 menu_launch_selected(void)



{

  short sVar1;

  int iVar2;

  int iVar3;

  undefined4 result;

  

  result = 0;

  iVar2 = DAT_02321a54/*0x023307E0*/ + *(int *)(DAT_02321a58/*0x023312E0*//*0x023312E0*/ + 4) * 0x3c;

  sVar1 = *(short *)(iVar2 + 2);

  if (-0x78 < sVar1) {

    *(short *)(iVar2 + 2) = sVar1 + -6;

  }

  iVar2 = DAT_02321a58;

  iVar3 = *(int *)(DAT_02321a58 + 8) + 1;

  *(int *)(DAT_02321a58 + 8) = iVar3;

  if (iVar3 < 0x1f) {

    iVar2 = _s32_div_f(iVar3 * 0x10,0x1e);

    G2x_SetBlendAlpha_(DAT_02321a5c/*REG_SUB_BLDCNT*/,0,2,0x10 - iVar2,iVar2);

  }

  else {

    switch(*(undefined4 *)(iVar2 + 4)) {

    case 0:

      result = 1;

      break;

    case 1:

    case 4:

      *(undefined4 *)(iVar2 + 8) = 0;

      *(undefined4 *)(DAT_02321a60/*0x023308E0*/ + 0x2c) = 7;

      break;

    case 2:

      result = 3;

      break;

    case 3:

      result = 2;

    }

  }

  top_update_fade_out();

  return result;

}





/* menu_input @ 0x02320614 */



void menu_input(undefined4 param_1)



{

  int iVar1;

  int iVar2;

  

  menu_move_cursor(DAT_02321be4/*0x023307E0*/);

  iVar2 = *(int *)(DAT_02321be8/*0x023308E0*//*0x023308E0*/ + 0x74);

  iVar1 = menu_touch_clicked(param_1,5);

  if ((iVar1 == 0) && ((iVar1 = input_key_triggered(1), iVar1 == 0 || (iVar2 != 0)))) {

    iVar1 = menu_touch_clicked(param_1,0);

    if ((iVar1 == 0) && ((iVar1 = input_key_triggered(1), iVar1 == 0 || (iVar2 != 3)))) {

      iVar1 = menu_touch_clicked(param_1,2);

      if ((iVar1 == 0) && ((iVar1 = input_key_triggered(1), iVar1 == 0 || (iVar2 != 2)))) {

        if (((*(int *)(DAT_02321bf0/*0x02331AE0*//*0x02331AE0*/ + 0x68) << 0x1b < 0) &&

            (iVar1 = menu_touch_clicked(param_1,1), iVar1 != 0)) ||

           ((iVar1 = input_key_triggered(1), iVar1 != 0 && (iVar2 == 4)))) {

          menu_select_item();

          *(undefined4 *)(DAT_02321bec/*0x023312E0*//*0x023312E0*/ + 4) = 4;

        }

        else if (((*(int *)(DAT_02321bf0 + 0x68) << 0x1a < 0) &&

                 (iVar1 = menu_touch_clicked(param_1,3), iVar1 != 0)) ||

                ((iVar1 = input_key_triggered(1), iVar1 != 0 && (iVar2 == 1)))) {

          menu_select_item();

          *(undefined4 *)(DAT_02321bec + 4) = 1;

        }

        else {

          iVar1 = menu_touch_pressed(param_1,4);

          if ((iVar1 == 0) && ((iVar1 = input_key_triggered(1), iVar1 == 0 || (iVar2 != 5)))) {

            iVar1 = menu_touch_pressed(param_1,6);

            if ((iVar1 != 0) || ((iVar1 = input_key_triggered(1), iVar1 != 0 && (iVar2 == 6)))) {

              *DAT_02321bf8/*FW_LANG_FLAGS*//*FW_LANG_FLAGS*/ =

                   *DAT_02321bf8 & 0xffcf |

                   (ushort)(((((uint)*DAT_02321bf8 << 0x1a) >> 0x1e) + 1 & 3) << 4);

              backlight_on();

              snd_play_se(0x2d);

              settings_write(DAT_02321bfc/*FW_VERSION*/);

            }

          }

          else {

            snd_play_se(0x26);

            bar_hide();

            *(uint *)(DAT_02321bf0 + 0x68) = *(uint *)(DAT_02321bf0 + 0x68) | 0x80;

            *(undefined4 *)(DAT_02321be8 + 0x2c) = 8;

          }

        }

      }

      else {

        menu_select_item();

        *(undefined4 *)(DAT_02321bec + 4) = 2;

      }

    }

    else {

      menu_select_item();

      *(undefined4 *)(DAT_02321bec + 4) = 3;

      top_start_fade_out();

      *(uint *)(DAT_02321bf0 + 0x68) = *(uint *)(DAT_02321bf0 + 0x68) | DAT_02321bf4;

    }

  }

  else {

    menu_select_item();

    *(undefined4 *)(DAT_02321bec + 4) = 0;

  }

  return;

}





/* menu_select_item @ 0x023207B0 */



void menu_select_item(void)



{

  snd_play_se(0x1a);

  *(undefined4 *)(DAT_02321c18/*0x023308E0*/ + 0x2c) = 6;

  return;

}





/* menu_fade_in_items @ 0x023207CC */



void menu_fade_in_items(void)



{

  int ctx;

  ushort uVar2;

  int iVar3;

  

  ctx = DAT_02321c58/*0x023312E0*//*0x023312E0*/;

  iVar3 = *(int *)(DAT_02321c58 + 8) + 1;

  *(int *)(DAT_02321c58 + 8) = iVar3;

  if (iVar3 < 0x10) {

    uVar2 = _s32_div_f(iVar3 * 0x10,0xf);

    *DAT_02321c5c/*REG_SUB_BLDALPHA*/ = uVar2 | (0x10 - uVar2) * 0x100;

  }

  else {

    *DAT_02321c60/*REG_SUB_BLDCNT*/ = 0;

    *(undefined4 *)(ctx + 8) = 0;

    *(undefined4 *)(DAT_02321c64/*0x023308E0*/ + 0x2c) = 5;

  }

  return;

}





/* menu_show_items @ 0x02320818 */



void menu_show_items(void)



{

  ushort uVar1;

  int iVar2;

  

  iVar2 = *(int *)(DAT_02321cbc/*0x023312E0*//*0x023312E0*/ + 8) + 1;

  *(int *)(DAT_02321cbc + 8) = iVar2;

  if (iVar2 < 0x10) {

    uVar1 = _s32_div_f(iVar2 * 0x10,0xf);

    *DAT_02321cc0/*REG_SUB_BLDALPHA*/ = uVar1 | (0x10 - uVar1) * 0x100;

  }

  else {

    G2x_SetBlendAlpha_(DAT_02321cc4/*REG_SUB_BLDCNT*/,0,2,0,0x10);

    *(undefined4 *)(DAT_02321cbc + 8) = 0;

    *(uint *)(DAT_02321cc8/*0x02331AE0*//*0x02331AE0*/ + 0x68) = *(uint *)(DAT_02321cc8 + 0x68) | 2;

    *(undefined4 *)(DAT_02321ccc/*0x023308E0*/ + 0x2c) = 4;

  }

  return;

}





/* startup_fade_out @ 0x02320880 */



undefined4 startup_fade_out(void)



{

  short sVar1;

  int *piVar2;

  int iVar3;

  uint uVar4;

  undefined4 result;

  

  result = 0;

  sysinfo = (int *)boot_info_get();

  logo_anim_update(DAT_02321d94/*0x02330960*/);

  iVar3 = *(int *)(DAT_02321d98/*0x023312E0*//*0x023312E0*/ + 8) + 1;

  *(int *)(DAT_02321d98 + 8) = iVar3;

  if (iVar3 < 0x10) {

    sVar1 = _s32_div_f(iVar3 * 0x10,0xf);

    *DAT_02321d9c/*REG_SUB_BLDALPHA*/ = 0x10U - sVar1 | sVar1 << 8;

    iVar3 = DAT_02321da0/*0x02331AE0*//*0x02331AE0*/;

    if (*(int *)(DAT_02321d98 + 8) == 0xf) {

      uVar4 = *(uint *)(DAT_02321da0 + 0x68) & 0xfffffffe;

      *(uint *)(DAT_02321da0 + 0x68) = uVar4;

      *(uint *)(iVar3 + 0x68) = uVar4 & DAT_02321da4;

    }

  }

  else {

    iVar3 = *piVar2;

    if ((iVar3 << 0x1a < 0) || (iVar3 << 0x19 < 0)) {

      snd_restart_capture();

      result = 4;

    }

    else if (iVar3 << 0x17 < 0) {

      snd_restart_capture();

      result = 1;

    }

    else {

      snd_restart_capture();

      *DAT_02321da8/*REG_SUB_DISPCNT*//*REG_SUB_DISPCNT*/ = *DAT_02321da8 & DAT_02321dac | DAT_02321db0;

      G2x_SetBlendAlpha_(DAT_02321db4/*REG_SUB_BLDCNT*/,2,0x20,0,0x10);

      top_start();

      iVar3 = DAT_02321da0;

      uVar4 = *(uint *)(DAT_02321da0 + 0x68);

      *(uint *)(DAT_02321da0 + 0x68) = uVar4 | 8;

      *(uint *)(iVar3 + 0x68) = uVar4 | 0xc;

      *(undefined4 *)(DAT_02321d98 + 8) = 0;

      *(undefined4 *)(DAT_02321db8/*0x023308E0*/ + 0x2c) = 3;

    }

  }

  return result;

}





/* startup_wait @ 0x0232096C */



void startup_wait(void)



{

  uint uVar1;

  undefined4 uVar2;

  int *piVar3;

  int extraout_r1;

  int iVar4;

  

  *(int *)(DAT_02321edc/*0x023312E0*//*0x023312E0*/ + 8) = *(int *)(DAT_02321edc + 8) + 1;

  logo_anim_update(DAT_02321ee0/*0x02330960*//*0x02330960*/);

  if (*(int *)(DAT_02321ee4/*0x02331AE0*//*0x02331AE0*/ + 0x68) << 0x17 < 0) {

    iVar4 = *(int *)(DAT_02321edc + 8) + -0x5a;

    _s32_div_f(iVar4,0x1e);

    uVar1 = _s32_div_f(iVar4,0x1e);

    if ((uVar1 & 1) == 0) {

      iVar4 = (0x1e - extraout_r1) * 0x1f;

      uVar2 = _s32_div_f(iVar4);

      *(undefined4 *)(DAT_02321ee4 + 0x5c) = uVar2;

      uVar2 = _s32_div_f(extraout_r1 * 0x14 + iVar4,0x1e);

      *(undefined4 *)(DAT_02321ee4 + 0x60) = uVar2;

    }

    else {

      uVar2 = _s32_div_f(extraout_r1 * 0x1f,0x1e);

      *(undefined4 *)(DAT_02321ee4 + 0x5c) = uVar2;

      uVar2 = _s32_div_f(extraout_r1 * 0xb + 600);

      *(undefined4 *)(DAT_02321ee4 + 0x60) = uVar2;

    }

  }

  if (*(int *)(DAT_02321edc + 8) == 0x5a) {

    *(uint *)(DAT_02321ee4 + 0x68) = *(uint *)(DAT_02321ee4 + 0x68) | DAT_02321ee8;

  }

  if (0x5a < *(int *)(DAT_02321edc + 8)) {

    iVar4 = input_key_held(DAT_02321eec);

    if ((((iVar4 == 0) && (iVar4 = input_is_touching(), iVar4 == 0)) &&

        (*(int *)(DAT_02321edc + 8) <= DAT_02321ef0)) &&

       ((sysinfo = (int *)boot_info_get(), -1 < *piVar3 << 0x17 &&

        (sysinfo = (int *)boot_info_get(), -1 < *piVar3 << 0x19)))) {

      return;

    }

    if (((*(int *)(DAT_02321edc + 8) <= DAT_02321ef0) &&

        (sysinfo = (int *)boot_info_get(), -1 < *piVar3 << 0x17)) &&

       (sysinfo = (int *)boot_info_get(), -1 < *piVar3 << 0x19)) {

      snd_play_se(0x31);

    }

    logo_anim_start_fade(DAT_02321ee0);

    *(undefined4 *)(DAT_02321edc + 8) = 0;

    *(undefined4 *)(DAT_02321ef4/*0x023308E0*/ + 0x2c) = 2;

  }

  return;

}





/* startup_fade_in @ 0x02320AA8 */



void startup_fade_in(void)



{

  ushort uVar1;

  

  *(int *)(DAT_02321f38/*0x023312E0*//*0x023312E0*/ + 8) = *(int *)(DAT_02321f38 + 8) + 1;

  logo_anim_update(DAT_02321f3c/*0x02330960*/);

  if (*(int *)(DAT_02321f38 + 8) < 0x10) {

    uVar1 = _s32_div_f(*(int *)(DAT_02321f38 + 8) << 4,0xf);

    *DAT_02321f40/*REG_SUB_BLDALPHA*/ = uVar1 | (0x10 - uVar1) * 0x100;

  }

  else {

    *(undefined4 *)(DAT_02321f38 + 8) = 0;

    *(undefined4 *)(DAT_02321f44/*0x023308E0*/ + 0x2c) = 1;

  }

  return;

}





/* menu_draw @ 0x02320AF8 */



void menu_draw(void)



{

  undefined4 uVar1;

  int iVar2;

  undefined4 uVar3;

  undefined4 uVar4;

  undefined4 uVar5;

  undefined4 uVar6;

  int i;

  uint uVar8;

  undefined4 *puVar9;

  short *psVar10;

  code *UNRECOVERED_JUMPTABLE;

  undefined4 uVar11;

  int local_44;

  uint local_20;

  undefined2 local_1c;

  

  uVar1 = obj_get_sub_mgr();

  bar_draw();

  popup_draw();

  if (*(int *)(DAT_023221e0/*0x02331260*/ + 0x54) << 0x1e < 0) {

    label_draw(DAT_023221e4/*0x023312B8*/,0,0,0,1);

    obj_draw_cell_origin(uVar1,DAT_023221e8/*RUNTIME_0x023C0ED8*//*RUNTIME_0x023C0ED8*/,DAT_023221ec/*0x023A4DEC*/,0);

  }

  if ((*(uint *)(DAT_023221f0/*0x02331AE0*//*0x02331AE0*/ + 0x68) & 1) != 0) {

    obj_draw_all_cells_mode(uVar1,DAT_023221f4/*RUNTIME_0x023D381C*/,*(undefined4 *)(DAT_023221f8/*0x023312E0*//*0x023312E0*/ + 0x14),1);

  }

  if (*(int *)(DAT_023221f0 + 0x68) << 0x16 < 0) {

    logo_anim_draw(DAT_023221fc/*0x02330960*/,(uint)(*(int *)(DAT_023221f0 + 0x68) << 0x1b) >> 0x1f);

  }

  if (*(int *)(DAT_023221f0 + 0x68) << 0x1e < 0) {

    i = 0;

    do {

      puVar9 = (undefined4 *)(DAT_02322200/*0x02330924*/ + i * 0xc);

      iVar2 = _s32_div_f(puVar9[1],DAT_02322204);

      iVar2 = *(int *)(DAT_023221f8 + 0x10) + iVar2;

      if (0xf0 < iVar2) {

        iVar2 = 0xf0;

      }

      uVar3 = _s32_div_f(*puVar9,DAT_02322204);

      obj_draw_cell_mode(uVar1,DAT_023221e8,DAT_02322208/*0x023A4D44*//*0x023A4D44*/,puVar9[2],uVar3,iVar2,1);

      i = i + 1;

    } while (i < 4);

    local_44 = 0;

    uVar3 = DAT_0232220c/*0x0232FE98*//*0x0232FE98*/[1];

    uVar4 = DAT_0232220c[2];

    uVar5 = *DAT_0232220c;

    do {

      psVar10 = (short *)(DAT_02322210/*0x023307E0*//*0x023307E0*/ + local_44 * 0x3c);

      i = (int)psVar10[1] + *(int *)(DAT_023221f8 + 0x10);

      if (0x80 < i) {

        i = 0x80;

      }

      uVar8 = (uint)(local_44 != *(int *)(DAT_023221f8 + 4));

      if (-1 < *(int *)(psVar10 + 4)) {

        label_draw(psVar10 + 8,(int)*psVar10,i,1,uVar8);

      }

      iVar2 = menu_touch_state(DAT_02322214/*0x02330914*//*0x02330914*/,*(undefined4 *)(psVar10 + 6));

      uVar11 = uVar3;

      if (((iVar2 != 0) && (iVar2 != 1)) && (uVar11 = uVar4, iVar2 != 2)) {

        uVar11 = uVar5;

      }

      if (local_44 == 4) {

        if (*(int *)(DAT_023221f0 + 0x68) << 0x1b < 0) {

          local_20 = ((int)*psVar10 + 0x28U & DAT_02322218) << 0x10 |

                     i + 0x4fU & 0xff | uVar8 << 10 | DAT_0232221c;

          local_1c = (undefined2)DAT_02322220;

          obj_append_oam(uVar1,&local_20,0);

        }

        else {

          uVar11 = 4;

          obj_draw_cell_all(uVar1,DAT_023221e8,DAT_02322208,4,(int)*psVar10,i,4,uVar8,1,4);

        }

      }

      else if (local_44 == 1) {

        uVar6 = uVar5;

        if ((-1 < *(int *)(DAT_023221f0 + 0x68) << 0x1a) &&

           (uVar11 = 4, -1 < *(int *)(DAT_023221f0 + 0x68) << 0x19)) {

          uVar6 = 4;

        }

        obj_draw_cell_all(uVar1,DAT_023221e8,DAT_02322208,5,(int)*psVar10,i,uVar6,uVar8,1,uVar11);

      }

      else if ((local_44 == 3) && (*(int *)(DAT_023221f0 + 0x58) == 0)) {

        obj_draw_cell_all(uVar1,DAT_023221e8,DAT_02322208,0xd,(int)*psVar10,i,uVar11,uVar8,1);

      }

      obj_draw_cell_all(uVar1,DAT_023221e8,DAT_02322208,*(undefined4 *)(psVar10 + 2),(int)*psVar10,i,

                   uVar11,uVar8,1);

      local_44 = local_44 + 1;

    } while (local_44 < 5);

    i = *(int *)(DAT_023221f8 + 0x10);

    if (0x2f < i) {

      i = 0x30;

    }

    obj_draw_cell_all(uVar1,DAT_023221e8,DAT_02322208,8,0,i,1,1,1);

    obj_draw_cell_all(uVar1,DAT_023221e8,DAT_02322208,7,0,i,

                 *(undefined4 *)

                  (DAT_02322224/*0x0232FE90*//*0x0232FE90*/ + ((*(int *)(DAT_023221f0 + 0x68) << 0x18) >> 0x1f) * -4),1,1);

  }

                    /* WARNING: Could not recover jumptable at 0x023221de. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* menu_draw_part_1A8 @ 0x02320CA0 */



/* WARNING: Instruction at (ram,0x023220f2) overlaps instruction at (ram,0x023220f0)

    */



void menu_draw_part_1A8(int param_1)



{

  int iVar1;

  int unaff_r4;

  int unaff_r5;

  int unaff_r6;

  undefined4 unaff_r7;

  undefined4 in_lr;

  undefined4 in_cr6;

  undefined4 in_cr7;

  int iStack00000000;

  int iStack00000004;

  undefined4 uStack00000008;

  int iStack0000000c;

  undefined4 uStack00000010;

  undefined4 in_stack_00000014;

  undefined4 in_stack_00000018;

  undefined4 in_stack_0000001c;

  undefined4 in_stack_00000020;

  int in_stack_00000024;

  int in_stack_00000028;

  undefined4 in_stack_0000002c;

  int in_stack_00000030;

  int in_stack_00000034;

  int in_stack_00000038;

  int in_stack_0000003c;

  int in_stack_00000040;

  int in_stack_00000044;

  uint in_stack_00000048;

  undefined2 in_stack_0000004c;

  code *UNRECOVERED_JUMPTABLE;

  

  coprocessor_moveto(0,5,1,in_lr,in_cr7,in_cr6);

  do {

    iStack00000004 = unaff_r6;

    iStack0000000c = unaff_r4;

    if (param_1 == 1) {

      uStack00000008 = in_stack_00000020;

      if ((-1 < *(int *)(DAT_023221f0 + 0x68) << 0x1a) &&

         (in_stack_00000014 = 4, -1 < *(int *)(DAT_023221f0 + 0x68) << 0x19)) {

        uStack00000008 = 4;

      }

      iStack00000000 = (int)*(short *)(unaff_r5 + in_stack_0000003c);

      uStack00000010 = 1;

      obj_draw_cell_all(unaff_r7,DAT_023221e8,DAT_02322208,5);

    }

    else if ((param_1 == 3) && (*(int *)(DAT_023221f0 + 0x58) == 0)) {

      iStack00000000 = (int)*(short *)(unaff_r5 + in_stack_00000040);

      uStack00000008 = in_stack_00000014;

      uStack00000010 = 1;

      obj_draw_cell_all(unaff_r7,DAT_023221e8,DAT_02322208,0xd);

    }

    while( true ) {

      iStack00000000 = (int)*(short *)(unaff_r5 + in_stack_00000044);

      uStack00000008 = in_stack_00000014;

      uStack00000010 = 1;

      iStack00000004 = unaff_r6;

      iStack0000000c = unaff_r4;

      obj_draw_cell_all(unaff_r7,DAT_023221e8,DAT_02322208,*(undefined4 *)(unaff_r5 + 4));

      param_1 = in_stack_00000024 + 1;

      if (4 < param_1) {

        iVar1 = *(int *)(DAT_023221f8 + 0x10);

        if (0x2f < iVar1) {

          iVar1 = 0x30;

        }

        iStack00000000 = 0;

        uStack00000008 = 1;

        iStack0000000c = 1;

        uStack00000010 = 1;

        iStack00000004 = iVar1;

        obj_draw_cell_all(unaff_r7,DAT_023221e8,DAT_02322208,8);

        iStack00000000 = 0;

        uStack00000008 =

             *(undefined4 *)(DAT_02322224 + ((*(int *)(DAT_023221f0 + 0x68) << 0x18) >> 0x1f) * -4);

        iStack0000000c = 1;

        uStack00000010 = 1;

        iStack00000004 = iVar1;

        obj_draw_cell_all(unaff_r7,DAT_023221e8,DAT_02322208,7);

                    /* WARNING: Could not recover jumptable at 0x023221de. Too many branches */

                    /* WARNING: Treating indirect jump as call */

        (*UNRECOVERED_JUMPTABLE)();

        return;

      }

      unaff_r5 = DAT_02322210 + param_1 * 0x3c;

      unaff_r6 = (int)*(short *)(unaff_r5 + 2) + *(int *)(DAT_023221f8 + 0x10);

      if (0x80 < unaff_r6) {

        unaff_r6 = 0x80;

      }

      unaff_r4 = 1;

      if (param_1 == *(int *)(DAT_023221f8 + 4)) {

        unaff_r4 = in_stack_00000028;

      }

      if (-1 < *(int *)(unaff_r5 + 8)) {

        iStack00000000 = unaff_r4;

        label_draw(unaff_r5 + 0x10,(int)*(short *)(unaff_r5 + in_stack_00000030),unaff_r6,1);

      }

      iVar1 = menu_touch_state(DAT_02322214,*(undefined4 *)(unaff_r5 + 0xc));

      if ((iVar1 == 0) || (iVar1 == 1)) {

        in_stack_00000014 = in_stack_00000018;

      }

      else if (iVar1 == 2) {

        in_stack_00000014 = in_stack_0000001c;

      }

      else {

        in_stack_00000014 = in_stack_00000020;

      }

      in_stack_00000024 = param_1;

      if (param_1 != 4) break;

      if (*(int *)(DAT_023221f0 + 0x68) << 0x1b < 0) {

        in_stack_00000048 =

             ((int)*(short *)(unaff_r5 + in_stack_00000034) + 0x28U & DAT_02322218) << 0x10 |

             unaff_r6 + 0x4fU & 0xff | unaff_r4 << 10 | DAT_0232221c;

        in_stack_0000004c = (undefined2)DAT_02322220;

        obj_append_oam(unaff_r7,&stack0x00000048,in_stack_0000002c);

      }

      else {

        in_stack_00000014 = 4;

        iStack00000000 = (int)*(short *)(unaff_r5 + in_stack_00000038);

        uStack00000008 = 4;

        uStack00000010 = 1;

        iStack00000004 = unaff_r6;

        iStack0000000c = unaff_r4;

        obj_draw_cell_all(unaff_r7,DAT_023221e8,DAT_02322208,4);

      }

    }

  } while( true );

}





/* menu_init @ 0x02320DD8 */



void menu_init(void)



{

  ushort lang_flags;

  ushort *reg_ptr;

  uint uVar3;

  undefined4 ctx;

  undefined4 ctx;

  undefined4 base;

  undefined4 uVar7;

  undefined4 uVar8;

  int *piVar9;

  undefined4 uVar10;

  undefined4 uVar11;

  int iVar12;

  uint uVar13;

  undefined4 *puVar14;

  undefined4 *puVar15;

  int iVar16;

  int ctx;

  int i;

  undefined1 auStack_128 [4];

  uint local_124;

  uint local_120;

  undefined1 auStack_118 [260];

  

  input_init();

  input_update();

  MIi_CpuClearFast(0,DAT_023225fc/*0x023307E0*//*0x023307E0*/,DAT_02322600);

  menu_touch_reset(DAT_02322604/*0x02330914*/);

  ctx = DAT_02322608/*0x0232FF00*/;

  iVar16 = DAT_023225fc;

  i = 0;

  do {

    puVar15 = (undefined4 *)(ctx + i * 0x10);

    puVar14 = (undefined4 *)(iVar16 + i * 0x3c);

    uVar11 = puVar15[1];

    *puVar14 = *puVar15;

    puVar14[1] = uVar11;

    uVar11 = puVar15[3];

    puVar14[2] = puVar15[2];

    puVar14[3] = uVar11;

    i = i + 1;

  } while (i < 5);

  *(undefined4 *)(DAT_0232260c/*0x023308E0*//*0x023308E0*/ + 0x30) = 5;

  *(undefined4 *)(DAT_02322610/*0x023312E0*/ + 4) = 0xffffffff;

  iVar16 = DAT_02322614/*0x02331AE0*//*0x02331AE0*/;

  *(undefined4 *)(DAT_02322614 + 0x5c) = 0x1f;

  *(undefined4 *)(iVar16 + 0x60) = 0x1f;

  lang_flags = *DAT_02322618/*FW_LANG_FLAGS*/;

  *(uint *)(iVar16 + 0x58) = lang_flags & 7;

  msg_set_language(lang_flags & 7,iVar16,puVar14 + 4,puVar15 + 4);

  rtc_get_date(auStack_128);

  if ((local_124 == *DAT_0232261c/*FW_BDAY_MONTH*//*FW_BDAY_MONTH*/) && (local_120 == DAT_0232261c[1])) {

    iVar16 = 1;

  }

  else {

    iVar16 = 0;

  }

  *(uint *)(DAT_02322614 + 0x68) = *(uint *)(DAT_02322614 + 0x68) & DAT_02322620 | iVar16 << 10;

  GX_DispOff();

  *DAT_02322624/*REG_SUB_DISPCNT*//*REG_SUB_DISPCNT*/ = *DAT_02322624 & DAT_02322628;

  MIi_CpuClearFast(0xc0,DAT_0232262c/*OAM_SUB*/,DAT_02322630);

  MIi_CpuClearFast(0,DAT_02322634/*BG_PAL_SUB*/,DAT_02322630);

  gx_set_bank_bg(1);

  gx_set_bank_obj(2);

  GX_SetGraphicsMode(1,0,0);

  reg_ptr = DAT_02322638/*REG_BG1CNT*/;

  *DAT_02322638 = *DAT_02322638 & 0x43 | 8;

  *reg_ptr = *reg_ptr & 0xfffc;

  *DAT_0232263c/*REG_BG1HOFS*/ = 0;

  *DAT_02322640/*REG_DISPCNT*//*REG_DISPCNT*/ = *DAT_02322640 & DAT_02322644 | DAT_02322648;

  iVar16 = DAT_0232264c/*0x023AFFA0*/ - DAT_02322650/*0x023AE3A0*//*0x023AE3A0*/;

  GX_LoadBG1Char(DAT_02322650,0,iVar16);

  i = DAT_02322654/*0x023BBD20*/ - DAT_02322658/*0x023BBB20*//*0x023BBB20*/;

  GX_LoadBGPltt(DAT_02322658,0,i);

  GX_LoadBG1Scr(DAT_0232265c/*0x023B7B20*//*0x023B7B20*/,0,DAT_02322660/*0x023B8320*/ - DAT_0232265c);

  GX_LoadOBJPltt(DAT_02322664/*0x023BCB20*//*0x023BCB20*/,0,DAT_02322668/*0x023BCD20*/ - DAT_02322664);

  GX_LoadBGPltt(DAT_0232266c/*0x02330030*/,0,2);

  gx_set_bank_sub_bg(4);

  gx_set_bank_sub_obj(8);

  GXS_SetGraphicsMode(0);

  reg_ptr = DAT_02322670/*REG_SUB_BG0CNT*//*REG_SUB_BG0CNT*/;

  *DAT_02322670 = *DAT_02322670 & 0x43 | (ushort)DAT_02322674;

  *reg_ptr = *reg_ptr & 0xfffc;

  *reg_ptr = *reg_ptr & 0xffbf;

  *DAT_02322678/*REG_SUB_BG0HOFS*/ = 0;

  reg_ptr = DAT_0232267c/*REG_SUB_BG1CNT*/;

  *DAT_0232267c = *DAT_0232267c & 0x43 | (ushort)DAT_02322680;

  *reg_ptr = *reg_ptr & 0xfffc | 3;

  *reg_ptr = *reg_ptr & 0xffbf;

  *DAT_02322688/*REG_SUB_BG1HOFS*/ = DAT_02322684;

  reg_ptr = DAT_0232268c/*REG_SUB_BG3CNT*/;

  *DAT_0232268c = *DAT_0232268c & 0x43 | (ushort)DAT_02322690;

  *reg_ptr = *reg_ptr & 0xfffc;

  *reg_ptr = *reg_ptr & 0xffbf;

  *DAT_02322694/*HW_0x0400101C*/ = 0;

  uVar3 = DAT_0232269c;

  uVar13 = DAT_02322698;

  *DAT_02322640 = *DAT_02322640 & DAT_02322698 | DAT_0232269c;

  *DAT_02322624 = *DAT_02322624 & uVar13 | uVar3;

  GXS_LoadBG1Char(DAT_02322650,0,iVar16);

  iVar16 = DAT_023226a0/*0x023BA320*/;

  ctx = 0;

  do {

    GXS_LoadBG1Scr(iVar16 + ctx * 0x80,ctx * 0x40,0x40);

    GXS_LoadBG1Scr(iVar16 + (ctx * 2 + 1) * 0x40,ctx * 0x40 + DAT_023226a4,0x40);

    ctx = ctx + 1;

  } while (ctx < 0x20);

  popup_init_bg();

  MIi_CpuCopy32(DAT_023226a8/*0x023B6B20*//*0x023B6B20*/,DAT_023226ac/*VRAM_OBJ_SUB*/,DAT_023226b0/*0x023B7320*/ - DAT_023226a8);

  MIi_CpuCopy32(DAT_023226b4/*0x023B9B20*//*0x023B9B20*/,DAT_023226b8/*VRAM_0x06203000*/,DAT_023226bc/*0x023BA320*/ - DAT_023226b4);

  MIi_CpuCopy32(DAT_023226c0/*0x023B9320*//*0x023B9320*/,DAT_023226c4/*VRAM_0x06203800*/,DAT_023226c8/*0x023B9B20*/ - DAT_023226c0);

  MIi_CpuCopy32(DAT_023226cc/*0x023B7320*//*0x023B7320*/,DAT_023226d0/*VRAM_0x06204800*/,DAT_023226d4/*0x023B7B20*/ - DAT_023226cc);

  obj_get_sub_mgr();

  obj_reset_mgr();

  uVar11 = obj_get_sub_mgr();

  obj_load_cell_chars(uVar11,DAT_023226d8/*RUNTIME_0x023C0ED8*//*RUNTIME_0x023C0ED8*/);

  uVar11 = obj_get_sub_mgr();

  obj_load_cell_chars(uVar11,DAT_023226dc/*RUNTIME_0x023D381C*//*RUNTIME_0x023D381C*/);

  uVar11 = obj_get_main_mgr();

  obj_load_cell_chars(uVar11,DAT_023226e0/*RUNTIME_0x023D3970*/);

  bar_setup(0x25,0x29,6);

  popup_reset();

  uVar11 = label_get_sub_list();

  iVar16 = cell_data_chr_size(DAT_023226d8);

  ctx = cell_data_chr_size(DAT_023226dc);

  label_list_init(uVar11,iVar16 + ctx);

  bar_init_labels(uVar11);

  popup_init_labels(uVar11);

  iVar16 = DAT_023225fc;

  ctx = 0;

  do {

    iVar12 = iVar16 + ctx * 0x3c;

    if (-1 < *(int *)(iVar12 + 8)) {

      label_add_text(uVar11,iVar12 + 0x10,DAT_023226e4/*0x023A584C*//*0x023A584C*/);

    }

    ctx = ctx + 1;

  } while (ctx < 5);

  uVar13 = *(uint *)(DAT_02322614 + 0x68) & 0xffffffef | (uint)((*DAT_023226e8 & 2) != 0) << 4;

  *(uint *)(DAT_02322614 + 0x68) = uVar13;

  if ((int)(uVar13 << 0x1b) < 0) {

    __clear(auStack_118,DAT_023226ec);

    card_get_banner(DAT_023226f0/*0x023312F8*/);

    GXS_LoadOBJ(DAT_023226f4/*0x02331318*/,DAT_023226f8,DAT_023226fc);

    banner_get_title(auStack_118);

    label_set_string(DAT_0232260c,auStack_118);

    logo_obj_load();

  }

  else {

    label_set_text(DAT_0232260c,DAT_023226e4,0x2d);

    *(undefined2 *)(DAT_0232260c + 0x16) = 4;

  }

  uVar13 = *(uint *)(DAT_02322614 + 0x68) & 0xffffffdf | (uint)((*DAT_023226e8 & 1) != 0) << 5;

  *(uint *)(DAT_02322614 + 0x68) = uVar13;

  if ((int)(uVar13 << 0x1a) < 0) {

    label_set_text(DAT_02322700/*0x0233082C*//*0x0233082C*/,DAT_023226e4,0x2f);

  }

  else {

    uVar13 = CTRDG_IsExisting();

    uVar13 = *(uint *)(DAT_02322614 + 0x68) & 0xffffffbf | (uVar13 & 1) << 6;

    *(uint *)(DAT_02322614 + 0x68) = uVar13;

    if ((int)(uVar13 << 0x19) < 0) {

      label_set_text(DAT_02322700,DAT_023226e4,0x31);

    }

    else {

      label_set_text(DAT_02322700,DAT_023226e4,0x30);

      *(undefined2 *)(DAT_02322704/*0x02330820*/ + 0x22) = 4;

    }

  }

  label_add_text(uVar11,DAT_02322708/*0x023312B8*/,DAT_0232270c/*0x023A5924*/,0x61);

  sysinfo = (int *)boot_info_get();

  uVar8 = DAT_02322860/*0x023A6E64*/;

  uVar7 = DAT_02322858/*0x023A685C*/;

  base = DAT_02322850/*0x023A6548*/;

  ctx = DAT_02322848/*0x023A627C*/;

  ctx = DAT_02322840/*0x023A717C*/;

  uVar11 = DAT_02322834/*0x023A6B7C*/;

  if (*piVar9 << 0x17 < 0) {

    *(uint *)(DAT_02322614 + 0x68) = *(uint *)(DAT_02322614 + 0x68) | DAT_023226fc;

    *DAT_02322624 = *DAT_02322624 & DAT_02322644 | DAT_02322648;

    GXS_LoadOBJPltt(DAT_02322710/*0x023BC320*//*0x023BC320*/,0,DAT_02322714/*0x023BC520*/ - DAT_02322710);

    GXS_LoadBGPltt(DAT_02322658,0,i);

    GXS_LoadBGPltt(DAT_02322718/*0x02330034*/,0,2);

    *(undefined4 *)(DAT_0232282c/*0x023308E0*//*0x023308E0*/ + 0x2c) = 1;

  }

  else {

    uVar10 = 0;

    switch(*(undefined4 *)(DAT_02322830/*0x02331AE0*//*0x02331AE0*/ + 0x58)) {

    case 0:

      *(undefined4 *)(DAT_0232283c/*0x023312E0*//*0x023312E0*/ + 0x14) = DAT_02322838/*0x023A574C*/;

      uVar10 = uVar11;

      break;

    case 1:

      *(undefined4 *)(DAT_0232283c + 0x14) = DAT_02322844/*0x023A576C*/;

      uVar10 = ctx;

      break;

    case 2:

      *(undefined4 *)(DAT_0232283c + 0x14) = DAT_0232284c/*0x023A571C*/;

      uVar10 = ctx;

      break;

    case 3:

      *(undefined4 *)(DAT_0232283c + 0x14) = DAT_02322854/*0x023A572C*/;

      uVar10 = base;

      break;

    case 4:

      *(undefined4 *)(DAT_0232283c + 0x14) = DAT_0232285c/*0x023A573C*/;

      uVar10 = uVar7;

      break;

    case 5:

      *(undefined4 *)(DAT_0232283c + 0x14) = DAT_02322864/*0x023A575C*/;

      uVar10 = uVar8;

    }

    bg_draw_text_page(uVar10,1);

    iVar16 = DAT_02322830;

    uVar13 = *(uint *)(DAT_02322830 + 0x68) & 0xfffffffe | 1;

    *(uint *)(DAT_02322830 + 0x68) = uVar13;

    *(uint *)(iVar16 + 0x68) = uVar13 | DAT_02322868;

    *(undefined4 *)(DAT_0232282c + 0x2c) = 0;

    iVar16 = DAT_0232286c/*0x023BCB20*/ - DAT_02322870/*0x023BC920*//*0x023BC920*/;

    GXS_LoadOBJPltt(DAT_02322870,0,iVar16);

    GXS_LoadBGPltt(DAT_02322870,0,iVar16);

    GXS_LoadBGPltt(DAT_02322874/*0x02330038*/,0,2);

    *DAT_02322878/*REG_SUB_DISPCNT*//*REG_SUB_DISPCNT*/ = *DAT_02322878 & DAT_0232287c | DAT_02322880;

    G2x_SetBlendAlpha_(DAT_02322884/*REG_SUB_BLDCNT*/,1,0x20,0,0x10);

  }

  menu_init_cursor(DAT_02322888/*0x023307E0*/);

  logo_anim_load(DAT_0232288c/*0x02330960*/);

  mode_init(DAT_02322890/*0x0233127C*/,0x12,8);

  power_set_lid_callback(DAT_02322894/*0x02321515*/);

  OS_SetIrqFunction(1,DAT_02322898/*0x02321559*/);

  OS_EnableIrqMask(1);

  GX_VBlankIntr(1);

  GX_DispOn();

  *DAT_02322878 = *DAT_02322878 | DAT_0232289c;

  return;

}





/* startup_play_jingle @ 0x02321450 */



void startup_play_jingle(void)



{

  int *piVar1;

  

  sysinfo = (int *)boot_info_get();

  if ((*piVar1 << 0x17 < 0) || (-1 < *(int *)(DAT_023228d4/*0x02331AE0*/ + 0x68) << 0x15)) {

    snd_play_se(1);

  }

  else {

    snd_play_se(2);

  }

  return;

}





/* banner_get_title @ 0x02321488 */



void banner_get_title(int param_1)



{

  int iVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  int iVar5;

  

  iVar1 = DAT_02322960;

  iVar3 = *(int *)(DAT_02322944/*0x02331AE0*/ + 0x58);

  iVar5 = i;

  if (*(short *)(DAT_02322948/*0x02331318*//*0x02331318*/ + i * 0x100 + DAT_0232294c) == 0) {

    ctx = DAT_02322950/*0x0232FEB0*/;

    if ((i != 0) && (ctx = DAT_02322958/*0x0232FEA4*/, i == 1)) {

      ctx = DAT_02322954/*0x0232FEBC*/;

    }

    j = 0;

    while ((iVar5 = i, j < 6 &&

           (iVar5 = (int)*(short *)(ctx + j * 2),

           *(short *)(DAT_02322948 + iVar5 * 0x100 + DAT_0232294c) == 0))) {

      j = j + 1;

    }

  }

  i = 0;

  iVar5 = DAT_0232295c/*0x023307E0*/ + iVar5 * 0x100;

  do {

    *(undefined2 *)(param_1 + i * 2) = *(undefined2 *)(iVar5 + i * 2 + iVar1);

    i = i + 1;

  } while (i < 0x80);

  *(undefined2 *)(param_1 + i * 2) = 0;

  return;

}





/* menu_lid_opened @ 0x02321514 */



void menu_lid_opened(void)



{

  int *piVar1;

  uint *puVar2;

  

  *(undefined4 *)(DAT_023229a0/*0x02331260*/ + 0x20) = 0;

  sysinfo = (int *)boot_info_get();

  if (*piVar1 << 0x16 < 0) {

    sysinfo = (int *)boot_info_get();

    if (-1 < *piVar1 << 0x15) {

      backlight_on();

    }

    puVar2 = (uint *)boot_info_get();

    *puVar2 = *puVar2 | DAT_023229a4;

  }

  return;

}





/* menu_vblank @ 0x02321558 */



void menu_vblank(void)



{

  byte theme;

  undefined4 uVar2;

  uint uVar3;

  int iVar4;

  uint uVar5;

  

  *(uint *)(DAT_02322a80 + DAT_02322a84) = *(uint *)(DAT_02322a80 + DAT_02322a84) | 1;

  if (*(int *)(DAT_02322a88/*0x02331AE0*//*0x02331AE0*/ + 0x68) << 0x1c < 0) {

    theme = *DAT_02322a8c/*FW_FAV_COLOR*/;

    GXS_LoadOBJPltt(DAT_02322a90/*0x023BC320*//*0x023BC320*/,0,DAT_02322a94/*0x023BC520*/ - DAT_02322a90);

    GXS_LoadOBJPltt(DAT_02322a98/*0x02331518*/,DAT_02322a9c,0x20);

    GXS_LoadBGPltt(DAT_02322aa0/*0x023BBB20*//*0x023BBB20*/,0,DAT_02322aa4/*0x023BBD20*/ - DAT_02322aa0);

    GXS_LoadBGPltt(DAT_02322aa8/*0x0233003C*/,0,2);

    iVar4 = DAT_02322aac/*0x023BC720*/ + (theme & 0xf) * 0x20;

    GXS_LoadBGPltt(iVar4,DAT_02322ab0,0x20);

    GXS_LoadOBJPltt(iVar4,DAT_02322ab0,0x20);

    *(uint *)(DAT_02322a88 + 0x68) = *(uint *)(DAT_02322a88 + 0x68) & 0xfffffff7;

  }

  if ((*(uint *)(DAT_02322a88 + 0x68) & 1) != 0) {

    uVar3 = *(uint *)(DAT_02322a88 + 0x60);

    uVar5 = *(uint *)(DAT_02322a88 + 0x5c);

    *(uint *)(DAT_02322a88 + 100) =

         (uVar5 << 10 | uVar5 | uVar5 << 5) << 0x10 | (uVar3 << 10 | uVar3 | uVar3 << 5) & 0xffff;

    ctx = DAT_02322ab4/*0x02331B44*//*0x02331B44*/;

    DC_StoreRange(DAT_02322ab4,4);

    GXS_LoadBGPltt(ctx,0xe,4);

  }

  if ((*(int *)(DAT_02322a88 + 0x68) << 0x1d < 0) && (-1 < *(int *)(DAT_02322a88 + 0x68) << 0x14)) {

    top_vblank();

  }

  obj_vblank_transfer();

  return;

}





/* menu_move_cursor @ 0x02321668 */



void menu_move_cursor(int param_1)



{

  int iVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  undefined4 uVar5;

  int iVar6;

  int iVar7;

  

  iVar6 = param_1 + DAT_02322c70;

  iVar7 = *(int *)(iVar6 + 0x30);

  iVar1 = input_key_triggered(0x40);

  iVar2 = input_key_triggered(0x80);

  iVar3 = input_key_triggered(0x20);

  iVar4 = input_key_triggered(0x10);

  switch(iVar7) {

  case 0:

    if (i == 0) {

      if (iVar4 == 0) {

        if (iVar3 != 0) {

          *(undefined4 *)(iVar6 + 0x30) = 6;

        }

      }

      else {

        *(undefined4 *)(iVar6 + 0x30) = 5;

      }

    }

    else if (*(int *)(param_1 + DAT_02322c74) << 0x1a < 0) {

      *(undefined4 *)(iVar6 + 0x30) = 1;

    }

    else if (*(int *)(iVar6 + 0x34) == 3) {

      *(undefined4 *)(iVar6 + 0x30) = 3;

    }

    else {

      *(undefined4 *)(iVar6 + 0x30) = 2;

    }

    break;

  case 1:

    if (i == 0) {

      if (iVar2 == 0) {

        if (iVar3 == 0) {

          if (iVar4 != 0) {

            *(undefined4 *)(iVar6 + 0x34) = 2;

          }

        }

        else {

          *(undefined4 *)(iVar6 + 0x34) = 3;

        }

      }

      else {

        *(undefined4 *)(iVar6 + 0x30) = 0;

      }

    }

    else if (*(int *)(iVar6 + 0x34) == 3) {

      *(undefined4 *)(iVar6 + 0x30) = 3;

    }

    else {

      *(undefined4 *)(iVar6 + 0x30) = 2;

    }

    break;

  case 2:

  case 3:

    if ((i == 0) || (-1 < *(int *)(param_1 + DAT_02322c74) << 0x1b)) {

      if (iVar2 == 0) {

        if ((iVar4 == 0) || (iVar7 != 3)) {

          if ((iVar3 != 0) && (iVar7 == 2)) {

            *(undefined4 *)(iVar6 + 0x30) = 3;

            *(undefined4 *)(iVar6 + 0x34) = 3;

          }

        }

        else {

          *(undefined4 *)(iVar6 + 0x30) = 2;

          *(undefined4 *)(iVar6 + 0x34) = 2;

        }

      }

      else if (*(int *)(param_1 + DAT_02322c74) << 0x1a < 0) {

        *(undefined4 *)(iVar6 + 0x30) = 1;

      }

      else {

        *(undefined4 *)(iVar6 + 0x30) = 0;

      }

    }

    else {

      *(undefined4 *)(iVar6 + 0x30) = 4;

    }

    break;

  case 4:

    if (iVar2 == 0) {

      if (iVar3 == 0) {

        if (iVar4 != 0) {

          *(undefined4 *)(iVar6 + 0x34) = 2;

        }

      }

      else {

        *(undefined4 *)(iVar6 + 0x34) = 3;

      }

    }

    else if (*(int *)(iVar6 + 0x34) == 3) {

      *(undefined4 *)(iVar6 + 0x30) = 3;

    }

    else {

      *(undefined4 *)(iVar6 + 0x30) = 2;

    }

    break;

  case 5:

    if (iVar3 != 0) {

      *(undefined4 *)(iVar6 + 0x30) = 0;

    }

    break;

  case 6:

    if (iVar4 != 0) {

      *(undefined4 *)(iVar6 + 0x30) = 0;

    }

  }

  if (iVar7 != *(int *)(iVar6 + 0x30)) {

    snd_play_se(0x1d);

  }

  i = 0;

  do {

    iVar3 = i * 0xc;

    iVar2 = DAT_02322c78/*0x0232FF50*/ + *(int *)(iVar6 + 0x30) * 0x20;

    uVar5 = _s32_div_f(*(int *)(iVar6 + iVar3) * 8 + *(int *)(iVar2 + i * 8) * 2 +

                         DAT_02322c7c,10);

    *(undefined4 *)(iVar6 + iVar3) = uVar5;

    uVar5 = _s32_div_f(*(int *)(iVar6 + iVar3 + 4) * 8 + *(int *)(iVar2 + i * 8 + 4) * 2 +

                         DAT_02322c7c,10);

    *(undefined4 *)(iVar6 + iVar3 + 4) = uVar5;

    i = i + 1;

  } while (i < 4);

  return;

}





/* menu_init_cursor @ 0x02321830 */



void menu_init_cursor(int param_1)



{

  int i;

  int ctx;

  int iVar3;

  int iVar4;

  

  param_1 = param_1 + DAT_02322cec;

  if (*(int *)(DAT_02322cf0/*0x02331AE0*//*0x02331AE0*/ + 0x68) << 0x1b < 0) {

    *(undefined4 *)(param_1 + 0x30) = 4;

  }

  else if (*(int *)(DAT_02322cf0 + 0x68) << 0x1a < 0) {

    *(undefined4 *)(param_1 + 0x30) = 1;

  }

  else {

    *(undefined4 *)(param_1 + 0x30) = 3;

  }

  *(undefined4 *)(param_1 + 0x34) = 3;

  ctx = DAT_02322cf8/*0x0232FF50*/;

  ctx = DAT_02322cf4/*0x0232FEC8*/;

  i = 0;

  do {

    iVar3 = param_1 + i * 0xc;

    *(undefined4 *)(iVar3 + 8) = *(undefined4 *)(ctx + i * 4);

    *(undefined4 *)(param_1 + i * 0xc) =

         *(undefined4 *)(i * 8 + ctx + *(int *)(param_1 + 0x30) * 0x20);

    *(undefined4 *)(iVar3 + 4) =

         *(undefined4 *)(i * 8 + ctx + *(int *)(param_1 + 0x30) * 0x20 + 4);

    i = i + 1;

  } while (i < 4);

  return;

}





/* logo_anim_start_fade @ 0x023218AC */



void logo_anim_start_fade(int param_1)



{

  *(undefined4 *)(param_1 + 8) = 1;

  G2x_SetBlendAlpha_(DAT_02322d1c/*REG_BLDCNT*/,0x10,0x20,0x10,0);

  return;

}





/* logo_anim_update @ 0x023218D0 */



void logo_anim_update(int *param_1)



{

  short sVar1;

  int i;

  

  i = 0;

  do {

    logo_anim_interpolate(param_1 + i * 0x1d + 3,*param_1);

    i = i + 1;

  } while (i < 0x14);

  if (*param_1 < 0x78) {

    *param_1 = *param_1 + 1;

  }

  if (*param_1 == 0x1d) {

    startup_play_jingle();

  }

  if (param_1[2] != 0) {

    param_1[1] = param_1[1] + 1;

    if (param_1[1] < 0x10) {

      sVar1 = _s32_div_f(param_1[1] << 4,0xf);

      *DAT_02322d84/*REG_BLDALPHA*/ = 0x10U - sVar1 | sVar1 << 8;

    }

  }

  return;

}





/* logo_anim_load @ 0x02321938 */



void logo_anim_load(undefined4 *param_1)



{

  int iVar1;

  uint uVar2;

  int local_2c;

  uint local_28;

  byte local_1c;

  byte local_1b;

  short sStack_1a;

  short sStack_18;

  byte local_16;

  byte local_15;

  

  iVar1 = 0;

  local_2c = 0;

  local_28 = 0;

  do {

    param_1[local_2c * 0x1d + 0x1f] = (uint)*(ushort *)(DAT_02322e2c/*0x023AE1F8*//*0x023AE1F8*/ + iVar1);

    iVar1 = iVar1 + 2;

    for (uVar2 = local_28; uVar2 < (uint)param_1[local_2c * 0x1d + 0x1f]; uVar2 = uVar2 + 1) {

      MIi_CpuCopy16(DAT_02322e2c + iVar1,&local_1c,8);

      iVar1 = iVar1 + 8;

      param_1[local_2c * 0x1d + uVar2 * 6 + 3] = (uint)local_1c;

      param_1[local_2c * 0x1d + uVar2 * 6 + 8] = (int)((uint)local_1b << 0xc) >> 4;

      param_1[local_2c * 0x1d + uVar2 * 6 + 4] = (int)sStack_1a << 0xc;

      param_1[local_2c * 0x1d + uVar2 * 6 + 5] = (int)sStack_18 << 0xc;

      param_1[local_2c * 0x1d + uVar2 * 6 + 6] = (uint)local_16 << 0xc;

      param_1[local_2c * 0x1d + uVar2 * 6 + 7] = (int)((uint)local_15 << 0xc) >> 4;

    }

    param_1[local_2c * 0x1d + 0x1b] = 0;

    param_1[local_2c * 0x1d + 0x1c] = 0;

    param_1[local_2c * 0x1d + 0x1d] = 0;

    param_1[local_2c * 0x1d + 0x1e] = 0;

    local_2c = local_2c + 1;

  } while (local_2c < 0x14);

  *param_1 = 0;

  param_1[1] = 0;

  param_1[2] = 0;

  return;

}





/* logo_anim_draw @ 0x023219E0 */



void logo_anim_draw(int param_1,int param_2)



{

  int iVar1;

  undefined4 uVar2;

  int iVar3;

  int iVar4;

  int i;

  int iVar6;

  int local_1c;

  

  i = 0;

  local_1c = 0;

  do {

    iVar6 = param_1 + 0xc + i * 0x74;

    iVar3 = *(int *)(iVar6 + 0x68) >> 0xc;

    iVar4 = local_1c;

    if ((-1 < iVar3) && (iVar4 = iVar3, 0xe < iVar3)) {

      iVar4 = 0xe;

    }

    if ((*(int *)(iVar6 + 0x70) != 0) && (iVar4 != 0)) {

      iVar3 = FX_DivS32(*(int *)(iVar6 + 0x60) + DAT_02322ef8,DAT_02322efc);

      iVar1 = FX_DivS32(*(int *)(iVar6 + 100) + DAT_02322ef8,DAT_02322efc);

      if (i < 0xc) {

        iVar6 = (int)*(short *)(DAT_02322f00/*0x0232FED8*//*0x0232FED8*/ + i * 2);

        if (iVar6 == 0xb) {

          if (param_2 != 0) {

            logo_obj_draw(iVar3 + 0xe,iVar1 + 7,iVar4);

            uVar2 = obj_get_main_mgr();

            obj_draw_cell_pltt(uVar2,DAT_02322f04/*RUNTIME_0x023D3970*//*RUNTIME_0x023D3970*/,DAT_02322f08/*0x023A54FC*//*0x023A54FC*/,0xb,iVar3,iVar1,iVar4);

          }

        }

        else {

          uVar2 = obj_get_main_mgr();

          obj_draw_cell_pltt(uVar2,DAT_02322f04,DAT_02322f08,iVar6,iVar3,iVar1,iVar4);

        }

      }

      else {

        uVar2 = FX_Inv(*(undefined4 *)(iVar6 + 0x6c));

        logo_anim_draw_scaled((int)*(short *)(DAT_02322f00 + i * 2),iVar3,iVar1,iVar4,uVar2);

      }

    }

    i = i + 1;

  } while (i < 0x14);

  return;

}





/* logo_anim_draw_scaled @ 0x02321ABC */



void logo_anim_draw_scaled(int param_1,int param_2,int param_3,int param_4,int param_5)



{

  uint *puVar1;

  byte *pbVar2;

  int iVar3;

  uint uVar4;

  undefined4 uVar5;

  int iVar6;

  int i;

  uint local_30;

  ushort local_2c;

  int local_28 [5];

  

  i = DAT_02322fe8/*0x023A54FC*/ + 8;

  iVar6 = i + param_1 * 8;

  puVar1 = (uint *)cell_data_get_oams(DAT_02322fec/*RUNTIME_0x023D3970*//*RUNTIME_0x023D3970*/,*(undefined4 *)(iVar6 + 4),param_3,param_4,param_2,

                                param_3,param_4);

  pbVar2 = (byte *)cell_data_get_cell(DAT_02322fec,*(undefined4 *)(iVar6 + 4));

  iVar3 = cell_data_oam_count(DAT_02322fec,*(undefined4 *)(iVar6 + 4));

  i = coord_align_x(*(undefined2 *)(i + param_1 * 8),*pbVar2);

  param_2 = param_2 + i;

  i = coord_align_y(*(undefined2 *)(iVar6 + 2),pbVar2[1]);

  param_3 = param_3 + i;

  if (param_5 != 0) {

    local_28[3] = param_5;

    local_28[0] = param_5;

    local_28[2] = 0;

    local_28[1] = 0;

    for (i = 0; i < iVar3; i = i + 1) {

      uVar4 = *puVar1;

      local_30 = ((param_2 + ((uVar4 << 7) >> 0x17)) - (uint)(*pbVar2 >> 1) & DAT_02322ff0) << 0x10

                 | ((uVar4 << 0x10) >> 0x1e) << 0xe | uVar4 & 0xc0000000 |

                   (param_3 + (uint)(byte)*puVar1) - (uint)(pbVar2[1] >> 1) & 0xff | DAT_02322ff4;

      local_2c = (ushort)(param_4 << 0xc) | (ushort)puVar1[2];

      uVar5 = obj_get_main_mgr();

      obj_append_oam(uVar5,&local_30,local_28);

      puVar1 = puVar1 + 3;

    }

  }

  return;

}





/* logo_anim_interpolate @ 0x02321BA8 */



void logo_anim_interpolate(int param_1,uint param_2)



{

  undefined4 uVar1;

  int iVar2;

  uint uVar3;

  int iVar4;

  uint i;

  undefined4 *puVar6;

  undefined4 *puVar7;

  undefined4 local_18;

  

  puVar7 = (undefined4 *)0x0;

  puVar6 = (undefined4 *)0x0;

  uVar3 = *(uint *)(param_1 + 0x70);

  for (i = 0; i < uVar3; i = i + 1) {

    if (*(uint *)(param_1 + i * 0x18) <= param_2) {

      puVar7 = (undefined4 *)(param_1 + i * 0x18);

    }

  }

  while (uVar3 = uVar3 - 1, -1 < (int)uVar3) {

    if (param_2 < *(uint *)(param_1 + uVar3 * 0x18)) {

      puVar6 = (undefined4 *)(param_1 + uVar3 * 0x18);

    }

  }

  if (puVar7 == (undefined4 *)0x0) {

    i = 0;

    do {

      iVar2 = param_1 + i * 4;

      *(undefined4 *)(iVar2 + 0x60) = *(undefined4 *)(iVar2 + 4);

      i = i + 1;

    } while (i < 4);

  }

  else if (puVar6 == (undefined4 *)0x0) {

    i = 0;

    do {

      *(undefined4 *)(param_1 + i * 4 + 0x60) =

           *(undefined4 *)(i * 4 + param_1 + *(int *)(param_1 + 0x70) * 0x18 + -0x14);

      i = i + 1;

    } while (i < 4);

  }

  else {

    i = 0;

    local_18 = 0;

    do {

      uVar1 = local_18;

      if (i != 2) {

        uVar1 = puVar7[5];

      }

      uVar1 = anim_ease(param_2,*puVar7,puVar7[i + 1],uVar1,*puVar6,puVar6[i + 1]);

      *(undefined4 *)(param_1 + i * 4 + 0x60) = uVar1;

      i = i + 1;

    } while (i < 4);

  }

  return;

}





/* anim_ease @ 0x02321C64 */



void anim_ease(int param_1,int param_2,int param_3,undefined4 param_4,int param_5,int param_6)



{

  int iVar1;

  int iVar2;

  int iVar3;

  undefined4 uVar4;

  code *UNRECOVERED_JUMPTABLE;

  

  iVar1 = _s32_div_f((param_1 - param_2) * 0x1000,param_5 - param_2);

  iVar2 = DAT_02323108 - iVar1;

  iVar3 = FX_MulFunc(iVar2,param_3);

  uVar4 = FX_MulFunc(iVar2,iVar1 + DAT_02323108);

  uVar4 = FX_MulFunc(uVar4,param_4);

  iVar2 = FX_MulFunc(uVar4,param_6 - param_3);

  iVar1 = FX_MulFunc(iVar1,param_6);

                    /* WARNING: Could not recover jumptable at 0x02323104. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)(iVar3 + iVar2 + iVar1);

  return;

}





/* anim_ease_part_4 @ 0x02321C68 */



void anim_ease_part_4(int param_1,int param_2,int param_3,undefined4 param_4)



{

  int iVar1;

  int iVar2;

  int iVar3;

  undefined4 uVar4;

  code *UNRECOVERED_JUMPTABLE;

  int in_stack_00000018;

  int in_stack_0000001c;

  

  iVar1 = _s32_div_f((param_1 - param_2) * 0x1000,in_stack_00000018 - param_2);

  iVar2 = DAT_02323108 - iVar1;

  iVar3 = FX_MulFunc(iVar2,param_3);

  uVar4 = FX_MulFunc(iVar2,iVar1 + DAT_02323108);

  uVar4 = FX_MulFunc(uVar4,param_4);

  iVar2 = FX_MulFunc(uVar4,in_stack_0000001c - param_3);

  iVar1 = FX_MulFunc(iVar1,in_stack_0000001c);

                    /* WARNING: Could not recover jumptable at 0x02323104. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)(iVar3 + iVar2 + iVar1);

  return;

}





/* menu_touch_state @ 0x02321CBC */



void menu_touch_state(void)



{

                    /* WARNING: Could not recover jumptable at 0x0232310e. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02323110/*0x023242F5*/)();

  return;

}





/* menu_touch_pressed @ 0x02321CC4 */



void menu_touch_pressed(void)



{

                    /* WARNING: Could not recover jumptable at 0x02323116. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02323118/*0x02324305*/)();

  return;

}





/* menu_touch_clicked @ 0x02321CCC */



void menu_touch_clicked(void)



{

                    /* WARNING: Could not recover jumptable at 0x0232311e. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02323120/*0x02324319*/)();

  return;

}





/* menu_touch_update @ 0x02321CD4 */



void menu_touch_update(int param_1)



{

  int iVar1;

  

  touch_update(param_1,DAT_0232315c/*0x023A4848*/);

  iVar1 = bar_button_pushed(0);

  if (iVar1 == 0) {

    iVar1 = bar_button_pushed(1);

    if (iVar1 == 0) {

      *(undefined4 *)(param_1 + 0xc) = 0xffffffff;

    }

    else {

      *(undefined4 *)(param_1 + 0xc) = 1;

    }

  }

  else {

    *(undefined4 *)(param_1 + 0xc) = 0;

  }

  return;

}





/* menu_touch_reset @ 0x02321D10 */



void menu_touch_reset(int param_1)



{

  touch_reset();

  *(undefined4 *)(param_1 + 0xc) = 0xffffffff;

  return;

}





/* top_update_fade_out @ 0x02321D24 */



void top_update_fade_out(void)



{

  short sVar1;

  int iVar2;

  uint uVar3;

  

  if ((*DAT_02323204/*0x02331B64*/ != 0) && ((*DAT_02323208/*0x02331B60*//*0x02331B60*/ == 0 || (*DAT_0232320c/*0x02331B58*//*0x02331B58*/ < 0xf)))) {

    iVar2 = *DAT_0232320c;

    *DAT_0232320c = iVar2 + 1;

    sVar1 = _s32_div_f((iVar2 + 1) * 0x10,0xf);

    *DAT_02323210/*REG_BLDALPHA*/ = 0x10U - sVar1 | sVar1 << 8;

    if ((*DAT_02323208 == 0) && (*DAT_0232320c == 0xf)) {

      ctx = *DAT_02323214/*0x02331B50*//*0x02331B50*/;

      *DAT_02323214 = ctx & 0xffffffed;

      *DAT_02323218/*REG_DISPCNT*//*REG_DISPCNT*/ = *DAT_02323218 & DAT_0232321c | (ctx & 0xffffffed) << 8;

      G2x_SetBlendAlpha_(DAT_02323220/*REG_BLDCNT*/,4,8,0x10,0);

      *DAT_0232320c = 0;

      *DAT_02323208 = 1;

    }

  }

  status_bar_draw();

  clock_draw();

  top_calendar_update();

  return;

}





/* top_start_fade_out @ 0x02321DD4 */



void top_start_fade_out(void)



{

  G2x_SetBlendAlpha_(DAT_02323244/*REG_BLDCNT*/,0x12,0x1c,0x10,0);

  *DAT_02323248/*0x02331B64*/ = 1;

  return;

}





/* top_init @ 0x02321DFC */



void top_init(void)



{

  *DAT_02323284/*0x02331B5C*/ = 1;

  *DAT_02323288/*0x02331B54*/ = 0;

  top_init_bg();

  status_bar_setup();

  top_calendar_init();

  clock_init_hands();

  user_list_init();

  alarm_view_init(DAT_0232328c/*0x02331B68*/);

  *(undefined4 *)(DAT_02323290/*0x02331C24*/ + 8) = 0;

  return;

}





/* top_get_scroll @ 0x02321E44 */



int top_get_scroll(void)



{

  ushort uVar1;

  int iVar2;

  

  uVar1 = *(ushort *)(DAT_023232d8/*0x02330068*/ + *DAT_023232d4/*0x02331C24*//*0x02331C24*/ * 0xe);

  if (uVar1 == 0) {

    result = 0;

  }

  else if (uVar1 < 2) {

    result = _s32_div_f((int)*(short *)((int)DAT_023232d4 + 6) << 6,0xf);

    if (result + -0x30 < 1) {

      result = 0;

    }

    else {

      result = -(result + -0x30);

    }

  }

  else {

    result = -0x10;

  }

  return result;

}





/* top_show_banner @ 0x02321E8C */



void top_show_banner(int param_1)



{

  undefined1 auStack_130 [96];

  undefined2 local_d0;

  undefined1 auStack_ce [192];

  undefined2 local_e;

  

  if (param_1 == 0) {

    user_list_hide();

  }

  else {

    wcsncpy(auStack_130,param_1 + DAT_02323350,0x30);

    local_d0 = 0;

    wcsncpy(auStack_ce,param_1 + DAT_02323354,0x60);

    local_e = 0;

    page_go(0x11);

    label_set_string(DAT_02323358/*0x02331C5C*/,auStack_130);

    label_set_string(DAT_0232335c/*0x02331CE0*/,auStack_ce);

    GX_LoadOBJ(param_1 + 0x20,DAT_02323360,DAT_02323364);

    GX_LoadOBJPltt(param_1,DAT_02323368,0x20);

    user_list_show(param_1);

  }

  return;

}





/* top_init_bg @ 0x02321F1C */



void top_init_bg(void)



{

  byte theme;

  ushort *reg_ptr;

  ushort *puVar3;

  ushort *puVar4;

  ushort *puVar5;

  undefined2 *ctx;

  int iVar7;

  undefined4 uVar8;

  int iVar9;

  int iVar10;

  

  theme = *DAT_023234c0/*FW_FAV_COLOR*/;

  *DAT_023234c4/*0x02331B50*/ = 0x1f;

  *DAT_023234c8/*REG_DISPCNT*//*REG_DISPCNT*/ = *DAT_023234c8 & DAT_023234cc | DAT_023234d0;

  G2x_SetBlendBrightness_(DAT_023234d4/*REG_BLDCNT*/,0x1f,0x10);

  reg_ptr = DAT_023234d8/*REG_BG0CNT*//*REG_BG0CNT*/;

  *DAT_023234d8 = *DAT_023234d8 & 0x43 | 0x10;

  puVar3 = DAT_023234dc/*REG_BG1CNT*/;

  *DAT_023234dc = *DAT_023234dc & 0x43 | (ushort)DAT_023234e0;

  puVar4 = DAT_023234e4/*REG_BG2CNT*//*REG_BG2CNT*/;

  *DAT_023234e4 = *DAT_023234e4 & 0x43 | (ushort)DAT_023234e8;

  puVar5 = DAT_023234ec/*REG_BG3CNT*/;

  *DAT_023234ec = *DAT_023234ec & 0x43 | (ushort)DAT_023234f0;

  *reg_ptr = *reg_ptr & 0xfffc;

  *puVar3 = *puVar3 & 0xfffc;

  *puVar4 = *puVar4 & 0xfffc | 3;

  *puVar5 = *puVar5 & 0xfffc | 3;

  *DAT_023234f4/*REG_BG0HOFS*/ = 0;

  *DAT_023234f8/*REG_BG1HOFS*/ = 0;

  *DAT_023234fc/*REG_BG2HOFS*/ = 0;

  *DAT_02323500/*HW_0x0400001C*/ = 0;

  iVar7 = G2_GetBG1ScrPtr();

  j = 0;

  do {

    i = 0;

    do {

      *(ushort *)(iVar7 + j * 0x40 + i * 2) =

           (short)i + (short)j * 0x20 | (ushort)DAT_02323504;

      i = i + 1;

    } while (i < 0x20);

    j = j + 1;

  } while (j < 0x18);

  uVar8 = G2_GetBG1CharPtr();

  MIi_CpuClear32(0,uVar8,DAT_02323508);

  GX_LoadBG2Char(DAT_0232350c/*0x023AE3A0*//*0x023AE3A0*/,0,DAT_02323510/*0x023AFFA0*/ - DAT_0232350c);

  GX_LoadBGPltt(DAT_02323514/*0x023BBB20*//*0x023BBB20*/,0,DAT_02323518/*0x023BBD20*/ - DAT_02323514);

  ctx = DAT_0232351c/*0x02331B4C*//*0x02331B4C*/;

  *DAT_0232351c = 0;

  DC_StoreRange(ctx,2);

  GX_LoadBGPltt(DAT_0232351c,0,2);

  j = DAT_02323520/*0x023BC720*/ + (theme & 0xf) * 0x20;

  GX_LoadBGPltt(j,DAT_02323524,0x20);

  GX_LoadBG2Scr(DAT_02323528/*0x023B8320*//*0x023B8320*/,0,DAT_0232352c/*0x023B8B20*/ - DAT_02323528);

  GX_LoadBG3Scr(DAT_02323530/*0x023B6B20*//*0x023B6B20*/,0,DAT_02323534/*0x023B7320*/ - DAT_02323530);

  obj_get_main_mgr();

  obj_reset_mgr();

  uVar8 = obj_get_main_mgr();

  obj_load_cell_chars(uVar8,DAT_02323538/*RUNTIME_0x023C0ED8*/);

  uVar8 = label_get_main_list();

  iVar7 = obj_get_main_mgr();

  label_list_init(uVar8,*(undefined4 *)(iVar7 + DAT_0232353c));

  GX_LoadOBJPltt(j,DAT_02323524,0x20);

  return;

}





/* page_go @ 0x023220F0 */



void page_go(int param_1)



{

  int *ctx;

  int iVar2;

  int iVar3;

  

  ctx = DAT_023235a0/*0x02331C24*//*0x02331C24*/;

  iVar2 = param_1 * 0xe;

  if ((uint)*(ushort *)(DAT_0232359c/*0x02330068*//*0x02330068*/ + iVar2) <

      (uint)*(ushort *)(DAT_0232359c + *DAT_023235a0 * 0xe)) {

    *(undefined2 *)((int)DAT_023235a0 + 6) = 0xf;

    *(undefined2 *)(ctx + 1) = 0xffff;

  }

  else {

    iVar3 = (*(ushort *)(DAT_0232359c + iVar2) - 1) * 0x2c;

    label_set_text(DAT_023235a4/*0x02331C30*/ + iVar3,DAT_023235a8/*0x023A5ED4*//*0x023A5ED4*/,*(undefined2 *)(DAT_023235ac/*0x0233006A*/ + iVar2));

    label_set_text(DAT_023235b0/*0x02331CB4*/ + i,DAT_023235a8,*(undefined2 *)(DAT_023235b4/*0x0233006C*/ + iVar2));

    ctx = DAT_023235a0;

    *DAT_023235a0 = param_1;

    *(undefined2 *)((int)ctx + 6) = 0;

    *(undefined2 *)(ctx + 1) = 1;

  }

  return;

}





/* page_refresh_labels @ 0x02322168 */



void page_refresh_labels(void)



{

  int ctx;

  int iVar2;

  int i;

  

  ctx = DAT_02323608/*0x02330068*/;

  for (i = 0; i < (int)(uint)*(ushort *)(ctx + *DAT_02323618/*0x02331C24*//*0x02331C24*/ * 0xe); i = i + 1) {

    iVar2 = ctx + (uint)*(ushort *)(ctx + *DAT_02323618 * 0xe + i * 2 + 6) * 0xe;

    label_set_text(DAT_0232360c/*0x02331C30*/ + i * 0x2c,DAT_02323610/*0x023A5ED4*//*0x023A5ED4*/,*(undefined2 *)(iVar2 + 2));

    label_set_text(DAT_02323614/*0x02331CB4*/ + i * 0x2c,DAT_02323610,*(undefined2 *)(iVar2 + 4));

  }

  return;

}





/* page_update @ 0x023221CC */



void page_update(void)



{

  uint *puVar1;

  uint *puVar2;

  undefined4 uVar3;

  int iVar4;

  int iVar5;

  short *psVar6;

  undefined4 uVar7;

  uint uVar8;

  uint uVar9;

  int iVar10;

  undefined4 local_24;

  uint local_1c;

  undefined2 local_18;

  

  i = DAT_0232380c/*0x02331C24*//*0x02331C24*/;

  if (DAT_0232380c[2] != 0) {

    puVar1 = DAT_0232380c + 1;

    *(short *)((int)DAT_0232380c + 6) = *(short *)((int)DAT_0232380c + 6) + (short)*puVar1;

    if (((short)*puVar1 == 1) && (*(short *)((int)i + 6) == 0xf)) {

      *(undefined2 *)(i + 1) = 0;

    }

    i = DAT_0232380c;

    if (((short)DAT_0232380c[1] == -1) && (*(short *)((int)DAT_0232380c + 6) == 0)) {

      *(undefined2 *)(DAT_0232380c + 1) = 0;

      uVar9 = (uint)*(ushort *)(DAT_02323810/*0x02330068*//*0x02330068*/ + *i * 0xe);

      if (uVar9 == 1) {

        *i = 0;

      }

      else {

        *(undefined2 *)((int)i + 6) = 0xf;

        *i = (uint)*(ushort *)((uVar9 - 2) * 2 + DAT_02323814/*0x0233006E*/ + *i * 0xe);

      }

    }

    uVar3 = obj_get_main_mgr();

    for (uVar9 = (uint)*(ushort *)(DAT_02323810 + *DAT_0232380c * 0xe); 0 < (int)uVar9;

        uVar9 = uVar9 - 1) {

      iVar4 = *(ushort *)(DAT_02323810 + *DAT_0232380c * 0xe) - uVar9;

      iVar10 = iVar4 * -0x10;

      iVar5 = _s32_div_f((int)*(short *)((int)DAT_0232380c + 6) << 6,0xf);

      iVar5 = ((iVar10 + 0x40) - iVar5) * 0x10000 >> 0x10;

      if ((0 < iVar4) && (iVar10 = iVar10 + 0x10, iVar10 <= iVar5)) {

        iVar5 = iVar10;

      }

      iVar4 = user_list_get_scroll();

      iVar5 = iVar5 - iVar4;

      iVar10 = iVar5 * 0x10000 >> 0x10;

      iVar4 = (uVar9 - 1) * 0x2c;

      label_draw(DAT_02323818/*0x02331C30*/ + iVar4,0,iVar10,0,1);

      label_draw(DAT_0232381c/*0x02331CB4*/ + iVar4,0,iVar10,0,1);

      uVar8 = (uint)*(ushort *)((uVar9 - 1) * 2 + DAT_02323810 + *DAT_0232380c * 0xe + 6);

      if (uVar8 == 0x11) {

        psVar6 = (short *)rect_table_get(DAT_02323820/*0x023A4928*/,0);

        uVar7 = func_0x023689d8();

        switch(uVar7) {

        case 0:

          local_24 = 0x13;

          break;

        case 1:

          local_24 = 0x14;

          break;

        case 2:

          local_24 = 0x15;

          break;

        case 3:

          local_24 = 0x16;

        }

        uVar7 = obj_get_main_mgr();

        obj_draw_cell(uVar7,DAT_02323824/*RUNTIME_0x023C0ED8*//*RUNTIME_0x023C0ED8*/,DAT_02323828/*0x023A4FCC*//*0x023A4FCC*/,local_24,0,iVar5);

        local_1c = (((int)*psVar6 << 0x14) >> 0x14 & DAT_0232382c) << 0x10 |

                   (((int)psVar6[1] << 0x14) >> 0x14) + iVar5 & 0xffU | DAT_02323830;

        local_18 = (undefined2)DAT_02323834;

        uVar7 = obj_get_main_mgr();

        obj_append_oam(uVar7,&local_1c,0);

      }

      else {

        iVar4 = (int)*(short *)(DAT_02323810 + uVar8 * 0xe + 0xc);

        if (iVar4 == -1) {

          obj_draw_cell(uVar3,DAT_02323824,DAT_02323828,uVar8 - 1,0,iVar5);

        }

        else {

          obj_draw_cell_pltt(uVar3,DAT_02323824,DAT_02323828,uVar8 - 1,0,iVar5,iVar4);

        }

      }

      obj_draw_cell(uVar3,DAT_02323824,DAT_02323828,0x10,0,iVar5);

    }

  }

  return;

}





/* page_init @ 0x023223E8 */



void page_init(void)



{

  undefined4 *ctx;

  int ctx;

  int iVar3;

  undefined4 uVar4;

  int iVar5;

  

  ctx = DAT_02323880/*0x02331C24*//*0x02331C24*/;

  DAT_02323880[2] = 1;

  i = 0;

  *j = 0;

  *(undefined2 *)(j + 1) = 0;

  *(undefined2 *)((int)j + 6) = 0;

  ctx = DAT_02323888/*0x02331CB4*/;

  ctx = DAT_02323884/*0x02331C30*/;

  do {

    uVar4 = label_get_main_list();

    label_add_text(uVar4,ctx + i * 0x2c,DAT_0232388c/*0x023A5ED4*//*0x023A5ED4*/,0x95);

    uVar4 = label_get_main_list();

    label_add_text(uVar4,ctx + i * 0x2c,DAT_0232388c,0x7f);

    i = i + 1;

  } while (i < 3);

  return;

}





/* alarm_view_brightness @ 0x02322440 */



int alarm_view_brightness(void)



{

  switch(*DAT_023238e0/*0x02331B68*/) {

  case 0:

    return 0;

  case 1:

    return -*(int *)(DAT_023238e4/*0x02331BE8*//*0x02331BE8*/ + 0x38);

  case 2:

    return *(int *)(DAT_023238e4 + 0x38) + -0x10;

  case 3:

    return 0;

  case 4:

    return -*(int *)(DAT_023238e4 + 0x38);

  case 5:

    return *(int *)(DAT_023238e4 + 0x38) + -0x10;

  default:

    return 0;

  }

}





/* alarm_view_is_shown @ 0x02322498 */



undefined4 alarm_view_is_shown(void)



{

  switch(*DAT_02323918/*0x02331B68*/) {

  case 0:

  case 1:

  case 5:

    return 0;

  case 2:

  case 3:

  case 4:

    return 1;

  default:

    return 0;

  }

}





/* alarm_view_apply_planes @ 0x023224CC */



void alarm_view_apply_planes(undefined4 *param_1)



{

  undefined4 uVar1;

  

  switch(*param_1) {

  case 0:

  case 1:

  case 5:

    *DAT_02323980/*REG_DISPCNT*//*REG_DISPCNT*/ = *DAT_02323980 & DAT_02323984 | *DAT_0232398c/*0x02331B50*/ << 8;

    break;

  case 2:

  case 3:

  case 4:

    *DAT_02323980 = *DAT_02323980 & DAT_02323984 | DAT_02323988;

  }

  if (*DAT_02323990/*0x02331B54*/ == 0x10) {

    uVar1 = alarm_view_brightness();

    G2x_SetBlendBrightness_(DAT_02323994/*REG_BLDCNT*/,0x1f,uVar1);

  }

  return;

}





/* alarm_view_update @ 0x02322548 */



void alarm_view_update(int *param_1)



{

  undefined1 alarm_hour;

  int iVar2;

  undefined4 uVar3;

  int iVar4;

  int iVar5;

  int iVar6;

  int extraout_r1;

  int extraout_r1_00;

  int extraout_r1_01;

  int extraout_r1_02;

  int iVar7;

  undefined4 local_34;

  undefined4 local_30;

  undefined1 auStack_28 [20];

  

  if (param_1[0x2e] < 0x10) {

    if ((*param_1 != 0) && (*param_1 != 3)) {

      param_1[0x2e] = param_1[0x2e] + 1;

    }

    if (param_1[0x2e] == 0x10) {

      param_1[0x2e] = 0;

      *param_1 = *param_1 + 1;

      if (*param_1 == 6) {

        *param_1 = 0;

      }

    }

  }

  iVar2 = alarm_view_is_shown();

  if (iVar2 != 0) {

    alarm_format_countdown(auStack_28,param_1[1]);

    label_set_string(param_1 + 0x23,auStack_28);

    if (param_1[1] == 0) {

      uVar3 = msg_get(0x9c);

      label_set_string(param_1 + 0x18,uVar3);

    }

    else {

      uVar3 = msg_get(0x9d);

      label_set_string(param_1 + 0x18,uVar3);

    }

    rtc_get_time(&local_34);

    iVar2 = _u32_div_f(local_34,10);

    _u32_div_f(local_34,10);

    iVar4 = _u32_div_f(local_30,10);

    _u32_div_f(local_30,10);

    alarm_hour = *DAT_02323bdc/*FW_ALARM_HOUR*//*FW+0x52*/;

    iVar5 = _s32_div_f(alarm_hour,10);

    _s32_div_f(alarm_hour,10);

    alarm_hour = DAT_02323bdc[1];

    iVar6 = _s32_div_f(alarm_hour,10);

    _s32_div_f(alarm_hour,10);

    i = 0;

    do {

      label_draw(param_1 + i * 0xb + 2,0,0,0,1);

      i = i + 1;

    } while (i < 2);

    label_draw(param_1 + 0x18,0,0,0,1);

    label_draw(param_1 + 0x23,0,0,0,1);

    uVar3 = obj_get_main_mgr();

    obj_draw_cell(uVar3,DAT_02323be0/*RUNTIME_0x023C0ED8*//*RUNTIME_0x023C0ED8*/,DAT_02323be4/*0x023A55E4*//*0x023A55E4*/,*(undefined4 *)(DAT_02323be8/*0x02330040*//*0x02330040*/ + iVar2 * 4),0x3e,

                     0x20);

    uVar3 = obj_get_main_mgr();

    obj_draw_cell(uVar3,DAT_02323be0,DAT_02323be4,*(undefined4 *)(DAT_02323be8 + extraout_r1 * 4)

                     ,0x5d,0x20);

    uVar3 = obj_get_main_mgr();

    obj_draw_cell(uVar3,DAT_02323be0,DAT_02323be4,0,0x74,0x20);

    uVar3 = obj_get_main_mgr();

    obj_draw_cell(uVar3,DAT_02323be0,DAT_02323be4,*(undefined4 *)(DAT_02323be8 + iVar4 * 4),0x8b,

                     0x20);

    uVar3 = obj_get_main_mgr();

    obj_draw_cell(uVar3,DAT_02323be0,DAT_02323be4,

                     *(undefined4 *)(DAT_02323be8 + extraout_r1_00 * 4),0xaa,0x20);

    uVar3 = obj_get_main_mgr();

    obj_draw_cell(uVar3,DAT_02323be0,DAT_02323be4,*(undefined4 *)(DAT_02323be8 + iVar5 * 4),0x3e,

                     0x6e);

    uVar3 = obj_get_main_mgr();

    obj_draw_cell(uVar3,DAT_02323be0,DAT_02323be4,

                     *(undefined4 *)(DAT_02323be8 + extraout_r1_01 * 4),0x5d,0x6e);

    uVar3 = obj_get_main_mgr();

    obj_draw_cell(uVar3,DAT_02323be0,DAT_02323be4,0,0x74,0x6e);

    uVar3 = obj_get_main_mgr();

    obj_draw_cell(uVar3,DAT_02323be0,DAT_02323be4,*(undefined4 *)(DAT_02323be8 + iVar6 * 4),0x8b,

                     0x6e);

    uVar3 = obj_get_main_mgr();

    obj_draw_cell(uVar3,DAT_02323be0,DAT_02323be4,

                     *(undefined4 *)(DAT_02323be8 + extraout_r1_02 * 4),0xaa,0x6e);

  }

  return;

}





/* alarm_format_countdown @ 0x0232279C */



void alarm_format_countdown(undefined4 param_1,int param_2)



{

  uint uVar1;

  int iVar2;

  int iVar3;

  undefined2 *puVar4;

  int alarm_hour;

  uint uVar6;

  int local_20;

  int local_1c;

  int local_18;

  

  rtc_get_time(&local_20);

  uVar1 = local_18 + (local_1c + local_20 * 0x3c) * 0x3c;

  alarm_hour = (uint)DAT_02323c84/*FW_ALARM_HOUR*//*FW+0x52*/[1] + (uint)*DAT_02323c84 * 0x3c;

  uVar6 = alarm_hour * 0x3c;

  if (param_2 == 0) {

    if (uVar6 < uVar1) {

      alarm_hour = DAT_02323c88 - (uVar1 + alarm_hour * -0x3c);

    }

    else {

      alarm_hour = uVar6 - uVar1;

    }

  }

  else if (uVar6 < uVar1 || uVar6 - uVar1 == 0) {

    alarm_hour = uVar1 + alarm_hour * -0x3c;

  }

  else {

    alarm_hour = DAT_02323c88 - (uVar6 - uVar1);

  }

  iVar2 = _u32_div_f(alarm_hour,DAT_02323c8c);

  alarm_hour = alarm_hour - DAT_02323c8c * iVar2;

  iVar3 = _u32_div_f(alarm_hour,0x3c);

  puVar4 = (undefined2 *)str_put_two_digits(param_1,iVar2);

  *puVar4 = 0x3a;

  puVar4 = (undefined2 *)str_put_two_digits(puVar4 + 1,iVar3);

  *puVar4 = 0x3a;

  str_put_two_digits(puVar4 + 1,alarm_hour + iVar3 * -0x3c);

  return;

}





/* alarm_view_init @ 0x02322840 */



void alarm_view_init(undefined4 *param_1)



{

  undefined4 uVar1;

  

  uVar1 = label_get_main_list();

  *param_1 = 0;

  param_1[1] = 0;

  label_add_text(uVar1,param_1 + 2,DAT_02323d04/*0x023A6218*//*0x023A6218*/,0x9e);

  label_set_text(param_1 + 2,DAT_02323d04,0x9a);

  label_add_text(uVar1,param_1 + 0xd,DAT_02323d04,0x9e);

  label_set_text(param_1 + 0xd,DAT_02323d04,0x9f);

  label_add_text(uVar1,param_1 + 0x18,DAT_02323d04,0x9e);

  label_add_text(uVar1,param_1 + 0x23,DAT_02323d04,0x9e);

  label_set_text(param_1 + 0x23,DAT_02323d04,0x9b);

  return;

}





/* alarm_view_set_mode @ 0x023228B8 */



void alarm_view_set_mode(undefined4 param_1)



{

  *(undefined4 *)(DAT_02323d10/*0x02331B68*/ + 4) = param_1;

  return;

}





/* top_vblank @ 0x023228C4 */



void top_vblank(void)



{

  int iVar1;

  

  if (*DAT_02323d5c/*0x02331B5C*/ != 0) {

    iVar1 = top_get_scroll();

    *DAT_02323d64/*REG_BG1HOFS*/ = iVar1 * -0x10000 & DAT_02323d60;

    iVar1 = top_get_scroll();

    *DAT_02323d68/*REG_BG2HOFS*/ = iVar1 * -0x10000 & DAT_02323d60;

    iVar1 = top_get_scroll();

    *DAT_02323d6c/*HW_0x0400001C*/ = iVar1 * -0x10000 & DAT_02323d60;

    alarm_view_apply_planes(DAT_02323d70/*0x02331B68*/);

  }

  return;

}





/* top_redraw_texts @ 0x02322924 */



void top_redraw_texts(void)



{

  if (*DAT_02323d90/*0x02331B5C*/ != 0) {

    top_calendar_redraw();

    page_refresh_labels();

  }

  return;

}





/* top_update @ 0x02322944 */



void top_update(void)



{

  int iVar1;

  

  if (*DAT_02323dfc/*0x02331B5C*/ != 0) {

    if (*DAT_02323e00/*0x02331B54*//*0x02331B54*/ < 0x10) {

      iVar1 = *DAT_02323e00 + 1;

      *DAT_02323e00 = iVar1;

      iVar1 = _s32_div_f(iVar1 * 0x10,0x10);

      G2x_SetBlendBrightness_(DAT_02323e04/*REG_BLDCNT*//*REG_BLDCNT*/,0x1f,0x10 - iVar1);

      if (*DAT_02323e00 == 0x10) {

        *DAT_02323e04 = 0;

        status_bar_start();

      }

    }

    alarm_view_update(DAT_02323e08/*0x02331B68*/);

    iVar1 = alarm_view_is_shown();

    if (iVar1 == 0) {

      status_bar_draw();

      user_list_update();

      page_update();

      top_calendar_update();

      clock_draw();

    }

  }

  return;

}





/* page_get_current @ 0x023229BC */



undefined4 page_get_current(void)



{

  return *DAT_02323e14/*0x02331C24*/;

}





/* page_set @ 0x023229C8 */



void page_set(void)



{

                    /* WARNING: Could not recover jumptable at 0x02323e1a. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02323e1c/*0x023220F1*/)();

  return;

}





/* alarm_view_show @ 0x023229D0 */



void alarm_view_show(int param_1)



{

  undefined4 *ctx;

  undefined4 uVar2;

  

  ctx = DAT_02323e54/*0x02331B68*//*0x02331B68*/;

  if (param_1 == 0) {

    uVar2 = 4;

  }

  else {

    uVar2 = 1;

  }

  *DAT_02323e54 = uVar2;

  if (param_1 != 0) {

    puVar1[1] = 0;

    label_set_text(DAT_02323e58/*0x02331B70*/,DAT_02323e5c/*0x023A6218*//*0x023A6218*/,0x9a);

    label_set_text(DAT_02323e60/*0x02331B9C*/,DAT_02323e5c,0x9f);

  }

  return;

}





/* top_start @ 0x02322A1C */



void top_start(void)



{

  GX_LoadOBJPltt(DAT_02323e88/*0x023BC520*//*0x023BC520*/,0,DAT_02323e8c/*0x023BC720*/ - DAT_02323e88);

  top_init();

  return;

}





/* clock_draw @ 0x02322A40 */



void clock_draw(void)



{

  undefined4 *puVar1;

  int iVar2;

  undefined4 uVar3;

  undefined4 uVar4;

  int iVar5;

  int extraout_r1;

  int extraout_r1_00;

  uint local_50;

  undefined2 local_4c;

  undefined1 auStack_48 [16];

  undefined1 auStack_38 [16];

  undefined1 auStack_28 [16];

  undefined4 local_18;

  int local_14;

  int local_10;

  

  rtc_get_time(&local_18);

  if ((local_14 == 0) && (DAT_0232408c/*0x02331D38*//*0x02331D38*/[1] != 0)) {

    snd_play_se(0x2b);

  }

  else if ((local_10 == 0) && (DAT_0232408c[2] != 0)) {

    snd_play_se(0x29);

  }

  else if (local_10 != DAT_0232408c[2]) {

    snd_play_se(0x2a);

  }

  puVar1 = DAT_0232408c;

  *DAT_0232408c = local_18;

  puVar1[1] = local_14;

  puVar1[2] = local_10;

  iVar2 = _u32_div_f(local_14,0xc);

  _u32_div_f(local_18,0xc);

  uVar3 = obj_get_main_mgr();

  uVar4 = top_get_scroll();

  obj_draw_cell(uVar3,DAT_02324090/*RUNTIME_0x023C0ED8*/,DAT_02324094/*0x023A556C*/,0xd,0,uVar4);

  uVar3 = FX_Inv(DAT_02324098);

  uVar4 = FX_Inv(DAT_0232409c);

  MTX_Scale22_(auStack_38,uVar4,uVar3);

  MTX_Rot22_(auStack_48,(int)*(short *)(DAT_023240a0/*0x02330320*//*0x02330320*/ + local_10 * 2),

               (int)*(short *)(DAT_023240a4/*0x02330398*//*0x02330398*/ + local_10 * 2));

  MTX_Concat22(auStack_38,auStack_48,auStack_28);

  iVar5 = top_get_scroll();

  local_50 = iVar5 + 0x20U & 0xff | DAT_023240a8;

  local_4c = (undefined2)DAT_023240ac;

  uVar3 = obj_get_main_mgr();

  obj_append_oam(uVar3,&local_50,auStack_28);

  uVar3 = FX_Inv(DAT_023240b0);

  uVar4 = FX_Inv(DAT_0232409c);

  MTX_Scale22_(auStack_38,uVar4,uVar3);

  MTX_Rot22_(auStack_48,(int)*(short *)(DAT_023240a0 + local_14 * 2),

               (int)*(short *)(DAT_023240a4 + local_14 * 2));

  MTX_Concat22(auStack_38,auStack_48,auStack_28);

  iVar5 = top_get_scroll();

  local_50 = iVar5 + 0x20U & 0xff | DAT_023240a8;

  local_4c = (undefined2)DAT_023240b4;

  uVar3 = obj_get_main_mgr();

  obj_append_oam(uVar3,&local_50,auStack_28);

  uVar3 = FX_Inv(DAT_023240b8);

  uVar4 = FX_Inv(DAT_0232409c);

  MTX_Scale22_(auStack_38,uVar4,uVar3);

  iVar2 = (iVar2 + extraout_r1 * 5) * 2;

  MTX_Rot22_(auStack_48,(int)*(short *)(DAT_023240a0 + iVar2),

               (int)*(short *)(DAT_023240a4 + iVar2));

  MTX_Concat22(auStack_38,auStack_48,auStack_28);

  iVar2 = top_get_scroll();

  local_50 = iVar2 + 0x20U & 0xff | DAT_023240a8;

  local_4c = (undefined2)DAT_023240b4;

  uVar3 = obj_get_main_mgr();

  obj_append_oam(uVar3,&local_50,auStack_28);

  iVar2 = _s32_div_f(DAT_023240bc/*FW_ALARM_HOUR*//*FW+0x52*/[1],0xc);

  _s32_div_f(*DAT_023240bc,0xc);

  uVar3 = FX_Inv(DAT_023240c0);

  uVar4 = FX_Inv(DAT_0232409c);

  MTX_Scale22_(auStack_38,uVar4,uVar3);

  iVar2 = (iVar2 + extraout_r1_00 * 5) * 2;

  MTX_Rot22_(auStack_48,(int)*(short *)(DAT_023240a0 + iVar2),

               (int)*(short *)(DAT_023240a4 + iVar2));

  MTX_Concat22(auStack_38,auStack_48,auStack_28);

  iVar2 = top_get_scroll();

  local_50 = iVar2 + 0x20U & 0xff | DAT_023240a8;

  local_4c = (undefined2)DAT_023240c4;

  uVar3 = obj_get_main_mgr();

  obj_append_oam(uVar3,&local_50,auStack_28);

  return;

}





/* clock_init_hands @ 0x02322C78 */



void clock_init_hands(void)



{

  undefined1 auStack_18 [24];

  

  canvas_init(auStack_18,DAT_02324154/*VRAM_C*/ + DAT_02324158,0x40,0x40,0,0);

  canvas_draw_line(auStack_18,0x1f,0x20,0x1f,0x1c,7);

  canvas_draw_line(auStack_18,0x20,0x20,0x20,0x1c,7);

  canvas_init(auStack_18,DAT_02324154 + DAT_0232415c,0x40,0x40,0,0);

  canvas_draw_line(auStack_18,0x1f,0x20,0x1f,0x1c,8);

  canvas_draw_line(auStack_18,0x20,0x20,0x20,0x1c,8);

  rtc_get_time(DAT_02324160/*0x02331D38*/);

  return;

}





/* calendar_update @ 0x02322D14 */



void calendar_update(int *param_1)



{

  undefined4 uVar1;

  int iVar2;

  int local_1c;

  int local_18;

  int local_14;

  

  rtc_get_date(&local_1c);

  if ((local_14 == *param_1) && (local_18 == param_1[1])) {

    if (local_1c == param_1[2]) goto LAB_0232418e;

  }

  calendar_build(param_1);

LAB_0232418e:

  uVar1 = obj_get_main_mgr();

  iVar2 = top_get_scroll();

  obj_draw_cell_prio(uVar1,DAT_023241bc/*RUNTIME_0x023C0ED8*/,DAT_023241c0/*0x023A556C*/,0,(short)param_1[3],

               (uint)*(ushort *)((int)param_1 + 0xe) + iVar2,1);

  return;

}





/* calendar_set_header_rows @ 0x02322D74 */



void calendar_set_header_rows(int param_1)



{

  int iVar1;

  int iVar2;

  int iVar3;

  int i;

  int j;

  int iVar6;

  

  iVar1 = G2_GetBG2ScrPtr();

  if (param_1 == 0) {

    iVar6 = 0x11;

  }

  else {

    iVar6 = 0xf;

  }

  i = 0;

  do {

    j = 0;

    iVar3 = DAT_02324210/*0x023B8320*/ + (iVar6 + i) * 0x40;

    do {

      iVar2 = (j + 0xf) * 2;

      *(undefined2 *)(iVar1 + (i + 0x11) * 0x40 + iVar2) = *(undefined2 *)(iVar3 + iVar2);

      j = j + 1;

    } while (j < 0x10);

    i = i + 1;

  } while (iVar4 < 4);

  return;

}





/* calendar_needs_six_rows @ 0x02322DC4 */



bool calendar_needs_six_rows(int param_1,undefined4 param_2,int param_3)



{

  int iVar1;

  int iVar2;

  int extraout_r1;

  

  iVar1 = date_day_of_week(param_1 + DAT_02324254,param_2,1);

  iVar2 = date_days_in_month(param_1,param_2,0);

  _s32_div_f((iVar1 + 7) - param_3,7);

  return 0x23 < extraout_r1 + iVar2;

}





/* calendar_build @ 0x02322E08 */



/* WARNING: Restarted to delay deadcode elimination for space: stack */



void calendar_build(int *param_1)



{

  short sVar1;

  undefined4 uVar2;

  undefined2 *puVar3;

  ushort *puVar4;

  uint uVar5;

  undefined4 uVar6;

  int extraout_r1;

  int extraout_r1_00;

  int extraout_r1_01;

  int iVar7;

  undefined4 *puVar8;

  undefined4 *ctx;

  uint uVar10;

  ushort local_a8;

  ushort local_a6;

  undefined1 auStack_a4 [8];

  undefined1 auStack_9c [8];

  undefined4 local_94;

  undefined1 auStack_90 [16];

  int local_80;

  int local_7c;

  int local_78;

  undefined4 local_70 [7];

  undefined4 local_54 [7];

  undefined1 auStack_38 [36];

  

  puVar8 = local_70;

  iVar7 = 3;

  ctx = DAT_023244a8/*0x02330410*/;

  do {

    uVar2 = *ctx;

    uVar6 = ctx[1];

    ctx = ctx + 2;

    *puVar8 = uVar2;

    puVar8[1] = uVar6;

    puVar8 = puVar8 + 2;

    iVar7 = iVar7 + -1;

  } while (iVar7 != 0);

  *puVar8 = *ctx;

  puVar8 = local_54;

  iVar7 = 3;

  ctx = DAT_023244ac/*0x0233042C*/;

  do {

    uVar2 = *ctx;

    uVar6 = ctx[1];

    ctx = ctx + 2;

    *puVar8 = uVar2;

    puVar8[1] = uVar6;

    puVar8 = puVar8 + 2;

    iVar7 = iVar7 + -1;

  } while (iVar7 != 0);

  *puVar8 = *ctx;

  rtc_get_date(&local_80);

  param_1[2] = local_80;

  param_1[1] = local_7c;

  *param_1 = local_78;

  uVar2 = G2_GetBG1CharPtr();

  local_94 = 0;

  MIi_CpuClearFast(0,uVar2,DAT_023244b0);

  uVar2 = G2_GetBG1CharPtr();

  uVar6 = font_get_label();

  canvas_init(auStack_90,uVar2,DAT_023244b4,0xc0,0,uVar6);

  str_put_two_digits(auStack_a4,local_80);

  str_put_two_digits(auStack_9c,local_7c);

  switch(*DAT_023244b8/*FW_LANG_FLAGS*/ & 7) {

  default:

    wcscpy(auStack_38,DAT_023244bc/*0x02330448*/);

    break;

  case 1:

  case 2:

  case 4:

  case 5:

    wcscpy(auStack_38,DAT_023244c4/*0x02330468*/);

    break;

  case 3:

    wcscpy(auStack_38,DAT_023244c0/*0x02330458*/);

  }

  uVar2 = wcschr(auStack_38,0x59);

  wcsncpy(uVar2,auStack_a4,2);

  uVar2 = wcschr(auStack_38,0x4d);

  wcsncpy(uVar2,auStack_9c,2);

  uVar2 = text_table_get_item(DAT_023244c8/*0x023A617C*//*0x023A617C*/,0);

  text_item_draw(auStack_90,uVar2,auStack_38);

  for (i = 0; i < 7; i = i + 1) {

    puVar3 = (undefined2 *)text_table_get_item(DAT_023244c8,i + 1);

    uVar2 = font_get_alt();

    uVar6 = msg_get(local_70[i]);

    font_draw_text(uVar2,auStack_90,*puVar3,puVar3[1],(int)*(char *)(puVar3 + 2),

                 (int)*(char *)((int)puVar3 + 5),uVar6,*(undefined1 *)(puVar3 + 3));

  }

  puVar4 = (ushort *)text_table_get_item(DAT_023244c8,1);

  local_a8 = *puVar4;

  iVar7 = date_day_of_week(local_80 + DAT_023244cc,local_7c,1);

  _s32_div_f(iVar7 + 7,7);

  _s32_div_f(extraout_r1 + *param_1 + -1,7);

  *(short *)(param_1 + 3) = (short)(extraout_r1_00 << 4);

  sVar1 = _s32_div_f(extraout_r1 + *param_1 + -1,7);

  *(short *)((int)param_1 + 0xe) = sVar1 << 4;

  local_a6 = local_a8;

  for (i = 0; uVar5 = date_days_in_month(local_80,local_7c,0), i < uVar5; i = i + 1) {

    _s32_div_f(extraout_r1 + i,7);

    str_put_number(auStack_38,i + 1 & 0xffff);

    local_a8 = local_a8 & (ushort)DAT_023244d0 |

               (ushort)((uint)((extraout_r1_01 * 0x10 + 0x88) * 0x10000) >> 0x10) &

               (ushort)DAT_023244d4;

    sVar1 = _s32_div_f(extraout_r1 + i,7);

    local_a6 = local_a6 & (ushort)DAT_023244d0 | (sVar1 + 1) * 0x10 + 0x37U & (ushort)DAT_023244d4;

    uVar2 = font_get_alt();

    font_draw_text(uVar2,auStack_90,local_a8,local_a6,1,0,auStack_38,local_54[extraout_r1_01]);

  }

  iVar7 = calendar_needs_six_rows(local_80,local_7c,0);

  if (iVar7 == 0) {

    calendar_set_header_rows(0);

  }

  else {

    calendar_set_header_rows(1);

  }

  return;

}





/* top_calendar_update @ 0x02323088 */



void top_calendar_update(void)



{

                    /* WARNING: Could not recover jumptable at 0x023244dc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_023244e4/*0x02322D15*/)(DAT_023244e0/*0x02331D44*/);

  return;

}





/* top_calendar_redraw @ 0x02323098 */



void top_calendar_redraw(void)



{

                    /* WARNING: Could not recover jumptable at 0x023244ec. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_023244f4/*0x02322E09*/)(DAT_023244f0/*0x02331D44*/);

  return;

}





/* top_calendar_init @ 0x023230A8 */



void top_calendar_init(void)



{

                    /* WARNING: Could not recover jumptable at 0x023244fc. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02324504/*0x02322E09*/)(DAT_02324500/*0x02331D44*/);

  return;

}





/* status_bar_update @ 0x023230B8 */



void status_bar_update(void)



{

  int *ctx;

  int iVar2;

  undefined4 uVar3;

  int iVar4;

  int extraout_r1;

  undefined4 uVar5;

  int local_24;

  undefined1 auStack_20 [4];

  undefined2 local_1c;

  

  if (*(int *)(DAT_023246cc/*0x02331DDC*//*0x02331DDC*/ + 8) != 0) {

    if (*(int *)(DAT_023246cc + 4) < 10) {

      *(int *)(DAT_023246cc + 4) = *(int *)(DAT_023246cc + 4) + 1;

    }

    iVar2 = _s32_div_f(*(int *)(DAT_023246cc + 4) << 4,10);

    iVar2 = iVar2 + -0x10;

    time_format_now(auStack_20);

    ctx = DAT_023246d0/*0x02331D58*//*0x02331D58*/;

    iVar4 = *DAT_023246d0 + 1;

    *DAT_023246d0 = iVar4;

    if (iVar4 < 0x1e) {

      local_1c = 0x7f;

    }

    else if (iVar4 == 0x3c) {

      *ctx = 0;

    }

    label_set_string(DAT_023246d4/*0x02331D5C*//*0x02331D5C*/,auStack_20);

    date_format_today_short(auStack_20);

    label_set_string(DAT_023246d8/*0x02331D88*//*0x02331D88*/,auStack_20);

    uVar3 = obj_get_main_mgr();

    label_draw(DAT_023246d4,0,iVar2,0,1);

    label_draw(DAT_023246d8,0,iVar2,0,1);

    label_draw(DAT_023246dc/*0x02331DB4*/,0,iVar2,0,1);

    obj_draw_cell(uVar3,DAT_023246e0/*RUNTIME_0x023C0ED8*//*RUNTIME_0x023C0ED8*/,DAT_023246e4/*0x023A556C*//*0x023A556C*/,6,0,iVar2);

    obj_draw_cell(uVar3,DAT_023246e0,DAT_023246e4,7,0,iVar2);

    obj_draw_cell(uVar3,DAT_023246e0,DAT_023246e4,8,0,iVar2);

    obj_draw_cell(uVar3,DAT_023246e0,DAT_023246e4,9,0,iVar2);

    obj_draw_cell(uVar3,DAT_023246e0,DAT_023246e4,10,0,iVar2);

    iVar4 = boot_info_get();

    _u32_div_f(*(undefined4 *)(iVar4 + 4),0x14);

    if (extraout_r1 == 1) {

      iVar4 = PM_GetBattery(&local_24);

      if (iVar4 == 0) {

        if (local_24 == 0) {

          *DAT_023246e8/*0x02330478*//*0x02330478*/ = 1;

        }

        else {

          *DAT_023246e8 = 0;

        }

      }

      else {

        *DAT_023246e8 = 1;

      }

    }

    ctx = DAT_023246ec/*0x02331D54*//*0x02331D54*/;

    iVar4 = *DAT_023246ec;

    *DAT_023246ec = iVar4 + 1;

    if (iVar4 + 1 == 0x3c) {

      *ctx = 0;

    }

    if ((*DAT_023246e8 != 0) || (*DAT_023246ec < 0x1e)) {

      if (*DAT_023246e8 == 0) {

        uVar5 = 5;

      }

      else {

        uVar5 = 0xb;

      }

      obj_draw_cell(uVar3,DAT_023246e0,DAT_023246e4,uVar5,0,iVar2);

    }

    if ((int)((uint)*DAT_023246f0/*FW_LANG_FLAGS*//*FW_LANG_FLAGS*/ << 0x1c) < 0) {

      uVar5 = 0xc;

    }

    else {

      uVar5 = 2;

    }

    obj_draw_cell(uVar3,DAT_023246e0,DAT_023246e4,uVar5,0,iVar2);

    if ((int)((uint)*DAT_023246f0 << 0x19) < 0) {

      uVar5 = 3;

    }

    else {

      uVar5 = 4;

    }

    obj_draw_cell(uVar3,DAT_023246e0,DAT_023246e4,uVar5,0,iVar2);

    obj_draw_cell_pltt(uVar3,DAT_023246e0,DAT_023246e4,1,0,iVar2,0xf);

  }

  return;

}





/* status_bar_init @ 0x023232A4 */



void status_bar_init(void)



{

  int ctx;

  undefined4 uVar2;

  

  uVar2 = label_get_main_list();

  label_add_text(uVar2,DAT_02324734/*0x02331DB4*/,DAT_02324738/*0x023A617C*//*0x023A617C*/,0x81);

  uVar2 = label_get_main_list();

  label_add_text(uVar2,DAT_0232473c/*0x02331D5C*/,DAT_02324738,0x6c);

  uVar2 = label_get_main_list();

  label_add_text(uVar2,DAT_02324740/*0x02331D88*/,DAT_02324738,0x6d);

  ctx = DAT_02324744/*0x02331DDC*//*0x02331DDC*/;

  *(undefined4 *)(DAT_02324744 + 4) = 0;

  *(undefined4 *)(ctx + 8) = 0;

  status_bar_set_name();

  return;

}





/* status_bar_draw @ 0x023232F8 */



void status_bar_draw(void)



{

                    /* WARNING: Could not recover jumptable at 0x0232474a. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232474c/*0x023230B9*/)();

  return;

}





/* status_bar_set_name @ 0x02323300 */



void status_bar_set_name(void)



{

  undefined4 uVar1;

  

  uVar1 = settings_get_nickname();

  label_set_string(DAT_02324768/*0x02331DB4*/,uVar1);

  return;

}





/* status_bar_start @ 0x0232331C */



void status_bar_start(void)



{

  *(undefined4 *)(DAT_02324774/*0x02331DDC*/ + 8) = 1;

  return;

}





/* status_bar_setup @ 0x02323328 */



void status_bar_setup(void)



{

                    /* WARNING: Could not recover jumptable at 0x0232477a. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232477c/*0x023232A5*/)();

  return;

}





/* user_list_raw_scroll @ 0x02323330 */



void user_list_raw_scroll(void)



{

  short sVar1;

  int iVar2;

  

  sVar1 = *(short *)(DAT_023247a8/*0x02331DE8*//*0x02331DE8*/ + 4);

  iVar2 = user_list_row_count();

  _s32_div_f(iVar2 * 0xc * (sVar1 + -0xf),*(short *)(DAT_023247a8 + 6) + -0xf);

  return;

}





/* user_list_row_count @ 0x0232335C */



int user_list_row_count(void)



{

  int iVar1;

  

  iVar1 = _s32_div_f(*(int *)(DAT_023247c8/*0x02332068*/ + 0x20) + 1,3);

  if (iVar1 == 0) {

    iVar1 = 1;

  }

  return iVar1;

}





/* user_list_set_entry @ 0x0232337C */



void user_list_set_entry(int param_1,byte *param_2)



{

  int iVar1;

  undefined2 auStack_28 [14];

  

  if (param_1 < 0xf) {

    wcsncpy(auStack_28,param_2 + 2,param_2[1]);

    auStack_28[param_2[1]] = 0;

    label_set_string_color(DAT_0232482c/*0x02331DF4*/ + param_1 * 0x2c,auStack_28,param_1 + 1);

    ctx = text_table_get_item(DAT_02324830/*0x023A5ED4*/,3);

    GX_LoadOBJPltt(DAT_02324834/*0x023BC720*/ + (*param_2 & 0xf) * 0x20 + (uint)*(byte *)(ctx + 6) * 2,

                 (param_1 + 1) * 2 + DAT_02324838,2);

  }

  return;

}





/* user_list_update @ 0x023233EC */



void user_list_update(void)



{

  undefined4 *ctx;

  int iVar2;

  int iVar3;

  undefined4 uVar4;

  int extraout_r1;

  int iVar5;

  undefined4 local_20 [3];

  

  user_list_row_count();

  ctx = DAT_0232493c/*0x02331DE8*//*0x02331DE8*/;

  switch(*DAT_0232493c) {

  case 0:

    return;

  case 1:

    if (*(short *)(DAT_0232493c + 1) < *(short *)((int)DAT_0232493c + 6)) {

      *(short *)(DAT_0232493c + 1) = *(short *)(DAT_0232493c + 1) + 1;

    }

    iVar5 = page_get_current();

    if (iVar5 != 0x11) {

      page_set(0x11);

    }

    if (*(short *)(DAT_0232493c + 1) == *(short *)((int)DAT_0232493c + 6)) {

      *DAT_0232493c = 2;

    }

    break;

  case 3:

    if ((0 < *(short *)(DAT_0232493c + 1)) &&

       (*(short *)(DAT_0232493c + 1) = *(short *)(DAT_0232493c + 1) + -1,

       *(short *)(puVar1 + 1) == 0xf)) {

      page_set(0xf);

    }

    if (*(short *)(DAT_0232493c + 1) == 0) {

      *DAT_0232493c = 0;

    }

  }

  for (i = 0; i < *(int *)(DAT_02324948/*0x02332068*/ + 0x20) + -1; i = i + 1) {

    local_20[0] = *DAT_02324940/*0x0233047C*//*0x0233047C*/;

    local_20[1] = DAT_02324940[1];

    local_20[2] = DAT_02324940[2];

    iVar2 = user_list_get_scroll();

    _s32_div_f(i,3);

    iVar3 = _s32_div_f(i,3);

    label_draw(DAT_02324944/*0x02331DF4*/ + i * 0x2c,local_20[extraout_r1],iVar3 * 0xc + (0xc - iVar2),0,0);

  }

  uVar4 = obj_get_main_mgr();

  i = user_list_get_scroll();

  obj_draw_cell(uVar4,DAT_0232494c/*RUNTIME_0x023C0ED8*/,DAT_02324950/*0x023A4FCC*/,0x11,0,0xc - i);

  return;

}





/* user_list_hide @ 0x02323504 */



void user_list_hide(void)



{

  *DAT_0232495c/*0x02331DE8*/ = 3;

  return;

}





/* user_list_show @ 0x02323510 */



void user_list_show(int param_1)



{

  undefined4 *ctx;

  int iVar2;

  short sVar3;

  uint i;

  int i;

  

  ctx = DAT_023249c0/*0x02331DE8*//*0x02331DE8*/;

  DAT_023249c0[2] = param_1;

  *ctx = 1;

  iVar2 = DAT_023249c4;

  i = 0;

  i = 0;

  do {

    if (((uint)*(ushort *)(param_1 + iVar2) & 2 << (i & 0xff)) != 0) {

      user_list_set_entry(i,param_1 + DAT_023249c8 + i * 0x16);

      i = i + 1;

    }

    i = i + 1;

  } while ((int)i < 0xf);

  *(uint *)(DAT_023249d0/*0x02332068*/ + 0x20) = (uint)*(byte *)(param_1 + DAT_023249cc);

  *(undefined2 *)(DAT_023249c0 + 1) = 0;

  sVar3 = user_list_row_count();

  *(short *)((int)DAT_023249c0 + 6) = sVar3 * 3 + 0xf;

  return;

}





/* user_list_get_scroll @ 0x02323584 */



undefined4 user_list_get_scroll(void)



{

  int iVar1;

  undefined4 result;

  

  iVar1 = user_list_raw_scroll();

  if (iVar1 < 0) {

    result = 0;

  }

  else {

    result = user_list_raw_scroll();

  }

  return result;

}





/* user_list_init @ 0x023235A0 */



void user_list_init(void)



{

  undefined4 *puVar1;

  int ctx;

  undefined4 ctx;

  undefined4 uVar4;

  int i;

  

  MI_CpuFill8(DAT_02324a30/*0x02331DE8*//*0x02331DE8*/,0,DAT_02324a34);

  ctx = DAT_02324a3c/*0x023A5ED4*/;

  ctx = DAT_02324a38/*0x02331DF4*/;

  i = 0;

  do {

    uVar4 = label_get_main_list();

    label_add_item(uVar4,ctx + i * 0x2c,uVar3,3);

    puVar1 = DAT_02324a30;

    i = i + 1;

  } while (i < 0xf);

  *DAT_02324a30 = 0;

  *(undefined2 *)((int)puVar1 + 6) = 0x1e;

  return;

}





/* snd_capture_watchdog @ 0x023235F0 */



void snd_capture_watchdog(void)



{

  uint uVar1;

  uint i;

  int iVar3;

  

  uVar1 = SND_GetChannelStatus();

  iVar3 = 0;

  i = 0;

  if (*DAT_02324aa4/*0x02332090*//*0x02332090*/ < 0x1e) {

    *DAT_02324aa4 = *DAT_02324aa4 + 1;

  }

  if (0x1d < *DAT_02324aa4) {

    for (; (iVar3 == 0 && (i < 0x10)); i = i + 1) {

      iVar3 = NNS_SndPlayerCountPlayingSeqByPlayerNo(i);

    }

    if (((uVar1 & DAT_02324aa8) == 0) && (iVar3 == 0)) {

      uVar1 = *DAT_02324aa4;

      *DAT_02324aa4 = uVar1 + 1;

      if (0x27 < uVar1 + 1) {

        snd_restart_capture();

        *DAT_02324aa4 = 0;

      }

    }

    else {

      *DAT_02324aa4 = 0x1e;

    }

  }

  return;

}





/* snd_update_capture @ 0x0232365C */



void snd_update_capture(void)



{

  if (*DAT_02324ac4/*0x02332094*/ == 1) {

    snd_capture_watchdog();

  }

  return;

}





/* snd_restart_capture @ 0x0232368C */



void snd_restart_capture(void)



{

  NNS_SndCaptureStopOutputEffect();

  NNS_SndCaptureStartOutputEffect(DAT_02324b00/*0x02332120*/,DAT_02324b04,1);

  if (*DAT_02324b08/*0x02332094*//*0x02332094*/ == 0) {

    *DAT_02324b08 = 1;

  }

  return;

}





/* snd_stop_seq @ 0x023236BC */



void snd_stop_seq(undefined4 param_1)



{

                    /* WARNING: Could not recover jumptable at 0x02324b10. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02324b14/*0x0232A1FD*/)(param_1,0);

  return;

}





/* snd_play_seq @ 0x023236C8 */



void snd_play_seq(undefined4 param_1,undefined4 param_2)



{

                    /* WARNING: Could not recover jumptable at 0x02324b20. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02324b24/*0x0232AE01*/)(param_2,0,param_1);

  return;

}





/* snd_play_se @ 0x023236E0 */



void snd_play_se(undefined4 param_1)



{

                    /* WARNING: Could not recover jumptable at 0x02324b38. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02324b40/*0x0232AE01*/)(DAT_02324b3c/*0x0233208C*/,0,param_1);

  return;

}





/* snd_main @ 0x023236F4 */



void snd_main(void)



{

                    /* WARNING: Could not recover jumptable at 0x02324b46. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02324b48/*0x02329D09*/)();

  return;

}





/* snd_init @ 0x023236FC */



void snd_init(void)



{

  NNS_SndInit();

  NNS_SndCaptureStartOutputEffect(DAT_02324b78/*0x02332120*/,DAT_02324b7c,1);

  NNS_SndArcInitOnMemory(DAT_02324b80/*0x02332098*/,DAT_02324b84/*0x023AB7D8*/);

  NNS_SndArcPlayerSetup(0);

  NNS_SndHandleInit(DAT_02324b88/*0x0233208C*/);

  return;

}





/* label_draw @ 0x0232373C */



void label_draw(int param_1,int param_2,int param_3,short param_4,int param_5)



{

  short sVar1;

  short sVar2;

  short sVar3;

  short sVar4;

  undefined4 uVar5;

  int iVar6;

  int iVar7;

  uint uVar8;

  undefined4 local_38;

  uint local_1c;

  ushort local_18;

  

  if (*(short *)(*(int *)(param_1 + 0x24) + 0x10) == 0) {

    local_38 = obj_get_sub_mgr();

  }

  else {

    local_38 = obj_get_main_mgr();

  }

  uVar5 = obj_shape_char_count(*(undefined4 *)(param_1 + 0x10));

  sVar4 = _s32_div_f(uVar5,4);

  for (i = 0; i < (int)(uint)*(ushort *)(param_1 + 0x18); i = i + 1) {

    sVar1 = *(short *)(param_1 + 0x16);

    sVar2 = *(short *)(param_1 + 0x14);

    uVar8 = *(uint *)(param_1 + 0x10);

    sVar3 = *(short *)(param_1 + 10);

    iVar6 = obj_shape_width(uVar8);

    local_1c = (*(short *)(param_1 + 8) + param_2 + iVar6 * iVar7 & DAT_02324c38) << 0x10 |

               uVar8 | sVar3 + param_3 & 0xffU | param_5 << 10;

    local_18 = sVar1 << 0xc | sVar2 + (short)iVar7 * sVar4 | param_4 << 10;

    obj_append_oam(local_38,&local_1c,0);

  }

  return;

}





/* obj_shape_width @ 0x023237EC */



undefined4 obj_shape_width(int param_1)



{

  int iVar1;

  

  if (DAT_02324cc0 < param_1) {

    if (DAT_02324cd8 < param_1) {

      if (DAT_02324ce0 < param_1) {

        if (param_1 == DAT_02324ce8) {

          return 8;

        }

        return 0;

      }

      iVar1 = DAT_02324ce4;

      if (DAT_02324ce0 <= param_1) {

        return 0x20;

      }

    }

    else {

      if (DAT_02324cd8 <= param_1) {

        return 8;

      }

      iVar1 = DAT_02324cdc;

      if (param_1 < 1) {

        if (param_1 == 0) {

          return 8;

        }

        return 0;

      }

    }

    if (param_1 == iVar1) {

      return 0x10;

    }

  }

  else {

    if (DAT_02324cc0 <= param_1) {

      return 0x20;

    }

    if (DAT_02324cc4 < param_1) {

      iVar1 = DAT_02324cd4;

      if (param_1 <= DAT_02324cd0) {

        iVar1 = DAT_02324cd0;

      }

      if (param_1 == iVar1) {

        return 0x40;

      }

    }

    else {

      if (DAT_02324cc4 <= param_1) {

        return 0x10;

      }

      iVar1 = DAT_02324ccc;

      if (param_1 <= DAT_02324cc8) {

        iVar1 = DAT_02324cc8;

      }

      if (param_1 == iVar1) {

        return 0x20;

      }

    }

  }

  return 0;

}





/* obj_shape_char_count @ 0x0232389C */



undefined4 obj_shape_char_count(int param_1)



{

  int iVar1;

  

  if (DAT_02324d80 < param_1) {

    if (DAT_02324d98 < param_1) {

      iVar1 = DAT_02324da8;

      if (((param_1 <= DAT_02324da0) && (iVar1 = DAT_02324da4, DAT_02324da0 <= param_1)) ||

         (param_1 == iVar1)) {

        return 4;

      }

    }

    else {

      if (DAT_02324d98 <= param_1) {

        return 2;

      }

      if (param_1 < 1) {

        if (param_1 == 0) {

          return 1;

        }

      }

      else if (param_1 == DAT_02324d9c) {

        return 2;

      }

    }

  }

  else {

    if (DAT_02324d80 <= param_1) {

      return 0x20;

    }

    if (DAT_02324d84 < param_1) {

      if (DAT_02324d90 < param_1) {

        if (param_1 == DAT_02324d94) {

          return 0x20;

        }

      }

      else if (param_1 == DAT_02324d90) {

        return 0x40;

      }

    }

    else {

      if (DAT_02324d84 <= param_1) {

        return 8;

      }

      if (DAT_02324d88 < param_1) {

        if (param_1 == DAT_02324d8c) {

          return 8;

        }

      }

      else if (param_1 == DAT_02324d88) {

        return 0x10;

      }

    }

  }

  return 0;

}





/* obj_append_oam @ 0x0232395C */



undefined4 obj_append_oam(int param_1,undefined4 *param_2,undefined4 *param_3)



{

  undefined4 uVar1;

  uint uVar2;

  int *piVar3;

  int iVar4;

  undefined4 *puVar5;

  

  if (*(int *)(param_1 + DAT_02324e30) == 0x7f) {

    uVar1 = 0;

  }

  else if ((param_3 == (undefined4 *)0x0) || (*(int *)(param_1 + DAT_02324e34) != 0x1f)) {

    iVar4 = *(int *)(param_1 + DAT_02324e30) * 8;

    uVar1 = param_2[1];

    *(undefined4 *)(param_1 + iVar4) = *param_2;

    *(undefined4 *)(param_1 + iVar4 + 4) = uVar1;

    if (param_3 == (undefined4 *)0x0) {

      uVar2 = 0;

    }

    else {

      uVar2 = *(uint *)(param_1 + DAT_02324e34);

    }

    iVar4 = *(int *)(param_1 + DAT_02324e30) * 8;

    *(uint *)(param_1 + iVar4) = *(uint *)(param_1 + iVar4) & DAT_02324e38 | (uVar2 & 0x1f) << 0x19;

    if (param_3 != (undefined4 *)0x0) {

      piVar3 = (int *)(param_1 + DAT_02324e34);

      puVar5 = (undefined4 *)(param_1 + *piVar3 * 0x10 + DAT_02324e3c);

      uVar1 = param_3[1];

      *puVar5 = *param_3;

      puVar5[1] = uVar1;

      uVar1 = param_3[3];

      puVar5[2] = param_3[2];

      puVar5[3] = uVar1;

      *piVar3 = *piVar3 + 1;

    }

    *(int *)(param_1 + DAT_02324e30) = *(int *)(param_1 + DAT_02324e30) + 1;

    uVar1 = 1;

  }

  else {

    uVar1 = 0;

  }

  return uVar1;

}





/* obj_draw_cell_all @ 0x023239F0 */



void obj_draw_cell_all(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,

                 undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8,

                 undefined4 param_9)



{

  obj_draw_cell_entry(param_2,param_3,param_1,param_4,param_5,param_6,param_7,param_8,param_9);

  return;

}





/* obj_draw_cell_mode_prio @ 0x02323A1C */



void obj_draw_cell_mode_prio(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,

                 undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8)



{

  obj_draw_cell_entry(param_2,param_3,param_1,param_4,param_5,param_6,0xffffffff,param_7,param_8);

  return;

}





/* obj_draw_cell_prio @ 0x02323AA8 */



void obj_draw_cell_prio(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,

                 undefined4 param_5,undefined4 param_6,undefined4 param_7)



{

  obj_draw_cell_entry(param_2,param_3,param_1,param_4,param_5,param_6,0xffffffff,0xffffffff,param_7);

  return;

}





/* obj_draw_cell_origin_prio @ 0x02323AD4 */



void obj_draw_cell_origin_prio(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,

                 undefined4 param_5)



{

  obj_draw_cell_entry(param_2,param_3,param_1,param_4,0,0,0xffffffff,0xffffffff,param_5);

  return;

}





/* obj_draw_cell_pltt_mode @ 0x02323AFC */



void obj_draw_cell_pltt_mode(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,

                 undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8)



{

  obj_draw_cell_entry(param_2,param_3,param_1,param_4,param_5,param_6,param_7,param_8,0xffffffff);

  return;

}





/* obj_draw_cell_mode @ 0x02323B2C */



void obj_draw_cell_mode(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,

                 undefined4 param_5,undefined4 param_6,undefined4 param_7)



{

  obj_draw_cell_entry(param_2,param_3,param_1,param_4,param_5,param_6,0xffffffff,param_7,0xffffffff);

  return;

}





/* obj_draw_cell_origin_mode @ 0x02323B58 */



void obj_draw_cell_origin_mode(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,

                 undefined4 param_5)



{

  obj_draw_cell_entry(param_2,param_3,param_1,param_4,0,0,0xffffffff,param_5,0xffffffff);

  return;

}





/* obj_draw_all_cells_mode @ 0x02323B80 */



void obj_draw_all_cells_mode(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)



{

  obj_draw_cell_table(param_2,param_3,param_1,0,0,0xffffffff,param_4,0xffffffff);

  return;

}





/* obj_draw_cell_pltt @ 0x02323BA8 */



void obj_draw_cell_pltt(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,

                 undefined4 param_5,undefined4 param_6,undefined4 param_7)



{

  obj_draw_cell_entry(param_2,param_3,param_1,param_4,param_5,param_6,param_7,0xffffffff,0xffffffff);

  return;

}





/* obj_draw_cell_origin_pltt @ 0x02323BD4 */



void obj_draw_cell_origin_pltt(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,

                 undefined4 param_5)



{

  obj_draw_cell_entry(param_2,param_3,param_1,param_4,0,0,param_5,0xffffffff,0xffffffff);

  return;

}





/* obj_draw_cell @ 0x02323BFC */



void obj_draw_cell(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,

                     undefined4 param_5,undefined4 param_6)



{

  obj_draw_cell_entry(param_2,param_3,param_1,param_4,param_5,param_6,0xffffffff,0xffffffff,0xffffffff);

  return;

}





/* obj_draw_cell_origin @ 0x02323C28 */



void obj_draw_cell_origin(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)



{

  obj_draw_cell_entry(param_2,param_3,param_1,param_4,0,0,0xffffffff,0xffffffff,0xffffffff);

  return;

}





/* obj_draw_cell_table @ 0x02323C50 */



undefined4

obj_draw_cell_table(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5

            ,undefined4 param_6,undefined4 param_7,undefined4 param_8)



{

  ushort uVar1;

  int iVar2;

  int i;

  

  uVar1 = *(ushort *)(param_2 + 6);

  i = 0;

  while( true ) {

    if ((int)(uint)uVar1 <= i) {

      return 1;

    }

    iVar2 = obj_draw_cell_entry(param_1,param_2,param_3,i,param_4,param_5,param_6,param_7,param_8);

    if (iVar2 == 0) break;

    i = i + 1;

  }

  return 0;

}





/* obj_draw_cell_entry @ 0x02323CA8 */



void obj_draw_cell_entry(undefined4 param_1,int param_2,undefined4 param_3,int param_4,int param_5,

                 int param_6,undefined4 param_7,undefined4 param_8,undefined4 param_9)



{

  undefined1 *puVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  

  iVar4 = param_2 + 8 + param_4 * 8;

  puVar1 = (undefined1 *)cell_data_get_cell(param_1,*(undefined4 *)(iVar4 + 4));

  iVar2 = coord_align_x(*(undefined2 *)(param_2 + 8 + param_4 * 8),*puVar1);

  iVar3 = coord_align_y(*(undefined2 *)(iVar4 + 2),puVar1[1]);

  obj_append_cell(param_1,param_3,param_5 + iVar2,param_6 + iVar3,param_7,param_8,param_9,

               *(undefined4 *)(iVar4 + 4));

  return;

}





/* obj_append_cell @ 0x02323D10 */



undefined4

obj_append_cell(int param_1,int param_2,int param_3,char param_4,uint param_5,uint param_6,uint param_7

            ,undefined4 param_8)



{

  int iVar1;

  undefined4 *puVar2;

  int iVar3;

  int i;

  uint *puVar5;

  uint uVar6;

  uint local_1c;

  

  iVar1 = cell_data_oam_count(param_1,param_8);

  puVar2 = (undefined4 *)cell_data_get_oams(param_1,param_8);

  cell_data_get_cell(param_1,param_8);

  local_1c = 0;

  for (i = 0; i < *(int *)(param_2 + DAT_02325264); i = i + 1) {

    iVar3 = param_2 + i * 8;

    if (*(int *)(iVar3 + DAT_02325268) == param_1) {

      local_1c = *(uint *)(iVar3 + DAT_0232526c) >> 7;

    }

  }

  for (i = 0; i < iVar1; i = i + 1) {

    iVar3 = *(int *)(param_2 + DAT_02325270) * 8;

    puVar5 = (uint *)(param_2 + iVar3);

    uVar6 = puVar2[1];

    *(undefined4 *)(param_2 + iVar3) = *puVar2;

    puVar5[1] = uVar6;

    *(ushort *)(puVar5 + 1) =

         (ushort)puVar5[1] & (ushort)DAT_02325274/*REG_SUB_BG3CNT*/ | *(short *)(puVar2 + 2) + (short)local_1c;

    *(uint *)(param_2 + iVar3) =

         *(uint *)(param_2 + iVar3) & DAT_02325278 |

         (((*(uint *)(param_2 + iVar3) << 7) >> 0x17) + param_3 & DAT_0232527c) << 0x10;

    *(char *)(param_2 + iVar3) = *(char *)(param_2 + iVar3) + param_4;

    if (-1 < (int)param_5) {

      puVar5[1] = puVar5[1] & DAT_02325280 | (param_5 & 0xf) << 0xc;

    }

    if (-1 < (int)param_6) {

      *puVar5 = *puVar5 & DAT_02325284 | (param_6 & 3) << 10;

    }

    if (-1 < (int)param_7) {

      puVar5[1] = puVar5[1] & DAT_02325284 | (param_7 & 3) << 10;

    }

    *(int *)(param_2 + DAT_02325270) = *(int *)(param_2 + DAT_02325270) + 1;

    puVar2 = puVar2 + 3;

  }

  return 1;

}





/* obj_get_sub_mgr @ 0x02323E38 */



undefined4 obj_get_sub_mgr(void)



{

  return DAT_0232528c/*0x02333750*/;

}





/* obj_get_main_mgr @ 0x02323E40 */



undefined4 obj_get_main_mgr(void)



{

  return DAT_02325294/*0x02333120*/;

}





/* obj_vblank_transfer @ 0x02323E48 */



void obj_vblank_transfer(void)



{

  if (*(int *)(DAT_023252c0/*0x02333D20*/ + 0x60) != 0) {

    GX_LoadOAM(DAT_023252c4/*0x02333120*/,0,DAT_023252c8);

    GXS_LoadOAM(DAT_023252cc/*0x02333750*/,0,DAT_023252c8);

  }

  return;

}





/* obj_end_frame @ 0x02323E80 */



void obj_end_frame(void)



{

  int iVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  int iVar5;

  int iVar6;

  

  MIi_CpuClearFast(0xc0,DAT_02325384/*0x02333120*//*0x02333120*/ + *DAT_02325380/*0x02333720*//*0x02333720*/ * 8,(0x80 - *DAT_02325380) * 8);

  MIi_CpuClearFast(0xc0,DAT_0232538c/*0x02333750*//*0x02333750*/ + *(int *)(DAT_02325388/*0x02333D20*//*0x02333D20*/ + 0x30) * 8,

               (0x80 - *(int *)(DAT_02325388 + 0x30)) * 8);

  iVar3 = DAT_02325390;

  iVar2 = DAT_0232538c;

  iVar1 = DAT_02325384;

  i = 0;

  do {

    iVar5 = iVar1 + i * 0x10;

    iVar4 = iVar1 + i * 0x20;

    *(short *)(iVar4 + 6) = (short)(*(int *)(iVar5 + DAT_02325394) >> 4);

    *(short *)(iVar4 + 0xe) = (short)(*(int *)(iVar5 + DAT_02325398) >> 4);

    *(short *)(iVar4 + 0x16) = (short)(*(int *)(iVar5 + DAT_0232539c) >> 4);

    *(short *)(iVar4 + 0x1e) = (short)(*(int *)(iVar5 + DAT_023253a0) >> 4);

    iVar4 = iVar2 + i * 0x20;

    *(short *)(iVar4 + 6) = (short)(*(int *)(iVar5 + DAT_023253a4) >> 4);

    *(short *)(iVar4 + 0xe) = (short)(*(int *)(iVar5 + DAT_023253a8) >> 4);

    *(short *)(iVar4 + 0x16) = (short)(*(int *)(iVar5 + DAT_023253ac) >> 4);

    *(short *)(iVar4 + 0x1e) = (short)(*(int *)(iVar5 + iVar3) >> 4);

    i = i + 1;

  } while (i < 0x20);

  DC_StoreRange(ctx,DAT_02325394);

  DC_StoreRange(DAT_0232538c,DAT_02325394);

  *(undefined4 *)(DAT_02325388 + 0x60) = 1;

  SVC_WaitVBlankIntr();

  return;

}





/* obj_begin_frame @ 0x02323F60 */



void obj_begin_frame(void)



{

  int ctx;

  undefined4 *ctx;

  

  ctx = DAT_023253c4/*0x02333D20*//*0x02333D20*/;

  *(undefined4 *)(DAT_023253c4 + 0x30) = 0;

  ctx = DAT_023253c8/*0x02333720*//*0x02333720*/;

  *DAT_023253c8 = 0;

  *(undefined4 *)(ctx + 0x34) = 0;

  puVar2[1] = 0;

  *(undefined4 *)(ctx + 0x60) = 0;

  return;

}





/* obj_load_cell_chars @ 0x02323F7C */



void obj_load_cell_chars(int param_1,undefined4 param_2)



{

  undefined4 uVar1;

  undefined4 uVar2;

  int iVar3;

  int *piVar4;

  

  piVar4 = (int *)(param_1 + DAT_0232544c);

  *(undefined4 *)(param_1 + *piVar4 * 8 + DAT_02325450) = param_2;

  *(undefined4 *)(param_1 + *piVar4 * 8 + DAT_02325458) = *(undefined4 *)(param_1 + DAT_02325454);

  if (param_1 == DAT_0232545c/*0x02333120*/) {

    uVar1 = cell_data_get_chr(param_2);

    uVar2 = cell_data_chr_size(param_2);

    GX_LoadOBJ(uVar1,*(undefined4 *)(param_1 + DAT_02325454),uVar2);

  }

  else {

    uVar1 = cell_data_get_chr(param_2);

    uVar2 = cell_data_chr_size(param_2);

    GXS_LoadOBJ(uVar1,*(undefined4 *)(param_1 + DAT_02325454),uVar2);

  }

  iVar3 = cell_data_chr_size(param_2);

  *(int *)(param_1 + DAT_02325454) = *(int *)(param_1 + DAT_02325454) + iVar3;

  *(int *)(param_1 + DAT_0232544c) = *(int *)(param_1 + DAT_0232544c) + 1;

  return;

}





/* obj_reset_mgr @ 0x02324010 */



void obj_reset_mgr(int param_1)



{

  int iVar1;

  int iVar2;

  int iVar3;

  int i;

  

  iVar2 = DAT_02325498;

  iVar1 = DAT_02325494;

  i = 0;

  do {

    iVar3 = param_1 + i * 8;

    *(undefined4 *)(iVar3 + iVar1) = 0;

    *(undefined4 *)(iVar3 + iVar2) = 0;

    i = i + 1;

  } while (i < 4);

  *(undefined4 *)(param_1 + DAT_0232549c) = 0;

  *(undefined4 *)(param_1 + DAT_023254a0) = 0;

  *(undefined4 *)(param_1 + DAT_023254a4) = 0;

  *(undefined4 *)(param_1 + DAT_023254a8) = 0;

  return;

}





/* input_get_touch_y @ 0x023240B8 */



undefined2 input_get_touch_y(void)



{

  return *(undefined2 *)(DAT_02325510/*0x02333D84*/ + 0x16);

}





/* input_get_touch_x @ 0x023240C4 */



undefined2 input_get_touch_x(void)



{

  return *(undefined2 *)(DAT_0232551c/*0x02333D84*/ + 0x14);

}





/* input_get_touch_state @ 0x023240D0 */



undefined4 input_get_touch_state(void)



{

  return *(undefined4 *)(DAT_02325528/*0x02333D84*/ + 0x1c);

}





/* input_is_touching @ 0x023240DC */



undefined2 input_is_touching(void)



{

  return *(undefined2 *)(DAT_02325534/*0x02333D84*/ + 0x20);

}





/* input_key_held @ 0x023240F8 */



ushort input_key_held(ushort param_1)



{

  return *(ushort *)(DAT_02325554/*0x02333D84*/ + 6) & param_1;

}





/* input_key_triggered @ 0x02324108 */



ushort input_key_triggered(ushort param_1)



{

  return *(ushort *)(DAT_02325564/*0x02333D84*/ + 4) & param_1;

}





/* input_update @ 0x02324118 */



void input_update(void)



{

  short sVar1;

  ushort uVar2;

  ushort keys;

  int *piVar4;

  int iVar5;

  short *psVar6;

  short *psVar7;

  undefined1 auStack_18 [8];

  short local_10 [4];

  

  ctx = DAT_02325660/*0x02333D84*//*0x02333D84*/;

  keys = ((*DAT_02325654/*REG_KEYINPUT*/ | *DAT_02325658) ^ (ushort)DAT_0232565c) & (ushort)DAT_0232565c;

  uVar2 = keys ^ *(ushort *)((int)DAT_02325660 + 6);

  *(ushort *)(DAT_02325660 + 1) = keys & uVar2;

  *(ushort *)(i + 2) = ~keys & uVar2;

  *(ushort *)((int)i + 6) = keys;

  if ((*(ushort *)((int)i + 6) & *(ushort *)((int)i + 10)) == 0) {

    *i = 0;

  }

  else {

    *i = *i + 1;

  }

  if (DAT_02325660[9] != 0) {

    do {

      TP_RequestSamplingAsync();

      iVar5 = TP_WaitRawResult(auStack_18);

    } while (iVar5 != 0);

    TP_GetCalibratedPoint(local_10,auStack_18);

    i = DAT_02325660;

    if (local_10[3] != 0) {

      psVar6 = local_10;

      iVar5 = 4;

      psVar7 = DAT_02325664/*0x02333D90*//*0x02333D90*/;

      do {

        sVar1 = *psVar7;

        psVar7 = psVar7 + 1;

        *psVar6 = sVar1;

        psVar6 = psVar6 + 1;

        iVar5 = iVar5 + -1;

      } while (iVar5 != 0);

      local_10[2] = 0;

    }

    if (local_10[2] == (short)DAT_02325660[4]) {

      if (local_10[2] == 0) {

        DAT_02325660[7] = 0;

      }

      else {

        DAT_02325660[7] = 2;

        i[6] = i[6] + 1;

      }

    }

    else {

      if (local_10[2] == 0) {

        iVar5 = 3;

      }

      else {

        iVar5 = 1;

      }

      DAT_02325660[7] = iVar5;

      i[6] = 0;

    }

    i = DAT_02325660;

    if (local_10[2] != 0) {

      *(short *)(DAT_02325660 + 5) = local_10[0];

      *(short *)((int)i + 0x16) = local_10[1];

    }

    *(short *)(DAT_02325660 + 8) = local_10[2];

    psVar6 = local_10;

    iVar5 = 4;

    psVar7 = DAT_02325664;

    do {

      sVar1 = *psVar6;

      psVar6 = psVar6 + 1;

      *psVar7 = sVar1;

      psVar7 = psVar7 + 1;

      iVar5 = iVar5 + -1;

    } while (iVar5 != 0);

  }

  return;

}





/* input_init @ 0x02324218 */



void input_init(void)



{

  input_clear();

  *(undefined4 *)(DAT_0232567c/*0x02333D84*/ + 0x24) = 1;

  return;

}





/* input_clear @ 0x02324230 */



void input_clear(void)



{

  MIi_CpuClearFast(0,DAT_02325698/*0x02333D84*/,0x28);

  return;

}





/* touch_button_frame @ 0x0232424C */



undefined4 touch_button_frame(void)



{

  int iVar1;

  undefined4 uVar2;

  

  iVar1 = touch_get_state();

  if ((iVar1 == 0) || (iVar1 == 1)) {

    uVar2 = 3;

  }

  else if (iVar1 == 2) {

    uVar2 = 0xf;

  }

  else {

    uVar2 = 2;

  }

  return uVar2;

}





/* touch_get_state @ 0x023242F4 */



int touch_get_state(int *param_1,int param_2)



{

  int iVar1;

  

  iVar1 = -1;

  if (*param_1 == param_2) {

    iVar1 = param_1[2];

  }

  return iVar1;

}





/* touch_clicked @ 0x02324318 */



undefined4 touch_clicked(int param_1,int param_2)



{

  if ((*(int *)(param_1 + 8) == 3) && (*(int *)(param_1 + 4) == param_2)) {

    return 1;

  }

  return 0;

}





/* touch_update @ 0x0232432C */



void touch_update(int *param_1,undefined4 param_2)



{

  undefined4 uVar1;

  undefined4 uVar2;

  int iVar3;

  

  uVar1 = input_get_touch_x();

  uVar2 = input_get_touch_y();

  iVar3 = input_get_touch_state();

  if (iVar3 == 1) {

    iVar3 = rect_table_hit_test(param_2,uVar1,uVar2);

    param_1[1] = iVar3;

    *param_1 = param_1[1];

    iVar3 = 0;

    if (*param_1 == -1) {

      iVar3 = -1;

    }

    param_1[2] = iVar3;

  }

  else if ((*param_1 == -1) || (iVar3 = input_get_touch_state(), iVar3 != 2)) {

    if ((*param_1 == -1) || (iVar3 = input_get_touch_state(), iVar3 != 3)) {

      touch_reset(param_1);

    }

    else {

      iVar3 = rect_table_hit_test(param_2,uVar1,uVar2);

      param_1[1] = iVar3;

      if (*param_1 == param_1[1]) {

        iVar3 = 3;

      }

      else {

        iVar3 = 2;

      }

      param_1[2] = iVar3;

    }

  }

  else {

    iVar3 = rect_table_hit_test(param_2,uVar1,uVar2);

    param_1[1] = iVar3;

    if (*param_1 == param_1[1]) {

      iVar3 = 1;

    }

    else {

      iVar3 = 2;

    }

    param_1[2] = iVar3;

  }

  return;

}





/* touch_reset @ 0x023243D8 */



void touch_reset(undefined4 *param_1)



{

  *param_1 = 0xffffffff;

  param_1[1] = 0xffffffff;

  param_1[2] = 0xffffffff;

  return;

}





/* canvas_fill_rect @ 0x023243E4 */



void canvas_fill_rect(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,int param_5,

                 undefined4 param_6)



{

  for (; param_3 < param_5; param_3 = param_3 + 1) {

    canvas_draw_line(param_1,param_2,param_3,param_4,param_3,param_6);

  }

  return;

}





/* canvas_draw_line @ 0x02324414 */



void canvas_draw_line(undefined4 param_1,int param_2,int param_3,int param_4,int param_5,

                 undefined4 param_6)



{

  int iVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  int iVar5;

  

  iVar1 = abs_diff(param_2,param_4);

  iVar2 = abs_diff(param_3,param_5);

  if (iVar2 < iVar1) {

    iVar1 = param_3;

    iVar2 = param_2;

    if (param_4 < param_2) {

      iVar1 = param_5;

      iVar2 = param_4;

      param_5 = param_3;

      param_4 = param_2;

    }

    iVar3 = _s32_div_f((param_5 - iVar1) * 0x1000,param_4 - iVar2);

    iVar5 = 0;

    for (i = 0; i < param_4 - iVar2; i = i + 1) {

      canvas_put_pixel_clip(param_1,iVar2 + i,iVar1 + (iVar5 >> 0xc),param_6);

      iVar5 = iVar5 + iVar3;

    }

  }

  else {

    iVar1 = param_3;

    iVar2 = param_2;

    if (param_5 < param_3) {

      iVar1 = param_5;

      iVar2 = param_4;

      param_5 = param_3;

      param_4 = param_2;

    }

    iVar3 = _s32_div_f((param_4 - iVar2) * 0x1000,param_5 - iVar1);

    iVar5 = 0;

    for (i = 0; i < param_5 - iVar1; i = i + 1) {

      canvas_put_pixel_clip(param_1,iVar2 + (iVar5 >> 0xc),iVar1 + i,param_6);

      iVar5 = iVar5 + iVar3;

    }

  }

  return;

}





/* abs_diff @ 0x023244C8 */



int abs_diff(int param_1,int param_2)



{

  if (param_2 < param_1) {

    return param_1 - param_2;

  }

  return param_2 - param_1;

}





/* canvas_put_pixel_clip @ 0x023244D4 */



void canvas_put_pixel_clip(int *param_1,uint param_2,uint param_3,uint param_4)



{

  ushort uVar1;

  int iVar2;

  int iVar3;

  int i;

  

  uVar1 = *(ushort *)(param_1 + 1);

  iVar2 = _s32_div_f((uint)uVar1 << 4,8);

  if (((int)param_2 <= (int)(uint)uVar1) &&

     ((int)param_3 <= (int)(uint)*(ushort *)((int)param_1 + 6))) {

    i = *param_1 + (((int)param_2 >> 3) * 0x10 + ((int)param_3 >> 3) * iVar2) * 2;

    iVar3 = (((int)param_2 >> 2 & 1U) + (param_3 & 7) * 2) * 2;

    iVar2 = (param_2 & 3) << 2;

    *(ushort *)(i + iVar3) =

         *(ushort *)(i + iVar3) & ~(ushort)(0xf << iVar2) | (ushort)((param_4 & 0xf) << iVar2);

  }

  return;

}





/* screen_get_buffer @ 0x02324558 */



undefined4 screen_get_buffer(void)



{

  return DAT_023259ac/*0x02333DAC*/;

}





/* screen_load @ 0x02324560 */



void screen_load(undefined4 param_1)



{

  switch(param_1) {

  case 1:

    GXS_LoadBG0Scr(DAT_02325a0c/*0x02333DAC*//*0x02333DAC*/,0,DAT_02325a10);

    break;

  case 2:

    GXS_LoadBG1Scr(DAT_02325a0c,0,DAT_02325a10);

    break;

  case 4:

    GXS_LoadBG2Scr(DAT_02325a0c,0,DAT_02325a10);

    break;

  case 8:

    GXS_LoadBG3Scr(DAT_02325a0c,0,DAT_02325a10);

  }

  return;

}





/* screen_clear @ 0x023245C4 */



void screen_clear(void)



{

  MIi_CpuClearFast(0,DAT_02325a34/*0x02333DAC*//*0x02333DAC*/,DAT_02325a38);

  DC_StoreRange(DAT_02325a34,DAT_02325a38);

  return;

}





/* label_setup @ 0x023245EC */



void label_setup(int param_1,int param_2,int param_3,undefined4 param_4,int param_5,short *param_6,

                 int param_7,undefined4 param_8)



{

  short sVar1;

  int iVar2;

  undefined4 uVar3;

  int local_44;

  short *local_40;

  uint local_34;

  int local_30;

  undefined4 local_2c;

  undefined4 local_28;

  undefined4 local_24;

  int local_20;

  undefined4 local_1c;

  short local_18;

  short local_16;

  

  local_18 = *DAT_02325b88/*0x02330488*//*0x02330488*/;

  local_16 = DAT_02325b88[1];

  if (param_5 == DAT_02325b8c) {

    iVar2 = text_table_get_item(param_3,param_4);

    if (*(int *)(iVar2 + 8) == 0) {

      local_40 = &local_18;

    }

    else {

      local_40 = (short *)(param_3 + *(int *)(iVar2 + 8));

    }

  }

  else {

    local_40 = (short *)msg_get();

    if (*local_40 == 0) {

      local_40 = &local_18;

    }

  }

  if (param_6 != (short *)0x0) {

    local_40 = param_6;

  }

  text_item_get_bounds(param_3,param_4,&local_28,&local_24,&local_20,&local_1c,local_40);

  *(int *)(param_2 + 0x24) = param_1;

  *(int *)(param_2 + 0x20) = param_3;

  *(short *)(param_2 + 0x1a) = (short)param_5;

  *(short *)(param_2 + 0x1c) = (short)param_4;

  *(undefined1 *)(param_2 + 0x28) = 0;

  iVar2 = text_table_get_item(param_3,param_4);

  *(ushort *)(param_2 + 0x16) = (ushort)(((uint)*(ushort *)(iVar2 + 6) << 0x14) >> 0x1c);

  *(short *)(param_2 + 8) = (short)local_28;

  *(short *)(param_2 + 10) = (short)local_24;

  *(char *)(param_2 + 0xc) = (char)local_20;

  *(char *)(param_2 + 0xd) = (char)local_1c;

  if (param_7 == 0) {

    obj_shape_size(*(undefined4 *)(param_2 + 0x10),&local_30,&local_2c);

  }

  else {

    NNS_FndAppendListObject(param_1,param_2);

    *(undefined2 *)(param_2 + 0x14) = *(undefined2 *)(param_1 + 0xe);

    uVar3 = label_shape_for_size(local_20,local_1c);

    *(undefined4 *)(param_2 + 0x10) = uVar3;

    obj_shape_size(*(undefined4 *)(param_2 + 0x10),&local_30,&local_2c);

    sVar1 = _s32_div_f(local_20 + -1,local_30);

    *(short *)(param_2 + 0x18) = sVar1 + 1;

  }

  local_34 = (uint)*(ushort *)(param_2 + 0x14);

  for (local_44 = 0; local_44 < (int)(uint)*(ushort *)(param_2 + 0x18); local_44 = local_44 + 1) {

    iVar2 = label_draw_text_part(param_1,param_3,param_4,local_44 * local_30,0,local_30,local_2c,local_34,

                         local_28,local_24,local_40,param_8);

    local_34 = local_34 + iVar2;

  }

  if (param_7 != 0) {

    *(short *)(param_1 + 0xe) = (short)local_34;

  }

  return;

}





/* label_draw_text_part @ 0x02324740 */



void label_draw_text_part(int param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5,

                 uint param_6,uint param_7,int param_8,int param_9,int param_10,undefined4 param_11,

                 uint param_12)



{

  int iVar1;

  int iVar2;

  int iVar3;

  undefined4 uVar4;

  ushort *puVar5;

  int iVar6;

  undefined1 auStack_24 [16];

  

  iVar1 = _s32_div_f(param_6,8);

  iVar2 = _s32_div_f(param_7,8);

  iVar6 = (param_8 - (uint)*(ushort *)(param_1 + 0xc)) * 0x80;

  iVar3 = font_get_label();

  text_table_get_item(param_2,param_3);

  uVar4 = _s32_div_f(param_7 * param_6,2);

  MIi_CpuClearFast(0,*(int *)(param_1 + 0x14) + iVar6,uVar4);

  canvas_init(auStack_24,*(int *)(param_1 + 0x14) + iVar6,param_6 & 0xffff,param_7 & 0xffff,0,iVar3

              );

  puVar5 = (ushort *)text_table_get_item(param_2,param_3);

  if (param_12 == 0xffffffff) {

    param_12 = (uint)(byte)puVar5[3];

  }

  font_draw_text(iVar3 + (((uint)puVar5[3] << 0x10) >> 0x1c) * 0x20,auStack_24,

               *puVar5 & (ushort)DAT_02325cb0 |

               (ushort)((uint)(((((int)(short)*puVar5 << 0x14) >> 0x14) - (param_9 + param_4)) *

                              0x10000) >> 0x10) & (ushort)DAT_02325cb4,

               puVar5[1] & (ushort)DAT_02325cb0 |

               (ushort)((uint)(((((int)(short)puVar5[1] << 0x14) >> 0x14) - (param_10 + param_5)) *

                              0x10000) >> 0x10) & (ushort)DAT_02325cb4,(int)(char)puVar5[2],

               (int)*(char *)((int)puVar5 + 5),param_11,param_12);

  _s32_div_f(iVar2 * iVar1,4);

  return;

}





/* text_item_get_bounds @ 0x02324868 */



void text_item_get_bounds(undefined4 param_1,undefined4 param_2,undefined4 *param_3,undefined4 *param_4,

                 undefined4 *param_5,undefined4 *param_6,undefined4 param_7)



{

  undefined2 *puVar1;

  int iVar2;

  undefined4 uVar3;

  

  puVar1 = (undefined2 *)text_table_get_item();

  iVar2 = font_get_label();

  uVar3 = font_text_width(iVar2 + (((uint)(ushort)puVar1[3] << 0x10) >> 0x1c) * 0x20,param_7,

                       (int)*(char *)(puVar1 + 2));

  *param_5 = uVar3;

  iVar2 = font_get_label();

  uVar3 = font_text_height(iVar2 + (((uint)(ushort)puVar1[3] << 0x10) >> 0x1c) * 0x20,param_7,

                       (int)*(char *)((int)puVar1 + 5));

  *param_6 = uVar3;

  uVar3 = coord_align_x(*puVar1,*param_5);

  *param_3 = uVar3;

  uVar3 = coord_align_y(puVar1[1],*param_6);

  *param_4 = uVar3;

  return;

}





/* label_shape_for_size @ 0x023248DC */



undefined4 label_shape_for_size(int param_1,int param_2)



{

  int iVar1;

  int iVar2;

  undefined4 uVar3;

  

  iVar1 = _s32_div_f(param_1 + -1,8);

  iVar2 = _s32_div_f(param_2 + -1,8);

  iVar2 = iVar2 + 1;

  if (iVar1 + 1 < 3) {

    uVar3 = DAT_02325d8c;

    if (iVar2 < 3) {

      uVar3 = DAT_02325d88;

    }

  }

  else {

    uVar3 = DAT_02325d90;

    if (iVar1 + 1 < 5) {

      if ((2 < iVar2) && (uVar3 = DAT_02325d94, iVar2 < 5)) {

        uVar3 = DAT_02325d8c;

      }

    }

    else if ((2 < iVar2) && (uVar3 = DAT_02325d94, iVar2 < 5)) {

      uVar3 = DAT_02325d98;

    }

  }

  return uVar3;

}





/* obj_shape_size @ 0x0232494C */



void obj_shape_size(int param_1,undefined4 *param_2,int *param_3,undefined4 param_4)



{

  if (DAT_02325e60 < param_1) {

    if (DAT_02325e78 < param_1) {

      if (DAT_02325e80 < param_1) {

        if (param_1 == DAT_02325e88) {

          param_4 = 8;

          param_1 = 0x20;

        }

      }

      else if (param_1 < DAT_02325e80) {

        if (param_1 == DAT_02325e84) {

          param_4 = 0x10;

          param_1 = 0x10;

        }

      }

      else {

        param_4 = 0x20;

        param_1 = 8;

      }

    }

    else if (param_1 < DAT_02325e78) {

      if (param_1 < 1) {

        if (param_1 == 0) {

          param_4 = 8;

          param_1 = 8;

        }

      }

      else if (param_1 == DAT_02325e7c) {

        param_4 = 0x10;

        param_1 = 8;

      }

    }

    else {

      param_4 = 8;

      param_1 = 0x10;

    }

  }

  else if (param_1 < DAT_02325e60) {

    if (DAT_02325e64 < param_1) {

      if (DAT_02325e70 < param_1) {

        if (param_1 == DAT_02325e74) {

          param_4 = 0x40;

          param_1 = 0x20;

        }

      }

      else if (param_1 == DAT_02325e70) {

        param_4 = 0x40;

        param_1 = 0x40;

      }

    }

    else if (param_1 < DAT_02325e64) {

      if (DAT_02325e68 < param_1) {

        if (param_1 == DAT_02325e6c) {

          param_4 = 0x20;

          param_1 = 0x10;

        }

      }

      else if (param_1 == DAT_02325e68) {

        param_4 = 0x20;

        param_1 = 0x20;

      }

    }

    else {

      param_4 = 0x10;

      param_1 = 0x20;

    }

  }

  else {

    param_4 = 0x20;

    param_1 = 0x40;

  }

  *param_2 = param_4;

  *param_3 = param_1;

  return;

}





/* label_list_transfer @ 0x02324A3C */



void label_list_transfer(undefined4 param_1)



{

  int iVar1;

  

  iVar1 = 0;

  while (iVar1 = NNS_FndGetNextListObject(param_1,iVar1), iVar1 != 0) {

    if (*(char *)(iVar1 + 0x28) == '\0') {

      label_transfer(iVar1);

    }

  }

  return;

}





/* label_transfer @ 0x02324A6C */



void label_transfer(int param_1)



{

  undefined4 uVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  int local_20;

  int local_1c [2];

  

  iVar3 = ((uint)*(ushort *)(param_1 + 0x14) - (uint)*(ushort *)(*(int *)(param_1 + 0x24) + 0xc)) *

          0x80;

  iVar4 = (uint)*(ushort *)(param_1 + 0x14) * 0x80;

  obj_shape_size(*(undefined4 *)(param_1 + 0x10),&local_20,local_1c);

  uVar1 = _s32_div_f(local_1c[0] * local_20 * (uint)*(ushort *)(param_1 + 0x18),2);

  DC_StoreRange(*(int *)(*(int *)(param_1 + 0x24) + 0x14) + iVar3,uVar1);

  iVar2 = *(int *)(param_1 + 0x24);

  if (*(short *)(iVar2 + 0x10) == 0) {

    GXS_LoadOBJ(*(int *)(iVar2 + 0x14) + iVar3,iVar4,uVar1);

  }

  else {

    GX_LoadOBJ(*(int *)(iVar2 + 0x14) + iVar3,iVar4,uVar1);

  }

  *(undefined1 *)(param_1 + 0x28) = 1;

  return;

}





/* label_set_string_color @ 0x02324AD8 */



void label_set_string_color(int param_1,undefined4 param_2,undefined4 param_3)



{

  label_setup(*(undefined4 *)(param_1 + 0x24),param_1,*(undefined4 *)(param_1 + 0x20),

               *(undefined2 *)(param_1 + 0x1c),DAT_02325f4c,param_2,0,param_3);

  return;

}





/* label_set_string @ 0x02324B00 */



void label_set_string(int param_1,undefined4 param_2)



{

  label_setup(*(undefined4 *)(param_1 + 0x24),param_1,*(undefined4 *)(param_1 + 0x20),

               *(undefined2 *)(param_1 + 0x1c),DAT_02325f78,param_2,0,0xffffffff);

  return;

}





/* label_set_item @ 0x02324B2C */



void label_set_item(int param_1,undefined4 param_2,undefined4 param_3)



{

  label_setup(*(undefined4 *)(param_1 + 0x24),param_1,param_2,param_3,DAT_02325fa8,0,0,0xffffffff);

  return;

}





/* label_set_text @ 0x02324B5C */



void label_set_text(int param_1,undefined4 param_2,undefined4 param_3)



{

  undefined2 uVar1;

  

  uVar1 = text_get_item_index(param_3);

  label_setup(*(undefined4 *)(param_1 + 0x24),param_1,param_2,uVar1,param_3,0,0,0xffffffff);

  return;

}





/* label_add_item @ 0x02324B90 */



void label_add_item(void)



{

  label_setup();

  return;

}





/* label_add_text @ 0x02324BB4 */



void label_add_text(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)



{

  undefined4 uVar1;

  

  uVar1 = text_get_item_index(param_4);

  label_setup(param_1,param_2,param_3,uVar1,param_4,0,1,0xffffffff);

  return;

}





/* label_list_init @ 0x02324BE8 */



void label_list_init(int param_1,int param_2)



{

  undefined2 uVar1;

  

  NNS_FndInitList(param_1,0);

  msg_set_language(*DAT_02326070/*FW_LANG_FLAGS*/ & 7);

  uVar1 = (undefined2)((uint)(param_2 << 9) >> 0x10);

  *(undefined2 *)(param_1 + 0xc) = uVar1;

  *(undefined2 *)(param_1 + 0xe) = uVar1;

  MIi_CpuClearFast(0,*(undefined4 *)(param_1 + 0x14),DAT_02326074);

  return;

}





/* label_get_sub_list @ 0x02324C28 */



undefined4 label_get_sub_list(void)



{

  int ctx;

  

  ctx = DAT_02326088/*0x023343AC*//*0x023343AC*/;

  *(undefined2 *)(DAT_02326088 + 0x28) = 0;

  *(undefined4 *)(iVar1 + 0x2c) = DAT_0232608c/*0x023443DC*/;

  return DAT_02326090/*0x023343C4*/;

}





/* label_get_main_list @ 0x02324C44 */



void label_get_main_list(void)



{

  int ctx;

  

  ctx = DAT_023260a0/*0x023343AC*//*0x023343AC*/;

  *(undefined2 *)(DAT_023260a0 + 0x10) = 1;

  *(undefined4 *)(ctx + 0x14) = DAT_023260a4/*0x023343DC*/;

  return;

}





/* font_get_alt @ 0x02324C58 */



undefined4 font_get_alt(void)



{

  return DAT_023260ac/*0x023543FC*/;

}





/* font_get_label @ 0x02324C68 */



undefined4 font_get_label(void)



{

  return DAT_023260bc/*0x023543DC*/;

}





/* font_init_all @ 0x02324C70 */



void font_init_all(void)



{

  int iVar1;

  undefined2 *ctx;

  uint uVar3;

  

  font_init(DAT_02326108/*0x023543DC*//*0x023543DC*/,DAT_0232610c/*0x023A7E2C*/,DAT_02326110/*0x023A74A4*/);

  font_init(DAT_02326114/*0x023543FC*/,DAT_02326118/*0x023AA278*/,DAT_0232611c/*0x023A7680*/);

  font_init(DAT_02326120/*0x0235441C*/,DAT_02326124/*0x023A7D1C*/,DAT_02326128/*0x023A7458*/);

  font_init(DAT_0232612c/*0x0235443C*/,DAT_02326130/*0x023A7788*/,DAT_02326134/*0x023A73E4*/);

  ctx = DAT_02326138/*0x0233048C*/;

  iVar1 = DAT_02326108;

  for (i = 0; i < 4; i = i + 1) {

    font_set_default_glyph(iVar1 + i * 0x20,*ctx);

  }

  return;

}





/* msg_decode @ 0x02324CEC */



ushort * msg_decode(uint param_1,int param_2)



{

  ushort *ctx;

  byte *pbVar2;

  uint uVar3;

  

  pbVar2 = (byte *)(*(int *)(DAT_023261d0/*0x02354464*/ + param_2 * 8) +

                   *(int *)(*(int *)(DAT_023261d4/*0x02354460*/ + param_2 * 8) + (param_1 & DAT_023261d8) * 4));

  ctx = DAT_023261dc/*0x02354490*//*0x02354490*/;

  while( true ) {

    uVar3 = (uint)*pbVar2;

    if (uVar3 == 0) break;

    if (uVar3 < 0x80) {

      *i = (ushort)*pbVar2;

      pbVar2 = pbVar2 + 1;

    }

    else if (uVar3 < 0xe0) {

      if ((uVar3 & 0xe0) == 0xc0) {

        *i = (ushort)((uint)(((int)(uVar3 & 0x1c) >> 2) << 0x10) >> 8) |

                  (ushort)(((uVar3 & 3) << 0x16) >> 0x10) | pbVar2[1] & 0x3f;

        pbVar2 = pbVar2 + 2;

      }

    }

    else {

      *i = (ushort)(((uVar3 & 0xf) << 4 | (int)(uint)pbVar2[1] >> 2 & 0xfU) << 8) |

                (ushort)((pbVar2[1] & 3) << 6) | pbVar2[2] & 0x3f;

      pbVar2 = pbVar2 + 3;

    }

    i = i + 1;

  }

  *i = 0;

  return DAT_023261dc;

}





/* text_get_item_index @ 0x02324D90 */



undefined2 text_get_item_index(int param_1)



{

  return *(undefined2 *)(DAT_023261e8/*0x023304A8*/ + param_1 * 2);

}





/* msg_get @ 0x02324D9C */



void msg_get(undefined4 param_1)



{

                    /* WARNING: Could not recover jumptable at 0x023261f2. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_023261f8/*0x02324CED*/)(param_1,*DAT_023261f4/*0x0235445C*/);

  return;

}





/* msg_set_language @ 0x02324DAC */



void msg_set_language(undefined4 param_1)



{

  *DAT_02326204/*0x0235445C*/ = param_1;

  return;

}





/* msg_init @ 0x02324DB8 */



void msg_init(void)



{

  int ctx;

  undefined4 uVar2;

  undefined4 uVar3;

  int iVar4;

  undefined4 *puVar5;

  undefined4 *ctx;

  undefined4 local_28 [6];

  

  ctx = DAT_0232624c/*0x02354460*/;

  puVar5 = local_28;

  iVar4 = 3;

  ctx = DAT_02326248/*0x02330490*/;

  do {

    uVar2 = *ctx;

    uVar3 = ctx[1];

    ctx = ctx + 2;

    *puVar5 = uVar2;

    puVar5[1] = uVar3;

    puVar5 = puVar5 + 2;

    iVar4 = iVar4 + -1;

  } while (i != 0);

  i = 0;

  do {

    msg_parse_file(local_28[i],iVar1 + i * 8);

    i = i + 1;

  } while (i < 6);

  *DAT_02326254/*0x0235445C*/ = *DAT_02326250/*FW_LANG_FLAGS*/ & 7;

  return;

}





/* msg_parse_file @ 0x02324E08 */



void msg_parse_file(int param_1,undefined4 *param_2)



{

  int iVar1;

  int iVar2;

  int *piVar3;

  int iVar4;

  int iVar5;

  

  iVar4 = *(int *)(param_1 + 0xc);

  piVar3 = (int *)(param_1 + 0x20);

  *param_2 = 0;

  param_2[1] = 0;

  iVar2 = DAT_02326298;

  iVar1 = DAT_02326294;

  for (i = 0; i < iVar4; i = i + 1) {

    if (*piVar3 == iVar1) {

      *param_2 = piVar3 + 4;

    }

    else if (*piVar3 == iVar2) {

      param_2[1] = piVar3 + 2;

    }

    piVar3 = (int *)((int)piVar3 + piVar3[1]);

  }

  return;

}





/* popup_update @ 0x02324F34 */



void popup_update(void)



{

  int *ctx;

  int iVar2;

  

  popup_move_cursor();

  ctx = DAT_02326464/*0x02354890*//*0x02354890*/;

  if (-1 < DAT_02326464[5]) {

    iVar2 = DAT_02326464[7];

    if (iVar2 == 0) {

      iVar2 = DAT_02326464[4] + 1;

      DAT_02326464[4] = iVar2;

      if (iVar2 < 0x10) {

        iVar2 = _s32_div_f((0xf - iVar2) * 0x78);

        *DAT_02326464 = iVar2;

      }

      else {

        if (piVar1[6] == 1) {

          bar_enable();

        }

        piVar1 = DAT_02326464;

        DAT_02326464[4] = 0;

        piVar1[7] = 1;

      }

    }

    else if (iVar2 == 1) {

      iVar2 = DAT_02326464[6];

      if (iVar2 == 0) {

        iVar2 = DAT_02326464[4];

        DAT_02326464[4] = iVar2 + 1;

        if (0x78 < iVar2 + 1) {

          piVar1[4] = 0;

          piVar1[7] = 2;

        }

      }

      else if (iVar2 == 1) {

        DAT_02326464[4] = DAT_02326464[4] + 1;

        if ((piVar1[9] != 0) && (bar_disable(), piVar1 = DAT_02326464, 0x1e < DAT_02326464[4])) {

          DAT_02326464[4] = 0;

          piVar1[7] = 2;

        }

      }

      else if (((iVar2 == 2) &&

               (iVar2 = DAT_02326464[4], DAT_02326464[4] = iVar2 + 1, 0x1e < iVar2 + 1)) &&

              (piVar1[9] != 0)) {

        piVar1[4] = 0;

        piVar1[7] = 2;

      }

    }

    else if (iVar2 == 2) {

      iVar2 = DAT_02326464[4] + 1;

      DAT_02326464[4] = iVar2;

      if (iVar2 < 0x10) {

        iVar2 = _s32_div_f((0xf - iVar2) * 0x78);

        *DAT_02326464 = 0x78 - iVar2;

      }

      else {

        bar_enable();

        popup_reset();

      }

    }

  }

  return;

}





/* popup_is_open @ 0x02325018 */



bool popup_is_open(void)



{

  return *(int *)(DAT_02326478/*0x02354890*/ + 0x14) != -1;

}





/* popup_close_requested @ 0x0232502C */



undefined4 popup_close_requested(void)



{

  return *(undefined4 *)(DAT_02326484/*0x02354890*/ + 0x24);

}





/* popup_close @ 0x02325038 */



void popup_close(void)



{

  *(undefined4 *)(DAT_02326490/*0x02354890*/ + 0x24) = 1;

  return;

}





/* popup_open_string @ 0x02325044 */



void popup_open_string(undefined4 param_1,undefined4 param_2,undefined4 param_3)



{

  popup_prepare();

  label_set_string(DAT_023264ac/*0x023548C4*/,param_3);

  return;

}





/* popup_open @ 0x02325060 */



void popup_open(void)



{

  popup_prepare();

  label_set_text(DAT_023264cc/*0x023548C4*/,DAT_023264d0/*0x023A58E4*/,*(undefined4 *)(DAT_023264d4/*0x02354890*/ + 0x14));

  return;

}





/* popup_prepare @ 0x02325088 */



void popup_prepare(undefined4 param_1,int param_2)



{

  int ctx;

  

  bar_disable();

  popup_reset();

  ctx = DAT_02326504/*0x02354890*//*0x02354890*/;

  *(undefined4 *)(DAT_02326504 + 0x14) = param_1;

  *(int *)(iVar1 + 0x18) = param_2;

  if (param_2 == 2) {

    *(undefined4 *)(iVar1 + 4) = 0xfffffff2;

    *(undefined4 *)(iVar1 + 8) = 8;

  }

  return;

}





/* popup_draw @ 0x023250B8 */



void popup_draw(void)



{

  undefined4 uVar1;

  undefined4 uVar2;

  

  if (-1 < DAT_023265ec/*0x02354890*//*0x02354890*/[5]) {

    if (DAT_023265ec[6] == 2) {

      uVar1 = obj_get_sub_mgr();

      obj_draw_cell(uVar1,DAT_023265f0/*RUNTIME_0x023C0ED8*//*RUNTIME_0x023C0ED8*/,DAT_023265f4/*0x023A4DBC*//*0x023A4DBC*/,4,DAT_023265ec[3],*DAT_023265ec);

      label_draw(DAT_023265f8/*0x023548F0*/,0,*DAT_023265ec,0,0);

      label_draw(DAT_023265fc/*0x0235491C*/,0,*DAT_023265ec,0,0);

      ctx = touch_button_frame(DAT_02326600/*0x023548B8*//*0x023548B8*/,1);

      uVar2 = obj_get_sub_mgr();

      obj_draw_cell_pltt(uVar2,DAT_023265f0,DAT_023265f4,2,0,*DAT_023265ec,uVar1);

      uVar1 = touch_button_frame(DAT_02326600,0);

      uVar2 = obj_get_sub_mgr();

      obj_draw_cell_pltt(uVar2,DAT_023265f0,DAT_023265f4,3,0,*DAT_023265ec,uVar1);

    }

    label_draw(DAT_02326604/*0x023548C4*/,0,*DAT_023265ec + DAT_023265ec[1],0,0);

    uVar1 = obj_get_sub_mgr();

    obj_draw_cell(uVar1,DAT_023265f0,DAT_023265f4,1,0,*DAT_023265ec + DAT_023265ec[2]);

    uVar1 = obj_get_sub_mgr();

    obj_draw_cell(ctx,DAT_023265f0,DAT_023265f4,0,0,*DAT_023265ec + DAT_023265ec[1]);

  }

  return;

}





/* popup_init_labels @ 0x023251B8 */



void popup_init_labels(undefined4 param_1)



{

  label_add_text(param_1,DAT_02326648/*0x023548C4*/,DAT_0232664c/*0x023A58E4*//*0x023A58E4*/,0x5d);

  label_add_item(param_1,DAT_02326650/*0x023548F0*//*0x023548F0*/,DAT_0232664c,1);

  label_add_item(param_1,DAT_02326654/*0x0235491C*//*0x0235491C*/,DAT_0232664c,2);

  label_set_text(DAT_02326650,DAT_0232664c,0x35);

  label_set_text(DAT_02326654,DAT_0232664c,0x36);

  return;

}





/* popup_reset @ 0x02325208 */



void popup_reset(void)



{

  undefined4 *ctx;

  

  ctx = DAT_0232667c/*0x02354890*//*0x02354890*/;

  *DAT_0232667c = 0x78;

  ctx[5] = 0xffffffff;

  ctx[1] = 0;

  ctx[2] = 0;

  ctx[3] = 0;

  ctx[4] = 0;

  ctx[6] = 0;

  ctx[7] = 0;

  ctx[8] = 0;

  ctx[9] = 0;

                    /* WARNING: Could not recover jumptable at 0x02326678. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02326684/*0x023243D9*/)(DAT_02326680/*0x023548B8*/);

  return;

}





/* popup_init_bg @ 0x02325238 */



void popup_init_bg(void)



{

  undefined4 uVar1;

  

  *DAT_023266c4/*REG_SUB_BG3CNT*/ = *DAT_023266c4 & 0x43 | (ushort)DAT_023266c8;

  uVar1 = screen_get_buffer();

  MIi_CpuClearFast(DAT_023266cc,uVar1,DAT_023266d0);

  uVar1 = screen_get_buffer();

  DC_StoreRange(uVar1,DAT_023266d0);

  screen_load(8);

  return;

}





/* popup_move_cursor @ 0x02325284 */



void popup_move_cursor(void)



{

  int iVar1;

  uint uVar2;

  

  uVar2 = (uint)*(ushort *)(DAT_023266f8/*0x02330164*/ + *(int *)(DAT_023266f4/*0x02354890*//*0x02354890*/ + 0x20) * 2);

  iVar1 = *(int *)(DAT_023266f4 + 0xc);

  if (iVar1 < (int)uVar2) {

    *(int *)(DAT_023266f4 + 0xc) = iVar1 + 0x10;

    return;

  }

  if ((int)uVar2 < iVar1) {

    *(int *)(DAT_023266f4 + 0xc) = iVar1 + -0x10;

  }

  return;

}





/* bar_disable @ 0x023252AC */



void bar_disable(void)



{

  *(undefined4 *)(DAT_02326704/*0x02354948*/ + 8) = 0;

  return;

}





/* bar_enable @ 0x023252B8 */



void bar_enable(void)



{

  *(undefined4 *)(DAT_02326710/*0x02354948*/ + 8) = 1;

  return;

}





/* bar_is_shown @ 0x023252C4 */



undefined4 bar_is_shown(void)



{

  undefined4 uVar1;

  

  uVar1 = 1;

  if (((*DAT_0232672c/*0x02354948*//*0x02354948*/ & 1) != 0) || (DAT_0232672c[1] != 0x18)) {

    result = 0;

  }

  return result;

}





/* bar_show @ 0x02325390 */



void bar_show(void)



{

  *DAT_023267ec/*0x02354948*//*0x02354948*/ = *DAT_023267ec & 0xfffffffe;

  return;

}





/* bar_hide @ 0x023253A0 */



void bar_hide(void)



{

  *DAT_023267fc/*0x02354948*//*0x02354948*/ = *DAT_023267fc | 1;

  return;

}





/* bar_button_pushed @ 0x023253B0 */



undefined4 bar_button_pushed(int param_1)



{

  bool bVar1;

  int iVar2;

  int iVar3;

  undefined4 uVar4;

  

  if (((DAT_02326860/*0x02354948*//*0x02354948*/[2] == 0) || ((*DAT_02326860 & *(uint *)(DAT_0232685c/*0x02330168*/ + param_1 * 4)) == 0)) ||

     (*(int *)(DAT_02326858/*0x02354960*/ + param_1 * 0x40 + 8) != 0)) {

    bVar1 = false;

  }

  else {

    bVar1 = true;

  }

  iVar2 = touch_clicked(DAT_02326864/*0x02354954*/,*(undefined2 *)(DAT_02326868/*0x02330174*/ + param_1 * 8));

  iVar3 = input_key_triggered(*(undefined2 *)(DAT_0232686c/*0x02330176*/ + param_1 * 8));

  if ((bVar1) && ((iVar2 != 0 || (iVar3 != 0)))) {

    uVar4 = 1;

  }

  else {

    uVar4 = 0;

  }

  return uVar4;

}





/* bar_update @ 0x02325444 */



void bar_update(void)



{

  int *piVar1;

  int iVar2;

  

  if ((*DAT_02326934/*0x02354948*//*0x02354948*/ & 1) == 0) {

    if (DAT_02326934[1] != 0x18) {

      DAT_02326934[1] = DAT_02326934[1] + 2;

    }

  }

  else if (DAT_02326934[1] != 0) {

    DAT_02326934[1] = DAT_02326934[1] - 2;

  }

  i = 0;

  do {

    piVar1 = (int *)(DAT_02326938/*0x02354960*/ + i * 0x40);

    if (piVar1[4] == 0) {

      if (piVar1[2] != 0) {

        piVar1[2] = piVar1[2] + -2;

      }

    }

    else if (piVar1[2] == 0x18) {

      if ((*DAT_02326934 & *(uint *)(DAT_0232693c/*0x02330168*/ + i * 4)) == 0) {

        piVar1[3] = 0;

      }

      else {

        piVar1[3] = 1;

      }

      if (piVar1[1] != -1) {

        *piVar1 = piVar1[1];

        label_set_text(piVar1 + 5,DAT_02326940/*0x023A582C*/,*piVar1);

        piVar1[1] = -1;

      }

      piVar1[4] = 0;

    }

    else {

      piVar1[2] = piVar1[2] + 2;

    }

    i = i + 1;

  } while (i < 2);

  touch_update(DAT_02326944/*0x02354954*/,DAT_02326948/*0x023A4834*/);

  return;

}





/* bar_draw @ 0x023254FC */



void bar_draw(void)



{

  undefined4 uVar1;

  int iVar2;

  int i;

  int iVar4;

  undefined4 local_24;

  

  uVar1 = obj_get_sub_mgr();

  i = 0;

  do {

    iVar2 = DAT_023269f8/*0x02354960*/ + i * 0x40;

    if ((*(int *)(iVar2 + 0xc) != 0) && (*(int *)(iVar2 + 8) != 0x18)) {

      iVar4 = *(int *)(DAT_023269fc/*0x02354948*//*0x02354948*/ + 4) + *(int *)(iVar2 + 8);

      if (*(int *)(DAT_023269fc + 8) == 0) {

        local_24 = 2;

      }

      else {

        local_24 = touch_button_frame(DAT_02326a00/*0x02354954*/,*(undefined2 *)(DAT_02326a04/*0x02330170*//*0x02330170*/ + i * 8 + 4));

      }

      label_draw(iVar2 + 0x14,0,iVar4,0,0);

      obj_draw_cell_pltt(uVar1,DAT_02326a08/*RUNTIME_0x023C0ED8*//*RUNTIME_0x023C0ED8*/,DAT_02326a0c/*0x023A4D1C*//*0x023A4D1C*/,*(undefined2 *)(DAT_02326a04 + i * 8),0,iVar4

                   ,local_24);

    }

    i = i + 1;

  } while (i < 2);

  obj_draw_cell(uVar1,DAT_02326a08,DAT_02326a0c,0,0,-*(int *)(DAT_023269fc + 4));

  obj_draw_cell(uVar1,DAT_02326a08,DAT_02326a0c,1,0,*(undefined4 *)(DAT_023269fc + 4));

  return;

}





/* bar_init_labels @ 0x023255C0 */



void bar_init_labels(undefined4 param_1)



{

  int i;

  int iVar2;

  

  i = 0;

  do {

    iVar2 = DAT_02326a50/*0x02354960*//*0x02354960*/ + i * 0x40;

    label_add_text(param_1,iVar2 + 0x14,DAT_02326a54/*0x023A582C*//*0x023A582C*/,*(undefined2 *)(DAT_02326a58/*0x02330170*/ + i * 8 + 2));

    label_set_text(iVar2 + 0x14,DAT_02326a54,*(undefined4 *)(DAT_02326a50 + i * 0x40));

    i = i + 1;

  } while (i < 2);

  return;

}





/* bar_setup @ 0x0232560C */



void bar_setup(uint param_1,uint param_2,uint param_3)



{

  uint *puVar1;

  int iVar2;

  int i;

  

  i = 0;

  do {

    iVar2 = DAT_02326acc/*0x02354960*/ + i * 0x40;

    *(undefined4 *)(iVar2 + 4) = 0xffffffff;

    *(undefined4 *)(iVar2 + 0x10) = 0;

    if ((param_3 & *(uint *)(DAT_02326ad0/*0x02330168*/ + i * 4)) == 0) {

      *(undefined4 *)(iVar2 + 0xc) = 0;

      *(undefined4 *)(iVar2 + 8) = 0x18;

    }

    else {

      *(undefined4 *)(iVar2 + 0xc) = 1;

      *(undefined4 *)(iVar2 + 8) = 0;

    }

    ctx = DAT_02326ad4/*0x02354948*//*0x02354948*/;

    i = i + 1;

  } while (i < 2);

  DAT_02326ad4[6] = param_1;

  ctx[0x16] = param_2;

  *ctx = param_3;

  if ((param_3 & 1) == 0) {

    ctx[1] = 0x18;

  }

  else {

    ctx[1] = 0;

  }

  DAT_02326ad4[2] = 1;

  touch_reset(DAT_02326ad8/*0x02354954*/);

  return;

}





/* bg_draw_text_page @ 0x0232568C */



void bg_draw_text_page(undefined4 param_1,undefined4 param_2)



{

  uint uVar1;

  undefined4 uVar2;

  uint uVar3;

  int iVar4;

  undefined4 uVar5;

  

  iVar4 = 0;

  uVar5 = 0;

  switch(param_2) {

  case 1:

    iVar4 = G2S_GetBG0ScrPtr();

    uVar5 = G2S_GetBG0CharPtr();

    break;

  case 2:

    iVar4 = G2S_GetBG1ScrPtr();

    uVar5 = G2S_GetBG1CharPtr();

    break;

  case 4:

    iVar4 = G2S_GetBG2ScrPtr();

    uVar5 = G2S_GetBG2CharPtr();

    break;

  case 8:

    iVar4 = G2S_GetBG3ScrPtr();

    uVar5 = G2S_GetBG3CharPtr();

  }

  uVar1 = DAT_02326b78;

  i = 0;

  do {

    *(short *)(iVar4 + i * 2) = (short)i;

    i = i + 1 & 0xffff;

  } while (i < uVar1);

  uVar2 = font_get_label();

  canvas_init(DAT_02326b7c/*0x023549E0*//*0x023549E0*/,uVar5,DAT_02326b80,0xc0,0,uVar2);

  text_table_draw_all(DAT_02326b7c,param_1);

  return;

}





/* boot_info_get @ 0x02325734 */



undefined4 boot_info_get(void)



{

  return DAT_02326b88/*0x023549F0*/;

}





/* boot_info_init @ 0x0232573C */



void boot_info_init(void)



{

  uint *ctx;

  uint uVar2;

  

  ctx = DAT_02326ba4/*0x023549F0*//*0x023549F0*/;

  *DAT_02326ba4 = 0;

  ctx[1] = 0;

  uVar2 = DAT_02326ba8;

  *ctx = DAT_02326ba8;

  *ctx = uVar2 | DAT_02326bac;

  return;

}





/* boot_info_check_agb_start @ 0x02325760 */



void boot_info_check_agb_start(void)



{

  ushort *keys;

  uint uVar2;

  uint *sysinfo;

  uint uVar4;

  uint uVar5;

  int iVar6;

  

  sysinfo = (uint *)boot_info_get();

  uVar2 = DAT_02326c80;

  keys = DAT_02326c78/*REG_KEYINPUT*/;

  uVar5 = ((*DAT_02326c78 | *DAT_02326c7c) ^ DAT_02326c80) & DAT_02326c80 & 0xffff;

  uVar4 = *puVar3;

  if (-1 < (int)(uVar4 << 0x19)) {

    if (((int)(uVar4 << 0x17) < 0) && ((uVar5 & DAT_02326c84/*REG_SUB_BG2CNT*/) == DAT_02326c84)) {

      *puVar3 = uVar4 | 0x10;

    }

    else if (((int)((uint)*DAT_02326c88/*FW_LANG_FLAGS*/ << 0x19) < 0) &&

            (((*DAT_02326c8c & 1) != 0 && (-1 < (int)(*puVar3 << 0x1c))))) {

      if ((*DAT_02326c8c & 2) == 0) {

        *puVar3 = *puVar3 | 0x10;

      }

      else {

        i = 0;

        do {

          if ((uVar5 & 2) == 0) {

            return;

          }

          SVC_WaitVBlankIntr();

          uVar5 = ((*keys | *DAT_02326c7c) ^ uVar2) & uVar2 & 0xffff;

          i = i + 1;

        } while (i < 0x1e);

        *puVar3 = *puVar3 | 0x10;

      }

    }

  }

  return;

}





/* boot_info_compute @ 0x02325840 */



void boot_info_compute(void)



{

  bool bVar1;

  ushort *lang_flags;

  uint *sysinfo;

  uint keys;

  int iVar5;

  uint uVar6;

  

  sysinfo = (uint *)boot_info_get();

  lang_flags = DAT_02326e34/*FW_LANG_FLAGS*//*FW_LANG_FLAGS*/;

  keys = ((*DAT_02326e28/*REG_KEYINPUT*/ | *DAT_02326e2c) ^ DAT_02326e30) & DAT_02326e30;

  *sysinfo = *sysinfo & 0xfffffffb | (((uint)*DAT_02326e34 << 0x16) >> 0x1f) << 2;

  uVar6 = (uint)*lang_flags;

  *sysinfo = *sysinfo & 0xfffffffe |

            (uint)(-1 < (int)(uVar6 << 0x15 &

                             uVar6 << 0x11 & uVar6 << 0x14 & uVar6 << 0x12 & uVar6 << 0x10));

  *sysinfo = *sysinfo & 0xfffffffd | (((uint)*DAT_02326e34 << 0x12) >> 0x1f) << 1;

  uVar6 = *sysinfo;

  *sysinfo = uVar6 & DAT_02326e38 | (uVar6 & 1 | (uVar6 << 0x1d) >> 0x1f) << 8;

  *sysinfo = *sysinfo & 0xfffffff7 | (uint)((keys & 8) != 0) << 3;

  iVar5 = 0;

  bVar1 = false;

  if (((*DAT_02326e3c & 2) != 0) && ((int)(*sysinfo << 0x17) < 0)) {

    bVar1 = true;

  }

  if ((bVar1) && ((keys & 0xffff & DAT_02326e40) == DAT_02326e40)) {

    iVar5 = 1;

  }

  *sysinfo = *sysinfo & 0xffffffbf | iVar5 << 6;

  keys = 0;

  if ((*DAT_02326e3c & 2) != 0) {

    bVar1 = false;

    if (((*DAT_02326e3c & 2) != 0) && ((int)((uint)*DAT_02326e44 << 0x1d) < 0)) {

      bVar1 = true;

    }

    if (bVar1) {

      keys = 1;

    }

  }

  *sysinfo = *sysinfo & 0xffffffbf | ((*sysinfo << 0x19) >> 0x1f | keys) << 6;

  iVar5 = 0;

  bVar1 = false;

  if (((int)((uint)*DAT_02326e34 << 0x19) < 0) && ((*DAT_02326e3c & 2) != 0)) {

    bVar1 = true;

  }

  if ((bVar1) && (-1 < (int)(*sysinfo << 0x1c))) {

    iVar5 = 1;

  }

  *sysinfo = *sysinfo & 0xffffffdf | iVar5 << 5;

  return;

}





/* str_put_number @ 0x023259F8 */



undefined2 * str_put_number(undefined2 *param_1,int param_2)



{

  if (param_2 < 10) {

    *param_1 = *(undefined2 *)(DAT_02326e6c/*0x02330180*/ + param_2 * 2);

    param_1[1] = 0;

    param_1 = param_1 + 1;

  }

  else {

    param_1 = (undefined2 *)str_put_two_digits();

  }

  return param_1;

}





/* str_put_two_digits @ 0x02325A20 */



undefined2 * str_put_two_digits(undefined2 *param_1,undefined4 param_2)



{

  undefined4 uVar1;

  int extraout_r1;

  int extraout_r1_00;

  

  uVar1 = _s32_div_f(param_2,10);

  _s32_div_f(uVar1,10);

  *param_1 = *(undefined2 *)(DAT_02326eac/*0x02330180*//*0x02330180*/ + extraout_r1 * 2);

  _s32_div_f(param_2,10);

  param_1[1] = *(undefined2 *)(DAT_02326eac + extraout_r1_00 * 2);

  param_1[2] = 0;

  return param_1 + 2;

}





/* alarm_show_message @ 0x02325A60 */



void alarm_show_message(int param_1)



{

  ushort uVar1;

  int iVar2;

  int i;

  int j;

  ushort local_220 [2];

  undefined1 auStack_21c [4];

  ushort local_218 [258];

  

  j = 0;

  __clear(local_218,DAT_02326f1c);

  iVar2 = msg_get(0x39);

  str_put_two_digits(local_220,**(undefined1 **)(param_1 + 0x10));

  str_put_two_digits(auStack_21c,*(undefined1 *)(*(int *)(param_1 + 0x10) + 1));

  i = 0;

  while( true ) {

    uVar1 = *(ushort *)(iVar2 + i * 2);

    if ((uVar1 == 0) || (DAT_02326f24 <= i)) break;

    if (uVar1 == DAT_02326f20) {

      local_218[i] = local_220[j];

      j = j + 1;

    }

    else {

      local_218[i] = uVar1;

    }

    i = i + 1;

  }

  popup_open_string(0x39,1,local_218);

  return;

}





/* mode_fade_out @ 0x02325AD8 */



void mode_fade_out(int *param_1)



{

  short sVar1;

  int iVar2;

  

  iVar2 = *param_1;

  if (iVar2 == 0) {

    G2x_SetBlendAlpha_(DAT_02326fa4/*REG_SUB_BLDCNT*//*REG_SUB_BLDCNT*/,param_1[3],param_1[2],0x10,0);

    *param_1 = *param_1 + 1;

  }

  else if (iVar2 < 0x10) {

    sVar1 = _s32_div_f(iVar2 << 4,0xf);

    *DAT_02326fa8/*REG_SUB_BLDALPHA*/ = 0x10U - sVar1 | sVar1 << 8;

    *param_1 = *param_1 + 1;

  }

  else {

    *param_1 = 0;

    param_1[0xe] = param_1[0xe] & 0xfffffffb;

    param_1[0xe] = param_1[0xe] | 0x10;

    *DAT_02326fac/*REG_SUB_DISPCNT*//*REG_SUB_DISPCNT*/ = *DAT_02326fac & DAT_02326fb0 | param_1[2] << 8;

    *DAT_02326fa4 = 0;

    bar_hide();

    param_1[0xc] = 0;

  }

  return;

}





/* alarm_ring_input @ 0x02325B64 */



uint alarm_ring_input(undefined4 param_1,undefined4 *param_2)



{

  int iVar1;

  uint result;

  

  result = 0;

  G2x_SetBlendAlpha_(DAT_02327068/*REG_SUB_BLDCNT*/,0x10,param_2[3],0x10,0);

  iVar1 = popup_is_open();

  if (iVar1 == 0) {

    result = (uint)(param_2[0xe] << 0x1a) >> 0x1f;

    *param_2 = 0;

    param_2[1] = 0;

    param_2[0xc] = 0;

  }

  else {

    iVar1 = popup_close_requested();

    if (iVar1 == 0) {

      iVar1 = bar_button_pushed(0);

      if (iVar1 == 0) {

        iVar1 = bar_button_pushed(1);

        if (iVar1 == 0) {

          iVar1 = alarm_snooze_reached(param_2);

          if (iVar1 != 0) {

            param_2[1] = 0;

            alarm_set_snooze(param_2,5);

            popup_close();

            param_2[0xd] = 4;

          }

        }

        else {

          param_2[1] = 0;

          alarm_set_snooze(param_2,5);

          snd_play_se(0x20);

          popup_close();

          param_2[0xd] = 4;

        }

      }

      else {

        snd_play_se(0x1b);

        popup_close();

        alarm_view_show(0);

        param_2[0xe] = param_2[0xe] | 0x20;

        param_2[0xd] = 9;

        power_cancel_alarm();

        rumble_pattern_stop();

      }

    }

  }

  return result;

}





/* alarm_fade_to_message @ 0x02325C1C */



void alarm_fade_to_message(int *param_1)



{

  short sVar1;

  int iVar2;

  

  iVar2 = *param_1;

  if (iVar2 == 0) {

    G2x_SetBlendAlpha_(DAT_023270d4/*REG_SUB_BLDCNT*/,0x10,param_1[3],0x10,0);

    *param_1 = *param_1 + 1;

  }

  else if (iVar2 < 0x10) {

    sVar1 = _s32_div_f(iVar2 << 4,0xf);

    *DAT_023270d8/*REG_SUB_BLDALPHA*/ = 0x10U - sVar1 | sVar1 << 8;

    *param_1 = *param_1 + 1;

  }

  else {

    *param_1 = 0;

    param_1[0xe] = param_1[0xe] & 0xfffffffd;

    popup_open(0x38,1);

    bar_hide();

    param_1[0xc] = 8;

  }

  return;

}





/* alarm_ringing @ 0x02325C8C */



void alarm_ringing(undefined4 *param_1)



{

  byte bVar1;

  uint uVar2;

  int iVar3;

  int iVar4;

  

  iVar4 = param_1[6] + param_1[5] * 0x3c;

  uVar2 = (uint)*(byte *)param_1[4];

  bVar1 = ((byte *)param_1[4])[1];

  if ((uint)param_1[5] < uVar2) {

    iVar4 = iVar4 + DAT_023271fc;

  }

  iVar3 = input_key_triggered(DAT_02327200);

  if ((iVar3 == 0) && (iVar3 = input_is_touching(), iVar3 == 0)) {

    if (iVar4 < (int)((uint)bVar1 + uVar2 * 0x3c + 0x3c)) {

      if ((int)(param_1[0xe] << 0x1c) < 0) {

        iVar4 = alarm_snooze_reached(param_1);

        if (iVar4 != 0) {

          alarm_set_snooze(param_1,5);

          *param_1 = 0;

          param_1[1] = 0;

          param_1[0xe] = param_1[0xe] & 0xfffffff7;

          snd_stop_seq(param_1 + 0xb);

          rumble_pattern_stop();

        }

      }

      else {

        mode_count_idle(param_1);

        iVar4 = alarm_snooze_reached(param_1);

        if (iVar4 != 0) {

          alarm_set_snooze(param_1,1);

          *param_1 = 0;

          param_1[1] = 0;

          param_1[0xe] = param_1[0xe] | 8;

          backlight_restore(param_1);

          snd_play_seq(0x27,param_1 + 0xb);

          rumble_pattern_start(2,0);

        }

      }

    }

    else {

      *param_1 = 0;

      param_1[1] = 0;

      param_1[0xe] = param_1[0xe] & 0xfffffffb;

      param_1[0xc] = 5;

      label_set_text(param_1 + 0xf,DAT_02327204/*0x023A5924*/,0x5e);

      alarm_view_set_mode(0);

      snd_stop_seq(param_1 + 0xb);

      rumble_pattern_stop();

      power_stop_alarm_ring();

      power_set_alarm(param_1);

    }

  }

  else {

    alarm_set_snooze(param_1,1);

    backlight_restore(param_1);

    snd_stop_seq(param_1 + 0xb);

    rumble_pattern_stop();

    *param_1 = 0;

    param_1[1] = 0;

    param_1[0xc] = 7;

    snd_play_se(0x28);

  }

  return;

}





/* alarm_waiting @ 0x02325DB8 */



void alarm_waiting(undefined4 *param_1)



{

  int iVar1;

  

  iVar1 = input_key_triggered(DAT_023272ac);

  if ((iVar1 == 0) && (iVar1 = input_is_touching(), iVar1 == 0)) {

    mode_count_idle(param_1);

    if ((param_1[5] == (uint)*(byte *)param_1[4]) && (param_1[6] == (uint)((byte *)param_1[4])[1]))

    {

      alarm_set_snooze(param_1,1);

      alarm_view_set_mode(1);

      backlight_restore(param_1);

      label_set_text(param_1 + 0xf,DAT_023272b0/*0x023A5924*/,0x5f);

      param_1[0xe] = param_1[0xe] | 8;

      param_1[0xe] = param_1[0xe] | 4;

      *param_1 = 0;

      param_1[1] = 0;

      param_1[0xc] = 6;

      snd_play_seq(0x27,param_1 + 0xb);

      rumble_pattern_start(2,0);

      power_alarm_intr();

    }

  }

  else {

    alarm_set_snooze(param_1,1);

    snd_play_se(0x28);

    backlight_restore(param_1);

    param_1[0xc] = 7;

    *param_1 = 0;

    param_1[1] = 0;

  }

  return;

}





/* alarm_fade_in_message @ 0x02325E64 */



void alarm_fade_in_message(int *param_1)



{

  ushort uVar1;

  int iVar2;

  

  iVar2 = bar_is_shown();

  if (iVar2 != 0) {

    iVar2 = *param_1;

    if (iVar2 == 0) {

      G2x_SetBlendAlpha_(DAT_02327334/*REG_SUB_BLDCNT*/,0x10,param_1[3],0,0x10);

      param_1[0xe] = param_1[0xe] | 2;

      *param_1 = *param_1 + 1;

    }

    else if (iVar2 < 0x10) {

      uVar1 = _s32_div_f(iVar2 << 4,0xf);

      *DAT_02327338/*REG_SUB_BLDALPHA*/ = uVar1 | (0x10 - uVar1) * 0x100;

      *param_1 = *param_1 + 1;

    }

    else {

      *param_1 = 0;

      if (param_1[0xe] << 0x1d < 0) {

        param_1[0xe] = param_1[0xe] & 0xfffffff7;

        param_1[0xc] = 6;

      }

      else {

        power_set_alarm(param_1);

        param_1[0xc] = 5;

      }

    }

  }

  return;

}





/* alarm_fade_in_planes @ 0x02325EEC */



void alarm_fade_in_planes(int *param_1)



{

  ushort uVar1;

  int iVar2;

  

  iVar2 = *param_1;

  if (iVar2 == 0) {

    *DAT_023273a4/*REG_SUB_DISPCNT*//*REG_SUB_DISPCNT*/ = *DAT_023273a4 & DAT_023273a8 | (param_1[2] | param_1[3]) << 8;

    G2x_SetBlendAlpha_(DAT_023273ac/*REG_SUB_BLDCNT*/,param_1[3],param_1[2],0,0x10);

    *param_1 = *param_1 + 1;

  }

  else if (iVar2 < 0x10) {

    uVar1 = _s32_div_f(iVar2 << 4,0xf);

    *DAT_023273b0/*REG_SUB_BLDALPHA*/ = uVar1 | (0x10 - uVar1) * 0x100;

    *param_1 = *param_1 + 1;

  }

  else {

    *param_1 = 0;

    param_1[0xc] = 4;

  }

  return;

}





/* alarm_ask_on_off @ 0x02325F64 */



void alarm_ask_on_off(undefined4 param_1,int param_2)



{

  int iVar1;

  

  iVar1 = popup_is_open();

  if (iVar1 == 0) {

    *(undefined4 *)(param_2 + 0x30) = 0;

    *(undefined4 *)(param_2 + 0x34) = 3;

  }

  else {

    iVar1 = popup_close_requested();

    if (iVar1 == 0) {

      iVar1 = bar_button_pushed(0);

      if (iVar1 == 0) {

        iVar1 = bar_button_pushed(1);

        if (iVar1 != 0) {

          snd_play_se(0x20);

          *(uint *)(param_2 + 0x38) = *(uint *)(param_2 + 0x38) & 0xfffffffe;

          popup_close();

          rumble_pattern_pause();

        }

      }

      else {

        snd_play_se(0x1a);

        *(uint *)(param_2 + 0x38) = *(uint *)(param_2 + 0x38) & 0xfffffffe | 1;

        popup_close();

        rumble_pattern_resume();

      }

    }

  }

  return;

}





/* mode_ask_confirm @ 0x02325FCC */



uint mode_ask_confirm(undefined4 param_1,int param_2)



{

  int iVar1;

  uint result;

  

  result = 0;

  iVar1 = popup_is_open();

  if (iVar1 == 0) {

    result = (uint)(*(int *)(param_2 + 0x38) << 0x1a) >> 0x1f;

    label_set_text(param_2 + 0x3c,DAT_0232749c/*0x023A5924*/,0x5e);

    *(undefined4 *)(param_2 + 0x30) = 0;

  }

  else {

    iVar1 = popup_close_requested();

    if (iVar1 == 0) {

      iVar1 = bar_button_pushed(0);

      if (iVar1 == 0) {

        iVar1 = bar_button_pushed(1);

        if (iVar1 != 0) {

          snd_play_se(0x20);

          *(uint *)(param_2 + 0x38) = *(uint *)(param_2 + 0x38) | 0x20;

          popup_close();

        }

      }

      else {

        snd_play_se(0x1b);

        popup_close();

        iVar1 = CTRDG_IsBitID(1);

        if (iVar1 == 0) {

          *(undefined4 *)(param_2 + 0x34) = 3;

        }

        else {

          *(undefined4 *)(param_2 + 0x34) = 2;

        }

      }

    }

  }

  return result;

}





/* mode_init @ 0x02326050 */



void mode_init(undefined4 *param_1,undefined4 param_2,undefined4 param_3)



{

  param_1[4] = DAT_023274bc/*FW+0x52*/;

  param_1[2] = param_2;

  param_1[3] = param_3;

  param_1[0xe] = param_1[0xe] | 0x10;

  *param_1 = 0;

  param_1[1] = 0;

                    /* WARNING: Could not recover jumptable at 0x023274ba. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_023274c0/*0x023236D9*/)(param_1 + 0xb);

  return;

}





/* alarm_update_elapsed @ 0x02326074 */



void alarm_update_elapsed(int param_1)



{

  ushort uVar1;

  int iVar2;

  undefined4 uVar3;

  uint uVar4;

  int iVar5;

  int i;

  ushort local_220 [2];

  undefined1 auStack_21c [4];

  ushort local_218 [258];

  

  uVar4 = *(uint *)(param_1 + 0x38);

  if ((int)(uVar4 << 0x1d) < 0) {

    if (*(int *)(param_1 + 0x1c) == 0) {

      if (-1 < (int)(uVar4 << 0x1b)) {

        __clear(local_218,DAT_02327580);

        iVar2 = msg_get(0x60);

        i = 0;

        uVar4 = (uint)**(byte **)(param_1 + 0x10);

        i = (*(int *)(param_1 + 0x18) - (uint)(*(byte **)(param_1 + 0x10))[1]) +

                (*(uint *)(param_1 + 0x14) - uVar4) * 0x3c;

        if (*(uint *)(param_1 + 0x14) < uVar4) {

          i = i + DAT_02327584;

        }

        uVar3 = _s32_div_f(i,0x3c);

        str_put_two_digits(local_220,uVar3);

        _s32_div_f(i,0x3c);

        str_put_two_digits(auStack_21c);

        i = 0;

        while( true ) {

          uVar1 = *(ushort *)(iVar2 + i * 2);

          if ((uVar1 == 0) || (DAT_0232758c <= i)) break;

          if (uVar1 == DAT_02327588) {

            local_218[i] = local_220[i];

            i = i + 1;

          }

          else {

            local_218[i] = uVar1;

          }

          i = i + 1;

        }

        label_set_string(param_1 + 0x3c,local_218);

        *(uint *)(param_1 + 0x38) = *(uint *)(param_1 + 0x38) | 0x10;

      }

    }

    else {

      *(uint *)(param_1 + 0x38) = uVar4 & 0xffffffef;

    }

  }

  return;

}





/* mode_count_idle @ 0x02326140 */



void mode_count_idle(int param_1)



{

  if (DAT_023275ac < *(int *)(param_1 + 4)) {

    backlight_dim();

  }

  else {

    *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + 1;

  }

  return;

}





/* backlight_dim @ 0x02326160 */



void backlight_dim(void)



{

  int *piVar1;

  uint *puVar2;

  

  sysinfo = (int *)boot_info_get();

  if (*piVar1 << 0x15 < 0) {

    PMi_WriteRegister(4,0);

  }

  puVar2 = (uint *)boot_info_get();

  *puVar2 = *puVar2 & DAT_023275dc;

  return;

}





/* backlight_restore @ 0x02326190 */



void backlight_restore(void)



{

  int *piVar1;

  uint *puVar2;

  

  sysinfo = (int *)boot_info_get();

  if (*piVar1 << 0x16 < 0) {

    sysinfo = (int *)boot_info_get();

    if (-1 < *piVar1 << 0x15) {

      backlight_on();

    }

  }

  psysinfo = (uint *)boot_info_get();

  *puVar2 = *puVar2 | DAT_02327618;

  return;

}





/* alarm_set_snooze @ 0x023261CC */



void alarm_set_snooze(int param_1,int param_2)



{

  uint uVar1;

  int *piVar2;

  

  piVar2 = (int *)(param_1 + 0x20);

  *piVar2 = *(int *)(param_1 + 0x14);

  *(undefined4 *)(param_1 + 0x24) = *(undefined4 *)(param_1 + 0x18);

  *(undefined4 *)(param_1 + 0x28) = *(undefined4 *)(param_1 + 0x1c);

  uVar1 = *(int *)(param_1 + 0x24) + param_2;

  if (uVar1 < 0x3c) {

    *(uint *)(param_1 + 0x24) = uVar1;

  }

  else {

    if (*(int *)(param_1 + 0x20) == 0x17) {

      *(undefined4 *)(param_1 + 0x20) = 0;

    }

    else {

      *piVar2 = *piVar2 + 1;

    }

    *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x24) + param_2 + -0x3c;

  }

  return;

}





/* alarm_snooze_reached @ 0x02326210 */



undefined4 alarm_snooze_reached(int param_1)



{

  if (((*(int *)(param_1 + 0x20) == *(int *)(param_1 + 0x14)) &&

      (*(int *)(param_1 + 0x24) == *(int *)(param_1 + 0x18))) &&

     (*(int *)(param_1 + 0x28) == *(int *)(param_1 + 0x1c))) {

    return 1;

  }

  return 0;

}





/* date_get_short_format @ 0x02326230 */



void date_get_short_format(undefined4 param_1)



{

  switch(*DAT_023276c8/*FW_LANG_FLAGS*/ & 7) {

  default:

    wcscpy(param_1,DAT_023276cc/*0x023305F0*/);

    break;

  case 2:

  case 4:

  case 5:

    wcscpy(param_1,DAT_023276d4/*0x0233060C*/);

    break;

  case 3:

    wcscpy(param_1,DAT_023276d0/*0x023305FC*/);

  }

  return;

}





/* date_get_long_format @ 0x02326288 */



void date_get_long_format(undefined4 param_1)



{

  switch(*DAT_02327728/*FW_LANG_FLAGS*/ & 7) {

  default:

    wcscpy(param_1,DAT_0232772c/*0x02330618*/);

    break;

  case 1:

    wcscpy(param_1,DAT_02327730/*0x02330630*/);

    break;

  case 2:

  case 4:

  case 5:

    wcscpy(param_1,DAT_02327738/*0x02330660*/);

    break;

  case 3:

    wcscpy(param_1,DAT_02327734/*0x02330648*/);

  }

  return;

}





/* date_fill_format @ 0x023262EC */



void date_fill_format(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)



{

  int iVar1;

  undefined1 auStack_28 [8];

  undefined1 auStack_20 [8];

  undefined1 auStack_18 [8];

  

  str_put_two_digits(auStack_18);

  str_put_two_digits(auStack_20,param_3);

  str_put_two_digits(auStack_28,param_4);

  iVar1 = wcschr(param_1,0x59);

  if (iVar1 != 0) {

    wcsncpy(iVar1,auStack_18,2);

  }

  iVar1 = wcschr(param_1,0x4d);

  if (iVar1 != 0) {

    wcsncpy(iVar1,auStack_20,2);

  }

  iVar1 = wcschr(param_1,0x44);

  if (iVar1 != 0) {

    wcsncpy(iVar1,auStack_28,2);

  }

  return;

}





/* date_format_birthday @ 0x02326350 */



void date_format_birthday(undefined4 param_1)



{

  date_get_short_format();

  date_fill_format(param_1,0,*DAT_023277bc/*FW_BDAY_MONTH*//*FW_BDAY_MONTH*/,DAT_023277bc[1]);

  return;

}





/* date_format_today_short @ 0x02326370 */



void date_format_today_short(undefined4 param_1)



{

  undefined1 auStack_18 [4];

  undefined4 local_14;

  undefined4 local_10;

  

  rtc_get_date(auStack_18);

  date_get_short_format(param_1);

  date_fill_format(param_1,0,local_14,local_10);

  return;

}





/* time_format_now @ 0x023263C0 */



void time_format_now(undefined4 param_1)



{

  undefined2 *puVar1;

  undefined4 local_18;

  undefined4 local_14;

  

  rtc_get_time(&local_18);

  puVar1 = (undefined2 *)str_put_two_digits(param_1,local_18);

  *puVar1 = 0x3a;

  str_put_two_digits(puVar1 + 1,local_14);

  return;

}





/* settings_get_nickname @ 0x0232642C */



void settings_get_nickname(void)



{

  MIi_CpuCopy16(DAT_023278a0/*FW_NICKNAME*//*FW+0x06*/,DAT_023278a4/*0x023549F8*//*0x023549F8*/,(uint)*(byte *)(DAT_023278a0 + 0x14) << 1);

  *(undefined2 *)(DAT_023278a4 + (uint)*(byte *)(DAT_023278a0 + 0x14) * 2) = 0;

  return;

}





/* logo_obj_draw @ 0x02326458 */



void logo_obj_draw(int param_1,char param_2,uint param_3)



{

  undefined4 uVar1;

  uint uVar2;

  uint uVar3;

  int iVar4;

  int i;

  char local_20;

  uint3 uStack_1f;

  uint local_1c;

  

  uVar1 = obj_get_main_mgr();

  i = 0;

  do {

    iVar4 = DAT_02327924/*0x02354A48*/ + i * 8;

    uVar2 = *(uint *)(iVar4 + DAT_02327928);

    local_1c = *(uint *)(iVar4 + DAT_0232792c);

    uVar3 = uVar2 & DAT_02327930;

    local_20 = (char)uVar3;

    _local_20 = CONCAT31((uint3)(uVar3 >> 8) |

                         (uint3)(((((uVar2 << 7) >> 0x17) + param_1 & DAT_02327934) << 0x10) >> 8),

                         local_20 + param_2);

    if (-1 < (int)param_3) {

      local_1c = local_1c & DAT_02327938 | (param_3 & 0xf) << 0xc;

    }

    obj_append_oam(uVar1,&local_20,0);

    i = i + 1;

  } while (i < 0x1a);

  return;

}





/* logo_obj_load @ 0x023264EC */



void logo_obj_load(void)



{

  uint uVar1;

  int iVar2;

  int iVar3;

  int i;

  

  logo_decode_chars(DAT_023279c4,DAT_023279c8/*0x02354A48*//*0x02354A48*/,8,DAT_023279cc/*0x02354DE8*/);

  DC_StoreRange(DAT_023279c8,DAT_023279d0);

  i = DAT_023279d4;

  iVar2 = DAT_023279c8;

  i = 0;

  do {

    GX_LoadOBJ(iVar2 + i * 0x20,i * 0x80 + i,0x20);

    i = i + 1;

  } while (i < 0x1a);

  GX_LoadOBJPltt(DAT_023279d8/*0x02330194*/,DAT_023279dc,2);

  j = 0;

  do {

    i = 0;

    iVar2 = DAT_023279c8 + j * 0x68;

    do {

      i = iVar2 + i * 8;

      *(uint *)(i + DAT_023279e4) = (i * 8 & DAT_023279e0) << 0x10 | (j & 0x1f) << 3;

      *(ushort *)(i + DAT_023279ec/*REG_POSTFLG*/) =

           (short)i + (short)j * 0xd + (short)DAT_023279d0 | (ushort)DAT_023279e8;

      i = i + 1;

    } while (i < 0xd);

    j = j + 1;

  } while ((int)j < 2);

  return;

}





/* power_set_lid_callback @ 0x023265A0 */



void power_set_lid_callback(undefined4 param_1)



{

  *DAT_023279f8/*0x023555C8*/ = param_1;

  return;

}





/* power_cancel_alarm @ 0x023265C4 */



void power_cancel_alarm(void)



{

  uint *puVar1;

  

  if ((*DAT_02327a44/*0x023555B8*//*0x023555B8*/ & 1) == 1) {

    OS_DisableInterrupts();

    puVar1 = DAT_02327a44;

    *DAT_02327a44 = *DAT_02327a44 & 0xfffffffe;

    *puVar1 = *puVar1 & 0xfffffffd;

    OS_RestoreInterrupts();

  }

  return;

}





/* power_stop_alarm_ring @ 0x023265F8 */



void power_stop_alarm_ring(void)



{

  if ((*DAT_02327a70/*0x023555B8*//*0x023555B8*/ & 1) == 1) {

    OS_DisableInterrupts();

    *DAT_02327a70 = *DAT_02327a70 & 0xfffffffd;

    OS_RestoreInterrupts();

  }

  return;

}





/* power_set_alarm @ 0x02326624 */



bool power_set_alarm(int param_1)



{

  int ctx;

  bool bVar2;

  

  bVar2 = (*DAT_02327ac4/*0x023555B8*//*0x023555B8*/ & 0x10) != 0x10;

  if (bVar2) {

    *DAT_02327ac4 = *DAT_02327ac4 | 1;

    ctx = DAT_02327ac8/*0x023555CC*//*0x023555CC*/;

    *(uint *)(DAT_02327ac8 + 4) = (uint)**(byte **)(param_1 + 0x10);

    *(uint *)(ctx + 8) = (uint)*(byte *)(*(int *)(param_1 + 0x10) + 1);

    *(undefined4 *)(ctx + 0xc) = 6;

    *DAT_02327acc/*0x023555BC*//*0x023555BC*/ = 1;

    RTC_SetAlarmInterrupt(DAT_02327ad0/*0x02326685*/);

    RTC_SetAlarmStatus(0,DAT_02327acc);

    RTC_SetAlarmParam(0,DAT_02327ac8);

  }

  return bVar2;

}





/* power_alarm_intr @ 0x02326684 */



void power_alarm_intr(void)



{

  if ((*DAT_02327aec/*0x023555B8*//*0x023555B8*/ & 1) == 1) {

    *DAT_02327aec = *DAT_02327aec | 2;

  }

  return;

}





/* power_update @ 0x023266A0 */



void power_update(void)



{

  uint uVar1;

  int *piVar2;

  int iVar3;

  

  uVar1 = (int)(*DAT_02327ccc & DAT_02327cd0) >> 0xf;

  if ((~uVar1 & (uVar1 ^ (*DAT_02327cd4/*0x023555B8*//*0x023555B8*/ & DAT_02327cd8) == DAT_02327cd8)) == 0) {

    *DAT_02327cd4 = *DAT_02327cd4 & DAT_02327ce0;

  }

  else {

    *DAT_02327cd4 = *DAT_02327cd4 | DAT_02327cdc;

  }

  if (uVar1 == 0) {

    *DAT_02327cd4 = *DAT_02327cd4 & DAT_02327ce4;

  }

  else {

    *DAT_02327cd4 = *DAT_02327cd4 | DAT_02327cd8;

  }

  if (((*DAT_02327cd4 & 2) == 2) || ((int)(*DAT_02327ccc & DAT_02327cd0) >> 0xf == 0)) {

    sysinfo = (int *)boot_info_get();

    if ((*piVar2 << 0x16 < 0) &&

       ((sysinfo = (int *)boot_info_get(), *piVar2 << 0x15 < 0 &&

        (sysinfo = (int *)boot_info_get(), -1 < *piVar2 << 0x1b)))) {

      if ((int)(*DAT_02327ccc & DAT_02327cd0) >> 0xf == 0) {

        backlight_on();

      }

      else {

        PM_SetBackLight(2,0);

      }

    }

  }

  else {

    *DAT_02327cd4 = *DAT_02327cd4 | 0x40;

    BeginSleep();

    if ((code *)*DAT_02327ce8/*0x023555C0*//*0x023555C0*/ != (code *)0x0) {

      (*(code *)*DAT_02327ce8)();

    }

    card_finish_read_id();

    OS_WaitIrq(1,1);

    rumble_pattern_stop();

    GX_DispOff();

    *DAT_02327cec/*REG_SUB_DISPCNT*//*REG_SUB_DISPCNT*/ = *DAT_02327cec & DAT_02327cf0;

    OS_WaitIrq(1,1);

    if ((*DAT_02327cd4 & 1) == 1) {

      uVar1 = 2;

    }

    else {

      uVar1 = 0;

    }

    PM_GoSleepMode(uVar1 | 4,0,0);

    OS_WaitIrq(1,1);

    OS_WaitIrq(1,1);

    GX_DispOn();

    *DAT_02327cec = *DAT_02327cec | DAT_02327cf4;

  }

  if ((*DAT_02327cd4 & 0x40) == 0x40) {

    card_check_pulled_out();

    card_finish_read_id();

    iVar3 = card_check_pulled_out();

    if ((iVar3 != 0) || (((*DAT_02327cf8 & 1) != 0 && (iVar3 = CTRDG_IsPulledOut(), iVar3 != 0)))) {

      PM_ForceToPowerOff();

    }

    if ((code *)*DAT_02327cfc/*0x023555C4*//*0x023555C4*/ != (code *)0x0) {

      (*(code *)*DAT_02327cfc)();

    }

    EndSleep();

    *DAT_02327cd4 = *DAT_02327cd4 & 0xffffffbf;

  }

  else {

    iVar3 = card_check_pulled_out();

    if ((iVar3 == 0) && (((*DAT_02327cf8 & 1) == 0 || (iVar3 = CTRDG_IsPulledOut(), iVar3 == 0)))) {

      if (((*DAT_02327cd4 & DAT_02327cdc) == DAT_02327cdc) && ((code *)*DAT_02327d00/*0x023555C8*//*0x023555C8*/ != (code *)0x0)

         ) {

        (*(code *)*DAT_02327d00)();

      }

    }

    else {

      BeginSleep();

      if ((code *)*DAT_02327ce8 != (code *)0x0) {

        (*(code *)*DAT_02327ce8)();

      }

      OS_Terminate();

    }

  }

  return;

}





/* power_init @ 0x023268B4 */



void power_init(void)



{

  *DAT_02327d2c/*0x023555B8*/ = 0;

  *DAT_02327d30/*0x023555C0*/ = 0;

  *DAT_02327d34/*0x023555C4*/ = 0;

  *DAT_02327d38/*0x023555BC*//*0x023555BC*/ = 0;

  RTC_SetAlarmStatus();

  RTC_SetAlarmStatus(1,DAT_02327d38);

  return;

}





/* system_update @ 0x023268EC */



void system_update(void)



{

  int iVar1;

  

  power_update();

  rumble_pattern_update();

  snd_update_capture();

  sysinfo = boot_info_get();

  *(int *)(sysinfo + 4) = *(int *)(sysinfo + 4) + 1;

  return;

}





/* rumble_pattern_resume @ 0x0232690C */



void rumble_pattern_resume(void)



{

  *DAT_02327d68/*0x023555DC*//*0x023555DC*/ = *DAT_02327d68 & 0xfffffffd;

  return;

}





/* rumble_pattern_pause @ 0x0232691C */



void rumble_pattern_pause(void)



{

  *DAT_02327d7c/*0x023555DC*//*0x023555DC*/ = *DAT_02327d7c | 2;

                    /* WARNING: Could not recover jumptable at 0x02327d7a. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02327d80/*0x02329441*/)(0);

  return;

}





/* rumble_pattern_stop @ 0x02326934 */



void rumble_pattern_stop(void)



{

  *DAT_02327d94/*0x023555DC*//*0x023555DC*/ = *DAT_02327d94 & 0xfffffffe;

                    /* WARNING: Could not recover jumptable at 0x02327d92. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02327d98/*0x02329441*/)(0);

  return;

}





/* rumble_pattern_start @ 0x0232694C */



void rumble_pattern_start(uint param_1,int param_2)



{

  uint *ctx;

  

  ctx = DAT_02327de8/*0x023555DC*//*0x023555DC*/;

  if (((param_2 != 0) && (DAT_02327de8[2] != param_1)) || ((*DAT_02327de8 & 1) != 1)) {

    DAT_02327de8[1] = 0;

    *puVar1 = *puVar1 | 1;

  }

  if (param_2 == 0) {

    *DAT_02327de8 = *DAT_02327de8 & 0xfffffffb;

  }

  else {

    *DAT_02327de8 = *DAT_02327de8 | 4;

  }

  DAT_02327de8[2] = param_1;

  return;

}





/* rumble_pattern_update @ 0x0232699C */



void rumble_pattern_update(void)



{

  uint *puVar1;

  uint extraout_r1;

  

  if (((*DAT_02327e58/*0x023555DC*//*0x023555DC*/ & 1) == 1) && ((*DAT_02327e58 & 2) != 2)) {

    rumble_set(*(uint *)(DAT_02327e5c/*0x02330198*/ + DAT_02327e58[2] * 4) >> (DAT_02327e58[1] & 0xff) & 1);

    puVar1 = DAT_02327e58;

    DAT_02327e58[1] = DAT_02327e58[1] + 1;

    if (((int)puVar1[1] < 0x20) || ((*puVar1 & 4) != 4)) {

      _s32_div_f(DAT_02327e58[1],0x20);

      DAT_02327e58[1] = extraout_r1;

    }

    else {

      rumble_pattern_stop();

    }

  }

  else {

    rumble_set(0);

  }

  return;

}





/* rumble_pattern_init @ 0x02326A10 */



void rumble_pattern_init(void)



{

  MI_CpuFill8(DAT_02327e78/*0x023555DC*/,0,0xc);

  rumble_init();

  return;

}





/* rtc_get_date @ 0x02326A2C */



void rtc_get_date(undefined4 *param_1)



{

  undefined4 *ctx;

  undefined4 uVar2;

  undefined4 *puVar3;

  

  rtc_update();

  ctx = DAT_02327e94/*0x023555F4*//*0x023555F4*/;

  uVar2 = DAT_02327e94[1];

  puVar3 = DAT_02327e94 + 2;

  *param_1 = *DAT_02327e94;

  param_1[1] = uVar2;

  uVar2 = ctx[3];

  param_1[2] = *puVar3;

  param_1[3] = uVar2;

  return;

}





/* rtc_get_time @ 0x02326A48 */



void rtc_get_time(undefined4 *param_1)



{

  undefined4 ctx;

  undefined4 *puVar2;

  

  rtc_update();

  ctx = DAT_02327eb0/*0x023555E8*//*0x023555E8*/[1];

  puVar2 = DAT_02327eb0 + 2;

  *param_1 = *DAT_02327eb0;

  param_1[1] = ctx;

  param_1[2] = *puVar2;

  return;

}





/* rtc_update @ 0x02326A64 */



void rtc_update(void)



{

  undefined4 *puVar1;

  int sysinfo;

  int extraout_r1;

  

  sysinfo = boot_info_get();

  _u32_div_f(*(undefined4 *)(sysinfo + 4),0x14);

  if ((extraout_r1 == 0) &&

     (sysinfo = RTC_GetDateTime(DAT_02327ef0/*0x023555F4*//*0x023555F4*/,DAT_02327ef4/*0x023555E8*//*0x023555E8*/), puVar1 = DAT_02327ef0, iVar2 != 0)) {

    *DAT_02327ef0 = 0;

    puVar1[1] = 1;

    puVar1[2] = 1;

    puVar1[3] = 0;

    puVar1 = DAT_02327ef4;

    *DAT_02327ef4 = 0;

    puVar1[1] = 0;

    puVar1[2] = 0;

  }

  return;

}





/* date_day_of_week @ 0x02326AA8 */



undefined4 date_day_of_week(int param_1,int param_2,int param_3)



{

  int iVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  undefined4 extraout_r1;

  

  if (param_2 - 1U < 2) {

    param_1 = param_1 + -1;

    param_2 = param_2 + 0xc;

  }

  iVar1 = _s32_div_f(param_1,DAT_02327f58);

  iVar2 = _s32_div_f(param_1,4);

  iVar3 = _s32_div_f(param_1,100);

  iVar4 = _s32_div_f(param_2 * 0xd + 8,5);

  _s32_div_f(param_3 + iVar1 + ((param_1 + iVar2) - iVar3) + iVar4,7);

  return extraout_r1;

}





/* date_days_in_month @ 0x02326B0C */



undefined2 date_days_in_month(undefined4 param_1,int param_2,int param_3)



{

  undefined2 uVar1;

  int iVar2;

  undefined2 *puVar3;

  undefined2 *ctx;

  undefined2 local_28 [12];

  

  puVar3 = local_28;

  iVar2 = 0xc;

  ctx = DAT_02327f98/*0x02330678*/;

  do {

    uVar1 = *ctx;

    ctx = ctx + 1;

    *puVar3 = uVar1;

    puVar3 = puVar3 + 1;

    iVar2 = iVar2 + -1;

  } while (iVar2 != 0);

  if ((param_3 == 1) || (iVar2 = date_is_leap_year(), iVar2 != 0)) {

    local_28[1] = 0x1d;

  }

  return *(undefined2 *)((int)local_28 + param_2 * 2 + DAT_02327f9c);

}





/* date_is_leap_year @ 0x02326B50 */



undefined4 date_is_leap_year(uint param_1)



{

  undefined4 uVar1;

  int extraout_r1;

  int extraout_r1_00;

  

  if ((((param_1 & 3) == 0) && (_u32_div_f(param_1,100), extraout_r1 != 0)) ||

     (_u32_div_f(param_1,DAT_02327fd0), extraout_r1_00 == 0)) {

    uVar1 = 1;

  }

  else {

    uVar1 = 0;

  }

  return uVar1;

}





/* G2S_GetBG3CharPtr @ 0x02326B84 */



int G2S_GetBG3CharPtr(void)



{

  return ((*DAT_02327fe8/*REG_SUB_BG3CNT*/ & 0x3c) >> 2) * 0x4000 + DAT_02327fec/*VRAM_OBJ_SUB*/;

}





/* G2_GetBG3CharPtr @ 0x02326BA0 */



int G2_GetBG3CharPtr(void)



{

  return ((*DAT_02328014/*REG_DISPCNT*/ & DAT_02328018/*OAM_MAIN*/) >> 0x18) * 0x10000 + DAT_0232801c/*VRAM_A*/ +

         ((*DAT_02328010/*REG_BG3CNT*/ & 0x3c) >> 2) * 0x4000;

}





/* G2S_GetBG2CharPtr @ 0x02326BD0 */



int G2S_GetBG2CharPtr(void)



{

  return ((*DAT_02328034/*REG_SUB_BG2CNT*/ & 0x3c) >> 2) * 0x4000 + DAT_02328038/*VRAM_OBJ_SUB*/;

}





/* G2_GetBG2CharPtr @ 0x02326BEC */



int G2_GetBG2CharPtr(void)



{

  return ((*DAT_02328060/*REG_DISPCNT*/ & DAT_02328064/*OAM_MAIN*/) >> 0x18) * 0x10000 + DAT_02328068/*VRAM_A*/ +

         ((*DAT_0232805c/*REG_BG2CNT*/ & 0x3c) >> 2) * 0x4000;

}





/* G2S_GetBG3ScrPtr @ 0x02326C1C */



int G2S_GetBG3ScrPtr(void)



{

  return ((*DAT_02328080/*REG_SUB_BG3CNT*/ & DAT_02328084) >> 8) * 0x800 + DAT_02328088/*VRAM_OBJ_SUB*/;

}





/* G2_GetBG3ScrPtr @ 0x02326C3C */



/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */



int G2_GetBG3ScrPtr(void)



{

  return ((_DAT_04000000 & 0x38000000) >> 0x1b) * 0x10000 + 0x6000000 +

         ((*DAT_023280bc/*REG_BG3CNT*/ & 0x1f00) >> 8) * 0x800;

}





/* G2S_GetBG2ScrPtr @ 0x02326C70 */



int G2S_GetBG2ScrPtr(void)



{

  return ((*DAT_023280d4/*REG_SUB_BG2CNT*/ & DAT_023280d8) >> 8) * 0x800 + DAT_023280dc/*VRAM_OBJ_SUB*/;

}





/* G2_GetBG2ScrPtr @ 0x02326C90 */



/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */



int G2_GetBG2ScrPtr(void)



{

  return ((_DAT_04000000 & 0x38000000) >> 0x1b) * 0x10000 + 0x6000000 +

         ((*DAT_02328110/*REG_BG2CNT*/ & 0x1f00) >> 8) * 0x800;

}





/* gx_set_bank_sub_obj @ 0x02326CC4 */



void gx_set_bank_sub_obj(ushort param_1)



{

  ushort *puVar1;

  

  puVar1 = DAT_02328138/*0x02356E90*//*0x02356E90*/;

  *DAT_02328138 = ~param_1 & (*DAT_02328138 | DAT_02328138[10]);

  puVar1[10] = param_1;

  *DAT_0232813c/*REG_VRAMCNT_D*/ = 0x84;

  GX_VRAMCNT_SetLCDC_(*puVar1);

  return;

}





/* gx_set_bank_sub_bg @ 0x02326CF0 */



void gx_set_bank_sub_bg(ushort param_1)



{

  ushort *ctx;

  

  ctx = DAT_02328164/*0x02356E90*//*0x02356E90*/;

  *DAT_02328164 = ~param_1 & (*DAT_02328164 | DAT_02328164[9]);

  ctx[9] = param_1;

  *DAT_02328168/*REG_VRAMCNT_C*/ = 0x84;

  GX_VRAMCNT_SetLCDC_(*ctx);

  return;

}





/* gx_set_bank_obj @ 0x02326D1C */



void gx_set_bank_obj(ushort param_1)



{

  ushort *ctx;

  

  ctx = DAT_02328190/*0x02356E90*//*0x02356E90*/;

  *DAT_02328190 = ~param_1 & (*DAT_02328190 | DAT_02328190[2]);

  ctx[2] = param_1;

  *DAT_02328194/*REG_VRAMCNT_B*/ = 0x82;

  GX_VRAMCNT_SetLCDC_(*ctx);

  return;

}





/* gx_set_bank_bg @ 0x02326D48 */



void gx_set_bank_bg(ushort param_1)



{

  ushort *ctx;

  

  ctx = DAT_023281bc/*0x02356E90*//*0x02356E90*/;

  *DAT_023281bc = ~param_1 & (*DAT_023281bc | DAT_023281bc[1]);

  ctx[1] = param_1;

  *DAT_023281c0/*REG_VRAMCNT_A*/ = 0x81;

  GX_VRAMCNT_SetLCDC_(*puVar1);

  return;

}





/* boot_check_gui_crc @ 0x02326D74 */



void boot_check_gui_crc(void)



{

  undefined4 ctx;

  undefined4 uVar2;

  uint uVar3;

  

  ctx = decomp_huffman(DAT_0232821c/*0x02358B20*//*0x02358B20*/,DAT_02328220);

  uVar2 = decomp_huffman(*(undefined4 *)(DAT_02328224 + 0xc),*(undefined4 *)(DAT_02328224 + 0x10));

  ctx = SVC_GetCRC16(DAT_02328228,DAT_0232821c,uVar1);

  uVar3 = SVC_GetCRC16(uVar1,*(undefined4 *)(DAT_02328224 + 0xc),uVar2);

  DC_FlushAll();

  if (uVar3 == *(ushort *)(DAT_02328224 + 0x16)) {

    boot_set_status(DAT_0232822c);

    return;

  }

  boot_set_status(DAT_02328230);

  return;

}





/* boot_check_data_crc @ 0x02326DE4 */



void boot_check_data_crc(void)



{

  undefined4 ctx;

  uint uVar2;

  

  ctx = decomp_huffman(DAT_02328264/*0x023A4760*//*0x023A4760*/,DAT_02328268);

  uVar2 = SVC_GetCRC16(DAT_0232826c,DAT_02328264,ctx);

  DC_FlushAll();

  if (uVar2 == *DAT_02328270) {

    boot_set_status(DAT_02328274);

  }

  return;

}





/* backlight_on @ 0x02326E28 */



void backlight_on(void)



{

  PMi_WriteRegister(4,((uint)*DAT_0232829c/*FW_LANG_FLAGS*/ << 0x1a) >> 0x1e);

  PM_SetBackLight(2,1);

  return;

}





/* boot_copy_check_info @ 0x02326E50 */



void boot_copy_check_info(void)



{

  MIi_CpuCopyFast(DAT_023282c4,DAT_023282c8,0x18);

  *DAT_023282d0 = *DAT_023282cc;

  *DAT_023282d8 = *DAT_023282d4;

  return;

}





/* ctrdg_init_module_info @ 0x02326E8C */



void ctrdg_init_module_info(void)



{

  ushort uVar1;

  ushort uVar2;

  int ctx;

  ushort *puVar4;

  undefined2 *puVar5;

  int iVar6;

  undefined4 uVar7;

  uint uVar8;

  int iVar9;

  

  ctx = DAT_02328390/*0x02355620*/;

  OS_LockCartridge(0x6d);

  uVar7 = OS_DisableInterrupts();

  reg_ptr = DAT_02328394/*REG_EXMEMCNT*//*REG_EXMEMCNT*/;

  uVar8 = *DAT_02328394 & DAT_02328398;

  uVar1 = *DAT_02328394;

  uVar2 = *DAT_02328394;

  *DAT_02328394 = *DAT_02328394 & 0xfff3 | 0xc;

  *reg_ptr = *reg_ptr & 0xffef;

  *reg_ptr = *reg_ptr & (ushort)DAT_0232839c;

  MI_DmaCopy16(0,DAT_023283a0,DAT_023283a4/*0x023556A0*/,0x40);

  reg_ptr = DAT_02328394;

  *DAT_02328394 = *DAT_02328394 & (ushort)DAT_0232839c | (ushort)(((int)uVar8 >> 0xf) << 0xf);

  *reg_ptr = *reg_ptr & 0xfff3 | (ushort)(((int)(uVar1 & 0xc) >> 2) << 2);

  *reg_ptr = *reg_ptr & 0xffef | (ushort)(((int)(uVar2 & 0x10) >> 4) << 4);

  OS_RestoreInterrupts(uVar7);

  OS_UnLockCartridge(0x6d);

  *DAT_023283a8 = *(undefined2 *)(iVar3 + 0xbe);

  iVar6 = DAT_023283ac;

  i = 0;

  do {

    *(undefined1 *)(i + iVar6) = *(undefined1 *)(iVar3 + i + 0xb5);

    puVar5 = DAT_023283a8;

    i = i + 1;

  } while (i < 3);

  DAT_023283a8[3] = *(undefined2 *)(iVar3 + 0xb0);

  *(undefined4 *)(puVar5 + 4) = *(undefined4 *)(iVar3 + 0xac);

  return;

}





/* logo_is_valid @ 0x02326F60 */



undefined4 logo_is_valid(short *param_1)



{

  short sVar1;

  short sVar2;

  short *psVar3;

  short sVar4;

  bool bVar5;

  

  psVar3 = DAT_023283e8;

  sVar4 = 0x4d;

  do {

    sVar1 = *psVar3;

    psVar3 = psVar3 + 1;

    sVar2 = *param_1;

    param_1 = param_1 + 1;

    if (sVar1 != sVar2) {

      return 0;

    }

    bVar5 = sVar4 != 0;

    sVar4 = sVar4 + -1;

  } while (bVar5);

  return 1;

}





/* card_header_is_valid @ 0x02326F9C */



undefined4 card_header_is_valid(void)



{

  if ((*DAT_0232840c == DAT_02328410) && (*DAT_02328414 == *DAT_02328418)) {

    return 1;

  }

  return 0;

}





/* boot_send_arm7 @ 0x02326FCC */



void boot_send_arm7(undefined4 param_1)



{

                    /* WARNING: Could not recover jumptable at 0x02328424. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02328428/*0x0232E859*/)(2,param_1,0);

  return;

}





/* rtc_apply_clock_adjust @ 0x02326FDC */



void rtc_apply_clock_adjust(void)



{

  undefined1 local_8 [8];

  

  local_8[0] = *DAT_02328444/*FW+0x67*/;

  RTCi_SetRegAdjust(local_8);

  return;

}





/* tp_apply_calibration @ 0x02326FF8 */



void tp_apply_calibration(void)



{

  undefined1 auStack_c [12];

  

  TP_CalcCalibrateParam(auStack_c,*DAT_0232849c/*FW_TOUCH_CAL*/,*DAT_023284a0/*FW+0x5A*/,*DAT_023284a4/*FW+0x5C*/,*DAT_02328488/*FW+0x5D*/,*DAT_0232848c/*FW+0x5E*/,

               *DAT_02328490/*FW+0x60*/,*DAT_02328494/*FW+0x62*/,*DAT_02328498/*FW+0x63*/);

  TP_SetCalibrateParam(auStack_c);

  return;

}





/* card_check_ac_mark @ 0x02327058 */



void card_check_ac_mark(void)



{

  int ctx;

  int iVar2;

  uint uVar3;

  uint uVar4;

  uint uVar5;

  

  ctx = DAT_02328528/*0x023556E0*/;

  uVar4 = *DAT_0232852c;

  if (*DAT_0232852c == 0) {

    uVar4 = DAT_02328530;

  }

  uVar5 = uVar4 & DAT_02328534;

  iVar2 = card_header_is_valid();

  if (iVar2 != 0) {

    uVar3 = OS_GetLockID();

    if (uVar3 != 0) {

      OS_LockCard(uVar3 & 0xffff);

      DC_FlushRange(iVar1,DAT_02328538);

      card_read_rom(uVar5,iVar1,DAT_02328538);

      OS_UnLockCard(uVar3 & 0xffff);

      OS_ReleaseLockID(uVar3 & 0xffff);

    }

    if ((*(char *)(iVar1 + (uVar4 & DAT_0232853c)) == 'a') &&

       (*(char *)(iVar1 + (uVar4 & DAT_0232853c) + 1) == 'c')) {

      *DAT_02328540 = 1;

      return;

    }

    *DAT_02328540 = 2;

  }

  return;

}





/* card_read_banner @ 0x023270F4 */



void card_read_banner(void)



{

  int ctx;

  int iVar2;

  uint uVar3;

  

  ctx = DAT_023285cc/*0x023556E0*/;

  iVar2 = card_header_is_valid();

  if ((iVar2 == 0) || (*DAT_023285d0 == 0)) {

    *DAT_023285d4/*0x02355604*//*0x02355604*/ = 0;

    return;

  }

  uVar3 = OS_GetLockID();

  if (uVar3 != 0) {

    OS_LockCard(uVar3 & 0xffff);

    DC_FlushRange(ctx,DAT_023285d8);

    card_read_rom(*DAT_023285d0,iVar1,DAT_023285d8);

    OS_UnLockCard(uVar3 & 0xffff);

    OS_ReleaseLockID(uVar3 & 0xffff);

  }

  uVar3 = SVC_GetCRC16(DAT_023285dc,iVar1 + 0x20,DAT_023285e0);

  if (*(ushort *)(iVar1 + 2) != uVar3) {

    *DAT_023285d4 = 0;

    return;

  }

  *DAT_023285d4 = 1;

  return;

}





/* card_get_banner @ 0x02327194 */



undefined4 card_get_banner(undefined4 param_1)



{

  if (*DAT_0232860c/*0x02355604*/ == 0) {

    return 0;

  }

  MIi_CpuCopy16(DAT_02328610/*0x023556E0*/,param_1,DAT_02328614);

  return 1;

}





/* rtc_time_is_valid @ 0x023271C8 */



undefined4 rtc_time_is_valid(uint *param_1)



{

  if (((*param_1 < 0x18) && (param_1[1] < 0x3c)) && (param_1[2] < 0x3c)) {

    return 1;

  }

  return 0;

}





/* rtc_date_is_valid @ 0x023271E4 */



undefined4 rtc_date_is_valid(uint *param_1)



{

  if ((((*param_1 < 100) && (param_1[1] != 0)) && (param_1[1] < 0xd)) &&

     (((param_1[2] != 0 && (param_1[2] < 0x20)) && ((int)param_1[3] < 7)))) {

    return 1;

  }

  return 0;

}





/* settings_repair @ 0x0232720C */



void settings_repair(void)



{

  int *piVar1;

  ushort *puVar2;

  undefined4 *puVar3;

  int fw_ver;

  undefined4 local_28;

  undefined1 auStack_24 [16];

  undefined1 auStack_14 [20];

  

  fw_ver = settings_read(DAT_023286f8/*FW_VERSION*//*FW_VERSION*/);

  piVar1 = DAT_023286fc;

  *DAT_023286fc = fw_ver;

  if (*piVar1 != 0) {

    local_28 = 0;

    SVC_CpuSetFast(&local_28,DAT_023286f8,DAT_02328700);

    *DAT_023286f8 = 5;

    lang_flags = DAT_02328704/*FW_LANG_FLAGS*//*FW_LANG_FLAGS*/;

    *DAT_02328704 = *DAT_02328704 & 0xffcf | 0x20;

    *lang_flags = *lang_flags & 0xfff8 | 1;

    *lang_flags = *lang_flags | (ushort)DAT_02328708;

    *DAT_0232870c/*FW_BDAY_MONTH*/ = 1;

    *DAT_02328710/*FW+0x04*/ = 1;

  }

  RTC_GetDateTime(auStack_24,auStack_14);

  fw_ver = rtc_date_is_valid(auStack_24);

  if (((fw_ver == 0) || (fw_ver = rtc_time_is_valid(auStack_14), fw_ver == 0)) || ((*DAT_02328714 & 1) != 0)

     ) {

    *DAT_02328704 = *DAT_02328704 & (ushort)DAT_02328718;

    rtc_offset = DAT_0232871c/*FW_RTC_OFF*//*FW+0x68*/;

    *DAT_0232871c = 0;

    rtc_offset[1] = 0;

    *DAT_02328720/*FW+0x66*/ = 0;

    settings_write(DAT_023286f8);

  }

  return;

}





/* vram_clear_ab @ 0x02327324 */



void vram_clear_ab(void)



{

  GX_SetBankForLCDC(3);

  MIi_CpuClearFast(0,DAT_02328794/*VRAM_E*/,DAT_02328798);

  return;

}





/* system_shutdown_to_agb @ 0x0232734C */



void system_shutdown_to_agb(void)



{

  ushort *puVar1;

  

  if (((int)((uint)*DAT_02328850/*FW_LANG_FLAGS*//*FW_LANG_FLAGS*/ << 0x1c) < 0) && (*DAT_02328854 == 0)) {

    PM_SetBackLight(0,0);

  }

  else {

    PM_SetBackLight(1,0);

  }

  *DAT_02328858/*REG_IME*/ = 0;

  OS_SetIrqMask();

  GX_DisableBankForBG();

  GX_DisableBankForOBJ();

  GX_DisableBankForSubBG();

  GX_DisableBankForSubOBJ();

  GX_DisableBankForARM7();

  GX_SetBankForLCDC(DAT_0232885c);

  MIi_CpuClearFast(0,DAT_02328860/*VRAM_E*/,DAT_02328864);

  GX_DisableBankForLCDC();

  vram_clear_ab();

  GX_DispOn();

  reg_ptr = DAT_02328868/*REG_POWCNT1*//*REG_POWCNT1*/;

  *DAT_02328868 = *DAT_02328868 | 2;

  *reg_ptr = *reg_ptr & (ushort)DAT_0232886c;

  *reg_ptr = *reg_ptr & 0xfff3;

  if (((int)((uint)*DAT_02328850 << 0x1c) < 0) && (*DAT_02328854 == 0)) {

    *reg_ptr = *reg_ptr & (ushort)DAT_02328870;

  }

  SVC_CpuSetFast(DAT_02328874/*0x023272D4*/,DAT_02328878,DAT_0232887c);

  (*DAT_02328878)();

  return;

}





/* system_reset_hw @ 0x02327430 */



void system_reset_hw(void)



{

  undefined4 *reg_ptr;

  

  OS_SetIrqMask(0);

  OS_ResetRequestIrqMask(0xffffffff);

  GX_SetBankForLCDC(DAT_02328934);

  MIi_CpuClearFast(0,DAT_02328938/*VRAM_E*/,DAT_0232893c);

  GX_DisableBankForLCDC();

  MIi_CpuClearFast(0,DAT_02328940/*OAM_MAIN*/,DAT_02328944);

  MIi_CpuClearFast(0,DAT_02328948/*BG_PAL_MAIN*/,DAT_02328944);

  MIi_CpuClearFast(0,DAT_0232894c/*OAM_SUB*/,DAT_02328944);

  MIi_CpuClearFast(0,DAT_02328950/*BG_PAL_SUB*/,DAT_02328944);

  MIi_CpuClearFast(0,DAT_02328954/*REG_BG0CNT*/,DAT_02328958);

  MIi_CpuClearFast(0,DAT_0232895c/*REG_DIVCNT*//*REG_DIVCNT*/,0x40);

  MIi_CpuClearFast(0,DAT_02328960/*REG_SUB_DISPCNT*/,0x6e);

  *DAT_0232895c = 0;

  *DAT_02328964/*REG_DIV_NUMER*/ = 0;

  reg_ptr = DAT_02328968/*REG_DIV_DENOM*/;

  *DAT_02328968 = 1;

  reg_ptr[1] = 0;

  *DAT_02328970/*REG_IPCFIFOCNT*/ = (short)DAT_0232896c;

  *DAT_02328974/*REG_DISPCNT*/ = 0;

  *DAT_02328978/*REG_DISPSTAT*/ = 0;

  return;

}





/* boot_status_test @ 0x0232752C */



undefined4 boot_status_test(uint param_1)



{

  if ((*DAT_02328990 & param_1) != 0) {

    return 1;

  }

  return 0;

}





/* card_check_entries @ 0x02327544 */



void card_check_entries(void)



{

  uint uVar1;

  

  if (((DAT_023289c8 <= *DAT_023289c4) && (*DAT_023289c4 < DAT_023289cc)) &&

     (((uVar1 = *DAT_023289d0, DAT_023289c8 <= uVar1 && (uVar1 < DAT_023289d4/*0x023FE000*/)) ||

      ((DAT_023289d8 <= uVar1 && (uVar1 < DAT_023289dc)))))) {

    return;

  }

  do {

                    /* WARNING: Do nothing block with infinite loop */

  } while( true );

}





/* boot_prepare_start @ 0x02327590 */



void boot_prepare_start(void)



{

  int i;

  

  card_check_entries();

  MIi_CpuCopyFast(DAT_02328a5c/*0x02327D80*//*0x02327D80*/,DAT_02328a60/*0x023FEE00*/,DAT_02328a64/*0x02327EE8*/ - DAT_02328a5c);

  DC_StoreRange(DAT_02328a5c,DAT_02328a68);

  i = 0;

  do {

    MI_StopDma(i);

    i = i + 1;

  } while (i < 4);

  card_finish_read_id();

  system_reset_hw();

  GX_VBlankIntr(0);

  OS_SetIrqFunction(DAT_02328a6c,DAT_02328a70/*0x02327639*/);

  OS_SetIrqMask(DAT_02328a6c);

  *DAT_02328a78/*REG_IPCSYNC*//*REG_IPCSYNC*/ = (ushort)DAT_02328a74;

  *DAT_02328a7c = 7;

  OS_WaitIrq(1,DAT_02328a6c);

  *DAT_02328a78 = *DAT_02328a78 & (ushort)DAT_02328a80;

  *DAT_02328a84/*REG_IME*/ = 0;

  OS_SetIrqMask();

  OS_ResetRequestIrqMask(0xffffffff);

  return;

}





/* boot_set_status @ 0x02327654 */



void boot_set_status(uint param_1)



{

  int iVar1;

  

  OS_LockByWord(0x6e,DAT_02328ac8,0);

  iVar1 = DAT_02328ac8;

  *(uint *)(DAT_02328ac8 + 8) = *(uint *)(DAT_02328ac8 + 8) | param_1;

  OS_UnLockByWord(0x6e,iVar1,0);

  return;

}





/* boot_select_settings @ 0x0232767C */



void boot_select_settings(void)



{

                    /* WARNING: Could not recover jumptable at 0x02328ad0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02328ad8/*0x02327655*/)(DAT_02328ad4);

  return;

}





/* boot_select_download_play @ 0x0232768C */



void boot_select_download_play(void)



{

                    /* WARNING: Could not recover jumptable at 0x02328ae0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02328ae8/*0x02327655*/)(DAT_02328ae4);

  return;

}





/* boot_select_pictochat @ 0x0232769C */



void boot_select_pictochat(void)



{

                    /* WARNING: Could not recover jumptable at 0x02328af0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02328af8/*0x02327655*/)(DAT_02328af4);

  return;

}





/* boot_select_agb @ 0x023276AC */



void boot_select_agb(void)



{

                    /* WARNING: Could not recover jumptable at 0x02328b00. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02328b08/*0x02327655*/)(DAT_02328b04);

  return;

}





/* boot_select_card @ 0x023276BC */



undefined4 boot_select_card(void)



{

  int iVar1;

  

  iVar1 = logo_is_valid(DAT_02328b40);

  if ((iVar1 != 0) && (*DAT_02328b44 != 1)) {

    boot_set_status(DAT_02328b48);

    return 1;

  }

  boot_set_status(4);

  return 0;

}





/* boot_check_gui_ready @ 0x023276FC */



void boot_check_gui_ready(void)



{

  if (((*DAT_02328b74 & 8) == 0) && ((*DAT_02328b74 & DAT_02328b78) != 0)) {

    boot_set_status(DAT_02328b7c);

  }

  return;

}





/* boot_update @ 0x02327730 */



undefined4 boot_update(void)



{

  int iVar1;

  uint uVar2;

  undefined4 local_18;

  undefined4 local_14;

  undefined4 local_10;

  

  switch(DAT_02328d70[8]) {

  case 2:

    tp_apply_calibration();

    rtc_apply_clock_adjust();

    uVar2 = 0;

    iVar1 = card_header_is_valid();

    if (iVar1 != 0) {

      uVar2 = 2;

      iVar1 = logo_is_valid(DAT_02328d74);

      if (iVar1 == 0) {

        uVar2 = 6;

      }

    }

    iVar1 = agb_is_inserted();

    if (iVar1 != 0) {

      uVar2 = uVar2 | 1;

      *DAT_02328d78 = *DAT_02328d78 & 0xfe | 1;

    }

    ctrdg_init_module_info();

    func_0x01ff94d4();

    boot_set_status(uVar2 | DAT_02328d7c);

    DAT_02328d70[8] = 3;

    break;

  case 3:

    if ((*DAT_02328d80 & DAT_02328d84) != 0) {

      if ((*DAT_02328d80 & 0x20) == 0) {

        if ((*DAT_02328d80 & 0x10) == 0) {

          if ((*DAT_02328d80 & DAT_02328d88) != 0) {

            boot_send_arm7(6);

            DAT_02328d70[8] = 6;

          }

        }

        else {

          DAT_02328d70[8] = 5;

        }

      }

      else {

        boot_send_arm7(3);

        DAT_02328d70[8] = 4;

      }

    }

    break;

  case 4:

    iVar1 = boot_status_test(DAT_02328d8c);

    if (iVar1 != 0) {

      boot_prepare_start();

      return 1;

    }

    break;

  case 5:

    if (DAT_02328d70[9] == 2) {

      boot_send_arm7(4);

      system_shutdown_to_agb();

    }

    break;

  case 6:

    if ((*DAT_02328d80 & DAT_02328d90) != 0) {

      boot_check_gui_crc();

      boot_set_status(DAT_02328d94);

      local_14 = 0;

      MIi_CpuClearFast(0,DAT_02328d98,DAT_02328d9c);

      if (DAT_02328da0 != 0) {

        local_18 = 0;

        SVC_CpuSetFast(&local_18,DAT_02328da4/*0x02373AA0*/,DAT_02328da0 >> 2 & DAT_02328da8 | DAT_02328dac);

      }

      DC_StoreAll();

      boot_send_arm7(7);

      DAT_02328d70[8] = 8;

    }

    break;

  case 8:

    if (((*DAT_02328d80 & DAT_02328db0) != 0) && ((*DAT_02328d80 & DAT_02328db4) != 0)) {

      if ((*DAT_02328d80 & 0x80) == 0) {

        if ((*DAT_02328d80 & DAT_02328dbc) == 0) {

          if ((*DAT_02328d80 & 0x40) != 0) {

            (**(code **)(*DAT_02328db8/*0x02355608*//*0x02355608*/ + 8))();

          }

        }

        else {

          if ((*DAT_02328d80 & 2) != 0) {

            *DAT_02328dc0 = *DAT_02328d70;

            MIi_CpuCopyFast(DAT_02328dc4,DAT_02328dc8/*0x023FE940*/,DAT_02328dcc);

            local_10 = 0;

            MIi_CpuClearFast(0,DAT_02328dc4,DAT_02328dcc);

          }

          (**(code **)(*DAT_02328db8 + 4))();

          DC_StoreAll();

          boot_prepare_start();

        }

      }

      else {

        (**(code **)*DAT_02328db8)();

      }

      return 1;

    }

  }

  return 0;

}





/* boot_wait_arm7 @ 0x02327980 */



undefined4 boot_wait_arm7(void)



{

  uint uVar1;

  uint *puVar2;

  uint uVar3;

  uint uVar4;

  

  uVar3 = DAT_02328e30;

  puVar2 = DAT_02328e2c;

  uVar1 = DAT_02328e28;

  while( true ) {

    uVar4 = *puVar2;

    SVC_WaitByLoop(DAT_02328e34);

    if ((uVar4 & uVar1) != 0) break;

    if ((uVar4 & uVar3) != 0) {

      boot_check_data_crc();

      boot_set_status(uVar1);

    }

  }

  settings_repair();

  *DAT_02328e38 = 2;

  *DAT_02328e3c/*REG_POSTFLG*/ = *DAT_02328e3c | 1;

  card_init_check();

  card_check_ac_mark();

  card_read_banner();

  return 0;

}





/* segment_clamp @ 0x023279F0 */



void segment_clamp(uint *param_1,uint param_2,uint param_3)



{

  uint uVar1;

  uint uVar2;

  

  uVar2 = *param_1;

  uVar1 = uVar2 + param_1[1];

  if ((param_2 <= uVar2) && (uVar2 <= param_3)) {

    if (param_3 < uVar1) {

      param_1[1] = param_1[1] - (uVar1 - param_3);

    }

    return;

  }

  param_1[1] = 0;

  return;

}





/* card_check_segments @ 0x02327A18 */



void card_check_segments(void)



{

  uint *puVar1;

  int iVar2;

  uint uVar3;

  

  iVar2 = card_header_is_valid();

  if (iVar2 != 0) {

    if (*DAT_02328edc < DAT_02328ee0) {

      segment_clamp(DAT_02328edc,DAT_02328ef0,DAT_02328ef4/*0x023FE000*/);

      puVar1 = DAT_02328edc;

      uVar3 = *DAT_02328edc;

      if (uVar3 < DAT_02328ef8/*0x02300000*//*0x02300000*/) {

        uVar3 = uVar3 + *DAT_02328efc;

        if (DAT_02328ef8 < uVar3) {

          *DAT_02328efc = *DAT_02328efc - (uVar3 - DAT_02328ef8);

        }

      }

      else {

        *DAT_02328ee8 = uVar3;

        *puVar1 = DAT_02328eec;

        if (DAT_02328f00 < *DAT_02328efc) {

          *DAT_02328efc = DAT_02328f00;

        }

      }

    }

    else {

      segment_clamp(DAT_02328edc,DAT_02328ee0,DAT_02328ee4);

      puVar1 = DAT_02328edc;

      *DAT_02328ee8 = *DAT_02328edc;

      *puVar1 = DAT_02328eec;

    }

    segment_clamp(DAT_02328f04,DAT_02328ef0,DAT_02328eec);

  }

  return;

}





/* boot_init @ 0x02327AB8 */



void boot_init(undefined4 param_1)



{

  ushort *reg_ptr;

  undefined4 local_10 [2];

  

  reg_ptr = DAT_02328f80/*REG_EXMEMCNT*//*REG_EXMEMCNT*/;

  *DAT_02328f80 = *DAT_02328f80 | (ushort)DAT_02328f84;

  *reg_ptr = *reg_ptr & 0xfff3;

  *reg_ptr = *reg_ptr & 0xffef;

  MI_SetWramBank(3);

  DC_InvalidateRange(DAT_02328f88,DAT_02328f8c);

  local_10[0] = 0;

  SVC_CpuSetFast(local_10,DAT_02328f90,DAT_02328f94);

  *DAT_02328f98/*0x02355608*/ = param_1;

  *DAT_02328f9c = 1;

  card_check_segments();

  boot_copy_check_info();

  MI_CpuFill8(DAT_02328fa0 + 0x19,0,0x37);

  if (*DAT_02328fa4 == 0) {

    *DAT_02328fa8 = *DAT_02328fa8 | DAT_02328fac;

  }

  return;

}





/* card_send_command @ 0x02327B60 */



void card_send_command(int param_1)



{

  undefined1 *reg_ptr;

  int i;

  undefined4 uVar3;

  

  *DAT_02328fe0/*HW_0x040001A1*/ = 0x80;

  i = 0;

  reg_ptr = DAT_02328fe4/*REG_ROMCMD*/;

  do {

    uVar3 = *(undefined4 *)(param_1 + (1 - i) * 4);

    *reg_ptr = (char)((uint)uVar3 >> 0x18);

    reg_ptr[1] = (char)((uint)uVar3 >> 0x10);

    reg_ptr[2] = (char)((uint)uVar3 >> 8);

    reg_ptr[3] = (char)uVar3;

    reg_ptr = reg_ptr + 4;

    i = i + 1;

  } while (i < 2);

  return;

}





/* card_read_block @ 0x02327B98 */



void card_read_block(uint param_1,undefined4 *param_2,int param_3)



{

  uint *reg_ptr;

  undefined4 *ipc_msg;

  uint uVar3;

  uint uVar4;

  uint uVar5;

  undefined4 *puVar6;

  int local_20;

  uint local_1c;

  

  local_20 = param_1 << 0x18;

  local_1c = param_1 >> 8 | DAT_02329038;

  card_send_command(&local_20);

  reg_ptr = DAT_02329044/*REG_ROMCTRL*//*REG_ROMCTRL*/;

  *DAT_02329044 = *DAT_0232903c | DAT_02329040;

  uVar4 = DAT_02329050;

  uVar3 = DAT_0232904c;

  ipc_msg = DAT_02329048/*REG_IPCFIFORECV*/;

  puVar6 = (undefined4 *)((int)param_2 + param_3);

  do {

    uVar5 = *reg_ptr;

    if ((uVar5 & uVar4) != 0) {

      if (param_2 < puVar6) {

        *param_2 = *ipc_msg;

      }

      param_2 = param_2 + 1;

    }

  } while ((uVar5 & uVar3) != 0);

  return;

}





/* card_read_rom @ 0x02327C04 */



void card_read_rom(int param_1,int param_2,int param_3)



{

  int iVar1;

  

  for (; 0 < param_3; param_3 = param_3 - iVar1) {

    iVar1 = param_3;

    if (DAT_0232908c <= param_3) {

      iVar1 = DAT_0232908c;

    }

    card_read_block(param_1,param_2,iVar1);

    param_1 = param_1 + iVar1;

    param_2 = param_2 + iVar1;

  }

  return;

}





/* card_start_read_id @ 0x02327C40 */



void card_start_read_id(void)



{

  undefined4 local_10;

  undefined4 local_c;

  

  local_10 = 0;

  local_c = DAT_023290b4;

  card_send_command(&local_10);

  *DAT_023290c0/*REG_ROMCTRL*/ = *(uint *)(DAT_023290b8/*0x02355F20*/ + 4) | DAT_023290bc;

  return;

}





/* card_is_loaded @ 0x02327C74 */



undefined4 card_is_loaded(void)



{

  if ((*DAT_023290d8 & DAT_023290dc) != 0) {

    return 1;

  }

  return 0;

}





/* card_is_reading_id @ 0x02327C90 */



undefined4 card_is_reading_id(void)



{

  if (*DAT_023290f0/*0x02355F20*/ == 1) {

    return 1;

  }

  return 0;

}





/* card_finish_read_id @ 0x02327CA4 */



void card_finish_read_id(void)



{

  int iVar1;

  

  iVar1 = card_is_reading_id();

  while (iVar1 != 0) {

    card_check_pulled_out();

    iVar1 = card_is_reading_id();

  }

  return;

}





/* card_check_pulled_out @ 0x02327CC4 */



undefined2 card_check_pulled_out(void)



{

  int iVar1;

  

  iVar1 = card_is_loaded();

  if (iVar1 == 0) {

    return 0;

  }

  if (*DAT_02329198/*0x02355F20*//*0x02355F20*/ == 0) {

    iVar1 = OS_TryLockCard((short)DAT_02329198[2]);

    if (iVar1 == 0) {

      card_start_read_id();

      *DAT_02329198 = 1;

    }

  }

  else if ((*DAT_02329198 == 1) && ((*DAT_0232919c/*REG_ROMCTRL*/ & DAT_023291a0) != 0)) {

    if ((*DAT_023291a4/*REG_IPCFIFORECV*/ != *DAT_023291a8) && ((*DAT_023291ac & 2) != 0)) {

      *(undefined2 *)((int)DAT_02329198 + 10) = 1;

    }

    OS_UnlockCard((short)DAT_02329198[2]);

    *DAT_02329198 = 0;

  }

  return *(undefined2 *)((int)DAT_02329198 + 10);

}





/* card_init_check @ 0x02327D60 */



void card_init_check(void)



{

  int iVar1;

  undefined2 uVar2;

  

  uVar2 = OS_GetLockID();

  ctx = DAT_023291c8/*0x02355F20*//*0x02355F20*/;

  *(undefined2 *)(DAT_023291c8 + 8) = uVar2;

  *(undefined4 *)(ctx + 4) = *DAT_023291cc;

  return;

}





/* nvram_run @ 0x02327F18 */



undefined4 nvram_run(int param_1,uint param_2,uint param_3,uint param_4)



{

  uint uVar1;

  uint uVar2;

  uint uVar3;

  int iVar4;

  uint uVar5;

  uint uVar6;

  uint uVar7;

  uint uVar8;

  uint uVar9;

  uint uVar10;

  uint uVar11;

  uint uVar12;

  uint uVar13;

  bool bVar14;

  bool nibble;

  longlong lVar16;

  longlong lVar17;

  undefined8 uVar18;

  undefined4 local_b8;

  undefined4 local_b4;

  

  lVar16 = CONCAT44(local_b8,local_b4);

  uVar1 = param_2 >> 0x10 & 0xff;

  uVar2 = uVar1 | DAT_02329688;

  uVar6 = param_2 & DAT_0232968c | DAT_02329690;

  uVar7 = param_3 & DAT_0232968c | DAT_02329694;

  uVar8 = param_4 >> 0x10 | DAT_02329698;

  uVar9 = param_4 & DAT_0232968c | DAT_0232969c;

  uVar1 = uVar1 | DAT_023296a0;

  param_3 = param_3 | DAT_023296a4;

  uVar10 = param_4 >> 0x10 | DAT_02329694;

  uVar11 = param_4 & DAT_0232968c | DAT_023296a8;

  ctx = (uint)DAT_023296ac/*0x02355FC0*//*0x02355FC0*/ >> 0x18 | DAT_023296b0;

  uVar13 = (uint)DAT_023296ac >> 8 & DAT_0232968c | DAT_02329690;

  uVar3 = (int)DAT_023296ac << 8 & DAT_023296b4 | DAT_023296b8;

  nibble = false;

  do {

    do {

      while (!nibble) {

        *DAT_023296bc/*0x02355F34*//*0x02355F34*/ = 0;

        switch(param_1) {

        case 1:

          iVar4 = PXI_SendWordByFifo(4,uVar2,0);

          if (iVar4 < 0) {

            nibble = false;

          }

          else {

            iVar4 = PXI_SendWordByFifo(4,uVar6,0);

            if (iVar4 < 0) {

              nibble = false;

            }

            else {

              iVar4 = PXI_SendWordByFifo(4,DAT_023296a4,0);

              if (iVar4 < 0) {

                nibble = false;

              }

              else {

                iVar4 = PXI_SendWordByFifo(4,uVar7,0);

                if (iVar4 < 0) {

                  nibble = false;

                }

                else {

                  iVar4 = PXI_SendWordByFifo(4,uVar8,0);

                  if (iVar4 < 0) {

                    nibble = false;

                  }

                  else {

                    iVar4 = PXI_SendWordByFifo(4,uVar9,0);

                    if (iVar4 < 0) {

                      nibble = false;

                    }

                    else {

                      nibble = true;

                    }

                  }

                }

              }

            }

          }

          break;

        case 2:

          iVar4 = PXI_SendWordByFifo(4,DAT_023296c0,0);

          if (iVar4 < 0) {

            nibble = false;

          }

          else {

            nibble = true;

          }

          break;

        case 3:

          iVar4 = PXI_SendWordByFifo(4,ctx,0);

          nibble = false;

          if (-1 < iVar4) {

            iVar4 = PXI_SendWordByFifo(4,uVar6,0);

            if (iVar4 < 0) {

              nibble = false;

            }

            else {

              iVar4 = PXI_SendWordByFifo(4,param_3,0);

              if (iVar4 < 0) {

                nibble = false;

              }

              else {

                iVar4 = PXI_SendWordByFifo(4,uVar10,0);

                if (iVar4 < 0) {

                  nibble = false;

                }

                else {

                  iVar4 = PXI_SendWordByFifo(4,uVar11,0);

                  if (iVar4 < 0) {

                    nibble = false;

                  }

                  else {

                    nibble = true;

                  }

                }

              }

            }

          }

          lVar16 = OS_GetTick();

          break;

        case 4:

        case 5:

          iVar4 = PXI_SendWordByFifo(4,uVar12,0);

          if (iVar4 < 0) {

            nibble = false;

          }

          else {

            iVar4 = PXI_SendWordByFifo(4,uVar13,0);

            if (iVar4 < 0) {

              nibble = false;

            }

            else {

              iVar4 = PXI_SendWordByFifo(4,uVar3,0);

              if (iVar4 < 0) {

                nibble = false;

              }

              else {

                nibble = true;

              }

            }

          }

          break;

        case 6:

          iVar4 = PXI_SendWordByFifo(4,DAT_023296c4,0);

          if (iVar4 < 0) {

            nibble = false;

          }

          else {

            nibble = true;

          }

        }

      }

    } while (*DAT_023296bc != 1);

    bVar14 = false;

    if (*DAT_023296c8/*0x02355F2C*/ != 0) {

      return 0;

    }

    nibble = false;

    switch(param_1) {

    case 1:

      return 1;

    case 2:

      param_1 = 4;

      nibble = bVar14;

      break;

    case 3:

      param_1 = 5;

      nibble = bVar14;

      break;

    case 4:

    case 5:

      DC_InvalidateRange(DAT_023296ac,1);

      if (param_1 == 4) {

        if ((*DAT_023296ac & 2) == 0) {

          return 0;

        }

        param_1 = 3;

        nibble = bVar14;

        break;

      }

      if ((*DAT_023296ac & 1) == 0) {

        return 1;

      }

      if ((*DAT_023296ac & 0x20) == 0) {

        lVar17 = OS_GetTick();

        i = (uint)(lVar17 - lVar16);

        uVar18 = _ll_udiv(i * 0x40,

                              (int)((ulonglong)(lVar17 - lVar16) >> 0x20) * 0x40 | i >> 0x1a,

                              DAT_023296cc,0);

        iVar4 = (int)((ulonglong)uVar18 >> 0x20);

        nibble = (uint)uVar18 <= DAT_023296d0;

        if ((uint)-iVar4 < (uint)nibble) {

          SVC_WaitByLoop(DAT_023296d4,-(uint)!nibble - iVar4);

          nibble = bVar14;

          break;

        }

      }

      param_1 = 6;

      nibble = bVar14;

      break;

    case 6:

      return 0;

    }

  } while( true );

}





/* settings_select_copy @ 0x02328288 */



undefined4 settings_select_copy(int param_1)



{

  ushort *ctx;

  uint uVar2;

  int iVar3;

  char *pcVar4;

  uint i;

  uint uVar6;

  

  uVar6 = 0;

  i = 0;

  do {

    pcVar4 = (char *)(param_1 + i * 0x80);

    uVar2 = SVC_GetCRC16(DAT_02329790,pcVar4,0x70);

    if ((((uVar2 == *(ushort *)(pcVar4 + 0x72)) && (*(ushort *)(pcVar4 + 0x70) < 0x80)) &&

        (*pcVar4 == '\x05')) && (iVar3 = settings_check_fields(pcVar4), iVar3 != 0)) {

      uVar6 = uVar6 | 1 << (i & 0xff) & 0xffffU;

    }

    ctx = DAT_02329794/*0x02330690*//*0x02330690*/;

    i = i + 1 & 0xffff;

  } while (i < 2);

  if (uVar6 == 3) {

    if ((*(short *)(param_1 + 0x70) + 1U & 0x7f) == *(ushort *)(param_1 + 0xf0)) {

      *DAT_02329794 = 1;

    }

    else {

      *DAT_02329794 = 0;

    }

  }

  else {

    if (uVar6 == 0) {

      return 1;

    }

    *DAT_02329794 = 0;

    do {

      if ((uVar6 & 1 << (*puVar1 & 0xff)) != 0) {

        return 0;

      }

      *puVar1 = *puVar1 + 1;

    } while (*puVar1 < 2);

  }

  return 0;

}





/* settings_write @ 0x02328348 */



void settings_write(undefined4 *param_1)



{

  ushort *puVar1;

  int *piVar2;

  undefined2 uVar3;

  int iVar4;

  undefined4 uVar5;

  int iVar6;

  undefined4 uVar7;

  undefined4 *ctx;

  bool bVar9;

  

  if ((*DAT_02329834/*0x02330690*//*0x02330690*/ == 0xff) && (iVar4 = settings_read(0), iVar4 != 0)) {

    *DAT_02329834 = 0;

  }

  *(undefined1 *)param_1 = 5;

  iVar4 = 0xe;

  ctx = DAT_02329838/*0x02355F40*//*0x02355F40*/;

  do {

    uVar5 = *param_1;

    uVar7 = param_1[1];

    param_1 = param_1 + 2;

    *ctx = uVar5;

    ctx[1] = uVar7;

    ctx = ctx + 2;

    iVar4 = iVar4 + -1;

  } while (iVar4 != 0);

  uVar3 = SVC_GetCRC16(DAT_0232983c,DAT_02329838,0x70);

  *(undefined2 *)((int)DAT_02329838 + 0x72) = uVar3;

  ctx = DAT_02329840/*0x02355F30*//*0x02355F30*/;

  *(ushort *)(DAT_02329838 + 0x1c) = *DAT_02329840;

  *ctx = *ctx + 1 & 0x7f;

  DC_FlushRange(DAT_02329838,0x80);

  piVar2 = DAT_02329844;

  ctx = DAT_02329834;

  iVar4 = 7;

  do {

    *ctx = *ctx ^ 1;

    iVar6 = nvram_run(2,*piVar2 + (uint)*ctx * 0x100,0x80,DAT_02329838);

    if (iVar6 != 0) {

      return;

    }

    SVC_WaitByLoop(DAT_02329848);

    bVar9 = iVar4 != 0;

    iVar4 = iVar4 + -1;

  } while (bVar9);

  return;

}





/* settings_check_fields @ 0x023283FC */



undefined4 settings_check_fields(int param_1)



{

  if (((int)((uint)*(ushort *)(param_1 + 100) << 0x12) < 0) &&

     (5 < (*(ushort *)(param_1 + 100) & 7))) {

    return 0;

  }

  if (((int)((uint)*(ushort *)(param_1 + 100) << 0x15) < 0) &&

     ((0xc < *(byte *)(param_1 + 3) || (0x1f < *(byte *)(param_1 + 4))))) {

    return 0;

  }

  if (((int)((uint)*(ushort *)(param_1 + 100) << 0x10) < 0) && (10 < *(byte *)(param_1 + 0x1a))) {

    return 0;

  }

  if (0x1a < *(byte *)(param_1 + 0x50)) {

    return 0;

  }

  if ((*(byte *)(param_1 + 0x52) < 0x18) && (*(byte *)(param_1 + 0x53) < 0x3c)) {

    return 1;

  }

  return 0;

}





/* settings_read @ 0x02328474 */



undefined4 settings_read(int param_1)



{

  int *piVar1;

  int *piVar2;

  int iVar3;

  int iVar4;

  int ctx;

  undefined4 local_1c;

  

  ctx = DAT_02329958/*0x02355F40*/;

  local_1c = 0;

  PXI_SetFifoRecvCallback(4,DAT_0232995c/*0x02327EED*/);

  piVar1 = DAT_02329960;

  do {

    iVar3 = nvram_run(1,*piVar1,0x80,ctx);

    iVar4 = DAT_02329964;

    piVar2 = DAT_02329960;

  } while (iVar3 == 0);

  do {

    iVar3 = nvram_run(1,*piVar2 + iVar4,0x80,ctx + 0x80);

  } while (iVar3 == 0);

  DC_InvalidateRange(ctx,DAT_02329964);

  iVar4 = settings_select_copy(ctx);

  if (iVar4 == 0) {

    ctx = iVar5 + (uint)*DAT_0232996c/*0x02330690*/ * 0x80;

    *DAT_02329968/*0x02355F30*//*0x02355F30*/ = *(short *)(iVar5 + 0x70) + 1U & 0x7f;

    if (param_1 != 0) {

      SVC_CpuSet(iVar5,param_1,0x38);

    }

  }

  else {

    local_1c = 1;

    *DAT_02329968 = 1;

  }

  return local_1c;

}





/* agb_logo_hash @ 0x02328520 */



uint agb_logo_hash(byte *param_1,int param_2)



{

  bool bVar1;

  int iVar2;

  uint uVar3;

  uint uVar4;

  int iVar5;

  

  uVar4 = 0;

  do {

    uVar3 = (uint)*param_1;

    uVar4 = uVar4 >> 3 | uVar4 << 0x1d;

    iVar2 = 4;

    do {

      uVar4 = uVar4 ^ uVar3;

      uVar3 = uVar3 << 8;

      iVar5 = iVar2 + -1;

      bVar1 = 0 < iVar2;

      iVar2 = iVar5;

    } while (iVar5 != 0 && bVar1);

    param_1 = param_1 + 1;

    iVar2 = param_2 + -1;

    bVar1 = 0 < param_2;

    param_2 = iVar2;

  } while (iVar2 != 0 && bVar1);

  return (uVar4 << 0x1b) >> 0x1e;

}





/* agb_copy_logo_block @ 0x02328544 */



void agb_copy_logo_block(int param_1,int param_2)



{

                    /* WARNING: Could not recover jumptable at 0x023299a4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_023299ac/*0x0232C76B*/)(param_2 * 0x14 + DAT_023299a8,param_1 + param_2 * 0x14,10);

  return;

}





/* agb_read_logo @ 0x02328560 */



uint agb_read_logo(undefined4 param_1)



{

  ushort uVar1;

  int iVar2;

  undefined4 uVar3;

  int iVar4;

  uint uVar5;

  ushort *puVar6;

  

  uVar3 = DAT_02329a24;

  if ((*DAT_02329a1c & 0x80) != 0) {

    uVar3 = DAT_02329a20;

  }

  SVC_CpuSet(uVar3,param_1,10);

  iVar4 = agb_logo_hash(DAT_02329a28 + -1,0x1b);

  iVar2 = DAT_02329a30;

  puVar6 = (ushort *)(DAT_02329a2c/*0x02330694*/ + (*DAT_02329a28 & 3) * 0x30 + i * 0xc);

  i = 0;

  do {

    uVar5 = agb_copy_logo_block(param_1,i);

    if ((2 < i) && (i < 9)) {

      uVar1 = *puVar6;

      puVar6 = puVar6 + 1;

      uVar5 = (uint)*(ushort *)((uint)uVar1 * 2 + iVar2);

    }

    i = i + 1;

  } while (i < 0xb);

  return uVar5;

}





/* agb_logo_is_valid @ 0x023285E4 */



undefined4 agb_logo_is_valid(ushort *param_1)



{

  ushort *puVar1;

  uint uVar2;

  int i;

  

  i = 0;

  puVar1 = DAT_02329a7c;

  while( true ) {

    if (i == 0x4c) {

      uVar2 = (DAT_02329a80 ^ 0x84) & 0xffff;

    }

    else {

      uVar2 = DAT_02329a80;

      if (i == 0x4d) {

        uVar2 = (DAT_02329a80 ^ 3) & 0xffff;

      }

    }

    if ((uVar2 & *param_1) != (uint)*puVar1) break;

    puVar1 = puVar1 + 1;

    param_1 = param_1 + 1;

    i = i + 1;

    if (0x4d < i) {

      return 1;

    }

  }

  return 0;

}





/* agb_is_inserted @ 0x02328634 */



undefined4 agb_is_inserted(void)



{

  undefined4 uVar1;

  

  OS_LockCartridge(0x6d);

  agb_read_logo(DAT_02329aa8/*0x02356040*//*0x02356040*/);

  uVar1 = agb_logo_is_valid(DAT_02329aa8);

  OS_UnLockCartridge(0x6d);

  return uVar1;

}





/* logo_decode @ 0x0232865C */



undefined8 logo_decode(undefined4 param_1,undefined4 *param_2,int param_3)



{

  int iVar1;

  

  iVar1 = param_3;

  MIi_CpuCopy16(DAT_02329af0/*0x023301BC*/,param_3,0x24);

  MIi_CpuCopy16(param_1,param_3 + 0x24,0x9c);

  SVC_UncompressHuffmanFromDevice(param_3,param_2,param_2 + 0x40,DAT_02329af4/*0x023301A8*/,param_1,param_2,iVar1);

  *param_2 = DAT_02329af8;

  svc_diff16_unfilter(param_2,param_3);

  SVC_UnpackBits(param_3,param_2,DAT_02329afc/*0x02330754*/);

  return CONCAT44(param_2,param_1);

}





/* svc_diff16_unfilter @ 0x023286B0 */



void svc_diff16_unfilter(void)



{

  software_interrupt(0x18);

  return;

}





/* logo_stream_init @ 0x023286B4 */



undefined4 logo_stream_init(undefined4 *param_1)



{

  return *param_1;

}





/* logo_stream_read_word @ 0x023286C0 */



undefined4 logo_stream_read_word(undefined4 param_1,undefined4 param_2,int param_3)



{

  undefined4 uVar1;

  

  if (param_3 != 0) {

    uVar1 = logo_stream_init();

    return uVar1;

  }

  return 0;

}





/* logo_decode_chars @ 0x023286DC */



void logo_decode_chars(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)



{

  undefined1 auStack_110 [256];

  

  *(uint *)(DAT_02329b60/*0x02330754*//*0x02330754*/ + 4) =

       *(uint *)(DAT_02329b60 + 4) & DAT_02329b64 | param_3 - 1U & DAT_02329b68;

  logo_decode(param_1,param_4,auStack_110);

  MIi_CpuCopyFast(param_4,param_2,DAT_02329b6c);

  return;

}





/* decomp_huffman @ 0x02328720 */



undefined4 decomp_huffman(int param_1,int param_2)



{

  ushort uVar1;

  int *piVar2;

  undefined4 uVar3;

  undefined1 *puVar4;

  undefined1 *puVar5;

  int extraout_r1;

  ushort *puVar6;

  ushort *puVar7;

  undefined1 *puVar8;

  uint uVar9;

  uint uVar10;

  int iVar11;

  int iVar12;

  int iVar13;

  uint uVar14;

  uint *puVar15;

  int iVar16;

  uint uVar17;

  uint uVar18;

  uint *puVar19;

  undefined8 uVar20;

  uint local_2c;

  

  uVar9 = *(uint *)(param_2 + 4);

  uVar9 = (uVar9 ^ (uVar9 ^ (uVar9 >> 0x10 | uVar9 << 0x10)) & 0xff00ffff) >> 8;

  puVar19 = &local_2c;

  local_2c = uVar9;

  if (DAT_02329f88/*0x023FE000*/ < param_1 + uVar9) {

    decomp_huffman_abort(0);

    param_2 = extraout_r1;

    puVar19 = (uint *)&stack0xffffffd8;

  }

  j = DAT_02329f8c/*RUNTIME_0x023DEF20*//*RUNTIME_0x023DEF20*/;

  uVar10 = *(uint *)(param_2 + 8);

  DAT_02329f8c[4] = param_2 + 0xc;

  j[5] = param_2 + ((uVar10 >> 8 | uVar10 << 0x18) ^

                        ((uVar10 ^ (uVar10 >> 0x10 | uVar10 << 0x10)) & 0xff00ffff) >> 8);

  *j = 0;

  j[1] = 0;

  j[2] = 0x200;

  j[3] = 0x800;

  decomp_huffman_get_bits();

  uVar3 = decomp_huffman_get_bits();

  j = DAT_02329f8c;

  ctx = CONCAT44(DAT_02329f94/*RUNTIME_0x023DEF60*//*RUNTIME_0x023DEF60*/,uVar3);

  iVar11 = DAT_02329f8c[2];

  puVar7 = DAT_02329f94;

  i = iVar11;

  do {

    while( true ) {

      iVar16 = j[6];

      if (*j == 0x1f) {

        uVar10 = *(uint *)j[4];

        uVar10 = (uVar10 >> 8 | uVar10 << 0x18) ^

                 ((uVar10 ^ (uVar10 >> 0x10 | uVar10 << 0x10)) & 0xff00ffff) >> 8;

        j[4] = (int)((uint *)j[4] + 1);

        iVar12 = 0;

      }

      else {

        uVar10 = iVar16 << 1;

        iVar12 = *j + 1;

      }

      j[6] = uVar10;

      *j = iVar12;

      if (-1 < iVar16) break;

      puVar6 = puVar7 + 1;

      *puVar7 = (ushort)i | 0x8000;

      puVar7 = puVar7 + 2;

      *puVar6 = (ushort)i | 0x4000;

      iVar11 = iVar11 + 1;

      i = i + 1;

    }

    ctx = decomp_huffman_get_bits((int)ctx,(int)((ulonglong)ctx >> 0x20));

    iVar16 = DAT_02329f9c/*RUNTIME_0x023DF160*//*RUNTIME_0x023DF160*/;

    i = DAT_02329f98/*0x023E0160*//*0x023E0160*/;

    uVar10 = 0;

    while( true ) {

      puVar7 = puVar7 + -1;

      uVar14 = *puVar7 & 0x3fff;

      if ((*puVar7 & 0x8000) == 0) break;

      *(short *)(iVar16 + uVar14 * 2) = (short)uVar10;

      uVar10 = uVar14;

      if (puVar7 == (ushort *)((ulonglong)ctx >> 0x20)) {

        j[8] = uVar14;

        j = DAT_02329f90/*RUNTIME_0x023DEF24*//*RUNTIME_0x023DEF24*/;

        ctx = CONCAT44(DAT_02329f94,(int)ctx);

        iVar11 = DAT_02329f90[2];

        puVar7 = DAT_02329f94;

        i = iVar11;

        do {

          while( true ) {

            iVar16 = j[6];

            if (*j == 0x1f) {

              uVar10 = *(uint *)j[4];

              uVar10 = (uVar10 >> 8 | uVar10 << 0x18) ^

                       ((uVar10 ^ (uVar10 >> 0x10 | uVar10 << 0x10)) & 0xff00ffff) >> 8;

              j[4] = (int)((uint *)j[4] + 1);

              iVar12 = 0;

            }

            else {

              uVar10 = iVar16 << 1;

              iVar12 = *j + 1;

            }

            j[6] = uVar10;

            *j = iVar12;

            if (-1 < iVar16) break;

            puVar6 = puVar7 + 1;

            *puVar7 = (ushort)i | 0x8000;

            puVar7 = puVar7 + 2;

            *puVar6 = (ushort)i | 0x4000;

            iVar11 = iVar11 + 1;

            i = i + 1;

          }

          ctx = decomp_huffman_get_bits((int)ctx,(int)((ulonglong)ctx >> 0x20));

          iVar16 = DAT_02329fa4/*0x023E5160*//*0x023E5160*/;

          i = DAT_02329fa0/*0x023E1160*//*0x023E1160*/;

          uVar10 = 0;

          while( true ) {

            puVar7 = puVar7 + -1;

            uVar14 = *puVar7 & 0x3fff;

            if ((*puVar7 & 0x8000) == 0) break;

            *(short *)(iVar16 + uVar14 * 2) = (short)uVar10;

            uVar10 = uVar14;

            if (puVar7 == (ushort *)((ulonglong)ctx >> 0x20)) {

              j[8] = uVar14;

              puVar5 = (undefined1 *)ctx;

              while (j = DAT_02329f8c, uVar9 != 0) {

                i = *DAT_02329f8c;

                puVar15 = (uint *)DAT_02329f8c[4];

                uVar14 = DAT_02329f8c[8];

                uVar10 = DAT_02329f8c[6];

                while (0x1ff < uVar14) {

                  if (i == 0x1f) {

                    uVar17 = *puVar15;

                    uVar17 = (uVar17 >> 8 | uVar17 << 0x18) ^

                             ((uVar17 ^ (uVar17 >> 0x10 | uVar17 << 0x10)) & 0xff00ffff) >> 8;

                    i = 0;

                    puVar15 = puVar15 + 1;

                  }

                  else {

                    uVar17 = uVar10 << 1;

                    i = i + 1;

                  }

                  if ((int)uVar10 < 0) {

                    uVar1 = *(ushort *)(DAT_02329f9c + uVar14 * 2);

                  }

                  else {

                    uVar1 = *(ushort *)(DAT_02329f98 + uVar14 * 2);

                  }

                  uVar10 = uVar17;

                  uVar14 = (uint)uVar1;

                }

                *DAT_02329f8c = i;

                j[4] = (int)puVar15;

                j[6] = uVar10;

                j = DAT_02329f90;

                if (uVar14 < 0x100) {

                  *puVar5 = (char)uVar14;

                  uVar9 = uVar9 - 1;

                  puVar5 = puVar5 + 1;

                }

                else {

                  i = *DAT_02329f90;

                  puVar15 = (uint *)DAT_02329f90[4];

                  uVar17 = DAT_02329f90[8];

                  uVar10 = DAT_02329f90[6];

                  while (0x7ff < uVar17) {

                    if (i == 0x1f) {

                      uVar18 = *puVar15;

                      uVar18 = (uVar18 >> 8 | uVar18 << 0x18) ^

                               ((uVar18 ^ (uVar18 >> 0x10 | uVar18 << 0x10)) & 0xff00ffff) >> 8;

                      i = 0;

                      puVar15 = puVar15 + 1;

                    }

                    else {

                      uVar18 = uVar10 << 1;

                      i = i + 1;

                    }

                    if ((int)uVar10 < 0) {

                      uVar1 = *(ushort *)(DAT_02329fa4 + uVar17 * 2);

                    }

                    else {

                      uVar1 = *(ushort *)(DAT_02329fa0 + uVar17 * 2);

                    }

                    uVar10 = uVar18;

                    uVar17 = (uint)uVar1;

                  }

                  *DAT_02329f90 = i;

                  j[4] = (int)puVar15;

                  j[6] = uVar10;

                  i = uVar14 - 0xfd;

                  uVar9 = uVar9 - i;

                  puVar4 = puVar5;

                  puVar8 = puVar5 + (-1 - uVar17);

                  do {

                    i = i + -1;

                    puVar5 = puVar4 + 1;

                    *puVar4 = *puVar8;

                    puVar4 = puVar5;

                    puVar8 = puVar8 + 1;

                  } while (i != 0);

                }

              }

              return *puVar19;

            }

          }

          *(short *)(i + uVar14 * 2) = (short)uVar10;

          i = iVar11;

        } while( true );

      }

    }

    *(short *)(i + uVar14 * 2) = (short)uVar10;

    i = iVar11;

  } while( true );

}





/* decomp_huffman_part_198 @ 0x023288B8 */



undefined4

decomp_huffman_part_198(undefined4 param_1,undefined4 param_2,ushort *param_3,undefined4 param_4,

            undefined4 param_5)



{

  ushort uVar1;

  int *j;

  int iVar3;

  undefined1 *puVar4;

  undefined1 *puVar5;

  ushort *puVar6;

  uint uVar7;

  undefined1 *puVar8;

  int unaff_r4;

  ushort unaff_r5;

  ushort unaff_r6;

  uint unaff_r7;

  int iVar9;

  uint *unaff_r9;

  uint uVar10;

  uint *puVar11;

  uint uVar12;

  uint uVar13;

  int *unaff_r11;

  undefined8 uVar14;

  

  do {

    uVar7 = *unaff_r9;

    uVar7 = (uVar7 >> 8 | uVar7 << 0x18) ^

            ((uVar7 ^ (uVar7 >> 0x10 | uVar7 << 0x10)) & 0xff00ffff) >> 8;

    unaff_r11[4] = (int)(unaff_r9 + 1);

    iVar9 = 0;

    while( true ) {

      unaff_r11[6] = uVar7;

      *unaff_r11 = iVar9;

      if (unaff_r7 == 0) {

        uVar14 = decomp_huffman_get_bits();

        iVar3 = DAT_02329fa4;

        iVar9 = DAT_02329fa0;

        uVar7 = 0;

        while( true ) {

          param_3 = param_3 + -1;

          uVar10 = *param_3 & 0x3fff;

          if ((*param_3 & 0x8000) == 0) break;

          *(short *)(iVar3 + uVar10 * 2) = (short)uVar7;

          uVar7 = uVar10;

          if (param_3 == (ushort *)((ulonglong)uVar14 >> 0x20)) {

            unaff_r11[8] = uVar10;

            puVar5 = (undefined1 *)uVar14;

            while (piVar2 = DAT_02329f8c, unaff_r4 != 0) {

              i = *DAT_02329f8c;

              puVar11 = (uint *)DAT_02329f8c[4];

              uVar10 = DAT_02329f8c[8];

              uVar7 = DAT_02329f8c[6];

              while (0x1ff < uVar10) {

                if (i == 0x1f) {

                  uVar12 = *puVar11;

                  uVar12 = (uVar12 >> 8 | uVar12 << 0x18) ^

                           ((uVar12 ^ (uVar12 >> 0x10 | uVar12 << 0x10)) & 0xff00ffff) >> 8;

                  i = 0;

                  puVar11 = puVar11 + 1;

                }

                else {

                  uVar12 = uVar7 << 1;

                  i = i + 1;

                }

                if ((int)uVar7 < 0) {

                  uVar1 = *(ushort *)(DAT_02329f9c + uVar10 * 2);

                }

                else {

                  uVar1 = *(ushort *)(DAT_02329f98 + uVar10 * 2);

                }

                uVar7 = uVar12;

                uVar10 = (uint)uVar1;

              }

              *DAT_02329f8c = i;

              piVar2[4] = (int)puVar11;

              piVar2[6] = uVar7;

              piVar2 = DAT_02329f90;

              if (uVar10 < 0x100) {

                *puVar5 = (char)uVar10;

                unaff_r4 = unaff_r4 + -1;

                puVar5 = puVar5 + 1;

              }

              else {

                i = *DAT_02329f90;

                puVar11 = (uint *)DAT_02329f90[4];

                uVar12 = DAT_02329f90[8];

                uVar7 = DAT_02329f90[6];

                while (0x7ff < uVar12) {

                  if (i == 0x1f) {

                    uVar13 = *puVar11;

                    uVar13 = (uVar13 >> 8 | uVar13 << 0x18) ^

                             ((uVar13 ^ (uVar13 >> 0x10 | uVar13 << 0x10)) & 0xff00ffff) >> 8;

                    i = 0;

                    puVar11 = puVar11 + 1;

                  }

                  else {

                    uVar13 = uVar7 << 1;

                    i = i + 1;

                  }

                  if ((int)uVar7 < 0) {

                    uVar1 = *(ushort *)(DAT_02329fa4 + uVar12 * 2);

                  }

                  else {

                    uVar1 = *(ushort *)(DAT_02329fa0 + uVar12 * 2);

                  }

                  uVar7 = uVar13;

                  uVar12 = (uint)uVar1;

                }

                *DAT_02329f90 = i;

                piVar2[4] = (int)puVar11;

                piVar2[6] = uVar7;

                i = uVar10 - 0xfd;

                unaff_r4 = unaff_r4 - i;

                puVar4 = puVar5;

                puVar8 = puVar5 + (-1 - uVar12);

                do {

                  i = i + -1;

                  puVar5 = puVar4 + 1;

                  *puVar4 = *puVar8;

                  puVar4 = puVar5;

                  puVar8 = puVar8 + 1;

                } while (i != 0);

              }

            }

            return param_5;

          }

        }

        *(short *)(i + uVar10 * 2) = (short)uVar7;

        unaff_r5 = unaff_r6;

      }

      else {

        puVar6 = param_3 + 1;

        *param_3 = unaff_r5 | 0x8000;

        param_3 = param_3 + 2;

        *puVar6 = unaff_r5 | 0x4000;

        unaff_r6 = unaff_r6 + 1;

        unaff_r5 = unaff_r5 + 1;

      }

      unaff_r9 = (uint *)unaff_r11[4];

      unaff_r7 = (uint)unaff_r11[6] >> 0x1f;

      if (*unaff_r11 == 0x1f) break;

      uVar7 = unaff_r11[6] << 1;

      i = *unaff_r11 + 1;

    }

  } while( true );

}





/* decomp_huffman_abort @ 0x02328A88 */



void decomp_huffman_abort(void)



{

  return;

}





/* decomp_huffman_get_bits @ 0x02328A90 */



void decomp_huffman_get_bits(void)



{

  uint uVar1;

  uint uVar2;

  uint *puVar3;

  uint *unaff_r11;

  uint in_r12;

  

  uVar2 = *unaff_r11;

  puVar3 = (uint *)unaff_r11[4];

  if (uVar2 + in_r12 == 0x20) {

    uVar2 = *puVar3;

    unaff_r11[4] = (uint)(puVar3 + 1);

    unaff_r11[6] = (uVar2 >> 8 | uVar2 << 0x18) ^

                   ((uVar2 ^ (uVar2 >> 0x10 | uVar2 << 0x10)) & 0xff00ffff) >> 8;

    *unaff_r11 = 0;

    return;

  }

  if (0x1f < uVar2 + in_r12) {

    uVar1 = *puVar3;

    unaff_r11[4] = (uint)(puVar3 + 1);

    uVar2 = uVar2 + (in_r12 - 0x20);

    *unaff_r11 = uVar2;

    unaff_r11[6] = ((uVar1 >> 8 | uVar1 << 0x18) ^

                   ((uVar1 ^ (uVar1 >> 0x10 | uVar1 << 0x10)) & 0xff00ffff) >> 8) << (uVar2 & 0xff);

    return;

  }

  unaff_r11[6] = unaff_r11[6] << (in_r12 & 0xff);

  *unaff_r11 = uVar2 + in_r12;

  return;

}





/* font_set_default_glyph @ 0x02328B58 */



undefined4 font_set_default_glyph(int param_1)



{

  uint uVar1;

  

  uVar1 = font_find_glyph();

  if (uVar1 != *(ushort *)(param_1 + 0x12)) {

    *(short *)(param_1 + 0x12) = (short)uVar1;

    return 1;

  }

  return 0;

}





/* font_glyph_left @ 0x02328B78 */



undefined1 font_glyph_left(int param_1)



{

  int iVar1;

  

  iVar1 = font_find_glyph();

  return *(undefined1 *)(*(int *)(param_1 + 0xc) + iVar1 * 2);

}





/* font_text_height @ 0x02328B8C */



uint font_text_height(int param_1,short *param_2,int param_3)



{

  uint uVar1;

  short sVar2;

  

  uVar1 = ((uint)*(ushort *)(param_1 + 0x16) << 0x16) >> 0x1b;

  sVar2 = *param_2;

  if (sVar2 != 0) {

    param_3 = param_3 + uVar1;

    do {

      if (sVar2 == 10) {

        uVar1 = uVar1 + param_3;

      }

      param_2 = param_2 + 1;

      sVar2 = *param_2;

    } while (sVar2 != 0);

  }

  return uVar1;

}





/* font_text_width @ 0x02328BAC */



int font_text_width(undefined4 param_1,int param_2,undefined4 param_3)



{

  int result;

  int local_18;

  

  local_18 = 0;

  result = 0;

  while (param_2 != 0) {

    param_2 = font_measure_line(param_1,param_2,&local_18,param_3);

    if (result < local_18) {

      result = local_18;

    }

  }

  return result;

}





/* font_measure_line @ 0x02328BE0 */



short * font_measure_line(undefined4 param_1,short *param_2,int *param_3,int param_4)



{

  short sVar1;

  int iVar2;

  int iVar3;

  

  iVar3 = 0;

  sVar1 = *param_2;

  while( true ) {

    if (sVar1 == 0) {

      if (param_3 != (int *)0x0) {

        if (param_4 < iVar3) {

          iVar3 = iVar3 - param_4;

        }

        *param_3 = iVar3;

      }

      return (short *)0x0;

    }

    if (sVar1 == 10) break;

    if (sVar1 != 0xd) {

      iVar2 = font_glyph_advance(param_1);

      iVar3 = iVar3 + param_4 + iVar2;

    }

    param_2 = param_2 + 1;

    sVar1 = *param_2;

  }

  if (param_3 != (int *)0x0) {

    if (param_4 < iVar3) {

      iVar3 = iVar3 - param_4;

    }

    *param_3 = iVar3;

  }

  return param_2 + 1;

}





/* font_glyph_advance @ 0x02328C44 */



undefined1 font_glyph_advance(int param_1)



{

  int iVar1;

  

  iVar1 = font_find_glyph();

  return *(undefined1 *)(*(int *)(param_1 + 0xc) + iVar1 * 2 + 1);

}





/* font_draw_text @ 0x02328C5C */



void font_draw_text(int param_1,undefined4 param_2,undefined2 param_3,undefined2 param_4,int param_5,

                 int param_6,short *param_7,undefined4 param_8)



{

  short sVar1;

  undefined4 uVar2;

  undefined4 uVar3;

  int iVar4;

  int iVar5;

  int iVar6;

  uint uVar7;

  int iVar8;

  undefined4 local_44;

  int local_30;

  undefined4 local_28;

  

  uVar2 = font_text_width(param_1,param_7,param_5);

  uVar3 = font_text_height(param_1,param_7,param_6);

  local_44 = CONCAT22(local_44._2_2_,param_3);

  iVar4 = coord_align_x(local_44,uVar2);

  local_44 = CONCAT22(local_44._2_2_,param_4);

  local_30 = coord_align_y(local_44,uVar3);

  local_44 = CONCAT22(local_44._2_2_,param_3);

  iVar5 = text_line_align_offset(local_44,uVar2);

  font_measure_line(param_1,param_7,&local_28,param_5);

  local_44 = CONCAT22(local_44._2_2_,param_3);

  iVar6 = text_line_align_offset(local_44,local_28);

  iVar6 = (iVar4 + iVar5) - iVar6;

  sVar1 = *param_7;

  while (sVar1 != 0) {

    if (sVar1 == 10) {

      font_measure_line(param_1,param_7 + 1,&local_28,param_5);

      local_44._2_2_ = (undefined2)((uint)local_44 >> 0x10);

      local_44 = CONCAT22(local_44._2_2_,param_3);

      iVar6 = text_line_align_offset(local_44,local_28);

      iVar6 = (iVar4 + iVar5) - iVar6;

      local_30 = local_30 + (((uint)*(ushort *)(param_1 + 0x16) << 0x16) >> 0x1b) + param_6;

    }

    else if (sVar1 != 0xd) {

      uVar7 = font_find_glyph(param_1);

      iVar8 = (uVar7 & 0xffff) * 2;

      font_draw_glyph(param_1,param_2,iVar6 - (uint)*(byte *)(*(int *)(param_1 + 0xc) + iVar8),local_30

                   ,uVar7 & 0xffff,param_8);

      iVar6 = iVar6 + param_5 + (uint)*(byte *)(*(int *)(param_1 + 0xc) + iVar8 + 1);

    }

    param_7 = param_7 + 1;

    sVar1 = *param_7;

  }

  return;

}





/* text_line_align_offset @ 0x02328D6C */



int text_line_align_offset(int param_1,int param_2)



{

  uint uVar1;

  int iVar2;

  

  uVar1 = (uint)(param_1 << 0x10) >> 0x1e;

  if (uVar1 == 1) {

    iVar2 = _s32_div_f(param_2 + 1,2);

    return iVar2;

  }

  if (uVar1 != 2) {

    param_2 = 0;

  }

  return param_2;

}





/* font_draw_glyph @ 0x02328DA0 */



void font_draw_glyph(int *param_1,undefined4 param_2,int param_3,int param_4,ushort param_5,

                 undefined4 param_6)



{

  ushort uVar1;

  ushort i;

  uint uVar3;

  uint uVar4;

  int iVar5;

  ushort *puVar6;

  int local_34;

  int local_24;

  

  uVar4 = 0;

  i = 0;

  uVar1 = *(ushort *)((int)param_1 + 0x16);

  puVar6 = (ushort *)(*param_1 + (uint)param_5 * (int)(short)param_1[5] * 2);

  local_34 = 0;

  uVar3 = ((uint)uVar1 << 0x16) >> 0x1b;

  if (uVar3 != 0) {

    local_24 = 0;

    do {

      if ((uVar1 & 0x1f) != 0) {

        iVar5 = local_24;

        do {

          if (i == 0) {

            uVar4 = (uint)*puVar6;

          }

          if ((uVar4 & 1) == 0) {

            canvas_plot(param_2,param_3 + iVar5,param_4 + local_34,param_6);

          }

          uVar4 = (uVar4 << 0xf) >> 0x10;

          i = i + 1;

          if (0xf < i) {

            puVar6 = puVar6 + 1;

            i = 0;

          }

          iVar5 = iVar5 + 1;

        } while (iVar5 < (int)(uVar1 & 0x1f));

      }

      local_34 = local_34 + 1;

    } while (local_34 < (int)uVar3);

  }

  return;

}





/* font_draw_char @ 0x02328E3C */



void font_draw_char(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,

                 undefined2 param_5,undefined4 param_6)



{

  undefined2 uVar1;

  

  uVar1 = font_find_glyph(param_1,param_5);

  font_draw_glyph(param_1,param_2,param_3,param_4,uVar1,param_6);

  return;

}





/* canvas_plot @ 0x02328E70 */



void canvas_plot(int param_1)



{

  if (*(short *)(param_1 + 8) == 0) {

    canvas_put_pixel();

  }

  return;

}





/* canvas_put_pixel @ 0x02328E84 */



void canvas_put_pixel(int *param_1,uint param_2,uint param_3,uint param_4)



{

  int iVar1;

  int iVar2;

  int iVar3;

  

  if ((((-1 < (int)param_2) && ((int)param_2 < (int)(uint)*(ushort *)(param_1 + 1))) &&

      (-1 < (int)param_3)) && ((int)param_3 < (int)(uint)*(ushort *)((int)param_1 + 6))) {

    iVar3 = *param_1 +

            (((int)param_2 >> 3) * 0x10 +

            ((int)param_3 >> 3) * ((int)((uint)*(ushort *)(param_1 + 1) << 4) >> 3)) * 2;

    iVar2 = (((int)param_2 >> 2 & 1U) + (param_3 & 7) * 2) * 2;

    iVar1 = (param_2 & 3) << 2;

    *(ushort *)(iVar3 + iVar2) =

         *(ushort *)(iVar3 + iVar2) & ~(ushort)(0xf << iVar1) | (ushort)((param_4 & 0xf) << iVar1);

  }

  return;

}





/* font_find_glyph @ 0x02328F04 */



int font_find_glyph(int param_1,uint param_2)



{

  ushort *puVar1;

  int iVar2;

  ushort *puVar3;

  uint uVar4;

  int result;

  

  uVar4 = 0;

  result = 0;

  if (*(ushort *)(param_1 + 0x1a) != 0) {

    puVar1 = *(ushort **)(param_1 + 8);

    iVar2 = 0;

    puVar3 = puVar1;

    do {

      if ((*puVar3 <= param_2) && (param_2 <= *(ushort *)((int)puVar1 + iVar2 + 2))) {

        return (uVar4 + param_2) - (uint)puVar1[result * 2];

      }

      uVar4 = uVar4 + ((uint)*(ushort *)((int)puVar1 + iVar2 + 2) -

                      (uint)*(ushort *)((int)puVar1 + iVar2)) + 1;

      puVar3 = puVar3 + 2;

      iVar2 = iVar2 + 4;

      result = result + 1;

    } while (result < (int)(uint)*(ushort *)(param_1 + 0x1a));

  }

  result = font_search_code(param_2,0,*(ushort *)(param_1 + 0x18) - 1,*(undefined4 *)(param_1 + 4),

                       uVar4 & 0xffff,*(undefined2 *)(param_1 + 0x12));

  return result;

}





/* font_search_code @ 0x02328F7C */



uint font_search_code(uint param_1,int param_2,int param_3,int param_4)



{

  int iVar1;

  uint uVar2;

  

  if (param_2 <= param_3) {

    do {

      iVar1 = param_2 + (param_3 - param_2 >> 1);

      uVar2 = (uint)*(ushort *)(param_4 + iVar1 * 2);

      if (param_1 < uVar2) {

        param_3 = iVar1 + -1;

      }

      else {

        if (param_1 <= uVar2) {

          return (uint)*(ushort *)(&stack0x00000008 + DAT_0232a408) + iVar1;

        }

        param_2 = iVar1 + 1;

      }

    } while (param_2 <= param_3);

  }

  return (uint)*(ushort *)(&stack0x0000000c + DAT_0232a408);

}





/* canvas_init @ 0x02328FBC */



void canvas_init(undefined4 *param_1,undefined4 param_2,undefined2 param_3,undefined2 param_4,

                 undefined2 param_5,undefined4 param_6)



{

  *param_1 = param_2;

  *(undefined2 *)(param_1 + 1) = param_3;

  *(undefined2 *)((int)param_1 + 6) = param_4;

  *(undefined2 *)(param_1 + 2) = param_5;

  param_1[3] = param_6;

  return;

}





/* font_init @ 0x02328FCC */



void font_init(int *param_1,int param_2,int param_3)



{

  *(undefined2 *)(param_1 + 4) = *(undefined2 *)(param_2 + 6);

  *(undefined2 *)((int)param_1 + 0x16) = *(undefined2 *)(param_2 + 8);

  param_1[3] = param_2 + 10;

  *param_1 = param_1[3] + (uint)*(ushort *)(param_1 + 4) * 2;

  *(short *)(param_1 + 5) =

       (short)((int)((((uint)*(ushort *)((int)param_1 + 0x16) << 0x16) >> 0x1b) *

                     (*(ushort *)((int)param_1 + 0x16) & 0x1f) + 0xf) >> 4);

  *(undefined2 *)((int)param_1 + 0x12) = 0;

  param_1[7] = param_1[7] & 0xfffffffeU | 1;

  param_1[7] = param_1[7] | 2;

  *(undefined2 *)(param_1 + 6) = *(undefined2 *)(param_3 + *(int *)(param_3 + 0xc) + 8);

  param_1[1] = param_3 + 0xc + *(int *)(param_3 + 0xc);

  *(undefined2 *)((int)param_1 + 0x1a) = *(undefined2 *)(param_3 + *(int *)(param_3 + 8) + 8);

  param_1[2] = param_3 + 10 + *(int *)(param_3 + 8);

  return;

}





/* coord_align_y @ 0x0232903C */



int coord_align_y(int param_1,int param_2)



{

  uint uVar1;

  int iVar2;

  int iVar3;

  undefined2 local_10;

  

  local_10 = (short)param_1;

  iVar3 = ((int)local_10 << 0x14) >> 0x14;

  uVar1 = (uint)(param_1 << 0x12) >> 0x1e;

  if (uVar1 == 1) {

    iVar2 = _s32_div_f(param_2 + 1,2);

    iVar3 = iVar3 - iVar2;

  }

  else if (uVar1 == 2) {

    iVar3 = iVar3 - param_2;

  }

  return iVar3;

}





/* coord_align_x @ 0x02329074 */



int coord_align_x(int param_1,int param_2)



{

  uint uVar1;

  int iVar2;

  int iVar3;

  undefined2 local_10;

  

  local_10 = (short)param_1;

  iVar3 = ((int)local_10 << 0x14) >> 0x14;

  uVar1 = (uint)(param_1 << 0x12) >> 0x1e;

  if (uVar1 == 1) {

    iVar2 = _s32_div_f(param_2 + 1,2);

    iVar3 = iVar3 - iVar2;

  }

  else if (uVar1 == 2) {

    iVar3 = iVar3 - param_2;

  }

  return iVar3;

}





/* text_item_draw @ 0x023290AC */



void text_item_draw(int param_1,undefined2 *param_2,undefined4 param_3)



{

  font_draw_text(*(int *)(param_1 + 0xc) + (((uint)(ushort)param_2[3] << 0x10) >> 0x1c) * 0x20,param_1

               ,*param_2,param_2[1],(int)*(char *)(param_2 + 2),(int)*(char *)((int)param_2 + 5),

               param_3,*(undefined1 *)(param_2 + 3));

  return;

}





/* text_table_draw_all @ 0x023290F4 */



void text_table_draw_all(undefined4 param_1,int param_2)



{

  ushort uVar1;

  int iVar2;

  int i;

  

  uVar1 = *(ushort *)(param_2 + 6);

  iVar2 = param_2 + 8;

  i = 0;

  if (uVar1 != 0) {

    do {

      if (*(int *)(iVar2 + 8) != 0) {

        text_item_draw(param_1,iVar2,param_2 + *(int *)(iVar2 + 8));

      }

      iVar2 = iVar2 + 0xc;

      i = i + 1;

    } while (i < (int)(uint)uVar1);

  }

  return;

}





/* text_table_get_item @ 0x0232912C */



int text_table_get_item(int param_1,int param_2)



{

  if ((-1 < param_2) && (param_2 < (int)(uint)*(ushort *)(param_1 + 6))) {

    return param_1 + 8 + param_2 * 0xc;

  }

  return 0;

}





/* cell_data_get_cell @ 0x02329144 */



int cell_data_get_cell(int param_1,int param_2)



{

  return param_1 + *(int *)(param_1 + 8) + param_2 * 6;

}





/* cell_data_chr_size @ 0x02329150 */



undefined4 cell_data_chr_size(int param_1)



{

  return *(undefined4 *)(param_1 + 0x14);

}





/* cell_data_get_chr @ 0x02329154 */



int cell_data_get_chr(int param_1)



{

  return param_1 + *(int *)(param_1 + 0x10);

}





/* cell_data_get_oams @ 0x0232915C */



int cell_data_get_oams(int param_1,int param_2)



{

  return param_1 + *(int *)(param_1 + 0xc) +

         (uint)*(ushort *)(param_1 + *(int *)(param_1 + 8) + param_2 * 6 + 2) * 0xc;

}





/* cell_data_oam_count @ 0x02329174 */



undefined2 cell_data_oam_count(int param_1,int param_2)



{

  return *(undefined2 *)(param_1 + *(int *)(param_1 + 8) + param_2 * 6 + 4);

}





/* rect_table_hit_test @ 0x02329184 */



int rect_table_hit_test(int param_1,int param_2,int param_3)



{

  int iVar1;

  int iVar2;

  undefined2 *puVar3;

  int result;

  

  puVar3 = (undefined2 *)(param_1 + 8);

  result = 0;

  iVar1 = rect_table_count();

  if (0 < iVar1) {

    do {

      iVar1 = coord_align_x(*puVar3,*(undefined1 *)(puVar3 + 2));

      iVar2 = coord_align_y(puVar3[1],*(undefined1 *)((int)puVar3 + 5));

      if ((((iVar1 <= param_2) && (param_2 <= (int)(iVar1 + (uint)*(byte *)(puVar3 + 2)))) &&

          (iVar2 <= param_3)) && (param_3 <= (int)(iVar2 + (uint)*(byte *)((int)puVar3 + 5)))) {

        return result;

      }

      result = result + 1;

      puVar3 = puVar3 + 3;

      iVar1 = rect_table_count(param_1);

    } while (result < iVar1);

  }

  return -1;

}





/* rect_table_get @ 0x02329200 */



int rect_table_get(int param_1,int param_2)



{

  int iVar1;

  

  if ((-1 < param_2) && (iVar1 = rect_table_count(), param_2 < iVar1)) {

    return param_1 + 8 + param_2 * 6;

  }

  return 0;

}





/* rect_table_count @ 0x02329230 */



undefined2 rect_table_count(int param_1)



{

  return *(undefined2 *)(param_1 + 6);

}





/* SurroundProc @ 0x02329234 */



void SurroundProc(int param_1,int param_2,uint param_3,int param_4)



{

  int iVar1;

  short *psVar2;

  short *psVar3;

  short sVar4;

  short sVar5;

  int iVar6;

  int iVar7;

  int iVar8;

  int iVar9;

  int local_1c;

  short local_18 [2];

  

  iVar7 = DAT_0232a7c4;

  i = 0;

  psVar2 = local_18;

  do {

    iVar6 = (i + (param_3 >> 1) + -2) * 2;

    iVar1 = (int)*(short *)(param_1 + iVar6) - (int)*(short *)(param_2 + iVar6);

    iVar6 = DAT_0232a7c4;

    if ((DAT_0232a7c4 <= iVar1) && (iVar6 = iVar1, DAT_0232a7c8 <= iVar1)) {

      iVar6 = DAT_0232a7cc;

    }

    *psVar2 = (short)iVar6;

    psVar2 = psVar2 + 1;

    i = i + 1;

  } while (i < 2);

  i = (param_3 >> 1) - 1;

  if (1 < i) {

    psVar3 = (short *)(param_1 + i * 2);

    psVar2 = (short *)(param_2 + i * 2);

    do {

      iVar6 = (i + -2) * 2;

      iVar6 = (int)*(short *)(param_1 + iVar6) - (int)*(short *)(param_2 + iVar6);

      sVar5 = (short)iVar7;

      if (iVar6 < 0) {

        if (iVar7 <= iVar6 + *psVar3) {

          sVar5 = (short)((uint)((iVar6 + *psVar3) * 0x10000) >> 0x10);

        }

        *psVar3 = sVar5;

        if (*psVar2 - iVar6 < DAT_0232a7c8) {

          sVar5 = (short)((uint)((*psVar2 - iVar6) * 0x10000) >> 0x10);

        }

        else {

          sVar5 = (short)DAT_0232a7cc;

        }

        *psVar2 = sVar5;

      }

      else {

        if (iVar6 + *psVar3 < DAT_0232a7c8) {

          sVar4 = (short)((uint)((iVar6 + *psVar3) * 0x10000) >> 0x10);

        }

        else {

          sVar4 = (short)DAT_0232a7cc;

        }

        *psVar3 = sVar4;

        if (i <= *psVar2 - iVar6) {

          sVar5 = (short)((uint)((*psVar2 - iVar6) * 0x10000) >> 0x10);

        }

        *psVar2 = sVar5;

      }

      psVar3 = psVar3 + -1;

      psVar2 = psVar2 + -1;

      iVar8 = iVar8 + -1;

    } while (1 < iVar8);

  }

  i = DAT_0232a7c4;

  iVar8 = 1;

  iVar6 = param_4 + 4;

  psVar3 = (short *)(param_1 + 2);

  psVar2 = (short *)(param_2 + 2);

  do {

    iVar9 = (int)*psVar3 + *(int *)(iVar6 + 0xc);

    iVar1 = i;

    if ((i <= iVar9) && (iVar1 = iVar9, DAT_0232a7c8 <= iVar9)) {

      iVar1 = DAT_0232a7cc;

    }

    *psVar3 = (short)iVar1;

    iVar9 = (int)*psVar2 - *(int *)(iVar6 + 0xc);

    iVar1 = i;

    if ((i <= iVar9) && (iVar1 = iVar9, DAT_0232a7c8 <= iVar9)) {

      iVar1 = DAT_0232a7cc;

    }

    *psVar2 = (short)iVar1;

    iVar6 = iVar6 + -4;

    psVar3 = psVar3 + -1;

    psVar2 = psVar2 + -1;

    iVar8 = iVar8 + -1;

  } while (-1 < iVar8);

  i = 0;

  psVar2 = local_18;

  local_1c = param_4;

  do {

    *(int *)(local_1c + 0xc) = (int)*psVar2;

    psVar2 = psVar2 + 1;

    local_1c = local_1c + 4;

    i = i + 1;

  } while (i < 2);

  DC_FlushRange(param_1,param_3);

  DC_FlushRange(param_2,param_3);

  return;

}





/* EffectCallback @ 0x02329380 */



void EffectCallback(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,

                 int *param_5)



{

  if ((code *)param_5[1] != (code *)0x0) {

    (*(code *)param_5[1])();

  }

  if ((*param_5 != 0) && (*param_5 == 1)) {

    SurroundProc(param_1,param_2,param_3,param_5);

  }

  return;

}





/* NNS_SndCaptureStopOutputEffect @ 0x023293B8 */



void NNS_SndCaptureStopOutputEffect(void)



{

  if (*DAT_0232a824/*0x0235611C*/ == 1) {

    SNDi_SetSurroundDecay(0);

  }

  NNS_SndCaptureStopEffect();

  return;

}





/* NNS_SndCaptureStartOutputEffect @ 0x023293D8 */



void NNS_SndCaptureStartOutputEffect(undefined4 param_1,undefined4 param_2,int param_3)



{

  MIi_CpuClear16(0,DAT_0232a870/*0x02356128*/,0xc0);

  *DAT_0232a874/*0x0235611C*//*0x0235611C*/ = param_3;

  if (param_3 == 1) {

    SNDi_SetSurroundDecay(DAT_0232a878);

  }

  NNS_SndCaptureStartEffect(param_1,param_2,0,DAT_0232a880,2,DAT_0232a87c/*0x02329381*/,DAT_0232a874);

  return;

}





/* rumble_is_inserted @ 0x02329434 */



void rumble_is_inserted(void)



{

                    /* WARNING: Could not recover jumptable at 0x0232a888. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232a88c/*0x0232C6D9*/)(1);

  return;

}





/* rumble_set @ 0x02329440 */



undefined4 rumble_set(undefined4 param_1)



{

  int iVar1;

  uint uVar2;

  undefined4 uVar3;

  

  iVar1 = rumble_is_inserted();

  if (iVar1 != 0) {

    uVar2 = rumble_lock();

    uVar3 = 0xffffffff;

    if (uVar2 != 0xffffffff) {

      rumble_write_port(param_1);

      iVar1 = rumble_unlock(uVar2 & 0xffff);

      uVar3 = 0xfffffffe;

      if (iVar1 != -2) {

        uVar3 = 0;

      }

    }

    return uVar3;

  }

  return 0xfffffffd;

}





/* rumble_init @ 0x0232948C */



void rumble_init(void)



{

  char cVar1;

  char *pcVar2;

  uint uVar3;

  

  i = 0;

  pcVar2 = DAT_0232a900/*0x023301E0*/;

  do {

    cVar1 = *pcVar2;

    pcVar2 = pcVar2 + 1;

    i = i + 1;

  } while (i < 0x13);

  CTRDG_Init(0,(int)cVar1);

  CTRDGi_IsBitIDAtInit(1);

  return;

}





/* rumble_write_port @ 0x023294B4 */



void rumble_write_port(ushort param_1)



{

  int iVar1;

  

  iVar1 = rumble_is_inserted();

  if (iVar1 == 1) {

    *DAT_0232a920 = param_1 & 1;

  }

  return;

}





/* rumble_unlock @ 0x023294D4 */



undefined4 rumble_unlock(undefined4 param_1)



{

  int iVar1;

  undefined4 uVar2;

  

  iVar1 = OS_UnlockCartridge();

  OS_ReleaseLockID(param_1);

  uVar2 = 0xfffffffe;

  if (iVar1 != -2) {

    uVar2 = 0;

  }

  return uVar2;

}





/* rumble_lock @ 0x023294F8 */



uint rumble_lock(void)



{

  uint uVar1;

  

  uVar1 = OS_GetLockID();

  if (uVar1 == 0xfffffffd) {

    return 0xffffffff;

  }

  OS_LockCartridge(uVar1 & 0xffff);

  return uVar1;

}





/* NNS_FndGetPrevListObject @ 0x02329524 */



undefined4 NNS_FndGetPrevListObject(int param_1,int param_2)



{

  if (param_2 == 0) {

    return *(undefined4 *)(param_1 + 4);

  }

  return *(undefined4 *)(param_2 + (uint)*(ushort *)(param_1 + 10));

}





/* NNS_FndGetNextListObject @ 0x02329534 */



undefined4 NNS_FndGetNextListObject(undefined4 *param_1,int param_2)



{

  if (param_2 == 0) {

    return *param_1;

  }

  return *(undefined4 *)(param_2 + (uint)*(ushort *)((int)param_1 + 10) + 4);

}





/* NNS_FndRemoveListObject @ 0x02329544 */



void NNS_FndRemoveListObject(undefined4 *param_1,int param_2)



{

  undefined4 *puVar1;

  uint uVar2;

  

  uVar2 = (uint)*(ushort *)((int)param_1 + 10);

  puVar1 = (undefined4 *)(param_2 + uVar2);

  if (*(int *)(param_2 + uVar2) == 0) {

    *param_1 = puVar1[1];

  }

  else {

    *(undefined4 *)(*(int *)(param_2 + uVar2) + uVar2 + 4) = puVar1[1];

  }

  if (puVar1[1] == 0) {

    param_1[1] = *puVar1;

  }

  else {

    *(undefined4 *)(puVar1[1] + (uint)*(ushort *)((int)param_1 + 10)) = *puVar1;

  }

  *puVar1 = 0;

  puVar1[1] = 0;

  *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + -1;

  return;

}





/* NNS_FndInsertListObject @ 0x02329584 */



void NNS_FndInsertListObject(int *param_1,int param_2,int param_3)



{

  int iVar1;

  uint uVar2;

  

  if (param_2 == 0) {

    NNS_FndAppendListObject(param_1,param_3);

    return;

  }

  if (param_2 == *param_1) {

    NNS_FndPrependListObject(param_1,param_3);

    return;

  }

  uVar2 = (uint)*(ushort *)((int)param_1 + 10);

  iVar1 = *(int *)(param_2 + uVar2);

  *(int *)(param_3 + uVar2) = iVar1;

  *(int *)(param_3 + uVar2 + 4) = param_2;

  *(int *)(iVar1 + uVar2 + 4) = param_3;

  *(int *)(param_2 + (uint)*(ushort *)((int)param_1 + 10)) = param_3;

  *(short *)(param_1 + 2) = (short)param_1[2] + 1;

  return;

}





/* NNS_FndPrependListObject @ 0x023295D0 */



void NNS_FndPrependListObject(int *param_1,int param_2)



{

  ushort uVar1;

  

  if (*param_1 == 0) {

    SetFirstObject();

    return;

  }

  uVar1 = *(ushort *)((int)param_1 + 10);

  *(undefined4 *)(param_2 + (uint)uVar1) = 0;

  *(int *)(param_2 + (uint)uVar1 + 4) = *param_1;

  *(int *)(*param_1 + (uint)*(ushort *)((int)param_1 + 10)) = param_2;

  *param_1 = param_2;

  *(short *)(param_1 + 2) = (short)param_1[2] + 1;

  return;

}





/* NNS_FndAppendListObject @ 0x02329604 */



void NNS_FndAppendListObject(int *param_1,int param_2)



{

  ushort uVar1;

  

  if (*param_1 == 0) {

    SetFirstObject();

    return;

  }

  uVar1 = *(ushort *)((int)param_1 + 10);

  *(int *)(param_2 + (uint)uVar1) = param_1[1];

  *(undefined4 *)(param_2 + (uint)uVar1 + 4) = 0;

  *(int *)(param_1[1] + (uint)*(ushort *)((int)param_1 + 10) + 4) = param_2;

  param_1[1] = param_2;

  *(short *)(param_1 + 2) = (short)param_1[2] + 1;

  return;

}





/* SetFirstObject @ 0x02329638 */



void SetFirstObject(int *param_1,int param_2)



{

  ushort uVar1;

  

  uVar1 = *(ushort *)((int)param_1 + 10);

  *(undefined4 *)(param_2 + (uint)uVar1 + 4) = 0;

  *(undefined4 *)(param_2 + (uint)uVar1) = 0;

  *param_1 = param_2;

  param_1[1] = param_2;

  *(short *)(param_1 + 2) = (short)param_1[2] + 1;

  return;

}





/* NNS_FndInitList @ 0x02329658 */



void NNS_FndInitList(undefined4 *param_1,undefined2 param_2)



{

  *param_1 = 0;

  param_1[1] = 0;

  *(undefined2 *)(param_1 + 2) = 0;

  *(undefined2 *)((int)param_1 + 10) = param_2;

  return;

}





/* NNSi_FndFinalizeHeap @ 0x02329664 */



void NNSi_FndFinalizeHeap(undefined4 param_1)



{

  undefined4 uVar1;

  

  uVar1 = FindListContainHeap();

  NNS_FndRemoveListObject(uVar1,param_1);

  return;

}





/* NNSi_FndInitHeapHead @ 0x02329678 */



void NNSi_FndInitHeapHead(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)



{

  undefined4 uVar1;

  

  *param_1 = param_2;

  param_1[6] = param_3;

  param_1[7] = param_4;

  param_1[8] = 0;

  param_1[8] = param_1[8] & 0xffffff00;

  param_1[8] = param_1[8] | *(ushort *)(&stack0x00000008 + DAT_0232ab20) & 0xff;

  NNS_FndInitList(param_1 + 3,4);

  if (*DAT_0232ab24/*0x023561E8*//*0x023561E8*/ == 0) {

    NNS_FndInitList(DAT_0232ab28/*0x023561EC*/,4);

    *DAT_0232ab24 = 1;

  }

  uVar1 = FindListContainHeap(param_1);

  NNS_FndAppendListObject(uVar1,param_1);

  return;

}





/* FindListContainHeap @ 0x023296DC */



int FindListContainHeap(undefined4 param_1)



{

  int iVar1;

  int ctx;

  

  ctx = DAT_0232ab48/*0x023561EC*//*0x023561EC*/;

  iVar1 = FindContainHeap(DAT_0232ab48,param_1);

  if (iVar1 != 0) {

    ctx = iVar1 + 0xc;

  }

  return ctx;

}





/* FindContainHeap @ 0x023296FC */



int FindContainHeap(undefined4 param_1,uint param_2)



{

  int iVar1;

  int ctx;

  

  iVar1 = NNS_FndGetNextListObject(param_1,0);

  while( true ) {

    if (iVar1 == 0) {

      return 0;

    }

    if ((*(uint *)(iVar1 + 0x18) <= param_2) && (param_2 < *(uint *)(iVar1 + 0x1c))) break;

    iVar1 = NNS_FndGetNextListObject(param_1,iVar1);

  }

  iVar2 = FindContainHeap(iVar1 + 0xc,param_2);

  if (iVar2 != 0) {

    return iVar2;

  }

  return iVar1;

}





/* InitExpHeap @ 0x02329A80 */



int InitExpHeap(int param_1,undefined4 param_2,undefined4 param_3)



{

  undefined4 uVar1;

  undefined4 local_14;

  undefined4 local_10;

  

  NNSi_FndInitHeapHead(param_1,DAT_0232af1c,param_1 + 0x38,param_2,param_3);

  *(undefined2 *)(param_1 + 0x34) = 0;

  *(undefined2 *)(param_1 + 0x36) = 0;

  *(ushort *)(param_1 + 0x36) = *(ushort *)(param_1 + 0x36) & 0xfffe;

  local_14 = *(undefined4 *)(param_1 + 0x18);

  local_10 = *(undefined4 *)(param_1 + 0x1c);

  uVar1 = InitMBlock(&local_14,DAT_0232af20);

  *(undefined4 *)(param_1 + 0x24) = uVar1;

  *(undefined4 *)(param_1 + 0x28) = uVar1;

  *(undefined4 *)(param_1 + 0x2c) = 0;

  *(undefined4 *)(param_1 + 0x30) = 0;

  return param_1;

}





/* InitMBlock @ 0x02329AD4 */



undefined2 * InitMBlock(undefined4 *param_1,undefined2 param_2)



{

  undefined2 *puVar1;

  

  puVar1 = (undefined2 *)*param_1;

  *puVar1 = param_2;

  puVar1[1] = 0;

  *(int *)(puVar1 + 2) = param_1[1] - (int)(puVar1 + 8);

  *(undefined4 *)(puVar1 + 4) = 0;

  *(undefined4 *)(puVar1 + 6) = 0;

  return puVar1;

}





/* InsertMBlock @ 0x02329AF0 */



int InsertMBlock(int *param_1,int param_2,int param_3)



{

  int iVar1;

  

  *(int *)(param_2 + 8) = param_3;

  if (param_3 == 0) {

    iVar1 = *param_1;

    *param_1 = param_2;

  }

  else {

    iVar1 = *(int *)(param_3 + 0xc);

    *(int *)(param_3 + 0xc) = param_2;

  }

  *(int *)(param_2 + 0xc) = iVar1;

  if (iVar1 == 0) {

    param_1[1] = param_2;

  }

  else {

    *(int *)(iVar1 + 8) = param_2;

  }

  return param_2;

}





/* NNS_FndFreeToFrmHeap @ 0x02329B48 */



void NNS_FndFreeToFrmHeap(undefined4 param_1,uint param_2)



{

  if ((param_2 & 1) != 0) {

    FreeHead();

  }

  if ((param_2 & 2) != 0) {

    FreeTail(param_1);

  }

  return;

}





/* NNS_FndAllocFromFrmHeapEx @ 0x02329B74 */



void NNS_FndAllocFromFrmHeapEx(int param_1,int param_2,int param_3)



{

  if (param_2 == 0) {

    param_2 = 1;

  }

  if (-1 < param_3) {

    AllocFromHead();

    return;

  }

  AllocFromTail(param_1 + 0x24,param_2 + 3U & 0xfffffffc,-param_3);

  return;

}





/* NNS_FndDestroyFrmHeap @ 0x02329BA0 */



void NNS_FndDestroyFrmHeap(void)



{

                    /* WARNING: Could not recover jumptable at 0x0232aff2. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232aff4/*0x02329665*/)();

  return;

}





/* NNS_FndCreateFrmHeapEx @ 0x02329BA8 */



undefined4 NNS_FndCreateFrmHeapEx(int param_1,int param_2)



{

  uint uVar1;

  undefined4 uVar2;

  uint uVar3;

  

  uVar3 = param_2 + param_1 & 0xfffffffc;

  uVar1 = param_1 + 3U & 0xfffffffc;

  if ((uVar1 <= uVar3) && (0x2f < uVar3 - uVar1)) {

    uVar2 = InitFrameHeap();

    return uVar2;

  }

  return 0;

}





/* FreeTail @ 0x02329BD4 */



void FreeTail(int param_1)



{

  int iVar1;

  

  for (iVar1 = *(int *)(param_1 + 0x2c); iVar1 != 0; iVar1 = *(int *)(iVar1 + 0xc)) {

    *(undefined4 *)(iVar1 + 8) = *(undefined4 *)(param_1 + 0x1c);

  }

  *(undefined4 *)(param_1 + 0x28) = *(undefined4 *)(param_1 + 0x1c);

  return;

}





/* FreeHead @ 0x02329BF0 */



void FreeHead(int param_1)



{

  *(undefined4 *)(param_1 + 0x24) = *(undefined4 *)(param_1 + 0x18);

  *(undefined4 *)(param_1 + 0x2c) = 0;

  return;

}





/* AllocFromTail @ 0x02329C00 */



uint AllocFromTail(uint *param_1,int param_2,int param_3)



{

  uint uVar1;

  

  uVar1 = ~(param_3 - 1U) & param_1[1] - param_2;

  if (uVar1 < *param_1) {

    return 0;

  }

  if ((param_1[-1] & 1) != 0) {

    MIi_CpuClear32(0,uVar1,param_1[1] - uVar1);

  }

  param_1[1] = uVar1;

  return uVar1;

}





/* AllocFromHead @ 0x02329C50 */



uint AllocFromHead(uint *param_1,int param_2,int param_3)



{

  uint uVar1;

  uint uVar2;

  uint uVar3;

  

  uVar1 = *param_1;

  uVar2 = ~(param_3 - 1U) & (param_3 - 1U) + uVar1;

  uVar3 = param_2 + uVar2;

  if (param_1[1] < uVar3) {

    return 0;

  }

  if ((param_1[-1] & 1) != 0) {

    MIi_CpuClear32(0,uVar1,uVar3 - uVar1);

  }

  *param_1 = uVar3;

  return uVar2;

}





/* InitFrameHeap @ 0x02329CA0 */



int InitFrameHeap(int param_1,undefined4 param_2,undefined4 param_3)



{

  NNSi_FndInitHeapHead(param_1,DAT_0232b120/*REG_IME*/,param_1 + 0x30,param_2,param_3);

  *(undefined4 *)(param_1 + 0x24) = *(undefined4 *)(param_1 + 0x18);

  *(undefined4 *)(param_1 + 0x28) = *(undefined4 *)(param_1 + 0x1c);

  *(undefined4 *)(param_1 + 0x2c) = 0;

  return param_1;

}





/* EndSleep @ 0x02329CD4 */



void EndSleep(void)



{

                    /* WARNING: Could not recover jumptable at 0x0232b126. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232b128/*0x0232A491*/)();

  return;

}





/* BeginSleep @ 0x02329CDC */



void BeginSleep(void)



{

  undefined4 uVar1;

  

  NNSi_SndCaptureBeginSleep();

  SND_StopTimer(0,0,0,0);

  uVar1 = SND_GetCurrentCommandTag();

  SND_FlushCommand(1);

  SND_WaitForCommandProc(uVar1);

  return;

}





/* NNS_SndInit @ 0x02329D2C */



void NNS_SndInit(void)



{

  if (*DAT_0232b1a4/*0x023561F8*//*0x023561F8*/ == 0) {

    *DAT_0232b1a4 = 1;

    SND_Init();

    NNSi_SndInitResourceMgr();

    NNSi_SndCaptureInit();

    NNSi_SndPlayerInit();

  }

  return;

}





/* NNS_SndFreeAlarm @ 0x02329D58 */



void NNS_SndFreeAlarm(uint param_1)



{

  *DAT_0232b1b8/*0x02356200*//*0x02356200*/ = *DAT_0232b1b8 & ~(1 << (param_1 & 0xff));

  return;

}





/* NNS_SndAllocAlarm @ 0x02329D6C */



int NNS_SndAllocAlarm(void)



{

  int i;

  uint uVar2;

  

  uVar2 = 1;

  i = 0;

  do {

    if ((*DAT_0232b1e4/*0x02356200*//*0x02356200*/ & uVar2) == 0) {

      *DAT_0232b1e4 = *DAT_0232b1e4 | uVar2;

      return i;

    }

    i = i + 1;

    uVar2 = uVar2 << 1;

  } while (i < 8);

  return -1;

}





/* NNS_SndUnlockCapture @ 0x02329D98 */



void NNS_SndUnlockCapture(uint param_1)



{

  *DAT_0232b1f4/*0x023561FC*//*0x023561FC*/ = *DAT_0232b1f4 & ~param_1;

  return;

}





/* NNS_SndLockCapture @ 0x02329DA8 */



undefined4 NNS_SndLockCapture(uint param_1)



{

  if ((param_1 & *DAT_0232b210/*0x023561FC*//*0x023561FC*/) != 0) {

    return 0;

  }

  *DAT_0232b210 = *DAT_0232b210 | param_1;

  return 1;

}





/* NNS_SndUnlockChannel @ 0x02329DC4 */



void NNS_SndUnlockChannel(uint param_1)



{

  if (param_1 != 0) {

    SND_UnlockChannel(param_1,0);

    *DAT_0232b230/*0x02356204*//*0x02356204*/ = *DAT_0232b230 & ~param_1;

  }

  return;

}





/* NNS_SndLockChannel @ 0x02329DE4 */



undefined4 NNS_SndLockChannel(uint param_1)



{

  if (param_1 == 0) {

    return 1;

  }

  if ((param_1 & *DAT_0232b270/*0x02356204*//*0x02356204*/) != 0) {

    return 0;

  }

  SND_LockChannel(param_1,0);

  *DAT_0232b270 = *DAT_0232b270 | param_1;

  return 1;

}





/* NNSi_SndInitResourceMgr @ 0x02329E24 */



void NNSi_SndInitResourceMgr(void)



{

  *DAT_0232b284/*0x02356204*/ = 0;

  *DAT_0232b288/*0x023561FC*/ = 0;

  *DAT_0232b28c/*0x02356200*/ = 0;

  return;

}





/* SetPlayerPriority @ 0x02329E40 */



void SetPlayerPriority(int param_1,undefined1 param_2)



{

  int iVar1;

  

  iVar1 = *(int *)(param_1 + 4);

  if (iVar1 != 0) {

    NNS_FndRemoveListObject(iVar1,param_1);

    *(undefined4 *)(param_1 + 4) = 0;

  }

  NNS_FndRemoveListObject(DAT_0232b2d0/*0x02356214*/,param_1);

  *(undefined1 *)(param_1 + 0x3d) = param_2;

  if (iVar1 != 0) {

    InsertPlayerList(iVar1,param_1);

  }

  InsertPrioList(param_1);

  return;

}





/* PlayerHeapDisposeCallback @ 0x02329E84 */



void PlayerHeapDisposeCallback(int param_1)



{

  if (*(int *)(param_1 + 8) != 0) {

    NNS_SndHeapDestroy();

    if (*(int *)(param_1 + 0xc) != 0) {

      *(undefined4 *)(*(int *)(param_1 + 0xc) + 8) = 0;

      return;

    }

    NNS_FndRemoveListObject(DAT_0232b30c/*0x02356220*//*0x02356220*/ + *(int *)(param_1 + 0x10) * 0x1c + 0xc,param_1);

  }

  return;

}





/* PlayerHeapDisposeCallback_part_8 @ 0x02329E8C */



void PlayerHeapDisposeCallback_part_8(void)



{

  int unaff_r4;

  char in_ZR;

  

  if (in_ZR == '\0') {

    NNS_SndHeapDestroy();

    if (*(int *)(unaff_r4 + 0xc) != 0) {

      *(undefined4 *)(*(int *)(unaff_r4 + 0xc) + 8) = 0;

      return;

    }

    NNS_FndRemoveListObject(DAT_0232b30c + *(int *)(unaff_r4 + 0x10) * 0x1c + 0xc,unaff_r4);

  }

  return;

}





/* ShutdownPlayer @ 0x02329EC0 */



void ShutdownPlayer(undefined4 *param_1)



{

  int iVar1;

  code *UNRECOVERED_JUMPTABLE;

  

  if ((undefined4 *)*param_1 != (undefined4 *)0x0) {

    *(undefined4 *)*param_1 = 0;

    *param_1 = 0;

  }

  iVar1 = param_1[1];

  NNS_FndRemoveListObject(iVar1,param_1);

  param_1[1] = 0;

  if (param_1[2] != 0) {

    NNS_FndAppendListObject(iVar1 + 0xc);

    *(undefined4 *)(param_1[2] + 0xc) = 0;

    param_1[2] = 0;

  }

  NNS_FndRemoveListObject(DAT_0232b364/*0x02356214*//*0x02356214*/,param_1);

  NNS_FndAppendListObject(DAT_0232b368/*0x02356208*//*0x02356208*/,param_1);

  *(undefined1 *)(param_1 + 0xb) = 0;

                    /* WARNING: Could not recover jumptable at 0x0232b362. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* ShutdownPlayer_part_30 @ 0x02329EF0 */



void ShutdownPlayer_part_30(undefined4 param_1,undefined4 param_2)



{

  int unaff_r5;

  code *UNRECOVERED_JUMPTABLE;

  

  *(undefined4 *)(*(int *)(unaff_r5 + 8) + 0xc) = param_2;

  *(undefined4 *)(unaff_r5 + 8) = param_2;

  NNS_FndRemoveListObject(DAT_0232b364,unaff_r5);

  NNS_FndAppendListObject(DAT_0232b368,unaff_r5);

  *(undefined1 *)(unaff_r5 + 0x2c) = 0;

                    /* WARNING: Could not recover jumptable at 0x0232b362. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* AllocSeqPlayer @ 0x02329F1C */



int AllocSeqPlayer(int param_1)



{

  int ctx;

  

  ctx = NNS_FndGetNextListObject(DAT_0232b3c0/*0x02356208*//*0x02356208*/,0);

  if (ctx == 0) {

    ctx = NNS_FndGetNextListObject(DAT_0232b3c4/*0x02356214*/,0);

    if (param_1 < (int)(uint)*(byte *)(ctx + 0x3d)) {

      return 0;

    }

    ForceStopSeq();

  }

  NNS_FndRemoveListObject(DAT_0232b3c0,ctx);

  *(char *)(ctx + 0x3d) = (char)param_1;

  InsertPrioList(ctx);

  return ctx;

}





/* ForceStopSeq @ 0x02329F78 */



void ForceStopSeq(int param_1)



{

  SND_StopSeq(*(undefined1 *)(param_1 + 0x3c));

  ShutdownPlayer(param_1);

  return;

}





/* InsertPrioList @ 0x02329F90 */



void InsertPrioList(int param_1)



{

  undefined4 uVar1;

  int ctx;

  

  ctx = NNS_FndGetNextListObject(DAT_0232b424/*0x02356214*//*0x02356214*/,0);

  uVar1 = DAT_0232b424;

  while ((ctx != 0 && (*(byte *)(ctx + 0x3d) <= *(byte *)(param_1 + 0x3d)))) {

    ctx = NNS_FndGetNextListObject(uVar1);

  }

  NNS_FndInsertListObject(DAT_0232b424,ctx,param_1);

  return;

}





/* InsertPlayerList @ 0x02329FD8 */



void InsertPlayerList(undefined4 param_1,int param_2)



{

  int iVar1;

  

  iVar1 = NNS_FndGetNextListObject(param_1,0);

  while ((iVar1 != 0 && (*(byte *)(iVar1 + 0x3d) <= *(byte *)(param_2 + 0x3d)))) {

    iVar1 = NNS_FndGetNextListObject(param_1);

  }

  NNS_FndInsertListObject(param_1,iVar1,param_2);

  *(undefined4 *)(param_2 + 4) = param_1;

  return;

}





/* InitPlayer @ 0x0232A01C */



void InitPlayer(int param_1)



{

  *(undefined1 *)(param_1 + 0x2e) = 0;

  *(undefined1 *)(param_1 + 0x2d) = 0;

  *(undefined2 *)(param_1 + 0x34) = 0;

  *(undefined2 *)(param_1 + 0x3e) = 0;

  *(undefined1 *)(param_1 + 0x40) = 0x7f;

  *(undefined1 *)(param_1 + 0x41) = 0x7f;

  NNSi_SndFaderInit(param_1 + 0x1c);

  NNSi_SndFaderSet(param_1 + 0x1c,DAT_0232b4a8,1);

  return;

}





/* NNSi_SndPlayerStopSeq @ 0x0232A05C */



void NNSi_SndPlayerStopSeq(int param_1,int param_2)



{

  if ((param_1 != 0) && (*(char *)(param_1 + 0x2c) != '\0')) {

    if (param_2 == 0) {

      ForceStopSeq();

      return;

    }

    NNSi_SndFaderSet(param_1 + 0x1c,0);

    SetPlayerPriority(param_1,0);

    *(undefined1 *)(param_1 + 0x2c) = 2;

  }

  return;

}





/* NNSi_SndPlayerStartSeq @ 0x0232A09C */



void NNSi_SndPlayerStartSeq(int param_1)



{

  undefined4 uVar1;

  

  SND_StartSeq(*(undefined1 *)(param_1 + 0x3c));

  InitPlayer(param_1);

  uVar1 = SND_GetCurrentCommandTag();

  *(undefined4 *)(param_1 + 0x30) = uVar1;

  *(undefined1 *)(param_1 + 0x2c) = 1;

  return;

}





/* NNSi_SndPlayerFreeSeqPlayer @ 0x0232A0C0 */



void NNSi_SndPlayerFreeSeqPlayer(void)



{

                    /* WARNING: Could not recover jumptable at 0x0232b512. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232b514/*0x02329EC1*/)();

  return;

}





/* NNSi_SndPlayerAllocSeqPlayer @ 0x0232A0C8 */



undefined4 * NNSi_SndPlayerAllocSeqPlayer(int *param_1,int param_2,int param_3)



{

  int iVar1;

  undefined4 *puVar2;

  int iVar3;

  

  iVar3 = DAT_0232b58c/*0x02356220*/ + param_2 * 0x1c;

  if (*param_1 != 0) {

    NNS_SndHandleReleaseSeq();

  }

  if (*(uint *)(iVar3 + 0x18) <= (uint)*(ushort *)(iVar3 + 8)) {

    iVar1 = NNS_FndGetNextListObject(iVar3,0);

    if (iVar1 == 0) {

      return (undefined4 *)0x0;

    }

    if (param_3 < (int)(uint)*(byte *)(iVar1 + 0x3d)) {

      return (undefined4 *)0x0;

    }

    ForceStopSeq();

  }

  puVar2 = (undefined4 *)AllocSeqPlayer(param_3);

  if (puVar2 == (undefined4 *)0x0) {

    return (undefined4 *)0x0;

  }

  InsertPlayerList(iVar3,puVar2);

  *puVar2 = param_1;

  *param_1 = (int)puVar2;

  return puVar2;

}





/* NNS_SndPlayerSetSeqArcNo @ 0x0232A140 */



void NNS_SndPlayerSetSeqArcNo(int *param_1,undefined2 param_2,undefined2 param_3)



{

  if (*param_1 != 0) {

    *(undefined2 *)(*param_1 + 0x34) = 2;

    *(undefined2 *)(*param_1 + 0x38) = param_2;

    *(undefined2 *)(*param_1 + 0x3a) = param_3;

  }

  return;

}





/* NNS_SndPlayerSetTrackModDepth @ 0x0232A15C */



void NNS_SndPlayerSetTrackModDepth(int *param_1)



{

  if (*param_1 != 0) {

    SND_SetTrackModDepth(*(undefined1 *)(*param_1 + 0x3c));

  }

  return;

}





/* NNS_SndPlayerSetTrackPitch @ 0x0232A174 */



void NNS_SndPlayerSetTrackPitch(int *param_1)



{

  if (*param_1 != 0) {

    SND_SetTrackPitch(*(undefined1 *)(*param_1 + 0x3c));

  }

  return;

}





/* NNS_SndPlayerSetChannelPriority @ 0x0232A18C */



void NNS_SndPlayerSetChannelPriority(int *param_1)



{

  if (*param_1 != 0) {

    SND_SetPlayerChannelPriority(*(undefined1 *)(*param_1 + 0x3c));

  }

  return;

}





/* NNS_SndPlayerMoveVolume @ 0x0232A1A4 */



void NNS_SndPlayerMoveVolume(int *param_1,int param_2)



{

  int iVar1;

  

  iVar1 = *param_1;

  if ((iVar1 != 0) && (*(char *)(iVar1 + 0x2c) != '\x02')) {

    NNSi_SndFaderSet(iVar1 + 0x1c,param_2 << 8);

  }

  return;

}





/* NNS_SndPlayerSetInitialVolume @ 0x0232A1C8 */



void NNS_SndPlayerSetInitialVolume(int *param_1,undefined1 param_2)



{

  if (*param_1 != 0) {

    *(undefined1 *)(*param_1 + 0x40) = param_2;

  }

  return;

}





/* NNS_SndPlayerCountPlayingSeqByPlayerNo @ 0x0232A1D4 */



undefined2 NNS_SndPlayerCountPlayingSeqByPlayerNo(int param_1)



{

  return *(undefined2 *)(DAT_0232b630/*0x02356228*/ + param_1 * 0x1c);

}





/* NNS_SndHandleReleaseSeq @ 0x0232A1E4 */



void NNS_SndHandleReleaseSeq(undefined4 *param_1)



{

  if ((undefined4 *)*param_1 != (undefined4 *)0x0) {

    *(undefined4 *)*param_1 = 0;

    *param_1 = 0;

  }

  return;

}





/* NNS_SndHandleInit @ 0x0232A1F4 */



void NNS_SndHandleInit(undefined4 *param_1)



{

  *param_1 = 0;

  return;

}





/* NNS_SndPlayerCreateHeap @ 0x0232A208 */



undefined4 NNS_SndPlayerCreateHeap(int param_1,undefined4 param_2,int param_3)



{

  int iVar1;

  int iVar2;

  

  iVar1 = NNS_SndHeapAlloc(param_2,param_3 + 0x14,DAT_0232b6bc/*0x02329E85*/,0,0);

  if (iVar1 == 0) {

    return 0;

  }

  *(undefined4 *)(iVar1 + 0xc) = 0;

  *(int *)(iVar1 + 0x10) = param_1;

  *(undefined4 *)(iVar1 + 8) = 0;

  iVar2 = NNS_SndHeapCreate(iVar1 + 0x14,param_3);

  if (iVar2 == 0) {

    return 0;

  }

  *(int *)(iVar1 + 8) = iVar2;

  NNS_FndAppendListObject(DAT_0232b6c0/*0x02356220*/ + param_1 * 0x1c + 0xc,iVar1);

  return 1;

}





/* NNS_SndPlayerSetPlayableSeqCount @ 0x0232A274 */



void NNS_SndPlayerSetPlayableSeqCount(int param_1,uint param_2)



{

  *(uint *)(DAT_0232b6d4/*0x02356238*/ + param_1 * 0x1c) = param_2 & 0xffff;

  return;

}





/* NNSi_SndPlayerMain @ 0x0232A288 */



void NNSi_SndPlayerMain(void)



{

  short sVar1;

  short sVar2;

  int iVar3;

  int iVar4;

  uint uVar5;

  int ctx;

  int iVar7;

  int iVar8;

  

  uVar5 = SND_GetPlayerStatus();

  ctx = NNS_FndGetNextListObject(DAT_0232b7bc/*0x02356214*//*0x02356214*/,0);

  ctx = DAT_0232b7c0/*0x02330208*/;

  while (iVar3 = ctx, iVar3 != 0) {

    ctx = NNS_FndGetNextListObject(DAT_0232b7bc,iVar3);

    if ((*(char *)(iVar3 + 0x2d) == '\0') &&

       (iVar7 = SND_IsFinishedCommandTag(*(undefined4 *)(iVar3 + 0x30)), iVar7 != 0)) {

      *(undefined1 *)(iVar3 + 0x2d) = 1;

    }

    if ((*(char *)(iVar3 + 0x2d) == '\0') || ((uVar5 & 1 << *(sbyte *)(iVar3 + 0x3c)) != 0)) {

      NNSi_SndFaderUpdate(iVar3 + 0x1c);

      sVar1 = *(short *)(iVar4 + (uint)*(byte *)(iVar3 + 0x41) * 2);

      sVar2 = *(short *)(iVar4 + (uint)*(byte *)(iVar3 + 0x40) * 2);

      iVar7 = NNSi_SndFaderGet(iVar3 + 0x1c);

      iVar8 = (int)*(short *)(iVar4 + (iVar7 >> 8) * 2) + (int)sVar2 + (int)sVar1;

      iVar7 = DAT_0232b7c4;

      if ((DAT_0232b7c4 <= iVar8) && (iVar7 = iVar8, 0 < iVar8)) {

        iVar7 = 0;

      }

      if (iVar7 != *(short *)(iVar3 + 0x3e)) {

        SND_SetPlayerVolume(*(undefined1 *)(iVar3 + 0x3c),iVar7);

        *(short *)(iVar3 + 0x3e) = (short)iVar7;

      }

      if ((*(char *)(iVar3 + 0x2c) == '\x02') && (iVar7 = NNSi_SndFaderIsFinished(iVar3 + 0x1c), iVar7 != 0)) {

        ForceStopSeq(iVar3);

      }

    }

    else {

      ShutdownPlayer(iVar3);

    }

  }

  return;

}





/* NNSi_SndPlayerInit @ 0x0232A378 */



void NNSi_SndPlayerInit(void)



{

  undefined4 uVar1;

  int ctx;

  int i;

  

  NNS_FndInitList(DAT_0232b82c/*0x02356214*/,0x14);

  NNS_FndInitList(DAT_0232b830/*0x02356208*//*0x02356208*/,0x14);

  uVar1 = DAT_0232b830;

  i = 0;

  ctx = DAT_0232b834/*0x023565A0*/;

  do {

    *(undefined1 *)(ctx + 0x2c) = 0;

    *(char *)(ctx + 0x3c) = (char)i;

    NNS_FndAppendListObject(uVar1,ctx);

    ctx = ctx + 0x44;

    i = i + 1;

  } while (i < 0x10);

  i = 0;

  ctx = DAT_0232b838/*0x02356220*/;

  do {

    NNS_FndInitList(ctx,0xc);

    NNS_FndInitList(ctx + 0xc,0);

    *(undefined4 *)(ctx + 0x18) = 1;

    ctx = ctx + 0x1c;

    i = i + 1;

  } while (i < 0x20);

  return;

}





/* AlarmCallback @ 0x0232A3EC */



void AlarmCallback(int param_1)



{

  int *piVar1;

  int ctx;

  int i;

  int iVar4;

  int iVar5;

  int iVar6;

  

  ctx = _s32_div_f(*(undefined4 *)(param_1 + 0x14),*(undefined4 *)(param_1 + 0x2c));

  iVar4 = *(int *)(param_1 + 0x18) * ctx;

  iVar5 = *(int *)(param_1 + 0xc) + iVar4;

  iVar6 = *(int *)(param_1 + 0x10) + iVar4;

  DC_InvalidateRange(iVar5,ctx);

  DC_InvalidateRange(iVar6,ctx);

  if (*DAT_0232b8d0/*0x023569E4*/ == 0) {

    (**(code **)(param_1 + 0x30))

              (iVar5,iVar6,ctx,*(undefined4 *)(param_1 + 8),*(undefined4 *)(param_1 + 0x34));

  }

  else {

    i = DAT_0232b8d4/*0x02356A4C*//*0x02356A4C*/ + *DAT_0232b8d8/*0x023569E0*//*0x023569E0*/ * 0x14;

    *(int *)(DAT_0232b8d4 + *DAT_0232b8d8 * 0x14) = param_1;

    *(int *)(iVar3 + 4) = iVar2;

    *(int *)(iVar3 + 8) = iVar4;

    *(int *)(iVar3 + 0xc) = iVar5;

    *(int *)(iVar3 + 0x10) = iVar6;

    OS_SendMessage(DAT_0232b8dc/*0x023569E8*/,iVar3,0);

    piVar1 = DAT_0232b8d8;

    iVar2 = *DAT_0232b8d8;

    *DAT_0232b8d8 = iVar2 + 1;

    if (7 < iVar2 + 1) {

      *piVar1 = 0;

    }

  }

  *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0x18) + 1;

  if (*(int *)(param_1 + 0x2c) <= *(int *)(param_1 + 0x18)) {

    *(undefined4 *)(param_1 + 0x18) = 0;

  }

  return;

}





/* NNSi_SndCaptureEndSleep @ 0x0232A490 */



void NNSi_SndCaptureEndSleep(void)



{

  int *ctx;

  int iVar2;

  

  ctx = DAT_0232b93c/*0x023569FC*//*0x023569FC*/;

  if (*DAT_0232b93c != 0) {

    DAT_0232b93c[6] = 0;

    MIi_CpuClear32(0,ctx[3],ctx[5]);

    MIi_CpuClear32(0,ctx[4],ctx[5]);

    DC_FlushRange(ctx[3],ctx[5]);

    DC_FlushRange(ctx[4],ctx[5]);

    if (ctx[10] < 0) {

      iVar2 = 0;

    }

    else {

      iVar2 = 1 << (ctx[10] & 0xffU);

    }

    SND_StartTimer(ctx[8],ctx[9],iVar2,0);

  }

  return;

}





/* NNSi_SndCaptureBeginSleep @ 0x0232A4F0 */



void NNSi_SndCaptureBeginSleep(void)



{

  undefined4 uVar1;

  int iVar2;

  

  if (*DAT_0232b97c/*0x023569FC*//*0x023569FC*/ != 0) {

    if (DAT_0232b97c[10] < 0) {

      iVar2 = 0;

    }

    else {

      iVar2 = 1 << (DAT_0232b97c[10] & 0xffU);

    }

    SND_StopTimer(DAT_0232b97c[8],DAT_0232b97c[9],iVar2,0);

    uVar1 = SND_GetCurrentCommandTag();

    SND_FlushCommand(1);

    SND_WaitForCommandProc(uVar1);

  }

  return;

}





/* NNSi_SndCaptureStop @ 0x0232A530 */



void NNSi_SndCaptureStop(void)



{

  undefined4 *ctx;

  undefined4 uVar2;

  int iVar3;

  bool nibble;

  

  ctx = DAT_0232ba10/*0x023569FC*//*0x023569FC*/;

  nibble = (int)DAT_0232ba10[10] < 0;

  if (nibble) {

    iVar3 = 0;

  }

  else {

    iVar3 = 1 << (DAT_0232ba10[10] & 0xff);

  }

  SND_StopTimer(DAT_0232ba10[8],DAT_0232ba10[9],iVar3,0);

  if (!nibble) {

    uVar2 = SND_GetCurrentCommandTag();

    SND_FlushCommand(1);

    SND_WaitForCommandProc(uVar2);

    uVar2 = DAT_0232ba14/*0x023569E8*/;

    do {

      iVar3 = OS_ReceiveMessage(uVar2,0,0);

    } while (iVar3 != 0);

  }

  if (ctx[9] != 0) {

    NNS_SndUnlockCapture();

  }

  if (ctx[7] != 0) {

    NNS_SndUnlockChannel();

  }

  if (!nibble) {

    NNS_SndFreeAlarm(ctx[10]);

  }

  if (ctx[1] == 1) {

    SND_SetOutputSelector(0,0,0,0);

  }

  *ctx = 0;

  return;

}





/* NNSi_SndCaptureStart @ 0x0232A5C8 */



undefined4

NNSi_SndCaptureStart(int param_1,undefined4 param_2,undefined4 param_3,uint param_4,int param_5,

            undefined4 param_6,undefined4 param_7,int param_8,undefined4 param_9,int param_10,

            undefined4 param_11,undefined4 param_12,undefined4 param_13,int param_14,

            undefined4 param_15)



{

  undefined4 *puVar1;

  uint uVar2;

  int iVar3;

  uint uVar4;

  int iVar5;

  undefined4 uVar6;

  uint uVar7;

  bool bVar8;

  undefined4 local_28;

  uint local_24;

  int local_20;

  int local_1c;

  

  ctx = DAT_0232bc34/*0x023569FC*/;

  local_28 = 0;

  uVar7 = 0xffffffff;

  DC_FlushRange(param_2,param_4);

  DC_FlushRange(param_3,param_4);

  bVar8 = param_5 != 1;

  local_24 = _s32_div_f(DAT_0232bc38,param_9);

  if (param_14 != 0) {

    uVar2 = param_4;

    if (bVar8) {

      uVar2 = (int)param_4 >> 1;

    }

    uVar4 = local_24 + 0x10;

    local_24 = uVar4 & 0xffffffe0;

    iVar5 = (int)uVar4 >> 5;

    iVar3 = _s32_div_f(uVar2,param_13);

    local_20 = iVar3 * iVar5;

    local_1c = 0x20;

    if (bVar8) {

      local_1c = 0x10;

    }

    local_1c = iVar5 * local_1c;

  }

  if (param_1 != 2) {

    local_28 = 10;

  }

  if ((param_14 != 0) && (uVar7 = NNS_SndAllocAlarm(), (int)uVar7 < 0)) {

    return 0;

  }

  iVar3 = NNS_SndLockCapture(3);

  if (iVar3 == 0) {

    if (-1 < (int)uVar7) {

      NNS_SndFreeAlarm(uVar7);

    }

    return 0;

  }

  iVar3 = NNS_SndLockChannel(10);

  if (iVar3 != 0) {

    if (param_8 == 0) {

      uVar6 = 2;

    }

    else {

      uVar6 = 1;

    }

    uVar2 = param_4 >> 2;

    SND_SetupChannelPcm(1,bVar8,param_2,uVar6,0,uVar2,param_10,0,local_24,param_11);

    SND_SetupCapture(0,!bVar8,param_2,uVar2,param_8,param_6,param_7);

    if (param_8 == 0) {

      uVar6 = 2;

    }

    else {

      uVar6 = 1;

    }

    SND_SetupChannelPcm(3,bVar8,param_3,uVar6,0,uVar2,param_10,0,local_24,param_12);

    SND_SetupCapture(1,!bVar8,param_3,uVar2,param_8,param_6,param_7);

    if (-1 < (int)uVar7) {

      SND_SetupAlarm(uVar7,local_20 + local_1c,local_20,DAT_0232bc3c/*0x0232A3ED*/,puVar1);

    }

    if (param_1 == 1) {

      SND_SetOutputSelector(3,3,1,1);

    }

    if ((int)uVar7 < 0) {

      iVar3 = 0;

    }

    else {

      iVar3 = 1 << (uVar7 & 0xff);

    }

    SND_StartTimer(local_28,3,iVar3,0);

    *puVar1 = 1;

    puVar1[1] = param_1;

    puVar1[7] = 10;

    puVar1[8] = local_28;

    puVar1[9] = 3;

    puVar1[10] = uVar7;

    puVar1[2] = param_5;

    puVar1[3] = param_2;

    puVar1[4] = param_3;

    puVar1[5] = param_4;

    puVar1[6] = 0;

    puVar1[0xb] = param_13;

    puVar1[0xc] = param_14;

    puVar1[0xd] = param_15;

    puVar1[0x13] = param_10;

    NNSi_SndFaderInit(puVar1 + 0xe);

    NNSi_SndFaderSet(puVar1 + 0xe,param_10 << 8,1);

    puVar1[0x12] = 0;

    return 1;

  }

  if (-1 < (int)uVar7) {

    NNS_SndFreeAlarm(uVar7);

  }

  NNS_SndUnlockCapture(3);

  return 0;

}





/* NNS_SndCaptureStopEffect @ 0x0232A7F0 */



void NNS_SndCaptureStopEffect(void)



{

  if ((*DAT_0232bc5c/*0x023569FC*//*0x023569FC*/ != 0) && (DAT_0232bc5c[1] == 1)) {

    NNSi_SndCaptureStop();

  }

  return;

}





/* NNS_SndCaptureStartEffect @ 0x0232A810 */



undefined4

NNS_SndCaptureStartEffect(int param_1,uint param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,

            undefined4 param_6,undefined4 param_7)



{

  undefined4 uVar1;

  

  NNS_SndCaptureStopEffect();

  if (*DAT_0232bccc/*0x023569FC*/ != 0) {

    return 0;

  }

  MIi_CpuClear32(0,param_1,param_2);

  DC_FlushRange(param_1,param_2);

  uVar1 = NNSi_SndCaptureStart(1,param_1,param_1 + (param_2 >> 1),param_2 >> 1,param_3,0,0,1,param_4,0x7f,0,

                       0x7f,param_5,param_6,param_7);

  return uVar1;

}





/* NNSi_SndCaptureMain @ 0x0232A880 */



void NNSi_SndCaptureMain(void)



{

  int *ctx;

  int iVar2;

  int *piVar3;

  

  ctx = DAT_0232bd2c/*0x023569FC*//*0x023569FC*/;

  if ((*DAT_0232bd2c != 0) && (DAT_0232bd2c[1] == 0)) {

    piVar3 = DAT_0232bd2c + 0xe;

    NNSi_SndFaderUpdate(piVar3);

    if ((ctx[0x12] != 0) && (iVar2 = NNSi_SndFaderIsFinished(piVar3), iVar2 != 0)) {

      NNSi_SndCaptureStop();

      return;

    }

    iVar2 = NNSi_SndFaderGet(piVar3);

    iVar2 = iVar2 >> 8;

    if (iVar2 != ctx[0x13]) {

      SND_SetChannelVolume(ctx[8],iVar2,0);

      ctx[0x13] = iVar2;

    }

  }

  return;

}





/* NNSi_SndCaptureInit @ 0x0232A8E0 */



void NNSi_SndCaptureInit(void)



{

  *DAT_0232bd3c/*0x023569E4*/ = 0;

  *DAT_0232bd40/*0x023569FC*/ = 0;

  return;

}





/* NNS_SndArcGetFileAddress @ 0x0232A8F4 */



undefined4 NNS_SndArcGetFileAddress(uint param_1)



{

  if (*(uint *)(*(int *)(*DAT_0232bd5c/*0x02356AEC*//*0x02356AEC*/ + 0x7c) + 8) <= param_1) {

    return 0;

  }

  return *(undefined4 *)(*(int *)(*DAT_0232bd5c + 0x7c) + param_1 * 0x10 + 0x14);

}





/* NNS_SndArcGetPlayerInfo @ 0x0232A910 */



int NNS_SndArcGetPlayerInfo(uint param_1)



{

  int iVar1;

  int iVar2;

  uint *puVar3;

  

  iVar2 = *(int *)(*DAT_0232bda8/*0x02356AEC*//*0x02356AEC*/ + 0x84);

  iVar1 = *(int *)(iVar2 + 0x18);

  if (iVar1 == 0) {

    puVar3 = (uint *)0x0;

  }

  else {

    puVar3 = (uint *)(iVar2 + iVar1);

  }

  if (puVar3 == (uint *)0x0) {

    return 0;

  }

  if ((int)param_1 < 0) {

    return 0;

  }

  if (*puVar3 <= param_1) {

    return 0;

  }

  if (puVar3[param_1 + 1] == 0) {

    return 0;

  }

  return *(int *)(*DAT_0232bda8 + 0x84) + puVar3[param_1 + 1];

}





/* NNS_SndArcGetWaveArcInfo @ 0x0232A95C */



int NNS_SndArcGetWaveArcInfo(uint param_1)



{

  int iVar1;

  int iVar2;

  uint *puVar3;

  

  iVar2 = *(int *)(*DAT_0232bdf4/*0x02356AEC*//*0x02356AEC*/ + 0x84);

  iVar1 = *(int *)(iVar2 + 0x14);

  if (iVar1 == 0) {

    puVar3 = (uint *)0x0;

  }

  else {

    puVar3 = (uint *)(iVar2 + iVar1);

  }

  if (puVar3 == (uint *)0x0) {

    return 0;

  }

  if ((int)param_1 < 0) {

    return 0;

  }

  if (*puVar3 <= param_1) {

    return 0;

  }

  if (puVar3[param_1 + 1] == 0) {

    return 0;

  }

  return *(int *)(*DAT_0232bdf4 + 0x84) + puVar3[param_1 + 1];

}





/* NNS_SndArcGetBankInfo @ 0x0232A9A8 */



int NNS_SndArcGetBankInfo(uint param_1)



{

  int iVar1;

  int iVar2;

  uint *puVar3;

  

  iVar2 = *(int *)(*DAT_0232be40/*0x02356AEC*//*0x02356AEC*/ + 0x84);

  iVar1 = *(int *)(iVar2 + 0x10);

  if (iVar1 == 0) {

    puVar3 = (uint *)0x0;

  }

  else {

    puVar3 = (uint *)(iVar2 + iVar1);

  }

  if (puVar3 == (uint *)0x0) {

    return 0;

  }

  if ((int)param_1 < 0) {

    return 0;

  }

  if (*puVar3 <= param_1) {

    return 0;

  }

  if (puVar3[param_1 + 1] == 0) {

    return 0;

  }

  return *(int *)(*DAT_0232be40 + 0x84) + puVar3[param_1 + 1];

}





/* NNS_SndArcGetSeqArcInfo @ 0x0232A9F4 */



int NNS_SndArcGetSeqArcInfo(uint param_1)



{

  int iVar1;

  int iVar2;

  uint *puVar3;

  

  iVar2 = *(int *)(*DAT_0232be8c/*0x02356AEC*//*0x02356AEC*/ + 0x84);

  iVar1 = *(int *)(iVar2 + 0xc);

  if (iVar1 == 0) {

    puVar3 = (uint *)0x0;

  }

  else {

    puVar3 = (uint *)(iVar2 + iVar1);

  }

  if (puVar3 == (uint *)0x0) {

    return 0;

  }

  if ((int)param_1 < 0) {

    return 0;

  }

  if (*puVar3 <= param_1) {

    return 0;

  }

  if (puVar3[param_1 + 1] == 0) {

    return 0;

  }

  return *(int *)(*DAT_0232be8c + 0x84) + puVar3[param_1 + 1];

}





/* NNS_SndArcGetCurrent @ 0x0232AA40 */



undefined4 NNS_SndArcGetCurrent(void)



{

  return *DAT_0232be98/*0x02356AEC*/;

}





/* NNS_SndArcInitOnMemory @ 0x0232AA4C */



void NNS_SndArcInitOnMemory(int param_1,int param_2)



{

  uint uVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  

  MIi_CpuCopy32(param_2,param_1,0x30);

  if (*(int *)(param_1 + 0x18) == 0) {

    iVar2 = 0;

  }

  else {

    iVar2 = param_2 + *(int *)(param_1 + 0x18);

  }

  *(int *)(param_1 + 0x84) = iVar2;

  if (*(int *)(param_1 + 0x20) == 0) {

    iVar2 = 0;

  }

  else {

    iVar2 = param_2 + *(int *)(param_1 + 0x20);

  }

  *(int *)(param_1 + 0x7c) = iVar2;

  if (*(int *)(param_1 + 0x10) == 0) {

    iVar2 = 0;

  }

  else {

    iVar2 = param_2 + *(int *)(param_1 + 0x10);

  }

  *(int *)(param_1 + 0x80) = iVar2;

  i = 0;

  iVar2 = *(int *)(param_1 + 0x7c);

  if (*(int *)(iVar2 + 8) != 0) {

    iVar4 = 0;

    do {

      iVar3 = *(int *)(iVar2 + 0xc + iVar4);

      if (iVar3 == 0) {

        iVar3 = 0;

      }

      else {

        iVar3 = param_2 + iVar3;

      }

      *(int *)(iVar2 + 0xc + iVar4 + 8) = iVar3;

      iVar4 = iVar4 + 0x10;

      i = i + 1;

      iVar2 = *(int *)(param_1 + 0x7c);

    } while (i < *(uint *)(iVar2 + 8));

  }

  *DAT_0232bf18/*0x02356AEC*/ = param_1;

  return;

}





/* EraseSync @ 0x0232AACC */



void EraseSync(void)



{

  undefined4 uVar1;

  

  uVar1 = SND_GetCurrentCommandTag();

  SND_FlushCommand(1);

  SND_WaitForCommandProc(uVar1);

  return;

}





/* NewSection @ 0x0232AAE8 */



undefined4 NewSection(undefined4 *param_1)



{

  int iVar1;

  

  iVar1 = NNS_FndAllocFromFrmHeapEx(*param_1,0x14,4);

  if (iVar1 == 0) {

    return 0;

  }

  InitHeapSection();

  NNS_FndAppendListObject(param_1 + 1,iVar1);

  return 1;

}





/* InitHeap @ 0x0232AB20 */



undefined4 InitHeap(undefined4 *param_1,undefined4 param_2)



{

  int iVar1;

  

  NNS_FndInitList(param_1 + 1,0xc);

  *param_1 = param_2;

  iVar1 = NewSection(param_1);

  if (iVar1 != 0) {

    return 1;

  }

  return 0;

}





/* InitHeapSection @ 0x0232AB50 */



void InitHeapSection(undefined4 param_1)



{

                    /* WARNING: Could not recover jumptable at 0x0232bfa4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232bfa8/*0x02329659*/)(param_1,0);

  return;

}





/* NNS_SndHeapAlloc @ 0x0232AB5C */



int NNS_SndHeapAlloc(undefined4 *param_1,int param_2,undefined4 param_3,undefined4 param_4,

                undefined4 param_5)



{

  int iVar1;

  undefined4 uVar2;

  

  iVar1 = NNS_FndAllocFromFrmHeapEx(*param_1,(param_2 + 0x1fU & 0xffffffe0) + 0x20,0x20);

  if (iVar1 == 0) {

    return 0;

  }

  uVar2 = NNS_FndGetPrevListObject(param_1 + 1,0);

  *(int *)(iVar1 + 8) = param_2;

  *(undefined4 *)(iVar1 + 0xc) = param_3;

  *(undefined4 *)(iVar1 + 0x10) = param_4;

  *(undefined4 *)(iVar1 + 0x14) = param_5;

  NNS_FndAppendListObject(uVar2,iVar1);

  return iVar1 + 0x20;

}





/* NNS_SndHeapClear @ 0x0232ABB0 */



void NNS_SndHeapClear(undefined4 *param_1)



{

  int iVar1;

  int iVar2;

  

  iVar1 = NNS_FndGetPrevListObject(param_1 + 1,0);

  while (iVar1 != 0) {

    for (iVar2 = NNS_FndGetPrevListObject(iVar1,0); iVar2 != 0; iVar2 = NNS_FndGetPrevListObject(iVar1,iVar2)) {

      if (*(code **)(iVar2 + 0xc) != (code *)0x0) {

        (**(code **)(iVar2 + 0xc))

                  (iVar2 + 0x20,*(undefined4 *)(iVar2 + 8),*(undefined4 *)(iVar2 + 0x10),

                   *(undefined4 *)(iVar2 + 0x14));

      }

    }

    NNS_FndRemoveListObject(param_1 + 1,iVar1);

    iVar1 = NNS_FndGetPrevListObject(param_1 + 1,0);

  }

  NNS_FndFreeToFrmHeap(*param_1,3);

  EraseSync();

  NewSection(param_1);

  return;

}





/* NNS_SndHeapDestroy @ 0x0232AC24 */



void NNS_SndHeapDestroy(undefined4 *param_1)



{

  NNS_SndHeapClear();

  NNS_FndDestroyFrmHeap(*param_1);

  return;

}





/* NNS_SndHeapCreate @ 0x0232AC38 */



uint NNS_SndHeapCreate(int param_1,int param_2)



{

  int iVar1;

  int iVar2;

  uint uVar3;

  uint uVar4;

  

  uVar4 = param_1 + 3U & 0xfffffffc;

  if ((uint)(param_1 + param_2) < uVar4) {

    return 0;

  }

  uVar3 = (param_1 + param_2) - uVar4;

  if (uVar3 < 0x10) {

    return 0;

  }

  iVar1 = NNS_FndCreateFrmHeapEx(uVar4 + 0x10,uVar3 - 0x10,0);

  if (iVar1 == 0) {

    return 0;

  }

  iVar2 = InitHeap(uVar4,iVar1);

  if (iVar2 == 0) {

    NNS_FndDestroyFrmHeap(iVar1);

    return 0;

  }

  return uVar4;

}





/* StartSeqArc @ 0x0232ACA4 */



undefined4

StartSeqArc(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,

            undefined4 *param_5,int param_6,undefined4 param_7,undefined4 param_8)



{

  undefined4 *puVar1;

  int iVar2;

  int iVar3;

  undefined4 *puVar4;

  int iVar5;

  int i;

  

  puVar1 = (undefined4 *)NNS_SndArcGetBankInfo(param_3);

  if (puVar1 == (undefined4 *)0x0) {

    return 0;

  }

  iVar2 = NNSi_SndPlayerAllocSeqPlayer(param_1,param_2,param_4);

  if (iVar2 == 0) {

    return 0;

  }

  iVar3 = NNS_SndArcGetFileAddress(*puVar1);

  if (iVar3 == 0) {

    NNSi_SndPlayerFreeSeqPlayer(iVar2);

    return 0;

  }

  i = 0;

  do {

    if (*(ushort *)(puVar1 + 1) != DAT_0232c1d0) {

      puVar4 = (undefined4 *)NNS_SndArcGetWaveArcInfo();

      if (puVar4 == (undefined4 *)0x0) {

        NNSi_SndPlayerFreeSeqPlayer(iVar2);

        return 0;

      }

      iVar5 = NNS_SndArcGetFileAddress(*puVar4);

      if (iVar5 == 0) {

        NNSi_SndPlayerFreeSeqPlayer(iVar2);

        return 0;

      }

      SND_AssignWaveArc(iVar3,i);

    }

    puVar1 = (undefined4 *)((int)puVar1 + 2);

    i = i + 1;

    if (3 < i) {

      NNSi_SndPlayerStartSeq(iVar2,param_6 + *(int *)(param_6 + 0x18),*param_5,iVar3);

      NNS_SndPlayerSetInitialVolume(param_1,*(undefined1 *)((int)param_5 + 6));

      NNS_SndPlayerSetChannelPriority(param_1,*(undefined1 *)((int)param_5 + 7));

      NNS_SndPlayerSetSeqArcNo(param_1,param_7,param_8);

      return 1;

    }

  } while( true );

}





/* NNS_SndArcPlayerStartSeqArcEx @ 0x0232AD84 */



undefined4

NNS_SndArcPlayerStartSeqArcEx(undefined4 param_1,uint param_2,uint param_3,uint param_4,undefined4 param_5,

            undefined4 param_6)



{

  undefined4 *puVar1;

  int iVar2;

  int iVar3;

  undefined4 uVar4;

  

  puVar1 = (undefined4 *)NNS_SndArcGetSeqArcInfo(param_5);

  if (puVar1 == (undefined4 *)0x0) {

    return 0;

  }

  iVar2 = NNS_SndArcGetFileAddress(*puVar1);

  if (iVar2 == 0) {

    return 0;

  }

  iVar3 = NNSi_SndSeqArcGetSeqInfo(iVar2,param_6);

  if (iVar3 == 0) {

    return 0;

  }

  if ((int)param_4 < 0) {

    param_4 = (uint)*(byte *)(iVar3 + 8);

  }

  if ((int)param_3 < 0) {

    param_3 = (uint)*(ushort *)(iVar3 + 4);

  }

  if ((int)param_2 < 0) {

    param_2 = (uint)*(byte *)(iVar3 + 9);

  }

  uVar4 = StartSeqArc(param_1,param_2,param_3,param_4,iVar3,iVar2,param_5,param_6);

  return uVar4;

}





/* NNS_SndArcPlayerStartSeqArc @ 0x0232AE00 */



undefined4 NNS_SndArcPlayerStartSeqArc(undefined4 param_1,undefined4 param_2,undefined4 param_3)



{

  undefined4 *puVar1;

  int iVar2;

  int iVar3;

  undefined4 uVar4;

  

  puVar1 = (undefined4 *)NNS_SndArcGetSeqArcInfo(param_2);

  if (puVar1 == (undefined4 *)0x0) {

    return 0;

  }

  iVar2 = NNS_SndArcGetFileAddress(*puVar1);

  if (iVar2 == 0) {

    return 0;

  }

  iVar3 = NNSi_SndSeqArcGetSeqInfo(iVar2,param_3);

  if (iVar3 == 0) {

    return 0;

  }

  uVar4 = StartSeqArc(param_1,*(undefined1 *)(iVar3 + 9),*(undefined2 *)(iVar3 + 4),

                       *(undefined1 *)(iVar3 + 8),iVar3,iVar2,param_2,param_3);

  return uVar4;

}





/* NNS_SndArcPlayerSetup @ 0x0232AE68 */



undefined4 NNS_SndArcPlayerSetup(int param_1)



{

  byte *pbVar1;

  int iVar2;

  int iVar3;

  int i;

  int local_18;

  

  NNS_SndArcGetCurrent();

  i = 0;

  local_18 = 0;

  do {

    pbVar1 = (byte *)NNS_SndArcGetPlayerInfo(i);

    if ((((pbVar1 != (byte *)0x0) && (NNS_SndPlayerSetPlayableSeqCount(i,*pbVar1), *(int *)(pbVar1 + 4) != 0)) &&

        (param_1 != 0)) && (iVar3 = local_18, *pbVar1 != 0)) {

      do {

        iVar2 = NNS_SndPlayerCreateHeap(i,param_1,*(undefined4 *)(pbVar1 + 4));

        if (iVar2 == 0) {

          return 0;

        }

        iVar3 = iVar3 + 1;

      } while (iVar3 < (int)(uint)*pbVar1);

    }

    i = i + 1;

  } while (i < 0x20);

  return 1;

}





/* NNSi_SndSeqArcGetSeqInfo @ 0x0232AECC */



int NNSi_SndSeqArcGetSeqInfo(int param_1,uint param_2)



{

  int iVar1;

  

  if ((int)param_2 < 0) {

    return 0;

  }

  if (*(uint *)(param_1 + 0x1c) <= param_2) {

    return 0;

  }

  iVar1 = param_1 + 0x20 + param_2 * 0xc;

  if (*(int *)(param_1 + 0x20 + param_2 * 0xc) == -1) {

    result = 0;

  }

  return result;

}





/* NNSi_SndFaderIsFinished @ 0x0232AEF8 */



undefined4 NNSi_SndFaderIsFinished(int param_1)



{

  if (*(int *)(param_1 + 0xc) <= *(int *)(param_1 + 8)) {

    return 1;

  }

  return 0;

}





/* NNSi_SndFaderUpdate @ 0x0232AF08 */



void NNSi_SndFaderUpdate(int param_1)



{

  if (*(int *)(param_1 + 8) < *(int *)(param_1 + 0xc)) {

    *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 1;

  }

  return;

}





/* NNSi_SndFaderGet @ 0x0232AF18 */



int NNSi_SndFaderGet(int *param_1)



{

  int result;

  int iVar2;

  

  if (param_1[3] <= param_1[2]) {

    return param_1[1];

  }

  iVar2 = *param_1;

  iVar1 = _s32_div_f((param_1[1] - iVar2) * param_1[2]);

  return iVar2 + iVar1;

}





/* NNSi_SndFaderSet @ 0x0232AF40 */



void NNSi_SndFaderSet(undefined4 *param_1,undefined4 param_2,undefined4 param_3)



{

  undefined4 uVar1;

  

  uVar1 = NNSi_SndFaderGet();

  *param_1 = uVar1;

  param_1[1] = param_2;

  param_1[3] = param_3;

  param_1[2] = 0;

  return;

}





/* NNSi_SndFaderInit @ 0x0232AF5C */



void NNSi_SndFaderInit(undefined4 *param_1)



{

  param_1[1] = 0;

  *param_1 = param_1[1];

  param_1[3] = 0;

  param_1[2] = param_1[3];

  return;

}





/* OS_WaitIrq @ 0x0232AF6C */



void OS_WaitIrq(int param_1,uint param_2)



{

  undefined4 uVar1;

  uint *puVar2;

  

  OS_DisableInterrupts();

  if (param_1 != 0) {

    *(uint *)(DAT_0232c430 + 0x3ff8) = *(uint *)(DAT_0232c430 + 0x3ff8) & ~param_2;

  }

  OS_RestoreInterrupts();

  uVar1 = DAT_0232c438;

  if ((param_2 & *(uint *)(DAT_0232c430 + 0x3ff8)) == 0) {

    puVar2 = (uint *)(DAT_0232c430 + DAT_0232c434);

    do {

      OS_SleepThread(uVar1);

    } while ((param_2 & *puVar2) == 0);

    return;

  }

  return;

}





/* OS_ResetRequestIrqMask @ 0x0232B0B0 */



undefined4 OS_ResetRequestIrqMask(undefined4 param_1)



{

  undefined2 uVar1;

  undefined2 *reg_ptr;

  undefined4 uVar3;

  

  reg_ptr = DAT_0232c520/*REG_IME*//*REG_IME*/;

  uVar1 = *DAT_0232c520;

  *DAT_0232c520 = 0;

  uVar3 = *DAT_0232c524/*REG_IF*//*REG_IF*/;

  *DAT_0232c524 = param_1;

  *reg_ptr = uVar1;

  return uVar3;

}





/* OS_DisableIrqMask @ 0x0232B0D8 */



uint OS_DisableIrqMask(uint param_1)



{

  undefined2 uVar1;

  undefined2 *reg_ptr;

  uint uVar3;

  

  reg_ptr = DAT_0232c548/*REG_IME*//*REG_IME*/;

  uVar1 = *DAT_0232c548;

  *DAT_0232c548 = 0;

  uVar3 = *DAT_0232c54c/*REG_IE*//*REG_IE*/;

  *DAT_0232c54c = uVar3 & ~param_1;

  *reg_ptr = uVar1;

  return uVar3;

}





/* OS_EnableIrqMask @ 0x0232B100 */



uint OS_EnableIrqMask(uint param_1)



{

  undefined2 uVar1;

  undefined2 *reg_ptr;

  uint uVar3;

  

  reg_ptr = DAT_0232c570/*REG_IME*//*REG_IME*/;

  uVar1 = *DAT_0232c570;

  *DAT_0232c570 = 0;

  uVar3 = *DAT_0232c574/*REG_IE*//*REG_IE*/;

  *DAT_0232c574 = uVar3 | param_1;

  *reg_ptr = uVar1;

  return uVar3;

}





/* OS_SetIrqMask @ 0x0232B128 */



undefined4 OS_SetIrqMask(undefined4 param_1)



{

  undefined2 uVar1;

  undefined2 *reg_ptr;

  undefined4 uVar3;

  

  reg_ptr = DAT_0232c598/*REG_IME*//*REG_IME*/;

  uVar1 = *DAT_0232c598;

  *DAT_0232c598 = 0;

  uVar3 = *DAT_0232c59c/*REG_IE*//*REG_IE*/;

  *DAT_0232c59c = param_1;

  *reg_ptr = uVar1;

  return uVar3;

}





/* OSi_EnterTimerCallback @ 0x0232B150 */



void OSi_EnterTimerCallback(int param_1,undefined4 param_2,undefined4 param_3)



{

  int iVar1;

  

  iVar1 = param_1 * 0xc;

  *(undefined4 *)(DAT_0232c5c8/*0x02356B20*/ + iVar1) = param_2;

  *(undefined4 *)(DAT_0232c5cc/*0x02356B28*/ + iVar1) = param_3;

  OS_EnableIrqMask(1 << (param_1 + 3U & 0xff));

  *(undefined4 *)(DAT_0232c5d0/*0x02356B24*/ + iVar1) = 1;

  return;

}





/* OS_SetIrqFunction @ 0x0232B184 */



void OS_SetIrqFunction(uint param_1,undefined4 param_2)



{

  undefined4 *ctx;

  int i;

  undefined4 *puVar3;

  

  i = 0;

  ctx = DAT_0232c630/*0x0233076C*/;

  do {

    if ((param_1 & 1) != 0) {

      puVar3 = (undefined4 *)0x0;

      if ((i < 8) || (0xb < i)) {

        if ((i < 3) || (6 < i)) {

          *puVar1 = param_2;

        }

        else {

          puVar3 = (undefined4 *)(DAT_0232c634/*0x02356AF0*//*0x02356AF0*/ + (i + 1) * 0xc);

        }

      }

      else {

        puVar3 = (undefined4 *)(DAT_0232c634 + (i + -8) * 0xc);

      }

      if (puVar3 != (undefined4 *)0x0) {

        *puVar3 = param_2;

        puVar3[2] = 0;

        puVar3[1] = 1;

      }

    }

    param_1 = param_1 >> 1;

    puVar1 = puVar1 + 1;

    i = i + 1;

  } while (i < 0x16);

  return;

}





/* OS_InitIrqTable @ 0x0232B1E8 */



void OS_InitIrqTable(void)



{

  *DAT_0232c640 = 0;

  return;

}





/* OS_UnLockCartridge @ 0x0232B1F4 */



void OS_UnLockCartridge(void)



{

                    /* WARNING: Could not recover jumptable at 0x0232c646. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232c648/*0x0232B341*/)();

  return;

}





/* OS_UnLockCard @ 0x0232B1FC */



void OS_UnLockCard(void)



{

                    /* WARNING: Could not recover jumptable at 0x0232c64e. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232c650/*0x0232B2DD*/)();

  return;

}





/* OS_GetLockID @ 0x0232B204 */



int OS_GetLockID(void)



{

  int iVar1;

  int iVar2;

  uint *puVar3;

  

  iVar2 = LZCOUNT(*DAT_0232c6a4);

  if (iVar2 == 0x20) {

    puVar3 = DAT_0232c6a4 + 1;

    iVar2 = LZCOUNT(*puVar3);

    if (iVar2 == 0x20) {

      return DAT_0232c6a8;

    }

    iVar1 = 0x60;

  }

  else {

    iVar1 = 0x40;

    puVar3 = DAT_0232c6a4;

  }

  *puVar3 = *puVar3 & ~(0x80000000U >> iVar2);

  return iVar1 + iVar2;

}





/* OS_ReleaseLockID @ 0x0232B25C */



void OS_ReleaseLockID(int param_1)



{

  uint *puVar1;

  uint uVar2;

  

  if (param_1 + -0x60 < 0) {

    uVar2 = param_1 - 0x40;

    puVar1 = LAB_0232c6d8;

  }

  else {

    uVar2 = param_1 - 0x60;

    puVar1 = LAB_0232c6d8 + 1;

  }

  *puVar1 = *puVar1 | 0x80000000U >> (uVar2 & 0xff);

  return;

}





/* OSi_WaitByLoop @ 0x0232B28C */



void OSi_WaitByLoop(void)



{

                    /* WARNING: Could not recover jumptable at 0x0232c6e0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232c6e8/*0x0232C4C0*/)(DAT_0232c6e4);

  return;

}





/* OS_ReadOwnerOfLockWord @ 0x0232B29C */



undefined2 OS_ReadOwnerOfLockWord(int param_1)



{

  return *(undefined2 *)(param_1 + 4);

}





/* OS_TryLockCard @ 0x0232B2C8 */



void OS_TryLockCard(undefined4 param_1)



{

                    /* WARNING: Could not recover jumptable at 0x0232c71e. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232c728/*0x0232B379*/)(param_1,DAT_0232c720,DAT_0232c724/*0x0232B2B5*/);

  return;

}





/* OS_UnlockCard @ 0x0232B2DC */



void OS_UnlockCard(undefined4 param_1)



{

                    /* WARNING: Could not recover jumptable at 0x0232c732. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232c73c/*0x0232B3E9*/)(param_1,DAT_0232c734,DAT_0232c738/*0x0232B2A1*/);

  return;

}





/* OS_LockCard @ 0x0232B2F0 */



void OS_LockCard(undefined4 param_1)



{

                    /* WARNING: Could not recover jumptable at 0x0232c746. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232c750/*0x0232B451*/)(param_1,DAT_0232c748,DAT_0232c74c/*0x0232B2B5*/);

  return;

}





/* OS_TryLockCartridge @ 0x0232B324 */



void OS_TryLockCartridge(undefined4 param_1)



{

  OSi_DoTryLockByWord(param_1,DAT_0232c788,DAT_0232c78c/*0x0232B315*/,1);

  return;

}





/* OS_UnlockCartridge @ 0x0232B340 */



void OS_UnlockCartridge(undefined4 param_1)



{

  OSi_DoUnlockByWord(param_1,DAT_0232c7a4,DAT_0232c7a8/*0x0232B305*/,1);

  return;

}





/* OS_LockCartridge @ 0x0232B35C */



void OS_LockCartridge(undefined4 param_1)



{

  OSi_DoLockByWord(param_1,DAT_0232c7c0,DAT_0232c7c4/*0x0232B315*/,1);

  return;

}





/* OS_TryLockByWord @ 0x0232B378 */



void OS_TryLockByWord(void)



{

  OSi_DoTryLockByWord();

  return;

}





/* OSi_DoTryLockByWord @ 0x0232B388 */



int OSi_DoTryLockByWord(undefined4 param_1,int param_2,code *param_3,int param_4)



{

  int iVar1;

  undefined4 local_20;

  

  if (param_4 == 0) {

    local_20 = OS_DisableInterrupts();

  }

  else {

    local_20 = OS_DisableInterrupts_IrqAndFiq();

  }

  iVar1 = MI_SwapWord(param_1,param_2);

  if (iVar1 == 0) {

    if (param_3 != (code *)0x0) {

      (*param_3)();

    }

    *(short *)(param_2 + 4) = (short)param_1;

  }

  if (param_4 == 0) {

    OS_RestoreInterrupts(local_20);

  }

  else {

    OS_RestoreInterrupts_IrqAndFiq(local_20);

  }

  return iVar1;

}





/* OS_UnLockByWord @ 0x0232B3D8 */



void OS_UnLockByWord(void)



{

  OSi_DoUnlockByWord();

  return;

}





/* OS_UnlockByWord @ 0x0232B3E8 */



void OS_UnlockByWord(void)



{

  OSi_DoUnlockByWord();

  return;

}





/* OSi_DoUnlockByWord @ 0x0232B3F8 */



undefined4 OSi_DoUnlockByWord(uint param_1,undefined4 *param_2,code *param_3,int param_4)



{

  undefined4 uVar1;

  

  if (param_1 != *(ushort *)(param_2 + 1)) {

    return 0xfffffffe;

  }

  if (param_4 == 0) {

    uVar1 = OS_DisableInterrupts();

  }

  else {

    uVar1 = OS_DisableInterrupts_IrqAndFiq();

  }

  *(undefined2 *)(param_2 + 1) = 0;

  if (param_3 != (code *)0x0) {

    (*param_3)();

  }

  *param_2 = 0;

  if (param_4 == 0) {

    OS_RestoreInterrupts(uVar1);

  }

  else {

    OS_RestoreInterrupts_IrqAndFiq(uVar1);

  }

  return 0;

}





/* OS_LockByWord @ 0x0232B450 */



void OS_LockByWord(void)



{

  OSi_DoLockByWord();

  return;

}





/* OSi_DoLockByWord @ 0x0232B460 */



void OSi_DoLockByWord(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)



{

  int iVar1;

  

  iVar1 = OSi_DoTryLockByWord();

  while (0 < iVar1) {

    OSi_WaitByLoop();

    iVar1 = OSi_DoTryLockByWord(param_1,param_2,param_3,param_4);

  }

  return;

}





/* OS_InitLock @ 0x0232B490 */



void OS_InitLock(void)



{

  short sVar1;

  undefined4 *puVar2;

  ushort *puVar3;

  

  if (*DAT_0232c958/*0x02356B50*//*0x02356B50*/ == 0) {

    *DAT_0232c958 = 1;

    *DAT_0232c95c = 0;

    OS_LockByWord(0x7e);

    puVar2 = DAT_0232c95c;

    sVar1 = *(short *)((int)DAT_0232c95c + 6);

    while (sVar1 != 0) {

      OSi_WaitByLoop();

      sVar1 = *(short *)((int)puVar2 + 6);

    }

    *DAT_0232c960 = 0xffffffff;

    *DAT_0232c968 = DAT_0232c964;

    MIi_CpuClear32(0,DAT_0232c96c,0x28);

    reg_ptr = DAT_0232c970/*REG_EXMEMCNT*//*REG_EXMEMCNT*/;

    *DAT_0232c970 = *DAT_0232c970 | (ushort)DAT_0232c974;

    *reg_ptr = *reg_ptr | 0x80;

    OS_UnlockByWord(0x7e,DAT_0232c95c,0);

    OS_LockByWord(0x7f,DAT_0232c95c,0);

  }

  return;

}





/* OSi_IdleThreadProc @ 0x0232B528 */



void OSi_IdleThreadProc(void)



{

  OS_EnableInterrupts();

  do {

    OS_Halt();

  } while( true );

}





/* OS_SetSwitchThreadCallback @ 0x0232B538 */



undefined4 OS_SetSwitchThreadCallback(undefined4 param_1)



{

  undefined4 uVar1;

  

  OS_DisableInterrupts();

  uVar1 = *(undefined4 *)(DAT_0232c9a8/*0x02356B60*//*0x02356B60*/ + 0x10);

  *(undefined4 *)(DAT_0232c9a8 + 0x10) = param_1;

  OS_RestoreInterrupts();

  return uVar1;

}





/* OS_RescheduleThread @ 0x0232B55C */



void OS_RescheduleThread(void)



{

  undefined2 *puVar1;

  int iVar2;

  int iVar3;

  code *pcVar4;

  int ctx;

  

  ctx = DAT_0232ca10/*0x02356B60*//*0x02356B60*/;

  if ((DAT_0232ca10[2] == 0) && (iVar2 = OS_GetProcMode(), iVar2 != 0x12)) {

    ctx = *(int *)*DAT_0232ca14/*0x02356B58*/;

    iVar2 = OS_SelectThread();

    if ((ctx != iVar2) && ((iVar2 != 0 && (iVar3 = OS_SaveContext(ctx), iVar3 == 0)))) {

      if ((code *)*DAT_0232ca18/*0x02356B54*//*0x02356B54*/ != (code *)0x0) {

        (*(code *)*DAT_0232ca18)(iVar5,iVar2);

      }

      pcVar4 = *(code **)(ctx + 8);

      if (pcVar4 != (code *)0x0) {

        (*pcVar4)(iVar5,iVar2);

      }

      *(int *)(DAT_0232ca10 + 4) = iVar2;

      OS_LoadContext(iVar2);

    }

    return;

  }

  *ctx = 1;

  return;

}





/* OS_SelectThread @ 0x0232B5CC */



void OS_SelectThread(void)



{

  int iVar1;

  

  for (iVar1 = *(int *)(DAT_0232ca30/*0x02356B60*/ + 0xc); (iVar1 != 0 && (*(int *)(iVar1 + 100) != 1));

      iVar1 = *(int *)(iVar1 + 0x68)) {

  }

  return;

}





/* OS_WakeupThread @ 0x0232B5E4 */



void OS_WakeupThread(ushort *param_1)



{

  ushort uVar1;

  undefined4 uVar2;

  int iVar3;

  

  uVar2 = OS_DisableInterrupts();

  uVar1 = *param_1;

  if (uVar1 != 0) {

    for (iVar3 = *(int *)(DAT_0232ca78/*0x02356B60*/ + 0xc); iVar3 != 0; iVar3 = *(int *)(iVar3 + 0x68)) {

      if (((uint)uVar1 & 1 << (*(uint *)(iVar3 + 0x6c) & 0xff)) != 0) {

        *(undefined4 *)(iVar3 + 100) = 1;

      }

    }

    *param_1 = 0;

    OS_RescheduleThread();

  }

  OS_RestoreInterrupts(uVar2);

  return;

}





/* OS_SleepThread @ 0x0232B62C */



void OS_SleepThread(ushort *param_1)



{

  undefined4 uVar1;

  int ctx;

  

  uVar1 = OS_DisableInterrupts();

  ctx = *(int *)*DAT_0232cab8/*0x02356B58*/;

  if (param_1 != (ushort *)0x0) {

    *param_1 = *param_1 | (ushort)(1 << (*(uint *)(ctx + 0x6c) & 0xff));

  }

  *(undefined4 *)(ctx + 100) = 0;

  OS_RescheduleThread();

  OS_RestoreInterrupts(uVar1);

  return;

}





/* OS_CreateThread @ 0x0232B6AC */



void OS_CreateThread(int param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5,

                 undefined4 param_6)



{

  undefined4 uVar1;

  int ctx;

  

  uVar1 = OS_DisableInterrupts();

  ctx = OSi_SearchFreeEntry();

  if (ctx < 0) {

    OS_RestoreInterrupts(uVar1);

    return;

  }

  *(undefined4 *)(param_1 + 0x70) = param_6;

  *(int *)(param_1 + 0x6c) = ctx;

  *(undefined4 *)(param_1 + 100) = 0;

  *(int *)(DAT_0232cba0/*0x02356B74*/ + iVar2 * 4) = param_1;

  OSi_InsertThreadToList(param_1);

  *(int *)(param_1 + 0x88) = param_4;

  *(int *)(param_1 + 0x84) = param_4 - param_5;

  *(undefined4 *)(param_1 + 0x8c) = 0;

  *(undefined4 *)(*(int *)(param_1 + 0x88) + -4) = DAT_0232cba4;

  **(undefined4 **)(param_1 + 0x84) = DAT_0232cba8;

  OS_InitContext(param_1,param_2,param_4 + -4);

  *(undefined4 *)(param_1 + 4) = param_3;

  *(undefined4 *)(param_1 + 0x3c) = DAT_0232cbac/*0x0232B66D*/;

  MIi_CpuClear32(0,(param_4 - param_5) + 4,param_5 + -8);

  *(undefined4 *)(param_1 + 0x78) = 0;

  *(undefined4 *)(param_1 + 0x7c) = 0;

  *(undefined4 *)(param_1 + 0x80) = 0;

  OS_RestoreInterrupts(uVar1);

  return;

}





/* OS_InitThread @ 0x0232B760 */



void OS_InitThread(void)



{

  undefined2 *puVar1;

  int i;

  int iVar3;

  int iVar4;

  

  if (*DAT_0232cc60/*0x02356B5C*//*0x02356B5C*/ == 0) {

    *DAT_0232cc60 = 1;

    i = 0;

    ctx = DAT_0232cc64/*0x02356B60*//*0x02356B60*/;

    do {

      *(undefined4 *)(ctx + 10) = 0;

      ctx = ctx + 2;

      i = i + 1;

    } while (i < 0x10);

    *DAT_0232cc6c/*0x02356B58*/ = DAT_0232cc68/*0x02356B68*/;

    i = DAT_0232cc70/*0x02356C48*//*0x02356C48*/;

    *(undefined4 *)(DAT_0232cc70 + 0x70) = 0x10;

    *(undefined4 *)(ctx + 0x6c) = 0;

    *(undefined4 *)(ctx + 100) = 1;

    *(undefined4 *)(ctx + 0x68) = 0;

    *(undefined4 *)(ctx + 0x74) = 0;

    ctx = DAT_0232cc64;

    *(int *)(DAT_0232cc64 + 10) = ctx;

    *(int *)(ctx + 6) = ctx;

    *(int *)(ctx + 4) = ctx;

    ctx = DAT_0232cc88/*0x02356CC8*//*0x02356CC8*/;

    iVar4 = DAT_0232cc78;

    if (DAT_0232cc74 != 0) {

      iVar4 = ((DAT_0232cc7c + DAT_0232cc80) - DAT_0232cc84) - DAT_0232cc74;

    }

    iVar3 = (DAT_0232cc7c + DAT_0232cc80) - DAT_0232cc84;

    *(int *)(DAT_0232cc88 + 8) = iVar3;

    *(int *)(ctx + 4) = iVar4;

    *(undefined4 *)(ctx + 0xc) = 0;

    *(undefined4 *)(iVar3 + -4) = DAT_0232cc8c;

    **(undefined4 **)(ctx + 4) = DAT_0232cc90;

    *(undefined2 *)(ctx + 0x10) = 0;

    ctx = DAT_0232cc64;

    DAT_0232cc64[1] = 0x10;

    *ctx = 0;

    ctx[2] = 0;

    *DAT_0232cc94 = ctx;

    OS_SetSwitchThreadCallback();

    OS_CreateThread(DAT_0232cc98/*0x02356BB4*//*0x02356BB4*/,DAT_0232cc9c/*0x0232B529*/,0,DAT_0232cca0/*0x02356DA4*/,200,0x1f);

    ctx = DAT_0232cc98;

    *(undefined4 *)(DAT_0232cc98 + 0x70) = 0x20;

    *(undefined4 *)(iVar2 + 100) = 1;

  }

  return;

}





/* OSi_InsertThreadToList @ 0x0232B880 */



void OSi_InsertThreadToList(int param_1)



{

  int result;

  int iVar2;

  

  result = 0;

  for (iVar2 = *(int *)(DAT_0232cd04/*0x02356B60*//*0x02356B60*/ + 0xc);

      (ctx != 0 && (*(uint *)(ctx + 0x70) < *(uint *)(param_1 + 0x70)));

      ctx = *(int *)(ctx + 0x68)) {

    result = ctx;

  }

  if (result == 0) {

    *(int *)(param_1 + 0x68) = *(int *)(DAT_0232cd04 + 0xc);

    *(int *)(DAT_0232cd04 + 0xc) = param_1;

    return;

  }

  *(undefined4 *)(param_1 + 0x68) = *(undefined4 *)(result + 0x68);

  *(int *)(result + 0x68) = param_1;

  return;

}





/* OSi_SearchFreeEntry @ 0x0232B8B8 */



int OSi_SearchFreeEntry(void)



{

  int result;

  int ctx;

  

  result = 0;

  ctx = DAT_0232cd20/*0x02356B60*/;

  do {

    if (*(int *)(iVar2 + 0x14) == 0) {

      return result;

    }

    iVar2 = iVar2 + 4;

    result = result + 1;

  } while (result < 0x10);

  return -1;

}





/* OS_InitContext @ 0x0232B8D4 */



void OS_InitContext(undefined4 *param_1,int param_2,int param_3)



{

  undefined4 uVar1;

  

  param_1[0x10] = param_2 + 4U;

  param_1[0x11] = param_3;

  param_1[0xe] = param_3 + -0x40;

  if ((param_2 + 4U & 1) == 0) {

    uVar1 = 0x1f;

  }

  else {

    uVar1 = 0x3f;

  }

  *param_1 = uVar1;

  param_1[1] = 0;

  param_1[2] = 0;

  param_1[3] = 0;

  param_1[4] = 0;

  param_1[5] = 0;

  param_1[6] = 0;

  param_1[7] = 0;

  param_1[8] = 0;

  param_1[9] = 0;

  param_1[10] = 0;

  param_1[0xb] = 0;

  param_1[0xc] = 0;

  param_1[0xd] = 0;

  param_1[0xf] = 0;

  return;

}





/* OS_SaveContext @ 0x0232B938 */



undefined4 OS_SaveContext(int *param_1,undefined4 param_2,undefined4 param_3,int param_4)



{

  int iVar1;

  int unaff_r4;

  int unaff_r5;

  int unaff_r6;

  int unaff_r7;

  int unaff_r8;

  int unaff_r9;

  int unaff_r10;

  int unaff_r11;

  int in_r12;

  int in_lr;

  char in_NG;

  char in_ZR;

  char in_CY;

  char in_OV;

  byte in_Q;

  

  (*DAT_0232cdd0/*0x0232EA59*//*0x0232EA59*/)(param_1 + 0x12);

  iVar1 = (uint)(byte)(in_NG << 4 | in_ZR << 3 | in_CY << 2 | in_OV << 1 | in_Q) << 0x1b;

  *param_1 = iVar1;

  param_1[0x11] = (int)register0x00000054;

  param_1[1] = 1;

  param_1[2] = (int)(param_1 + 1);

  param_1[3] = iVar1;

  param_1[4] = param_4;

  param_1[5] = unaff_r4;

  param_1[6] = unaff_r5;

  param_1[7] = unaff_r6;

  param_1[8] = unaff_r7;

  param_1[9] = unaff_r8;

  param_1[10] = unaff_r9;

  param_1[0xb] = unaff_r10;

  param_1[0xc] = unaff_r11;

  param_1[0xd] = in_r12;

  param_1[0xe] = (int)register0x00000054;

  param_1[0xf] = in_lr;

  param_1[0x10] = (int)&DAT_0232cdd0;

  return 0;

}





/* OS_LoadContext @ 0x0232B984 */



void OS_LoadContext(int param_1)



{

  (*DAT_0232ce14/*0x0232EA19*/)(param_1 + 0x48);

                    /* WARNING: Could not recover jumptable at 0x0232ce10. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*(code *)(*(int *)(param_1 + 0x3c) + -4))

            (*(undefined4 *)(param_1 + 4),*(undefined4 *)(param_1 + 8),

             *(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x10));

  return;

}





/* OS_GetConsoleType @ 0x0232B9C8 */



void OS_GetConsoleType(void)



{

  *DAT_0232ce24/*0x023307C4*/ = DAT_0232ce20;

  return;

}





/* OS_IsRunOnEmulator @ 0x0232B9D8 */



undefined4 OS_IsRunOnEmulator(void)



{

  return 0;

}





/* OS_ReceiveMessage @ 0x0232B9DC */



undefined4 OS_ReceiveMessage(int param_1,undefined4 *param_2,uint param_3)



{

  undefined4 uVar1;

  undefined4 extraout_r1;

  

  uVar1 = OS_DisableInterrupts();

  if (*(int *)(param_1 + 0x10) == 0) {

    do {

      if ((param_3 & 1) == 0) {

        OS_RestoreInterrupts(uVar1);

        return 0;

      }

      OS_SleepThread(param_1 + 2);

    } while (*(int *)(param_1 + 0x10) == 0);

  }

  if (param_2 != (undefined4 *)0x0) {

    *param_2 = *(undefined4 *)(*(int *)(param_1 + 4) + *(int *)(param_1 + 0xc) * 4);

  }

  _s32_div_f(*(int *)(param_1 + 0xc) + 1,*(undefined4 *)(param_1 + 8));

  *(undefined4 *)(param_1 + 0xc) = extraout_r1;

  *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + -1;

  OS_WakeupThread(param_1);

  OS_RestoreInterrupts(uVar1);

  return 1;

}





/* OS_SendMessage @ 0x0232BA50 */



undefined4 OS_SendMessage(int param_1,undefined4 param_2,uint param_3)



{

  undefined4 uVar1;

  int extraout_r1;

  int iVar2;

  

  uVar1 = OS_DisableInterrupts();

  iVar2 = *(int *)(param_1 + 0x10);

  if (*(int *)(param_1 + 8) <= iVar2) {

    do {

      if ((param_3 & 1) == 0) {

        OS_RestoreInterrupts(uVar1);

        return 0;

      }

      OS_SleepThread(param_1);

      iVar2 = *(int *)(param_1 + 0x10);

    } while (*(int *)(param_1 + 8) <= iVar2);

  }

  _s32_div_f(*(int *)(param_1 + 0xc) + iVar2);

  *(undefined4 *)(*(int *)(param_1 + 4) + extraout_r1 * 4) = param_2;

  *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;

  OS_WakeupThread(param_1 + 2);

  OS_RestoreInterrupts(uVar1);

  return 1;

}





/* OSi_DequeueHead @ 0x0232BAC8 */



int OSi_DequeueHead(int param_1)



{

  int iVar1;

  int iVar2;

  

  iVar2 = *(int *)(param_1 + 0x7c);

  iVar1 = *(int *)(iVar2 + 0x10);

  if (iVar1 == 0) {

    *(undefined4 *)(param_1 + 0x80) = 0;

  }

  else {

    *(undefined4 *)(iVar1 + 0xc) = 0;

  }

  *(int *)(param_1 + 0x7c) = iVar1;

  return iVar2;

}





/* OSi_UnlockAllMutex @ 0x0232BAEC */



void OSi_UnlockAllMutex(int param_1)



{

  int iVar1;

  

  iVar1 = *(int *)(param_1 + 0x7c);

  while (iVar1 != 0) {

    iVar1 = OSi_DequeueHead(param_1);

    *(undefined4 *)(iVar1 + 8) = 0;

    *(undefined4 *)(iVar1 + 4) = 0;

    OS_WakeupThread();

    iVar1 = *(int *)(param_1 + 0x7c);

  }

  return;

}





/* OS_InitMutex @ 0x0232BB18 */



void OS_InitMutex(undefined2 *param_1)



{

  *param_1 = 0;

  *(undefined4 *)(param_1 + 2) = 0;

  *(undefined4 *)(param_1 + 4) = 0;

  return;

}





/* DC_StoreAll @ 0x0232BB24 */



void DC_StoreAll(void)



{

  uint uVar1;

  uint uVar2;

  

  uVar2 = 0;

  do {

    uVar1 = 0;

    do {

      coproc_moveto_Clean_Data_Cache_by_Index(uVar2 | uVar1);

      uVar1 = uVar1 + 0x20;

    } while ((int)uVar1 < 0x400);

    uVar2 = uVar2 + 0x40000000;

  } while (uVar2 != 0);

  return;

}





/* DC_FlushAll @ 0x0232BB50 */



void DC_FlushAll(void)



{

  uint uVar1;

  uint uVar2;

  undefined4 in_cr7;

  undefined4 in_cr14;

  

  uVar2 = 0;

  do {

    uVar1 = 0;

    do {

      coprocessor_moveto(0xf,0,2,uVar2 | uVar1,in_cr7,in_cr14);

      uVar1 = uVar1 + 0x20;

    } while ((int)uVar1 < 0x400);

    uVar2 = uVar2 + 0x40000000;

  } while (uVar2 != 0);

  return;

}





/* DC_InvalidateRange @ 0x0232BB7C */



void DC_InvalidateRange(uint param_1,int param_2)



{

  uint uVar1;

  

  uVar1 = param_1 & 0xffffffe0;

  do {

    coproc_moveto_Invalidate_Entire_Data_by_MVA(uVar1);

    uVar1 = uVar1 + 0x20;

  } while ((int)uVar1 < (int)(param_2 + param_1));

  return;

}





/* DC_StoreRange @ 0x0232BB98 */



void DC_StoreRange(uint param_1,int param_2)



{

  uint uVar1;

  

  uVar1 = param_1 & 0xffffffe0;

  do {

    coproc_moveto_Clean_Data_Cache_by_MVA(uVar1);

    uVar1 = uVar1 + 0x20;

  } while ((int)uVar1 < (int)(param_2 + param_1));

  return;

}





/* DC_FlushRange @ 0x0232BBB4 */



void DC_FlushRange(uint param_1,int param_2)



{

  uint uVar1;

  

  uVar1 = param_1 & 0xffffffe0;

  do {

    coproc_moveto_Invalidate_Data_Cache_by_MVA(uVar1);

    uVar1 = uVar1 + 0x20;

  } while ((int)uVar1 < (int)(param_2 + param_1));

  return;

}





/* OS_Init @ 0x0232BBDC */



void OS_Init(void)



{

  OS_InitArena();

  PXI_Init();

  OS_InitLock();

  OS_InitArenaEx();

  OS_InitIrqTable();

  OS_InitException();

  MI_SetWramBank(3);

  OS_InitVAlarm();

  OS_InitThread();

  CTRDG_Init();

  PM_Init();

  return;

}





/* OS_SetArenaLo @ 0x0232BC14 */



void OS_SetArenaLo(int param_1,undefined4 param_2)



{

  *(undefined4 *)(param_1 * 4 + DAT_0232d06c) = param_2;

  return;

}





/* OS_SetArenaHi @ 0x0232BC20 */



void OS_SetArenaHi(int param_1,undefined4 param_2)



{

  *(undefined4 *)(param_1 * 4 + DAT_0232d078) = param_2;

  return;

}





/* OS_GetInitArenaLo @ 0x0232BC2C */



undefined4 OS_GetInitArenaLo(undefined4 param_1)



{

  switch(param_1) {

  case 0:

    return DAT_0232d0b8/*0x023E9160*/;

  default:

    return 0;

  case 2:

    return 0;

  case 3:

    return DAT_0232d0bc;

  case 4:

    return DAT_0232d0c0;

  case 5:

    return DAT_0232d0c4;

  case 6:

    return DAT_0232d0c8;

  }

}





/* OS_GetInitArenaHi @ 0x0232BC7C */



uint OS_GetInitArenaHi(undefined4 param_1)



{

  uint uVar1;

  

  switch(param_1) {

  case 0:

    return DAT_0232d12c/*RUNTIME_0x023C0000*/;

  default:

    result = 0;

    break;

  case 2:

    return 0;

  case 3:

    return DAT_0232d130;

  case 4:

    if (DAT_0232d140 != 0) {

      if (DAT_0232d140 < 0) {

        return DAT_0232d134 - DAT_0232d140;

      }

      return ((DAT_0232d134 + DAT_0232d138) - DAT_0232d13c) - DAT_0232d140;

    }

    result = DAT_0232d134;

    if (DAT_0232d134 < DAT_0232d144) {

      return DAT_0232d144;

    }

    break;

  case 5:

    return DAT_0232d148;

  case 6:

    return DAT_0232d14c;

  }

  return result;

}





/* OS_InitArenaEx @ 0x0232BD00 */



void OS_InitArenaEx(void)



{

  return;

}





/* OS_InitArena @ 0x0232BD04 */



void OS_InitArena(void)



{

  if (*DAT_0232d198/*0x02356DA4*//*0x02356DA4*/ == 0) {

    *DAT_0232d198 = 1;

    OS_InitArenaHiAndLo(0);

    OS_SetArenaLo(2,0);

    OS_SetArenaHi(2,0);

    OS_InitArenaHiAndLo(3);

    OS_InitArenaHiAndLo(4);

    OS_InitArenaHiAndLo(5);

    OS_InitArenaHiAndLo(6);

  }

  return;

}





/* OS_InitArenaHiAndLo @ 0x0232BD4C */



void OS_InitArenaHiAndLo(undefined4 param_1)



{

  undefined4 uVar1;

  

  uVar1 = OS_GetInitArenaHi();

  OS_SetArenaHi(param_1,uVar1);

  uVar1 = OS_GetInitArenaLo(param_1);

  OS_SetArenaLo(param_1,uVar1);

  return;

}





/* OS_InitException @ 0x0232BF14 */



void OS_InitException(void)



{

  uint uVar1;

  

  uVar1 = *DAT_0232d3b0;

  if ((ctx < DAT_0232d3b4) || (DAT_0232d3b8 <= ctx)) {

    *DAT_0232d3bc/*0x02356DB0*//*0x02356DB0*/ = 0;

  }

  else {

    *DAT_0232d3bc = ctx;

  }

  if ((*DAT_0232d3bc == 0) || (ctx = OS_GetConsoleType(), (ctx & DAT_0232d3c0/*REG_SUB_DISPCNT*/) == 0)) {

    ctx = DAT_0232d3c4/*0x0232BD90*//*0x0232BD90*/;

    *DAT_0232d3b0 = DAT_0232d3c4;

    *(uint *)(DAT_0232d3c8 + 0x5c) = ctx;

  }

  *DAT_0232d3cc/*0x02356DA8*/ = 0;

  return;

}





/* OSi_SetTimerReserved @ 0x0232BF80 */



void OSi_SetTimerReserved(uint param_1)



{

  *DAT_0232d3e0/*0x02356E34*//*0x02356E34*/ = *DAT_0232d3e0 | (ushort)(1 << (param_1 & 0xff));

  return;

}





/* OS_GetTick @ 0x0232BF94 */



undefined8 OS_GetTick(void)



{

  ushort ctx;

  bool bVar2;

  uint local_14;

  uint local_10;

  

  OS_DisableInterrupts();

  uVar1 = *DAT_0232d44c/*REG_TM0CNT_L*/;

  local_14 = *DAT_0232d450/*0x02356E40*//*0x02356E40*/;

  local_10 = DAT_0232d450[1] & DAT_0232d454;

  if ((*DAT_0232d458/*REG_IF*/ & 8) != 0) {

    if ((uVar1 & DAT_0232d45c) == 0) {

      bVar2 = 0xfffffffe < local_14;

      local_14 = local_14 + 1;

      local_10 = local_10 + bVar2;

    }

  }

  OS_RestoreInterrupts();

  return CONCAT44(local_10 << 0x10 | local_14 >> 0x10,local_14 << 0x10 | (uint)uVar1);

}





/* OSi_CountUpTick @ 0x0232C010 */



void OSi_CountUpTick(void)



{

  uint *puVar1;

  uint *puVar2;

  int *ctx;

  undefined2 *puVar4;

  uint uVar5;

  

  puVar2 = DAT_0232d49c/*0x02356E40*//*0x02356E40*/;

  uVar5 = *DAT_0232d49c;

  puVar1 = DAT_0232d49c + 1;

  *DAT_0232d49c = uVar5 + 1;

  puVar2[1] = *puVar1 + (uint)(0xfffffffe < uVar5);

  reg_ptr = DAT_0232d4a4/*REG_TM0CNT_H*/;

  ctx = DAT_0232d4a0/*0x02356E3C*//*0x02356E3C*/;

  if (*DAT_0232d4a0 != 0) {

    *DAT_0232d4a4 = 0;

    *DAT_0232d4a8/*REG_TM0CNT_L*/ = 0;

    *reg_ptr = 0xc1;

    *ctx = 0;

  }

  OSi_EnterTimerCallback(0,DAT_0232d4ac/*0x0232C011*/,0);

  return;

}





/* OS_InitTick @ 0x0232C060 */



void OS_InitTick(void)



{

  undefined4 *puVar1;

  undefined2 *puVar2;

  

  if (*DAT_0232d4f4/*0x02356E38*//*0x02356E38*/ == 0) {

    *DAT_0232d4f4 = 1;

    OSi_SetTimerReserved(0);

    ctx = DAT_0232d4f8/*0x02356E40*//*0x02356E40*/;

    *DAT_0232d4f8 = 0;

    ctx[1] = 0;

    reg_ptr = DAT_0232d4fc/*REG_TM0CNT_H*/;

    *DAT_0232d4fc = 0;

    *DAT_0232d500/*REG_TM0CNT_L*/ = 0;

    *reg_ptr = 0xc1;

    OS_SetIrqFunction(8,DAT_0232d504/*0x0232C011*/);

    OS_EnableIrqMask(8);

    *DAT_0232d508/*0x02356E3C*/ = 0;

  }

  return;

}





/* OSi_ArrangeTimer @ 0x0232C120 */



void OSi_ArrangeTimer(void)



{

  int *piVar1;

  uint uVar2;

  int iVar3;

  uint uVar4;

  undefined4 *puVar5;

  code *pcVar6;

  bool bVar7;

  undefined8 uVar8;

  

  *DAT_0232d610/*REG_TM1CNT_H*/ = 0;

  OS_DisableIrqMask(0x10);

  *(uint *)(LAB_0232d614 + DAT_0232d618) = *(uint *)(LAB_0232d614 + DAT_0232d618) | 0x10;

  uVar8 = OS_GetTick();

  ctx = DAT_0232d61c/*0x02356E4C*//*0x02356E4C*/;

  uVar2 = (uint)((ulonglong)uVar8 >> 0x20);

  puVar5 = (undefined4 *)*DAT_0232d61c;

  if (puVar5 != (undefined4 *)0x0) {

    uVar4 = puVar5[4];

    bVar7 = (uint)puVar5[3] <= (uint)uVar8;

    if (uVar2 <= uVar4 && (uint)bVar7 <= uVar2 - uVar4) {

      OSi_SetTimer(puVar5,(uVar2 - uVar4) - (uint)!bVar7);

      return;

    }

    iVar3 = puVar5[6];

    *DAT_0232d61c = iVar3;

    if (iVar3 == 0) {

      ctx[1] = 0;

    }

    else {

      *(undefined4 *)(iVar3 + 0x14) = 0;

    }

    pcVar6 = (code *)*puVar5;

    if (puVar5[8] == 0 && puVar5[7] == 0) {

      *puVar5 = 0;

    }

    if (pcVar6 != (code *)0x0) {

      (*pcVar6)(puVar5[1]);

    }

    if (puVar5[8] != 0 || puVar5[7] != 0) {

      *puVar5 = pcVar6;

      OSi_InsertAlarm(puVar5,0,0);

    }

    if (*DAT_0232d61c != 0) {

      OSi_SetTimer();

    }

  }

  return;

}





/* OS_CancelAlarm @ 0x0232C1D0 */



void OS_CancelAlarm(int *param_1)



{

  undefined4 uVar1;

  int iVar2;

  

  uVar1 = OS_DisableInterrupts();

  if (*param_1 == 0) {

    OS_RestoreInterrupts();

    return;

  }

  iVar2 = param_1[6];

  if (iVar2 == 0) {

    DAT_0232d67c/*0x02356E4C*//*0x02356E4C*/[1] = param_1[5];

  }

  else {

    *(int *)(iVar2 + 0x14) = param_1[5];

  }

  if (param_1[5] == 0) {

    *DAT_0232d67c = iVar2;

    if (iVar2 != 0) {

      OSi_SetTimer();

    }

  }

  else {

    *(int *)(param_1[5] + 0x18) = iVar2;

  }

  *param_1 = 0;

  param_1[7] = 0;

  param_1[8] = 0;

  OS_RestoreInterrupts(uVar1);

  return;

}





/* OS_SetAlarm @ 0x0232C230 */



void OS_SetAlarm(int *param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5)



{

  undefined4 uVar1;

  longlong lVar2;

  

  if ((param_1 == (int *)0x0) || (*param_1 != 0)) {

    OS_Terminate();

  }

  uVar1 = OS_DisableInterrupts();

  param_1[7] = 0;

  param_1[8] = 0;

  *param_1 = param_4;

  param_1[1] = param_5;

  lVar2 = OS_GetTick();

  lVar2 = lVar2 + CONCAT44(param_3,param_2);

  OSi_InsertAlarm(param_1,(int)lVar2,(int)((ulonglong)lVar2 >> 0x20));

  OS_RestoreInterrupts(uVar1);

  return;

}





/* OSi_InsertAlarm @ 0x0232C280 */



void OSi_InsertAlarm(int param_1,undefined4 param_2,undefined4 param_3)



{

  uint *puVar1;

  longlong lVar2;

  int *piVar3;

  uint uVar4;

  undefined4 uVar5;

  undefined4 uVar6;

  int iVar7;

  longlong lVar8;

  

  lVar2 = CONCAT44(param_3,param_2);

  if (*(int *)(param_1 + 0x20) != 0 || *(int *)(param_1 + 0x1c) != 0) {

    lVar8 = OS_GetTick();

    uVar4 = (uint)((ulonglong)lVar8 >> 0x20);

    puVar1 = (uint *)(param_1 + 0x24);

    lVar2 = *(longlong *)puVar1;

    if (*(uint *)(param_1 + 0x28) <= uVar4 &&

        (uint)((uint)lVar8 <= *puVar1) <= *(uint *)(param_1 + 0x28) - uVar4) {

      uVar5 = *(undefined4 *)(param_1 + 0x1c);

      uVar6 = *(undefined4 *)(param_1 + 0x20);

      lVar8 = _ll_udiv((int)(lVar8 - *(longlong *)puVar1),

                           (int)((ulonglong)(lVar8 - *(longlong *)puVar1) >> 0x20),uVar5,uVar6);

      lVar8 = _ll_mul(uVar5,uVar6,(int)(lVar8 + 1),(int)((ulonglong)(lVar8 + 1) >> 0x20));

      lVar2 = lVar8 + lVar2;

    }

  }

  *(longlong *)(param_1 + 0xc) = lVar2;

  for (ctx = *DAT_0232d7a4/*0x02356E4C*//*0x02356E4C*/; ctx != 0; iVar7 = *(int *)(iVar7 + 0x18)) {

    lVar8 = lVar2 - *(longlong *)(iVar7 + 0xc);

    if (lVar8 < 0) {

      *(undefined4 *)(param_1 + 0x14) = *(undefined4 *)(iVar7 + 0x14);

      *(int *)(iVar7 + 0x14) = param_1;

      *(int *)(param_1 + 0x18) = iVar7;

      if (*(int *)(param_1 + 0x14) == 0) {

        *DAT_0232d7a4 = param_1;

        OSi_SetTimer(param_1,(int)((ulonglong)lVar8 >> 0x20),(int)lVar8);

        return;

      }

      *(int *)(*(int *)(param_1 + 0x14) + 0x18) = param_1;

      return;

    }

  }

  *(undefined4 *)(param_1 + 0x18) = 0;

  piVar3 = DAT_0232d7a4;

  iVar7 = DAT_0232d7a4[1];

  DAT_0232d7a4[1] = param_1;

  *(int *)(param_1 + 0x14) = iVar7;

  if (iVar7 == 0) {

    piVar3[1] = param_1;

    *piVar3 = param_1;

    OSi_SetTimer(param_1);

    return;

  }

  *(int *)(iVar7 + 0x18) = param_1;

  return;

}





/* OS_InitAlarm @ 0x0232C360 */



void OS_InitAlarm(void)



{

  undefined4 *ctx;

  

  if (*DAT_0232d7d8/*0x02356E48*//*0x02356E48*/ == 0) {

    *DAT_0232d7d8 = 1;

    OSi_SetTimerReserved();

    ctx = DAT_0232d7dc/*0x02356E4C*//*0x02356E4C*/;

    *DAT_0232d7dc = 0;

    ctx[1] = 0;

    OS_DisableIrqMask(0x10);

  }

  return;

}





/* OSi_SetTimer @ 0x0232C390 */



void OSi_SetTimer(int param_1)



{

  ushort ctx;

  int iVar2;

  uint uVar3;

  undefined8 uVar4;

  

  uVar4 = OS_GetTick();

  *DAT_0232d838/*REG_TM1CNT_H*/ = 0;

  uVar3 = *(uint *)(param_1 + 0xc) - (uint)uVar4;

  iVar2 = (*(int *)(param_1 + 0x10) - (int)((ulonglong)uVar4 >> 0x20)) -

          (uint)(*(uint *)(param_1 + 0xc) < (uint)uVar4);

  OSi_EnterTimerCallback(1,DAT_0232d83c/*0x0232C0BC*/);

  if (iVar2 < 0) {

    ctx = (ushort)DAT_0232d840;

  }

  else if (iVar2 < (int)(uint)(uVar3 < DAT_0232d844)) {

    ctx = ~(ushort)uVar3;

  }

  else {

    ctx = 0;

  }

  *DAT_0232d848/*REG_TM1CNT_L*/ = ctx;

  *DAT_0232d838 = 0xc1;

  OS_EnableIrqMask(0x10);

  return;

}





/* OS_InitVAlarm @ 0x0232C3FC */



void OS_InitVAlarm(void)



{

  undefined4 *ctx;

  

  if (*DAT_0232d87c/*0x02356E54*//*0x02356E54*/ == 0) {

    *DAT_0232d87c = 1;

    ctx = DAT_0232d880/*0x02356E60*//*0x02356E60*/;

    *DAT_0232d880 = 0;

    ctx[1] = 0;

    OS_DisableIrqMask(4);

    *DAT_0232d884/*0x02356E5C*/ = 0;

    *DAT_0232d888/*0x02356E58*/ = 0;

  }

  return;

}





/* OS_EnableInterrupts @ 0x0232C43C */



longlong OS_EnableInterrupts(void)



{

  char in_NG;

  char in_ZR;

  char in_CY;

  char in_OV;

  byte in_Q;

  

  return (ulonglong)((uint)(byte)(in_NG << 4 | in_ZR << 3 | in_CY << 2 | in_OV << 1 | in_Q) << 0x1b)

         << 0x20;

}





/* OS_DisableInterrupts @ 0x0232C450 */



longlong OS_DisableInterrupts(void)



{

  char in_NG;

  char in_ZR;

  char in_CY;

  char in_OV;

  byte in_Q;

  

  return (ulonglong)

         ((uint)(byte)(in_NG << 4 | in_ZR << 3 | in_CY << 2 | in_OV << 1 | in_Q) << 0x1b | 0x80) <<

         0x20;

}





/* OS_RestoreInterrupts @ 0x0232C464 */



undefined4 OS_RestoreInterrupts(void)



{

  return 0;

}





/* OS_DisableInterrupts_IrqAndFiq @ 0x0232C47C */



longlong OS_DisableInterrupts_IrqAndFiq(void)



{

  char in_NG;

  char in_ZR;

  char in_CY;

  char in_OV;

  byte in_Q;

  

  return (ulonglong)

         ((uint)(byte)(in_NG << 4 | in_ZR << 3 | in_CY << 2 | in_OV << 1 | in_Q) << 0x1b | 0xc0) <<

         0x20;

}





/* OS_RestoreInterrupts_IrqAndFiq @ 0x0232C490 */



undefined4 OS_RestoreInterrupts_IrqAndFiq(void)



{

  return 0;

}





/* OS_GetProcMode @ 0x0232C4A8 */



undefined4 OS_GetProcMode(void)



{

  return 0;

}





/* OS_Halt @ 0x0232C4B4 */



undefined4 OS_Halt(void)



{

  coproc_moveto_Wait_for_interrupt(0);

  return 0;

}





/* OS_SpinWait @ 0x0232C4C0 */



void OS_SpinWait(uint param_1)



{

  bool bVar1;

  

  do {

    bVar1 = 3 < param_1;

    param_1 = param_1 - 4;

  } while (bVar1);

  return;

}





/* OS_Terminate @ 0x0232C4CC */



void OS_Terminate(void)



{

  do {

    OS_DisableInterrupts();

    OS_Halt();

  } while( true );

}





/* CTRDGi_UnlockByProcessor @ 0x0232C4F0 */



void CTRDGi_UnlockByProcessor(undefined4 param_1,int *param_2)



{

  if (*param_2 == 0) {

    OS_UnLockCartridge();

  }

  OS_RestoreInterrupts(param_2[1]);

  return;

}





/* CTRDGi_LockByProcessor @ 0x0232C50C */



void CTRDGi_LockByProcessor(undefined4 param_1,uint *param_2)



{

  undefined4 uVar1;

  uint uVar2;

  int iVar3;

  

  uVar1 = DAT_0232d9a0;

  while( true ) {

    uVar2 = OS_DisableInterrupts();

    param_2[1] = uVar2;

    uVar2 = OS_ReadOwnerOfLockWord(uVar1);

    *param_2 = uVar2 & 0x40;

    if ((*param_2 != 0) || (iVar3 = OS_TryLockCartridge(param_1), iVar3 == 0)) break;

    OS_RestoreInterrupts(param_2[1]);

    SVC_WaitByLoop(1);

  }

  return;

}





/* CTRDGi_RestoreAccessCycle @ 0x0232C554 */



void CTRDGi_RestoreAccessCycle(int *param_1)



{

  ushort *reg_ptr;

  

  reg_ptr = DAT_0232d9cc/*REG_EXMEMCNT*//*REG_EXMEMCNT*/;

  *DAT_0232d9cc = *DAT_0232d9cc & 0xfff3 | (ushort)(*param_1 << 2);

  *puVar1 = *puVar1 & 0xffef | (ushort)(param_1[1] << 4);

  return;

}





/* CTRDGi_ChangeLatestAccessCycle @ 0x0232C580 */



void CTRDGi_ChangeLatestAccessCycle(int *param_1)



{

  ushort *puVar1;

  

  puVar1 = DAT_0232da00/*REG_EXMEMCNT*//*REG_EXMEMCNT*/;

  *param_1 = (int)(*DAT_0232da00 & 0xc) >> 2;

  param_1[1] = (int)(*puVar1 & 0x10) >> 4;

  *puVar1 = *puVar1 & 0xfff3 | 0xc;

  *puVar1 = *puVar1 & 0xffef;

  return;

}





/* CTRDG_IsExisting @ 0x0232C5B4 */



undefined4 CTRDG_IsExisting(void)



{

  undefined4 uVar1;

  undefined1 auStack_18 [8];

  undefined1 auStack_10 [8];

  

  uVar1 = 1;

  if (*DAT_0232daa8 == DAT_0232daac) {

    return 0;

  }

  if ((int)((uint)*(byte *)((int)DAT_0232daa8 + 5) << 0x1e) < 0) {

    return 0;

  }

  CTRDGi_LockByProcessor(*(undefined2 *)(DAT_0232dab0/*0x02356E68*//*0x02356E68*/ + 2),auStack_18);

  CTRDGi_ChangeLatestAccessCycle(auStack_10);

  if (((*(char *)(DAT_0232dab4 + 0xb2) != -0x6a) ||

      (*DAT_0232daa8 == *(ushort *)(DAT_0232dab4 + 0xbe))) &&

     ((*(char *)(DAT_0232dab4 + 0xb2) == -0x6a || (*DAT_0232daa8 == *DAT_0232dab8)))) {

    if ((*(int *)(DAT_0232daa8 + 4) == *(int *)(DAT_0232dab4 + 0xac)) ||

       ((*(byte *)((int)DAT_0232daa8 + 5) & 1) == 0)) goto LAB_0232da8e;

  }

  *(byte *)((int)DAT_0232daa8 + 5) = *(byte *)((int)DAT_0232daa8 + 5) | 2;

  result = 0;

LAB_0232da8e:

  CTRDGi_RestoreAccessCycle(auStack_10);

  CTRDGi_UnlockByProcessor(*(undefined2 *)(DAT_0232dab0 + 2),auStack_18);

  return result;

}





/* CTRDG_IsPulledOut @ 0x0232C66C */



uint CTRDG_IsPulledOut(void)



{

  if (*DAT_0232daf0 == DAT_0232daf4) {

    return 0;

  }

  if (-1 < (int)((uint)*(byte *)((int)DAT_0232daf0 + 5) << 0x1e)) {

    CTRDG_IsExisting();

  }

  return ((uint)*(byte *)((int)DAT_0232daf0 + 5) << 0x1e) >> 0x1f;

}





/* CTRDGi_IsBitIDAtInit @ 0x0232C6A8 */



undefined4 CTRDGi_IsBitIDAtInit(uint param_1)



{

  undefined4 result;

  

  result = 0;

  if (((*DAT_0232db20 != DAT_0232db24) && (*DAT_0232db20 != 0)) &&

     ((~(uint)(byte)*DAT_0232db20 & param_1) != 0)) {

    result = 1;

  }

  return result;

}





/* CTRDG_IsBitID @ 0x0232C6D8 */



undefined4 CTRDG_IsBitID(undefined4 param_1)



{

  int iVar1;

  

  iVar1 = CTRDG_IsExisting();

  if ((iVar1 != 0) && (iVar1 = CTRDGi_IsBitIDAtInit(param_1), iVar1 != 0)) {

    return 1;

  }

  return 0;

}





/* CTRDGi_InitCommon @ 0x0232C700 */



void CTRDGi_InitCommon(void)



{

  undefined2 uVar1;

  undefined4 local_8 [2];

  

  local_8[0] = 0;

  SVC_CpuSet(local_8,DAT_0232db70/*0x02356E68*//*0x02356E68*/,DAT_0232db74/*PAL_0x05000001*/);

  uVar1 = OS_GetLockID();

  *(undefined2 *)(DAT_0232db70 + 2) = uVar1;

  return;

}





/* CTRDG_Init @ 0x0232C728 */



void CTRDG_Init(void)



{

  if (*DAT_0232db94/*0x02356E6C*//*0x02356E6C*/ == 0) {

    *DAT_0232db94 = 1;

    CTRDGi_InitCommon();

  }

  return;

}





/* SVC_WaitByLoop @ 0x0232C74C */



void SVC_WaitByLoop(void)



{

  software_interrupt(3);

  return;

}





/* SVC_WaitVBlankIntr @ 0x0232C756 */



void SVC_WaitVBlankIntr(void)



{

  software_interrupt(5);

  return;

}





/* SVC_CpuSet @ 0x0232C76A */



void SVC_CpuSet(void)



{

  software_interrupt(0xb);

  return;

}





/* SVC_CpuSetFast @ 0x0232C76E */



void SVC_CpuSetFast(void)



{

  software_interrupt(0xc);

  return;

}





/* SVC_GetCRC16 @ 0x0232C776 */



void SVC_GetCRC16(void)



{

  software_interrupt(0xe);

  return;

}





/* SVC_UnpackBits @ 0x0232C77E */



void SVC_UnpackBits(void)



{

  software_interrupt(0x10);

  return;

}





/* SVC_UncompressHuffmanFromDevice @ 0x0232C78A */



void SVC_UncompressHuffmanFromDevice(void)



{

  software_interrupt(0x13);

  return;

}





/* do_autoload @ 0x0232C798 */



void do_autoload(void)



{

  undefined4 *puVar1;

  int *piVar2;

  undefined4 *puVar3;

  undefined4 *puVar4;

  undefined4 *puVar5;

  undefined4 *puVar6;

  int iVar7;

  undefined4 *puVar8;

  

  ctx = DAT_0232dc54/*0x023301F4*//*0x023301F4*/;

  puVar1 = (undefined4 *)*DAT_0232dc54;

  puVar3 = (undefined4 *)DAT_0232dc54[1];

  puVar4 = (undefined4 *)DAT_0232dc54[2];

  do {

    if (puVar1 == puVar3) break;

    i = (undefined4 *)*puVar1;

    piVar2 = puVar1 + 2;

    iVar7 = (int)i + puVar1[1];

    for (; (int)i - iVar7 < 0; i = i + 1) {

      *i = *puVar4;

      puVar4 = puVar4 + 1;

    }

    puVar1 = puVar1 + 3;

    puVar8 = (undefined4 *)((int)i + *piVar2);

    for (; i < puVar8; i = i + 1) {

      *i = 0;

    }

  } while (i == puVar8);

  puVar4 = (undefined4 *)puVar6[4];

  for (puVar6 = (undefined4 *)i[3]; i < puVar4; i = i + 1) {

    *i = 0;

  }

  return;

}





/* init_cp15 @ 0x0232C80C */



uint init_cp15(void)



{

  uint uVar1;

  undefined4 in_cr0;

  undefined4 in_cr1;

  undefined4 in_cr3;

  undefined4 in_cr4;

  undefined4 in_cr5;

  undefined4 in_cr6;

  undefined4 in_cr7;

  undefined4 in_cr9;

  

  uVar1 = coproc_movefrom_Control();

  coproc_moveto_Control(uVar1 & ~DAT_0232dd0c);

  coproc_moveto_Invalidate_Entire_Instruction(0);

  coproc_moveto_Invalidate_Entire_Data_cache(0);

  coproc_moveto_Data_Synchronization(0);

  coprocessor_moveto(0xf,0,0,DAT_0232dd10/*HW_0x04000033*/,in_cr6,in_cr0);

  coprocessor_moveto(0xf,0,0,DAT_0232dd14,in_cr6,in_cr1);

  coprocessor_moveto(0xf,0,0,DAT_0232dd18,in_cr6,in_cr3);

  coprocessor_moveto(0xf,0,0,DAT_0232dd1c/*REG_DMA0SAD*/ | 0x1b,in_cr6,in_cr4);

  coprocessor_moveto(0xf,0,0,DAT_0232dd20,in_cr6,in_cr5);

  coprocessor_moveto(0xf,0,0,DAT_0232dd24,in_cr6,in_cr6);

  coprocessor_moveto(0xf,0,0,DAT_0232dd28,in_cr6,in_cr7);

  coprocessor_moveto(0xf,0,1,0x20,in_cr9,in_cr1);

  coprocessor_moveto(0xf,0,0,DAT_0232dd1c | 10,in_cr9,in_cr1);

  coproc_moveto_Translation_table_base_1(0x42);

  coproc_moveto_Translation_table_base_0(0x42);

  coproc_moveto_Domain_Access_Control(2);

  coprocessor_moveto(0xf,0,3,DAT_0232dd2c,in_cr5,in_cr0);

  coprocessor_moveto(0xf,0,2,DAT_0232dd30,in_cr5,in_cr0);

  uVar1 = coproc_movefrom_Control();

  coproc_moveto_Control(uVar1 | DAT_0232dd34);

  return uVar1 | DAT_0232dd34;

}





/* NitroStartUp @ 0x0232C8E8 */



void NitroStartUp(void)



{

  return;

}





/* memset @ 0x0232C92C */



undefined4 memset(undefined4 param_1)



{

  __fill_mem();

  return param_1;

}





/* __fill_mem @ 0x0232C93C */



void __fill_mem(uint *param_1,byte param_2,uint param_3)



{

  uint uVar1;

  uint *puVar2;

  uint uVar3;

  

  uVar1 = (uint)param_2;

  if (0x1f < param_3) {

    uVar3 = -(int)param_1 & 3;

    if (uVar3 != 0) {

      param_3 = param_3 - uVar3;

      do {

        *(byte *)param_1 = param_2;

        param_1 = (uint *)((int)param_1 + 1);

        uVar3 = uVar3 - 1;

      } while (uVar3 != 0);

    }

    if (uVar1 != 0) {

      uVar1 = uVar1 | uVar1 << 8 | uVar1 << 0x18 | uVar1 << 0x10;

    }

    for (uVar3 = param_3 >> 5; uVar3 != 0; uVar3 = uVar3 - 1) {

      *param_1 = uVar1;

      param_1[1] = uVar1;

      param_1[2] = uVar1;

      param_1[3] = uVar1;

      param_1[4] = uVar1;

      param_1[5] = uVar1;

      param_1[6] = uVar1;

      puVar2 = param_1 + 7;

      param_1 = param_1 + 8;

      *puVar2 = uVar1;

    }

    for (uVar3 = (param_3 & 0x1f) >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {

      *param_1 = uVar1;

      param_1 = param_1 + 1;

    }

    param_3 = param_3 & 3;

  }

  if (param_3 != 0) {

    do {

      *(byte *)param_1 = (byte)uVar1;

      param_1 = (uint *)((int)param_1 + 1);

      param_3 = param_3 - 1;

    } while (param_3 != 0);

  }

  return;

}





/* wcschr @ 0x0232C9C0 */



ushort * wcschr(ushort *param_1,uint param_2)



{

  ushort uVar1;

  

  uVar1 = *param_1;

  while( true ) {

    if (uVar1 == 0) break;

    if (uVar1 == param_2) {

      return param_1;

    }

    uVar1 = param_1[1];

    param_1 = param_1 + 1;

  }

  if (param_2 == 0) {

    return param_1;

  }

  return (ushort *)0x0;

}





/* wcsncmp @ 0x0232C9E4 */



int wcsncmp(ushort *param_1,ushort *param_2,int param_3)



{

  ushort uVar1;

  uint uVar2;

  

  while( true ) {

    if (param_3 == 0) {

      return 0;

    }

    uVar1 = *param_2;

    param_2 = param_2 + 1;

    uVar2 = (uint)*param_1;

    param_1 = param_1 + 1;

    if (uVar2 != uVar1) break;

    if (uVar2 == 0) {

      return 0;

    }

    param_3 = param_3 + -1;

  }

  return uVar2 - uVar1;

}





/* wcsncpy @ 0x0232CA3C */



void wcsncpy(short *param_1,short *param_2,int param_3)



{

  short sVar1;

  short *psVar2;

  

  while( true ) {

    if (param_3 == 0) {

      return;

    }

    sVar1 = *param_2;

    param_2 = param_2 + 1;

    *param_1 = sVar1;

    psVar2 = param_1 + 1;

    if (*param_1 == 0) break;

    param_3 = param_3 + -1;

    param_1 = psVar2;

  }

  param_3 = param_3 + -1;

  if (param_3 == 0) {

    return;

  }

  do {

    *psVar2 = 0;

    psVar2 = psVar2 + 1;

    param_3 = param_3 + -1;

  } while (param_3 != 0);

  return;

}





/* wcscpy @ 0x0232CA74 */



void wcscpy(short *param_1,short *param_2)



{

  short sVar1;

  

  do {

    sVar1 = *param_2;

    param_2 = param_2 + 1;

    *param_1 = sVar1;

    sVar1 = *param_1;

    param_1 = param_1 + 1;

  } while (sVar1 != 0);

  return;

}





/* _ll_udiv @ 0x0232CAA4 */



/* WARNING: Removing unreachable block (ram,0x0232e09c) */

/* WARNING: Removing unreachable block (ram,0x0232e0a0) */

/* WARNING: Removing unreachable block (ram,0x0232e0a4) */

/* WARNING: Removing unreachable block (ram,0x0232e0a8) */

/* WARNING: Removing unreachable block (ram,0x0232e0d4) */

/* WARNING: Removing unreachable block (ram,0x0232df2c) */



ulonglong _ll_udiv(uint param_1,uint param_2,uint param_3,uint param_4)



{

  uint uVar1;

  uint uVar2;

  uint uVar3;

  uint uVar4;

  uint uVar5;

  uint uVar6;

  int iVar7;

  int iVar8;

  int iVar9;

  bool bVar10;

  bool bVar11;

  

  if (param_4 == 0 && param_3 == 0) {

    return CONCAT44(param_2,param_1);

  }

  if (param_2 == 0 && param_4 == 0) {

    uVar3 = _u32_div_not_0_f(param_1,param_3);

    return (ulonglong)uVar3;

  }

  if (param_2 == 0 && param_1 == 0) {

    return 0;

  }

  iVar7 = 1;

  iVar8 = 0;

  if (-1 < (int)param_4) {

    do {

      iVar7 = iVar8;

      bVar10 = CARRY4(param_3,param_3);

      param_3 = param_3 * 2;

      param_4 = param_4 * 2 + (uint)bVar10;

      iVar8 = iVar7 + 1;

    } while (-1 < (int)param_4);

    iVar7 = iVar7 + 2;

  }

  for (; (-1 < (int)param_2 && (iVar7 != 1)); iVar7 = iVar7 + -1) {

    bVar10 = CARRY4(param_1,param_1);

    param_1 = param_1 * 2;

    param_2 = param_2 * 2 + (uint)bVar10;

  }

  iVar8 = 0;

  uVar3 = 0;

  iVar9 = 0;

  while( true ) {

    uVar4 = param_1 - param_3;

    uVar5 = param_2 - (param_4 + (param_3 > param_1));

    iVar9 = iVar9 * 2 + (uint)CARRY4(uVar3,uVar3);

    for (iVar8 = iVar8 - (uint)(param_2 <= param_4 &&

                               (uint)(param_3 <= param_1) <= param_2 - param_4); uVar3 = uVar3 * 2,

        iVar8 < 0;

        iVar8 = iVar8 * 2 + (uint)(bVar10 || CARRY4(uVar2,(uint)bVar11)) +

                (uint)(CARRY4(uVar6,param_4) || CARRY4(uVar6 + param_4,(uint)CARRY4(uVar1,param_3)))

        ) {

      iVar7 = iVar7 + -1;

      if (iVar7 == 0) goto LAB_0232e08c;

      bVar11 = CARRY4(uVar4,uVar4);

      uVar1 = uVar4 * 2;

      uVar2 = uVar5 * 2;

      bVar10 = CARRY4(uVar5,uVar5);

      uVar6 = uVar5 * 2 + (uint)bVar11;

      uVar4 = uVar1 + param_3;

      uVar5 = uVar6 + param_4 + (uint)CARRY4(uVar1,param_3);

      iVar9 = iVar9 * 2 + (uint)CARRY4(uVar3,uVar3);

    }

    uVar3 = uVar3 | 1;

    iVar7 = iVar7 + -1;

    if (iVar7 == 0) break;

    param_1 = uVar4 * 2;

    param_2 = uVar5 * 2 + (uint)CARRY4(uVar4,uVar4);

    iVar8 = iVar8 * 2 + (uint)(CARRY4(uVar5,uVar5) || CARRY4(uVar5 * 2,(uint)CARRY4(uVar4,uVar4)));

  }

LAB_0232e08c:

  return CONCAT44(iVar9,uVar3);

}





/* _ll_mul @ 0x0232CCAC */



undefined8 _ll_mul(uint param_1,int param_2,uint param_3,int param_4)



{

  return CONCAT44(param_3 * param_2 +

                  param_1 * param_4 + (int)((ulonglong)param_3 * (ulonglong)param_1 >> 0x20),

                  (int)((ulonglong)param_3 * (ulonglong)param_1));

}





/* _s32_div_f @ 0x0232CCCC */



undefined8 _s32_div_f(uint param_1,uint param_2)



{

  uint uVar1;

  uint uVar2;

  bool bVar3;

  bool bVar4;

  undefined8 uVar5;

  

  uVar2 = (param_1 ^ param_2) & 0x80000000;

  bVar3 = (int)param_1 < 0;

  if (bVar3) {

    param_1 = -param_1;

    uVar2 = uVar2 + 1;

  }

  bVar4 = param_2 != 0;

  if ((int)param_2 < 0) {

    param_2 = -param_2;

  }

  uVar1 = param_1;

  if (bVar4) {

    if (param_2 <= param_1) {

      uVar1 = 0x1c;

      uVar2 = param_1 >> 4;

      if ((int)param_2 <= (int)(param_1 >> 0x10)) {

        uVar1 = 0xc;

        uVar2 = param_1 >> 0x14;

      }

      if ((int)param_2 <= (int)(uVar2 >> 4)) {

        uVar1 = uVar1 - 8;

        uVar2 = uVar2 >> 8;

      }

      if ((int)param_2 <= (int)uVar2) {

        uVar1 = uVar1 - 4;

        uVar2 = uVar2 >> 4;

      }

                    /* WARNING: Could not recover jumptable at 0x0232e188. Too many branches */

                    /* WARNING: Treating indirect jump as call */

      uVar5 = (*(code *)(&LAB_0232e190 + uVar1 * 0xc))

                        ((param_1 << (uVar1 & 0xff)) * 2,-param_2,uVar1 * 3,uVar2);

      return uVar5;

    }

    uVar1 = 0;

    param_2 = param_1;

  }

  if ((uVar2 & 0x80000000) != 0) {

    uVar1 = -uVar1;

  }

  if (bVar3) {

    param_2 = -param_2;

  }

  return CONCAT44(param_2,uVar1);

}





/* _u32_div_f @ 0x0232CED8 */



void _u32_div_f(uint param_1,uint param_2)



{

  uint uVar1;

  uint uVar2;

  

  if (param_2 == 0) {

    return;

  }

  if (param_2 <= param_1) {

    uVar1 = 0x1c;

    uVar2 = param_1 >> 4;

    if ((int)param_2 <= (int)(param_1 >> 0x10)) {

      uVar1 = 0xc;

      uVar2 = param_1 >> 0x14;

    }

    if ((int)param_2 <= (int)(uVar2 >> 4)) {

      uVar1 = uVar1 - 8;

      uVar2 = uVar2 >> 8;

    }

    if ((int)param_2 <= (int)uVar2) {

      uVar1 = uVar1 - 4;

      uVar2 = uVar2 >> 4;

    }

                    /* WARNING: Could not recover jumptable at 0x0232e37c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

    (*(code *)(&LAB_0232e384 + uVar1 * 0xc))

              ((param_1 << (uVar1 & 0xff)) * 2,-param_2,uVar1 * 3,uVar2);

    return;

  }

  return;

}





/* _u32_div_not_0_f @ 0x0232CEE0 */



void _u32_div_not_0_f(uint param_1,uint param_2)



{

  uint uVar1;

  uint uVar2;

  

  if (param_2 <= param_1) {

    uVar1 = 0x1c;

    uVar2 = param_1 >> 4;

    if ((int)param_2 <= (int)(param_1 >> 0x10)) {

      uVar1 = 0xc;

      uVar2 = param_1 >> 0x14;

    }

    if ((int)param_2 <= (int)(uVar2 >> 4)) {

      uVar1 = uVar1 - 8;

      uVar2 = uVar2 >> 8;

    }

    if ((int)param_2 <= (int)uVar2) {

      uVar1 = uVar1 - 4;

      uVar2 = uVar2 >> 4;

    }

                    /* WARNING: Could not recover jumptable at 0x0232e37c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

    (*(code *)(&LAB_0232e384 + uVar1 * 0xc))

              ((param_1 << (uVar1 & 0xff)) * 2,-param_2,uVar1 * 3,uVar2);

    return;

  }

  return;

}





/* _fp_init @ 0x0232D0BC */



void _fp_init(void)



{

  undefined4 *puVar1;

  int iVar2;

  

  puVar1 = (undefined4 *)__rt_fp_status_addr();

  *puVar1 = 0;

  iVar2 = __rt_fp_env_addr();

  *(undefined4 *)(iVar2 + 4) = 0;

  *(undefined4 *)(iVar2 + 8) = 0;

  *(undefined4 *)(iVar2 + 0xc) = 0;

  *(undefined4 *)(iVar2 + 0x10) = 0;

  *(undefined4 *)(iVar2 + 0x14) = 0;

  return;

}





/* __clear @ 0x0232D164 */



void __clear(undefined1 *param_1,int param_2)



{

  if (param_1 != (undefined1 *)0x0) {

    for (; param_2 != 0; param_2 = param_2 + -1) {

      *param_1 = 0;

      param_1 = param_1 + 1;

    }

  }

  return;

}





/* __call_static_initializers @ 0x0232D17C */



void __call_static_initializers(void)



{

  undefined4 *ctx;

  

  for (ctx = DAT_0232e5e8/*0x02330308*/; (ctx != (undefined4 *)0x0 && ((code *)*ctx != (code *)0x0));

      ctx = ctx + 1) {

    (*(code *)*ctx)();

  }

  return;

}





/* __rt_fp_status_addr @ 0x0232D19C */



undefined4 __rt_fp_status_addr(void)



{

  return DAT_0232e5f0/*0x02356E70*/;

}





/* __rt_fp_env_addr @ 0x0232D1A4 */



undefined4 __rt_fp_env_addr(void)



{

  return DAT_0232e5f8/*0x02356E74*/;

}





/* MTX_Scale22_ @ 0x0232D1AC */



undefined4 * MTX_Scale22_(undefined4 *param_1,undefined4 param_2,undefined4 param_3)



{

  *param_1 = param_2;

  param_1[3] = param_3;

  param_1[1] = 0;

  param_1[2] = 0;

  return param_1 + 3;

}





/* MTX_Rot22_ @ 0x0232D1B8 */



void MTX_Rot22_(undefined4 *param_1,int param_2,undefined4 param_3)



{

  *param_1 = param_3;

  param_1[1] = param_2;

  param_1[2] = -param_2;

  param_1[3] = param_3;

  return;

}





/* MTX_Concat22 @ 0x0232D1C4 */



void MTX_Concat22(int *param_1,uint *param_2,uint *param_3)



{

  int iVar1;

  int iVar2;

  uint *puVar3;

  longlong lVar4;

  longlong lVar5;

  uint local_28;

  uint local_24;

  uint local_20;

  uint local_1c;

  

  puVar3 = param_3;

  if (param_3 == param_2) {

    puVar3 = &local_28;

  }

  iVar1 = *param_1;

  iVar2 = param_1[1];

  lVar4 = _ll_mul(iVar1,iVar1 >> 0x1f,*param_2,(int)*param_2 >> 0x1f);

  lVar5 = _ll_mul(iVar2,iVar2 >> 0x1f,param_2[2],(int)param_2[2] >> 0x1f);

  *puVar3 = (uint)(lVar4 + lVar5) >> 0xc | (int)((ulonglong)(lVar4 + lVar5) >> 0x20) * 0x100000;

  lVar4 = _ll_mul(iVar1,iVar1 >> 0x1f,param_2[1],(int)param_2[1] >> 0x1f);

  lVar5 = _ll_mul(iVar2,iVar2 >> 0x1f,param_2[3],(int)param_2[3] >> 0x1f);

  puVar3[1] = (uint)(lVar4 + lVar5) >> 0xc | (int)((ulonglong)(lVar4 + lVar5) >> 0x20) * 0x100000;

  iVar1 = param_1[3];

  iVar2 = param_1[2];

  lVar4 = _ll_mul(iVar2,iVar2 >> 0x1f,*param_2,(int)*param_2 >> 0x1f);

  lVar5 = _ll_mul(iVar1,iVar1 >> 0x1f,param_2[2],(int)param_2[2] >> 0x1f);

  puVar3[2] = (uint)(lVar4 + lVar5) >> 0xc | (int)((ulonglong)(lVar4 + lVar5) >> 0x20) * 0x100000;

  lVar4 = _ll_mul(iVar2,iVar2 >> 0x1f,param_2[1],(int)param_2[1] >> 0x1f);

  lVar5 = _ll_mul(iVar1,iVar1 >> 0x1f,param_2[3],(int)param_2[3] >> 0x1f);

  puVar3[3] = (uint)(lVar4 + lVar5) >> 0xc | (int)((ulonglong)(lVar4 + lVar5) >> 0x20) * 0x100000;

  if (puVar3 == &local_28) {

    *param_3 = local_28;

    param_3[1] = local_24;

    param_3[2] = local_20;

    param_3[3] = local_1c;

  }

  return;

}





/* FX_DivS32 @ 0x0232D2C0 */



undefined4 FX_DivS32(undefined4 param_1,undefined4 param_2)



{

  ushort *reg_ptr;

  undefined4 *puVar2;

  

  reg_ptr = DAT_0232e738/*REG_DIVCNT*//*REG_DIVCNT*/;

  *DAT_0232e738 = 0;

  *DAT_0232e73c/*REG_DIV_NUMER*/ = param_1;

  reg_ptr = DAT_0232e740/*REG_DIV_DENOM*/;

  *DAT_0232e740 = param_2;

  reg_ptr[1] = 0;

  do {

  } while ((*puVar1 & DAT_0232e744) != 0);

  return *DAT_0232e748/*REG_DIV_RESULT*/;

}





/* FX_InvAsync @ 0x0232D2FC */



void FX_InvAsync(undefined4 param_1)



{

  undefined4 uVar1;

  undefined4 *reg_ptr;

  

  *DAT_0232e764/*REG_DIVCNT*/ = 1;

  reg_ptr = DAT_0232e76c/*REG_DIV_NUMER*/;

  uVar1 = DAT_0232e768;

  *DAT_0232e76c = 0;

  reg_ptr[1] = uVar1;

  reg_ptr = DAT_0232e770/*REG_DIV_DENOM*/;

  *DAT_0232e770 = param_1;

  reg_ptr[1] = 0;

  return;

}





/* FX_GetDivResult @ 0x0232D324 */



uint FX_GetDivResult(void)



{

  do {

  } while ((*DAT_0232e798/*REG_DIVCNT*/ & DAT_0232e79c) != 0);

  return *DAT_0232e7a0/*REG_DIV_RESULT*/ + DAT_0232e7a4 >> 0x14 |

         (DAT_0232e7a0[1] + (uint)CARRY4(*DAT_0232e7a0,DAT_0232e7a4)) * 0x1000;

}





/* FX_Inv @ 0x0232D358 */



void FX_Inv(void)



{

  FX_InvAsync();

  FX_GetDivResult();

  return;

}





/* FX_MulFunc @ 0x0232D36C */



uint FX_MulFunc(int param_1,int param_2)



{

  longlong lVar1;

  

  lVar1 = (longlong)param_1 * (longlong)param_2 + 0x800;

  return (uint)lVar1 >> 0xc | (int)((ulonglong)lVar1 >> 0x20) * 0x100000;

}





/* GXx_SetMasterBrightness_ @ 0x0232D388 */



void GXx_SetMasterBrightness_(ushort *param_1,int param_2)



{

  if (param_2 == 0) {

    *param_1 = 0;

    return;

  }

  if (0 < param_2) {

    *param_1 = (ushort)param_2 | (ushort)DAT_0232e7f8;

    return;

  }

  *param_1 = -(ushort)param_2 | (ushort)DAT_0232e7fc;

  return;

}





/* GXS_SetGraphicsMode @ 0x0232D3B0 */



void GXS_SetGraphicsMode(uint param_1)



{

  *DAT_0232e810/*REG_SUB_DISPCNT*//*REG_SUB_DISPCNT*/ = *DAT_0232e810 & 0xfffffff8 | param_1;

  return;

}





/* GX_SetGraphicsMode @ 0x0232D3C4 */



void GX_SetGraphicsMode(ushort param_1,uint param_2,int param_3)



{

  uint uVar1;

  

  uVar1 = *DAT_0232e850/*REG_DISPCNT*//*REG_DISPCNT*/;

  *DAT_0232e854/*0x02356E8C*//*0x02356E8C*/ = param_1;

  if (*LAB_0232e858 == 0) {

    param_1 = 0;

  }

  *DAT_0232e850 = param_3 << 3 | param_2 | uVar1 & DAT_0232e85c | (uint)param_1 << 0x10;

  if (*DAT_0232e854 == 0) {

    *LAB_0232e858 = 0;

  }

  return;

}





/* GX_DispOn @ 0x0232D410 */



void GX_DispOn(void)



{

  *DAT_0232e88c/*0x023307C8*/ = 1;

  if (*DAT_0232e890/*0x02356E8C*//*0x02356E8C*/ != 0) {

    *DAT_0232e894/*REG_DISPCNT*//*REG_DISPCNT*/ = *DAT_0232e894 & DAT_0232e898 | (uint)*DAT_0232e890 << 0x10;

    return;

  }

  *DAT_0232e894 = *DAT_0232e894 | DAT_0232e89c;

  return;

}





/* GX_DispOff @ 0x0232D450 */



void GX_DispOff(void)



{

  uint *reg_ptr;

  uint uVar2;

  

  reg_ptr = DAT_0232e8c0/*REG_DISPCNT*//*REG_DISPCNT*/;

  uVar2 = *DAT_0232e8c0;

  *DAT_0232e8c4/*0x023307C8*/ = 0;

  *DAT_0232e8cc/*0x02356E8C*/ = (ushort)(uVar2 >> 0x10) & (ushort)((uint)DAT_0232e8c8 >> 0x10);

  *puVar1 = uVar2 & DAT_0232e8d0;

  return;

}





/* GX_VBlankIntr @ 0x0232D484 */



ushort GX_VBlankIntr(int param_1)



{

  ushort uVar1;

  

  uVar1 = *DAT_0232e8f4/*REG_DISPSTAT*//*REG_DISPSTAT*/;

  if (param_1 == 0) {

    *DAT_0232e8f4 = *DAT_0232e8f4 & 0xfff7;

  }

  else {

    *DAT_0232e8f4 = *DAT_0232e8f4 | 8;

  }

  return uVar1 & 8;

}





/* GX_Init @ 0x0232D4A8 */



void GX_Init(void)



{

  undefined2 uVar1;

  ushort *reg_ptr;

  

  reg_ptr = DAT_0232e970/*REG_POWCNT1*//*REG_POWCNT1*/;

  *DAT_0232e970 = *DAT_0232e970 | (ushort)DAT_0232e974;

  *puVar2 = *puVar2 & (ushort)DAT_0232e978 | (ushort)DAT_0232e97c;

  *puVar2 = *puVar2 | 1;

  GX_InitGXState();

  *DAT_0232e980/*REG_DISPSTAT*/ = 0;

  *DAT_0232e984/*REG_DISPCNT*/ = 0;

  MIi_CpuClear32(0,DAT_0232e988/*REG_BG0CNT*/,0x60);

  *DAT_0232e98c/*REG_MASTER_BRIGHT*/ = 0;

  MIi_CpuClear32(0,DAT_0232e990/*REG_SUB_DISPCNT*/,0x70);

  uVar1 = (undefined2)DAT_0232e994;

  *DAT_0232e998/*REG_BG2PA*/ = uVar1;

  *DAT_0232e99c/*HW_0x04000026*/ = uVar1;

  *DAT_0232e9a0/*HW_0x04000030*/ = uVar1;

  *DAT_0232e9a4/*HW_0x04000036*/ = uVar1;

  *DAT_0232e9a8/*HW_0x04001020*/ = ctx;

  *DAT_0232e9ac/*HW_0x04001026*/ = ctx;

  *DAT_0232e9b0/*HW_0x04001030*/ = ctx;

  *DAT_0232e9b4/*HW_0x04001036*/ = ctx;

  return;

}





/* GX_Init_part_70 @ 0x0232D518 */



void GX_Init_part_70(void)



{

  return;

}





/* GX_InitGXState @ 0x0232D568 */



void GX_InitGXState(void)



{

  undefined2 *ctx;

  

  ctx = DAT_0232e9ec/*0x02356E90*//*0x02356E90*/;

  *DAT_0232e9ec = 0;

  puVar1[1] = 0;

  puVar1[2] = 0;

  puVar1[3] = 0;

  puVar1[4] = 0;

  puVar1[5] = 0;

  puVar1[6] = 0;

  puVar1[7] = 0;

  puVar1[8] = 0;

  puVar1[9] = 0;

  puVar1[10] = 0;

  puVar1[0xb] = 0;

  puVar1[0xc] = 0;

  *DAT_0232e9f0/*REG_VRAMCNT_A*/ = 0;

  *DAT_0232e9f4/*REG_VRAMCNT_E*/ = 0;

  *DAT_0232e9f8/*REG_VRAMCNT_F*/ = 0;

  *DAT_0232e9fc/*REG_VRAMCNT_G*/ = 0;

  *DAT_0232ea00/*REG_VRAMCNT_H*/ = 0;

  return;

}





/* GX_DisableBankForSubOBJ @ 0x0232D5B4 */



void GX_DisableBankForSubOBJ(void)



{

                    /* WARNING: Could not recover jumptable at 0x0232ea08. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232ea10/*0x0232D615*/)(DAT_0232ea0c/*0x02356EA4*/);

  return;

}





/* GX_DisableBankForSubBG @ 0x0232D5C4 */



void GX_DisableBankForSubBG(void)



{

                    /* WARNING: Could not recover jumptable at 0x0232ea18. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232ea20/*0x0232D615*/)(DAT_0232ea1c/*0x02356EA2*/);

  return;

}





/* GX_DisableBankForSubBG_part_4 @ 0x0232D5C8 */



void GX_DisableBankForSubBG_part_4(void)



{

  code *UNRECOVERED_JUMPTABLE;

  

                    /* WARNING: Could not recover jumptable at 0x0232ea18. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* GX_DisableBankForLCDC @ 0x0232D5D4 */



void GX_DisableBankForLCDC(void)



{

                    /* WARNING: Could not recover jumptable at 0x0232ea28. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232ea30/*0x0232D615*/)(DAT_0232ea2c/*0x02356E90*/);

  return;

}





/* GX_DisableBankForARM7 @ 0x0232D5E4 */



void GX_DisableBankForARM7(void)



{

                    /* WARNING: Could not recover jumptable at 0x0232ea38. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232ea40/*0x0232D615*/)(DAT_0232ea3c/*0x02356E96*/);

  return;

}





/* GX_DisableBankForOBJ @ 0x0232D5F4 */



void GX_DisableBankForOBJ(void)



{

                    /* WARNING: Could not recover jumptable at 0x0232ea48. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232ea50/*0x0232D615*/)(DAT_0232ea4c/*0x02356E94*/);

  return;

}





/* GX_DisableBankForBG @ 0x0232D604 */



void GX_DisableBankForBG(void)



{

                    /* WARNING: Could not recover jumptable at 0x0232ea58. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232ea60/*0x0232D615*/)(DAT_0232ea5c/*0x02356E92*/);

  return;

}





/* GX_DisableBankForBG_part_4 @ 0x0232D608 */



void GX_DisableBankForBG_part_4(void)



{

  code *UNRECOVERED_JUMPTABLE;

  

                    /* WARNING: Could not recover jumptable at 0x0232ea58. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* GX_SetBankForLCDC @ 0x0232D6D4 */



void GX_SetBankForLCDC(ushort param_1)



{

  *DAT_0232eb30/*0x02356E90*//*0x02356E90*/ = *DAT_0232eb30 | param_1;

                    /* WARNING: Could not recover jumptable at 0x0232eb2e. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232eb34/*0x0232D6E9*/)();

  return;

}





/* GX_VRAMCNT_SetLCDC_ @ 0x0232D6E8 */



void GX_VRAMCNT_SetLCDC_(uint param_1)



{

  if ((param_1 & 1) != 0) {

    *DAT_0232ebc8/*REG_VRAMCNT_A*/ = 0x80;

  }

  if ((param_1 & 2) != 0) {

    *DAT_0232ebcc/*REG_VRAMCNT_B*/ = 0x80;

  }

  if ((param_1 & 4) != 0) {

    *DAT_0232ebd0/*REG_VRAMCNT_C*/ = 0x80;

  }

  if ((param_1 & 8) != 0) {

    *DAT_0232ebd4/*REG_VRAMCNT_D*/ = 0x80;

  }

  if ((param_1 & 0x10) != 0) {

    *DAT_0232ebd8/*REG_VRAMCNT_E*/ = 0x80;

  }

  if ((param_1 & 0x20) != 0) {

    *DAT_0232ebdc/*REG_VRAMCNT_F*/ = 0x80;

  }

  if ((param_1 & 0x40) != 0) {

    *DAT_0232ebe0/*REG_VRAMCNT_G*/ = 0x80;

  }

  if ((param_1 & 0x80) != 0) {

    *DAT_0232ebe4/*REG_VRAMCNT_H*/ = 0x80;

  }

  if ((param_1 & DAT_0232ebe8) != 0) {

    *DAT_0232ebec/*REG_VRAMCNT_I*/ = 0x80;

  }

  return;

}





/* G2S_GetBG1CharPtr @ 0x0232D7A0 */



int G2S_GetBG1CharPtr(void)



{

  return ((int)(*DAT_0232ec04/*REG_SUB_BG1CNT*/ & 0x3c) >> 2) * 0x4000 + DAT_0232ec08/*VRAM_OBJ_SUB*/;

}





/* G2_GetBG1CharPtr @ 0x0232D7BC */



int G2_GetBG1CharPtr(void)



{

  return ((int)(*DAT_0232ec2c/*REG_BG1CNT*/ & 0x3c) >> 2) * 0x4000 +

         ((*DAT_0232ec30/*REG_DISPCNT*/ & DAT_0232ec34/*OAM_MAIN*/) >> 0x18) * 0x10000 + DAT_0232ec38/*VRAM_A*/;

}





/* G2S_GetBG0CharPtr @ 0x0232D7EC */



int G2S_GetBG0CharPtr(void)



{

  return ((int)(*DAT_0232ec50/*REG_SUB_BG0CNT*/ & 0x3c) >> 2) * 0x4000 + DAT_0232ec54/*VRAM_OBJ_SUB*/;

}





/* G2_GetBG0CharPtr @ 0x0232D808 */



int G2_GetBG0CharPtr(void)



{

  return ((int)(*DAT_0232ec78/*REG_BG0CNT*/ & 0x3c) >> 2) * 0x4000 +

         ((*DAT_0232ec7c/*REG_DISPCNT*/ & DAT_0232ec80/*OAM_MAIN*/) >> 0x18) * 0x10000 + DAT_0232ec84/*VRAM_A*/;

}





/* G2S_GetBG1ScrPtr @ 0x0232D838 */



int G2S_GetBG1ScrPtr(void)



{

  return ((int)(*DAT_0232ec9c/*REG_SUB_BG1CNT*/ & DAT_0232eca0) >> 8) * 0x800 + DAT_0232eca4/*VRAM_OBJ_SUB*/;

}





/* G2_GetBG1ScrPtr @ 0x0232D858 */



int G2_GetBG1ScrPtr(void)



{

  return ((int)(*DAT_0232ecc8/*REG_BG1CNT*/ & DAT_0232eccc) >> 8) * 0x800 +

         ((*DAT_0232ecd0/*REG_DISPCNT*/ & DAT_0232ecd4) >> 0x1b) * 0x10000 + DAT_0232ecd8/*VRAM_A*/;

}





/* G2S_GetBG0ScrPtr @ 0x0232D88C */



int G2S_GetBG0ScrPtr(void)



{

  return ((int)(*DAT_0232ecf0/*REG_SUB_BG0CNT*/ & DAT_0232ecf4) >> 8) * 0x800 + DAT_0232ecf8/*VRAM_OBJ_SUB*/;

}





/* G2_GetBG0ScrPtr @ 0x0232D8AC */



int G2_GetBG0ScrPtr(void)



{

  return ((int)(*DAT_0232ed1c/*REG_BG0CNT*/ & DAT_0232ed20) >> 8) * 0x800 +

         ((*DAT_0232ed24/*REG_DISPCNT*/ & DAT_0232ed28) >> 0x1b) * 0x10000 + DAT_0232ed2c/*VRAM_A*/;

}





/* G2x_SetBlendBrightness_ @ 0x0232D8E0 */



void G2x_SetBlendBrightness_(ushort *param_1,ushort param_2,int param_3)



{

  if (param_3 < 0) {

    *param_1 = param_2 | 0xc0;

    param_1[2] = -(ushort)param_3;

    return;

  }

  *param_1 = param_2 | 0x80;

  param_1[2] = (ushort)param_3;

  return;

}





/* G2x_SetBlendAlpha_ @ 0x0232D8FC */



void G2x_SetBlendAlpha_(uint *param_1,uint param_2,int param_3,uint param_4,int param_5)



{

  *param_1 = param_2 | 0x40 | param_3 << 8 | (param_4 | param_5 << 8) << 0x10;

  return;

}





/* GXS_LoadBG3Char @ 0x0232D91C */



void GXS_LoadBG3Char(undefined4 param_1,int param_2,undefined4 param_3)



{

  int iVar1;

  

  iVar1 = G2S_GetBG3CharPtr();

  MI_DmaCopy32(*DAT_0232ed90/*0x023307CC*/,param_1,iVar1 + param_2,param_3);

  return;

}





/* GX_LoadBG3Char @ 0x0232D944 */



void GX_LoadBG3Char(undefined4 param_1,int param_2,undefined4 param_3)



{

  int iVar1;

  

  iVar1 = G2_GetBG3CharPtr();

  MI_DmaCopy32(*DAT_0232edb8/*0x023307CC*/,param_1,iVar1 + param_2,param_3);

  return;

}





/* GXS_LoadBG2Char @ 0x0232D96C */



void GXS_LoadBG2Char(undefined4 param_1,int param_2,undefined4 param_3)



{

  int iVar1;

  

  iVar1 = G2S_GetBG2CharPtr();

  MI_DmaCopy32(*DAT_0232ede0/*0x023307CC*/,param_1,iVar1 + param_2,param_3);

  return;

}





/* GX_LoadBG2Char @ 0x0232D994 */



void GX_LoadBG2Char(undefined4 param_1,int param_2,undefined4 param_3)



{

  int iVar1;

  

  iVar1 = G2_GetBG2CharPtr();

  MI_DmaCopy32(*DAT_0232ee08/*0x023307CC*/,param_1,iVar1 + param_2,param_3);

  return;

}





/* GXS_LoadBG1Char @ 0x0232D9BC */



void GXS_LoadBG1Char(undefined4 param_1,int param_2,undefined4 param_3)



{

  int iVar1;

  

  iVar1 = G2S_GetBG1CharPtr();

  MI_DmaCopy32(*DAT_0232ee30/*0x023307CC*/,param_1,iVar1 + param_2,param_3);

  return;

}





/* GX_LoadBG1Char @ 0x0232D9E4 */



void GX_LoadBG1Char(undefined4 param_1,int param_2,undefined4 param_3)



{

  int iVar1;

  

  iVar1 = G2_GetBG1CharPtr();

  MI_DmaCopy32(*DAT_0232ee58/*0x023307CC*/,param_1,iVar1 + param_2,param_3);

  return;

}





/* GXS_LoadBG0Char @ 0x0232DA0C */



void GXS_LoadBG0Char(undefined4 param_1,int param_2,undefined4 param_3)



{

  int iVar1;

  

  iVar1 = G2S_GetBG0CharPtr();

  MI_DmaCopy32(*DAT_0232ee80/*0x023307CC*/,param_1,iVar1 + param_2,param_3);

  return;

}





/* GX_LoadBG0Char @ 0x0232DA34 */



void GX_LoadBG0Char(undefined4 param_1,int param_2,undefined4 param_3)



{

  int iVar1;

  

  iVar1 = G2_GetBG0CharPtr();

  MI_DmaCopy32(*DAT_0232eea8/*0x023307CC*/,param_1,iVar1 + param_2,param_3);

  return;

}





/* GXS_LoadBG3Scr @ 0x0232DA5C */



void GXS_LoadBG3Scr(undefined4 param_1,int param_2,undefined4 param_3)



{

  int iVar1;

  

  iVar1 = G2S_GetBG3ScrPtr();

  MI_DmaCopy16(*DAT_0232eed0/*0x023307CC*/,param_1,iVar1 + param_2,param_3);

  return;

}





/* GX_LoadBG3Scr @ 0x0232DA84 */



void GX_LoadBG3Scr(undefined4 param_1,int param_2,undefined4 param_3)



{

  int iVar1;

  

  iVar1 = G2_GetBG3ScrPtr();

  MI_DmaCopy16(*DAT_0232eef8/*0x023307CC*/,param_1,iVar1 + param_2,param_3);

  return;

}





/* GXS_LoadBG2Scr @ 0x0232DAAC */



void GXS_LoadBG2Scr(undefined4 param_1,int param_2,undefined4 param_3)



{

  int iVar1;

  

  iVar1 = G2S_GetBG2ScrPtr();

  MI_DmaCopy16(*DAT_0232ef20/*0x023307CC*/,param_1,iVar1 + param_2,param_3);

  return;

}





/* GX_LoadBG2Scr @ 0x0232DAD4 */



void GX_LoadBG2Scr(undefined4 param_1,int param_2,undefined4 param_3)



{

  int iVar1;

  

  iVar1 = G2_GetBG2ScrPtr();

  MI_DmaCopy16(*DAT_0232ef48/*0x023307CC*/,param_1,iVar1 + param_2,param_3);

  return;

}





/* GXS_LoadBG1Scr @ 0x0232DAFC */



void GXS_LoadBG1Scr(undefined4 param_1,int param_2,undefined4 param_3)



{

  int iVar1;

  

  iVar1 = G2S_GetBG1ScrPtr();

  MI_DmaCopy16(*DAT_0232ef70/*0x023307CC*/,param_1,iVar1 + param_2,param_3);

  return;

}





/* GX_LoadBG1Scr @ 0x0232DB24 */



void GX_LoadBG1Scr(undefined4 param_1,int param_2,undefined4 param_3)



{

  int iVar1;

  

  iVar1 = G2_GetBG1ScrPtr();

  MI_DmaCopy16(*DAT_0232ef98/*0x023307CC*/,param_1,iVar1 + param_2,param_3);

  return;

}





/* GXS_LoadBG0Scr @ 0x0232DB4C */



void GXS_LoadBG0Scr(undefined4 param_1,int param_2,undefined4 param_3)



{

  int iVar1;

  

  iVar1 = G2S_GetBG0ScrPtr();

  MI_DmaCopy16(*DAT_0232efc0/*0x023307CC*/,param_1,iVar1 + param_2,param_3);

  return;

}





/* GX_LoadBG0Scr @ 0x0232DB74 */



void GX_LoadBG0Scr(undefined4 param_1,int param_2,undefined4 param_3)



{

  int iVar1;

  

  iVar1 = G2_GetBG0ScrPtr();

  MI_DmaCopy16(*DAT_0232efe8/*0x023307CC*/,param_1,iVar1 + param_2,param_3);

  return;

}





/* GXS_LoadOBJ @ 0x0232DB9C */



void GXS_LoadOBJ(undefined4 param_1,int param_2,undefined4 param_3)



{

  MI_DmaCopy32(*DAT_0232f00c/*0x023307CC*/,param_1,param_2 + DAT_0232f010/*VRAM_D*/,param_3);

  return;

}





/* GX_LoadOBJ @ 0x0232DBC4 */



void GX_LoadOBJ(undefined4 param_1,int param_2,undefined4 param_3)



{

  MI_DmaCopy32(*DAT_0232f034/*0x023307CC*/,param_1,param_2 + DAT_0232f038/*VRAM_C*/,param_3);

  return;

}





/* GXS_LoadOAM @ 0x0232DBEC */



void GXS_LoadOAM(undefined4 param_1,int param_2,undefined4 param_3)



{

  MI_DmaCopy32(*DAT_0232f05c/*0x023307CC*/,param_1,param_2 + DAT_0232f060/*OAM_SUB*/,param_3);

  return;

}





/* GX_LoadOAM @ 0x0232DC14 */



void GX_LoadOAM(undefined4 param_1,int param_2,undefined4 param_3)



{

  MI_DmaCopy32(*DAT_0232f084/*0x023307CC*/,param_1,param_2 + DAT_0232f088/*OAM_MAIN*/,param_3);

  return;

}





/* GXS_LoadOBJPltt @ 0x0232DC3C */



void GXS_LoadOBJPltt(undefined4 param_1,int param_2,undefined4 param_3)



{

  MI_DmaCopy16(*DAT_0232f0ac/*0x023307CC*/,param_1,param_2 + DAT_0232f0b0/*OBJ_PAL_SUB*/,param_3);

  return;

}





/* GX_LoadOBJPltt @ 0x0232DC64 */



void GX_LoadOBJPltt(undefined4 param_1,int param_2,undefined4 param_3)



{

  MI_DmaCopy16(*DAT_0232f0d4/*0x023307CC*/,param_1,param_2 + DAT_0232f0d8/*OBJ_PAL_MAIN*/,param_3);

  return;

}





/* GXS_LoadBGPltt @ 0x0232DC8C */



void GXS_LoadBGPltt(undefined4 param_1,int param_2,undefined4 param_3)



{

  MI_DmaCopy16(*DAT_0232f0fc/*0x023307CC*/,param_1,param_2 + DAT_0232f100/*BG_PAL_SUB*/,param_3);

  return;

}





/* GX_LoadBGPltt @ 0x0232DCB4 */



void GX_LoadBGPltt(undefined4 param_1,int param_2,undefined4 param_3)



{

  MI_DmaCopy16(*DAT_0232f124/*0x023307CC*/,param_1,param_2 + DAT_0232f128/*BG_PAL_MAIN*/,param_3);

  return;

}





/* MI_SetWramBank @ 0x0232DCDC */



void MI_SetWramBank(undefined1 param_1)



{

  *DAT_0232f134/*HW_0x04000247*/ = param_1;

  return;

}





/* MI_StopDma @ 0x0232DCE8 */



void MI_StopDma(int param_1)



{

  undefined4 uVar1;

  ushort *reg_ptr;

  

  uVar1 = OS_DisableInterrupts();

  reg_ptr = (ushort *)((param_1 * 6 + 5) * 2 + DAT_0232f16c/*REG_DMA0SAD*/);

  *puVar2 = *puVar2 & (ushort)DAT_0232f170;

  *puVar2 = *puVar2 & (ushort)DAT_0232f174;

  OS_RestoreInterrupts(uVar1,*puVar2);

  return;

}





/* MI_DmaCopy16 @ 0x0232DD28 */



void MI_DmaCopy16(int param_1,undefined4 param_2,undefined4 param_3,int param_4)



{

  uint uVar1;

  uint *puVar2;

  

  uVar1 = DAT_0232f1b4;

  if (param_4 != 0) {

    puVar2 = (uint *)((param_1 * 3 + 2) * 4 + DAT_0232f1b0/*REG_DMA0SAD*/);

    do {

    } while ((*puVar2 & DAT_0232f1b4) != 0);

    func_0x01ff972c();

    do {

    } while ((*puVar2 & uVar1) != 0);

  }

  return;

}





/* MI_DmaCopy32 @ 0x0232DD68 */



void MI_DmaCopy32(int param_1,undefined4 param_2,undefined4 param_3,int param_4)



{

  uint *puVar1;

  

  if (param_4 != 0) {

    puVar1 = (uint *)((param_1 * 3 + 2) * 4 + DAT_0232f1f0/*REG_DMA0SAD*/);

    do {

    } while ((*puVar1 & DAT_0232f1f4) != 0);

    func_0x01ff972c();

    do {

    } while ((*puVar1 & DAT_0232f1f4) != 0);

  }

  return;

}





/* MIi_CpuClear16 @ 0x0232DDAC */



void MIi_CpuClear16(undefined2 param_1,int param_2,int param_3)



{

  int iVar1;

  

  for (iVar1 = 0; iVar1 < param_3; iVar1 = iVar1 + 2) {

    *(undefined2 *)(param_2 + iVar1) = param_1;

  }

  return;

}





/* MIi_CpuCopy16 @ 0x0232DDC4 */



void MIi_CpuCopy16(int param_1,int param_2,int param_3)



{

  int iVar1;

  

  for (iVar1 = 0; iVar1 < param_3; iVar1 = iVar1 + 2) {

    *(undefined2 *)(param_2 + iVar1) = *(undefined2 *)(param_1 + iVar1);

  }

  return;

}





/* MIi_CpuClear32 @ 0x0232DDE0 */



void MIi_CpuClear32(undefined4 param_1,undefined4 *param_2,int param_3)



{

  param_3 = (int)param_2 + param_3;

  for (; (int)param_2 < param_3; param_2 = param_2 + 1) {

    *param_2 = param_1;

  }

  return;

}





/* MIi_CpuCopy32 @ 0x0232DDF4 */



void MIi_CpuCopy32(undefined4 *param_1,undefined4 *param_2,int param_3)



{

  undefined4 uVar1;

  

  param_3 = (int)param_2 + param_3;

  for (; (int)param_2 < param_3; param_2 = param_2 + 1) {

    uVar1 = *param_1;

    param_1 = param_1 + 1;

    *param_2 = uVar1;

  }

  return;

}





/* MIi_CpuClearFast @ 0x0232DE0C */



void MIi_CpuClearFast(undefined4 param_1,undefined4 *param_2,uint param_3)



{

  int iVar1;

  int iVar2;

  

  iVar1 = (int)param_2 + param_3;

  iVar2 = (int)param_2 + (param_3 & 0xffffffe0);

  for (; (int)param_2 < iVar2; param_2 = param_2 + 8) {

    *param_2 = param_1;

    param_2[1] = param_1;

    param_2[2] = param_1;

    param_2[3] = param_1;

    param_2[4] = param_1;

    param_2[5] = param_1;

    param_2[6] = param_1;

    param_2[7] = param_1;

  }

  for (; (int)param_2 < iVar1; param_2 = param_2 + 1) {

    *param_2 = param_1;

  }

  return;

}





/* MIi_CpuCopyFast @ 0x0232DE58 */



void MIi_CpuCopyFast(undefined4 *param_1,undefined4 *param_2,uint param_3)



{

  undefined4 uVar1;

  undefined4 uVar2;

  undefined4 uVar3;

  undefined4 uVar4;

  undefined4 uVar5;

  undefined4 uVar6;

  undefined4 uVar7;

  undefined4 uVar8;

  int iVar9;

  int iVar10;

  

  iVar9 = (int)param_2 + param_3;

  iVar10 = (int)param_2 + (param_3 & 0xffffffe0);

  for (; (int)param_2 < iVar10; param_2 = param_2 + 8) {

    uVar1 = *param_1;

    uVar2 = param_1[1];

    uVar3 = param_1[2];

    uVar4 = param_1[3];

    uVar5 = param_1[4];

    uVar6 = param_1[5];

    uVar7 = param_1[6];

    uVar8 = param_1[7];

    param_1 = param_1 + 8;

    *param_2 = uVar1;

    param_2[1] = uVar2;

    param_2[2] = uVar3;

    param_2[3] = uVar4;

    param_2[4] = uVar5;

    param_2[5] = uVar6;

    param_2[6] = uVar7;

    param_2[7] = uVar8;

  }

  for (; (int)param_2 < iVar9; param_2 = param_2 + 1) {

    uVar1 = *param_1;

    param_1 = param_1 + 1;

    *param_2 = uVar1;

  }

  return;

}





/* MI_CpuFill8 @ 0x0232DE90 */



void MI_CpuFill8(int param_1,undefined1 param_2,int param_3)



{

  int i;

  

  for (i = 0; i < param_3; i = i + 1) {

    *(undefined1 *)(param_1 + i) = param_2;

  }

  return;

}





/* MI_SwapWord @ 0x0232DEC4 */



undefined4 MI_SwapWord(undefined4 param_1,undefined4 *param_2)



{

  undefined4 uVar1;

  

  uVar1 = *param_2;

  *param_2 = param_1;

  return uVar1;

}





/* SND_Init @ 0x0232DECC */



void SND_Init(void)



{

  if (*DAT_0232f33c/*0x02356EAC*//*0x02356EAC*/ == 0) {

    *DAT_0232f33c = 1;

    SND_CommandInit();

    SND_AlarmInit();

  }

  return;

}





/* PushCommand_impl @ 0x0232DEF0 */



void PushCommand_impl(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,

                 undefined4 param_5)



{

  int iVar1;

  

  iVar1 = SND_AllocCommand(1);

  if (iVar1 != 0) {

    *(undefined4 *)(iVar1 + 4) = param_1;

    *(undefined4 *)(iVar1 + 8) = param_2;

    *(undefined4 *)(iVar1 + 0xc) = param_3;

    *(undefined4 *)(iVar1 + 0x10) = param_4;

    *(undefined4 *)(iVar1 + 0x14) = param_5;

    SND_PushCommand();

  }

  return;

}





/* SNDi_SetSurroundDecay @ 0x0232DF20 */



void SNDi_SetSurroundDecay(undefined4 param_1)



{

  PushCommand_impl(0x13,param_1,0,0,0);

  return;

}





/* SNDi_SetTrackParam @ 0x0232DF38 */



void SNDi_SetTrackParam(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,int param_5)



{

  PushCommand_impl(4,param_5 << 0x18 | param_1,param_2,param_3,param_4);

  return;

}





/* SNDi_SetPlayerParam @ 0x0232DF5C */



void SNDi_SetPlayerParam(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)



{

  PushCommand_impl(3,param_1,param_2,param_3,param_4);

  return;

}





/* SND_SetOutputSelector @ 0x0232DF7C */



void SND_SetOutputSelector(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)



{

  PushCommand_impl(0x15,param_1,param_2,param_3,param_4);

  return;

}





/* SND_SetupChannelPcm @ 0x0232DF9C */



void SND_SetupChannelPcm(uint param_1,int param_2,undefined4 param_3,int param_4,uint param_5,uint param_6,

                 int param_7,int param_8,int param_9,int param_10)



{

  code *UNRECOVERED_JUMPTABLE;

  

  PushCommand_impl(0xb,param_9 << 0x10 | param_1,param_3,param_6 | param_7 << 0x18 | param_8 << 0x16,

               param_5 | param_10 << 0x10 | param_4 << 0x1a | param_2 << 0x18);

                    /* WARNING: Could not recover jumptable at 0x0232f424. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*UNRECOVERED_JUMPTABLE)();

  return;

}





/* SND_SetChannelVolume @ 0x0232DFD8 */



void SND_SetChannelVolume(undefined4 param_1,undefined4 param_2,undefined4 param_3)



{

  PushCommand_impl(0x11,param_1,param_2,param_3,0);

  return;

}





/* SND_UnlockChannel @ 0x0232DFF8 */



void SND_UnlockChannel(undefined4 param_1,undefined4 param_2)



{

  PushCommand_impl(0x17,param_1,param_2,0,0);

  return;

}





/* SND_LockChannel @ 0x0232E014 */



void SND_LockChannel(undefined4 param_1,undefined4 param_2)



{

  PushCommand_impl(0x16,param_1,param_2,0,0);

  return;

}





/* SND_SetupAlarm @ 0x0232E030 */



void SND_SetupAlarm(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,

                 undefined4 param_5)



{

  undefined4 uVar1;

  

  uVar1 = SNDi_SetAlarmHandler(param_1,param_4,param_5);

  PushCommand_impl(0xf,param_1,param_2,param_3,uVar1);

  return;

}





/* SND_SetupCapture @ 0x0232E058 */



void SND_SetupCapture(int param_1,int param_2,undefined4 param_3,undefined4 param_4,int param_5,

                 int param_6,int param_7)



{

  PushCommand_impl(0xe,param_3,param_4,

               param_7 << 0x1b |

               param_6 << 0x1c | param_5 << 0x1d | param_1 << 0x1f | param_2 << 0x1e,0);

  return;

}





/* SND_StopTimer @ 0x0232E094 */



void SND_StopTimer(undefined4 param_1,undefined4 param_2,uint param_3,undefined4 param_4)



{

  uint uVar1;

  int i;

  

  i = 0;

  for (uVar1 = param_3; (i < 8 && (uVar1 != 0)); uVar1 = uVar1 >> 1) {

    if ((uVar1 & 1) != 0) {

      SNDi_IncAlarmId(i);

    }

    i = i + 1;

  }

  PushCommand_impl(10,param_1,param_2,param_3,param_4);

  return;

}





/* SND_StartTimer @ 0x0232E0DC */



void SND_StartTimer(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)



{

  PushCommand_impl(9,param_1,param_2,param_3,param_4);

  return;

}





/* SND_SetTrackModDepth @ 0x0232E0FC */



void SND_SetTrackModDepth(undefined4 param_1,undefined4 param_2,undefined4 param_3)



{

  SNDi_SetTrackParam(param_1,param_2,0x1a,param_3,1);

  return;

}





/* SND_SetTrackPitch @ 0x0232E114 */



void SND_SetTrackPitch(undefined4 param_1,undefined4 param_2,undefined4 param_3)



{

  SNDi_SetTrackParam(param_1,param_2,0xc,param_3,2);

  return;

}





/* SND_SetPlayerChannelPriority @ 0x0232E12C */



void SND_SetPlayerChannelPriority(undefined4 param_1,undefined4 param_2)



{

  SNDi_SetPlayerParam(param_1,4,param_2,1);

  return;

}





/* SND_SetPlayerVolume @ 0x0232E140 */



void SND_SetPlayerVolume(undefined4 param_1,undefined4 param_2)



{

  SNDi_SetPlayerParam(param_1,6,param_2,2);

  return;

}





/* SND_StopSeq @ 0x0232E154 */



void SND_StopSeq(undefined4 param_1)



{

  PushCommand_impl(1,param_1,0,0,0);

  return;

}





/* SND_StartSeq @ 0x0232E16C */



void SND_StartSeq(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)



{

  PushCommand_impl(0,param_1,param_2,param_3,param_4);

  return;

}





/* AllocCommand @ 0x0232E18C */



int * AllocCommand(void)



{

  int *ctx;

  int iVar2;

  

  ctx = (int *)*DAT_0232f5f8/*0x02356EB0*//*0x02356EB0*/;

  if (ctx == (int *)0x0) {

    return (int *)0x0;

  }

  iVar2 = *ctx;

  *DAT_0232f5f8 = iVar2;

  if (iVar2 == 0) {

    *DAT_0232f5fc/*0x02356EC0*/ = 0;

  }

  return piVar1;

}





/* RequestCommandProc @ 0x0232E1B0 */



void RequestCommandProc(void)



{

  int iVar1;

  

  do {

    iVar1 = PXI_SendWordByFifo(7,0,0);

  } while (iVar1 < 0);

  return;

}





/* InitPXI @ 0x0232E1D0 */



void InitPXI(void)



{

  int iVar1;

  

  PXI_SetFifoRecvCallback(7,DAT_0232f65c/*0x0232E211*/);

  iVar1 = OS_IsRunOnEmulator();

  if (iVar1 == 0) {

    iVar1 = PXI_IsCallbackReady(7,1);

    while (iVar1 == 0) {

      OS_SpinWait(100);

      iVar1 = PXI_IsCallbackReady(7,1);

    }

  }

  return;

}





/* PxiFifoCallback @ 0x0232E210 */



void PxiFifoCallback(undefined4 param_1,undefined4 param_2)



{

  undefined4 uVar1;

  

  uVar1 = OS_DisableInterrupts();

  SNDi_CallAlarmHandler(param_2);

  OS_RestoreInterrupts(uVar1);

  return;

}





/* SND_CountWaitingCommand @ 0x0232E230 */



int SND_CountWaitingCommand(void)



{

  int iVar1;

  int iVar2;

  

  iVar1 = SND_CountFreeCommand();

  iVar2 = SND_CountReservedCommand();

  return (DAT_0232f698 - iVar1) - iVar2;

}





/* SND_CountReservedCommand @ 0x0232E24C */



int SND_CountReservedCommand(void)



{

  int iVar1;

  int *ctx;

  

  i = 0;

  for (ctx = (int *)*DAT_0232f6b0/*0x02356EB8*/; ctx != (int *)0x0; ctx = (int *)*ctx) {

    i = i + 1;

  }

  return i;

}





/* SND_CountFreeCommand @ 0x0232E264 */



int SND_CountFreeCommand(void)



{

  int i;

  int *ctx;

  

  i = 0;

  for (ctx = (int *)*DAT_0232f6c8/*0x02356EB0*/; ctx != (int *)0x0; ctx = (int *)*ctx) {

    i = i + 1;

  }

  return i;

}





/* SND_IsFinishedCommandTag @ 0x0232E27C */



undefined4 SND_IsFinishedCommandTag(uint param_1)



{

  uint ctx;

  

  ctx = *DAT_0232f6f4/*0x02356EB4*/;

  if (param_1 <= ctx) {

    if (ctx - param_1 < DAT_0232f6f8) {

      return 1;

    }

    return 0;

  }

  if (DAT_0232f6f8 <= param_1 - ctx) {

    return 1;

  }

  return 0;

}





/* SND_GetCurrentCommandTag @ 0x0232E2AC */



undefined4 SND_GetCurrentCommandTag(void)



{

  if (*DAT_0232f710/*0x02356EB8*/ == 0) {

    return *DAT_0232f714/*0x02356EB4*/;

  }

  return *DAT_0232f718/*0x02356ED0*/;

}





/* SND_WaitForCommandProc @ 0x0232E2CC */



void SND_WaitForCommandProc(undefined4 param_1)



{

  int iVar1;

  

  iVar1 = SND_IsFinishedCommandTag();

  if (iVar1 == 0) {

    do {

      iVar1 = SND_RecvCommandReply(0);

    } while (iVar1 != 0);

    iVar1 = SND_IsFinishedCommandTag(param_1);

    if (iVar1 == 0) {

      RequestCommandProc();

      iVar1 = SND_IsFinishedCommandTag(param_1);

      while (iVar1 == 0) {

        SND_RecvCommandReply(1);

        iVar1 = SND_IsFinishedCommandTag(param_1);

      }

    }

  }

  return;

}





/* SND_FlushCommand @ 0x0232E318 */



undefined4 SND_FlushCommand(int param_1)



{

  int *piVar1;

  int iVar2;

  

  if (*DAT_0232f810/*0x02356EB8*//*0x02356EB8*/ == 0) {

    return 1;

  }

  if (7 < *DAT_0232f814/*0x02356ECC*//*0x02356ECC*/) {

    if (param_1 == 0) {

      return 0;

    }

    do {

      SND_RecvCommandReply(1);

    } while (7 < *DAT_0232f814);

  }

  DC_FlushRange(DAT_0232f818/*0x02357180*/,DAT_0232f81c);

  iVar2 = PXI_SendWordByFifo(7,*DAT_0232f810,0);

  if (iVar2 < 0) {

    if (param_1 == 0) {

      return 0;

    }

    do {

      iVar2 = PXI_SendWordByFifo(7,*DAT_0232f810,0);

    } while (iVar2 < 0);

  }

  ctx = DAT_0232f820/*0x02356EC8*//*0x02356EC8*/;

  iVar2 = *DAT_0232f820;

  *(int *)(DAT_0232f824/*0x02356ED4*/ + iVar2 * 4) = *DAT_0232f810;

  iVar2 = iVar2 + 1;

  *ctx = iVar2;

  if (8 < iVar2) {

    *ctx = 0;

  }

  *DAT_0232f810 = 0;

  *DAT_0232f828/*0x02356EBC*/ = 0;

  *DAT_0232f814 = *DAT_0232f814 + 1;

  *DAT_0232f82c/*0x02356ED0*//*0x02356ED0*/ = *DAT_0232f82c + 1;

  return 1;

}





/* SND_PushCommand @ 0x0232E3E0 */



void SND_PushCommand(undefined4 *param_1)



{

  undefined4 *puVar1;

  

  pctx = DAT_0232f84c/*0x02356EBC*//*0x02356EBC*/;

  if ((undefined4 *)*DAT_0232f84c == (undefined4 *)0x0) {

    *DAT_0232f850/*0x02356EB8*/ = param_1;

    *puVar1 = param_1;

  }

  else {

    *(undefined4 *)*DAT_0232f84c = param_1;

    *puVar1 = param_1;

  }

  *param_1 = 0;

  return;

}





/* SND_AllocCommand @ 0x0232E404 */



int SND_AllocCommand(int param_1)



{

  int iVar1;

  

  iVar1 = OS_IsRunOnEmulator();

  if (iVar1 != 0) {

    return 0;

  }

  iVar1 = AllocCommand();

  if (iVar1 == 0) {

    if (param_1 == 0) {

      return 0;

    }

    iVar1 = SND_CountWaitingCommand();

    if (iVar1 < 1) {

      SND_FlushCommand(1);

    }

    else {

      do {

        iVar1 = SND_RecvCommandReply(0);

      } while (iVar1 != 0);

      iVar1 = AllocCommand();

      if (iVar1 != 0) {

        return iVar1;

      }

    }

    RequestCommandProc();

    do {

      SND_RecvCommandReply(1);

      iVar1 = AllocCommand();

    } while (iVar1 == 0);

  }

  return iVar1;

}





/* SND_RecvCommandReply @ 0x0232E470 */



int * SND_RecvCommandReply(int param_1)



{

  int iVar1;

  int *piVar2;

  int *ctx;

  

  if (param_1 == 0) {

    iVar1 = SNDi_GetFinishedCommandTag();

    if (*DAT_0232f938/*0x02356EB4*//*0x02356EB4*/ == iVar1) {

      return (int *)0x0;

    }

  }

  else {

    do {

      iVar1 = SNDi_GetFinishedCommandTag();

    } while (*DAT_0232f938 == iVar1);

  }

  ctx = DAT_0232f93c/*0x02356EC4*//*0x02356EC4*/;

  piVar2 = *(int **)(DAT_0232f940/*0x02356ED4*/ + *DAT_0232f93c * 4);

  iVar1 = *DAT_0232f93c + 1;

  *DAT_0232f93c = iVar1;

  if (8 < iVar1) {

    *piVar3 = 0;

  }

  iVar1 = *piVar2;

  piVar3 = piVar2;

  while (iVar1 != 0) {

    piVar3 = (int *)*piVar3;

    iVar1 = *piVar3;

  }

  if ((undefined4 *)*DAT_0232f944/*0x02356EC0*//*0x02356EC0*/ == (undefined4 *)0x0) {

    *DAT_0232f948/*0x02356EB0*/ = piVar2;

  }

  else {

    *(undefined4 *)*DAT_0232f944 = piVar2;

  }

  *DAT_0232f944 = piVar3;

  *DAT_0232f94c/*0x02356ECC*//*0x02356ECC*/ = *DAT_0232f94c + -1;

  *DAT_0232f938 = *DAT_0232f938 + 1;

  return piVar2;

}





/* SND_CommandInit @ 0x0232E500 */



void SND_CommandInit(void)



{

  int *ctx;

  int *piVar2;

  int i;

  

  InitPXI();

  ctx = DAT_0232f9cc/*0x02357180*//*0x02357180*/;

  *DAT_0232f9d0/*0x02356EB0*/ = (int)DAT_0232f9cc;

  i = 0;

  piVar2 = ctx;

  do {

    i = i + 1;

    *piVar2 = (int)(ctx + i * 6);

    piVar2 = piVar2 + 6;

  } while (i < 0xff);

  *(undefined4 *)(DAT_0232f9d4/*0x02358900*/ + 0x68) = 0;

  *DAT_0232f9dc/*0x02356EC0*/ = DAT_0232f9d8/*0x02358968*/;

  *DAT_0232f9e0/*0x02356EB8*/ = 0;

  *DAT_0232f9e4/*0x02356EBC*/ = 0;

  *DAT_0232f9e8/*0x02356ECC*/ = 0;

  *DAT_0232f9ec/*0x02356EC4*/ = 0;

  *DAT_0232f9f0/*0x02356EC8*/ = 0;

  *DAT_0232f9f4/*0x02356ED0*/ = 1;

  *DAT_0232f9f8/*0x02356EB4*/ = 0;

  *DAT_0232fa00/*0x023589E0*//*0x023589E0*/ = DAT_0232f9fc/*0x02356F00*/;

  SNDi_InitSharedWork();

  iVar3 = SND_AllocCommand(1);

  if (iVar3 != 0) {

    *(undefined4 *)(iVar3 + 4) = 0x19;

    *(undefined4 *)(iVar3 + 8) = *DAT_0232fa00;

    SND_PushCommand();

    SND_FlushCommand(1);

  }

  return;

}





/* SNDi_CallAlarmHandler @ 0x0232E5B4 */



void SNDi_CallAlarmHandler(uint param_1)



{

  undefined4 *puVar1;

  

  puVar1 = (undefined4 *)(DAT_0232fa30/*0x02358980*/ + (param_1 & 0xff) * 0xc);

  if ((((int)param_1 >> 8 & 0xffU) == (uint)*(byte *)(puVar1 + 2)) &&

     ((code *)*puVar1 != (code *)0x0)) {

    (*(code *)*puVar1)(puVar1[1]);

  }

  return;

}





/* SNDi_SetAlarmHandler @ 0x0232E5E4 */



undefined1 SNDi_SetAlarmHandler(int param_1,undefined4 param_2,undefined4 param_3)



{

  int iVar1;

  

  iVar1 = DAT_0232fa58/*0x02358980*//*0x02358980*/ + param_1 * 0xc;

  *(undefined4 *)(DAT_0232fa58 + param_1 * 0xc) = param_2;

  *(undefined4 *)(iVar1 + 4) = param_3;

  *(char *)(iVar1 + 8) = *(char *)(iVar1 + 8) + '\x01';

  return *(undefined1 *)(iVar1 + 8);

}





/* SNDi_IncAlarmId @ 0x0232E60C */



void SNDi_IncAlarmId(int param_1)



{

  char *pcVar1;

  

  pcVar1 = (char *)(DAT_0232fa70/*0x02358980*/ + param_1 * 0xc + 8);

  *pcVar1 = *pcVar1 + '\x01';

  return;

}





/* SND_AlarmInit @ 0x0232E624 */



void SND_AlarmInit(void)



{

  undefined4 *ctx;

  int i;

  

  i = 0;

  ctx = DAT_0232fa8c/*0x02358980*/;

  do {

    *ctx = 0;

    ctx[1] = 0;

    *(undefined1 *)(ctx + 2) = 0;

    ctx = ctx + 3;

    i = i + 1;

  } while (i < 8);

  return;

}





/* SNDi_InitSharedWork @ 0x0232E640 */



void SNDi_InitSharedWork(undefined4 *param_1)



{

  int iVar1;

  undefined4 *puVar2;

  undefined4 *puVar3;

  int iVar4;

  int iVar5;

  

  iVar5 = 0;

  param_1[1] = 0;

  *(undefined2 *)(param_1 + 2) = 0;

  *(undefined2 *)((int)param_1 + 10) = 0;

  *param_1 = 0;

  puVar3 = param_1;

  do {

    puVar3[0x10] = 0;

    i = 0;

    puVar2 = puVar3;

    do {

      *(undefined2 *)(puVar2 + 8) = 0xffff;

      iVar1 = DAT_0232fad8;

      puVar2 = (undefined4 *)((int)puVar2 + 2);

      i = i + 1;

    } while (i < 0x10);

    puVar3 = puVar3 + 9;

    j = j + 1;

  } while (j < 0x10);

  j = 0;

  puVar3 = param_1;

  do {

    *(undefined2 *)((int)puVar3 + iVar1) = 0xffff;

    puVar3 = (undefined4 *)((int)puVar3 + 2);

    iVar5 = iVar5 + 1;

  } while (iVar5 < 0x10);

  DC_FlushRange(param_1,DAT_0232fadc);

  return;

}





/* SNDi_GetFinishedCommandTag @ 0x0232E690 */



undefined4 SNDi_GetFinishedCommandTag(void)



{

  DC_InvalidateRange(*DAT_0232fafc/*0x023589E0*//*0x023589E0*/,DAT_0232fb00);

  return *(undefined4 *)*DAT_0232fafc;

}





/* SND_GetChannelStatus @ 0x0232E6B4 */



undefined2 SND_GetChannelStatus(void)



{

  DC_InvalidateRange(*DAT_0232fb20/*0x023589E0*//*0x023589E0*/,DAT_0232fb24);

  return *(undefined2 *)(*DAT_0232fb20 + 8);

}





/* SND_GetPlayerStatus @ 0x0232E6D8 */



undefined4 SND_GetPlayerStatus(void)



{

  DC_InvalidateRange(*DAT_0232fb44/*0x023589E0*//*0x023589E0*/,DAT_0232fb48);

  return *(undefined4 *)(*DAT_0232fb44 + 4);

}





/* SND_AssignWaveArc @ 0x0232E6FC */



void SND_AssignWaveArc(int param_1,int param_2,int param_3)



{

  int iVar1;

  int iVar2;

  undefined4 uVar3;

  int iVar4;

  int iVar5;

  int iVar6;

  

  iVar5 = param_2 * 8;

  iVar4 = param_1 + iVar5;

  iVar2 = *(int *)(iVar4 + 0x18);

  if (iVar2 != 0) {

    if (param_3 == iVar2) {

      return;

    }

    iVar6 = param_1 + 0x18 + iVar5;

    iVar1 = *(int *)(iVar2 + 0x18);

    if (iVar6 == *(int *)(iVar2 + 0x18)) {

      *(undefined4 *)(iVar2 + 0x18) = *(undefined4 *)(iVar4 + 0x1c);

      DC_StoreRange(*(undefined4 *)(iVar4 + 0x18),0x3c);

    }

    else {

      do {

        iVar2 = iVar1;

        if (iVar2 == 0) break;

        iVar1 = *(int *)(iVar2 + 4);

      } while (iVar6 != *(int *)(iVar2 + 4));

      *(undefined4 *)(iVar2 + 4) = *(undefined4 *)(param_1 + iVar5 + 0x1c);

      DC_StoreRange(iVar2,8);

    }

  }

  uVar3 = *(undefined4 *)(param_3 + 0x18);

  param_2 = param_2 * 8;

  *(int *)(param_3 + 0x18) = param_1 + 0x18 + param_2;

  *(undefined4 *)(param_1 + param_2 + 0x1c) = uVar3;

  *(int *)(param_1 + 0x18 + param_2) = param_3;

  DC_StoreRange(param_1,0x3c);

  DC_StoreRange(param_3,0x3c);

  return;

}





/* PXI_Init @ 0x0232E778 */



void PXI_Init(void)



{

                    /* WARNING: Could not recover jumptable at 0x0232fbca. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0232fbcc/*0x0232E969*/)();

  return;

}





/* PXIi_HandlerRecvFifoNotEmpty @ 0x0232E780 */



void PXIi_HandlerRecvFifoNotEmpty(void)



{

  ushort *reg_ptr;

  int iVar2;

  uint uVar3;

  code *pcVar4;

  undefined4 local_18;

  

  reg_ptr = DAT_0232fc8c/*REG_IPCFIFOCNT*/;

  while( true ) {

    if ((*puVar1 & DAT_0232fc90) == 0) {

      OS_DisableInterrupts();

      if ((*puVar1 & DAT_0232fc98) == 0) {

        local_18 = *DAT_0232fc9c/*HW_0x04100000*/;

        OS_RestoreInterrupts();

        iVar2 = 0;

      }

      else {

        OS_RestoreInterrupts();

        iVar2 = -4;

      }

    }

    else {

      *puVar1 = *puVar1 | (ushort)DAT_0232fc94;

      iVar2 = -3;

    }

    if (iVar2 == -4) break;

    if (iVar2 != -3) {

      uVar3 = local_18 & 0x1f;

      if (uVar3 != 0) {

        pcVar4 = *(code **)(DAT_0232fca0/*0x023589E8*/ + uVar3 * 4);

        if (pcVar4 == (code *)0x0) {

          if (-1 < (int)(local_18 << 0x1a)) {

            local_18 = local_18 | 0x20;

            if ((*puVar1 & DAT_0232fc90) == 0) {

              OS_DisableInterrupts();

              if ((*puVar1 & 2) == 0) {

                *DAT_0232fca4/*REG_IPCFIFOSEND*/ = local_18;

                OS_RestoreInterrupts();

              }

              else {

                OS_RestoreInterrupts();

              }

            }

            else {

              *puVar1 = *puVar1 | (ushort)DAT_0232fc94;

            }

          }

        }

        else {

          (*pcVar4)(uVar3,local_18 >> 6,(local_18 << 0x1a) >> 0x1f);

        }

      }

    }

  }

  return;

}





/* PXI_SendWordByFifo @ 0x0232E858 */



undefined4 PXI_SendWordByFifo(uint param_1,uint param_2,uint param_3)



{

  param_2 = param_2 & DAT_0232fd28;

  if ((*DAT_0232fd2c/*REG_IPCFIFOCNT*//*REG_IPCFIFOCNT*/ & DAT_0232fd30) != 0) {

    *DAT_0232fd2c = *DAT_0232fd2c | (ushort)DAT_0232fd34;

    return 0xffffffff;

  }

  OS_DisableInterrupts();

  if ((*DAT_0232fd2c & 2) != 0) {

    OS_RestoreInterrupts();

    return 0xfffffffe;

  }

  *DAT_0232fd38/*REG_IPCFIFOSEND*/ = param_1 & 0x1f | (param_3 & 1) << 5 | param_2 << 6;

  OS_RestoreInterrupts();

  return 0;

}





/* PXI_IsCallbackReady @ 0x0232E8EC */



bool PXI_IsCallbackReady(uint param_1,int param_2)



{

  return (1 << (param_1 & 0xff) & *(uint *)(DAT_0232fd60 + param_2 * 4 + DAT_0232fd64)) != 0;

}





/* PXI_SetFifoRecvCallback @ 0x0232E918 */



void PXI_SetFifoRecvCallback(uint param_1,int param_2)



{

  OS_DisableInterrupts();

  *(int *)(DAT_0232fdac/*0x023589E8*/ + param_1 * 4) = param_2;

  if (param_2 == 0) {

    *(uint *)(DAT_0232fdb0 + DAT_0232fdb4) =

         *(uint *)(DAT_0232fdb0 + DAT_0232fdb4) & ~(1 << (param_1 & 0xff));

  }

  else {

    *(uint *)(DAT_0232fdb0 + DAT_0232fdb4) =

         *(uint *)(DAT_0232fdb0 + DAT_0232fdb4) | 1 << (param_1 & 0xff);

  }

  OS_RestoreInterrupts();

  return;

}





/* PXI_InitFifo @ 0x0232E968 */



void PXI_InitFifo(void)



{

  ushort uVar1;

  ushort *puVar2;

  undefined4 uVar3;

  undefined4 *i;

  int iVar5;

  ushort uVar6;

  int i;

  int iVar8;

  

  uVar3 = OS_DisableInterrupts();

  if (*DAT_0232fe40/*0x023589E4*//*0x023589E4*/ == 0) {

    *DAT_0232fe40 = 1;

    i = 0;

    *(undefined4 *)(DAT_0232fe44 + DAT_0232fe48) = 0;

    i = DAT_0232fe4c/*0x023589E8*/;

    do {

      *i = 0;

      i = i + 1;

      i = i + 1;

    } while (i < 0x20);

    OS_SetIrqFunction(DAT_0232fe50,DAT_0232fe54/*0x0232E781*/);

    OS_EnableIrqMask(DAT_0232fe50);

    *DAT_0232fe5c/*REG_IPCFIFOCNT*/ = (short)DAT_0232fe58;

    iVar7 = DAT_0232fe64;

    reg_ptr = DAT_0232fe60/*REG_IPCSYNC*/;

    iVar5 = 0;

    while( true ) {

      uVar1 = *reg_ptr;

      uVar6 = uVar1 & 0xf;

      *reg_ptr = uVar6 << 8;

      if (((uVar1 & 0xf) == 0) && (4 < iVar5)) break;

      uVar1 = *reg_ptr;

      iVar8 = iVar7;

      while ((uVar1 & 0xf) == uVar6) {

        if (iVar8 < 1) {

          i = 0;

          break;

        }

        iVar8 = iVar8 + -1;

        uVar1 = *reg_ptr;

      }

      i = i + 1;

    }

  }

  OS_RestoreInterrupts(uVar3);

  return;

}





/* TP_WaitBusy @ 0x0232EAA0 */



void TP_WaitBusy(ushort param_1)



{

  do {

  } while ((*(ushort *)(DAT_0232fefc/*0x02358A6C*/ + 0x36) & param_1) != 0);

  return;

}





/* TP_GetCalibratedPoint @ 0x0232EAB0 */



void TP_GetCalibratedPoint(ushort *param_1,ushort *param_2)



{

  ushort extraout_var;

  ushort extraout_var_00;

  int extraout_r1;

  int extraout_r1_00;

  uint uVar1;

  

  if (*(short *)(DAT_0232ffc0/*0x02358A6C*/ + 0x30) == 0) {

    *param_1 = *param_2;

    param_1[1] = param_2[1];

    param_1[2] = param_2[2];

    param_1[3] = param_2[3];

    return;

  }

  param_1[2] = param_2[2];

  param_1[3] = param_2[3];

  if (param_2[2] == 0) {

    *param_1 = 0;

    param_1[1] = 0;

    return;

  }

  ctx = *DAT_0232ffc4/*0x02358A84*//*0x02358A84*/;

  _ll_mul(DAT_0232ffc4[2],(int)DAT_0232ffc4[2] >> 0x1f,(uint)*param_2 * 4 - ctx,

               -(uint)((uint)*param_2 * 4 < ctx) - ((int)ctx >> 0x1f));

  *param_1 = extraout_var >> 6 | (ushort)(extraout_r1 << 10);

  if ((short)*param_1 < 0) {

    *param_1 = 0;

  }

  else if (0xff < (short)*param_1) {

    *param_1 = 0xff;

  }

  ctx = DAT_0232ffc4[3];

  _ll_mul(DAT_0232ffc4[5],(int)DAT_0232ffc4[5] >> 0x1f,(uint)param_2[1] * 4 - ctx,

               -(uint)((uint)param_2[1] * 4 < ctx) - ((int)ctx >> 0x1f));

  param_1[1] = extraout_var_00 >> 6 | (ushort)(extraout_r1_00 << 10);

  if ((short)param_1[1] < 0) {

    param_1[1] = 0;

    return;

  }

  if (0xbf < (short)param_1[1]) {

    param_1[1] = 0xbf;

  }

  return;

}





/* TP_CalcCalibrateParam @ 0x0232EB78 */



undefined4

TP_CalcCalibrateParam(undefined2 *param_1,uint param_2,uint param_3,uint param_4,ushort param_5,

            ushort param_6,ushort param_7,ushort param_8,ushort param_9)



{

  ushort *reg_ptr;

  int *piVar2;

  uint uVar3;

  undefined4 uVar4;

  int div_result;

  int iVar6;

  int iVar7;

  

  if ((param_2 < DAT_02330154) && (param_3 < DAT_02330154)) {

    if ((param_6 < DAT_02330154) && (param_7 < DAT_02330154)) {

      if ((((DAT_02330158 <= param_4) || (DAT_02330158 <= param_8)) || (0xbf < param_5)) ||

         (0xbf < param_9)) {

        return 1;

      }

      if ((((param_4 == param_8) || (param_5 == param_9)) || (param_2 == param_6)) ||

         (param_3 == param_7)) {

        return 1;

      }

      uVar4 = OS_DisableInterrupts();

      reg_ptr = DAT_0233015c/*REG_DIVCNT*//*REG_DIVCNT*/;

      *DAT_0233015c = 0;

      *DAT_02330160/*REG_DIV_NUMER*/ = (param_2 - param_6) * 0x100;

      piVar2 = DAT_02330164/*REG_DIV_DENOM*/;

      *DAT_02330164 = param_4 - param_8;

      piVar2[1] = 0;

      do {

      } while ((*reg_ptr & DAT_02330168) != 0);

      div_result = *DAT_0233016c/*REG_DIV_RESULT*/;

      *reg_ptr = 0;

      *DAT_02330160 = (param_3 - param_7) * 0x100;

      piVar2 = DAT_02330164;

      *DAT_02330164 = (uint)param_5 - (uint)param_9;

      piVar2[1] = 0;

      uVar3 = DAT_02330168;

      if (((int)DAT_02330168 <= div_result) || (div_result < DAT_02330170)) {

        OS_RestoreInterrupts(uVar4);

        return 1;

      }

      param_1[2] = (short)div_result;

      div_result = ((param_2 + param_6) * 0x100 - (param_4 + param_8) * (int)(short)param_1[2]) * 0x200;

      iVar6 = div_result >> 0x10;

      if (((int)uVar3 <= iVar6) || (iVar6 < DAT_02330170)) {

        OS_RestoreInterrupts(uVar4);

        return 1;

      }

      *param_1 = (short)((uint)div_result >> 0x10);

      do {

      } while ((*DAT_0233015c & uVar3) != 0);

      iVar6 = *DAT_0233016c;

      OS_RestoreInterrupts(uVar4);

      div_result = DAT_02330170;

      uVar3 = DAT_02330168;

      if ((iVar6 < (int)DAT_02330168) && (DAT_02330170 <= iVar6)) {

        param_1[3] = (short)iVar6;

        iVar6 = ((param_3 + param_7) * 0x100 -

                ((uint)param_5 + (uint)param_9) * (int)(short)param_1[3]) * 0x200;

        iVar7 = iVar6 >> 0x10;

        if ((iVar7 < (int)uVar3) && (div_result <= iVar7)) {

          param_1[1] = (short)((uint)iVar6 >> 0x10);

          return 0;

        }

        return 1;

      }

      return 1;

    }

  }

  return 1;

}





/* TP_WaitRawResult @ 0x0232ED24 */



bool TP_WaitRawResult(undefined2 *param_1)



{

  int ctx;

  bool bVar2;

  

  TP_WaitBusy(1);

  ctx = DAT_023301a4/*0x02358A6C*//*0x02358A6C*/;

  bVar2 = (*(ushort *)(DAT_023301a4 + 0x34) & 1) != 0;

  if (!bVar2) {

    *param_1 = *(undefined2 *)(DAT_023301a4 + 4);

    param_1[1] = *(undefined2 *)(ctx + 6);

    param_1[2] = *(undefined2 *)(ctx + 8);

    param_1[3] = *(undefined2 *)(ctx + 10);

  }

  return bVar2;

}





/* TP_RequestSamplingAsync @ 0x0232ED58 */



void TP_RequestSamplingAsync(void)



{

  undefined4 *puVar1;

  undefined4 uVar2;

  int iVar3;

  

  uVar2 = OS_DisableInterrupts();

  iVar3 = PXI_SendWordByFifo(6,DAT_02330208,0);

  ctx = DAT_0233020c/*0x02358A6C*//*0x02358A6C*/;

  if (iVar3 < 0) {

    OS_RestoreInterrupts(uVar2);

    ctx = DAT_0233020c;

    *(ushort *)(DAT_0233020c + 0xd) = *(ushort *)(DAT_0233020c + 0xd) | 1;

    if ((code *)*ctx != (code *)0x0) {

      (*(code *)*ctx)(0,4,0);

      return;

    }

  }

  else {

    *(ushort *)((int)DAT_0233020c + 0x36) = *(ushort *)((int)DAT_0233020c + 0x36) | 1;

    *(ushort *)(ctx + 0xd) = *(ushort *)(ctx + 0xd) & 0xfffe;

    OS_RestoreInterrupts(uVar2);

  }

  return;

}





/* TP_SetCalibrateParam @ 0x0232EDC0 */



void TP_SetCalibrateParam(short *param_1)



{

  short sVar1;

  ushort *puVar2;

  int *piVar3;

  int ctx;

  undefined4 uVar5;

  

  uVar5 = OS_DisableInterrupts();

  reg_ptr = DAT_02330294/*REG_DIVCNT*//*REG_DIVCNT*/;

  sVar1 = param_1[2];

  *DAT_02330294 = 0;

  *DAT_0233029c/*REG_DIV_NUMER*/ = DAT_02330298;

  piVar3 = DAT_023302a0/*REG_DIV_DENOM*/;

  *DAT_023302a0 = (int)sVar1;

  piVar3[1] = 0;

  ctx = DAT_023302a4/*0x02358A6C*//*0x02358A6C*/;

  *(int *)(DAT_023302a4 + 0x18) = (int)*param_1;

  *(int *)(iVar4 + 0x1c) = (int)param_1[2];

  iVar4 = DAT_023302a4;

  do {

  } while ((*reg_ptr & DAT_023302a8) != 0);

  *(undefined4 *)(DAT_023302a4 + 0x20) = *DAT_023302ac/*REG_DIV_RESULT*/;

  sVar1 = param_1[3];

  *reg_ptr = 0;

  *DAT_0233029c = DAT_02330298;

  piVar3 = DAT_023302a0;

  *DAT_023302a0 = (int)sVar1;

  piVar3[1] = 0;

  *(int *)(iVar4 + 0x24) = (int)param_1[1];

  *(int *)(iVar4 + 0x28) = (int)param_1[3];

  do {

  } while ((*DAT_02330294 & DAT_023302a8) != 0);

  *(undefined4 *)(DAT_023302a4 + 0x2c) = *DAT_023302ac;

  OS_RestoreInterrupts(uVar5);

  *(undefined2 *)(DAT_023302a4 + 0x30) = 1;

  return;

}





/* TP_Init @ 0x0232EE60 */



void TP_Init(void)



{

  undefined4 *ctx;

  int iVar2;

  

  if (*DAT_023302f8/*0x02358A68*//*0x02358A68*/ == 0) {

    *DAT_023302f8 = 1;

    PXI_Init();

    ctx = DAT_023302fc/*0x02358A6C*//*0x02358A6C*/;

    *(undefined2 *)(DAT_023302fc + 3) = 0;

    *ctx = 0;

    ctx[4] = 0;

    *(undefined2 *)((int)ctx + 0x32) = 0;

    *(undefined2 *)(ctx + 0xc) = 0;

    *(undefined2 *)((int)ctx + 0x36) = 0;

    *(undefined2 *)(ctx + 0xd) = 0;

    do {

      iVar2 = PXI_IsCallbackReady(6,1);

    } while (iVar2 == 0);

    PXI_SetFifoRecvCallback(6,DAT_02330300/*0x0232EEB5*/);

  }

  return;

}





/* TPi_TpCallback @ 0x0232EEB4 */



void TPi_TpCallback(undefined4 param_1,uint param_2,int param_3)



{

  ushort uVar1;

  undefined4 *ctx;

  uint uVar3;

  undefined4 uVar4;

  undefined4 local_10;

  

  ctx = DAT_023303fc/*0x02358A6C*//*0x02358A6C*/;

  uVar3 = ((param_2 & 0xffff & DAT_023303f8) << 8) >> 0x10;

  if (param_3 != 0) {

    *(ushort *)(DAT_023303fc + 0xd) = *(ushort *)(DAT_023303fc + 0xd) | (ushort)(1 << uVar3);

    if ((code *)*ctx == (code *)0x0) {

      return;

    }

    (*(code *)*ctx)(uVar3,4,0);

    return;

  }

  if ((param_2 & DAT_02330400) != 0) {

    switch(param_2 & 0xff) {

    case 0:

      if (uVar3 == 0) {

        local_10 = CONCAT22(*DAT_02330408,*DAT_02330404);

        *(ushort *)(DAT_023303fc + 1) = *DAT_02330404 & 0xfff;

        *(ushort *)((int)ctx + 6) = (ushort)((uint)local_10 >> 8) >> 4;

        *(ushort *)(ctx + 2) = (ushort)((uint)(local_10 << 7) >> 0x1f);

        *(ushort *)((int)ctx + 10) = (ushort)((uint)(local_10 << 5) >> 0x1e);

      }

      ctx = DAT_023303fc;

      *(undefined2 *)((int)DAT_023303fc + 0x32) = 0;

      *(ushort *)((int)puVar2 + 0x36) = *(ushort *)((int)puVar2 + 0x36) & ~(ushort)(1 << uVar3);

      if ((code *)*puVar2 == (code *)0x0) {

        return;

      }

      (*(code *)*puVar2)(uVar3,0,0);

      return;

    default:

      OS_Terminate();

      return;

    case 2:

      uVar4 = 1;

      break;

    case 3:

      uVar4 = 2;

      break;

    case 4:

      uVar4 = 3;

    }

    uVar1 = (ushort)(1 << uVar3);

    *(ushort *)(DAT_023303fc + 0xd) = *(ushort *)(DAT_023303fc + 0xd) | uVar1;

    *(ushort *)((int)puVar2 + 0x36) = *(ushort *)((int)puVar2 + 0x36) & ~uVar1;

    if ((code *)*puVar2 == (code *)0x0) {

      return;

    }

    (*(code *)*puVar2)(uVar3,uVar4,0);

    return;

  }

  return;

}





/* PMi_SetLCDPower @ 0x0232EFBC */



/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */



undefined4 PMi_SetLCDPower(int param_1,undefined4 param_2,int param_3,int param_4)



{

  if (param_1 == 0) {

    *DAT_0233048c/*REG_POWCNT1*//*REG_POWCNT1*/ = *DAT_0233048c & 0xfffe;

    *_DAT_02330488/*0x02358AB0*//*0x02358AB0*/ = *DAT_02330484;

    if (param_4 == 0) {

      PMi_SetLEDAsync(param_2,0,0);

    }

    else {

      PMi_SetLED(param_2);

    }

  }

  else if (param_1 == 1) {

    if ((param_3 == 0) && ((uint)(*DAT_02330484 - *_DAT_02330488) < 8)) {

      return 0;

    }

    if (param_4 == 0) {

      PMi_SetLEDAsync(param_2,0,0);

    }

    else {

      PMi_SetLED(param_2);

    }

    *DAT_0233048c = *DAT_0233048c | 1;

  }

  return 1;

}





/* PM_GoSleepMode @ 0x0232F040 */



void PM_GoSleepMode(ushort param_1,ushort param_2,ushort param_3)



{

  undefined2 uVar1;

  undefined2 uVar2;

  bool bVar3;

  undefined4 uVar4;

  undefined4 uVar5;

  int iVar6;

  

  bVar3 = false;

  uVar1 = *DAT_02330544/*REG_IME*//*REG_IME*/;

  *DAT_02330544 = 0;

  uVar4 = OS_DisableInterrupts();

  uVar5 = OS_DisableIrqMask(DAT_02330548);

  OS_SetIrqMask(DAT_0233054c);

  OS_RestoreInterrupts(uVar4);

  *DAT_02330544 = 1;

  if (((param_1 & 0x10) != 0) && (iVar6 = CTRDG_IsExisting(), iVar6 == 0)) {

    param_1 = param_1 & 0xffef;

  }

  do {

    iVar6 = PMi_SendSleepStart(param_1,param_2 | param_3);

  } while (iVar6 != 0);

  OS_Halt();

  OS_SpinWait(DAT_02330550);

  if ((param_1 & 8) != 0) {

    if ((*DAT_02330554/*REG_IF*/ & DAT_02330558) != 0) {

      bVar3 = true;

    }

  }

  if (!bVar3) {

    PMi_SetLCDPower(1,1,1,0);

  }

  OS_DisableInterrupts();

  OS_SetIrqMask(uVar5);

  OS_RestoreInterrupts(uVar4);

  uVar2 = *DAT_02330544;

  *DAT_02330544 = uVar1;

  if (bVar3) {

    PM_ForceToPowerOff(uVar2);

  }

  return;

}





/* PMi_SendPxiData @ 0x0232F10C */



void PMi_SendPxiData(undefined4 param_1)



{

  int iVar1;

  

  do {

    iVar1 = PXI_SendWordByFifo(8,param_1,0);

  } while (iVar1 != 0);

  return;

}





/* PM_GetBattery @ 0x0232F128 */



void PM_GetBattery(uint *param_1)



{

  int iVar1;

  ushort local_10 [4];

  

  iVar1 = PMi_ReadRegister(1,local_10);

  if ((iVar1 == 0) && (param_1 != (uint *)0x0)) {

    *param_1 = local_10[0] & 1;

  }

  return;

}





/* PM_ForceToPowerOff @ 0x0232F150 */



int PM_ForceToPowerOff(void)



{

  int ctx;

  int local_8 [2];

  

  ctx = PM_ForceToPowerOffAsync(DAT_023305bc/*0x0232F555*/,local_8);

  if (iVar1 == 0) {

    PMi_WaitBusy();

    iVar1 = local_8[0];

  }

  return iVar1;

}





/* PM_ForceToPowerOffAsync @ 0x0232F170 */



void PM_ForceToPowerOffAsync(undefined4 param_1,undefined4 param_2)



{

                    /* WARNING: Could not recover jumptable at 0x023305ca. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_023305cc/*0x0232F349*/)(0xe,param_1,param_2);

  return;

}





/* PM_SetBackLight @ 0x0232F180 */



int PM_SetBackLight(undefined4 param_1,undefined4 param_2)



{

  int ctx;

  int local_8 [2];

  

  ctx = PM_SetBackLightAsync(param_1,param_2,DAT_023305ec/*0x0232F555*/,local_8);

  if (ctx == 0) {

    PMi_WaitBusy();

    ctx = local_8[0];

  }

  return ctx;

}





/* PM_SetBackLightAsync @ 0x0232F1A0 */



undefined4 PM_SetBackLightAsync(int param_1,int param_2,undefined4 param_3,undefined4 param_4)



{

  undefined4 uVar1;

  int iVar2;

  

  iVar2 = 0;

  if (param_1 == 0) {

    if (param_2 == 1) {

      iVar2 = 6;

    }

    if (param_2 == 0) {

      iVar2 = 7;

    }

  }

  else if (param_1 == 1) {

    if (param_2 == 1) {

      iVar2 = 4;

    }

    if (param_2 == 0) {

      iVar2 = 5;

    }

  }

  else if (param_1 == 2) {

    if (param_2 == 1) {

      iVar2 = 8;

    }

    if (param_2 == 0) {

      iVar2 = 9;

    }

  }

  if (iVar2 != 0) {

    uVar1 = PM_SendUtilityCommandAsync(iVar2,param_3,param_4);

    return uVar1;

  }

  return DAT_02330644;

}





/* PMi_SetLED @ 0x0232F1F8 */



int PMi_SetLED(undefined4 param_1)



{

  int ctx;

  int local_8 [2];

  

  ctx = PMi_SetLEDAsync(param_1,DAT_02330664/*0x0232F555*/,local_8);

  if (ctx == 0) {

    PMi_WaitBusy();

    ctx = local_8[0];

  }

  return iVar1;

}





/* PMi_SetLEDAsync @ 0x0232F218 */



undefined4 PMi_SetLEDAsync(int param_1)



{

  int iVar1;

  undefined4 uVar2;

  code *UNRECOVERED_JUMPTABLE;

  

  if (param_1 == 1) {

    iVar1 = 1;

  }

  else if (param_1 == 2) {

    iVar1 = 3;

  }

  else if (param_1 == 3) {

    iVar1 = 2;

  }

  else {

    iVar1 = 0;

  }

  if (iVar1 != 0) {

    PM_SendUtilityCommandAsync();

                    /* WARNING: Could not recover jumptable at 0x02330694. Too many branches */

                    /* WARNING: Treating indirect jump as call */

    uVar2 = (*UNRECOVERED_JUMPTABLE)();

    return uVar2;

  }

  return DAT_023306a0;

}





/* PMi_WriteRegister @ 0x0232F254 */



int PMi_WriteRegister(undefined4 param_1,undefined4 param_2)



{

  int ctx;

  int local_8 [2];

  

  ctx = PMi_WriteRegisterAsync(param_1,param_2,DAT_023306c0/*0x0232F555*/,local_8);

  if (ctx == 0) {

    PMi_WaitBusy();

    iVar1 = local_8[0];

  }

  return iVar1;

}





/* PMi_WriteRegisterAsync @ 0x0232F274 */



undefined4 PMi_WriteRegisterAsync(uint param_1,uint param_2,undefined4 param_3,undefined4 param_4)



{

  int iVar1;

  int iVar2;

  

  iVar2 = PMi_Lock();

  ctx = DAT_02330710/*0x02358AB4*//*0x02358AB4*/;

  if (iVar2 == 0) {

    return 1;

  }

  *(undefined4 *)(DAT_02330710 + 4) = param_3;

  *(undefined4 *)(ctx + 8) = param_4;

  PMi_SendPxiData(param_1 & 0xff | DAT_02330714);

  PMi_SendPxiData(param_2 & DAT_02330718 | DAT_0233071c);

  return 0;

}





/* PMi_ReadRegister @ 0x0232F2D0 */



int PMi_ReadRegister(undefined4 param_1,undefined4 param_2)



{

  int ctx;

  int local_8 [2];

  

  ctx = PMi_ReadRegisterAsync(param_1,param_2,DAT_0233073c/*0x0232F555*/,local_8);

  if (ctx == 0) {

    PMi_WaitBusy();

    ctx = local_8[0];

  }

  return ctx;

}





/* PMi_ReadRegisterAsync @ 0x0232F2F0 */



undefined4 PMi_ReadRegisterAsync(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)



{

  int iVar1;

  int iVar2;

  undefined4 uVar3;

  code *UNRECOVERED_JUMPTABLE;

  

  iVar2 = PMi_Lock();

  ctx = DAT_02330788/*0x02358AB4*//*0x02358AB4*/;

  if (iVar2 == 0) {

                    /* WARNING: Could not recover jumptable at 0x0233075c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

    uVar3 = (*UNRECOVERED_JUMPTABLE)(1);

    return uVar3;

  }

  *(undefined4 *)(DAT_02330788 + 4) = param_3;

  *(undefined4 *)(ctx + 8) = param_4;

  *(undefined2 *)(DAT_0233078c/*0x02358AD8*/ + param_1 * 8) = 0;

  *(undefined4 *)(DAT_02330790/*0x02358ADC*/ + param_1 * 8) = param_2;

  PMi_SendPxiData(param_1 & 0xff | DAT_02330794);

  return 0;

}





/* PM_SendUtilityCommandAsync @ 0x0232F348 */



undefined4 PM_SendUtilityCommandAsync(uint param_1,undefined4 param_2,undefined4 param_3)



{

  int ctx;

  int iVar2;

  

  iVar2 = PMi_Lock();

  ctx = DAT_023307dc/*0x02358AB4*//*0x02358AB4*/;

  if (iVar2 == 0) {

    return 1;

  }

  *(undefined4 *)(DAT_023307dc + 4) = param_2;

  *(undefined4 *)(iVar1 + 8) = param_3;

  PMi_SendPxiData(param_1 >> 0x10 & 0xff | DAT_023307e0);

  PMi_SendPxiData(param_1 & DAT_023307e4 | DAT_023307e8);

  return 0;

}





/* PMi_SendSleepStart @ 0x0232F39C */



undefined4 PMi_SendSleepStart(uint param_1,uint param_2)



{

  int iVar1;

  

  iVar1 = PMi_Lock();

  if (iVar1 == 0) {

    return 1;

  }

  *DAT_02330854/*0x02358AA8*//*0x02358AA8*/ = 0;

  PMi_SendPxiData(DAT_02330858);

  do {

  } while (*DAT_02330854 == 0);

  *DAT_02330854 = 0;

  *DAT_0233085c/*0x02358AAC*/ = 0;

  PMi_SetLCDPower(0,2,0,0);

  PMi_SendPxiData(param_1 & 0xff | DAT_02330860);

  PMi_SendPxiData(param_2 & DAT_02330864 | DAT_02330868);

  return 0;

}





/* PMi_CommonCallback @ 0x0232F41C */



void PMi_CommonCallback(undefined4 param_1,uint param_2,int param_3)



{

  undefined2 *puVar1;

  int iVar2;

  uint uVar3;

  

  if (param_3 != 0) {

    PMi_CallCallbackAndUnlock(2);

    return;

  }

  uVar3 = ((param_2 & DAT_023308ec) << 8) >> 0x10;

  param_2 = param_2 & 0xff;

  if ((uVar3 < 0x70) || (0x73 < uVar3)) {

    if (uVar3 == 0x60) {

      *DAT_023308f8/*0x02358AA8*/ = 1;

    }

    else if (uVar3 == 0x62) {

      *DAT_023308fc/*0x02358AAC*/ = 1;

    }

    else if (uVar3 == 0x67) {

      if (*(uint **)(DAT_02330900/*0x02358AB4*//*0x02358AB4*/ + 0xc) != (uint *)0x0) {

        **(uint **)(DAT_02330900 + 0xc) = param_2;

      }

      param_2 = 0;

    }

  }

  else {

    iVar2 = (uVar3 - 0x70) * 8;

    puVar1 = *(undefined2 **)(DAT_023308f0/*0x02358ADC*/ + iVar2);

    if (puVar1 != (undefined2 *)0x0) {

      *puVar1 = (short)param_2;

    }

    *(undefined2 *)(DAT_023308f4/*0x02358AD8*/ + iVar2) = 1;

    param_2 = 0;

  }

  PMi_CallCallbackAndUnlock(param_2);

  return;

}





/* PM_Init @ 0x0232F4B4 */



void PM_Init(void)



{

  undefined4 *puVar1;

  int iVar2;

  undefined2 *puVar3;

  

  if (*DAT_02330960/*0x02358AA4*//*0x02358AA4*/ == 0) {

    *DAT_02330960 = 1;

    ctx = DAT_02330964/*0x02358AB4*//*0x02358AB4*/;

    *DAT_02330964 = 0;

    ctx[1] = 0;

    PXI_Init();

    do {

      i = PXI_IsCallbackReady(8,1);

    } while (i == 0);

    PXI_SetFifoRecvCallback(8,DAT_02330968/*0x0232F41D*/);

    i = 0;

    ctx = DAT_0233096c/*0x02358AD8*/;

    do {

      *ctx = 0;

      ctx = ctx + 4;

      i = i + 1;

    } while (i < 4);

    OS_InitMutex(DAT_02330970/*0x02358AC4*/);

    *DAT_02330978/*0x02358AB0*/ = *DAT_02330974;

  }

  return;

}





/* PMi_CallCallbackAndUnlock @ 0x0232F52C */



void PMi_CallCallbackAndUnlock(undefined4 param_1)



{

  int iVar1;

  code *pcVar2;

  

  pcVar2 = (code *)DAT_023309a0/*0x02358AB4*//*0x02358AB4*/[1];

  iVar1 = DAT_023309a0[2];

  if (*DAT_023309a0 != 0) {

    *DAT_023309a0 = 0;

  }

  if (pcVar2 != (code *)0x0) {

    DAT_023309a0[1] = 0;

    (*pcVar2)(param_1,iVar1);

  }

  return;

}





/* PMi_WaitBusy @ 0x0232F558 */



void PMi_WaitBusy(void)



{

  do {

  } while (*DAT_023309b4/*0x02358AB4*/ != 0);

  return;

}





/* PMi_Lock @ 0x0232F568 */



undefined4 PMi_Lock(void)



{

  OS_DisableInterrupts();

  if (*DAT_023309e4/*0x02358AB4*//*0x02358AB4*/ != 0) {

    OS_RestoreInterrupts();

    return 0;

  }

  *DAT_023309e4 = 1;

  OS_RestoreInterrupts();

  return 1;

}





/* RtcWaitBusy @ 0x0232F598 */



void RtcWaitBusy(void)



{

  do {

  } while (*DAT_023309fc/*0x02358AFC*/ == 1);

  return;

}





/* RtcCheckTime @ 0x0232F5BC */



void RtcCheckTime(uint *param_1,uint *param_2)



{

  uint uVar1;

  

  if (*param_1 < 0xc) {

    *param_2 = *param_2 & 0xffffffbf;

  }

  else {

    *param_2 = *param_2 | 0x40;

  }

  uVar1 = RtcHEX2BCD(*param_1);

  *param_2 = *param_2 & 0xffffffc0 | uVar1 & 0x3f;

  uVar1 = RtcHEX2BCD(param_1[1]);

  *param_2 = *param_2 & DAT_02330a74 | (uVar1 & 0x7f) << 8;

  uVar1 = RtcHEX2BCD(param_1[2]);

  *param_2 = *param_2 & DAT_02330a78 | (uVar1 & 0x7f) << 0x10;

  return;

}





/* RtcCheckDate @ 0x0232F62C */



void RtcCheckDate(undefined4 *param_1,uint *param_2)



{

  uint uVar1;

  

  uVar1 = RtcHEX2BCD(*param_1);

  *param_2 = uVar1;

  uVar1 = RtcHEX2BCD(param_1[1]);

  *param_2 = *param_2 & DAT_02330ad4 | (uVar1 & 0x1f) << 8;

  uVar1 = RtcHEX2BCD(param_1[2]);

  *param_2 = *param_2 & DAT_02330ad8 | (uVar1 & 0x3f) << 0x10;

  *param_2 = *param_2 & DAT_02330adc | (param_1[3] & 7) << 0x18;

  return;

}





/* RtcMakeAlarmParam @ 0x0232F690 */



uint RtcMakeAlarmParam(uint *param_1)



{

  uint uVar1;

  uint uVar2;

  uint local_10;

  

  local_10 = *param_1 & 7;

  if (0xb < param_1[1]) {

    local_10 = local_10 | DAT_02330b6c;

  }

  uVar1 = RtcHEX2BCD(param_1[1]);

  local_10 = local_10 & DAT_02330b70;

  uVar2 = RtcHEX2BCD(param_1[2]);

  local_10 = (local_10 | (uVar1 & 0x3f) << 8) & DAT_02330b74 | (uVar2 & 0x7f) << 0x10;

  if ((param_1[3] & 1) != 0) {

    local_10 = local_10 | 0x80;

  }

  if ((param_1[3] & 2) != 0) {

    local_10 = local_10 | DAT_02330b78;

  }

  if ((param_1[3] & 4) != 0) {

    local_10 = local_10 | DAT_02330b7c;

  }

  return local_10;

}





/* RtcHEX2BCD @ 0x0232F730 */



int RtcHEX2BCD(uint param_1)



{

  int extraout_r1;

  uint uVar1;

  int iVar2;

  int iVar3;

  

  iVar2 = 0;

  if (DAT_02330bc4 < param_1) {

    return 0;

  }

  i = 0;

  uVar1 = 0;

  do {

    _u32_div_f(param_1,10);

    iVar2 = iVar2 + (extraout_r1 << (uVar1 & 0xff));

    param_1 = _u32_div_f(param_1,10);

    uVar1 = uVar1 + 4;

    i = i + 1;

  } while (i < 8);

  return iVar2;

}





/* RtcBCD2HEX @ 0x0232F778 */



int RtcBCD2HEX(uint param_1)



{

  uint uVar1;

  int iVar2;

  int i;

  int iVar4;

  

  i = 0;

  iVar4 = 0;

  uVar1 = 0;

  do {

    if (9 < (param_1 >> (uVar1 & 0xff) & 0xf)) {

      return 0;

    }

    uVar1 = uVar1 + 4;

    iVar4 = iVar4 + 1;

  } while (i < 8);

  i = 0;

  iVar2 = 1;

  uVar1 = 0;

  do {

    iVar3 = iVar3 + (param_1 >> (uVar1 & 0xff) & 0xf) * iVar2;

    uVar1 = uVar1 + 4;

    i = i + 1;

    iVar2 = iVar2 * 10;

  } while (i < 8);

  return iVar3;

}





/* RtcCommonCallback @ 0x0232F7C0 */



void RtcCommonCallback(undefined4 param_1,uint param_2,int param_3)



{

  int *piVar1;

  uint *puVar2;

  ushort *puVar3;

  undefined4 uVar4;

  uint uVar5;

  int iVar6;

  code *pcVar7;

  undefined4 uVar8;

  undefined4 *puVar9;

  uint *puVar10;

  

  puVar3 = DAT_02330ef4;

  puVar2 = DAT_02330ef0;

  if (param_3 == 0) {

    if (((param_2 & DAT_02330ee8) >> 8 & 0xff) == 0x30) {

      if ((code *)DAT_02330ee4/*0x02358AFC*//*0x02358AFC*/[7] != (code *)0x0) {

        (*(code *)DAT_02330ee4[7])();

        return;

      }

    }

    else {

      if ((param_2 & 0xff) == 0) {

        uVar8 = 0;

        switch(DAT_02330ee4[5]) {

        default:

          uVar8 = 4;

          DAT_02330ee4[6] = 0;

          break;

        case 2:

          puVar9 = (undefined4 *)DAT_02330ee4[2];

          uVar4 = RtcBCD2HEX(*DAT_02330eec & 0xff);

          *puVar9 = uVar4;

          uVar4 = RtcBCD2HEX((*DAT_02330eec << 0x13) >> 0x1b);

          puVar9[1] = uVar4;

          uVar4 = RtcBCD2HEX((*DAT_02330eec << 10) >> 0x1a);

          puVar9[2] = uVar4;

          puVar9[3] = (*DAT_02330eec << 5) >> 0x1d;

          puVar9 = (undefined4 *)DAT_02330ee4[3];

          uVar4 = RtcBCD2HEX(*DAT_02330ef0 & 0x3f);

          *puVar9 = uVar4;

          uVar4 = RtcBCD2HEX((*DAT_02330ef0 << 0x11) >> 0x19);

          puVar9[1] = uVar4;

          uVar4 = RtcBCD2HEX((*DAT_02330ef0 << 9) >> 0x19);

          puVar9[2] = uVar4;

          break;

        case 5:

        case 0xb:

        case 0xc:

        case 0xd:

        case 0xe:

        case 0xf:

          break;

        case 6:

          if ((*DAT_02330ef4 & 0xf) == 4) {

            *(undefined4 *)DAT_02330ee4[2] = 1;

          }

          else {

            *(undefined4 *)DAT_02330ee4[2] = 0;

          }

          break;

        case 7:

          if ((int)((uint)*DAT_02330ef4 << 0x19) < 0) {

            *(undefined4 *)DAT_02330ee4[2] = 1;

          }

          else {

            *(undefined4 *)DAT_02330ee4[2] = 0;

          }

          break;

        case 8:

          puVar10 = (uint *)DAT_02330ee4[2];

          *puVar10 = *DAT_02330ef0 & 7;

          uVar5 = RtcBCD2HEX((*puVar2 << 0x12) >> 0x1a);

          puVar10[1] = uVar5;

          uVar5 = RtcBCD2HEX((*DAT_02330ef0 << 9) >> 0x19);

          puVar10[2] = uVar5;

          puVar10[3] = 0;

          if ((int)(*DAT_02330ef0 << 0x18) < 0) {

            puVar10[3] = puVar10[3] + 1;

          }

          if ((int)(*DAT_02330ef0 << 0x10) < 0) {

            puVar10[3] = puVar10[3] + 2;

          }

          if ((int)(*DAT_02330ef0 << 8) < 0) {

            puVar10[3] = puVar10[3] + 4;

          }

          break;

        case 9:

          if (DAT_02330ee4[6] == 0) {

            if (*(int *)DAT_02330ee4[2] == 1) {

              if ((*DAT_02330ef4 & 0xf) != 4) {

                DAT_02330ee4[6] = 1;

                *puVar3 = *puVar3 & 0xfff0 | 4;

                iVar6 = RTCi_WriteRawStatus2Async();

                if (iVar6 == 0) {

                  DAT_02330ee4[6] = 0;

                  uVar8 = 3;

                }

              }

            }

            else if ((*DAT_02330ef4 & 0xf) != 0) {

              DAT_02330ee4[6] = 1;

              *puVar3 = *puVar3 & 0xfff0;

              iVar6 = RTCi_WriteRawStatus2Async();

              if (iVar6 == 0) {

                DAT_02330ee4[6] = 0;

                uVar8 = 3;

              }

            }

          }

          else {

            DAT_02330ee4[6] = 0;

          }

          break;

        case 10:

          if (DAT_02330ee4[6] == 0) {

            if (*(int *)DAT_02330ee4[2] == 1) {

              if (-1 < (int)((uint)*DAT_02330ef4 << 0x19)) {

                DAT_02330ee4[6] = 1;

                *puVar3 = *puVar3 | 0x40;

                iVar6 = RTCi_WriteRawStatus2Async();

                if (iVar6 == 0) {

                  DAT_02330ee4[6] = 0;

                  uVar8 = 3;

                }

              }

            }

            else if ((int)((uint)*DAT_02330ef4 << 0x19) < 0) {

              DAT_02330ee4[6] = 1;

              *puVar3 = *puVar3 & 0xffbf;

              iVar6 = RTCi_WriteRawStatus2Async();

              if (iVar6 == 0) {

                DAT_02330ee4[6] = 0;

                uVar8 = 3;

              }

            }

          }

          else {

            DAT_02330ee4[6] = 0;

          }

        }

      }

      else {

        DAT_02330ee4[6] = 0;

        switch(param_2 & 0xff) {

        case 1:

          uVar8 = 4;

          break;

        case 2:

          uVar8 = 5;

          break;

        case 3:

          uVar8 = 1;

          break;

        default:

          uVar8 = 6;

        }

      }

      if (DAT_02330ee4[6] == 0) {

        if (*DAT_02330ee4 != 0) {

          *DAT_02330ee4 = 0;

        }

        piVar1 = DAT_02330ee4;

        pcVar7 = (code *)DAT_02330ee4[1];

        if (pcVar7 != (code *)0x0) {

          DAT_02330ee4[1] = 0;

          (*pcVar7)(uVar8,piVar1[4]);

        }

      }

    }

  }

  else {

    if (DAT_02330ee4[6] != 0) {

      DAT_02330ee4[6] = 0;

    }

    if (*DAT_02330ee4 != 0) {

      *DAT_02330ee4 = 0;

    }

    piVar1 = DAT_02330ee4;

    pcVar7 = (code *)DAT_02330ee4[1];

    if (pcVar7 != (code *)0x0) {

      DAT_02330ee4[1] = 0;

      (*pcVar7)(6,piVar1[4]);

      return;

    }

  }

  return;

}





/* RTC_SetAlarmParam @ 0x0232FAA8 */



undefined4 RTC_SetAlarmParam(undefined4 param_1,undefined4 param_2)



{

  int iVar1;

  

  iVar1 = RTC_SetAlarmParamAsync(param_1,param_2,DAT_02330f1c/*0x0232F5B1*/,0);

  *(int *)(DAT_02330f20/*0x02358AFC*//*0x02358AFC*/ + 0x20) = iVar1;

  if (iVar1 == 0) {

    RtcWaitBusy();

  }

  return *(undefined4 *)(DAT_02330f20 + 0x20);

}





/* RTC_SetAlarmParamAsync @ 0x0232FAD4 */



undefined4 RTC_SetAlarmParamAsync(int param_1,undefined4 param_2,int param_3,int param_4)



{

  int *piVar1;

  undefined4 uVar2;

  int iVar3;

  

  OS_DisableInterrupts();

  if (*DAT_02330f9c/*0x02358AFC*//*0x02358AFC*/ != 0) {

    OS_RestoreInterrupts();

    return 1;

  }

  *DAT_02330f9c = 1;

  OS_RestoreInterrupts();

  piVar1 = DAT_02330f9c;

  DAT_02330f9c[6] = 0;

  piVar1[1] = param_3;

  piVar1[4] = param_4;

  uVar2 = RtcMakeAlarmParam(param_2);

  *DAT_02330fa0 = uVar2;

  if (param_1 == 0) {

    DAT_02330f9c[5] = 0xb;

    iVar3 = RTCi_WriteRawAlarm1Async();

  }

  else {

    DAT_02330f9c[5] = 0xc;

    iVar3 = RTCi_WriteRawAlarm2Async();

  }

  if (iVar3 != 0) {

    return 0;

  }

  return 3;

}





/* RTC_SetAlarmStatus @ 0x0232FB54 */



undefined4 RTC_SetAlarmStatus(undefined4 param_1,undefined4 param_2)



{

  int iVar1;

  

  iVar1 = RTC_SetAlarmStatusAsync(param_1,param_2,DAT_02330fc8/*0x0232F5B1*/,0);

  *(int *)(DAT_02330fcc/*0x02358AFC*//*0x02358AFC*/ + 0x20) = iVar1;

  if (iVar1 == 0) {

    RtcWaitBusy();

  }

  return *(undefined4 *)(DAT_02330fcc + 0x20);

}





/* RTC_SetAlarmStatusAsync @ 0x0232FB80 */



undefined4 RTC_SetAlarmStatusAsync(int param_1,int param_2,int param_3,int param_4)



{

  int *piVar1;

  int iVar2;

  

  OS_DisableInterrupts();

  if (*DAT_02331038/*0x02358AFC*//*0x02358AFC*/ != 0) {

    OS_RestoreInterrupts();

    return 1;

  }

  *DAT_02331038 = 1;

  OS_RestoreInterrupts();

  if (param_1 == 0) {

    DAT_02331038[5] = 9;

  }

  else {

    DAT_02331038[5] = 10;

  }

  piVar1 = DAT_02331038;

  DAT_02331038[6] = 0;

  piVar1[2] = param_2;

  piVar1[1] = param_3;

  piVar1[4] = param_4;

  iVar2 = RTCi_ReadRawStatus2Async();

  if (iVar2 != 0) {

    return 0;

  }

  return 3;

}





/* RTC_SetAlarmInterrupt @ 0x0232FBEC */



void RTC_SetAlarmInterrupt(undefined4 param_1)



{

  *(undefined4 *)(DAT_02331044/*0x02358AFC*/ + 0x1c) = param_1;

  return;

}





/* RTCi_SetRegAdjust @ 0x0232FBF8 */



undefined4 RTCi_SetRegAdjust(undefined4 param_1)



{

  int ctx;

  

  ctx = RTCi_SetRegAdjustAsync(param_1,DAT_0233106c/*0x0232F5B1*/,0);

  *(int *)(DAT_02331070/*0x02358AFC*//*0x02358AFC*/ + 0x20) = ctx;

  if (ctx == 0) {

    RtcWaitBusy();

  }

  return *(undefined4 *)(DAT_02331070 + 0x20);

}





/* RTCi_SetRegAdjustAsync @ 0x0232FC24 */



undefined4 RTCi_SetRegAdjustAsync(undefined1 *param_1,int param_2,int param_3)



{

  int *piVar1;

  int iVar2;

  

  *DAT_023310d0 = *param_1;

  OS_DisableInterrupts();

  if (*DAT_023310d4/*0x02358AFC*//*0x02358AFC*/ != 0) {

    OS_RestoreInterrupts();

    return 1;

  }

  *DAT_023310d4 = 1;

  OS_RestoreInterrupts();

  piVar1 = DAT_023310d4;

  DAT_023310d4[5] = 0xf;

  piVar1[6] = 0;

  piVar1[1] = param_2;

  piVar1[4] = param_3;

  iVar2 = RTCi_WriteRawAdjustAsync();

  if (iVar2 != 0) {

    return 0;

  }

  return 3;

}





/* RTC_SetDateTime @ 0x0232FC88 */



undefined4 RTC_SetDateTime(undefined4 param_1,undefined4 param_2)



{

  int ctx;

  

  ctx = RTC_SetDateTimeAsync(param_1,param_2,DAT_023310fc/*0x0232F5B1*/,0);

  *(int *)(DAT_02331100/*0x02358AFC*//*0x02358AFC*/ + 0x20) = ctx;

  if (ctx == 0) {

    RtcWaitBusy();

  }

  return *(undefined4 *)(DAT_02331100 + 0x20);

}





/* RTC_SetDateTimeAsync @ 0x0232FCB4 */



undefined4 RTC_SetDateTimeAsync(undefined4 param_1,undefined4 param_2,int param_3,int param_4)



{

  int *piVar1;

  int iVar2;

  

  RtcCheckDate(param_1,DAT_02331160);

  RtcCheckTime(param_2,DAT_02331164);

  OS_DisableInterrupts();

  if (*DAT_02331168/*0x02358AFC*//*0x02358AFC*/ != 0) {

    OS_RestoreInterrupts();

    return 1;

  }

  *DAT_02331168 = 1;

  OS_RestoreInterrupts();

  piVar1 = DAT_02331168;

  DAT_02331168[5] = 5;

  piVar1[6] = 0;

  piVar1[1] = param_3;

  piVar1[4] = param_4;

  iVar2 = RTCi_WriteRawDateTimeAsync();

  if (iVar2 != 0) {

    return 0;

  }

  return 3;

}





/* RTC_GetDateTime @ 0x0232FD1C */



undefined4 RTC_GetDateTime(undefined4 param_1,undefined4 param_2)



{

  int ctx;

  

  ctx = RTC_GetDateTimeAsync(param_1,param_2,DAT_02331190/*0x0232F5B1*/,0);

  *(int *)(DAT_02331194/*0x02358AFC*//*0x02358AFC*/ + 0x20) = ctx;

  if (ctx == 0) {

    RtcWaitBusy();

  }

  return *(undefined4 *)(DAT_02331194 + 0x20);

}





/* RTC_GetDateTimeAsync @ 0x0232FD48 */



undefined4 RTC_GetDateTimeAsync(int param_1,int param_2,int param_3,int param_4)



{

  int *piVar1;

  int iVar2;

  

  OS_DisableInterrupts();

  if (*DAT_023311f4/*0x02358AFC*//*0x02358AFC*/ != 0) {

    OS_RestoreInterrupts();

    return 1;

  }

  *DAT_023311f4 = 1;

  OS_RestoreInterrupts();

  piVar1 = DAT_023311f4;

  DAT_023311f4[5] = 2;

  piVar1[6] = 0;

  piVar1[2] = param_1;

  piVar1[3] = param_2;

  piVar1[1] = param_3;

  piVar1[4] = param_4;

  iVar2 = RTCi_ReadRawDateTimeAsync();

  if (iVar2 != 0) {

    return 0;

  }

  return 3;

}





/* RTC_Init @ 0x0232FDA8 */



void RTC_Init(void)



{

  undefined4 *ctx;

  int iVar2;

  

  if (*DAT_0233123c/*0x02358AF8*//*0x02358AF8*/ == 0) {

    *DAT_0233123c = 1;

    ctx = DAT_02331240/*0x02358AFC*//*0x02358AFC*/;

    *DAT_02331240 = 0;

    ctx[1] = 0;

    ctx[7] = 0;

    ctx[2] = 0;

    puVar1[3] = 0;

    PXI_Init();

    do {

      iVar2 = PXI_IsCallbackReady(5,1);

    } while (iVar2 == 0);

    PXI_SetFifoRecvCallback(5,DAT_02331244/*0x0232F7C1*/);

  }

  return;

}





/* RtcSendPxiCommand @ 0x0232FDF8 */



undefined4 RtcSendPxiCommand(int param_1)



{

  int iVar1;

  

  iVar1 = PXI_SendWordByFifo(5,param_1 << 8 & DAT_02331270,0);

  if (-1 < iVar1) {

    return 1;

  }

  return 0;

}





/* RTCi_WriteRawAdjustAsync @ 0x0232FE24 */



void RTCi_WriteRawAdjustAsync(void)



{

                    /* WARNING: Could not recover jumptable at 0x02331278. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_0233127c/*0x0232FDF9*/)(0x28);

  return;

}





/* RTCi_WriteRawStatus2Async @ 0x0232FE30 */



void RTCi_WriteRawStatus2Async(void)



{

                    /* WARNING: Could not recover jumptable at 0x02331284. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02331288/*0x0232FDF9*/)(0x27);

  return;

}





/* RTCi_ReadRawStatus2Async @ 0x0232FE3C */



void RTCi_ReadRawStatus2Async(void)



{

                    /* WARNING: Could not recover jumptable at 0x02331290. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02331294/*0x0232FDF9*/)(0x17);

  return;

}





/* RTCi_WriteRawAlarm2Async @ 0x0232FE48 */



void RTCi_WriteRawAlarm2Async(void)



{

                    /* WARNING: Could not recover jumptable at 0x0233129c. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_023312a0/*0x0232FDF9*/)(0x25);

  return;

}





/* RTCi_WriteRawAlarm1Async @ 0x0232FE54 */



void RTCi_WriteRawAlarm1Async(void)



{

                    /* WARNING: Could not recover jumptable at 0x023312a8. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_023312ac/*0x0232FDF9*/)(0x24);

  return;

}





/* RTCi_WriteRawDateTimeAsync @ 0x0232FE60 */



void RTCi_WriteRawDateTimeAsync(void)



{

                    /* WARNING: Could not recover jumptable at 0x023312b4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_023312b8/*0x0232FDF9*/)(0x20);

  return;

}





/* RTCi_ReadRawDateTimeAsync @ 0x0232FE6C */



void RTCi_ReadRawDateTimeAsync(void)



{

                    /* WARNING: Could not recover jumptable at 0x023312c0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_023312c4/*0x0232FDF9*/)(0x10);

  return;

}




