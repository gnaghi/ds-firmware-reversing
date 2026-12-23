/* ARM9 GUI - 644 functions decompiled from arm9gui.bin */
/* Function names and addresses: real (rebased) Ghidra names, set by tools/progress/rename_legacy.py (2026-10-10). */
/* BIOS functions renamed, HW registers & FW settings annotated */

/* gui_main @ 0x02358B20 */



/* WARNING: Unknown calling convention -- yet parameter storage is locked */



void gui_main(void)



{

  int *sysinfo;

  int state_current [3];

  

  sysinfo = (int *)bios_get_sysinfo();

  bios_vblank_wait();

  state_current[0] = 0;

  state_current[2] = 0;

  gui_hw_init();

  if (*sysinfo << 0x17 < 0) {

    state_current[1] = 0xe;

  }

  else {

    state_current[1] = 1;

    bios_ds_phat_init();

  }

  menu_first_init();

  bios_setup_irq();

  do {

    bios_vblank_wait();

    bios_read_input();

    bios_display_sync();

    bios_get_sprite_sys();

    bios_display_sync();

    bios_update_rtc();

    bios_per_frame_update();

    bios_post_frame();

    if (*sysinfo << 0x17 < 0) {

      guide_update();

    }

    else {

      bios_ds_phat_per_frame();

    }

    gui_pre_dispatch();

    gui_screen_dispatch(state_current);

    bios_end_frame();

  } while( true );

}





/* gui_screen_dispatch @ 0x02358BA0 */



void gui_screen_dispatch(int *state)



{

  int next_screen;

  

  if ((state[1] != 0) && (state[2] == 0)) {

    *state = state[1];

    bios_vblank_wait();

    gui_screen_common_init();

    switch(*state) {

    case 1:

      screen1_menu_init();

      break;

    case 2:

      screen2_agb_lcd_init();

      break;

    case 4:

      screen4_language_init();

      break;

    case 5:

      screen5_color_init();

      break;

    case 6:

      screen6_touch_calib_init();

      break;

    case 7:

      screen7_nickname_init();

      break;

    case 8:

      screen8_message_init();

      break;

    case 9:

      screen9_alarm_init();

      break;

    case 10:

      screen10_time_init();

      break;

    case 0xb:

      screen11_date_init();

      break;

    case 0xc:

      screen12_birthday_init();

      break;

    case 0xd:

      screen13_startup_mode_init();

      break;

    case 0xe:

      screen14_setup_start_init();

      break;

    case 0xf:

      screen15_setup_intro_init();

    }

    state[1] = 0;

    state[2] = 1;

  }

  next_screen = state[2];

  if (next_screen == 1) {

    next_screen = 0;

    gui_screen_common_enter();

    switch(*state) {

    case 1:

      next_screen = screen1_menu_enter();

      break;

    case 2:

      next_screen = screen2_agb_lcd_enter();

      break;

    case 4:

      next_screen = screen4_language_enter();

      break;

    case 5:

      next_screen = screen5_color_enter();

      break;

    case 6:

      next_screen = screen6_touch_calib_enter();

      break;

    case 7:

      next_screen = screen7_nickname_enter();

      break;

    case 8:

      next_screen = screen8_message_enter();

      break;

    case 9:

      next_screen = screen9_alarm_enter();

      break;

    case 10:

      next_screen = screen10_time_enter();

      break;

    case 0xb:

      next_screen = screen11_date_enter();

      break;

    case 0xc:

      next_screen = screen12_birthday_enter();

      break;

    case 0xd:

      next_screen = screen13_startup_mode_enter();

      break;

    case 0xe:

      next_screen = screen14_setup_start_enter();

      break;

    case 0xf:

      next_screen = screen15_setup_intro_enter();

    }

    if (next_screen != 0) {

      state[2] = 2;

    }

  }

  else if (next_screen == 2) {

    gui_screen_common_run();

    switch(*state) {

    case 1:

      next_screen = screen1_menu_run();

      state[1] = next_screen;

      break;

    case 2:

      next_screen = screen2_agb_lcd_run();

      state[1] = next_screen;

      break;

    case 4:

      next_screen = screen4_language_run();

      state[1] = next_screen;

      break;

    case 5:

      next_screen = screen5_color_run();

      state[1] = next_screen;

      break;

    case 6:

      next_screen = screen6_touch_calib_run();

      state[1] = next_screen;

      break;

    case 7:

      next_screen = screen7_nickname_run();

      state[1] = next_screen;

      break;

    case 8:

      next_screen = screen8_message_run();

      state[1] = next_screen;

      break;

    case 9:

      next_screen = screen9_alarm_run();

      state[1] = next_screen;

      break;

    case 10:

      next_screen = screen10_time_run();

      state[1] = next_screen;

      break;

    case 0xb:

      next_screen = screen11_date_run();

      state[1] = next_screen;

      break;

    case 0xc:

      next_screen = screen12_birthday_run();

      state[1] = next_screen;

      break;

    case 0xd:

      next_screen = screen13_startup_mode_run();

      state[1] = next_screen;

      break;

    case 0xe:

      next_screen = screen14_setup_start_run();

      state[1] = next_screen;

      break;

    case 0xf:

      next_screen = screen15_setup_intro_run();

      state[1] = next_screen;

    }

    if (state[1] != 0) {

      state[2] = 3;

    }

  }

  else if (next_screen == 3) {

    next_screen = 0;

    gui_screen_common_leave();

    switch(*state) {

    case 1:

      next_screen = screen1_menu_leave();

      break;

    case 2:

      next_screen = screen2_agb_lcd_leave();

      break;

    case 4:

      next_screen = screen4_language_leave();

      break;

    case 5:

      next_screen = screen5_color_leave();

      break;

    case 6:

      next_screen = screen6_touch_calib_leave();

      break;

    case 7:

      next_screen = screen7_nickname_leave();

      break;

    case 8:

      next_screen = screen8_message_leave();

      break;

    case 9:

      next_screen = screen9_alarm_leave();

      break;

    case 10:

      next_screen = screen10_time_leave();

      break;

    case 0xb:

      next_screen = screen11_date_leave();

      break;

    case 0xc:

      next_screen = screen12_birthday_leave();

      break;

    case 0xd:

      next_screen = screen13_startup_mode_leave();

      break;

    case 0xe:

      next_screen = screen14_setup_start_leave();

      break;

    case 0xf:

      next_screen = screen15_setup_intro_leave();

    }

    if (next_screen != 0) {

      state[2] = 0;

    }

  }

  return;

}





/* gui_hw_init @ 0x02358E7C */



void gui_hw_init(void)



{

  int *sysinfo;

  undefined4 vram_handle;

  int theme_pal_addr;

  byte fav_color_byte;

  ushort *reg_sub_bg0cnt;

  

  fav_color_byte = *DAT_0200041c/*FW_FAV_COLOR*/;

  sysinfo = (int *)bios_get_sysinfo();

  bios_hw_init_display(1,DAT_02000420/*0x02358F75*/);

  reg_sub_bg0cnt = DAT_02000424/*REG_SUB_BG0CNT*/;

  *DAT_02000424 = *DAT_02000424 & 0x43 | 0x10;

  *DAT_02000428/*REG_SUB_BG0HOFS*/ = 0;

  *reg_sub_bg0cnt = *reg_sub_bg0cnt & 0xfffc | 3;

  *DAT_02000430/*REG_SUB_BG1HOFS*/ = DAT_0200042c;

  bios_get_resource();

  bios_init_bg_system();

  vram_handle = bios_get_resource();

  bios_setup_bg_data(vram_handle,DAT_02000434/*0x023C0ED8*/);

  bios_dma_copy16(DAT_02000438/*0x023BC320*/,0,DAT_0200043c/*0x023BC520*/ - DAT_02000438);

  bios_dma_copy32(DAT_02000440/*0x023BBB20*/,0,DAT_02000444/*0x023BBD20*/ - DAT_02000440);

  bios_dma_copy32(DAT_02000448/*0x02372EC0*/,0,2);

  theme_pal_addr = DAT_0200044c/*0x023BC720*/ + (fav_color_byte & 0xf) * 0x20;

  bios_dma_copy16(theme_pal_addr,DAT_02000450,0x20);

  bios_dma_copy32(theme_pal_addr,DAT_02000450,0x20);

  gui_clear_vblank_funcs();

  if (*sysinfo << 0x17 < 0) {

    bios_set_brightness(0x25,0x29,2);

    settings_clear_owner();

  }

  else {

    bios_set_brightness(0x25,0x29,6);

    bios_ds_phat_display();

  }

  return;

}





/* gui_vblank_intr @ 0x02358F74 */



void gui_vblank_intr(void)



{

  int ctx;

  int i;

  

  *(uint *)(DAT_0200048c + DAT_02000490) = *(uint *)(DAT_0200048c + DAT_02000490) | 1;

  bios_free_vram();

  bios_power_standby();

  ctx = DAT_02000494/*0x02373AA0*/;

  for (i = 0; i < *(int *)(ctx + 0x20); i = i + 1) {

    (**(code **)(ctx + i * 4))();

  }

  return;

}





/* gui_add_vblank_func @ 0x02358FB8 */



void gui_add_vblank_func(undefined4 param_1)



{

  int ctx;

  int iVar2;

  

  ctx = DAT_020004a8/*0x02373AA0*/;

  iVar2 = *(int *)(DAT_020004a8 + 0x20);

  *(int *)(DAT_020004a8 + 0x20) = iVar2 + 1;

  *(undefined4 *)(ctx + iVar2 * 4) = param_1;

  return;

}





/* gui_clear_vblank_funcs @ 0x02358FCC */



void gui_clear_vblank_funcs(void)



{

  int ctx;

  int i;

  

  ctx = DAT_020004c0/*0x02373AA0*/;

  i = 0;

  do {

    *(undefined4 *)(ctx + i * 4) = 0;

    i = i + 1;

  } while (i < 8);

  *(undefined4 *)(ctx + 0x20) = 0;

  return;

}





/* screen1_menu_leave @ 0x02358FE4 */



int screen1_menu_leave(void)



{

  int result;

  

  result = 0;

  if (*(int *)(DAT_02000514/*0x02373BC4*/ + 0x5c) == 0) {

    menu_leave_scroll(DAT_02000518/*0x02373AC4*/);

  }

  else {

    result = menu_leave_to_screen(DAT_02000518);

  }

  menu_cursor_step(DAT_0200051c/*0x02373BF8*/,DAT_02000518,*(undefined4 *)(DAT_02000514 + 0x54));

  menu_update_frames(DAT_02000518);

  menu_draw_items(DAT_02000518);

  if (result != 0) {

    *DAT_02000520/*REG_SUB_DISPCNT*/ = *DAT_02000520 & DAT_02000524 | DAT_02000528;

  }

  return result;

}





/* screen1_menu_run @ 0x0235904C */



int screen1_menu_run(void)



{

  int touch;

  int result;

  

  result = 0;

  bios_update_input(DAT_02000610/*0x02373BEC*/,DAT_02000614/*0x023A4890*/);

  switch(*(undefined4 *)(DAT_02000618/*0x02373BC4*/ + 0x20)) {

  case 0:

  case 1:

  case 0xb:

    result = menu_groups_input(DAT_0200061c/*0x02373AC4*/);

    break;

  case 2:

    menu_open_options_group(DAT_0200061c);

    break;

  case 3:

    result = menu_options_group_input(DAT_0200061c);

    break;

  case 4:

    menu_close_options_group(DAT_0200061c);

    break;

  case 5:

    menu_open_date_group(DAT_0200061c);

    break;

  case 6:

    result = menu_date_group_input(DAT_0200061c);

    break;

  case 7:

    menu_close_date_group(DAT_0200061c);

    break;

  case 8:

    menu_open_user_group(DAT_0200061c);

    break;

  case 9:

    result = menu_user_group_input(DAT_0200061c);

    break;

  case 10:

    menu_close_user_group(DAT_0200061c);

    break;

  case 0xc:

    menu_power_off_ask(DAT_0200061c);

    break;

  case 0xd:

    menu_power_off_fade(DAT_0200061c);

  }

  menu_cursor_step(DAT_02000620/*0x02373BF8*/,DAT_0200061c,*(undefined4 *)(DAT_02000618 + 0x54));

  touch = bios_check_touch();

  if (touch == 0) {

    menu_update_frames(DAT_0200061c);

  }

  menu_draw_items(DAT_0200061c);

  if (result != 0) {

    bios_play_sfx(0x1a);

    bios_hide_sprites();

    touch = DAT_02000618;

    *(undefined4 *)(DAT_02000618 + 0x5c) = 0;

    *(undefined4 *)(touch + 0x58) = 0;

  }

  return result;

}





/* screen1_menu_enter @ 0x02359144 */



int screen1_menu_enter(void)



{

  int transition_done;

  

  transition_done = 0;

  if (*(int *)(DAT_02000678/*0x02373BC4*/ + 0x20) == 1) {

    transition_done = menu_enter_slide(DAT_0200067c/*0x02373AC4*/);

  }

  else if (*(int *)(DAT_02000678 + 0x58) == 0) {

    menu_enter_from_screen(DAT_0200067c);

  }

  else {

    transition_done = menu_enter_scroll(DAT_0200067c);

  }

  menu_cursor_step(DAT_02000680/*0x02373BF8*/,DAT_0200067c,*(undefined4 *)(DAT_02000678 + 0x54));

  menu_update_frames(DAT_0200067c);

  menu_draw_items(DAT_0200067c);

  if (transition_done != 0) {

    bios_disable_blend();

  }

  return transition_done;

}





/* screen1_menu_init @ 0x023591A4 */



void screen1_menu_init(void)



{

  int ctx;

  undefined4 anim_data;

  int *menu_item_table;

  ushort *reg_sub_bg1cnt;

  

  ctx = DAT_0200075c/*0x02373BC4*/;

  *(undefined4 *)(DAT_0200075c + 0x18) = 0;

  *(undefined4 *)(ctx + 0x24) = 0xffffffff;

  *(undefined4 *)(ctx + 0x58) = 0;

  *(undefined4 *)(ctx + 0x5c) = 0;

  bios_load_pal_set(DAT_02000760/*0x02373BEC*/);

  anim_data = DAT_02000764/*0x02373BF8*/;

  ctx = DAT_0200075c;

  menu_item_table = (int *)(DAT_0200075c + 0x54);

  *(undefined2 *)(DAT_0200075c + 0x34) = *(undefined2 *)(*menu_item_table + 4);

  *(undefined2 *)(ctx + 0x36) = *(undefined2 *)(*menu_item_table + 6);

  *(undefined4 *)(ctx + 0x38) = 0;

  *(undefined4 *)(ctx + 0x50) = 1;

  menu_cursor_set_path(anim_data,DAT_02000768/*0x02373AC4*/);

  if ((*(int *)(DAT_0200075c + 0x20) == 1) || (*(int *)(DAT_0200075c + 0x20) == 0xb)) {

    anim_data = 0x2a;

  }

  else {

    anim_data = 0x26;

  }

  bios_load_bg(0x23,0);

  bios_load_bg(anim_data,1);

  bios_setup_sub_disp();

  bios_setup_sub_disp2();

  reg_sub_bg1cnt = DAT_0200076c/*REG_SUB_BG1CNT*/;

  *DAT_0200076c = *DAT_0200076c & 0x43 | (ushort)DAT_02000770;

  *DAT_02000778/*REG_SUB_BG1HOFS*/ = DAT_02000774;

  *reg_sub_bg1cnt = *reg_sub_bg1cnt & 0xfffc | 2;

  *DAT_0200077c/*REG_SUB_DISPCNT*/ = *DAT_0200077c & DAT_02000780 | DAT_02000784;

  bios_dma_copy16(DAT_02000788/*0x023BC520*/,0,DAT_0200078c/*0x023BC720*/ - DAT_02000788);

  bios_dma_copy16(DAT_02000790/*0x023BC720*/ + (*DAT_02000794/*FW_FAV_COLOR*/ & 0xf) * 0x20,DAT_02000798,0x20);

  ctx = *(int *)(DAT_0200075c + 0x20);

  if (ctx == 3) {

    anim_data = 3;

  }

  else if (ctx == 6) {

    anim_data = 2;

  }

  else if (ctx == 9) {

    anim_data = 1;

  }

  else {

    anim_data = 0xe;

  }

  bios_set_fade_level(anim_data);

  return;

}





/* menu_first_init @ 0x023592BC */



void menu_first_init(void)



{

  int ctx;

  int ctx;

  int *piVar3;

  int iVar4;

  int iVar5;

  int i;

  int j;

  

  ctx = DAT_0200080c/*0x02372F04*/;

  ctx = DAT_02000808/*0x02373AC4*/;

  j = 0;

  i = 0;

  do {

    iVar4 = j * 0x14;

    iVar5 = ctx + iVar4;

    *(int *)(ctx + iVar4) = ctx + j * 0x24;

    iVar4 = *(int *)(ctx + iVar4);

    *(undefined2 *)(iVar5 + 4) = *(undefined2 *)(iVar4 + 8);

    *(undefined2 *)(iVar5 + 6) = *(undefined2 *)(iVar4 + 10);

    *(undefined4 *)(iVar5 + 0xc) = 0;

    iVar4 = DAT_02000808;

    j = j + 1;

  } while (j < 0xe);

  do {

    *(undefined4 *)(iVar4 + i * 0x14 + 0xc) = 1;

    ctx = DAT_02000810/*0x02373BC4*/;

    i = i + 1;

  } while (i < 4);

  *(undefined4 *)(DAT_02000810 + 0x20) = 1;

  *(int *)(ctx + 0x54) = iVar4;

  *(undefined4 *)(ctx + 0x1c) = 0;

  sysinfo = (int *)bios_get_sysinfo();

  if (-1 < *piVar3 << 0x17) {

    bios_play_sfx(0x2c);

  }

  return;

}





/* menu_draw_items @ 0x02359334 */



void menu_draw_items(int param_1)



{

  undefined4 uVar1;

  undefined4 *puVar2;

  int iVar3;

  int i;

  

  vram_handle = bios_get_resource();

  if (*(int *)(param_1 + DAT_020008cc) != 0) {

    bios_draw_text(uVar1,DAT_020008dc/*0x023C0ED8*/,DAT_020008e0/*0x023A4DFC*/,0xe,(int)*(short *)(param_1 + DAT_020008d0),

                    (int)*(short *)(param_1 + DAT_020008d4) + *(int *)(param_1 + DAT_020008d8) * 2,1

                   );

  }

  i = 0;

  do {

    puVar2 = (undefined4 *)(param_1 + i * 0x14);

    if (*(undefined4 **)(param_1 + DAT_020008e4) == puVar2) {

      iVar3 = *(int *)(param_1 + DAT_020008d8) << 1;

    }

    else {

      iVar3 = *(int *)(param_1 + DAT_020008d8);

    }

    if (puVar2[3] != 0) {

      if (puVar2[4] != 0) {

        bios_set_sprite_pos(uVar1,DAT_020008dc,DAT_020008e0,0xf,(int)*(short *)(puVar2 + 1),

                        *(short *)((int)puVar2 + 6) + iVar3,1,2);

      }

      bios_set_sprite_frame(uVar1,DAT_020008dc,DAT_020008e0,*(undefined4 *)*puVar2,

                      (int)*(short *)(puVar2 + 1),*(short *)((int)puVar2 + 6) + iVar3,puVar2[2],1,2)

      ;

    }

    i = i + 1;

  } while (i < 0xe);

  return;

}





/* menu_leave_to_screen @ 0x02359408 */



undefined4 menu_leave_to_screen(int param_1)



{

  uint uVar1;

  short quotient;

  int iVar3;

  undefined4 uVar4;

  

  result = 0;

  iVar3 = *(int *)(param_1 + DAT_0200096c);

  if (iVar3 == 0) {

    bios_dma_setup(DAT_02000970/*REG_SUB_BLDCNT*/,2,1,0x10,0);

    *(int *)(param_1 + DAT_0200096c) = *(int *)(param_1 + DAT_0200096c) + 1;

  }

  else if (iVar3 < 0x10) {

    quotient = bios_div(iVar3 << 4,0xf);

    *DAT_02000974/*REG_SUB_BLDALPHA*/ = 0x10U - quotient | quotient << 8;

    iVar3 = bios_div(*(int *)(param_1 + DAT_0200096c) << 4,0xf);

    uVar1 = DAT_02000978;

    *DAT_0200097c/*REG_SUB_BG0HOFS*/ = iVar3 << 0x10 & DAT_02000978;

    *DAT_02000980/*REG_SUB_BG1HOFS*/ = (iVar3 + 0x19) * 0x10000 & uVar1 | 0x11;

    *(int *)(param_1 + DAT_0200096c) = *(int *)(param_1 + DAT_0200096c) + 1;

  }

  else {

    *(int *)(param_1 + DAT_0200096c) = 0;

    result = 1;

  }

  return result;

}





/* menu_leave_scroll @ 0x023594A4 */



int menu_leave_scroll(int param_1)



{

  short sVar1;

  int iVar2;

  undefined4 uVar3;

  int result;

  

  result = 0;

  iVar2 = *(int *)(param_1 + DAT_02000a10);

  if (iVar2 == 0) {

    bios_dma_setup(DAT_02000a14/*REG_SUB_BLDCNT*/,0,2,0x10,0);

    *(int *)(param_1 + DAT_02000a10) = *(int *)(param_1 + DAT_02000a10) + 1;

  }

  else if (iVar2 < 0x10) {

    sVar1 = bios_div(iVar2 << 4,0xf);

    *DAT_02000a18/*REG_SUB_BLDALPHA*/ = 0x10U - sVar1 | sVar1 << 8;

    quotient = bios_div(*(int *)(param_1 + DAT_02000a10) * -0x40,0xf);

    *(undefined4 *)(param_1 + DAT_02000a1c) = quotient;

    *(int *)(param_1 + DAT_02000a10) = *(int *)(param_1 + DAT_02000a10) + 1;

  }

  else {

    do {

      *(undefined4 *)(param_1 + result * 0x14 + 0xc) = 0;

      result = result + 1;

    } while (result < 0xe);

    *(undefined4 *)(param_1 + DAT_02000a20) = 0;

    *(undefined4 *)(param_1 + DAT_02000a10) = 0;

    result = 1;

    *(undefined4 *)(param_1 + DAT_02000a24) = 1;

  }

  return result;

}





/* menu_enter_scroll @ 0x02359548 */



undefined4 menu_enter_scroll(int param_1)



{

  ushort uVar1;

  int i;

  undefined4 quotient;

  

  result = 0;

  i = *(int *)(param_1 + DAT_02000abc);

  if (i == 0) {

    bios_dma_setup(DAT_02000ac0/*REG_SUB_BLDCNT*/,0,2,0,0x10);

    i = 0;

    do {

      *(undefined4 *)(param_1 + i * 0x14 + 0xc) = 1;

      i = i + 1;

    } while (i < 0xe);

    *(undefined4 *)(param_1 + DAT_02000ac4) = 1;

    *(int *)(param_1 + DAT_02000abc) = *(int *)(param_1 + DAT_02000abc) + 1;

  }

  else if (i < 0x10) {

    quotient = bios_div(i << 4,0xf);

    *DAT_02000ac8/*REG_SUB_BLDALPHA*/ = quotient | (0x10 - quotient) * 0x100;

    i = bios_div(*(int *)(param_1 + DAT_02000abc) * -0x40,0xf);

    *(int *)(param_1 + DAT_02000acc) = -0x40 - i;

    *(int *)(param_1 + DAT_02000abc) = *(int *)(param_1 + DAT_02000abc) + 1;

  }

  else {

    *(int *)(param_1 + DAT_02000abc) = 0;

    result = 1;

    *(undefined4 *)(param_1 + DAT_02000ad0) = 1;

  }

  return result;

}





/* menu_enter_from_screen @ 0x023595F4 */



undefined4 menu_enter_from_screen(int param_1)



{

  uint quotient;

  ushort uVar2;

  int i;

  undefined4 result;

  

  result = 0;

  i = *(int *)(param_1 + DAT_02000b78);

  if (i == 0) {

    bios_dma_setup(DAT_02000b7c/*REG_SUB_BLDCNT*/,2,1,0,0x10);

    i = 0;

    do {

      *(undefined4 *)(param_1 + i * 0x14 + 0xc) = 0;

      i = i + 1;

    } while (i < 0xe);

    *(undefined4 *)(param_1 + DAT_02000b80) = 0;

    *(int *)(param_1 + DAT_02000b78) = *(int *)(param_1 + DAT_02000b78) + 1;

  }

  else if (i < 0x10) {

    quotient = bios_div(i << 4,0xf);

    *DAT_02000b84/*REG_SUB_BLDALPHA*/ = quotient | (0x10 - quotient) * 0x100;

    i = bios_div(*(int *)(param_1 + DAT_02000b78) << 4,0xf);

    uVar1 = DAT_02000b88;

    *DAT_02000b8c/*REG_SUB_BG0HOFS*/ = (-i + 0x10) * 0x10000 & DAT_02000b88;

    *DAT_02000b90/*REG_SUB_BG1HOFS*/ = (-i + 0x29) * 0x10000 & uVar1 | 0x11;

    *(int *)(param_1 + DAT_02000b78) = *(int *)(param_1 + DAT_02000b78) + 1;

  }

  else {

    *(int *)(param_1 + DAT_02000b78) = 0;

    result = 1;

    *(undefined4 *)(param_1 + DAT_02000b94) = 1;

  }

  return result;

}





/* menu_enter_slide @ 0x023596B8 */



int menu_enter_slide(int param_1)



{

  int iVar1;

  int iVar2;

  int iVar3;

  int i;

  

  iVar3 = 1;

  i = 0;

  do {

    iVar2 = param_1 + i * 0x14;

    iVar1 = *(int *)(param_1 + i * 0x14);

    if (*(short *)(iVar1 + 0xe) < *(short *)(iVar2 + 6)) {

      *(short *)(iVar2 + 6) = *(short *)(iVar2 + 6) + -8;

      iVar3 = 0;

    }

    else if (*(short *)(iVar2 + 4) < *(short *)(iVar1 + 0xc)) {

      *(short *)(iVar2 + 4) = *(short *)(iVar2 + 4) + 8;

      iVar3 = 0;

    }

    i = i + 1;

  } while (i < 4);

  if (iVar3 != 0) {

    i = 0;

    do {

      *(undefined4 *)(param_1 + i * 0x14 + 0x5c) = 1;

      i = i + 1;

    } while (i < 10);

    *(undefined4 *)(DAT_02000c0c/*0x02373BC4*/ + 0x20) = 0;

  }

  return iVar3;

}





/* menu_power_off_fade @ 0x02359730 */



void menu_power_off_fade(int param_1)



{

  int *piVar1;

  undefined4 uVar2;

  

  piVar1 = (int *)(param_1 + DAT_02000c4c);

  *piVar1 = *piVar1 + 1;

  if (*piVar1 < 0x1f) {

    quotient = bios_div(*piVar1 * -0x10,0x1e);

    bios_write_scroll_pair(DAT_02000c50,quotient);

    bios_write_scroll_pair(DAT_02000c54,quotient);

  }

  else {

    bios_crc16();

  }

  return;

}





/* menu_power_off_ask @ 0x02359778 */



void menu_power_off_ask(int param_1)



{

  int iVar1;

  

  touch = bios_check_touch();

  if (touch == 0) {

    *(undefined4 *)(param_1 + DAT_02000cbc) = 0;

  }

  else {

    touch = bios_check_lid_closed();

    if (touch == 0) {

      touch = bios_check_transition(0);

      if (touch == 0) {

        touch = bios_check_transition(1);

        if (touch != 0) {

          bios_play_sfx(0x20);

          bios_load_bg(0x23,0);

          bios_load_bg(0x2a,1);

          bios_touch_released();

        }

      }

      else {

        bios_play_sfx(0x1c);

        *(undefined4 *)(param_1 + DAT_02000cc0) = 0;

        *(undefined4 *)(param_1 + DAT_02000cbc) = 0xd;

      }

    }

  }

  return;

}





/* menu_close_user_group @ 0x023597E4 */



void menu_close_user_group(int param_1)



{

  int iVar1;

  

  iVar1 = menu_items_close(param_1 + 200,4,param_1 + 200);

  if (i != 0) {

    i = 0;

    do {

      *(undefined4 *)(param_1 + i * 0x14 + 0xd4) = 0;

      i = i + 1;

    } while (i < 4);

    *(undefined4 *)(param_1 + DAT_02000cf8) = 0;

  }

  return;

}





/* menu_user_group_input @ 0x0235981C */



undefined4 menu_user_group_input(int *param_1)



{

  int i;

  int iVar2;

  undefined4 result;

  

  result = 0;

  iVar2 = (int)param_1 + DAT_02000ec0;

  anim_done = bios_check_anim_done(iVar2,*(undefined4 *)(param_1[10] + 4));

  if ((((anim_done == 0) && (anim_done = bios_check_transition(1), anim_done == 0)) &&

      (anim_done = menu_down_on(param_1,10), anim_done == 0)) &&

     ((anim_done = menu_down_on(param_1,0xb), anim_done == 0 &&

      (anim_done = menu_down_on(param_1,0xc), anim_done == 0)))) {

    anim_done = bios_check_anim_done(iVar2,*(undefined4 *)(*param_1 + 4));

    if (anim_done == 0) {

      anim_done = bios_check_anim_done(iVar2,*(undefined4 *)(param_1[5] + 4));

      if (anim_done == 0) {

        anim_done = bios_check_anim_done(iVar2,*(undefined4 *)(param_1[0xf] + 4));

        if (anim_done == 0) {

          anim_done = bios_check_anim_done(iVar2,*(undefined4 *)(param_1[0x32] + 4));

          if ((anim_done == 0) && (anim_done = menu_ok_on(param_1,10), anim_done == 0)) {

            anim_done = bios_check_anim_done(iVar2,*(undefined4 *)(param_1[0x37] + 4));

            if ((anim_done == 0) && (anim_done = menu_ok_on(param_1,0xb), anim_done == 0)) {

              anim_done = bios_check_anim_done(iVar2,*(undefined4 *)(param_1[0x3c] + 4));

              if ((anim_done == 0) && (anim_done = menu_ok_on(param_1,0xc), anim_done == 0)) {

                anim_done = bios_check_anim_done(iVar2,*(undefined4 *)

                                               (*(int *)((int)param_1 + DAT_02000ed0) + 4));

                if ((anim_done == 0) && (anim_done = menu_ok_on(param_1,0xd), anim_done == 0)) {

                  menu_move_selection(param_1);

                }

                else {

                  bios_set_fade_level(7);

                  *(int *)((int)param_1 + DAT_02000ec4) = (int)param_1 + DAT_02000ed0;

                  result = 5;

                }

              }

              else {

                bios_set_fade_level(8);

                *(int **)((int)param_1 + DAT_02000ec4) = param_1 + 0x3c;

                result = 8;

              }

            }

            else {

              bios_set_fade_level(6);

              *(int **)((int)param_1 + DAT_02000ec4) = param_1 + 0x37;

              result = 0xc;

            }

          }

          else {

            bios_set_fade_level(5);

            *(int **)((int)param_1 + DAT_02000ec4) = param_1 + 0x32;

            result = 7;

          }

        }

        else {

          bios_play_sfx(0x25);

          bios_set_fade_level(0xe);

          *(int **)((int)param_1 + DAT_02000ec4) = param_1 + 0xf;

          *(undefined4 *)((int)param_1 + DAT_02000ec8) = 10;

          *(undefined4 *)((int)param_1 + DAT_02000ecc) = 0xb;

        }

      }

      else {

        bios_play_sfx(0x25);

        bios_set_fade_level(0xe);

        *(int **)((int)param_1 + DAT_02000ec4) = param_1 + 5;

        *(undefined4 *)((int)param_1 + DAT_02000ec8) = 10;

        *(undefined4 *)((int)param_1 + DAT_02000ecc) = 5;

      }

    }

    else {

      bios_play_sfx(0x25);

      bios_set_fade_level(0xe);

      *(int **)((int)param_1 + DAT_02000ec4) = param_1;

      *(undefined4 *)((int)param_1 + DAT_02000ec8) = 10;

      *(undefined4 *)((int)param_1 + DAT_02000ecc) = 2;

    }

  }

  else {

    bios_play_sfx(0x25);

    bios_set_fade_level(0xe);

    bios_load_bg(0x2a,1);

    *(int **)((int)param_1 + DAT_02000ec4) = param_1 + 10;

    *(undefined4 *)((int)param_1 + DAT_02000ec8) = 10;

  }

  return result;

}





/* menu_open_user_group @ 0x023599F4 */



void menu_open_user_group(int param_1)



{

  int iVar1;

  

  iVar1 = menu_items_open(param_1 + 200,4);

  if (iVar1 != 0) {

    *(undefined4 *)(param_1 + DAT_02000ef0) = 9;

  }

  return;

}





/* menu_close_date_group @ 0x02359A14 */



void menu_close_date_group(int param_1)



{

  int i;

  

  i = menu_items_close(param_1 + 0x8c,3,param_1 + 0x8c);

  if (i != 0) {

    i = 0;

    do {

      *(undefined4 *)(param_1 + i * 0x14 + 0x98) = 0;

      i = i + 1;

    } while (i < 3);

    *(undefined4 *)(param_1 + DAT_02000f28) = 0;

  }

  return;

}





/* menu_date_group_input @ 0x02359A4C */



undefined4 menu_date_group_input(int *param_1)



{

  int anim_done;

  int iVar2;

  undefined4 uVar3;

  

  uVar3 = 0;

  iVar2 = (int)param_1 + DAT_020010b4;

  anim_done = bios_check_anim_done(iVar2,*(undefined4 *)(param_1[5] + 4));

  if ((((anim_done == 0) && (anim_done = bios_check_transition(1), anim_done == 0)) &&

      (anim_done = menu_down_on(param_1,7), anim_done == 0)) &&

     (anim_done = menu_down_on(param_1,9), anim_done == 0)) {

    anim_done = bios_check_anim_done(iVar2,*(undefined4 *)(*param_1 + 4));

    if (anim_done == 0) {

      anim_done = bios_check_anim_done(iVar2,*(undefined4 *)(param_1[10] + 4));

      if (anim_done == 0) {

        anim_done = bios_check_anim_done(iVar2,*(undefined4 *)(param_1[0xf] + 4));

        if (anim_done == 0) {

          anim_done = bios_check_anim_done(iVar2,*(undefined4 *)(param_1[0x23] + 4));

          if ((anim_done == 0) && (anim_done = menu_ok_on(param_1,7), anim_done == 0)) {

            anim_done = bios_check_anim_done(iVar2,*(undefined4 *)(param_1[0x28] + 4));

            if ((anim_done == 0) && (anim_done = menu_ok_on(param_1,8), anim_done == 0)) {

              anim_done = bios_check_anim_done(iVar2,*(undefined4 *)(param_1[0x2d] + 4));

              if ((anim_done == 0) && (anim_done = menu_ok_on(param_1,9), anim_done == 0)) {

                menu_move_selection(param_1);

              }

              else {

                bios_set_fade_level(10);

                *(int **)((int)param_1 + DAT_020010b8) = param_1 + 0x2d;

                uVar3 = 10;

              }

            }

            else {

              bios_set_fade_level(9);

              *(int **)((int)param_1 + DAT_020010b8) = param_1 + 0x28;

              uVar3 = 0xb;

            }

          }

          else {

            bios_set_fade_level(0xb);

            *(int **)((int)param_1 + DAT_020010b8) = param_1 + 0x23;

            uVar3 = 9;

          }

        }

        else {

          bios_play_sfx(0x25);

          bios_set_fade_level(0xe);

          *(int **)((int)param_1 + DAT_020010b8) = param_1 + 0xf;

          *(undefined4 *)((int)param_1 + DAT_020010bc) = 7;

          *(undefined4 *)((int)param_1 + DAT_020010c0) = 0xb;

        }

      }

      else {

        bios_play_sfx(0x25);

        bios_set_fade_level(0xe);

        *(int **)((int)param_1 + DAT_020010b8) = param_1 + 10;

        *(undefined4 *)((int)param_1 + DAT_020010bc) = 7;

        *(undefined4 *)((int)param_1 + DAT_020010c0) = 8;

      }

    }

    else {

      bios_play_sfx(0x25);

      bios_set_fade_level(0xe);

      *(int **)((int)param_1 + DAT_020010b8) = param_1;

      *(undefined4 *)((int)param_1 + DAT_020010bc) = 7;

      *(undefined4 *)((int)param_1 + DAT_020010c0) = 2;

    }

  }

  else {

    bios_play_sfx(0x25);

    bios_set_fade_level(0xe);

    bios_load_bg(0x2a,1);

    *(int **)((int)param_1 + DAT_020010b8) = param_1 + 5;

    *(undefined4 *)((int)param_1 + DAT_020010bc) = 7;

  }

  return uVar3;

}





/* menu_open_date_group @ 0x02359BE4 */



void menu_open_date_group(int param_1)



{

  int iVar1;

  

  iVar1 = menu_items_open(param_1 + 0x8c,3);

  if (iVar1 != 0) {

    *(undefined4 *)(param_1 + DAT_020010e0) = 6;

  }

  return;

}





/* menu_close_options_group @ 0x02359C04 */



void menu_close_options_group(int param_1)



{

  int iVar1;

  

  iVar1 = menu_items_close(param_1 + 0x50,3,param_1 + 0x50);

  if (iVar1 != 0) {

    iVar1 = 0;

    do {

      *(undefined4 *)(param_1 + iVar1 * 0x14 + 0x5c) = 0;

      iVar1 = iVar1 + 1;

    } while (iVar1 < 3);

    *(undefined4 *)(param_1 + DAT_02001114) = 0;

  }

  return;

}





/* menu_options_group_input @ 0x02359C38 */



undefined4 menu_options_group_input(int *param_1)



{

  int iVar1;

  int iVar2;

  undefined4 uVar3;

  

  uVar3 = 0;

  iVar2 = (int)param_1 + DAT_02001294;

  iVar1 = bios_check_anim_done(iVar2,*(undefined4 *)(*param_1 + 4));

  if ((((iVar1 == 0) && (iVar1 = bios_check_transition(1), iVar1 == 0)) &&

      (iVar1 = menu_down_on(param_1,4), iVar1 == 0)) &&

     (iVar1 = menu_down_on(param_1,5), iVar1 == 0)) {

    iVar1 = bios_check_anim_done(iVar2,*(undefined4 *)(param_1[5] + 4));

    if (iVar1 == 0) {

      iVar1 = bios_check_anim_done(iVar2,*(undefined4 *)(param_1[10] + 4));

      if (iVar1 == 0) {

        iVar1 = bios_check_anim_done(iVar2,*(undefined4 *)(param_1[0xf] + 4));

        if (iVar1 == 0) {

          iVar1 = bios_check_anim_done(iVar2,*(undefined4 *)(param_1[0x14] + 4));

          if ((iVar1 == 0) && (iVar1 = menu_ok_on(param_1,4), iVar1 == 0)) {

            iVar1 = bios_check_anim_done(iVar2,*(undefined4 *)(param_1[0x19] + 4));

            if ((iVar1 == 0) && (iVar1 = menu_ok_on(param_1,5), iVar1 == 0)) {

              iVar1 = bios_check_anim_done(iVar2,*(undefined4 *)(param_1[0x1e] + 4));

              if ((iVar1 == 0) && (iVar1 = menu_ok_on(param_1,6), iVar1 == 0)) {

                menu_move_selection(param_1);

              }

              else {

                bios_set_fade_level(0x10);

                *(int **)((int)param_1 + DAT_02001298) = param_1 + 0x1e;

                uVar3 = 0xd;

              }

            }

            else {

              bios_set_fade_level(0xc);

              *(int **)((int)param_1 + DAT_02001298) = param_1 + 0x19;

              uVar3 = 2;

            }

          }

          else {

            bios_set_fade_level(0xd);

            *(int **)((int)param_1 + DAT_02001298) = param_1 + 0x14;

            uVar3 = 4;

          }

        }

        else {

          bios_play_sfx(0x25);

          bios_set_fade_level(0xe);

          *(int **)((int)param_1 + DAT_02001298) = param_1 + 0xf;

          *(undefined4 *)((int)param_1 + DAT_0200129c) = 4;

          *(undefined4 *)((int)param_1 + DAT_020012a0) = 0xb;

        }

      }

      else {

        bios_play_sfx(0x25);

        bios_set_fade_level(0xe);

        *(int **)((int)param_1 + DAT_02001298) = param_1 + 10;

        *(undefined4 *)((int)param_1 + DAT_0200129c) = 4;

        *(undefined4 *)((int)param_1 + DAT_020012a0) = 8;

      }

    }

    else {

      bios_play_sfx(0x25);

      bios_set_fade_level(0xe);

      *(int **)((int)param_1 + DAT_02001298) = param_1 + 5;

      *(undefined4 *)((int)param_1 + DAT_0200129c) = 4;

      *(undefined4 *)((int)param_1 + DAT_020012a0) = 5;

    }

  }

  else {

    bios_play_sfx(0x25);

    bios_set_fade_level(0xe);

    bios_load_bg(0x2a,1);

    *(int **)((int)param_1 + DAT_02001298) = param_1;

    *(undefined4 *)((int)param_1 + DAT_0200129c) = 4;

  }

  return uVar3;

}





/* menu_open_options_group @ 0x02359DC4 */



void menu_open_options_group(int param_1)



{

  int iVar1;

  

  iVar1 = menu_items_open(param_1 + 0x50,3);

  if (iVar1 != 0) {

    *(undefined4 *)(param_1 + DAT_020012c0) = 3;

  }

  return;

}





/* menu_groups_input @ 0x02359DE4 */



undefined4 menu_groups_input(int *param_1)



{

  int iVar1;

  int iVar2;

  undefined4 uVar3;

  

  uVar3 = 0;

  iVar2 = (int)param_1 + DAT_0200149c;

  if ((((*(int *)((int)param_1 + DAT_020014a0) == 2) ||

       (iVar1 = bios_check_anim_done(i,*(undefined4 *)(*param_1 + 4)), iVar1 != 0)) ||

      (iVar1 = menu_ok_on(param_1,0), iVar1 != 0)) ||

     (iVar1 = menu_up_on(param_1,0), iVar1 != 0)) {

    bios_play_sfx(0x24);

    bios_set_fade_level(3);

    bios_load_bg(0x26,1);

    i = 0;

    do {

      param_1[i * 5 + 0x17] = 1;

      i = i + 1;

    } while (i < 3);

    *(int **)((int)param_1 + DAT_020014a8) = param_1 + *DAT_020014a4/*0x02372EC4*/ * 5;

    *(undefined4 *)((int)param_1 + DAT_020014ac) = 2;

  }

  else if (((*(int *)((int)param_1 + DAT_020014a0) == 5) ||

           (iVar1 = bios_check_anim_done(i,*(undefined4 *)(param_1[5] + 4)), iVar1 != 0)) ||

          ((iVar1 = menu_ok_on(param_1,1), iVar1 != 0 ||

           (iVar1 = menu_up_on(param_1,1), iVar1 != 0)))) {

    bios_play_sfx(0x24);

    bios_set_fade_level(2);

    bios_load_bg(0x26,1);

    i = 0;

    do {

      param_1[i * 5 + 0x26] = 1;

      i = i + 1;

    } while (i < 3);

    *(int **)((int)param_1 + DAT_020014a8) = param_1 + DAT_020014a4[1] * 5;

    *(undefined4 *)((int)param_1 + DAT_020014ac) = 5;

  }

  else if (((*(int *)((int)param_1 + DAT_020014a0) == 8) ||

           (iVar1 = bios_check_anim_done(i,*(undefined4 *)(param_1[10] + 4)), iVar1 != 0)) ||

          ((iVar1 = menu_ok_on(param_1,2), iVar1 != 0 ||

           (iVar1 = menu_up_on(param_1,2), iVar1 != 0)))) {

    bios_play_sfx(0x24);

    bios_set_fade_level(1);

    bios_load_bg(0x26,1);

    i = 0;

    do {

      param_1[i * 5 + 0x35] = 1;

      i = i + 1;

    } while (i < 4);

    *(int **)((int)param_1 + DAT_020014a8) = param_1 + DAT_020014a4[2] * 5;

    *(undefined4 *)((int)param_1 + DAT_020014ac) = 8;

  }

  else if (((*(int *)((int)param_1 + DAT_020014a0) == 0xb) ||

           (i = bios_check_anim_done(i,*(undefined4 *)(param_1[0xf] + 4)), i != 0)) ||

          (i = menu_ok_on(param_1,3), i != 0)) {

    *(undefined4 *)((int)param_1 + DAT_020014ac) = 0xb;

    bios_set_fade_level(4);

    *(int **)((int)param_1 + DAT_020014a8) = param_1 + DAT_020014a4[3] * 5;

    uVar3 = 6;

  }

  else {

    i = bios_check_transition(1);

    if (i == 0) {

      menu_move_selection(param_1);

    }

    else {

      bios_play_sfx(0x1a);

      bios_load_bg(0x25,0);

      bios_load_bg(0x27,1);

      bios_load_cell_screen(0x48,1);

      *(undefined4 *)((int)param_1 + DAT_020014ac) = 0xc;

    }

  }

  *(undefined4 *)((int)param_1 + DAT_020014a0) = 0xffffffff;

  return uVar3;

}





/* menu_items_close @ 0x02359FD0 */



int menu_items_close(int param_1,int param_2,int param_3)



{

  short sVar1;

  int i;

  int iVar3;

  int i;

  int iVar5;

  

  iVar2 = 1;

  for (i = 0; i < param_2; i = i + 1) {

    iVar3 = param_1 + i * 0x14;

    if (*(short *)(iVar3 + 4) < *(short *)(param_3 + 4)) {

      *(short *)(iVar3 + 4) = *(short *)(iVar3 + 4) + 8;

      result = 0;

    }

    else if (*(short *)(param_3 + 4) < *(short *)(iVar3 + 4)) {

      *(short *)(iVar3 + 4) = *(short *)(iVar3 + 4) + -8;

      result = 0;

    }

    else if (*(short *)(iVar3 + 6) < *(short *)(param_3 + 6)) {

      *(short *)(iVar3 + 6) = *(short *)(iVar3 + 6) + 8;

      result = 0;

    }

  }

  if (result != 0) {

    for (i = 0; i < param_2; i = i + 1) {

      iVar5 = param_1 + i * 0x14;

      iVar3 = *(int *)(param_1 + i * 0x14);

      sVar1 = *(short *)(iVar3 + 8);

      if (*(short *)(iVar5 + 4) < sVar1) {

        *(short *)(iVar5 + 4) = *(short *)(iVar5 + 4) + 8;

        result = 0;

      }

      else if (sVar1 < *(short *)(iVar5 + 4)) {

        *(short *)(iVar5 + 4) = *(short *)(iVar5 + 4) + -8;

        result = 0;

      }

      else if (*(short *)(iVar5 + 6) < *(short *)(iVar3 + 10)) {

        *(short *)(iVar5 + 6) = *(short *)(iVar5 + 6) + 8;

        result = 0;

      }

    }

  }

  return result;

}





/* menu_items_open @ 0x0235A094 */



undefined4 menu_items_open(int param_1,int param_2)



{

  short sVar1;

  short sVar2;

  int iVar3;

  int i;

  undefined4 uVar5;

  int j;

  

  uVar5 = 1;

  for (j = 0; j < param_2; j = j + 1) {

    i = param_1 + iVar6 * 0x14;

    iVar3 = *(int *)(param_1 + iVar6 * 0x14);

    if (*(short *)(iVar3 + 0xe) < *(short *)(iVar4 + 6)) {

      *(short *)(iVar4 + 6) = *(short *)(iVar4 + 6) + -8;

      result = 0;

    }

    else {

      sVar1 = *(short *)(iVar3 + 0xc);

      sVar2 = *(short *)(iVar4 + 4);

      if (sVar2 < sVar1) {

        *(short *)(iVar4 + 4) = sVar2 + 8;

        result = 0;

      }

      else if (sVar1 < sVar2) {

        *(short *)(iVar4 + 4) = sVar2 + -8;

        result = 0;

      }

    }

  }

  return result;

}





/* menu_update_frames @ 0x0235A0FC */



void menu_update_frames(int param_1)



{

  bool bVar1;

  bool bVar2;

  uint uVar3;

  int iVar4;

  int iVar5;

  int iVar6;

  int *piVar7;

  int iVar8;

  

  iVar5 = *(int *)(param_1 + DAT_02001708);

  iVar4 = *(int *)(param_1 + DAT_0200170c);

  bVar2 = true;

  if (8 < *(int *)(param_1 + DAT_02001710) - 2U) {

    bVar1 = false;

    uVar3 = *(int *)(param_1 + DAT_02001714) - 2;

    if ((uVar3 < 7) && ((1 << (uVar3 & 0xff) & 0x49U) != 0)) {

      bVar1 = true;

    }

    if (!bVar1) {

      bVar2 = false;

    }

  }

  i = 0;

  do {

    piVar7 = (int *)(param_1 + i * 0x14);

    iVar6 = *(int *)(param_1 + i * 0x14);

    piVar7[4] = 0;

    if ((iVar5 == iVar4) && (iVar4 == *(int *)(*piVar7 + 4))) {

      piVar7[2] = (uint)*(ushort *)(DAT_02001718/*0x02372EE4*/ + *(int *)(iVar6 + 0x10) * 8 + 2);

    }

    else if (iVar5 == *(int *)(*piVar7 + 4)) {

      piVar7[2] = (uint)*(ushort *)(DAT_02001718 + *(int *)(iVar6 + 0x10) * 8 + 2);

      piVar7[4] = 1;

    }

    else if (bVar2) {

      if (*(int *)(*piVar7 + 0x10) == *(int *)(**(int **)(param_1 + DAT_0200171c) + 0x10)) {

        piVar7[2] = (uint)*(ushort *)(DAT_02001718 + *(int *)(iVar6 + 0x10) * 8 + 4);

      }

      else {

        piVar7[2] = (uint)*(ushort *)(DAT_02001718 + *(int *)(iVar6 + 0x10) * 8 + 6);

      }

    }

    else {

      piVar7[2] = (uint)*(ushort *)(DAT_02001718 + *(int *)(iVar6 + 0x10) * 8);

    }

    i = i + 1;

  } while (i < 4);

  i = 0;

  do {

    piVar7 = (int *)(param_1 + 0x50 + i * 0x14);

    iVar6 = *(int *)(param_1 + 0x50 + i * 0x14);

    piVar7[4] = 0;

    if ((iVar5 == iVar4) && (iVar4 == *(int *)(*piVar7 + 4))) {

      piVar7[2] = (uint)*(ushort *)(DAT_02001718 + *(int *)(iVar6 + 0x10) * 8 + 2);

    }

    else if (iVar5 == *(int *)(*piVar7 + 4)) {

      piVar7[2] = (uint)*(ushort *)(DAT_02001718 + *(int *)(iVar6 + 0x10) * 8 + 2);

      piVar7[4] = 1;

    }

    else {

      piVar7[2] = (uint)*(ushort *)(DAT_02001718 + *(int *)(iVar6 + 0x10) * 8);

    }

    i = i + 1;

  } while (i < 10);

  return;

}





/* menu_cursor_step @ 0x0235A240 */



void menu_cursor_step(short *param_1,undefined4 param_2,int param_3)



{

  short sVar1;

  bool bVar2;

  short *psVar3;

  

  if (*(int *)(param_1 + 2) != param_3) {

    menu_cursor_set_path();

  }

  if ((*(int *)(param_1 + 0xc) != 4) &&

     (psVar3 = *(short **)(param_1 + *(int *)(param_1 + 0xc) * 2 + 4), psVar3 != (short *)0x0)) {

    bVar2 = true;

    sVar1 = *param_1;

    if (sVar1 < *psVar3) {

      *param_1 = sVar1 + 8;

      bVar2 = false;

    }

    else if (*psVar3 < sVar1) {

      *param_1 = sVar1 + -8;

      bVar2 = false;

    }

    else {

      sVar1 = param_1[1];

      if (sVar1 < psVar3[1]) {

        param_1[1] = sVar1 + 8;

        bVar2 = false;

      }

      else if (psVar3[1] < sVar1) {

        param_1[1] = sVar1 + -8;

        bVar2 = false;

      }

    }

    if (bVar2) {

      *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;

    }

  }

  return;

}





/* menu_cursor_set_path @ 0x0235A2B0 */



void menu_cursor_set_path(int param_1,int param_2,int *param_3)



{

  int *piVar1;

  int *piVar2;

  uint uVar3;

  int i;

  int iVar5;

  int iVar6;

  

  i = 0;

  do {

    *(undefined4 *)(param_1 + i * 4 + 8) = 0;

    i = i + 1;

  } while (i < 4);

  *(undefined4 *)(param_1 + 0x18) = 0;

  piVar1 = *(int **)(param_1 + 4);

  if (piVar1 == (int *)0x0) {

    *(int *)(param_1 + 8) = *param_3 + 0xc;

    *(int **)(param_1 + 4) = param_3;

  }

  else {

    iVar4 = *(int *)(*param_3 + 0x10);

    if (*(int *)(*piVar1 + 0x10) == iVar4) {

      *(int *)(param_1 + 8) = *(int *)(param_2 + *(int *)(DAT_02001864/*0x02372EC4*/ + iVar4 * 4) * 0x14) + 0xc;

      *(int *)(param_1 + 0xc) = *param_3 + 0xc;

      *(int **)(param_1 + 4) = param_3;

    }

    else {

      iVar5 = *(int *)(*piVar1 + 0x10) * 4;

      piVar2 = (int *)(param_2 + *(int *)(DAT_02001868/*0x02372ED4*/ + iVar5) * 0x14);

      iVar6 = *(int *)(DAT_02001868 + iVar4 * 4);

      iVar4 = *(int *)(DAT_02001864 + iVar4 * 4);

      if (piVar2 != piVar1) {

        *(int *)(param_1 + 8) = *(int *)(param_2 + *(int *)(DAT_02001864 + iVar5) * 0x14) + 0xc;

      }

      uVar3 = (uint)(piVar2 != piVar1);

      *(int *)(param_1 + uVar3 * 4 + 8) = *piVar2 + 0xc;

      *(int *)(param_1 + (uVar3 + 1) * 4 + 8) = *(int *)(param_2 + iVar6 * 0x14) + 0xc;

      if ((int *)(param_2 + *(int *)(DAT_02001868 + *(int *)(*param_3 + 0x10) * 4) * 0x14) !=

          param_3) {

        *(int *)(param_1 + (uVar3 + 2) * 4 + 8) = *(int *)(param_2 + iVar4 * 0x14) + 0xc;

      }

      *(int **)(param_1 + 4) = param_3;

    }

  }

  return;

}





/* menu_down_on @ 0x0235A38C */



undefined4 menu_down_on(int param_1,int param_2)



{

  int btn;

  undefined4 result;

  

  btn = bios_check_button(0x80);

  if ((btn == 0) || (*(int *)(param_1 + DAT_0200189c) != param_1 + param_2 * 0x14)) {

    result = 0;

  }

  else {

    result = 1;

  }

  return result;

}





/* menu_up_on @ 0x0235A3C0 */



undefined4 menu_up_on(int param_1,int param_2)



{

  int btn;

  undefined4 result;

  

  btn = bios_check_button(0x40);

  if ((btn == 0) || (*(int *)(param_1 + DAT_020018d0) != param_1 + param_2 * 0x14)) {

    result = 0;

  }

  else {

    result = 1;

  }

  return result;

}





/* menu_ok_on @ 0x0235A3F4 */



undefined4 menu_ok_on(int param_1,int param_2)



{

  int trans_done;

  undefined4 result;

  

  trans_done = bios_check_transition(0);

  if ((trans_done == 0) || (*(int *)(param_1 + DAT_02001904) != param_1 + param_2 * 0x14)) {

    result = 0;

  }

  else {

    result = 1;

  }

  return result;

}





/* menu_move_selection @ 0x0235A428 */



int menu_move_selection(int param_1)



{

  int iVar1;

  int iVar2;

  

  iVar2 = 0;

  if ((*(int *)(**(int **)(param_1 + DAT_020019e0) + 0x14) == -1) ||

     (iVar1 = bios_check_button(0x40), iVar1 == 0)) {

    if ((*(int *)(**(int **)(param_1 + DAT_020019e0) + 0x18) == -1) ||

       (iVar1 = bios_check_button(0x80), iVar1 == 0)) {

      if ((*(int *)(**(int **)(param_1 + DAT_020019e0) + 0x1c) == -1) ||

         (iVar1 = bios_check_button(0x20), iVar1 == 0)) {

        if ((*(int *)(**(int **)(param_1 + DAT_020019e0) + 0x20) != -1) &&

           (iVar1 = bios_check_button(0x10), iVar1 != 0)) {

          *(int *)(param_1 + DAT_020019e0) =

               param_1 + *(int *)(**(int **)(param_1 + DAT_020019e0) + 0x20) * 0x14;

          iVar2 = 1;

        }

      }

      else {

        *(int *)(param_1 + DAT_020019e0) =

             param_1 + *(int *)(**(int **)(param_1 + DAT_020019e0) + 0x1c) * 0x14;

        iVar2 = 1;

      }

    }

    else {

      *(int *)(param_1 + DAT_020019e0) =

           param_1 + *(int *)(**(int **)(param_1 + DAT_020019e0) + 0x18) * 0x14;

      iVar2 = 1;

    }

  }

  else {

    *(int *)(param_1 + DAT_020019e0) =

         param_1 + *(int *)(**(int **)(param_1 + DAT_020019e0) + 0x14) * 0x14;

    iVar2 = 1;

  }

  if (iVar2 != 0) {

    bios_play_sfx(0x1d);

  }

  return iVar2;

}





/* screen2_agb_lcd_leave @ 0x0235A504 */



int screen2_agb_lcd_leave(void)



{

  int iVar1;

  

  iVar1 = 0;

  if (*(int *)(DAT_02001a20/*0x02373C24*/ + 0xc) == 2) {

    agblcd_leave_fade();

  }

  else if (*(int *)(DAT_02001a20 + 0xc) == 3) {

    iVar1 = agblcd_leave_slide();

  }

  agblcd_draw();

  if (iVar1 != 0) {

    *DAT_02001a24/*REG_SUB_DISPCNT*/ = *DAT_02001a24 & DAT_02001a28 | DAT_02001a2c;

  }

  return iVar1;

}





/* screen2_agb_lcd_run @ 0x0235A550 */



int screen2_agb_lcd_run(void)



{

  int iVar1;

  int iVar2;

  int iVar3;

  

  iVar3 = 0;

  iVar2 = *(int *)(DAT_02001a84/*0x023730FC*/ + *(int *)(DAT_02001a80/*0x02373C24*/ + 4) * 4);

  iVar1 = *(int *)(DAT_02001a80 + 0x18);

  if (iVar1 < iVar2) {

    *(int *)(DAT_02001a80 + 0x18) = iVar1 + 0x10;

  }

  else if (iVar2 < iVar1) {

    *(int *)(DAT_02001a80 + 0x18) = iVar1 + -0x10;

  }

  if (*(int *)(DAT_02001a80 + 8) == 0) {

    agblcd_input();

  }

  else if (*(int *)(DAT_02001a80 + 8) == 1) {

    iVar3 = agblcd_wait_message();

  }

  agblcd_draw();

  if (iVar3 != 0) {

    bios_hide_sprites();

  }

  return iVar3;

}





/* screen2_agb_lcd_enter @ 0x0235A5A8 */



int screen2_agb_lcd_enter(void)



{

  int iVar1;

  

  iVar1 = 0;

  if (*(int *)(DAT_02001abc/*0x02373C24*/ + 0xc) == 0) {

    agblcd_enter_fade();

  }

  else if (*(int *)(DAT_02001abc + 0xc) == 1) {

    iVar1 = agblcd_enter_slide();

  }

  agblcd_draw();

  if (iVar1 != 0) {

    bios_disable_blend();

  }

  return iVar1;

}





/* screen2_agb_lcd_init @ 0x0235A5E0 */



void screen2_agb_lcd_init(void)



{

  undefined4 sprite_sys;

  int scroll_offset;

  ushort *bgcnt_ptr;

  int ctx;

  int gba_flag;

  

  bios_memset_struct(0,DAT_02001b90/*0x02373C24*/,0x84);

  ctx = DAT_02001b90;

  gba_flag = (int)((uint)*DAT_02001b94/*FW_LANG_FLAGS*/ << 0x1c) >> 0x1f;

  scroll_offset = -gba_flag;

  *(int *)(DAT_02001b90 + 4) = scroll_offset;

  sprite_sys = DAT_02001b98;

  *(undefined4 *)(ctx + 0x10) = DAT_02001b98;

  *(undefined4 *)(ctx + 0x14) = sprite_sys;

  *(undefined4 *)(ctx + 0x18) = *(undefined4 *)(DAT_02001b9c/*0x023730FC*/ + gba_flag * -4);

  if (scroll_offset == 0) {

    *(undefined4 *)(ctx + 0x1c) = 0;

  }

  else {

    *(undefined4 *)(ctx + 0x1c) = 0x38;

  }

  gba_flag = DAT_02001b90;

  *(undefined4 *)(DAT_02001b90 + 0x24) = 1;

  *(undefined4 *)(gba_flag + 0x28) = 1;

  bgcnt_ptr = DAT_02001ba0/*REG_SUB_BG2CNT*/;

  *DAT_02001ba0 = *DAT_02001ba0 & 0x43 | (ushort)DAT_02001ba4;

  *bgcnt_ptr = *bgcnt_ptr & 0xfffc | 1;

  *DAT_02001ba8/*REG_SUB_BG2HOFS*/ = 0;

  bgcnt_ptr = DAT_02001bac/*REG_SUB_BG3CNT*/;

  *DAT_02001bac = *DAT_02001bac & 0x43 | (ushort)DAT_02001bb0;

  *bgcnt_ptr = *bgcnt_ptr & 0xfffc | 1;

  *DAT_02001bb4 = 0;

  *DAT_02001bb8/*REG_SUB_DISPCNT*/ = *DAT_02001bb8 & DAT_02001bbc | DAT_02001bc0;

  bios_dma_setup(DAT_02001bc4/*REG_SUB_BLDCNT*/,8,1,0,0x10);

  sprite_sys = bios_get_sprite_sys();

  ctx = DAT_02001bcc/*0x0237310C*/;

  gba_flag = DAT_02001bc8/*0x02373C50*/;

  scroll_offset = 0;

  do {

    bios_create_sprite(sprite_sys,gba_flag + scroll_offset * 0x2c,DAT_02001bd0/*0x023A610C*/,

                    *(undefined4 *)(ctx + scroll_offset * 4));

    scroll_offset = scroll_offset + 1;

  } while (scroll_offset < 2);

  bios_load_bg(0x1f,0);

  bios_load_bg(0x27,1);

  return;

}





/* agblcd_leave_slide @ 0x0235A6F4 */



bool agblcd_leave_slide(void)



{

  short quotient;

  int iVar2;

  

  iVar2 = *DAT_02001c10/*0x02373C24*/ + 1;

  *DAT_02001c10 = iVar2;

  if (0xf >= iVar2) {

    quotient = bios_div(iVar2 * 0x10,0xf);

    *DAT_02001c14/*REG_SUB_BLDALPHA*/ = 0x10U - quotient | sVar1 << 8;

    DAT_02001c10[4] = DAT_02001c10[4] + DAT_02001c18;

  }

  return 0xf < iVar2;

}





/* agblcd_leave_fade @ 0x0235A73C */



void agblcd_leave_fade(void)



{

  int *piVar1;

  short quotient;

  int iVar3;

  

  iVar3 = *DAT_02001c78/*0x02373C24*/ + 1;

  *DAT_02001c78 = iVar3;

  if (iVar3 < 0x10) {

    quotient = bios_div(iVar3 * 0x10,0xf);

    *DAT_02001c7c/*REG_SUB_BLDALPHA*/ = 0x10U - quotient | quotient << 8;

  }

  else {

    *DAT_02001c80/*REG_SUB_DISPCNT*/ = *DAT_02001c80 & DAT_02001c84 | DAT_02001c88;

    bios_dma_setup(DAT_02001c8c/*REG_SUB_BLDCNT*/,8,1,0x10,0);

    piVar1 = DAT_02001c78;

    DAT_02001c78[9] = 1;

    piVar1[10] = 0;

    *piVar1 = 0;

    piVar1[3] = 3;

  }

  return;

}





/* agblcd_wait_message @ 0x0235A7B0 */



bool agblcd_wait_message(void)



{

  int touch;

  

  touch = bios_check_touch();

  return touch == 0;

}





/* agblcd_input @ 0x0235A7C8 */



void agblcd_input(void)



{

  int input_result;

  undefined4 tx;

  undefined4 ty;

  int button_state;

  int prev_selected;

  int touch_hit_item;

  

  touch_hit_item = -1;

  prev_selected = *(int *)(DAT_02001d8c/*0x02373C24*/ + 4);

  input_result = bios_get_touch_state();

  if (input_result == 1) {

    tx = bios_get_touch_x();

    ty = bios_get_touch_y();

    touch_hit_item = bios_touch_hit_test(DAT_02001d90/*0x023A4A9C*/,tx,ty);

  }

  button_state = bios_check_button(0x40);

  input_result = DAT_02001d8c;

  if (((button_state == 0) && (touch_hit_item != 0)) && (touch_hit_item != 3)) {

    button_state = bios_check_button(0x80);

    input_result = DAT_02001d8c;

    if ((button_state != 0) || (touch_hit_item - 1U < 2)) {

      *(undefined4 *)(DAT_02001d8c + 0x1c) = 0x38;

      *(undefined4 *)(input_result + 4) = 1;

    }

  }

  else {

    *(undefined4 *)(DAT_02001d8c + 0x1c) = 0;

    *(undefined4 *)(input_result + 4) = 0;

  }

  if (prev_selected != *(int *)(DAT_02001d8c + 4)) {

    bios_play_sfx(0x1d);

  }

  input_result = bios_check_transition(0);

  if (input_result == 0) {

    input_result = bios_check_transition(1);

    if (input_result != 0) {

      bios_play_sfx(0x20);

      *(undefined4 *)(DAT_02001d8c + 8) = 1;

    }

  }

  else {

    *DAT_02001d94 = 0;

    *DAT_02001d98/*FW_LANG_FLAGS*/ = *DAT_02001d98 & 0xfff7 | (ushort)((*(uint *)(DAT_02001d8c + 4) & 1) << 3);

    bios_fw_save(DAT_02001d9c/*FW_VERSION*/);

    bios_load_cell_screen(*(undefined4 *)(DAT_02001da0/*0x02373104*/ + *(int *)(DAT_02001d8c + 4) * 4),0);

    *(undefined4 *)(DAT_02001d8c + 8) = 1;

    bios_play_sfx(0x1b);

    bios_clear_screen();

    bios_setup_main_disp();

  }

  return;

}





/* agblcd_enter_slide @ 0x0235A8C4 */



undefined4 agblcd_enter_slide(void)



{

  int *ctx;

  ushort uVar2;

  int iVar3;

  undefined4 uVar4;

  

  ctx = DAT_02001df8/*0x02373C24*/;

  uVar4 = 0;

  iVar3 = *DAT_02001df8 + 1;

  *DAT_02001df8 = iVar3;

  if ((iVar3 < 0x10) || (DAT_02001dfc < ctx[5])) {

    if (iVar3 < 0x10) {

      uVar2 = bios_div(iVar3 * 0x10,0xf);

      *DAT_02001e00/*REG_SUB_BLDALPHA*/ = quotient | (0x10 - quotient) * 0x100;

    }

    DAT_02001df8[5] = DAT_02001e04 * DAT_02001df8[5] >> 0xc;

  }

  else {

    ctx[9] = 0;

    piVar1[5] = 0;

    *piVar1 = 0;

    piVar1[3] = 2;

    uVar4 = 1;

  }

  return uVar4;

}





/* agblcd_enter_fade @ 0x0235A928 */



void agblcd_enter_fade(void)



{

  int *piVar1;

  ushort quotient;

  int iVar3;

  

  piVar1 = DAT_02001e78/*0x02373C24*/;

  iVar3 = *DAT_02001e78 + 1;

  *DAT_02001e78 = iVar3;

  if ((iVar3 < 0x10) || (DAT_02001e7c < piVar1[4])) {

    if (iVar3 < 0x10) {

      quotient = bios_div(iVar3 * 0x10,0xf);

      *DAT_02001e80/*REG_SUB_BLDALPHA*/ = uVar2 | (0x10 - uVar2) * 0x100;

    }

    DAT_02001e78[4] = DAT_02001e84 * DAT_02001e78[4] >> 0xc;

  }

  else {

    *DAT_02001e88/*REG_SUB_DISPCNT*/ = *DAT_02001e88 & DAT_02001e8c | DAT_02001e90;

    bios_dma_setup(DAT_02001e94/*REG_SUB_BLDCNT*/,4,9,0,0x10);

    piVar1 = DAT_02001e78;

    DAT_02001e78[8] = 1;

    piVar1[4] = 0;

    *piVar1 = 0;

    piVar1[3] = 1;

  }

  return;

}





/* agblcd_draw @ 0x0235A9B8 */



void agblcd_draw(void)



{

  uint uVar1;

  undefined4 uVar2;

  int iVar3;

  int iVar4;

  int iVar5;

  bool bVar6;

  undefined4 local_20;

  undefined4 local_1c;

  

  iVar4 = *(int *)(DAT_02001fa4/*0x02373C24*/ + 0x14) >> 0xc;

  iVar3 = *(int *)(DAT_02001fa4 + 0x10) >> 0xc;

  bVar6 = *(int *)(DAT_02001fa4 + 0x24) != 0;

  if (*(int *)(DAT_02001fa4 + 4) == 0) {

    local_20 = 0xf;

    local_1c = 2;

  }

  else {

    local_20 = 2;

    local_1c = 0xf;

  }

  if (*(int *)(DAT_02001fa4 + 0x20) != 0) {

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar2,DAT_02001fa8/*0x023C0ED8*/,DAT_02001fac/*0x023A548C*/,4,iVar4,iVar3 + *(int *)(DAT_02001fa4 + 0x18),

                    0xffffffff,bVar6);

    i = 0;

    do {

      bios_set_oam_pos(DAT_02001fb0/*0x02373C50*/ + i * 0x2c,iVar4,iVar3,0,bVar6);

      i = i + 1;

    } while (i < 2);

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar2,DAT_02001fa8,DAT_02001fac,0,iVar4,iVar3,local_20,bVar6);

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar2,DAT_02001fa8,DAT_02001fac,1,iVar4,iVar3,local_1c,bVar6);

    if (*(int *)(DAT_02001fa4 + 0x28) != 0) {

      vram_handle = bios_get_resource();

      bios_set_sprite_anim(uVar2,DAT_02001fa8,DAT_02001fac,2,0,iVar3,local_20,bVar6);

      vram_handle = bios_get_resource();

      bios_set_sprite_anim(uVar2,DAT_02001fa8,DAT_02001fac,3,0,iVar3,local_1c,bVar6);

    }

  }

  uVar1 = DAT_02001fb4;

  *DAT_02001fb8/*REG_SUB_BG2HOFS*/ = *(int *)(DAT_02001fa4 + 0x1c) * -0x10000 & DAT_02001fb4;

  *DAT_02001fbc = iVar3 * -0x10000 & uVar1;

  return;

}





/* screen4_language_leave @ 0x0235AAE0 */



undefined4 screen4_language_leave(void)



{

  int *piVar1;

  short quotient;

  int iVar3;

  int iVar4;

  undefined4 uVar5;

  

  uVar5 = 0;

  if (*DAT_02002010/*0x02373CA8*/ < 0xf) {

    iVar3 = *DAT_02002010 + 1;

    *DAT_02002010 = iVar3;

    quotient = bios_div(iVar3 * 0x10,0xf);

    *DAT_02002014/*REG_SUB_BLDALPHA*/ = 0x10U - quotient | quotient << 8;

    iVar3 = DAT_02002018;

    piVar1 = DAT_02002010;

    i = 0;

    do {

      piVar1[i * 0xe + 6] = piVar1[i * 0xe + 6] + iVar3;

      i = i + 1;

    } while (i < 6);

  }

  else {

    uVar5 = 1;

  }

  language_draw();

  return uVar5;

}





/* screen4_language_run @ 0x0235AB3C */



int screen4_language_run(void)



{

  short sVar1;

  short sVar2;

  int iVar3;

  int *piVar4;

  int iVar5;

  

  iVar5 = 0;

  iVar3 = *(int *)(DAT_020020b8/*0x02373CA8*/ + 0xc) * 0x20;

  sVar1 = *(short *)(DAT_020020bc/*0x02373144*/ + iVar3);

  sVar2 = *(short *)(DAT_020020b8 + 8);

  if (sVar2 < sVar1) {

    *(short *)(DAT_020020b8 + 8) = sVar2 + 0x20;

  }

  else if (sVar1 < sVar2) {

    *(short *)(DAT_020020b8 + 8) = sVar2 + -0x20;

  }

  else {

    sVar1 = *(short *)(DAT_020020c0/*0x02373146*/ + iVar3);

    sVar2 = *(short *)(DAT_020020b8 + 10);

    if (sVar2 < sVar1) {

      *(short *)(DAT_020020b8 + 10) = sVar2 + 0xc;

    }

    else if (sVar1 < sVar2) {

      *(short *)(DAT_020020b8 + 10) = sVar2 + -0xc;

    }

  }

  if (*(int *)(DAT_020020c4/*0x02373DA8*/ + 0x60) == 0) {

    language_input();

  }

  else if (*(int *)(DAT_020020c4 + 0x60) == 1) {

    iVar5 = language_wait_message();

  }

  if (iVar5 != 0) {

    bios_hide_sprites();

    bios_dma_setup(DAT_020020c8/*REG_SUB_BLDCNT*/,2,1,0x10,0);

    sysinfo = (int *)bios_get_sysinfo();

    if (*piVar4 << 0x17 < 0) {

      guide_go_to_step(3);

      bios_clear_screen();

    }

  }

  language_draw();

  return iVar5;

}





/* screen4_language_enter @ 0x0235ABEC */



undefined4 screen4_language_enter(void)



{

  undefined4 *puVar1;

  int iVar2;

  undefined4 uVar3;

  int iVar4;

  int iVar5;

  undefined4 uVar6;

  

  uVar6 = 0;

  if ((int)DAT_02002154/*0x02373CA8*/[1] < 3) {

    iVar4 = language_slide_pair();

    puVar1 = DAT_02002154;

    if (iVar4 != 0) {

      *DAT_02002154 = 0;

      iVar4 = DAT_02002158/*0x02373CB8*/;

      *(undefined4 *)(DAT_02002158 + puVar1[1] * 0x70) = 0;

      *(undefined4 *)(iVar4 + (puVar1[1] * 2 + 1) * 0x38) = 0;

      iVar4 = DAT_0200215c/*0x02373CC0*/;

      *(undefined4 *)(DAT_0200215c + puVar1[1] * 0x70) = 0;

      *(undefined4 *)(iVar4 + (puVar1[1] * 2 + 1) * 0x38) = 0;

      iVar5 = puVar1[1] + 1;

      puVar1[1] = iVar5;

      ctx = DAT_02002160/*0x02373CBC*/;

      if (iVar5 != 3) {

        *(undefined4 *)(DAT_02002160 + iVar5 * 0x70) = 1;

        *(undefined4 *)(ctx + (puVar1[1] * 2 + 1) * 0x38) = 1;

        uVar3 = DAT_02002164;

        *(undefined4 *)(iVar4 + puVar1[1] * 0x70) = DAT_02002164;

        *(undefined4 *)(iVar4 + (puVar1[1] * 2 + 1) * 0x38) = uVar3;

      }

    }

  }

  else {

    *DAT_02002154 = 0;

    uVar6 = 1;

  }

  language_draw();

  return uVar6;

}





/* screen4_language_init @ 0x0235AC88 */



void screen4_language_init(void)



{

  undefined4 current_lang;

  int *sysinfo;

  int entry_offset;

  int ctx;

  int i;

  

  bios_memset_struct(0,DAT_02002238/*0x02373CA8*/,DAT_0200223c);

  current_lang = language_button_of(*DAT_02002240/*FW_LANG_FLAGS*/ & 7);

  ctx = DAT_02002238;

  *(undefined4 *)(DAT_02002238 + 0xc) = current_lang;

  current_lang = DAT_02002244;

  i = 0;

  do {

    entry_offset = ctx + i * 0x38;

    *(undefined4 *)(entry_offset + 0x14) = 1;

    *(undefined4 *)(entry_offset + 0x18) = current_lang;

    i = i + 1;

  } while (i < 2);

  entry_offset = *(int *)(ctx + 0xc) * 0x20;

  i = DAT_02002248/*0x02373144*/ + entry_offset;

  *(undefined2 *)(ctx + 8) = *(undefined2 *)(DAT_02002248 + entry_offset);

  *(undefined2 *)(ctx + 10) = *(undefined2 *)(i + 2);

  bios_dma_setup(DAT_0200224c/*REG_SUB_BLDCNT*/,0,1,0,0x10);

  *DAT_02002250/*REG_SUB_DISPCNT*/ = *DAT_02002250 & DAT_02002254 | DAT_02002258;

  sprite_sys = bios_get_sprite_sys();

  ctx = 0;

  do {

    *(undefined4 *)(DAT_02002238 + ctx * 0x38 + 0x10) = 1;

    bios_create_sprite(current_lang,DAT_0200225c/*0x02373CC4*/ + ctx * 0x38,DAT_02002260/*0x023A612C*/,

                    (int)*(short *)(DAT_02002248 + ctx * 0x20 + 8));

    ctx = ctx + 1;

  } while (ctx < 6);

  sysinfo = (int *)bios_get_sysinfo();

  if (*sysinfo << 0x17 < 0) {

    bios_setup_main_disp();

    bios_load_bg(0x22,0);

    bios_setup_sub_disp();

  }

  else {

    bios_load_bg(0x1f,0);

    bios_load_bg(0x27,1);

  }

  return;

}





/* language_input @ 0x0235AD84 */



void language_input(void)



{

  int iVar1;

  int *piVar2;

  int touch_state;

  undefined4 tx;

  undefined4 ty;

  int iVar6;

  int iVar7;

  int iVar8;

  int iVar9;

  

  iVar8 = -1;

  sysinfo = (int *)bios_get_sysinfo();

  iVar9 = *(int *)(DAT_020023e4/*0x02373CA8*/ + 0xc);

  touch_state = bios_get_touch_state();

  if (touch_state == 1) {

    tx = bios_get_touch_x();

    ty = bios_get_touch_y();

    hit_idx = bios_touch_hit_test(DAT_020023e8/*0x023A4ABC*/,tx,ty);

  }

  ctx = DAT_020023ec/*0x02373144*/;

  touch_state = DAT_020023e4;

  i = 0;

  do {

    iVar6 = ctx + i * 0x20;

    if (hit_idx == *(short *)(iVar6 + 6)) {

      *(undefined4 *)(touch_state + 0xc) = *(undefined4 *)(iVar6 + 0xc);

    }

    i = i + 1;

  } while (i < 6);

  touch_state = bios_check_button(0x40);

  if (touch_state != 0) {

    touch_state = *(int *)(DAT_020023f0/*0x02373154*/ + *(int *)(DAT_020023e4 + 0xc) * 0x20);

    if (touch_state != -1) {

      *(int *)(DAT_020023e4 + 0xc) = touch_state;

      goto LAB_0200232e;

    }

  }

  touch_state = bios_check_button(0x80);

  if (touch_state != 0) {

    touch_state = *(int *)(DAT_020023f4/*0x02373158*/ + *(int *)(DAT_020023e4 + 0xc) * 0x20);

    if (touch_state != -1) {

      *(int *)(DAT_020023e4 + 0xc) = touch_state;

      goto LAB_0200232e;

    }

  }

  touch_state = bios_check_button(0x20);

  if (touch_state != 0) {

    touch_state = *(int *)(DAT_020023f8/*0x0237315C*/ + *(int *)(DAT_020023e4 + 0xc) * 0x20);

    if (touch_state != -1) {

      *(int *)(DAT_020023e4 + 0xc) = touch_state;

      goto LAB_0200232e;

    }

  }

  touch_state = bios_check_button(0x10);

  if (touch_state != 0) {

    touch_state = *(int *)(DAT_020023fc/*0x02373160*/ + *(int *)(DAT_020023e4 + 0xc) * 0x20);

    if (touch_state != -1) {

      *(int *)(DAT_020023e4 + 0xc) = touch_state;

    }

  }

LAB_0200232e:

  if (iVar9 != *(int *)(DAT_020023e4 + 0xc)) {

    bios_play_sfx(0x1d);

  }

  touch_state = bios_check_transition(0);

  if (touch_state != 0) {

    tx = language_of_button(*(undefined4 *)(DAT_020023e4 + 0xc));

    *DAT_02002400 = 0;

    *DAT_02002404/*FW_LANG_FLAGS*/ = *DAT_02002404 & 0xfff8 | (ushort)tx & 7;

    bios_fw_save(DAT_02002408/*FW_VERSION*/);

    bios_get_glyph_width(tx);

    bios_phat_brightness();

    if (*piVar2 << 0x17 < 0) {

      bios_set_text_pos();

      bios_load_cell_screen(0x44,2);

      *(undefined4 *)(DAT_0200240c/*0x02373DA8*/ + 0x60) = 1;

    }

    else {

      bios_load_cell_screen((int)*(short *)(DAT_02002410/*0x0237314E*/ + *(int *)(DAT_020023e4 + 0xc) * 0x20),0);

      *(undefined4 *)(DAT_0200240c + 0x60) = 1;

    }

    bios_clear_screen();

    bios_setup_main_disp();

    bios_play_sfx(0x1b);

  }

  touch_state = bios_check_transition(1);

  if ((touch_state != 0) && (bios_play_sfx(0x20), -1 < *piVar2 << 0x17)) {

    *(undefined4 *)(DAT_0200240c + 0x60) = 1;

  }

  return;

}





/* language_wait_message @ 0x0235AF34 */



undefined4 language_wait_message(void)



{

  int ctx;

  int *piVar2;

  undefined4 uVar3;

  int iVar4;

  

  uVar3 = 0;

  ctx = bios_check_touch();

  if (ctx == 0) {

    if (*(int *)(DAT_020024b0/*0x02373DA8*/ + 100) == 0) {

      sysinfo = (int *)bios_get_sysinfo();

      if (*piVar2 << 0x17 < 0) {

        bios_setup_main_disp();

      }

      uVar3 = language_next_screen();

      ctx = DAT_020024b4/*0x02373CA8*/;

      i = 0;

      do {

        *(undefined4 *)(ctx + i * 0x38 + 0x10) = 1;

        i = i + 1;

      } while (i < 6);

    }

    else {

      bios_setup_sub_disp();

      ctx = DAT_020024b0;

      *(undefined4 *)(DAT_020024b0 + 100) = 0;

      *(undefined4 *)(ctx + 0x60) = 0;

    }

  }

  else {

    ctx = bios_check_lid_closed();

    if ((ctx == 0) && (sysinfo = (int *)bios_get_sysinfo(), *piVar2 << 0x17 < 0)) {

      ctx = bios_draw_string();

      if (ctx == 0) {

        bios_play_sfx(0x20);

        bios_touch_released();

        *(undefined4 *)(DAT_020024b0 + 100) = 1;

      }

      else if (iVar1 == 1) {

        bios_play_sfx(0x1b);

        bios_touch_released();

      }

    }

  }

  return uVar3;

}





/* language_slide_pair @ 0x0235AFD8 */



undefined4 language_slide_pair(void)



{

  ushort uVar1;

  int iVar2;

  int iVar3;

  int i;

  

  i = DAT_02002528/*0x02373CB8*/ + DAT_02002524/*0x02373CA8*/[1] * 0x70;

  iVar3 = DAT_0200252c/*0x02373CF0*/ + DAT_02002524[1] * 0x70;

  iVar2 = *DAT_02002524 + 1;

  *DAT_02002524 = iVar2;

  if ((0xf < iVar2) && (*(int *)(i + 8) <= DAT_02002530)) {

    bios_disable_blend();

    *(undefined4 *)(iVar3 + 8) = 0;

    *(undefined4 *)(iVar4 + 8) = *(undefined4 *)(iVar3 + 8);

    return 1;

  }

  if (iVar2 < 0x10) {

    quotient = bios_div(iVar2 * 0x10,0xf);

    *DAT_02002534/*REG_SUB_BLDALPHA*/ = quotient | (0x10 - quotient) * 0x100;

  }

  iVar2 = DAT_02002538;

  *(int *)(iVar4 + 8) = DAT_02002538 * *(int *)(iVar4 + 8) >> 0xc;

  *(int *)(iVar3 + 8) = iVar2 * *(int *)(iVar3 + 8) >> 0xc;

  return 0;

}





/* language_draw @ 0x0235B05C */



void language_draw(void)



{

  undefined4 quotient;

  undefined4 *puVar2;

  int iVar3;

  int iVar4;

  undefined4 uVar5;

  

  vram_handle = bios_get_resource();

  puVar2 = (undefined4 *)(DAT_020025e4/*0x02373CB8*/ + *(int *)(DAT_020025e8/*0x02373CA8*/ + 0xc) * 0x38);

  if (puVar2[1] != 0) {

    bios_draw_text(quotient,DAT_020025ec/*0x023C0ED8*/,DAT_020025f0/*0x023A54BC*/,6,(int)*(short *)(DAT_020025e8 + 8),

                    (int)*(short *)(DAT_020025e8 + 10) + ((int)puVar2[2] >> 0xc),*puVar2);

  }

  j = 0;

  do {

    puVar2 = (undefined4 *)(DAT_020025e4 + j * 0x38);

    if (puVar2[1] != 0) {

      iVar4 = DAT_020025f4/*0x02373144*/ + j * 0x20;

      if (*(int *)(DAT_020025e8 + 0xc) == *(int *)(iVar4 + 0xc)) {

        uVar5 = 0xf;

      }

      else {

        uVar5 = 2;

      }

      bios_set_oam_pos(puVar2 + 3,0,(int)puVar2[2] >> 0xc,0,*puVar2);

      bios_set_sprite_anim(uVar1,DAT_020025ec,DAT_020025f0,(int)*(short *)(iVar4 + 4),0,

                      (int)puVar2[2] >> 0xc,uVar5,*puVar2);

    }

    j = j + 1;

  } while (j < 6);

  return;

}





/* language_of_button @ 0x0235B118 */



undefined4 language_of_button(int param_1)



{

  int i;

  

  i = 0;

  while( true ) {

    if (5 < i) {

      return 6;

    }

    if (param_1 == *(int *)(DAT_02002624/*0x02373114*/ + i * 8 + 4)) break;

    i = i + 1;

  }

  return *(undefined4 *)(DAT_02002624 + i * 8);

}





/* language_button_of @ 0x0235B148 */



undefined4 language_button_of(int param_1)



{

  int i;

  

  i = 0;

  while( true ) {

    if (5 < iVar1) {

      return 6;

    }

    if (param_1 == *(int *)(DAT_02002654/*0x02373114*/ + iVar1 * 8)) break;

    iVar1 = iVar1 + 1;

  }

  return *(undefined4 *)(DAT_02002658/*0x02373118*/ + iVar1 * 8);

}





/* language_next_screen @ 0x0235B17C */



undefined4 language_next_screen(void)



{

  int *piVar1;

  undefined4 uVar2;

  

  sysinfo = (int *)bios_get_sysinfo();

  if (*piVar1 << 0x17 < 0) {

    uVar2 = 0xf;

  }

  else {

    uVar2 = 1;

  }

  return uVar2;

}





/* screen5_color_leave @ 0x0235B19C */



bool screen5_color_leave(void)



{

  undefined4 *puVar1;

  int ctx;

  int iVar3;

  bool bVar4;

  

  bVar4 = false;

  ctx = DAT_02002710/*0x02373E10*/[2];

  if (ctx == 0) {

    iVar2 = color_fade_out();

    iVar3 = color_hide_tile();

    if ((iVar2 != 0) && (iVar3 != 0)) {

      *DAT_02002714/*REG_SUB_DISPCNT*/ = *DAT_02002714 & DAT_02002718 | DAT_0200271c;

      puVar1 = DAT_02002710;

      DAT_02002710[2] = DAT_02002710[2] + 1;

      *puVar1 = 0;

      puVar1[3] = 0;

    }

  }

  else if (iVar2 == 1) {

    bios_dma_setup(DAT_02002720/*REG_SUB_BLDCNT*/,4,1,0x10,0);

    DAT_02002710[2] = DAT_02002710[2] + 1;

  }

  else if (iVar2 == 2) {

    iVar2 = color_fade_out();

    bVar4 = iVar2 != 0;

    DAT_02002710[7] = DAT_02002710[7] + DAT_02002724;

  }

  color_draw();

  if (bVar4 != false) {

    *DAT_02002714 = *DAT_02002714 & DAT_02002718 | DAT_02002728;

  }

  return bVar4;

}





/* screen5_color_run @ 0x0235B24C */



int screen5_color_run(void)



{

  int result;

  

  result = 0;

  color_move_cursor();

  if (*(int *)(DAT_02002764/*0x02373E10*/ + 0x24) == 0) {

    color_input();

  }

  else if (*(int *)(DAT_02002764 + 0x24) == 1) {

    result = color_wait_message();

  }

  color_draw();

  if (result != 0) {

    bios_hide_sprites();

  }

  return result;

}





/* screen5_color_enter @ 0x0235B288 */



undefined4 screen5_color_enter(void)



{

  int iVar1;

  int iVar2;

  undefined4 result;

  undefined4 *ctx_ptr;

  

  result = 0;

  if (DAT_020027f0/*0x02373E10*/[2] == 0) {

    iVar1 = color_fade_in();

    iVar2 = color_scroll_in();

    if ((iVar1 != 0) && (iVar2 != 0)) {

      *DAT_020027f4/*REG_SUB_DISPCNT*/ = *DAT_020027f4 & DAT_020027f8 | DAT_020027fc;

      bios_dma_setup(DAT_02002800/*REG_SUB_BLDCNT*/,0,4,0,0x10);

      ctx_ptr = DAT_020027f0;

      DAT_020027f0[2] = DAT_020027f0[2] + 1;

      *ctx_ptr = 0;

      ctx_ptr[3] = 1;

    }

  }

  else if (DAT_020027f0[2] == 1) {

    iVar1 = color_fade_in();

    iVar2 = color_show_tile();

    if ((iVar1 != 0) && (iVar2 != 0)) {

      bios_disable_blend();

      ctx_ptr = DAT_020027f0;

      *DAT_020027f0 = 0;

      ctx_ptr[2] = 0;

      ctx_ptr[1] = 0;

      result = 1;

    }

  }

  color_draw();

  return result;

}





/* color_hide_tile @ 0x0235B324 */



bool color_hide_tile(void)



{

  int time_val;

  int iVar2;

  int iVar3;

  int iVar4;

  int iVar5;

  int iVar6;

  

  time_val = bios_get_rtc();

  iVar2 = *(int *)(DAT_02002880/*0x02373E10*/ + 4);

  if (iVar2 != 0x10) {

    iVar3 = *(short *)(DAT_02002884/*0x02373204*/ + (0xf - iVar2) * 2) * 0x10;

    iVar5 = ((int)*(short *)(DAT_02002888/*0x02373224*/ + iVar3) >> 3) + 4;

    iVar3 = (int)*(short *)(DAT_0200288c/*0x02373226*/ + iVar3) >> 3;

    iVar4 = iVar3 + 6;

    iVar6 = iVar5 + iVar4 * 0x20;

    *(undefined2 *)(time_val + iVar6 * 2) = 0;

    *(undefined2 *)(time_val + (iVar6 + 1) * 2) = 0;

    iVar3 = iVar3 + 7;

    iVar6 = iVar5 + iVar3 * 0x20;

    *(undefined2 *)(time_val + iVar6 * 2) = 0;

    *(undefined2 *)(time_val + (iVar6 + 1) * 2) = 0;

    bios_dma_flush(iVar1 + iVar4 * 0x40 + iVar5 * 2,4);

    bios_dma_flush(iVar1 + iVar3 * 0x40 + iVar5 * 2,4);

    *(int *)(DAT_02002880 + 4) = *(int *)(DAT_02002880 + 4) + 1;

  }

  return iVar2 == 0x10;

}





/* color_show_tile @ 0x0235B3B0 */



bool color_show_tile(void)



{

  ushort uVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  int iVar5;

  int iVar6;

  int iVar7;

  int iVar8;

  

  iVar2 = bios_get_rtc();

  iVar3 = *(int *)(DAT_02002924/*0x02373E10*/ + 4);

  if (iVar3 != 0x10) {

    iVar4 = *(short *)(DAT_02002928/*0x02373204*/ + iVar3 * 2) * 0x10;

    iVar8 = ((int)*(short *)(DAT_0200292c/*0x02373224*/ + iVar4) >> 3) + 4;

    iVar5 = (int)*(short *)(DAT_02002930/*0x02373226*/ + iVar4) >> 3;

    iVar7 = iVar5 + 6;

    uVar1 = (ushort)(*(int *)(DAT_02002934/*0x0237322C*/ + iVar4) << 0xc) |

            (ushort)*(undefined4 *)(DAT_02002938/*0x02373230*/ + iVar4);

    iVar6 = iVar8 + iVar7 * 0x20;

    iVar4 = iVar6 * 2;

    *(ushort *)(iVar2 + iVar4) = *(ushort *)(iVar2 + iVar4) | uVar1;

    iVar4 = (iVar6 + 1) * 2;

    *(ushort *)(iVar2 + iVar4) = *(ushort *)(iVar2 + iVar4) | uVar1;

    iVar5 = iVar5 + 7;

    iVar6 = iVar8 + iVar5 * 0x20;

    iVar4 = iVar6 * 2;

    *(ushort *)(iVar2 + iVar4) = *(ushort *)(iVar2 + iVar4) | uVar1;

    iVar4 = (iVar6 + 1) * 2;

    *(ushort *)(iVar2 + iVar4) = *(ushort *)(iVar2 + iVar4) | uVar1;

    bios_dma_flush(iVar2 + iVar7 * 0x40 + iVar8 * 2,4);

    bios_dma_flush(iVar2 + iVar5 * 0x40 + iVar8 * 2,4);

    *(int *)(DAT_02002924 + 4) = *(int *)(DAT_02002924 + 4) + 1;

  }

  return iVar3 == 0x10;

}





/* color_scroll_in @ 0x0235B45C */



undefined4 color_scroll_in(void)



{

  if (DAT_0200295c < *(int *)(DAT_02002958/*0x02373E10*/ + 0x1c)) {

    *(int *)(DAT_02002958 + 0x1c) = DAT_02002960 * *(int *)(DAT_02002958 + 0x1c) >> 0xc;

    return 0;

  }

  *(undefined4 *)(DAT_02002958 + 0x1c) = 0;

  return 1;

}





/* color_fade_out @ 0x0235B484 */



bool color_fade_out(void)



{

  short sVar1;

  int iVar2;

  

  iVar2 = *DAT_02002994/*0x02373E10*/ + 1;

  *DAT_02002994 = iVar2;

  if (0xf >= iVar2) {

    quotient = bios_div(iVar2 * 0x10,0xf);

    *DAT_02002998/*REG_SUB_BLDALPHA*/ = 0x10U - quotient | quotient << 8;

  }

  return 0xf < iVar2;

}





/* color_fade_in @ 0x0235B4BC */



bool color_fade_in(void)



{

  ushort uVar1;

  int iVar2;

  

  iVar2 = *DAT_020029cc/*0x02373E10*/ + 1;

  *DAT_020029cc = iVar2;

  if (0xf >= iVar2) {

    quotient = bios_div(iVar2 * 0x10,0xf);

    *DAT_020029d0/*REG_SUB_BLDALPHA*/ = quotient | (0x10 - quotient) * 0x100;

  }

  return 0xf < iVar2;

}





/* screen5_color_init @ 0x0235B4F4 */



void screen5_color_init(void)



{

  undefined4 sprite_sys;

  int *sysinfo;

  int pal_entry_ptr;

  int theme_pal_offset;

  ushort *bgcnt_reg;

  int ctx;

  byte fav_color_byte;

  

  bios_memset_struct(0,DAT_02002ac8/*0x02373E10*/,0x54);

  ctx = DAT_02002ac8;

  fav_color_byte = *DAT_02002acc/*FW_FAV_COLOR*/;

  *(uint *)(DAT_02002ac8 + 0x14) = fav_color_byte & 0xf;

  theme_pal_offset = (fav_color_byte & 0xf) * 0x10;

  pal_entry_ptr = DAT_02002ad0/*0x02373224*/ + theme_pal_offset;

  *(undefined2 *)(ctx + 0x20) = *(undefined2 *)(DAT_02002ad0 + theme_pal_offset);

  *(undefined2 *)(ctx + 0x22) = *(undefined2 *)(pal_entry_ptr + 2);

  *(undefined4 *)(ctx + 0x1c) = DAT_02002ad4;

  bgcnt_reg = DAT_02002ad8/*REG_SUB_BG1CNT*/;

  *DAT_02002ad8 = *DAT_02002ad8 & 0x43 | (ushort)DAT_02002adc;

  *bgcnt_reg = *bgcnt_reg & 0xfffc | 1;

  *DAT_02002ae4/*REG_SUB_BG1HOFS*/ = DAT_02002ae0;

  bgcnt_reg = DAT_02002ae8/*REG_SUB_BG2CNT*/;

  *DAT_02002ae8 = *DAT_02002ae8 & 0x43 | (ushort)DAT_02002aec;

  *bgcnt_reg = *bgcnt_reg & 0xfffc | 2;

  *DAT_02002af0/*REG_SUB_BG2HOFS*/ = 0;

  bios_init_rtc();

  bios_set_rtc_mode(2);

  color_draw_sample();

  *DAT_02002af4/*REG_SUB_DISPCNT*/ = *DAT_02002af4 & DAT_02002af8 | DAT_02002afc;

  bios_dma_setup(DAT_02002b00/*REG_SUB_BLDCNT*/,4,1,0,0x10);

  gui_add_vblank_func(DAT_02002b04/*0x0235B92D*/);

  sprite_sys = bios_get_sprite_sys();

  bios_create_sprite(sprite_sys,DAT_02002b08/*0x02373E38*/,DAT_02002b0c/*0x023A60CC*/,0x10);

  sysinfo = (int *)bios_get_sysinfo();

  if (*sysinfo << 0x17 < 0) {

    bios_setup_sub_disp();

    bios_setup_sub_disp2();

    bios_load_bg(0x1f,0);

    bios_load_bg(0x26,1);

    guide_go_to_step(5);

  }

  else {

    bios_load_bg(0x1f,0);

    bios_load_bg(0x27,1);

  }

  return;

}





/* color_wait_message @ 0x0235B630 */



undefined4 color_wait_message(void)



{

  int touch;

  undefined4 result;

  

  result = 0;

  touch = bios_check_touch();

  if (iVar1 == 0) {

    if (*(int *)(DAT_02002b4c/*0x02373E10*/ + 0x10) == 0) {

      result = color_next_screen_cancel();

    }

    else {

      result = color_next_screen_saved();

    }

    bios_dma_setup(DAT_02002b50/*REG_SUB_BLDCNT*/,0,4,0x10,0);

  }

  return result;

}





/* color_input @ 0x0235B674 */



void color_input(void)



{

  int ctx;

  int touch_state;

  undefined4 tx;

  undefined4 ty;

  int iVar5;

  int *piVar6;

  int extraout_r1;

  int extraout_r1_00;

  int iVar7;

  

  iVar7 = -1;

  touch_state = bios_get_touch_state();

  if (touch_state == 1) {

    tx = bios_get_touch_x();

    ty = bios_get_touch_y();

    iVar7 = bios_touch_hit_test(DAT_02002cd4/*0x023A4A00*/,tx,ty);

  }

  ctx = DAT_02002cdc/*0x02373224*/;

  touch_state = DAT_02002cd8/*0x02373E10*/;

  if (btn < 0) {

    btn = bios_check_button(0x40);

    touch_state = DAT_02002cd8;

    if (btn == 0) {

      btn = bios_check_button(0x80);

      touch_state = DAT_02002cd8;

      if (btn == 0) {

        touch_state = bios_check_button(0x20);

        if (touch_state == 0) {

          touch_state = bios_check_button(0x10);

          if ((touch_state != 0) &&

             (bios_div(*(undefined4 *)(DAT_02002cd8 + 0x14),4), touch_state = DAT_02002cd8,

             extraout_r1_00 != 3)) {

            *(int *)(DAT_02002cd8 + 0x14) = *(int *)(DAT_02002cd8 + 0x14) + 1;

            *(undefined4 *)(touch_state + 0x18) = 1;

          }

        }

        else {

          bios_div(*(undefined4 *)(DAT_02002cd8 + 0x14),4);

          touch_state = DAT_02002cd8;

          if (extraout_r1 != 0) {

            *(int *)(DAT_02002cd8 + 0x14) = *(int *)(DAT_02002cd8 + 0x14) + -1;

            *(undefined4 *)(touch_state + 0x18) = 1;

          }

        }

      }

      else if (*(int *)(DAT_02002cd8 + 0x14) < 0xc) {

        *(int *)(DAT_02002cd8 + 0x14) = *(int *)(DAT_02002cd8 + 0x14) + 4;

        *(undefined4 *)(touch_state + 0x18) = 1;

      }

    }

    else if (3 < *(int *)(DAT_02002cd8 + 0x14)) {

      *(int *)(DAT_02002cd8 + 0x14) = *(int *)(DAT_02002cd8 + 0x14) + -4;

      *(undefined4 *)(touch_state + 0x18) = 1;

    }

  }

  else {

    i = 0;

    do {

      if (btn == *(int *)(ctx + i * 0x10 + 4)) {

        *(int *)(touch_state + 0x14) = i;

        *(undefined4 *)(touch_state + 0x18) = 1;

      }

      i = i + 1;

    } while (i < 0x10);

  }

  if (*(int *)(DAT_02002cd8 + 0x18) != 0) {

    bios_play_sfx(0x1d);

    color_draw_sample();

  }

  touch_state = bios_check_transition(0);

  if (touch_state == 0) {

    touch_state = bios_check_transition(1);

    if (touch_state != 0) {

      bios_play_sfx(0x20);

      sysinfo = (int *)bios_get_sysinfo();

      if (*piVar6 << 0x17 < 0) {

        guide_complete_step(4);

      }

      touch_state = DAT_02002cd8;

      *(uint *)(DAT_02002cd8 + 0x14) = *DAT_02002ce4/*FW_FAV_COLOR*/ & 0xf;

      *(undefined4 *)(touch_state + 0x18) = 1;

      *(undefined4 *)(touch_state + 0x10) = 0;

      *(undefined4 *)(touch_state + 0x24) = 1;

    }

  }

  else {

    bios_play_sfx(0x1b);

    *DAT_02002ce0 = 0;

    *DAT_02002ce4 = *DAT_02002ce4 & 0xf0 | (byte)*(undefined4 *)(DAT_02002cd8 + 0x14) & 0xf;

    bios_fw_save(DAT_02002ce8/*FW_VERSION*/);

    bios_load_cell_screen(0x4f,0);

    sysinfo = (int *)bios_get_sysinfo();

    if (*piVar6 << 0x17 < 0) {

      guide_complete_step(6);

    }

    iVar2 = DAT_02002cd8;

    *(undefined4 *)(DAT_02002cd8 + 0x10) = 1;

    *(undefined4 *)(iVar2 + 0x24) = 1;

    bios_clear_screen();

    bios_setup_main_disp();

  }

  return;

}





/* color_draw_sample @ 0x0235B80C */



void color_draw_sample(void)



{

  int ctx;

  int iVar2;

  int iVar3;

  int iVar4;

  int i;

  

  iVar2 = DAT_02002d4c/*0x02373224*/;

  ctx = DAT_02002d48/*0x023B7320*/;

  i = 0xc;

  do {

    iVar4 = 0x18;

    do {

      iVar3 = (iVar4 + i * 0x20) * 2;

      *(ushort *)(ctx + iVar3) = *(ushort *)(ctx + iVar3) & (ushort)DAT_02002d50;

      *(ushort *)(ctx + iVar3) =

           *(ushort *)(ctx + iVar3) |

           (ushort)(*(int *)(iVar2 + *(int *)(DAT_02002d54/*0x02373E10*/ + 0x14) * 0x10 + 8) << 0xc);

      *(ushort *)(iVar1 + iVar3) =

           *(ushort *)(iVar1 + iVar3) |

           (ushort)*(undefined4 *)(iVar2 + *(int *)(DAT_02002d54 + 0x14) * 0x10 + 0xc);

      iVar4 = iVar4 + 1;

    } while (iVar4 < 0x1c);

    bios_dma_flush(iVar1 + iVar5 * 0x40 + 0x30,8);

    iVar5 = iVar5 + 1;

  } while (iVar5 < 0x10);

  return;

}





/* color_draw @ 0x0235B878 */



void color_draw(void)



{

  undefined4 uVar1;

  

  if (*(int *)(DAT_02002dac/*0x02373E10*/ + 0xc) != 0) {

    bios_set_oam_pos(DAT_02002db0/*0x02373E38*/,0,0,0,1);

    vram_handle = bios_get_resource();

    bios_draw_text(uVar1,DAT_02002db4/*0x023C0ED8*/,DAT_02002db8/*0x023A5304*/,0,(int)*(short *)(DAT_02002dac + 0x20),

                    (int)*(short *)(DAT_02002dac + 0x22),1);

  }

  *DAT_02002dc0/*REG_SUB_BG2HOFS*/ = (*(int *)(DAT_02002dac + 0x1c) >> 0xc) * -0x10000 & DAT_02002dbc;

  return;

}





/* color_move_cursor @ 0x0235B8E4 */



void color_move_cursor(void)



{

  short sVar1;

  short sVar2;

  int iVar3;

  

  iVar3 = *(int *)(DAT_02002e08/*0x02373E10*/ + 0x14) * 0x10;

  sVar1 = *(short *)(DAT_02002e04/*0x02373224*/ + iVar3);

  sVar2 = *(short *)(DAT_02002e08 + 0x20);

  if (sVar2 < sVar1) {

    *(short *)(DAT_02002e08 + 0x20) = sVar2 + 8;

    return;

  }

  if (sVar1 < sVar2) {

    *(short *)(DAT_02002e08 + 0x20) = sVar2 + -8;

    return;

  }

  sVar1 = *(short *)(DAT_02002e04 + iVar3 + 2);

  sVar2 = *(short *)(DAT_02002e08 + 0x22);

  if (sVar2 < sVar1) {

    *(short *)(DAT_02002e08 + 0x22) = sVar2 + 8;

    return;

  }

  if (sVar1 < sVar2) {

    *(short *)(DAT_02002e08 + 0x22) = sVar2 + -8;

  }

  return;

}





/* color_vblank @ 0x0235B92C */



void color_vblank(void)



{

  bios_set_rtc_mode(2);

  bios_clear_oam_main(DAT_02002e7c/*0x023B7320*/,0,DAT_02002e80/*0x023B7B20*/ - DAT_02002e7c);

  if (*(int *)(DAT_02002e84/*0x02373E10*/ + 0x18) != 0) {

    bios_memset32(DAT_02002e88/*0x023BC720*/ + *(int *)(DAT_02002e84 + 0x14) * 0x20,DAT_02002e8c,0x20);

    bios_dma_copy32(DAT_02002e88 + *(int *)(DAT_02002e84 + 0x14) * 0x20,DAT_02002e8c,0x20);

    bios_dma_fill16(DAT_02002e88 + *(int *)(DAT_02002e84 + 0x14) * 0x20,DAT_02002e8c,0x20);

    bios_dma_copy16(DAT_02002e88 + *(int *)(DAT_02002e84 + 0x14) * 0x20,DAT_02002e8c,0x20);

    *(undefined4 *)(DAT_02002e84 + 0x18) = 0;

  }

  return;

}





/* color_next_screen_cancel @ 0x0235B9B0 */



undefined4 color_next_screen_cancel(void)



{

  int *piVar1;

  undefined4 uVar2;

  

  sysinfo = (int *)bios_get_sysinfo();

  if (*piVar1 << 0x17 < 0) {

    uVar2 = 7;

  }

  else {

    uVar2 = 1;

  }

  return uVar2;

}





/* color_next_screen_saved @ 0x0235B9D0 */



undefined4 color_next_screen_saved(void)



{

  int *piVar1;

  undefined4 uVar2;

  

  sysinfo = (int *)bios_get_sysinfo();

  if (*piVar1 << 0x17 < 0) {

    uVar2 = 0xb;

  }

  else {

    uVar2 = 1;

  }

  return uVar2;

}





/* screen6_touch_calib_leave @ 0x0235B9F0 */



undefined4 screen6_touch_calib_leave(void)



{

  short quotient;

  int iVar2;

  undefined4 uVar3;

  

  uVar3 = 0;

  if (*(int *)(DAT_02002f5c/*0x02373E64*/ + 0x10) < 0xf) {

    iVar2 = *(int *)(DAT_02002f5c + 0x10) + 1;

    *(int *)(DAT_02002f5c + 0x10) = iVar2;

    quotient = bios_div(iVar2 * 0x10,0xf);

    *DAT_02002f60/*REG_SUB_BLDALPHA*/ = 0x10U - quotient | quotient << 8;

  }

  if (DAT_02002f5c[2] < 1) {

    quotient = DAT_02002f5c[1];

    if (quotient < 0xd0) {

      DAT_02002f5c[1] = quotient + 8;

    }

    else if (quotient < 0xd1) {

      quotient = *DAT_02002f5c;

      if (quotient < -0x10) {

        *DAT_02002f5c = quotient + 8;

      }

      else if (quotient < -0xf) {

        gui_set_bar_drawn(1);

        bios_init_touch();

        bios_disable_blend();

        uVar3 = 1;

      }

      else {

        *DAT_02002f5c = sVar1 + -8;

      }

    }

    else {

      DAT_02002f5c[1] = sVar1 + -8;

    }

  }

  else {

    DAT_02002f5c[2] = DAT_02002f5c[2] + -8;

  }

  calib_slide_title(DAT_02002f64/*0x02373E8C*/);

  calib_draw();

  return uVar3;

}





/* screen6_touch_calib_run @ 0x0235BA88 */



int screen6_touch_calib_run(void)



{

  short sVar1;

  short *psVar2;

  short *psVar3;

  int trans_done;

  undefined4 tx;

  undefined4 ty;

  int *piVar7;

  int iVar8;

  int iVar9;

  int iVar10;

  undefined4 local_18 [2];

  

  iVar10 = 0;

  iVar9 = -1;

  calib_cross_fade();

  bios_update_input(DAT_02003108/*0x02373EBC*/,DAT_0200310c/*0x023A4938*/);

  trans_done = bios_check_transition(0);

  if (trans_done == 0) {

    trans_done = bios_check_transition(1);

    if ((trans_done == 0) && (trans_done = bios_check_button(2), iVar4 == 0)) {

      if (((*(int *)(DAT_02003110/*0x02373E64*/ + 0x28) == 1) && (*(short *)(DAT_02003114/*0x02373EA4*/ + 0x24) == 0)) &&

         ((iVar4 = bios_check_anim_done(DAT_02003108,0), iVar4 != 0 ||

          (iVar4 = bios_check_button(DAT_02003118), iVar4 != 0)))) {

        local_18[0] = 2;

      }

      else {

        local_18[0] = 0xffffffff;

      }

    }

    else {

      local_18[0] = 1;

    }

  }

  else {

    local_18[0] = 0;

  }

  iVar4 = DAT_02003110;

  i = 0;

  do {

    *(undefined4 *)(iVar4 + i * 4 + 0x6c) = 0;

    i = i + 1;

  } while (i < 4);

  iVar4 = bios_get_touch_pressure();

  if (iVar4 != 0) {

    tx = bios_get_touch_x();

    ty = bios_get_touch_y();

    hit_idx = bios_touch_hit_test(DAT_0200310c,tx,ty);

  }

  if (hit_idx == 1) {

    *(undefined4 *)(DAT_02003110 + 0x6c) = 1;

  }

  else if (hit_idx == 2) {

    *(undefined4 *)(DAT_02003110 + 0x70) = 1;

  }

  else if (hit_idx == 4) {

    *(undefined4 *)(DAT_02003110 + 0x74) = 1;

  }

  else if (hit_idx == 3) {

    *(undefined4 *)(DAT_02003110 + 0x78) = 1;

  }

  psVar2 = DAT_0200311c/*0x02373330*/;

  hit_idx = DAT_02003114;

  iVar4 = DAT_02003110;

  sVar1 = *(short *)(DAT_02003110 + 4);

  *(short *)(DAT_02003114 + 0x3c) = *DAT_0200311c + sVar1;

  *(short *)(hit_idx + 0x3e) = psVar2[1];

  psVar3 = DAT_02003120/*0x02373EE4*/;

  *DAT_02003120 = psVar2[2];

  psVar3[1] = psVar2[3] + sVar1;

  psVar3[2] = psVar2[4] - sVar1;

  psVar3[3] = psVar2[5];

  psVar3[4] = psVar2[6];

  psVar3[5] = psVar2[7] - sVar1;

  switch(*(undefined4 *)(iVar4 + 0x14)) {

  case 0:

    calib_state_move_target();

    break;

  case 1:

    iVar10 = calib_state_sample(local_18);

    break;

  case 2:

    iVar10 = calib_state_next_point();

    break;

  case 3:

    calib_state_show_test();

    break;

  case 4:

    iVar10 = calib_state_test(local_18);

    break;

  case 5:

    calib_state_retry();

    break;

  case 6:

    iVar10 = calib_state_wait_message();

  }

  calib_slide_title(DAT_02003124/*0x02373E8C*/);

  calib_draw();

  if (iVar10 != 0) {

    *(undefined4 *)(DAT_02003110 + 0x20) = 0;

    sysinfo = (int *)bios_get_sysinfo();

    if (*piVar7 << 0x17 < 0) {

      guide_go_to_step(2);

    }

    bios_hide_sprites();

  }

  return iVar10;

}





/* screen6_touch_calib_enter @ 0x0235BC48 */



undefined4 screen6_touch_calib_enter(void)



{

  calib_draw();

  return 1;

}





/* screen6_touch_calib_init @ 0x0235BC58 */



void screen6_touch_calib_init(void)



{

  undefined4 sprite_sys;

  

  calib_reset();

  *DAT_020031bc/*REG_SUB_DISPCNT*/ = *DAT_020031bc & DAT_020031c0 | DAT_020031c4;

  bios_dma_setup(DAT_020031c8/*REG_SUB_BLDCNT*/,0,1,0,0x10);

  gui_set_bar_drawn(0);

  bios_clear_screen();

  bios_setup_main_disp();

  bios_load_pal_set(DAT_020031cc/*0x02373EBC*/);

  *(undefined2 *)(DAT_020031d0/*0x02373EA4*/ + 0x24) = 0xffd0;

  *(undefined4 *)(DAT_020031d4/*0x02373E64*/ + 0x28) = 0;

  bios_enable_touch();

  bios_disable_all_bg();

  bios_hide_sprites();

  sprite_sys = bios_get_sprite_sys();

  bios_create_sprite(sprite_sys,DAT_020031d8/*0x02373E90*/,DAT_020031dc/*0x023A5F30*/,2);

  sprite_sys = bios_get_sprite_sys();

  bios_create_sprite(sprite_sys,DAT_020031e0/*0x02373EF4*/,DAT_020031dc,0);

  sprite_sys = bios_get_sprite_sys();

  bios_create_sprite(sprite_sys,DAT_020031e4/*0x02373F20*/,DAT_020031dc,1);

  return;

}





/* calib_draw @ 0x0235BD08 */



void calib_draw(void)



{

  short *psVar1;

  undefined4 ctx;

  undefined4 uVar3;

  int *piVar4;

  int iVar5;

  

  bios_get_resource();

  ctx = bios_get_scroll_anim(DAT_02003330/*0x02373EBC*/,0);

  bios_set_oam_pos(DAT_02003334/*0x02373E90*/,0,(int)*(short *)(DAT_02003338/*0x02373EA4*/ + 0x24),0,0);

  vram_handle = bios_get_resource();

  bios_draw_animated(uVar3,DAT_0200333c/*0x023C0ED8*/,DAT_02003340/*0x023A508C*/,1,0,(int)*(short *)(DAT_02003338 + 0x24),ctx);

  bios_update_sprites();

  bios_render_sprites();

  vram_handle = bios_get_resource();

  bios_draw_tile_row(uVar2,DAT_0200333c,DAT_02003340,0,(int)*DAT_02003344/*0x02373E64*/,(int)DAT_02003344[1]);

  vram_handle = bios_get_resource();

  bios_draw_tile_row(uVar2,DAT_0200333c,DAT_02003340,3,0,(int)DAT_02003344[1]);

  vram_handle = bios_get_resource();

  bios_draw_tile_row(uVar2,DAT_0200333c,DAT_02003340,4,(int)*DAT_02003344,0);

  sysinfo = (int *)bios_get_sysinfo();

  psVar1 = DAT_02003344;

  if (-1 < *piVar4 << 0x1d) {

    if (*(int *)(DAT_02003344 + 0x34) == 0) {

      bios_set_oam_pos(DAT_0200334c/*0x02373F20*/,0,0,0,1);

      vram_handle = bios_get_resource();

      bios_draw_text2(uVar2,DAT_0200333c,DAT_02003340,5,1);

    }

    else {

      i = 0;

      do {

        if (*(int *)(psVar1 + i * 2 + 0x36) != 0) {

          vram_handle = bios_get_resource();

          bios_draw_tile_row(uVar2,DAT_0200333c,DAT_02003340,6,psVar1[i * 2 + 0x3e],

                          psVar1[i * 2 + 0x3f]);

        }

        vram_handle = bios_get_resource();

        bios_draw_tile_row(uVar2,DAT_0200333c,DAT_02003340,0,psVar1[i * 2 + 0x3e],

                        psVar1[i * 2 + 0x3f]);

        i = i + 1;

      } while (i < 4);

      bios_set_oam_pos(DAT_02003348/*0x02373EF4*/,0,0,0,1);

      vram_handle = bios_get_resource();

      bios_draw_text2(uVar2,DAT_0200333c,DAT_02003340,2,1);

    }

  }

  return;

}





/* calib_state_retry @ 0x0235BE70 */



void calib_state_retry(void)



{

  int iVar1;

  

  if (*(short *)(DAT_0200337c/*0x02373E64*/ + 4) < 1) {

    calib_start_cross_fade();

    bios_clear_screen();

    iVar1 = DAT_0200337c;

    *(undefined4 *)(DAT_0200337c + 0x28) = 0;

    *(undefined4 *)(iVar1 + 0x14) = 0;

  }

  else {

    *(short *)(DAT_0200337c + 4) = *(short *)(DAT_0200337c + 4) + -8;

  }

  return;

}





/* calib_state_test @ 0x0235BEA0 */



undefined4 calib_state_test(int *param_1)



{

  int iVar1;

  undefined4 uVar2;

  

  uVar2 = 0;

  if (*param_1 == 0) {

    bios_play_sfx(0x1b);

    calib_save();

    bios_load_cell_screen(0x59,0);

    *(undefined4 *)(DAT_02003410/*0x02373E64*/ + 0x14) = 6;

    bios_clear_screen();

    bios_setup_main_disp();

    *(undefined4 *)(DAT_02003410 + 0x28) = 0;

  }

  else if (*param_1 == 1) {

    bios_play_sfx(0x20);

    calib_apply_saved();

    uVar2 = 1;

    bios_clear_screen();

    bios_setup_main_disp();

    *(undefined4 *)(DAT_02003410 + 0x28) = 0;

  }

  if (*param_1 == 2) {

    bios_play_sfx(0x1a);

    iVar1 = DAT_02003410;

    *(undefined4 *)(DAT_02003410 + 0x24) = 0;

    *(undefined4 *)(iVar1 + 0x14) = 5;

    bios_enable_touch();

    bios_disable_all_bg();

    bios_hide_sprites();

    bios_clear_screen();

    bios_setup_main_disp();

    *(undefined4 *)(DAT_02003410 + 0x28) = 0;

  }

  return uVar2;

}





/* calib_state_show_test @ 0x0235BF34 */



void calib_state_show_test(void)



{

  short ctx;

  short *psVar2;

  

  ctx = DAT_02003488/*0x02373E64*/[1];

  if (ctx < 0xd0) {

    DAT_02003488[1] = ctx + 8;

  }

  else if (ctx < 0xd1) {

    ctx = *DAT_02003488;

    if (ctx < -0x10) {

      *DAT_02003488 = ctx + 8;

    }

    else if (ctx < -0xf) {

      if (DAT_02003488[2] < 0x40) {

        DAT_02003488[2] = DAT_02003488[2] + 8;

      }

      else {

        bios_disable_blend();

        bios_setup_sub_disp();

        bios_setup_sub_disp2();

        bios_load_bg(0x1f,0);

        bios_load_bg(0x27,1);

        psVar2 = DAT_02003488;

        psVar2[0x14] = 1;

        psVar2[0x15] = 0;

        psVar2[10] = 4;

        psVar2[0xb] = 0;

      }

    }

    else {

      *DAT_02003488 = sVar1 + -8;

    }

  }

  else {

    DAT_02003488[1] = sVar1 + -8;

  }

  return;

}





/* calib_state_wait_message @ 0x0235BFAC */



undefined4 calib_state_wait_message(void)



{

  int touch;

  int *piVar2;

  undefined4 uVar3;

  

  touch = bios_check_touch();

  if (touch == 0) {

    sysinfo = (int *)bios_get_sysinfo();

    if (*piVar2 << 0x1d < 0) {

      uVar3 = 4;

    }

    else {

      uVar3 = 1;

    }

  }

  else {

    uVar3 = 0;

  }

  return uVar3;

}





/* calib_state_next_point @ 0x0235BFD8 */



undefined4 calib_state_next_point(void)



{

  int *piVar1;

  

  if (*(int *)(DAT_020034f8/*0x02373E64*/ + 0x24) < 3) {

    *(undefined4 *)(DAT_020034f8 + 0x14) = 0;

  }

  else {

    sysinfo = (int *)bios_get_sysinfo();

    if (*piVar1 << 0x1d < 0) {

      calib_save();

      *(undefined4 *)(DAT_020034f8 + 0x14) = 6;

    }

    else {

      calib_start_cross_fade();

      *(undefined4 *)(DAT_020034f8 + 0x14) = 3;

    }

  }

  return 0;

}





/* calib_state_sample @ 0x0235C01C */



undefined4 calib_state_sample(int *param_1)



{

  short sVar1;

  int iVar2;

  int *piVar3;

  undefined4 uVar4;

  

  uVar4 = 0;

  iVar2 = *(int *)(DAT_020035bc/*0x02373E64*/ + 0x24);

  if (iVar2 < 2) {

    iVar2 = calib_sample_raw(DAT_020035c0/*0x02373E6E*/ + iVar2 * 4);

    if (iVar2 != 0) {

      bios_play_sfx(0x28);

      iVar2 = DAT_020035bc;

      *(undefined4 *)(DAT_020035bc + 0x14) = 2;

      *(int *)(iVar2 + 0x24) = *(int *)(iVar2 + 0x24) + 1;

    }

    goto LAB_02003594;

  }

  if ((iVar2 != 2) || (iVar2 = calib_sample_raw(DAT_020035c0 + 8), iVar2 == 0)) goto LAB_02003594;

  sVar1 = *(short *)(DAT_020035c4/*0x02373324*/ + 8);

  iVar2 = bios_get_touch_x();

  if ((iVar2 < sVar1 + -4) || (iVar2 = bios_get_touch_x(), sVar1 + 4 < iVar2)) {

LAB_02003572:

    *(undefined4 *)(DAT_020035bc + 0x24) = 0;

    bios_play_sfx(0x28);

  }

  else {

    sVar1 = *(short *)(DAT_020035c4 + 10);

    iVar2 = bios_get_touch_y();

    if ((iVar2 < sVar1 + -4) || (iVar2 = bios_get_touch_y(), sVar1 + 4 < iVar2)) goto LAB_02003572;

    *(int *)(DAT_020035bc + 0x24) = *(int *)(DAT_020035bc + 0x24) + 1;

    bios_play_sfx(0x1a);

  }

  *(undefined4 *)(DAT_020035bc + 0x14) = 2;

LAB_02003594:

  sysinfo = (int *)bios_get_sysinfo();

  if ((-1 < *piVar3 << 0x1d) && (*param_1 == 1)) {

    bios_play_sfx(0x20);

    calib_apply_saved();

    uVar4 = 1;

  }

  return uVar4;

}





/* calib_state_move_target @ 0x0235C0E8 */



void calib_state_move_target(void)



{

  short sVar1;

  short sVar2;

  short *psVar3;

  undefined2 *ctx;

  int iVar5;

  undefined1 auStack_1c [4];

  short local_18;

  undefined1 auStack_14 [8];

  

  do {

    bios_touch_cal_adjust();

    iVar5 = bios_touch_cal_read(auStack_1c);

    ctx = DAT_02003668/*0x02373324*/;

    psVar3 = DAT_02003660/*0x02373E64*/;

  } while (iVar5 != 0);

  iVar5 = *(int *)(DAT_02003660 + 0x12);

  sVar1 = *(short *)(DAT_02003664/*0x02373326*/ + iVar5 * 4);

  sVar2 = DAT_02003660[1];

  if (sVar2 < sVar1) {

    DAT_02003660[1] = sVar2 + 8;

  }

  else if (sVar1 < sVar2) {

    DAT_02003660[1] = sVar2 + -8;

  }

  else {

    sVar1 = *DAT_02003660;

    if (sVar1 < (short)DAT_02003668[iVar5 * 2]) {

      *DAT_02003660 = sVar1 + 8;

    }

    else if ((short)DAT_02003668[iVar5 * 2] < sVar1) {

      *DAT_02003660 = sVar1 + -8;

    }

    else if (local_18 == 0) {

      psVar3[0xe] = 0;

      psVar3[0xf] = 0;

      psVar3[10] = 1;

      psVar3[0xb] = 0;

      if (iVar5 == 2) {

        bios_init_touch_cal(auStack_14,psVar3[5],psVar3[6],*puVar4,puVar4[1],psVar3[7],psVar3[8],

                        puVar4[2],puVar4[3]);

        bios_apply_touch_cal(auStack_14);

        bios_init_touch();

      }

    }

  }

  return;

}





/* calib_sample_raw @ 0x0235C18C */



undefined4 calib_sample_raw(undefined2 *param_1)



{

  int ctx;

  undefined2 uVar2;

  int iVar3;

  int iVar4;

  ushort local_1c;

  ushort local_1a;

  short local_18;

  short local_16;

  

  do {

    bios_touch_cal_adjust();

    iVar3 = bios_touch_cal_read(&local_1c);

    ctx = DAT_02003714/*0x02373E64*/;

  } while (iVar3 != 0);

  if ((local_18 == 0) || (local_16 != 0)) {

    *(undefined4 *)(DAT_02003714 + 0x18) = 0;

  }

  else {

    iVar3 = *(int *)(DAT_02003714 + 0x18);

    if (iVar3 != 0) {

      iVar4 = (uint)*(ushort *)(DAT_02003714 + 6) - (uint)local_1c;

      if ((((-0x33 < iVar4) && (iVar4 < 0x33)) &&

          (iVar4 = (uint)*(ushort *)(DAT_02003714 + 8) - (uint)local_1a, -0x33 < iVar4)) &&

         (iVar4 < 0x33)) {

        if (iVar3 == 4) {

          quotient = bios_div((uint)*(ushort *)(DAT_02003714 + 6) + (uint)local_1c,2);

          *param_1 = quotient;

          quotient = bios_div((uint)*(ushort *)(iVar1 + 8) + (uint)local_1a,2);

          param_1[1] = quotient;

          *(undefined4 *)(iVar1 + 0x18) = 0;

          return 1;

        }

        *(ushort *)(DAT_02003714 + 6) = local_1c;

        *(ushort *)(iVar1 + 8) = local_1a;

        *(int *)(iVar1 + 0x18) = iVar3 + 1;

        return 0;

      }

    }

    *(undefined4 *)(DAT_02003714 + 0x18) = 1;

    *(ushort *)(iVar1 + 6) = local_1c;

    *(ushort *)(iVar1 + 8) = local_1a;

  }

  return 0;

}





/* calib_slide_title @ 0x0235C238 */



void calib_slide_title(int *param_1)



{

  if (*param_1 == 0) {

    if (-0x30 < (short)param_1[0xf]) {

      *(short *)(param_1 + 0xf) = (short)param_1[0xf] + -2;

    }

  }

  else if ((*param_1 == 1) && ((short)param_1[0xf] < 0)) {

    *(short *)(param_1 + 0xf) = (short)param_1[0xf] + 2;

    return;

  }

  return;

}





/* calib_start_cross_fade @ 0x0235C264 */



void calib_start_cross_fade(void)



{

  *(undefined4 *)(DAT_02003754/*0x02373E64*/ + 0x20) = 0;

  *(undefined4 *)(DAT_02003758/*0x02373EE4*/ + 0xc) = 2;

  return;

}





/* calib_cross_fade @ 0x0235C27C */



void calib_cross_fade(void)



{

  int ctx;

  ushort quotient;

  int ctx;

  

  ctx = DAT_020037bc/*0x02373EE4*/;

  ctx = DAT_020037b8/*0x02373E64*/;

  if (*(int *)(DAT_020037b8 + 0x20) < 0xf) {

    ctx = *(int *)(DAT_020037b8 + 0x20) + 1;

    *(int *)(DAT_020037b8 + 0x20) = ctx;

    quotient = bios_div(ctx * 0x10,0xf);

    if (*(int *)(DAT_020037bc + 0xc) == 2) {

      uVar2 = 0x10 - uVar2;

    }

    *DAT_020037c0/*REG_SUB_BLDALPHA*/ = uVar2 | (0x10 - uVar2) * 0x100;

  }

  else if (*(int *)(DAT_020037bc + 0xc) == 2) {

    *(undefined4 *)(DAT_020037b8 + 0x20) = 0;

    *(undefined4 *)(iVar1 + 0xc) = 0;

    *(uint *)(DAT_020037b8 + 0x68) = (uint)(*(int *)(iVar3 + 0x68) == 0);

  }

  else if (*(int *)(DAT_020037bc + 0xc) == 0) {

    *(undefined4 *)(DAT_020037bc + 0xc) = 1;

  }

  return;

}





/* calib_apply_saved @ 0x0235C2E4 */



void calib_apply_saved(void)



{

  undefined1 auStack_c [12];

  

  bios_init_touch_cal(auStack_c,*DAT_020037fc/*FW_TOUCH_CAL*/,DAT_020037fc[1],*(undefined1 *)(DAT_020037fc + 2),

                  *(undefined1 *)((int)DAT_020037fc + 5),DAT_020037fc[3],DAT_020037fc[4],

                  *(undefined1 *)(DAT_020037fc + 5),*(undefined1 *)((int)DAT_020037fc + 0xb));

  bios_apply_touch_cal(auStack_c);

  bios_init_touch();

  return;

}





/* calib_save @ 0x0235C320 */



void calib_save(void)



{

  undefined2 local_18;

  undefined2 local_16;

  undefined1 local_14;

  undefined1 local_13;

  undefined2 local_12;

  undefined2 local_10;

  undefined1 local_e;

  undefined1 local_d;

  

  local_18 = *(undefined2 *)(DAT_0200384c/*0x02373E64*/ + 10);

  local_16 = *(undefined2 *)(DAT_0200384c + 0xc);

  local_14 = (undefined1)*DAT_02003850/*0x02373324*/;

  local_13 = (undefined1)DAT_02003850[1];

  local_12 = *(undefined2 *)(DAT_0200384c + 0xe);

  local_10 = *(undefined2 *)(DAT_0200384c + 0x10);

  local_e = (undefined1)DAT_02003850[2];

  local_d = (undefined1)DAT_02003850[3];

  *DAT_02003854 = 0;

  bios_swi_halt(&local_18,DAT_02003858/*FW_TOUCH_CAL*/);

  bios_fw_save(DAT_0200385c/*FW_VERSION*/);

  return;

}





/* calib_reset @ 0x0235C380 */



void calib_reset(void)



{

  undefined2 *puVar1;

  

  bios_memset_struct(0,DAT_02003884/*0x02373E64*/,0xe8);

  puVar1 = DAT_02003884;

  *DAT_02003884 = 0xfff0;

  puVar1[1] = 0xd0;

  return;

}





/* gui_set_bar_drawn @ 0x0235C3A8 */



void gui_set_bar_drawn(undefined4 param_1)



{

  *DAT_02003890/*0x02373F4C*/ = param_1;

  return;

}





/* gui_pre_dispatch @ 0x0235C3B4 */



void gui_pre_dispatch(void)



{

  if (*DAT_020038b8/*0x02373F4C*/ != 0) {

    bios_update_sprites();

    bios_render_sprites();

  }

  bios_process_cells();

  bios_update_cells();

  return;

}





/* gui_screen_common_leave @ 0x0235C3DC */



void gui_screen_common_leave(void)



{

  return;

}





/* gui_screen_common_run @ 0x0235C3E0 */



void gui_screen_common_run(void)



{

  return;

}





/* gui_screen_common_enter @ 0x0235C3E4 */



void gui_screen_common_enter(void)



{

  return;

}





/* gui_screen_common_init @ 0x0235C3E8 */



void gui_screen_common_init(void)



{

  undefined4 sprite_sys;

  undefined4 gui_data_ptr;

  

  *DAT_02003928/*0x02373F4C*/ = 1;

  bios_dma_copy16(DAT_0200392c/*0x023BC320*/,0,DAT_02003930/*0x023BC520*/ - DAT_0200392c);

  bios_dma_copy16(DAT_02003934/*0x023BC720*/ + (*DAT_02003938/*FW_FAV_COLOR*/ & 0xf) * 0x20,DAT_0200393c,0x20);

  *DAT_02003940/*REG_SUB_BLDCNT*/ = 0;

  gui_clear_vblank_funcs();

  bios_clear_cells();

  sprite_sys = bios_get_sprite_sys();

  gui_data_ptr = bios_load_gui_data(DAT_02003944/*0x023C0ED8*/);

  bios_setup_cell_sys(sprite_sys,gui_data_ptr);

  bios_init_cell_anims(sprite_sys);

  bios_reset_cell_sys(sprite_sys);

  return;

}





/* nickname_cancel_pushed @ 0x0235C468 */



undefined4 nickname_cancel_pushed(void)



{

  int iVar1;

  undefined4 result;

  uint anim_val;

  short local_18;

  short sStack_16;

  

  kbd_get_cursor_corners(&local_18);

  anim_done = bios_check_anim_done(DAT_0200398c/*0x02373F58*/,6);

  if (anim_done == 0) {

    anim_val = repeat_get_keys();

    if ((((anim_val & 1) == 0) || (local_18 != 0x2c)) || (sStack_16 != 0x91)) {

      result = 0;

    }

    else {

      result = 1;

    }

  }

  else {

    result = 1;

  }

  return result;

}





/* nickname_ok_pushed @ 0x0235C4B0 */



undefined4 nickname_ok_pushed(void)



{

  int anim_done;

  uint uVar2;

  undefined4 uVar3;

  short local_18;

  short sStack_16;

  

  kbd_get_cursor_corners(&local_18);

  anim_done = bios_check_anim_done(DAT_020039e8/*0x02373F58*/,5);

  if ((iVar1 == 0) &&

     (((uVar2 = repeat_get_keys(), (uVar2 & 1) == 0 || (local_18 != 0x90)) || (sStack_16 != 0x91))))

  {

    uVar3 = 0;

  }

  else {

    iVar1 = text_has_visible_char();

    if (iVar1 == 0) {

      bios_play_sfx(0xf);

      uVar3 = 0;

    }

    else {

      bios_play_sfx(0x1b);

      uVar3 = 1;

    }

  }

  return uVar3;

}





/* nickname_fade_out_coef @ 0x0235C50C */



undefined2 nickname_fade_out_coef(int param_1,int param_2)



{

  undefined2 quotient;

  

  quotient = bios_div((param_2 - param_1) * 0x10);

  return quotient;

}





/* nickname_fade_in_coef @ 0x0235C524 */



undefined2 nickname_fade_in_coef(int param_1)



{

  undefined2 quotient;

  

  quotient = bios_div(param_1 << 4);

  return quotient;

}





/* nickname_draw_keyboard @ 0x0235C538 */



void nickname_draw_keyboard(int param_1)



{

  undefined4 quotient;

  undefined4 uVar2;

  int kbd_state;

  int *piVar4;

  int iVar5;

  int iVar6;

  short local_40;

  short sStack_3e;

  short sStack_3c;

  short sStack_3a;

  short sStack_38;

  short sStack_36;

  short sStack_34;

  short sStack_32;

  int local_30;

  int local_2c;

  int local_28;

  int aiStack_24 [4];

  

  vram_handle = bios_get_resource();

  kbd_get_cursor_corners(&local_40);

  vram_handle = bios_get_resource();

  bios_set_sprite_pos(uVar2,DAT_02003d24/*0x023C0ED8*/,DAT_02003d28/*0x023A5644*/,0x10,(int)local_40,sStack_3e + param_1,1,0);

  vram_handle = bios_get_resource();

  bios_set_sprite_pos(uVar2,DAT_02003d24,DAT_02003d28,0x11,(int)sStack_3c,sStack_3a + param_1,1,0);

  vram_handle = bios_get_resource();

  bios_set_sprite_pos(uVar2,DAT_02003d24,DAT_02003d28,0x12,(int)sStack_38,sStack_36 + param_1,1,0);

  vram_handle = bios_get_resource();

  bios_set_sprite_pos(uVar2,DAT_02003d24,DAT_02003d28,0x13,(int)sStack_34,sStack_32 + param_1,1,0);

  kbd_state = kbd_get_page();

  if (kbd_state == 0) {

    vram_handle = bios_get_resource();

    bios_set_sprite_pos(uVar2,DAT_02003d24,DAT_02003d28,0x18,0,param_1,1,0);

  }

  else {

    vram_handle = bios_get_resource();

    bios_set_sprite_pos(uVar2,DAT_02003d24,DAT_02003d28,0x19,0,param_1,1,0);

  }

  kbd_state = 0;

  do {

    bios_set_oam_pos(DAT_02003d2c/*0x02373FBC*/ + kbd_state * 0x2c,kbd_state << 4,param_1,0,1);

    kbd_state = kbd_state + 1;

  } while (kbd_state < 10);

  kbd_state = text_has_visible_char();

  if (kbd_state != 0) {

    bios_set_oam_pos(DAT_02003d30/*0x02373F64*/,0,param_1,0,1);

  }

  sysinfo = (int *)bios_get_sysinfo();

  if (-1 < *piVar4 << 0x17) {

    bios_set_oam_pos(DAT_02003d34/*0x02373F90*/,0,param_1,0,1);

  }

  kbd_state = text_has_visible_char();

  if (kbd_state == 0) {

    uVar2 = 10;

  }

  else {

    kbd_state = bios_check_dpad2(DAT_02003d38/*0x02373F58*/,5);

    if (kbd_state == 1) {

      uVar2 = 0xf;

    }

    else {

      uVar2 = 10;

    }

  }

  bios_set_sprite_anim(uVar1,DAT_02003d24,DAT_02003d28,0x17,0,param_1,uVar2,1);

  sysinfo = (int *)bios_get_sysinfo();

  if (*piVar4 << 0x17 < 0) {

    uVar2 = 10;

  }

  else {

    kbd_state = bios_check_dpad2(DAT_02003d38,6);

    if (kbd_state == 1) {

      uVar2 = 0xf;

    }

    else {

      uVar2 = 10;

    }

  }

  bios_set_sprite_anim(uVar1,DAT_02003d24,DAT_02003d28,0x16,0,param_1,uVar2,1);

  local_30 = *DAT_02003d3c/*0x02373500*/;

  local_2c = DAT_02003d3c[1];

  local_28 = DAT_02003d3c[2];

  bios_setup_dma_channel(aiStack_24,0xc);

  if ((*DAT_02003d40/*FW_LANG_FLAGS*/ & 7) == 0) {

    piVar4 = &local_30;

  }

  else {

    piVar4 = aiStack_24;

  }

  kbd_state = kbd_get_page();

  if (kbd_state == 0) {

    uVar2 = 0xf;

  }

  else {

    uVar2 = 2;

  }

  bios_set_sprite_anim(uVar1,DAT_02003d24,DAT_02003d28,0xb,0,*piVar4 + param_1,uVar2,1);

  kbd_state = kbd_get_page();

  if (kbd_state == 2) {

    uVar2 = 0xf;

  }

  else {

    uVar2 = 2;

  }

  bios_set_sprite_anim(uVar1,DAT_02003d24,DAT_02003d28,0xc,0,piVar4[1] + param_1,uVar2,1);

  kbd_state = kbd_get_page();

  if (kbd_state == 1) {

    uVar2 = 0xf;

  }

  else {

    uVar2 = 2;

  }

  bios_set_sprite_anim(uVar1,DAT_02003d24,DAT_02003d28,0xd,0,piVar4[2] + param_1,uVar2,1);

  kbd_state = kbd_get_page();

  if (kbd_state == 3) {

    uVar2 = 0xf;

  }

  else {

    uVar2 = 2;

  }

  bios_set_sprite_anim(uVar1,DAT_02003d24,DAT_02003d28,0xe,0,param_1,uVar2,1);

  kbd_state = kbd_get_page();

  if (kbd_state == 4) {

    uVar2 = 0xf;

  }

  else {

    uVar2 = 2;

  }

  bios_set_sprite_anim(uVar1,DAT_02003d24,DAT_02003d28,0xf,0,param_1,uVar2,1);

  kbd_state = 0;

  do {

    iVar5 = text_is_cursor_at(kbd_state);

    iVar6 = kbd_state;

    if (iVar5 != 0) {

      iVar6 = 10;

    }

    if (iVar6 == 10) {

      iVar5 = iVar3 << 4;

    }

    else {

      iVar5 = 0;

    }

    bios_draw_text(uVar1,DAT_02003d24,DAT_02003d28,iVar6,iVar5,param_1,1);

    iVar3 = iVar3 + 1;

  } while (iVar3 < 10);

  bios_draw_text(uVar1,DAT_02003d24,DAT_02003d28,0x15,0,param_1,1);

  bios_draw_text(uVar1,DAT_02003d24,DAT_02003d28,0x14,0,param_1,1);

  return;

}





/* nickname_update_labels @ 0x0235C864 */



void nickname_update_labels(void)



{

  int iVar1;

  int iVar2;

  undefined2 local_18;

  undefined2 local_16;

  

  i = 0;

  do {

    iVar1 = text_get_length();

    if (i < iVar1) {

      iVar1 = text_get_chars();

      local_18 = *(undefined2 *)(iVar1 + i * 2);

      local_16 = 0;

      bios_update_oam(DAT_02003d9c/*0x02373FBC*/ + i * 0x2c,&local_18);

    }

    else {

      local_18 = 0x20;

      local_16 = 0;

      bios_update_oam(DAT_02003d9c + i * 0x2c,&local_18);

    }

    i = i + 1;

  } while (i < 10);

  return;

}





/* nickname_setup @ 0x0235C8C0 */



void nickname_setup(void)



{

  undefined4 uVar1;

  int i;

  int i;

  undefined2 local_18;

  undefined2 local_16;

  

  text_edit_nickname();

  i = 0;

  do {

    i = DAT_02003e10/*0x02373FBC*/ + i * 0x2c;

    sprite_sys = bios_get_sprite_sys();

    bios_set_cell_frame(uVar1,iVar2,DAT_02003e14/*0x023A6250*/,0);

    local_18 = 0x20;

    local_16 = 0;

    bios_update_oam(iVar2,&local_18);

    i = i + 1;

  } while (i < 10);

  sprite_sys = bios_get_sprite_sys();

  bios_create_sprite(uVar1,DAT_02003e18/*0x02373F64*/,DAT_02003e14,0xa1);

  sprite_sys = bios_get_sprite_sys();

  bios_create_sprite(uVar1,DAT_02003e1c/*0x02373F90*/,DAT_02003e14,0xa0);

  repeat_set_keys(DAT_02003e20);

  bios_load_pal_set(DAT_02003e24/*0x02373F58*/);

  kbd_load_palette();

  return;

}





/* nickname_next_screen @ 0x0235C948 */



undefined4 nickname_next_screen(void)



{

  int *piVar1;

  undefined4 uVar2;

  

  sysinfo = (int *)bios_get_sysinfo();

  if (*piVar1 << 0x17 < 0) {

    uVar2 = 5;

  }

  else {

    uVar2 = 1;

  }

  return uVar2;

}





/* screen7_nickname_leave @ 0x0235C968 */



bool screen7_nickname_leave(void)



{

  int *piVar1;

  int touch;

  undefined4 uVar3;

  undefined4 uVar4;

  

  touch = bios_check_touch();

  if ((touch == 0) && (*DAT_02003ed0/*0x02373F50*/ < 0x10)) {

    *DAT_02003ed0 = *DAT_02003ed0 + 1;

  }

  uVar3 = nickname_fade_in_coef(*DAT_02003ed0,0x10);

  uVar4 = nickname_fade_out_coef(*DAT_02003ed0,0x10);

  bios_dma_setup(DAT_02003ed4/*REG_SUB_BLDCNT*/,8,1,uVar4,uVar3);

  piVar1 = DAT_02003ed0;

  *DAT_02003ee0 = (-0x38 - *DAT_02003ed0) * 0x10000 & DAT_02003ed8 | DAT_02003edc;

  nickname_draw_keyboard(*piVar1);

  iVar2 = *DAT_02003ed0;

  if (iVar2 == 0x10) {

    *DAT_02003ed0 = 0;

    *DAT_02003ee4/*REG_SUB_DISPCNT*/ = *DAT_02003ee4 & DAT_02003ee8 | DAT_02003eec;

    *DAT_02003ee0 = 0;

  }

  return iVar2 == 0x10;

}





/* screen7_nickname_enter @ 0x0235CA10 */



bool screen7_nickname_enter(void)



{

  int *piVar1;

  undefined4 uVar2;

  undefined4 uVar3;

  int iVar4;

  

  if (*DAT_02003f70/*0x02373F50*/ < 0x10) {

    *DAT_02003f70 = *DAT_02003f70 + 1;

  }

  *DAT_02003f74/*REG_SUB_DISPCNT*/ = *DAT_02003f74 & DAT_02003f78 | DAT_02003f7c;

  uVar2 = nickname_fade_out_coef(*DAT_02003f70,0x10);

  uVar3 = nickname_fade_in_coef(*DAT_02003f70,0x10);

  bios_dma_setup(DAT_02003f80/*REG_SUB_BLDCNT*/,8,1,uVar3,uVar2);

  piVar1 = DAT_02003f70;

  *DAT_02003f8c = (*DAT_02003f70 + -0x48) * 0x10000 & DAT_02003f84 | DAT_02003f88;

  nickname_draw_keyboard(-(*piVar1 + -0x10));

  bios_disable_blend();

  iVar4 = *DAT_02003f70;

  if (iVar4 == 0x10) {

    *DAT_02003f70 = 0;

  }

  return iVar4 == 0x10;

}





/* screen7_nickname_run @ 0x0235CAB0 */



int screen7_nickname_run(void)



{

  undefined1 uVar1;

  undefined4 uVar2;

  undefined4 uVar3;

  int iVar4;

  uint anim_val;

  int *piVar6;

  int iVar7;

  

  iVar7 = 0;

  tm_buf = kbd_get_chr();

  tile_buf = kbd_chr_size();

  bios_dma_copy_vram(uVar2,*DAT_0200414c/*0x02373F54*/ << 5,uVar3);

  bios_update_input(DAT_02004150/*0x02373F58*/,DAT_02004154/*0x023A4AE8*/);

  repeat_update();

  iVar4 = bios_check_transition(0);

  if (iVar4 == 0) {

    anim_val = repeat_get_keys();

    if ((anim_val & 1) == 0) {

      trans_done = bios_check_transition(1);

      if ((trans_done != 0) && (trans_done = repeat_get_keys(), trans_done == 0)) {

        trans_done = text_get_length();

        if (0 < trans_done) {

          bios_play_sfx(8);

        }

        text_backspace();

      }

      goto LAB_02003ffa;

    }

  }

  kbd_press_cursor_key();

LAB_02003ffa:

  trans_done = bios_check_button(DAT_02004158);

  if (trans_done == 0) {

    anim_val = repeat_get_keys();

    if ((anim_val & DAT_0200415c) != 0) {

      text_cycle_kana();

    }

  }

  else {

    kbd_next_page();

  }

  kbd_update();

  text_apply_key();

  trans_done = nickname_ok_pushed();

  if (trans_done == 0) {

    trans_done = nickname_cancel_pushed();

    if (trans_done != 0) {

      sysinfo = (int *)bios_get_sysinfo();

      if (*piVar6 << 0x17 < 0) {

        bios_play_sfx(0xf);

      }

      else {

        bios_play_sfx(0x20);

        iVar7 = nickname_next_screen();

      }

    }

  }

  else {

    *DAT_02004160 = 0;

    bios_memset16(0,DAT_02004164/*FW_NICKNAME*/,0x14);

    trans_done = text_get_length();

    uVar2 = text_get_chars();

    bios_memcpy16(uVar2,DAT_02004164,trans_done * 2);

    uVar1 = text_get_length();

    *DAT_02004168/*FW_NICK_LEN*/ = uVar1;

    bios_fw_save(DAT_0200416c/*FW_VERSION*/);

    sysinfo = (int *)bios_get_sysinfo();

    if (*piVar6 << 0x17 < 0) {

      guide_complete_step(6);

    }

    sysinfo = (int *)bios_get_sysinfo();

    if (*piVar6 << 0x17 < 0) {

      guide_complete_step(4);

    }

    else {

      bios_get_cell_data();

    }

    bios_load_cell_screen(0x58,0);

    bios_clear_screen();

    bios_setup_main_disp();

    iVar7 = nickname_next_screen();

  }

  trans_done = bios_check_anim_done(DAT_02004150,0);

  if (trans_done == 0) {

    trans_done = bios_check_anim_done(DAT_02004150,1);

    if (trans_done == 0) {

      trans_done = bios_check_anim_done(DAT_02004150,2);

      if (trans_done == 0) {

        trans_done = bios_check_anim_done(DAT_02004150,3);

        if (trans_done == 0) {

          trans_done = bios_check_anim_done(DAT_02004150,4);

          if (trans_done != 0) {

            kbd_select_tab(4);

          }

        }

        else {

          kbd_select_tab(3);

        }

      }

      else {

        kbd_select_tab(2);

      }

    }

    else {

      kbd_select_tab(1);

    }

  }

  else {

    kbd_select_tab(0);

  }

  nickname_update_labels();

  nickname_draw_keyboard(0);

  if (iVar7 != 0) {

    bios_hide_sprites();

  }

  return iVar7;

}





/* screen7_nickname_init @ 0x0235CC90 */



void screen7_nickname_init(void)



{

  int *sysinfo;

  undefined4 tile_buf;

  undefined4 tm_buf;

  int *sysinfo2;

  

  sysinfo = (int *)bios_get_sysinfo();

  kbd_build_screen(DAT_02004224/*0x02374174*/,10,*DAT_02004228/*0x02373F54*/);

  kbd_setup(0x28,0x38,1);

  *DAT_0200422c/*REG_SUB_BG0HOFS*/ = 0;

  *DAT_02004230/*REG_SUB_BG0CNT*/ = *DAT_02004230 & 0x43 | 0x10;

  *DAT_02004234/*REG_SUB_BG3CNT*/ = *DAT_02004234 & 0x43 | (ushort)DAT_02004238;

  *DAT_0200423c/*REG_SUB_DISPCNT*/ = *DAT_0200423c & DAT_02004240 | DAT_02004244;

  bios_clear_tilemap(DAT_02004224,0,DAT_02004248);

  tm_buf = kbd_get_chr();

  tile_buf = kbd_chr_size();

  bios_dma_copy_vram(tile_buf,*DAT_02004228 << 5,tm_buf);

  sysinfo = (int *)bios_get_sysinfo();

  if (*sysinfo2 << 0x17 < 0) {

    guide_go_to_step(4);

  }

  nickname_setup();

  if (*sysinfo << 0x17 < 0) {

    bios_setup_sub_disp();

    bios_setup_sub_disp2();

  }

  *DAT_0200424c/*0x02373F50*/ = 0;

  bios_load_bg(0x20);

  bios_load_bg(0x28,1);

  return;

}





/* message_fade_out_coef @ 0x0235CD70 */



undefined2 message_fade_out_coef(int param_1,int param_2)



{

  undefined2 quotient;

  

  quotient = bios_div((param_2 - param_1) * 0x10);

  return quotient;

}





/* message_fade_in_coef @ 0x0235CD88 */



undefined2 message_fade_in_coef(int param_1)



{

  undefined2 quotient;

  

  quotient = bios_div(param_1 << 4);

  return quotient;

}





/* message_cancel_pushed @ 0x0235CD9C */



undefined4 message_cancel_pushed(void)



{

  int anim_done;

  undefined4 uVar2;

  uint uVar3;

  short local_18;

  short sStack_16;

  

  kbd_get_cursor_corners(&local_18);

  anim_done = bios_check_anim_done(DAT_020042c0/*0x0237497C*/,6);

  if (anim_done == 0) {

    anim_val = repeat_get_keys();

    if ((((anim_val & 1) == 0) || (local_18 != 0x2c)) || (sStack_16 != 0x91)) {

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





/* message_ok_pushed @ 0x0235CDE4 */



undefined4 message_ok_pushed(void)



{

  int anim_done;

  uint uVar2;

  undefined4 result;

  short local_18;

  short sStack_16;

  

  kbd_get_cursor_corners(&local_18);

  anim_done = bios_check_anim_done(DAT_02004304/*0x0237497C*/,5);

  if ((anim_done == 0) &&

     (((uVar2 = repeat_get_keys(), (uVar2 & 1) == 0 || (local_18 != 0x90)) || (sStack_16 != 0x91))))

  {

    result = 0;

  }

  else {

    result = 1;

  }

  return result;

}





/* message_update_labels @ 0x0235CE28 */



void message_update_labels(void)



{

  int anim_done;

  int iVar2;

  undefined2 local_18;

  undefined2 local_16;

  

  i = 0;

  do {

    iVar1 = text_get_length();

    if (i < iVar1) {

      iVar1 = text_get_chars();

      local_18 = *(undefined2 *)(iVar1 + i * 2);

      local_16 = 0;

      bios_update_oam(DAT_02004360/*0x023749E0*/ + i * 0x2c,&local_18);

    }

    else {

      local_18 = 0x20;

      local_16 = 0;

      bios_update_oam(DAT_02004360 + i * 0x2c,&local_18);

    }

    i = i + 1;

  } while (i < 0x1a);

  return;

}





/* message_setup @ 0x0235CE84 */



void message_setup(void)



{

  undefined4 uVar1;

  int i;

  int iVar3;

  undefined2 local_18;

  undefined2 local_16;

  

  text_edit_message();

  iVar3 = 0;

  do {

    i = DAT_020043d4/*0x023749E0*/ + iVar3 * 0x2c;

    sprite_sys = bios_get_sprite_sys();

    bios_set_cell_frame(uVar1,i,DAT_020043d8/*0x023A60E0*/,0);

    local_18 = 0x20;

    local_16 = 0;

    bios_update_oam(iVar2,&local_18);

    i = i + 1;

  } while (i < 0x1a);

  sprite_sys = bios_get_sprite_sys();

  bios_create_sprite(uVar1,DAT_020043dc/*0x02374988*/,DAT_020043d8,0x12);

  sprite_sys = bios_get_sprite_sys();

  bios_create_sprite(uVar1,DAT_020043e0/*0x023749B4*/,DAT_020043d8,0x11);

  repeat_set_keys(DAT_020043e4);

  bios_load_pal_set(DAT_020043e8/*0x0237497C*/);

  kbd_load_palette();

  return;

}





/* message_draw_keyboard @ 0x0235CF0C */



void message_draw_keyboard(int param_1)



{

  undefined4 uVar1;

  undefined4 uVar2;

  int i;

  int iVar4;

  int iVar5;

  int extraout_r1;

  int extraout_r1_00;

  int *piVar6;

  int local_48;

  int local_40;

  short local_3c;

  short sStack_3a;

  short sStack_38;

  short sStack_36;

  short sStack_34;

  short sStack_32;

  short sStack_30;

  short sStack_2e;

  int local_2c;

  int local_28;

  int local_24;

  int aiStack_20 [3];

  

  vram_handle = bios_get_resource();

  kbd_get_cursor_corners(&local_3c);

  vram_handle = bios_get_resource();

  bios_set_sprite_pos(uVar2,DAT_020046f4/*0x023C0ED8*/,DAT_020046f8/*0x023A5334*/,0x1d,(int)local_3c,sStack_3a + param_1,1,0);

  vram_handle = bios_get_resource();

  bios_set_sprite_pos(uVar2,DAT_020046f4,DAT_020046f8,0x1e,(int)sStack_38,sStack_36 + param_1,1,0);

  vram_handle = bios_get_resource();

  bios_set_sprite_pos(uVar2,DAT_020046f4,DAT_020046f8,0x1f,(int)sStack_34,sStack_32 + param_1,1,0);

  vram_handle = bios_get_resource();

  bios_set_sprite_pos(uVar2,DAT_020046f4,DAT_020046f8,0x20,(int)sStack_30,sStack_2e + param_1,1,0);

  i = kbd_get_page();

  if (i == 0) {

    vram_handle = bios_get_resource();

    bios_set_sprite_pos(uVar2,DAT_020046f4,DAT_020046f8,0x28,0,param_1,1,0);

  }

  else {

    vram_handle = bios_get_resource();

    bios_set_sprite_pos(uVar2,DAT_020046f4,DAT_020046f8,0x29,0,param_1,1,0);

  }

  i = 0;

  do {

    bios_div(i,0xd);

    quotient = bios_div(i,0xd);

    bios_set_oam_pos(DAT_020046fc/*0x023749E0*/ + i * 0x2c,extraout_r1 << 4,param_1 + quotient * 0x10,0,1);

    i = i + 1;

  } while (i < 0x1a);

  bios_set_oam_pos(DAT_02004700/*0x02374988*/,0,param_1,0,1);

  i = bios_check_dpad2(DAT_02004704/*0x0237497C*/,5);

  if (i == 1) {

    uVar2 = 0xf;

  }

  else {

    uVar2 = 10;

  }

  bios_set_sprite_anim(uVar1,DAT_020046f4,DAT_020046f8,0x27,0,param_1,uVar2,1);

  bios_set_oam_pos(DAT_02004708/*0x023749B4*/,0,param_1,0,1);

  i = bios_check_dpad2(DAT_02004704,6);

  if (i == 1) {

    uVar2 = 0xf;

  }

  else {

    uVar2 = 10;

  }

  bios_set_sprite_anim(uVar1,DAT_020046f4,DAT_020046f8,0x26,0,param_1,uVar2,1);

  local_2c = *DAT_0200470c/*0x0237350C*/;

  local_28 = DAT_0200470c[1];

  local_24 = DAT_0200470c[2];

  bios_setup_dma_channel(aiStack_20,0xc);

  if ((*DAT_02004710/*FW_LANG_FLAGS*/ & 7) == 0) {

    piVar6 = &local_2c;

  }

  else {

    piVar6 = aiStack_20;

  }

  i = kbd_get_page();

  if (i == 0) {

    uVar2 = 0xf;

  }

  else {

    uVar2 = 2;

  }

  bios_set_sprite_anim(uVar1,DAT_020046f4,DAT_020046f8,0x21,0,*piVar6 + param_1,uVar2,1);

  i = kbd_get_page();

  if (i == 2) {

    uVar2 = 0xf;

  }

  else {

    uVar2 = 2;

  }

  bios_set_sprite_anim(uVar1,DAT_020046f4,DAT_020046f8,0x22,0,piVar6[1] + param_1,uVar2,1);

  i = kbd_get_page();

  if (i == 1) {

    uVar2 = 0xf;

  }

  else {

    uVar2 = 2;

  }

  bios_set_sprite_anim(uVar1,DAT_020046f4,DAT_020046f8,0x23,0,piVar6[2] + param_1,uVar2,1);

  i = kbd_get_page();

  if (i == 3) {

    uVar2 = 0xf;

  }

  else {

    uVar2 = 2;

  }

  bios_set_sprite_anim(uVar1,DAT_020046f4,DAT_020046f8,0x24,0,param_1,uVar2,1);

  i = kbd_get_page();

  if (i == 4) {

    uVar2 = 0xf;

  }

  else {

    uVar2 = 2;

  }

  bios_set_sprite_anim(uVar1,DAT_020046f4,DAT_020046f8,0x25,0,param_1,uVar2,1);

  bios_draw_text(uVar1,DAT_020046f4,DAT_020046f8,0x1a,0,param_1,1);

  bios_draw_text(uVar1,DAT_020046f4,DAT_020046f8,0x1b,0,param_1,1);

  i = 0;

  local_40 = 0;

  do {

    iVar5 = text_is_cursor_at(i);

    quotient = iVar3;

    if (iVar5 != 0) {

      quotient = 0x1c;

    }

    if (quotient == 0x1c) {

      local_48 = bios_div(iVar3,0xd);

      local_48 = local_48 << 4;

      bios_div(iVar3,0xd);

      iVar5 = extraout_r1_00 << 4;

    }

    else {

      local_48 = 0;

      iVar5 = local_40;

    }

    bios_draw_text(uVar1,DAT_020046f4,DAT_020046f8,quotient,iVar5,local_48 + param_1,1);

    iVar3 = iVar3 + 1;

  } while (iVar3 < 0x1a);

  return;

}





/* screen8_message_leave @ 0x0235D234 */



bool screen8_message_leave(void)



{

  int *piVar1;

  int touch;

  undefined4 uVar3;

  undefined4 uVar4;

  

  touch = bios_check_touch();

  if ((touch == 0) && (*DAT_02004798/*0x02374974*/ < 0x10)) {

    *DAT_02004798 = *DAT_02004798 + 1;

  }

  uVar3 = message_fade_in_coef(*DAT_02004798,0x10);

  uVar4 = message_fade_out_coef(*DAT_02004798,0x10);

  bios_dma_setup(DAT_0200479c/*REG_SUB_BLDCNT*/,8,1,uVar4,uVar3);

  piVar1 = DAT_02004798;

  *DAT_020047a8 = (-0x38 - *DAT_02004798) * 0x10000 & DAT_020047a0 | DAT_020047a4;

  message_draw_keyboard(*piVar1);

  iVar2 = *DAT_02004798;

  if (iVar2 == 0x10) {

    *DAT_02004798 = 0;

    *DAT_020047ac/*REG_SUB_DISPCNT*/ = *DAT_020047ac & DAT_020047b0 | DAT_020047b4;

  }

  return iVar2 == 0x10;

}





/* screen8_message_enter @ 0x0235D2D8 */



bool screen8_message_enter(void)



{

  int *piVar1;

  undefined4 uVar2;

  undefined4 uVar3;

  int iVar4;

  

  if (*DAT_02004838/*0x02374974*/ < 0x10) {

    *DAT_02004838 = *DAT_02004838 + 1;

  }

  uVar2 = message_fade_out_coef(*DAT_02004838,0x10);

  uVar3 = message_fade_in_coef(*DAT_02004838,0x10);

  bios_dma_setup(DAT_0200483c/*REG_SUB_BLDCNT*/,8,1,uVar3,uVar2);

  *DAT_02004840/*REG_SUB_DISPCNT*/ = *DAT_02004840 & DAT_02004844 | DAT_02004848;

  piVar1 = DAT_02004838;

  *DAT_02004854 = (*DAT_02004838 + -0x49) * 0x10000 & DAT_0200484c | DAT_02004850;

  message_draw_keyboard(-(*piVar1 + -0xf));

  bios_disable_blend();

  iVar4 = *DAT_02004838;

  if (iVar4 == 0x10) {

    *DAT_02004838 = 0;

  }

  return iVar4 == 0x10;

}





/* screen8_message_run @ 0x0235D378 */



int screen8_message_run(void)



{

  undefined1 uVar1;

  undefined4 uVar2;

  undefined4 uVar3;

  int iVar4;

  uint uVar5;

  int iVar6;

  

  iVar6 = 0;

  *DAT_020049d8 = DAT_020049d4;

  tm_buf = kbd_get_chr();

  tile_buf = kbd_chr_size();

  bios_dma_copy_vram(uVar2,*DAT_020049dc/*0x02374978*/ << 5,uVar3);

  bios_update_input(DAT_020049e0/*0x0237497C*/,DAT_020049e4/*0x023A4A68*/);

  repeat_update();

  trans_done = bios_check_transition(0);

  if (trans_done == 0) {

    anim_val = repeat_get_keys();

    if ((anim_val & 1) == 0) {

      trans_done = bios_check_transition(1);

      if ((trans_done != 0) && (trans_done = repeat_get_keys(), trans_done == 0)) {

        trans_done = text_get_length();

        if (0 < trans_done) {

          bios_play_sfx(8);

        }

        text_backspace();

      }

      goto LAB_020048c8;

    }

  }

  kbd_press_cursor_key();

LAB_020048c8:

  trans_done = bios_check_button(DAT_020049e8);

  if (trans_done == 0) {

    anim_val = repeat_get_keys();

    if ((anim_val & DAT_020049ec) != 0) {

      text_cycle_kana();

    }

  }

  else {

    kbd_next_page();

  }

  kbd_update();

  text_apply_key();

  trans_done = message_ok_pushed();

  if (trans_done == 0) {

    trans_done = message_cancel_pushed();

    if (trans_done != 0) {

      bios_play_sfx(0x20);

      iVar6 = 1;

    }

  }

  else {

    *DAT_020049f0 = 0;

    bios_memset16(0,DAT_020049f4/*FW_MESSAGE*/,0x34);

    trans_done = text_get_length();

    uVar2 = text_get_chars();

    bios_memcpy16(uVar2,DAT_020049f4,trans_done * 2);

    uVar1 = text_get_length();

    *DAT_020049f8/*FW_MSG_LEN*/ = uVar1;

    bios_fw_save(DAT_020049fc/*FW_VERSION*/);

    bios_load_cell_screen(0x50,0);

    bios_play_sfx(0x1b);

    bios_clear_screen();

    bios_setup_main_disp();

    iVar6 = 1;

  }

  trans_done = bios_check_anim_done(DAT_020049e0,0);

  if (trans_done == 0) {

    trans_done = bios_check_anim_done(DAT_020049e0,1);

    if (trans_done == 0) {

      trans_done = bios_check_anim_done(DAT_020049e0,2);

      if (trans_done == 0) {

        trans_done = bios_check_anim_done(DAT_020049e0,3);

        if (trans_done == 0) {

          trans_done = bios_check_anim_done(DAT_020049e0,4);

          if (trans_done != 0) {

            kbd_select_tab(4);

          }

        }

        else {

          kbd_select_tab(3);

        }

      }

      else {

        kbd_select_tab(2);

      }

    }

    else {

      kbd_select_tab(1);

    }

  }

  else {

    kbd_select_tab(0);

  }

  message_update_labels();

  message_draw_keyboard(0);

  if (iVar6 != 0) {

    bios_hide_sprites();

  }

  return iVar6;

}





/* screen8_message_init @ 0x0235D520 */



void screen8_message_init(void)



{

  undefined4 uVar1;

  undefined4 uVar2;

  

  kbd_build_screen(DAT_02004a8c/*0x02374E58*/,10,*DAT_02004a90/*0x02374978*/);

  kbd_setup(0x28,0x38,1);

  *DAT_02004a98 = DAT_02004a94;

  *DAT_02004a9c/*REG_SUB_BG0HOFS*/ = 0;

  *DAT_02004aa0/*REG_SUB_BG0CNT*/ = *DAT_02004aa0 & 0x43 | 0x10;

  *DAT_02004aa4/*REG_SUB_BG3CNT*/ = *DAT_02004aa4 & 0x43 | (ushort)DAT_02004aa8;

  *DAT_02004aac/*REG_SUB_DISPCNT*/ = *DAT_02004aac & DAT_02004ab0 | DAT_02004ab4;

  bios_clear_tilemap(DAT_02004a8c,0,DAT_02004ab8);

  tm_buf = kbd_get_chr();

  tile_buf = kbd_chr_size();

  bios_dma_copy_vram(uVar1,*DAT_02004a90 << 5,uVar2);

  message_setup();

  *DAT_02004abc/*0x02374974*/ = 0;

  bios_load_bg(0x20);

  bios_load_bg(0x28,1);

  return;

}





/* textbuf_last_char @ 0x0235D5E0 */



undefined2 textbuf_last_char(int param_1)



{

  if (0 < *(int *)(param_1 + 0x34)) {

    return *(undefined2 *)(param_1 + (*(int *)(param_1 + 0x34) + -1) * 2);

  }

  return 0;

}





/* textbuf_toggle_small @ 0x0235D5F4 */



void textbuf_toggle_small(undefined4 param_1)



{

  int iVar1;

  int iVar2;

  

  iVar1 = textbuf_last_char();

  if ((iVar1 != 0) && (iVar2 = kbd_toggle_small(), iVar2 != iVar1)) {

    textbuf_delete(param_1);

    textbuf_append(iVar2,param_1);

  }

  return;

}





/* textbuf_toggle_semi_voiced @ 0x0235D620 */



void textbuf_toggle_semi_voiced(undefined4 param_1)



{

  int iVar1;

  int iVar2;

  

  iVar1 = textbuf_last_char();

  if ((iVar1 != 0) && (iVar2 = kbd_toggle_semi_voiced(), iVar2 != iVar1)) {

    textbuf_delete(param_1);

    textbuf_append(iVar2,param_1);

  }

  return;

}





/* textbuf_toggle_voiced @ 0x0235D64C */



void textbuf_toggle_voiced(undefined4 param_1)



{

  int iVar1;

  int iVar2;

  

  iVar1 = textbuf_last_char();

  if ((iVar1 != 0) && (iVar2 = kbd_toggle_voiced(), iVar2 != iVar1)) {

    textbuf_delete(param_1);

    textbuf_append(iVar2,param_1);

  }

  return;

}





/* textbuf_delete @ 0x0235D678 */



void textbuf_delete(int param_1)



{

  if (*(int *)(param_1 + 0x34) < 1) {

    bios_play_sfx(0xf);

  }

  else {

    *(int *)(param_1 + 0x34) = *(int *)(param_1 + 0x34) + -1;

  }

  return;

}





/* textbuf_append @ 0x0235D694 */



void textbuf_append(undefined2 param_1,int param_2)



{

  if (*(int *)(param_2 + 0x34) == *(int *)(param_2 + 0x38)) {

    textbuf_delete(param_2);

  }

  *(undefined2 *)(param_2 + *(int *)(param_2 + 0x34) * 2) = param_1;

  *(int *)(param_2 + 0x34) = *(int *)(param_2 + 0x34) + 1;

  return;

}





/* textbuf_set @ 0x0235D6C0 */



void textbuf_set(int param_1,undefined4 param_2,int param_3,undefined4 param_4)



{

  bios_memcpy16(param_2,param_1,param_3 << 1);

  *(int *)(param_1 + 0x34) = param_3;

  *(undefined4 *)(param_1 + 0x38) = param_4;

  return;

}





/* text_cycle_kana @ 0x0235D6DC */



void text_cycle_kana(void)



{

  int kbd_state;

  undefined4 ctx;

  

  kbd_state = kbd_get_page();

  if ((kbd_state == 1) && (kbd_state = text_get_length(), 0 < kbd_state)) {

    ctx = textbuf_last_char(DAT_02004bf0/*0x02375658*/);

    textbuf_delete(DAT_02004bf0);

    ctx = kbd_next_kana_form(ctx);

    textbuf_append(ctx,DAT_02004bf0);

  }

  return;

}





/* text_is_cursor_at @ 0x0235D714 */



undefined4 text_is_cursor_at(int param_1)



{

  bool bVar1;

  undefined4 uVar2;

  

  uVar2 = 1;

  if (param_1 != *(int *)(DAT_02004c20/*0x02375658*/ + 0x34)) {

    bVar1 = false;

    if ((*(int *)(DAT_02004c20 + 0x34) == *(int *)(DAT_02004c20 + 0x38)) &&

       (param_1 == *(int *)(DAT_02004c20 + 0x38) + -1)) {

      bVar1 = true;

    }

    if (!bVar1) {

      result = 0;

    }

  }

  return result;

}





/* text_backspace @ 0x0235D744 */



void text_backspace(void)



{

                    /* WARNING: Could not recover jumptable at 0x02004c28. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02004c30/*0x0235D679*/)(DAT_02004c2c/*0x02375658*/);

  return;

}





/* text_has_visible_char @ 0x0235D754 */



undefined4 text_has_visible_char(void)



{

  uint uVar1;

  int iVar2;

  

  iVar2 = 0;

  while( true ) {

    if (*(int *)(DAT_02004c60/*0x02375658*/ + 0x34) <= iVar2) {

      return 0;

    }

    uVar1 = (uint)*(ushort *)(DAT_02004c60 + iVar2 * 2);

    if ((uVar1 != 0x20) && (uVar1 != DAT_02004c64)) break;

    iVar2 = iVar2 + 1;

  }

  return 1;

}





/* text_get_length @ 0x0235D788 */



undefined4 text_get_length(void)



{

  return *(undefined4 *)(DAT_02004c70/*0x02375658*/ + 0x34);

}





/* text_get_chars @ 0x0235D794 */



undefined4 text_get_chars(void)



{

  return DAT_02004c78/*0x02375658*/;

}





/* text_apply_key @ 0x0235D79C */



void text_apply_key(void)



{

  int iVar1;

  

  iVar1 = kbd_get_char();

  if (iVar1 != 0) {

    switch(iVar1) {

    case 7:

      textbuf_toggle_voiced(DAT_02004cd4/*0x02375658*/);

      break;

    case 8:

      textbuf_delete(DAT_02004cd4);

      break;

    case 9:

      textbuf_toggle_semi_voiced(DAT_02004cd4);

      break;

    case 10:

      break;

    case 0xb:

      textbuf_toggle_small(DAT_02004cd4);

      break;

    default:

      textbuf_append(iVar1,DAT_02004cd4);

    }

  }

  return;

}





/* text_edit_message @ 0x0235D7F8 */



void text_edit_message(void)



{

  textbuf_set(DAT_02004cfc/*0x02375658*/,DAT_02004d00/*FW_FAV_COLOR*/ + 0x1a,*(undefined1 *)(DAT_02004d00 + 0x4e),0x1a);

  *(undefined4 *)(DAT_02004cfc + 0x3c) = 1;

  return;

}





/* text_edit_nickname @ 0x0235D824 */



void text_edit_nickname(void)



{

  textbuf_set(DAT_02004d24/*0x02375658*/,DAT_02004d28/*FW_FAV_COLOR*/ + 4,*(undefined1 *)(DAT_02004d28 + 0x18),10);

  *(undefined4 *)(DAT_02004d24 + 0x3c) = 0;

  return;

}





/* screen9_alarm_leave @ 0x0235D84C */



int screen9_alarm_leave(void)



{

  int ctx;

  

  ctx = slide_leave(DAT_02004d54/*0x023756A8*/,DAT_02004d58/*0x0237569C*/);

  alarm_slide_title();

  alarm_draw_screen();

  if (ctx != 0) {

    gui_set_bar_drawn(1);

  }

  return iVar1;

}





/* screen9_alarm_run @ 0x0235D87C */



int screen9_alarm_run(void)



{

  int iVar1;

  int iVar2;

  

  iVar2 = 0;

  bios_update_input(DAT_02004e48/*0x0237573C*/,DAT_02004e4c/*0x023A4780*/);

  bios_init_alarm(DAT_02004e50/*0x023756E8*/);

  switch(*(undefined4 *)(DAT_02004e54/*0x0237569C*/ + 0x68)) {

  case 0:

    if (*(int *)(DAT_02004e54 + 4) == 0) {

      iVar2 = alarm_input(DAT_02004e48);

    }

    else if (*(int *)(DAT_02004e54 + 4) == 1) {

      iVar2 = alarm_message_closed();

    }

    break;

  case 1:

    ctx = bios_alarm_inc_min(DAT_02004e48,DAT_02004e58/*0x023756D4*/);

    if (ctx != 0) {

      alarm_test_end();

    }

    break;

  case 2:

    bios_alarm_save(DAT_02004e48,DAT_02004e58);

    break;

  case 3:

    bios_alarm_dec_hour(DAT_02004e58);

    break;

  case 4:

    bios_alarm_inc_hour(DAT_02004e58);

    break;

  case 5:

    bios_alarm_toggle(DAT_02004e58);

    break;

  case 6:

    bios_alarm_set_min(DAT_02004e58);

    break;

  case 7:

    bios_alarm_set_hour(DAT_02004e58);

    break;

  case 8:

    ctx = bios_alarm_check(DAT_02004e48,DAT_02004e58);

    if (ctx != 0) {

      alarm_test_end();

    }

    break;

  case 9:

    bios_init_alarm_struct(DAT_02004e58);

  }

  if (ctx != 0) {

    bios_dma_setup(DAT_02004e5c/*REG_SUB_BLDCNT*/,0,1,0x10,0);

    bios_hide_sprites();

    *(undefined4 *)(DAT_02004e54 + 0x2c) = 1;

  }

  bios_alarm_dec_min(DAT_02004e58);

  alarm_slide_title();

  alarm_draw_screen();

  return ctx;

}





/* screen9_alarm_enter @ 0x0235D980 */



undefined4 screen9_alarm_enter(void)



{

  undefined4 *puVar1;

  int ctx;

  undefined4 uVar3;

  

  uVar3 = 0;

  if (DAT_02004eac/*0x0237569C*/[5] == 0) {

    ctx = slide_enter(DAT_02004eb0/*0x023756A8*/);

    puVar1 = DAT_02004eac;

    if (iVar2 != 0) {

      *DAT_02004eac = 0;

      *(undefined4 *)(DAT_02004eb4/*0x0237571C*/ + 0x2c) = 1;

      puVar1[5] = 1;

    }

  }

  else if ((DAT_02004eac[5] == 1) && (iVar2 = slide_arrows_in(DAT_02004eb0), iVar2 != 0)) {

    bios_disable_blend();

    uVar3 = 1;

  }

  alarm_slide_title();

  alarm_draw_screen();

  return uVar3;

}





/* screen9_alarm_init @ 0x0235D9D8 */



void screen9_alarm_init(void)



{

  int iVar1;

  undefined4 sprite_sys;

  undefined2 *alarm_data_ptr;

  ushort *bgcnt_ptr;

  

  bios_memset_struct(0,DAT_02004f9c/*0x0237569C*/,DAT_02004fa0);

  alarm_data_ptr = DAT_02004fa4/*FW_ALARM_HOUR*/;

  iVar1 = DAT_02004f9c;

  *(undefined2 *)(DAT_02004f9c + 0x30) = *DAT_02004fa4;

  *(undefined2 *)(iVar1 + 0x32) = alarm_data_ptr[1];

  *(undefined2 *)(iVar1 + 0x34) = alarm_data_ptr[2];

  bios_setup_alarm_disp(DAT_02004fa8/*0x023756D4*/,0x11,2);

  iVar1 = DAT_02004f9c;

  *(undefined4 *)(DAT_02004f9c + 0x18) = 2;

  *(undefined4 *)(iVar1 + 0x1c) = 2;

  *(undefined4 *)(iVar1 + 0x20) = 2;

  *(undefined4 *)(iVar1 + 0x24) = 2;

  slide_init(DAT_02004fac/*0x023756A8*/);

  *(undefined4 *)(DAT_02004f9c + 0x28) = 0xffffffd0;

  bgcnt_ptr = DAT_02004fb0/*REG_SUB_BG1CNT*/;

  *DAT_02004fb0 = *DAT_02004fb0 & 0x43 | (ushort)DAT_02004fb4;

  *DAT_02004fb8/*REG_SUB_BG1HOFS*/ = 0;

  *bgcnt_ptr = *bgcnt_ptr & 0xfffc;

  *DAT_02004fbc/*REG_SUB_DISPCNT*/ = *DAT_02004fbc & DAT_02004fc0 | DAT_02004fc4;

  bios_dma_setup(DAT_02004fc8/*REG_SUB_BLDCNT*/,0,1,0,0x10);

  sprite_sys = bios_get_sprite_sys();

  bios_create_sprite(sprite_sys,DAT_02004fcc/*0x02375710*/,DAT_02004fd0/*0x023A5924*/,0x61);

  bios_create_sprite(sprite_sys,DAT_02004fd4/*0x0237574C*/,DAT_02004fd8/*0x023A577C*/,0x14);

  bios_create_sprite(sprite_sys,DAT_02004fdc/*0x02375778*/,DAT_02004fd8,0x15);

  bios_create_sprite(sprite_sys,DAT_02004fe0/*0x023757A4*/,DAT_02004fd8,0x13);

  gui_set_bar_drawn(0);

  bios_load_pal_set(DAT_02004fe4/*0x0237573C*/);

  bios_set_scroll_limit(0xc0);

  bios_clock_get_year(DAT_02004fe8/*0x0235E135*/);

  bios_load_bg(0x1f,0);

  bios_load_bg(0x27,1);

  return;

}





/* alarm_message_closed @ 0x0235DB0C */



bool alarm_message_closed(void)



{

  int touch;

  

  touch = bios_check_touch();

  return touch == 0;

}





/* alarm_input @ 0x0235DB24 */



undefined4 alarm_input(undefined4 param_1)



{

  int touch;

  int iVar2;

  int ctx;

  undefined4 uVar4;

  uint uVar5;

  uint uVar6;

  undefined4 uVar7;

  

  ctx = DAT_020052c4/*0x0237569C*/;

  uVar7 = 0;

  touch = *(int *)(DAT_020052c4 + 8);

  iVar2 = *(int *)(DAT_020052c4 + 0x6c);

  if (iVar2 == 2) {

    *(undefined4 *)(DAT_020052c4 + 0x6c) = 0;

    *(undefined4 *)(iVar3 + 0x68) = 2;

    bios_load_cell_screen(0x3a,1);

  }

  else if (iVar2 == 3) {

    bios_set_display_mode();

    *(undefined4 *)(DAT_020052c4 + 0x2c) = 1;

    bios_set_fade_mode();

    iVar3 = DAT_020052c4;

    *(undefined4 *)(DAT_020052c4 + 0x6c) = 0;

    *(undefined4 *)(iVar3 + 0x68) = 3;

  }

  else if (iVar2 == 4) {

    bios_set_display_mode();

    iVar3 = DAT_020052c4;

    *(undefined4 *)(DAT_020052c4 + 0x2c) = 1;

    *(undefined4 *)(iVar3 + 0x6c) = 0;

    *(undefined4 *)(iVar3 + 0x68) = 4;

  }

  else if (iVar2 == 9) {

    *(undefined4 *)(DAT_020052c4 + 0x6c) = 0;

    *(undefined4 *)(iVar3 + 0x68) = 9;

  }

  else if (iVar2 == 6) {

    bios_set_display_mode();

    iVar3 = DAT_020052c4;

    *(undefined4 *)(DAT_020052c4 + 0x2c) = 1;

    *(undefined4 *)(iVar3 + 0x6c) = 0;

    *(undefined4 *)(iVar3 + 0x68) = 6;

  }

  else if ((((iVar2 == 1) || (iVar3 = bios_check_anim_done(DAT_020052c8/*0x0237573C*/,6), iVar3 != 0)) ||

           (iVar3 = bios_check_button(DAT_020052cc), iVar3 != 0)) &&

          ((*(int *)(DAT_020052c4 + 0x2c) == 0 && (*(int *)(DAT_020052c4 + 0x28) == 0)))) {

    alarm_save(DAT_020052d0/*0x023756CC*/);

    iVar3 = DAT_020052c4;

    *(undefined4 *)(DAT_020052c4 + 0x2c) = 1;

    *(uint *)(iVar3 + 0x70) = *(uint *)(iVar3 + 0x70) & 0xffffffdf;

    *(undefined4 *)(iVar3 + 0x6c) = 0;

    *(undefined4 *)(iVar3 + 0x68) = 1;

    bios_init_clock_disp(DAT_020052d4/*0x023756D4*/);

    bios_load_bg(0x25,0);

    bios_load_bg(0x29,1);

    bios_play_sfx(0x26);

  }

  uVar5 = 0;

  uVar6 = DAT_020052d8;

  if ((*(int *)(DAT_020052c4 + 8) != 0) &&

     (uVar5 = DAT_020052d8, uVar6 = 0, *(int *)(DAT_020052c4 + 8) != 1)) {

    uVar5 = 0;

  }

  iVar3 = arrow_pushed(param_1,2,uVar6 & 0x40);

  if (iVar3 == 0) {

    iVar3 = arrow_pushed(param_1,3,uVar6 & 0x80);

    if (iVar3 == 0) {

      iVar3 = arrow_pushed(param_1,0,uVar5 & 0x40);

      if (iVar3 == 0) {

        iVar3 = arrow_pushed(param_1,1,uVar5 & 0x80);

        if (iVar3 == 0) {

          iVar3 = bios_check_btn_held(param_1,4);

          if ((iVar3 == 0) && (iVar3 = bios_check_button(0x20), iVar3 == 0)) {

            iVar3 = bios_check_btn_held(param_1,5);

            if ((iVar3 != 0) || (iVar3 = bios_check_button(0x10), iVar3 != 0)) {

              *(undefined4 *)(DAT_020052c4 + 8) = 1;

            }

          }

          else {

            *(undefined4 *)(DAT_020052c4 + 8) = 0;

          }

        }

        else {

          if (*(char *)(DAT_020052dc/*0x023756BC*/ + 0x11) == '\0') {

            *(undefined1 *)(DAT_020052dc + 0x11) = 0x3b;

          }

          else {

            *(char *)(DAT_020052dc + 0x11) = *(char *)(DAT_020052dc + 0x11) + -1;

          }

          *(undefined4 *)(DAT_020052c4 + 8) = 1;

          bios_play_sfx(0x30);

        }

      }

      else {

        if (*(char *)(DAT_020052dc + 0x11) == ';') {

          *(undefined1 *)(DAT_020052dc + 0x11) = 0;

        }

        else {

          *(char *)(DAT_020052dc + 0x11) = *(char *)(DAT_020052dc + 0x11) + '\x01';

        }

        *(undefined4 *)(DAT_020052c4 + 8) = 1;

        bios_play_sfx(0x2f);

      }

    }

    else {

      if (*(char *)(DAT_020052dc + 0x10) == '\0') {

        *(undefined1 *)(DAT_020052dc + 0x10) = 0x17;

      }

      else {

        *(char *)(DAT_020052dc + 0x10) = *(char *)(DAT_020052dc + 0x10) + -1;

      }

      *(undefined4 *)(DAT_020052c4 + 8) = 0;

      bios_play_sfx(0x30);

    }

  }

  else {

    if (*(char *)(DAT_020052dc + 0x10) == '\x17') {

      *(undefined1 *)(DAT_020052dc + 0x10) = 0;

    }

    else {

      *(char *)(DAT_020052dc + 0x10) = *(char *)(DAT_020052dc + 0x10) + '\x01';

    }

    *(undefined4 *)(DAT_020052c4 + 8) = 0;

    bios_play_sfx(0x2f);

  }

  if (touch != *(int *)(DAT_020052c4 + 8)) {

    bios_play_sfx(0x1d);

  }

  uVar4 = arrow_pltt(param_1,2,uVar6 & 0x40);

  *(undefined4 *)(DAT_020052c4 + 0x18) = uVar4;

  uVar4 = arrow_pltt(param_1,3,uVar6 & 0x80);

  *(undefined4 *)(DAT_020052c4 + 0x1c) = uVar4;

  uVar4 = arrow_pltt(param_1,0,uVar5 & 0x40);

  *(undefined4 *)(DAT_020052c4 + 0x20) = uVar4;

  uVar4 = arrow_pltt(param_1,1,uVar5 & 0x80);

  iVar3 = DAT_020052c4;

  *(undefined4 *)(DAT_020052c4 + 0x24) = uVar4;

  if (*(int *)(iVar3 + 0x68) == 0) {

    iVar3 = bios_check_transition(0);

    if (iVar3 == 0) {

      iVar3 = bios_check_transition(1);

      if (iVar3 != 0) {

        bios_play_sfx(0x20);

        uVar7 = 1;

      }

    }

    else {

      alarm_save(DAT_020052d0);

      bios_load_cell_screen(0x4b,0);

      iVar3 = DAT_020052c4;

      *(undefined4 *)(DAT_020052c4 + 4) = 1;

      *(undefined4 *)(iVar3 + 0x2c) = 1;

      bios_play_sfx(0x1b);

      bios_clear_screen();

      bios_setup_main_disp();

    }

  }

  return uVar7;

}





/* alarm_draw_screen @ 0x0235DE00 */



void alarm_draw_screen(void)



{

  undefined1 uVar1;

  undefined4 uVar2;

  undefined4 uVar3;

  undefined4 extraout_r1;

  undefined4 extraout_r1_00;

  int iVar4;

  int iVar5;

  int local_24 [4];

  

  vram_handle = bios_get_resource();

  iVar5 = *(int *)(DAT_0200555c/*0x0237569C*/ + 0xc) >> 0xc;

  ctx = bios_get_scroll_anim(DAT_02005560/*0x0237573C*/,6);

  bios_set_oam_pos(DAT_02005564/*0x023757A4*/,0,*(undefined4 *)(DAT_0200555c + 0x28),0,0);

  bios_draw_animated(uVar2,DAT_02005568/*0x023C0ED8*/,DAT_0200556c/*0x023A4B1C*/,0x13,0,*(undefined4 *)(DAT_0200555c + 0x28),ctx)

  ;

  bios_update_sprites();

  bios_render_sprites();

  uVar1 = *(undefined1 *)(DAT_02005570/*0x023756BC*/ + 0x10);

  local_24[0] = bios_div(uVar1,10);

  bios_div(uVar1,10);

  uVar1 = *(undefined1 *)(DAT_02005570 + 0x11);

  local_24[1] = extraout_r1;

  local_24[2] = bios_div(uVar1,10);

  bios_div(uVar1,10);

  local_24[3] = extraout_r1_00;

  if (*(int *)(DAT_0200555c + 0x70) << 0x1e < 0) {

    bios_set_oam_pos(DAT_02005574/*0x02375710*/,0,0,0,1);

    bios_draw_line(uVar2,DAT_02005568,DAT_02005578/*0x023A4DEC*/,0);

  }

  if (*(int *)(DAT_0200555c + 8) == 0) {

    uVar2 = 0xf;

  }

  else {

    uVar2 = 2;

  }

  i = 0;

  do {

    vram_handle = bios_get_resource();

    bios_set_sprite_frame(ctx,DAT_02005568,DAT_0200556c,

                    *(undefined4 *)(DAT_02005580/*0x02373348*/ + local_24[i] * 4),

                    (int)*(short *)(DAT_0200557c/*0x02373344*/ + i * 2),iVar5,uVar2,1,3);

    i = i + 1;

  } while (i < 2);

  vram_handle = bios_get_resource();

  bios_set_sprite_frame(ctx,DAT_02005568,DAT_0200556c,0xf,0,iVar5,uVar2,1,3);

  if (*(int *)(DAT_0200555c + 8) == 1) {

    uVar2 = 0xf;

  }

  else {

    uVar2 = 2;

  }

  i = 0;

  do {

    vram_handle = bios_get_resource();

    bios_set_sprite_frame(ctx,DAT_02005568,DAT_0200556c,

                    *(undefined4 *)(DAT_02005580 + local_24[i + 2] * 4),

                    (int)*(short *)(DAT_02005584/*0x02373340*/ + i * 2),iVar5,uVar2,1,3);

    i = i + 1;

  } while (i < 2);

  vram_handle = bios_get_resource();

  bios_set_sprite_frame(ctx,DAT_02005568,DAT_0200556c,0x10,0,iVar5,uVar2,1,3);

  if (*(int *)(DAT_02005588/*0x0237571C*/ + 0x2c) != 0) {

    vram_handle = bios_get_resource();

    bios_set_sprite_frame(uVar2,DAT_02005568,DAT_0200556c,0xd,0,iVar5 + *(int *)(DAT_0200555c + 0x10),

                    *(undefined4 *)(DAT_0200555c + 0x18),1,3);

    vram_handle = bios_get_resource();

    bios_set_sprite_frame(uVar2,DAT_02005568,DAT_0200556c,0xe,0,iVar5 - *(int *)(DAT_0200555c + 0x10),

                    *(undefined4 *)(DAT_0200555c + 0x1c),1,3);

    vram_handle = bios_get_resource();

    bios_set_sprite_frame(uVar2,DAT_02005568,DAT_0200556c,0xb,0,iVar5 + *(int *)(DAT_0200555c + 0x10),

                    *(undefined4 *)(DAT_0200555c + 0x20),1,3);

    vram_handle = bios_get_resource();

    bios_set_sprite_frame(uVar2,DAT_02005568,DAT_0200556c,0xc,0,iVar5 - *(int *)(DAT_0200555c + 0x10),

                    *(undefined4 *)(DAT_0200555c + 0x24),1,3);

  }

  vram_handle = bios_get_resource();

  bios_set_sprite_pos(uVar2,DAT_02005568,DAT_0200556c,0x11,0,iVar5,1,3);

  vram_handle = bios_get_resource();

  bios_set_sprite_pos(uVar2,DAT_02005568,DAT_0200556c,0x12,0,iVar5,1,3);

  vram_handle = bios_get_resource();

  bios_set_sprite_pos(uVar2,DAT_02005568,DAT_0200556c,0,0,iVar5,1,3);

  bios_set_oam_pos(DAT_0200558c/*0x0237574C*/,0,iVar5,3,1);

  bios_set_oam_pos(DAT_02005590/*0x02375778*/,0,iVar5,3,1);

  return;

}





/* alarm_slide_title @ 0x0235E0B4 */



void alarm_slide_title(void)



{

  if (*(int *)(DAT_020055c0/*0x0237569C*/ + 0x2c) == 0) {

    if (*(int *)(DAT_020055c0 + 0x28) < 0) {

      *(int *)(DAT_020055c0 + 0x28) = *(int *)(DAT_020055c0 + 0x28) + 2;

      return;

    }

  }

  else {

    if (*(int *)(DAT_020055c0 + 0x2c) != 1) {

      return;

    }

    if (-0x30 < *(int *)(DAT_020055c0 + 0x28)) {

      *(int *)(DAT_020055c0 + 0x28) = *(int *)(DAT_020055c0 + 0x28) + -2;

    }

  }

  return;

}





/* alarm_test_end @ 0x0235E0E4 */



void alarm_test_end(void)



{

  bios_load_bg(0x1f,0);

  bios_load_bg(0x27,1);

  *(undefined4 *)(DAT_020055e4/*0x0237569C*/ + 0x2c) = 0;

  return;

}





/* alarm_save @ 0x0235E108 */



void alarm_save(undefined4 param_1)



{

  *DAT_02005608 = 0;

  bios_swi_halt(param_1,DAT_0200560c/*FW_ALARM_HOUR*/,3);

  bios_fw_save(DAT_02005610/*FW_VERSION*/);

  return;

}





/* alarm_lid_opened @ 0x0235E134 */



void alarm_lid_opened(void)



{

  int *piVar1;

  uint *puVar2;

  

  *(undefined4 *)(DAT_02005650/*0x0237569C*/ + 0x3c) = 0;

  sysinfo = (int *)bios_get_sysinfo();

  if (*piVar1 << 0x16 < 0) {

    sysinfo = (int *)bios_get_sysinfo();

    if (-1 < *piVar1 << 0x15) {

      bios_draw_number();

    }

    sysinfo = (uint *)bios_get_sysinfo();

    *sysinfo = *sysinfo | DAT_02005654;

  }

  return;

}





/* screen10_time_leave @ 0x0235E178 */



undefined4 screen10_time_leave(void)



{

  undefined4 ctx;

  

  ctx = slide_leave(DAT_02005670/*0x023757E4*/,DAT_02005674/*0x023757D0*/);

  time_draw();

  return ctx;

}





/* screen10_time_run @ 0x0235E198 */



int screen10_time_run(void)



{

  int iVar1;

  

  iVar1 = 0;

  bios_update_input(DAT_020056b8/*0x023757F0*/,DAT_020056bc/*0x023A48E0*/);

  if (*(int *)(DAT_020056c0/*0x023757D0*/ + 0x10) == 0) {

    iVar1 = time_input(DAT_020056b8);

  }

  else if (*(int *)(DAT_020056c0 + 0x10) == 1) {

    iVar1 = time_wait_message();

  }

  time_draw();

  if (iVar1 != 0) {

    bios_hide_sprites();

  }

  return iVar1;

}





/* screen10_time_enter @ 0x0235E1E4 */



undefined4 screen10_time_enter(void)



{

  undefined4 *puVar1;

  int ctx;

  undefined4 uVar3;

  

  uVar3 = 0;

  if (DAT_0200570c/*0x023757D0*/[7] == 0) {

    ctx = slide_enter(DAT_02005710/*0x023757E4*/);

    puVar1 = DAT_0200570c;

    if (ctx != 0) {

      *DAT_0200570c = 0;

      puVar1[0x10] = 1;

      puVar1[7] = 1;

    }

  }

  else if ((DAT_0200570c[7] == 1) && (iVar2 = slide_arrows_in(DAT_02005710), iVar2 != 0)) {

    bios_disable_blend();

    uVar3 = 1;

  }

  time_draw();

  return uVar3;

}





/* screen10_time_init @ 0x0235E234 */



void screen10_time_init(void)



{

  int iVar1;

  undefined4 uVar2;

  int *piVar3;

  

  bios_memset_struct(0,DAT_020057d0/*0x023757D0*/,0x9c);

  bios_init_alarm(DAT_020057d4/*0x023757D4*/);

  iVar1 = DAT_020057d0;

  *(undefined4 *)(DAT_020057d0 + 0xc) = 0;

  *(undefined4 *)(iVar1 + 0x30) = 2;

  *(undefined4 *)(iVar1 + 0x34) = 2;

  *(undefined4 *)(iVar1 + 0x38) = 2;

  *(undefined4 *)(iVar1 + 0x3c) = 2;

  slide_init(DAT_020057d8/*0x023757E4*/);

  *DAT_020057dc/*REG_SUB_DISPCNT*/ = *DAT_020057dc & DAT_020057e0 | DAT_020057e4;

  bios_dma_setup(DAT_020057e8/*REG_SUB_BLDCNT*/,0,1,0,0x10);

  bios_load_pal_set(DAT_020057ec/*0x023757F0*/);

  bios_set_scroll_limit(0xc0);

  sprite_sys = bios_get_sprite_sys();

  bios_create_sprite(uVar2,DAT_020057f0/*0x02375814*/,DAT_020057f4/*0x023A5938*/,0x62);

  bios_create_sprite(uVar2,DAT_020057f8/*0x02375840*/,DAT_020057f4,99);

  sysinfo = (int *)bios_get_sysinfo();

  if (*piVar3 << 0x17 < 0) {

    bios_setup_sub_disp();

    bios_setup_sub_disp2();

    bios_load_bg(0x1f,0);

    bios_load_bg(0x26,1);

    guide_go_to_step(7);

  }

  else {

    bios_load_bg(0x1f,0);

    bios_load_bg(0x27,1);

  }

  return;

}





/* time_wait_message @ 0x0235E31C */



undefined4 time_wait_message(void)



{

  int touch;

  undefined4 uVar2;

  

  touch = bios_check_touch();

  if (touch == 0) {

    uVar2 = time_next_screen_saved();

  }

  else {

    uVar2 = 0;

  }

  return uVar2;

}





/* time_input @ 0x0235E338 */



undefined4 time_input(undefined4 param_1)



{

  int touch;

  undefined4 uVar2;

  int *piVar3;

  uint uVar4;

  uint uVar5;

  int iVar6;

  undefined8 uVar7;

  undefined4 local_30;

  undefined1 auStack_28 [20];

  

  local_30 = 0;

  iVar6 = *(int *)(DAT_02005a44/*0x023757D0*/ + 0x2c);

  uVar4 = DAT_02005a48;

  uVar5 = 0;

  if ((trans_done != 0) && (uVar4 = 0, uVar5 = DAT_02005a48, trans_done != 1)) {

    uVar5 = 0;

  }

  touch = arrow_pushed(param_1,2,uVar4 & 0x40);

  if (touch == 0) {

    touch = arrow_pushed(param_1,3,uVar4 & 0x80);

    if (touch == 0) {

      touch = arrow_pushed(param_1,0,uVar5 & 0x40);

      if (touch == 0) {

        touch = arrow_pushed(param_1,1,uVar5 & 0x80);

        if (touch == 0) {

          touch = bios_check_btn_held(param_1,4);

          if ((touch == 0) && (touch = bios_check_button(0x20), touch == 0)) {

            touch = bios_check_btn_held(param_1,5);

            if ((touch != 0) || (touch = bios_check_button(0x10), touch != 0)) {

              *(undefined4 *)(DAT_02005a44 + 0x2c) = 1;

            }

          }

          else {

            *(undefined4 *)(DAT_02005a44 + 0x2c) = 0;

          }

        }

        else {

          if (*(int *)(DAT_02005a44 + 8) == 0) {

            *(undefined4 *)(DAT_02005a44 + 8) = 0x3b;

          }

          else {

            *(int *)(DAT_02005a44 + 8) = *(int *)(DAT_02005a44 + 8) + -1;

          }

          *(undefined4 *)(DAT_02005a44 + 0x2c) = 1;

          bios_play_sfx(0x30);

        }

      }

      else {

        if (*(int *)(DAT_02005a44 + 8) == 0x3b) {

          *(undefined4 *)(DAT_02005a44 + 8) = 0;

        }

        else {

          *(int *)(DAT_02005a44 + 8) = *(int *)(DAT_02005a44 + 8) + 1;

        }

        *(undefined4 *)(DAT_02005a44 + 0x2c) = 1;

        bios_play_sfx(0x2f);

      }

    }

    else {

      if (*(int *)(DAT_02005a44 + 4) == 0) {

        *(undefined4 *)(DAT_02005a44 + 4) = 0x17;

      }

      else {

        *(int *)(DAT_02005a44 + 4) = *(int *)(DAT_02005a44 + 4) + -1;

      }

      *(undefined4 *)(DAT_02005a44 + 0x2c) = 0;

      bios_play_sfx(0x30);

    }

  }

  else {

    if (*(int *)(DAT_02005a44 + 4) == 0x17) {

      *(undefined4 *)(DAT_02005a44 + 4) = 0;

    }

    else {

      *(int *)(DAT_02005a44 + 4) = *(int *)(DAT_02005a44 + 4) + 1;

    }

    *(undefined4 *)(DAT_02005a44 + 0x2c) = 0;

    bios_play_sfx(0x2f);

  }

  if (trans_done != *(int *)(DAT_02005a44 + 0x2c)) {

    bios_play_sfx(0x1d);

  }

  uVar2 = arrow_pltt(param_1,2,uVar4 & 0x40);

  *(undefined4 *)(DAT_02005a44 + 0x30) = uVar2;

  uVar2 = arrow_pltt(param_1,3,uVar4 & 0x80);

  *(undefined4 *)(DAT_02005a44 + 0x34) = uVar2;

  uVar2 = arrow_pltt(param_1,0,uVar5 & 0x40);

  *(undefined4 *)(DAT_02005a44 + 0x38) = uVar2;

  uVar2 = arrow_pltt(param_1,1,uVar5 & 0x80);

  *(undefined4 *)(DAT_02005a44 + 0x3c) = uVar2;

  trans_done = bios_check_transition(0);

  if (trans_done == 0) {

    trans_done = bios_check_transition(1);

    if (trans_done != 0) {

      sysinfo = (int *)bios_get_sysinfo();

      if (*piVar3 << 0x17 < 0) {

        guide_complete_step(6);

      }

      local_30 = time_next_screen_cancel();

      bios_play_sfx(0x20);

    }

  }

  else {

    bios_read_time(auStack_28);

    *(undefined4 *)(DAT_02005a44 + 0xc) = 0;

    ctx = rtc_offset_for(auStack_28,DAT_02005a4c/*0x023757D4*/);

    *DAT_02005a50/*FW_RTC_OFF*/ = ctx;

    *DAT_02005a54 = 0;

    bios_fw_save(DAT_02005a58/*FW_VERSION*/);

    sysinfo = (int *)bios_get_sysinfo();

    if (*piVar3 << 0x17 < 0) {

      guide_complete_step(8);

    }

    bios_load_cell_screen(0x5b,0);

    *(undefined4 *)(DAT_02005a44 + 0x10) = 1;

    bios_play_sfx(0x1b);

    bios_clear_screen();

    bios_setup_main_disp();

  }

  return local_30;

}





/* time_draw @ 0x0235E57C */



void time_draw(void)



{

  undefined4 uVar1;

  undefined4 extraout_r1;

  undefined4 extraout_r1_00;

  undefined4 uVar2;

  int iVar3;

  int iVar4;

  int local_28 [5];

  

  bios_get_resource();

  iVar4 = *(int *)(DAT_02005c44/*0x023757D0*/ + 0x14) >> 0xc;

  uVar2 = *(undefined4 *)(DAT_02005c44 + 4);

  local_28[0] = bios_mod(uVar2,10);

  bios_mod(uVar2,10);

  uVar2 = *(undefined4 *)(DAT_02005c44 + 8);

  local_28[1] = extraout_r1;

  local_28[2] = bios_mod(uVar2,10);

  bios_mod(uVar2,10);

  if (*(int *)(DAT_02005c44 + 0x2c) == 0) {

    uVar2 = 0xf;

  }

  else {

    uVar2 = 2;

  }

  i = 0;

  local_28[3] = extraout_r1_00;

  do {

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar1,DAT_02005c4c/*0x023C0ED8*/,DAT_02005c50/*0x023A4E84*/,

                    *(undefined4 *)(DAT_02005c54/*0x02373378*/ + local_28[i] * 4),

                    (int)*(short *)(DAT_02005c48/*0x02373370*/ + i * 2),iVar4,uVar2,1);

    i = i + 1;

  } while (i < 2);

  vram_handle = bios_get_resource();

  bios_set_sprite_anim(uVar1,DAT_02005c4c,DAT_02005c50,0x11,0,iVar4,uVar2,1);

  if (*(int *)(DAT_02005c44 + 0x2c) == 1) {

    uVar2 = 0xf;

  }

  else {

    uVar2 = 2;

  }

  i = 0;

  do {

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar1,DAT_02005c4c,DAT_02005c50,

                    *(undefined4 *)(DAT_02005c54 + local_28[i + 2] * 4),

                    (int)*(short *)(DAT_02005c58/*0x02373374*/ + i * 2),iVar4,uVar2,1);

    i = i + 1;

  } while (i < 2);

  vram_handle = bios_get_resource();

  bios_set_sprite_anim(uVar1,DAT_02005c4c,DAT_02005c50,0x12,0,iVar4,uVar2,1);

  if (*(int *)(DAT_02005c44 + 0x40) != 0) {

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar2,DAT_02005c4c,DAT_02005c50,0xb,0,iVar4 + *(int *)(DAT_02005c44 + 0x18),

                    *(undefined4 *)(DAT_02005c44 + 0x30),1);

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar2,DAT_02005c4c,DAT_02005c50,0xc,0,iVar4 - *(int *)(DAT_02005c44 + 0x18),

                    *(undefined4 *)(DAT_02005c44 + 0x34),1);

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar2,DAT_02005c4c,DAT_02005c50,0xd,0,iVar4 + *(int *)(DAT_02005c44 + 0x18),

                    *(undefined4 *)(DAT_02005c44 + 0x38),1);

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar2,DAT_02005c4c,DAT_02005c50,0xe,0,iVar4 - *(int *)(DAT_02005c44 + 0x18),

                    *(undefined4 *)(DAT_02005c44 + 0x3c),1);

  }

  vram_handle = bios_get_resource();

  bios_draw_text(uVar2,DAT_02005c4c,DAT_02005c50,0xf,0,iVar4,1);

  vram_handle = bios_get_resource();

  bios_draw_text(uVar2,DAT_02005c4c,DAT_02005c50,0x10,0,iVar4,1);

  vram_handle = bios_get_resource();

  bios_draw_text(uVar2,DAT_02005c4c,DAT_02005c50,0,0,iVar4,1);

  bios_set_oam_pos(DAT_02005c5c/*0x02375814*/,0,iVar4,1,1);

  bios_set_oam_pos(DAT_02005c60/*0x02375840*/,0,iVar4,1,1);

  return;

}





/* time_next_screen_cancel @ 0x0235E784 */



undefined4 time_next_screen_cancel(void)



{

  int *piVar1;

  undefined4 uVar2;

  

  sysinfo = (int *)bios_get_sysinfo();

  if (*piVar1 << 0x17 < 0) {

    uVar2 = 0xb;

  }

  else {

    uVar2 = 1;

  }

  return uVar2;

}





/* time_next_screen_saved @ 0x0235E7A4 */



undefined4 time_next_screen_saved(void)



{

  int *piVar1;

  undefined4 uVar2;

  

  sysinfo = (int *)bios_get_sysinfo();

  if (*piVar1 << 0x17 < 0) {

    uVar2 = 0xc;

  }

  else {

    uVar2 = 1;

  }

  return uVar2;

}





/* screen11_date_leave @ 0x0235E7C4 */



undefined4 screen11_date_leave(void)



{

  undefined4 ctx;

  

  ctx = slide_leave(DAT_02005cbc/*0x02375894*/,DAT_02005cc0/*0x0237586C*/);

  date_draw();

  return ctx;

}





/* screen11_date_run @ 0x0235E7E4 */



int screen11_date_run(void)



{

  int iVar1;

  

  iVar1 = 0;

  bios_update_input(DAT_02005d04/*0x02375888*/,DAT_02005d08/*0x023A47F4*/);

  if (*(int *)(DAT_02005d0c/*0x0237586C*/ + 0x14) == 0) {

    iVar1 = date_input(DAT_02005d04);

  }

  else if (*(int *)(DAT_02005d0c + 0x14) == 1) {

    iVar1 = date_wait_message();

  }

  date_draw();

  if (iVar1 != 0) {

    bios_hide_sprites();

  }

  return iVar1;

}





/* screen11_date_enter @ 0x0235E830 */



undefined4 screen11_date_enter(void)



{

  undefined4 *puVar1;

  int ctx;

  undefined4 uVar3;

  

  uVar3 = 0;

  if (DAT_02005d58/*0x0237586C*/[0xc] == 0) {

    ctx = slide_enter(DAT_02005d5c/*0x02375894*/);

    puVar1 = DAT_02005d58;

    if (ctx != 0) {

      *DAT_02005d58 = 0;

      *DAT_02005d60/*0x023758EC*/ = 1;

      puVar1[0xc] = 1;

    }

  }

  else if ((DAT_02005d58[0xc] == 1) && (iVar2 = slide_arrows_in(DAT_02005d5c), iVar2 != 0)) {

    bios_disable_blend();

    uVar3 = 1;

  }

  date_draw();

  return uVar3;

}





/* screen11_date_init @ 0x0235E884 */



void screen11_date_init(void)



{

  int iVar1;

  short *psVar2;

  undefined4 sprite_sys;

  ushort *bgcnt_ptr;

  int *sysinfo;

  int iVar3;

  undefined4 local_20;

  undefined4 uStack_1c;

  undefined4 local_18;

  undefined4 uStack_14;

  undefined4 *time_data_ptr;

  

  bios_read_time(&local_20);

  bios_memset_struct(0,DAT_02006024/*0x0237586C*/,DAT_02006028);

  time_data_ptr = DAT_0200602c/*0x02375870*/;

  *DAT_0200602c = local_20;

  time_data_ptr[1] = uStack_1c;

  time_data_ptr[2] = local_18;

  time_data_ptr[3] = uStack_14;

  iVar1 = DAT_02006024;

  *(int *)(DAT_02006024 + 4) = *(int *)(DAT_02006024 + 4) + DAT_02006030;

  psVar2 = DAT_02006038/*0x023733AC*/;

  if ((*DAT_02006034/*FW_LANG_FLAGS*/ & 7) == 0) {

    *(int *)(iVar1 + 0x50) = (int)*DAT_02006038;

    *(int *)(iVar1 + 0x54) = (int)psVar2[1];

    *(int *)(iVar1 + 0x58) = (int)psVar2[2];

    *(undefined4 *)(iVar1 + 0x68) = DAT_0200603c/*0x023733B8*/;

    *(undefined4 *)(iVar1 + 0x6c) = DAT_02006040/*0x023733C8*/;

    *(undefined4 *)(iVar1 + 0x70) = DAT_02006044/*0x023733D0*/;

    psVar2 = DAT_02006048/*0x023733A0*/;

    *(int *)(iVar1 + 0x5c) = (int)*DAT_02006048;

    *(int *)(iVar1 + 0x60) = (int)psVar2[1];

    *(int *)(iVar1 + 100) = (int)psVar2[2];

    *(undefined4 *)(iVar1 + 0x74) = 0;

    *(undefined4 *)(iVar1 + 0x78) = 1;

    *(undefined4 *)(iVar1 + 0x7c) = 2;

  }

  else if ((*DAT_02006034 & 7) == 1) {

    *(int *)(iVar1 + 0x50) = (int)DAT_02006038[3];

    *(int *)(iVar1 + 0x54) = (int)psVar2[4];

    *(int *)(iVar1 + 0x58) = (int)psVar2[5];

    *(undefined4 *)(iVar1 + 0x68) = DAT_0200604c/*0x023733C0*/;

    *(undefined4 *)(iVar1 + 0x6c) = DAT_02006050/*0x023733D4*/;

    *(undefined4 *)(iVar1 + 0x70) = DAT_02006054/*0x023733CC*/;

    psVar2 = DAT_02006048;

    *(int *)(iVar1 + 0x5c) = (int)DAT_02006048[3];

    *(int *)(iVar1 + 0x60) = (int)psVar2[4];

    *(int *)(iVar1 + 100) = (int)psVar2[5];

    *(undefined4 *)(iVar1 + 0x74) = 1;

    *(undefined4 *)(iVar1 + 0x78) = 2;

    *(undefined4 *)(iVar1 + 0x7c) = 0;

  }

  else {

    *(int *)(iVar1 + 0x50) = (int)DAT_02006038[3];

    *(int *)(iVar1 + 0x54) = (int)psVar2[5];

    *(int *)(iVar1 + 0x58) = (int)psVar2[4];

    *(undefined4 *)(iVar1 + 0x68) = DAT_0200604c;

    *(undefined4 *)(iVar1 + 0x6c) = DAT_02006054;

    *(undefined4 *)(iVar1 + 0x70) = DAT_02006050;

    psVar2 = DAT_02006048;

    *(int *)(iVar1 + 0x5c) = (int)DAT_02006048[3];

    *(int *)(iVar1 + 0x60) = (int)psVar2[5];

    *(int *)(iVar1 + 100) = (int)psVar2[4];

    *(undefined4 *)(iVar1 + 0x74) = 2;

    *(undefined4 *)(iVar1 + 0x78) = 1;

    *(undefined4 *)(iVar1 + 0x7c) = 0;

  }

  iVar1 = DAT_02006024;

  *(undefined4 *)(DAT_02006024 + 0x34) = *(undefined4 *)(DAT_02006024 + 0x74);

  i = 0;

  do {

    *(undefined4 *)(iVar1 + i * 4 + 0x38) = 2;

    i = i + 1;

  } while (i < 6);

  slide_init(DAT_02006058/*0x02375894*/);

  *DAT_0200605c/*REG_SUB_DISPCNT*/ = *DAT_0200605c & DAT_02006060 | DAT_02006064;

  bios_dma_setup(DAT_02006068/*REG_SUB_BLDCNT*/,0,1,0,0x10);

  bios_load_pal_set(DAT_0200606c/*0x02375888*/);

  bios_set_scroll_limit(0xc0);

  sprite_sys = bios_get_sprite_sys();

  bios_create_sprite(sprite_sys,DAT_02006070/*0x023758F0*/,DAT_02006074/*0x023A5800*/,0x1e);

  bios_create_sprite(sprite_sys,DAT_02006078/*0x0237591C*/,DAT_02006074,0x1d);

  bios_create_sprite(sprite_sys,DAT_0200607c/*0x02375948*/,DAT_02006074,0x1c);

  bgcnt_ptr = (ushort *)bios_get_gui_resource(DAT_02006080/*0x023A47F4*/,4);

  *bgcnt_ptr = *bgcnt_ptr & (ushort)DAT_02006084 |

               (ushort)*(undefined4 *)(DAT_02006024 + 0x50) & (ushort)DAT_02006088;

  bgcnt_ptr = (ushort *)bios_get_gui_resource(DAT_02006080,5);

  *bgcnt_ptr = *bgcnt_ptr & (ushort)DAT_02006084 |

               (ushort)*(undefined4 *)(DAT_02006024 + 0x50) & (ushort)DAT_02006088;

  bgcnt_ptr = (ushort *)bios_get_gui_resource(DAT_02006080,8);

  *bgcnt_ptr = *bgcnt_ptr & (ushort)DAT_02006084 |

               (ushort)*(undefined4 *)(DAT_02006024 + 0x50) & (ushort)DAT_02006088;

  bgcnt_ptr = (ushort *)bios_get_gui_resource(DAT_02006080,2);

  *bgcnt_ptr = *bgcnt_ptr & (ushort)DAT_02006084 |

               (ushort)*(undefined4 *)(DAT_02006024 + 0x54) & (ushort)DAT_02006088;

  bgcnt_ptr = (ushort *)bios_get_gui_resource(DAT_02006080,3);

  *bgcnt_ptr = *bgcnt_ptr & (ushort)DAT_02006084 |

               (ushort)*(undefined4 *)(DAT_02006024 + 0x54) & (ushort)DAT_02006088;

  bgcnt_ptr = (ushort *)bios_get_gui_resource(DAT_02006080,7);

  *bgcnt_ptr = *bgcnt_ptr & (ushort)DAT_02006084 |

               (ushort)*(undefined4 *)(DAT_02006024 + 0x54) & (ushort)DAT_02006088;

  bgcnt_ptr = (ushort *)bios_get_gui_resource(DAT_02006080,1);

  *bgcnt_ptr = *bgcnt_ptr & (ushort)DAT_02006084 |

               (ushort)*(undefined4 *)(DAT_02006024 + 0x58) & (ushort)DAT_02006088;

  bgcnt_ptr = (ushort *)bios_get_gui_resource(DAT_02006080);

  *bgcnt_ptr = *bgcnt_ptr & (ushort)DAT_02006084 |

               (ushort)*(undefined4 *)(DAT_02006024 + 0x58) & (ushort)DAT_02006088;

  bgcnt_ptr = (ushort *)bios_get_gui_resource(DAT_02006080,6);

  *bgcnt_ptr = *bgcnt_ptr & (ushort)DAT_02006084 |

               (ushort)*(undefined4 *)(DAT_02006024 + 0x58) & (ushort)DAT_02006088;

  sysinfo = (int *)bios_get_sysinfo();

  if (*sysinfo << 0x17 < 0) {

    guide_go_to_step(6);

    bios_setup_sub_disp();

    bios_setup_sub_disp2();

    bios_load_bg(0x1f,0);

    bios_load_bg(0x26,1);

  }

  else {

    bios_load_bg(0x1f,0);

    bios_load_bg(0x27,1);

  }

  return;

}





/* date_wait_message @ 0x0235EBAC */



undefined4 date_wait_message(void)



{

  int touch;

  undefined4 uVar2;

  

  touch = bios_check_touch();

  if (touch == 0) {

    uVar2 = date_next_screen_saved();

  }

  else {

    uVar2 = 0;

  }

  return uVar2;

}





/* date_input @ 0x0235EBC8 */



undefined4 date_input(undefined4 param_1)



{

  int touch;

  int iVar2;

  undefined4 uVar3;

  int *piVar4;

  uint uVar5;

  uint uVar6;

  uint uVar7;

  uint uVar8;

  int iVar9;

  undefined8 uVar10;

  undefined4 uVar11;

  uint uVar12;

  uint uVar13;

  undefined1 auStack_20 [8];

  undefined4 local_18;

  

  uVar11 = 0;

  uVar12 = 0;

  uVar5 = 0;

  uVar7 = 0;

  touch = bios_days_in_month(*(undefined4 *)(DAT_02006408/*0x0237586C*/ + 4),*(undefined4 *)(DAT_02006408 + 8),0);

  iVar9 = *(int *)(DAT_02006408 + 0x34);

  uVar6 = uVar5;

  uVar8 = uVar7;

  uVar13 = DAT_0200640c;

  if (((iVar9 != 0) && (uVar6 = DAT_0200640c, uVar13 = uVar12, iVar9 != 1)) &&

     (uVar6 = uVar5, uVar8 = DAT_0200640c, iVar9 != 2)) {

    uVar8 = uVar7;

  }

  uVar5 = uVar13 & 0x40;

  iVar2 = arrow_pushed(param_1,4,uVar5);

  if (iVar2 == 0) {

    iVar2 = arrow_pushed(param_1,5,uVar13 & 0x80);

    if (iVar2 == 0) {

      iVar2 = arrow_pushed(param_1,2,uVar6 & 0x40);

      if (iVar2 == 0) {

        iVar2 = arrow_pushed(param_1,3,uVar6 & 0x80);

        if (iVar2 == 0) {

          iVar2 = arrow_pushed(param_1,1,uVar8 & 0x40);

          if (iVar2 == 0) {

            iVar2 = arrow_pushed(param_1,0,uVar8 & 0x80);

            if (iVar2 == 0) {

              touch = bios_check_btn_held(param_1,8);

              if (touch == 0) {

                touch = bios_check_btn_held(param_1,7);

                if (touch == 0) {

                  touch = bios_check_btn_held(param_1,6);

                  if (touch == 0) {

                    touch = bios_check_button(0x20);

                    if (touch == 0) {

                      touch = bios_check_button(0x10);

                      if (touch != 0) {

                        if (*(int *)(DAT_02006408 + 0x34) == *(int *)(DAT_02006408 + 0x74)) {

                          *(undefined4 *)(DAT_02006408 + 0x34) =

                               *(undefined4 *)(DAT_02006408 + 0x78);

                        }

                        else if (*(int *)(DAT_02006408 + 0x34) == *(int *)(DAT_02006408 + 0x78)) {

                          *(undefined4 *)(DAT_02006408 + 0x34) =

                               *(undefined4 *)(DAT_02006408 + 0x7c);

                        }

                      }

                    }

                    else if (*(int *)(DAT_02006408 + 0x34) == *(int *)(DAT_02006408 + 0x78)) {

                      *(undefined4 *)(DAT_02006408 + 0x34) = *(undefined4 *)(DAT_02006408 + 0x74);

                    }

                    else if (*(int *)(DAT_02006408 + 0x34) == *(int *)(DAT_02006408 + 0x7c)) {

                      *(int *)(DAT_02006408 + 0x34) = *(int *)(DAT_02006408 + 0x78);

                    }

                  }

                  else {

                    *(undefined4 *)(DAT_02006408 + 0x34) = 2;

                  }

                }

                else {

                  *(undefined4 *)(DAT_02006408 + 0x34) = 1;

                }

              }

              else {

                *(undefined4 *)(DAT_02006408 + 0x34) = 0;

              }

            }

            else {

              if (*(int *)(DAT_02006408 + 0xc) == 1) {

                *(int *)(DAT_02006408 + 0xc) = touch;

              }

              else {

                *(int *)(DAT_02006408 + 0xc) = *(int *)(DAT_02006408 + 0xc) + -1;

              }

              *(undefined4 *)(DAT_02006408 + 0x34) = 2;

              bios_play_sfx(0x30);

            }

          }

          else {

            if (*(int *)(DAT_02006408 + 0xc) == touch) {

              *(undefined4 *)(DAT_02006408 + 0xc) = 1;

            }

            else {

              *(int *)(DAT_02006408 + 0xc) = *(int *)(DAT_02006408 + 0xc) + 1;

            }

            *(undefined4 *)(DAT_02006408 + 0x34) = 2;

            bios_play_sfx(0x2f);

          }

        }

        else {

          if (*(int *)(DAT_02006408 + 8) == 1) {

            *(undefined4 *)(DAT_02006408 + 8) = 0xc;

          }

          else {

            *(int *)(DAT_02006408 + 8) = *(int *)(DAT_02006408 + 8) + -1;

          }

          *(undefined4 *)(DAT_02006408 + 0x34) = 1;

          bios_play_sfx(0x30);

        }

      }

      else {

        if (*(int *)(DAT_02006408 + 8) == 0xc) {

          *(undefined4 *)(DAT_02006408 + 8) = 1;

        }

        else {

          *(int *)(DAT_02006408 + 8) = *(int *)(DAT_02006408 + 8) + 1;

        }

        *(undefined4 *)(DAT_02006408 + 0x34) = 1;

        bios_play_sfx(0x2f);

      }

    }

    else {

      if (*(int *)(DAT_02006408 + 4) == DAT_02006414) {

        *(int *)(DAT_02006408 + 4) = DAT_02006410;

      }

      else {

        *(int *)(DAT_02006408 + 4) = *(int *)(DAT_02006408 + 4) + -1;

      }

      *(undefined4 *)(DAT_02006408 + 0x34) = 0;

      bios_play_sfx(0x30);

    }

  }

  else {

    if (*(int *)(DAT_02006408 + 4) == DAT_02006410) {

      *(int *)(DAT_02006408 + 4) = DAT_02006414;

    }

    else {

      *(int *)(DAT_02006408 + 4) = *(int *)(DAT_02006408 + 4) + 1;

    }

    *(undefined4 *)(DAT_02006408 + 0x34) = 0;

    bios_play_sfx(0x2f);

  }

  uVar7 = bios_days_in_month(*(undefined4 *)(DAT_02006408 + 4),*(undefined4 *)(DAT_02006408 + 8),0);

  if (uVar7 < *(uint *)(DAT_02006408 + 0xc)) {

    *(uint *)(DAT_02006408 + 0xc) = uVar7 & 0xff;

  }

  if (iVar9 != *(int *)(DAT_02006408 + 0x34)) {

    bios_play_sfx(0x1d);

  }

  uVar3 = arrow_pltt(param_1,4,uVar5);

  *(undefined4 *)(DAT_02006408 + 0x38) = uVar3;

  uVar3 = arrow_pltt(param_1,5,uVar13 & 0x80,0x80,uVar11,uVar13 & 0x80);

  *(undefined4 *)(DAT_02006408 + 0x3c) = uVar3;

  uVar3 = arrow_pltt(param_1,2,uVar6 & 0x40);

  *(undefined4 *)(DAT_02006408 + 0x40) = uVar3;

  uVar3 = arrow_pltt(param_1,3,uVar6 & 0x80);

  *(undefined4 *)(DAT_02006408 + 0x44) = uVar3;

  uVar3 = arrow_pltt(param_1,1,uVar8 & 0x40);

  *(undefined4 *)(DAT_02006408 + 0x48) = uVar3;

  uVar3 = arrow_pltt(param_1,0,uVar8 & 0x80);

  *(undefined4 *)(DAT_02006408 + 0x4c) = uVar3;

  touch = bios_check_transition(0);

  if (touch == 0) {

    touch = bios_check_transition(1);

    if (touch != 0) {

      sysinfo = (int *)bios_get_sysinfo();

      if (*piVar4 << 0x17 < 0) {

        guide_complete_step(5);

      }

      *(undefined4 *)(DAT_02006408 + 0x18) = 0;

      uVar11 = date_next_screen_cancel();

      bios_play_sfx(0x20);

    }

  }

  else {

    bios_init_alarm(auStack_20);

    local_18 = 0;

    uVar3 = bios_get_month_name(*(undefined4 *)(DAT_02006408 + 4),*(undefined4 *)(DAT_02006408 + 8),

                            *(undefined4 *)(DAT_02006408 + 0xc));

    touch = DAT_02006408;

    *(undefined4 *)(DAT_02006408 + 0x10) = uVar3;

    *(int *)(touch + 4) = *(int *)(touch + 4) - DAT_02006414;

    ctx = rtc_offset_for(DAT_02006418/*0x02375870*/,auStack_20);

    *DAT_0200641c/*FW_RTC_OFF*/ = ctx;

    *DAT_02006420 = 0;

    bios_fw_save(DAT_02006424/*FW_VERSION*/);

    sysinfo = (int *)bios_get_sysinfo();

    if (*piVar4 << 0x17 < 0) {

      guide_complete_step(7);

    }

    bios_load_cell_screen(0x51,0);

    iVar1 = DAT_02006408;

    *(int *)(DAT_02006408 + 4) = *(int *)(DAT_02006408 + 4) + DAT_02006414;

    *(undefined4 *)(iVar1 + 0x18) = 0;

    *(undefined4 *)(iVar1 + 0x14) = 1;

    bios_play_sfx(0x1b);

    bios_clear_screen();

    bios_setup_main_disp();

  }

  return uVar11;

}





/* date_draw @ 0x0235EF60 */



void date_draw(void)



{

  undefined4 remainder;

  undefined4 extraout_r1;

  undefined4 extraout_r1_00;

  undefined4 extraout_r1_01;

  undefined4 extraout_r1_02;

  undefined4 extraout_r1_03;

  undefined4 extraout_r1_04;

  undefined4 uVar2;

  int iVar3;

  int iVar4;

  int local_38 [4];

  int local_28 [5];

  

  iVar4 = *(int *)(DAT_020066d4/*0x0237586C*/ + 0x28) >> 0xc;

  uVar2 = *(undefined4 *)(DAT_020066d4 + 4);

  remainder = bios_mod(uVar2,DAT_020066d8);

  bios_mod(remainder,10);

  local_28[0] = extraout_r1;

  remainder = bios_mod(uVar2,100);

  bios_mod(remainder,10);

  local_28[1] = extraout_r1_00;

  remainder = bios_mod(uVar2,10);

  bios_mod(remainder,10);

  local_28[2] = extraout_r1_01;

  bios_mod(uVar2,10);

  remainder = *(undefined4 *)(DAT_020066d4 + 8);

  local_28[3] = extraout_r1_02;

  local_38[0] = bios_mod(remainder,10);

  bios_mod(remainder,10);

  remainder = *(undefined4 *)(DAT_020066d4 + 0xc);

  local_38[1] = extraout_r1_03;

  local_38[2] = bios_mod(remainder,10);

  bios_mod(remainder,10);

  if (*(int *)(DAT_020066d4 + 0x34) == 0) {

    remainder = 0xf;

  }

  else {

    remainder = 2;

  }

  i = 0;

  local_38[3] = extraout_r1_04;

  do {

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar2,DAT_020066dc/*0x023C0ED8*/,DAT_020066e0/*0x023A4C7C*/,

                    *(undefined4 *)(DAT_020066e4/*0x023733D8*/ + local_38[i + 4] * 4),

                    (int)*(short *)(*(int *)(DAT_020066d4 + 0x68) + i * 2),iVar4,remainder,1);

    i = i + 1;

  } while (i < 4);

  vram_handle = bios_get_resource();

  bios_set_sprite_anim(uVar2,DAT_020066dc,DAT_020066e0,8,*(undefined4 *)(DAT_020066d4 + 0x50),iVar4,remainder

                  ,1);

  if (*(int *)(DAT_020066d4 + 0x34) == 1) {

    remainder = 0xf;

  }

  else {

    remainder = 2;

  }

  i = 0;

  do {

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar2,DAT_020066dc,DAT_020066e0,

                    *(undefined4 *)(DAT_020066e4 + local_38[i] * 4),

                    (int)*(short *)(*(int *)(DAT_020066d4 + 0x6c) + i * 2),iVar4,remainder,1);

    i = i + 1;

  } while (i < 2);

  vram_handle = bios_get_resource();

  bios_set_sprite_anim(uVar2,DAT_020066dc,DAT_020066e0,7,*(undefined4 *)(DAT_020066d4 + 0x54),iVar4,remainder

                  ,1);

  if (*(int *)(DAT_020066d4 + 0x34) == 2) {

    remainder = 0xf;

  }

  else {

    remainder = 2;

  }

  i = 0;

  do {

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar2,DAT_020066dc,DAT_020066e0,

                    *(undefined4 *)(DAT_020066e4 + local_38[i + 2] * 4),

                    (int)*(short *)(*(int *)(DAT_020066d4 + 0x70) + i * 2),iVar4,remainder,1);

    i = i + 1;

  } while (i < 2);

  vram_handle = bios_get_resource();

  bios_set_sprite_anim(uVar2,DAT_020066dc,DAT_020066e0,6,*(undefined4 *)(DAT_020066d4 + 0x58),iVar4,remainder

                  ,1);

  if (*DAT_020066e8/*0x023758EC*/ != 0) {

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(remainder,DAT_020066dc,DAT_020066e0,4,*(undefined4 *)(DAT_020066d4 + 0x50),

                    iVar4 + *(int *)(DAT_020066d4 + 0x2c),*(undefined4 *)(DAT_020066d4 + 0x38),1);

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(remainder,DAT_020066dc,DAT_020066e0,5,*(undefined4 *)(DAT_020066d4 + 0x50),

                    iVar4 - *(int *)(DAT_020066d4 + 0x2c),*(undefined4 *)(DAT_020066d4 + 0x3c),1);

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(remainder,DAT_020066dc,DAT_020066e0,2,*(undefined4 *)(DAT_020066d4 + 0x54),

                    iVar4 + *(int *)(DAT_020066d4 + 0x2c),*(undefined4 *)(DAT_020066d4 + 0x40),1);

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(remainder,DAT_020066dc,DAT_020066e0,3,*(undefined4 *)(DAT_020066d4 + 0x54),

                    iVar4 - *(int *)(DAT_020066d4 + 0x2c),*(undefined4 *)(DAT_020066d4 + 0x44),1);

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(remainder,DAT_020066dc,DAT_020066e0,1,*(undefined4 *)(DAT_020066d4 + 0x58),

                    iVar4 + *(int *)(DAT_020066d4 + 0x2c),*(undefined4 *)(DAT_020066d4 + 0x48),1);

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(remainder,DAT_020066dc,DAT_020066e0,0,*(undefined4 *)(DAT_020066d4 + 0x58),

                    iVar4 - *(int *)(DAT_020066d4 + 0x2c),*(undefined4 *)(DAT_020066d4 + 0x4c),1);

  }

  bios_set_oam_pos(DAT_020066ec/*0x023758F0*/,*(undefined4 *)(DAT_020066d4 + 0x5c),iVar4,1,1);

  bios_set_oam_pos(DAT_020066f0/*0x0237591C*/,*(undefined4 *)(DAT_020066d4 + 0x60),iVar4,1,1);

  bios_set_oam_pos(DAT_020066f4/*0x02375948*/,*(undefined4 *)(DAT_020066d4 + 100),iVar4,1,1);

  return;

}





/* date_next_screen_cancel @ 0x0235F218 */



undefined4 date_next_screen_cancel(void)



{

  int *piVar1;

  undefined4 uVar2;

  

  sysinfo = (int *)bios_get_sysinfo();

  if (*piVar1 << 0x17 < 0) {

    uVar2 = 5;

  }

  else {

    uVar2 = 1;

  }

  return uVar2;

}





/* date_next_screen_saved @ 0x0235F238 */



undefined4 date_next_screen_saved(void)



{

  int *piVar1;

  undefined4 uVar2;

  

  sysinfo = (int *)bios_get_sysinfo();

  if (*piVar1 << 0x17 < 0) {

    uVar2 = 10;

  }

  else {

    uVar2 = 1;

  }

  return uVar2;

}





/* screen12_birthday_leave @ 0x0235F258 */



undefined4 screen12_birthday_leave(void)



{

  undefined4 ctx;

  

  ctx = slide_leave(DAT_02006750/*0x02375990*/,DAT_02006754/*0x02375974*/);

  birthday_draw();

  return uVar1;

}





/* screen12_birthday_run @ 0x0235F278 */



int screen12_birthday_run(void)



{

  int iVar1;

  

  result = 0;

  bios_update_input(DAT_020067b4/*0x02375984*/,DAT_020067b8/*0x023A47B4*/);

  switch(*(undefined4 *)(DAT_020067bc/*0x02375974*/ + 8)) {

  case 0:

    result = birthday_input(DAT_020067b4);

    break;

  case 1:

    result = birthday_wait_message();

    break;

  case 2:

    birthday_finish_setup_ask(DAT_020067b4);

    break;

  case 3:

    birthday_power_off_fade();

  }

  birthday_draw();

  if (result != 0) {

    bios_hide_sprites();

  }

  return result;

}





/* screen12_birthday_enter @ 0x0235F2E0 */



undefined4 screen12_birthday_enter(void)



{

  undefined4 *puVar1;

  int ctx;

  undefined4 result;

  

  result = 0;

  if (DAT_02006808/*0x02375974*/[9] == 0) {

    ctx = slide_enter(DAT_0200680c/*0x02375990*/);

    puVar1 = DAT_02006808;

    if (ctx != 0) {

      *DAT_02006808 = 0;

      puVar1[0x16] = 1;

      puVar1[9] = 1;

    }

  }

  else if ((DAT_02006808[9] == 1) && (ctx = slide_arrows_in(DAT_0200680c), iVar2 != 0)) {

    bios_disable_blend();

    result = 1;

  }

  birthday_draw();

  return result;

}





/* screen12_birthday_init @ 0x0235F330 */



void screen12_birthday_init(void)



{

  int ctx;

  undefined4 sprite_sys;

  ushort *reg_ptr;

  int *sysinfo;

  short *coord_table;

  undefined1 *fw_birthday_ptr;

  byte month;

  

  bios_memset_struct(0,DAT_02006a28/*0x02375974*/,0xb4);

  fw_birthday_ptr = DAT_02006a2c/*FW_BDAY_MONTH*/;

  ctx = DAT_02006a28;

  *(undefined1 *)(DAT_02006a28 + 4) = *DAT_02006a2c;

  *(undefined1 *)(ctx + 5) = fw_birthday_ptr[1];

  month = *(byte *)(ctx + 4);

  if ((month == 0) || (0xc < month)) {

    *(undefined1 *)(DAT_02006a28 + 4) = 1;

  }

  ctx = bios_days_in_month(0,*(undefined1 *)(DAT_02006a28 + 4),1);

  if ((*(byte *)(DAT_02006a28 + 5) == 0) || (ctx < (int)(uint)*(byte *)(DAT_02006a28 + 5))) {

    *(undefined1 *)(DAT_02006a28 + 5) = 1;

  }

  coord_table = DAT_02006a34/*0x02373408*/;

  ctx = DAT_02006a28;

  if (((*DAT_02006a30/*FW_LANG_FLAGS*/ & 7) == 0) || ((*DAT_02006a30 & 7) == 1)) {

    *(int *)(DAT_02006a28 + 0x38) = (int)*DAT_02006a34;

    *(int *)(ctx + 0x3c) = (int)coord_table[1];

    *(undefined4 *)(ctx + 0x48) = DAT_02006a38/*0x0237340C*/;

    *(undefined4 *)(ctx + 0x4c) = DAT_02006a3c/*0x02373410*/;

    coord_table = DAT_02006a40/*0x02373404*/;

    *(int *)(ctx + 0x40) = (int)*DAT_02006a40;

    *(int *)(ctx + 0x44) = (int)coord_table[1];

    coord_table = DAT_02006a44/*0x02373400*/;

    *(int *)(ctx + 0x50) = (int)*DAT_02006a44;

    *(int *)(ctx + 0x54) = (int)coord_table[1];

    *(undefined4 *)(ctx + 0xc) = 0;

  }

  else {

    *(int *)(DAT_02006a28 + 0x38) = (int)DAT_02006a34[1];

    *(int *)(ctx + 0x3c) = (int)*coord_table;

    *(undefined4 *)(ctx + 0x48) = DAT_02006a3c;

    *(undefined4 *)(ctx + 0x4c) = DAT_02006a38;

    coord_table = DAT_02006a40;

    *(int *)(ctx + 0x40) = (int)DAT_02006a40[1];

    *(int *)(ctx + 0x44) = (int)*coord_table;

    coord_table = DAT_02006a44;

    *(int *)(ctx + 0x50) = (int)DAT_02006a44[1];

    *(int *)(ctx + 0x54) = (int)*coord_table;

    *(undefined4 *)(ctx + 0xc) = 1;

  }

  ctx = DAT_02006a28;

  *(undefined4 *)(DAT_02006a28 + 0x28) = 2;

  *(undefined4 *)(ctx + 0x2c) = 2;

  *(undefined4 *)(ctx + 0x30) = 2;

  *(undefined4 *)(ctx + 0x34) = 2;

  slide_init(DAT_02006a48/*0x02375990*/);

  *DAT_02006a4c/*REG_SUB_DISPCNT*/ = *DAT_02006a4c & DAT_02006a50 | DAT_02006a54;

  bios_dma_setup(DAT_02006a58/*REG_SUB_BLDCNT*/,0,1,0,0x10);

  bios_load_pal_set(DAT_02006a5c/*0x02375984*/);

  bios_set_scroll_limit(0xc0);

  sprite_sys = bios_get_sprite_sys();

  bios_create_sprite(sprite_sys,DAT_02006a60/*0x023759D0*/,DAT_02006a64/*0x023A57A8*/,0x17);

  bios_create_sprite(sprite_sys,DAT_02006a68/*0x023759FC*/,DAT_02006a64,0x16);

  reg_ptr = (ushort *)bios_get_gui_resource(DAT_02006a6c/*0x023A47B4*/,3);

  *reg_ptr = *reg_ptr & (ushort)DAT_02006a70 |

             (ushort)*(undefined4 *)(DAT_02006a28 + 0x38) & (ushort)DAT_02006a74;

  reg_ptr = (ushort *)bios_get_gui_resource(DAT_02006a6c,2);

  *reg_ptr = *reg_ptr & (ushort)DAT_02006a70 |

             (ushort)*(undefined4 *)(DAT_02006a28 + 0x38) & (ushort)DAT_02006a74;

  reg_ptr = (ushort *)bios_get_gui_resource(DAT_02006a6c,4);

  *reg_ptr = *reg_ptr & (ushort)DAT_02006a70 |

             (ushort)*(undefined4 *)(DAT_02006a28 + 0x38) & (ushort)DAT_02006a74;

  reg_ptr = (ushort *)bios_get_gui_resource(DAT_02006a6c,1);

  *reg_ptr = *reg_ptr & (ushort)DAT_02006a70 |

             (ushort)*(undefined4 *)(DAT_02006a28 + 0x3c) & (ushort)DAT_02006a74;

  reg_ptr = (ushort *)bios_get_gui_resource(DAT_02006a6c);

  *reg_ptr = *reg_ptr & (ushort)DAT_02006a70 |

             (ushort)*(undefined4 *)(DAT_02006a28 + 0x3c) & (ushort)DAT_02006a74;

  reg_ptr = (ushort *)bios_get_gui_resource(DAT_02006a6c,5);

  *reg_ptr = *reg_ptr & (ushort)DAT_02006a70 |

             (ushort)*(undefined4 *)(DAT_02006a28 + 0x3c) & (ushort)DAT_02006a74;

  sysinfo = (int *)bios_get_sysinfo();

  if (*sysinfo << 0x17 < 0) {

    bios_setup_sub_disp();

    bios_setup_sub_disp2();

    bios_load_bg(0x1f,0);

    bios_load_bg(0x26,1);

    guide_go_to_step(8);

  }

  else {

    bios_load_bg(0x1f,0);

    bios_load_bg(0x27,1);

  }

  return;

}





/* birthday_power_off_fade @ 0x0235F598 */



void birthday_power_off_fade(void)



{

  undefined4 quotient;

  int iVar2;

  

  iVar2 = *DAT_02006ab0/*0x02375974*/ + 1;

  *DAT_02006ab0 = iVar2;

  if (iVar2 < 0x1f) {

    quotient = bios_div(iVar2 * -0x10,0x1e);

    bios_write_scroll_pair(DAT_02006ab4,quotient);

    bios_write_scroll_pair(DAT_02006ab8,quotient);

  }

  else {

    bios_crc16();

  }

  return;

}





/* birthday_finish_setup_ask @ 0x0235F5DC */



void birthday_finish_setup_ask(void)



{

  undefined4 *puVar1;

  ushort *lang_flags;

  int touch;

  int *piVar4;

  

  touch = bios_check_touch();

  if (touch == 0) {

    DAT_02006b7c/*0x02375974*/[2] = 0;

  }

  else {

    touch = bios_check_lid_closed();

    if (touch == 0) {

      touch = bios_check_transition(0);

      puVar1 = DAT_02006b7c;

      if (touch == 0) {

        touch = bios_check_transition(1);

        if (touch != 0) {

          bios_load_bg(0x1f,0);

          bios_load_bg(0x26,1);

          guide_go_to_step(8);

          bios_touch_released();

          bios_play_sfx(0x20);

        }

      }

      else {

        *DAT_02006b7c = 0;

        puVar1[2] = 3;

        sysinfo = (int *)bios_get_sysinfo();

        lang_flags = DAT_02006b80/*FW_LANG_FLAGS*/;

        if (*piVar4 << 0x1d < 0) {

          *DAT_02006b80 = *DAT_02006b80 & (ushort)DAT_02006b84;

          *lang_flags = *puVar2 | (ushort)DAT_02006b88;

        }

        *DAT_02006b8c = 0;

        puVar2 = DAT_02006b80;

        *DAT_02006b80 = *DAT_02006b80 | (ushort)DAT_02006b90;

        *puVar2 = *puVar2 | (ushort)DAT_02006b94;

        *puVar2 = *puVar2 | (ushort)DAT_02006b98;

        *puVar2 = *puVar2 | (ushort)DAT_02006b9c;

        *puVar2 = *puVar2 | (ushort)DAT_02006ba0;

        bios_fw_save(DAT_02006ba4/*FW_VERSION*/);

        bios_play_sfx(0x1c);

      }

    }

  }

  return;

}





/* birthday_wait_message @ 0x0235F6C8 */



undefined4 birthday_wait_message(void)



{

  int touch;

  int *piVar2;

  

  touch = bios_check_touch();

  if (touch == 0) {

    sysinfo = (int *)bios_get_sysinfo();

    if (-1 < *piVar2 << 0x17) {

      return 1;

    }

    bios_setup_sub_disp();

    bios_setup_sub_disp2();

    bios_load_bg(0x25,0);

    bios_load_bg(0x27,1);

    bios_load_cell_screen(0x49,1);

    *(undefined4 *)(DAT_02006bfc/*0x02375974*/ + 8) = 2;

    guide_go_to_step(9);

  }

  return 0;

}





/* birthday_input @ 0x0235F720 */



undefined4 birthday_input(undefined4 param_1)



{

  int touch;

  int max_day;

  int iVar3;

  undefined4 uVar4;

  int *piVar5;

  uint uVar6;

  uint uVar7;

  int iVar8;

  undefined4 local_20;

  

  local_20 = 0;

  max_day = bios_days_in_month(0,*(undefined1 *)(DAT_02006e38/*0x02375974*/ + 4),1);

  iVar8 = *(int *)(DAT_02006e38 + 0xc);

  uVar6 = 0;

  uVar7 = DAT_02006e3c;

  if ((iVar8 != 0) && (uVar6 = DAT_02006e3c, uVar7 = 0, iVar8 != 1)) {

    uVar6 = 0;

  }

  iVar3 = arrow_pushed(param_1,3,uVar7 & 0x40);

  touch = DAT_02006e38;

  if (iVar3 == 0) {

    iVar3 = arrow_pushed(param_1,2,uVar7 & 0x80);

    touch = DAT_02006e38;

    if (iVar3 == 0) {

      iVar3 = arrow_pushed(param_1,1,uVar6 & 0x40);

      touch = DAT_02006e38;

      if (iVar3 == 0) {

        iVar3 = arrow_pushed(param_1,0,uVar6 & 0x80);

        touch = DAT_02006e38;

        if (iVar3 == 0) {

          max_day = bios_check_btn_held(param_1,4);

          if ((max_day == 0) &&

             (max_day = bios_check_button(*(undefined4 *)(DAT_02006e38 + 0x50)), max_day == 0)) {

            max_day = bios_check_btn_held(param_1,5);

            if ((max_day != 0) ||

               (max_day = bios_check_button(*(undefined4 *)(DAT_02006e38 + 0x54)), max_day != 0)) {

              *(undefined4 *)(DAT_02006e38 + 0xc) = 1;

            }

          }

          else {

            *(undefined4 *)(DAT_02006e38 + 0xc) = 0;

          }

        }

        else {

          *(char *)(DAT_02006e38 + 5) = *(char *)(DAT_02006e38 + 5) + -1;

          if (*(char *)(touch + 5) == '\0') {

            *(char *)(touch + 5) = (char)max_day;

          }

          *(undefined4 *)(DAT_02006e38 + 0xc) = 1;

          bios_play_sfx(0x30);

        }

      }

      else {

        *(char *)(DAT_02006e38 + 5) = *(char *)(DAT_02006e38 + 5) + '\x01';

        if (max_day < (int)(uint)*(byte *)(touch + 5)) {

          *(undefined1 *)(touch + 5) = 1;

        }

        *(undefined4 *)(DAT_02006e38 + 0xc) = 1;

        bios_play_sfx(0x2f);

      }

    }

    else {

      *(char *)(DAT_02006e38 + 4) = *(char *)(DAT_02006e38 + 4) + -1;

      if (*(char *)(touch + 4) == '\0') {

        *(undefined1 *)(touch + 4) = 0xc;

      }

      *(undefined4 *)(DAT_02006e38 + 0xc) = 0;

      bios_play_sfx(0x30);

    }

  }

  else {

    *(char *)(DAT_02006e38 + 4) = *(char *)(DAT_02006e38 + 4) + '\x01';

    if (0xc < *(byte *)(touch + 4)) {

      *(undefined1 *)(touch + 4) = 1;

    }

    *(undefined4 *)(DAT_02006e38 + 0xc) = 0;

    bios_play_sfx(0x2f);

  }

  max_day = bios_days_in_month(0,*(undefined1 *)(DAT_02006e38 + 4),1);

  if (max_day < (int)(uint)*(byte *)(DAT_02006e38 + 5)) {

    *(char *)(DAT_02006e38 + 5) = (char)max_day;

  }

  if (iVar8 != *(int *)(DAT_02006e38 + 0xc)) {

    bios_play_sfx(0x1d);

  }

  uVar4 = arrow_pltt(param_1,3,uVar7 & 0x40);

  *(undefined4 *)(DAT_02006e38 + 0x28) = uVar4;

  uVar4 = arrow_pltt(param_1,2,uVar7 & 0x80);

  *(undefined4 *)(DAT_02006e38 + 0x2c) = uVar4;

  uVar4 = arrow_pltt(param_1,1,uVar6 & 0x40);

  *(undefined4 *)(DAT_02006e38 + 0x30) = uVar4;

  uVar4 = arrow_pltt(param_1,0,uVar6 & 0x80);

  *(undefined4 *)(DAT_02006e38 + 0x34) = uVar4;

  max_day = bios_check_transition(0);

  if (max_day == 0) {

    max_day = bios_check_transition(1);

    if (max_day != 0) {

      bios_play_sfx(0x20);

      local_20 = birthday_next_screen_cancel();

    }

  }

  else {

    *DAT_02006e40 = 0;

    max_day = DAT_02006e38;

    *DAT_02006e44/*FW_BDAY_MONTH*/ = *(undefined1 *)(DAT_02006e38 + 4);

    *DAT_02006e48/*FW_BDAY_DAY*/ = *(undefined1 *)(iVar2 + 5);

    bios_fw_save(DAT_02006e4c/*FW_VERSION*/);

    bios_load_cell_screen(0x4d,0);

    *(undefined4 *)(DAT_02006e38 + 8) = 1;

    bios_play_sfx(0x1b);

    sysinfo = (int *)bios_get_sysinfo();

    if (*piVar5 << 0x17 < 0) {

      guide_complete_step(9);

    }

    bios_clear_screen();

    bios_setup_main_disp();

  }

  return local_20;

}





/* birthday_draw @ 0x0235F970 */



void birthday_draw(void)



{

  undefined1 uVar1;

  undefined4 uVar2;

  undefined4 extraout_r1;

  undefined4 extraout_r1_00;

  int iVar3;

  int iVar4;

  undefined4 uVar5;

  int local_28 [5];

  

  bios_get_resource();

  iVar4 = *(int *)(DAT_02006ffc/*0x02375974*/ + 0x1c) >> 0xc;

  uVar1 = *(undefined1 *)(DAT_02006ffc + 4);

  local_28[0] = bios_div(uVar1,10);

  bios_div(uVar1,10);

  uVar1 = *(undefined1 *)(DAT_02006ffc + 5);

  local_28[1] = extraout_r1;

  local_28[2] = bios_div(uVar1,10);

  bios_div(uVar1,10);

  if (*(int *)(DAT_02006ffc + 0xc) == 0) {

    uVar5 = 0xf;

  }

  else {

    uVar5 = 2;

  }

  i = 0;

  local_28[3] = extraout_r1_00;

  do {

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar2,DAT_02007000/*0x023C0ED8*/,DAT_02007004/*0x023A4BC4*/,

                    *(undefined4 *)(DAT_02007008/*0x02373414*/ + local_28[i] * 4),

                    (int)*(short *)(*(int *)(DAT_02006ffc + 0x48) + i * 2),iVar4,uVar5,1);

    i = i + 1;

  } while (i < 2);

  vram_handle = bios_get_resource();

  bios_set_sprite_anim(uVar2,DAT_02007000,DAT_02007004,4,*(undefined4 *)(DAT_02006ffc + 0x38),iVar4,uVar5

                  ,1);

  if (*(int *)(DAT_02006ffc + 0xc) == 1) {

    uVar5 = 0xf;

  }

  else {

    uVar5 = 2;

  }

  i = 0;

  do {

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar2,DAT_02007000,DAT_02007004,

                    *(undefined4 *)(DAT_02007008 + local_28[i + 2] * 4),

                    (int)*(short *)(*(int *)(DAT_02006ffc + 0x4c) + i * 2),iVar4,uVar5,1);

    i = i + 1;

  } while (i < 2);

  vram_handle = bios_get_resource();

  bios_set_sprite_anim(uVar2,DAT_02007000,DAT_02007004,5,*(undefined4 *)(DAT_02006ffc + 0x3c),iVar4,uVar5

                  ,1);

  if (*(int *)(DAT_02006ffc + 0x58) != 0) {

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar5,DAT_02007000,DAT_02007004,3,*(undefined4 *)(DAT_02006ffc + 0x38),

                    iVar4 + *(int *)(DAT_02006ffc + 0x20),*(undefined4 *)(DAT_02006ffc + 0x28),1);

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar5,DAT_02007000,DAT_02007004,2,*(undefined4 *)(DAT_02006ffc + 0x38),

                    iVar4 - *(int *)(DAT_02006ffc + 0x20),*(undefined4 *)(DAT_02006ffc + 0x2c),1);

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar5,DAT_02007000,DAT_02007004,1,*(undefined4 *)(DAT_02006ffc + 0x3c),

                    iVar4 + *(int *)(DAT_02006ffc + 0x20),*(undefined4 *)(DAT_02006ffc + 0x30),1);

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar5,DAT_02007000,DAT_02007004,0,*(undefined4 *)(DAT_02006ffc + 0x3c),

                    iVar4 - *(int *)(DAT_02006ffc + 0x20),*(undefined4 *)(DAT_02006ffc + 0x34),1);

  }

  bios_set_oam_pos(DAT_0200700c/*0x023759D0*/,*(undefined4 *)(DAT_02006ffc + 0x40),iVar4,1,1);

  bios_set_oam_pos(DAT_02007010/*0x023759FC*/,*(undefined4 *)(DAT_02006ffc + 0x44),iVar4,1,1);

  return;

}





/* birthday_next_screen_cancel @ 0x0235FB34 */



undefined4 birthday_next_screen_cancel(void)



{

  int *piVar1;

  undefined4 uVar2;

  

  sysinfo = (int *)bios_get_sysinfo();

  if (*piVar1 << 0x17 < 0) {

    uVar2 = 10;

  }

  else {

    uVar2 = 1;

  }

  return uVar2;

}





/* screen13_startup_mode_leave @ 0x0235FB54 */



bool screen13_startup_mode_leave(void)



{

  short quotient;

  int iVar2;

  

  iVar2 = *DAT_02007070/*0x02375A28*/ + 1;

  *DAT_02007070 = iVar2;

  if (0xf >= iVar2) {

    quotient = bios_div(iVar2 * 0x10,0xf);

    *DAT_02007074/*REG_SUB_BLDALPHA*/ = 0x10U - quotient | quotient << 8;

    DAT_02007070[3] = DAT_02007070[3] + 4;

  }

  autostart_draw();

  return 0xf < iVar2;

}





/* screen13_startup_mode_run @ 0x0235FB98 */



int screen13_startup_mode_run(void)



{

  int iVar1;

  int iVar2;

  int iVar3;

  

  iVar3 = 0;

  iVar2 = *(int *)(DAT_020070cc/*0x0237343C*/ + *(int *)(DAT_020070c8/*0x02375A28*/ + 4) * 4);

  iVar1 = *(int *)(DAT_020070c8 + 0x10);

  if (iVar1 < iVar2) {

    *(int *)(DAT_020070c8 + 0x10) = iVar1 + 0x10;

  }

  else if (iVar2 < iVar1) {

    *(int *)(DAT_020070c8 + 0x10) = iVar1 + -0x10;

  }

  if (*(int *)(DAT_020070c8 + 0x1c) == 0) {

    autostart_input();

  }

  else if (*(int *)(DAT_020070c8 + 0x1c) == 1) {

    iVar3 = autostart_wait_message();

  }

  autostart_draw();

  if (iVar3 != 0) {

    bios_hide_sprites();

  }

  return iVar3;

}





/* screen13_startup_mode_enter @ 0x0235FBF0 */



undefined4 screen13_startup_mode_enter(void)



{

  int *ctx;

  ushort uVar2;

  int iVar3;

  undefined4 uVar4;

  

  ctx = DAT_02007150/*0x02375A28*/;

  uVar4 = 0;

  iVar3 = *DAT_02007150 + 1;

  *DAT_02007150 = iVar3;

  if (0xf < iVar3) {

    if (*(int *)(DAT_02007154/*0x02375A3C*/ + ctx[2] * 4) <= DAT_02007158) {

      if (ctx[2] == 0) {

        ctx[8] = 0;

        ctx[5] = 0;

        ctx[9] = 1;

        *ctx = 0;

        ctx[2] = 1;

      }

      else {

        bios_disable_blend();

        piVar1 = DAT_02007150;

        uVar4 = 1;

        DAT_02007150[8] = 1;

        piVar1[6] = 0;

        *piVar1 = 0;

      }

      goto LAB_02007140;

    }

  }

  if (iVar3 < 0x10) {

    quotient = bios_div(iVar3 * 0x10,0xf);

    *DAT_0200715c/*REG_SUB_BLDALPHA*/ = quotient | (0x10 - quotient) * 0x100;

  }

  *(int *)(DAT_02007154 + DAT_02007150[2] * 4) =

       DAT_02007160 * *(int *)(DAT_02007154 + DAT_02007150[2] * 4) >> 0xc;

LAB_02007140:

  autostart_draw();

  return uVar4;

}





/* screen13_startup_mode_init @ 0x0235FC84 */



void screen13_startup_mode_init(void)



{

  undefined4 sprite_sys;

  int i;

  int ctx;

  int gba_flag;

  

  bios_memset_struct(0,DAT_020071f0/*0x02375A28*/,0xd8);

  ctx = DAT_020071f0;

  gba_flag = (int)((uint)*DAT_020071f4/*FW_LANG_FLAGS*/ << 0x19) >> 0x1f;

  *(int *)(DAT_020071f0 + 4) = -gba_flag;

  sprite_sys = DAT_020071f8;

  *(undefined4 *)(ctx + 0x18) = DAT_020071f8;

  *(undefined4 *)(ctx + 0x14) = sprite_sys;

  *(undefined4 *)(ctx + 0x10) = *(undefined4 *)(DAT_020071fc/*0x0237343C*/ + gba_flag * -4);

  *(undefined4 *)(ctx + 0x20) = 1;

  *DAT_02007200/*REG_SUB_DISPCNT*/ = *DAT_02007200 & DAT_02007204 | DAT_02007208;

  bios_dma_setup(DAT_0200720c/*REG_SUB_BLDCNT*/,0,1,0,0x10);

  sprite_sys = bios_get_sprite_sys();

  ctx = DAT_02007214/*0x0237344C*/;

  gba_flag = DAT_02007210/*0x02375A50*/;

  i = 0;

  do {

    bios_create_sprite(sprite_sys,gba_flag + i * 0x2c,DAT_02007218/*0x023A57C8*/,*(undefined4 *)(ctx + i * 4));

    i = i + 1;

  } while (i < 4);

  bios_load_bg(0x1f,0);

  bios_load_bg(0x27,1);

  return;

}





/* autostart_wait_message @ 0x0235FD3C */



bool autostart_wait_message(void)



{

  int touch;

  

  touch = bios_check_touch();

  return touch == 0;

}





/* autostart_input @ 0x0235FD54 */



void autostart_input(void)



{

  int touch;

  undefined4 tx;

  undefined4 ty;

  int iVar4;

  int iVar5;

  

  iVar5 = -1;

  iVar4 = *(int *)(DAT_02007324/*0x02375A28*/ + 4);

  touch = bios_get_touch_state();

  if (touch == 1) {

    tx = bios_get_touch_x();

    ty = bios_get_touch_y();

    iVar5 = bios_touch_hit_test(DAT_02007328/*0x023A47E0*/,tx,ty);

  }

  if ((*(int *)(DAT_02007324 + 4) == 0) ||

     ((touch = bios_check_button(0x40), trans_done == 0 && (iVar5 != 1)))) {

    if ((*(int *)(DAT_02007324 + 4) == 0) &&

       ((trans_done = bios_check_button(0x80), trans_done != 0 || (iVar5 == 0)))) {

      *(undefined4 *)(DAT_02007324 + 4) = 1;

    }

  }

  else {

    *(undefined4 *)(DAT_02007324 + 4) = 0;

  }

  if (iVar4 != *(int *)(DAT_02007324 + 4)) {

    bios_play_sfx(0x1d);

  }

  trans_done = bios_check_transition(0);

  if (trans_done == 0) {

    trans_done = bios_check_transition(1);

    if (trans_done != 0) {

      bios_play_sfx(0x20);

      *(undefined4 *)(DAT_02007324 + 0x1c) = 1;

    }

  }

  else {

    *DAT_0200732c = 0;

    *DAT_02007330/*FW_LANG_FLAGS*/ = *DAT_02007330 & 0xffbf | (ushort)((*(uint *)(DAT_02007324 + 4) & 1) << 6);

    bios_fw_save(DAT_02007334/*FW_VERSION*/);

    if (*(int *)(DAT_02007324 + 4) == 0) {

      bios_load_cell_screen(0x57,0);

    }

    else {

      bios_load_cell_screen(0x4c,0);

    }

    *(undefined4 *)(DAT_02007324 + 0x1c) = 1;

    bios_play_sfx(0x1b);

    bios_clear_screen();

    bios_setup_main_disp();

  }

  return;

}





/* autostart_draw @ 0x0235FE58 */



void autostart_draw(void)



{

  undefined4 uVar1;

  int iVar2;

  

  if (*(int *)(DAT_0200747c/*0x02375A28*/ + 0x24) != 0) {

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar1,DAT_02007480/*0x023C0ED8*/,DAT_02007484/*0x023A4C4C*/,4,0,

                    *(int *)(DAT_0200747c + 0xc) + *(int *)(DAT_0200747c + 0x10),0xffffffff,1);

  }

  iVar2 = *(int *)(DAT_0200747c + 0x14) >> 0xc;

  bios_set_oam_pos(DAT_02007488/*0x02375A50*/,0,*(undefined4 *)(DAT_0200747c + 0xc),0,

                  *(undefined4 *)(DAT_0200747c + 0x20));

  bios_set_oam_pos(DAT_0200748c/*0x02375A7C*/,0,*(int *)(DAT_0200747c + 0xc) + iVar2,0,

                  *(undefined4 *)(DAT_0200747c + 0x20));

  vram_handle = bios_get_resource();

  bios_set_sprite_anim(uVar1,DAT_02007480,DAT_02007484,2,0,*(int *)(DAT_0200747c + 0xc) + iVar2,

                  *(undefined4 *)(DAT_02007490/*0x02373444*/ + *(int *)(DAT_0200747c + 4) * 4),

                  *(undefined4 *)(DAT_0200747c + 0x20));

  vram_handle = bios_get_resource();

  bios_set_sprite_anim(uVar1,DAT_02007480,DAT_02007484,1,0,*(undefined4 *)(DAT_0200747c + 0xc),

                  *(undefined4 *)(DAT_02007490 + *(int *)(DAT_0200747c + 4) * 4),

                  *(undefined4 *)(DAT_0200747c + 0x20));

  if (*(int *)(DAT_0200747c + 0x24) != 0) {

    iVar2 = *(int *)(DAT_0200747c + 0x18) >> 0xc;

    bios_set_oam_pos(DAT_02007494/*0x02375AA8*/,0,*(undefined4 *)(DAT_0200747c + 0xc),0,1);

    bios_set_oam_pos(DAT_02007498/*0x02375AD4*/,0,*(int *)(DAT_0200747c + 0xc) + iVar2,0,1);

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar1,DAT_02007480,DAT_02007484,3,0,*(int *)(DAT_0200747c + 0xc) + iVar2,

                    *(undefined4 *)(DAT_02007490 + (uint)(*(int *)(DAT_0200747c + 4) == 0) * 4),1);

    vram_handle = bios_get_resource();

    bios_set_sprite_anim(uVar1,DAT_02007480,DAT_02007484,0,0,*(undefined4 *)(DAT_0200747c + 0xc),

                    *(undefined4 *)(DAT_02007490 + (uint)(*(int *)(DAT_0200747c + 4) == 0) * 4),1);

  }

  return;

}





/* slide_leave @ 0x0235FFBC */



bool slide_leave(int *param_1,int *param_2)



{

  bool bVar1;

  short sVar2;

  int iVar3;

  

  iVar3 = *param_2;

  bVar1 = 0xe < iVar3;

  if (!bVar1) {

    iVar3 = iVar3 + 1;

    quotient = bios_div(iVar3 * 0x10,0xf);

    *DAT_020074dc/*REG_SUB_BLDALPHA*/ = 0x10U - quotient | quotient << 8;

    *param_1 = *param_1 + DAT_020074e0;

  }

  *param_2 = iVar3;

  return bVar1;

}





/* slide_arrows_in @ 0x02360004 */



bool slide_arrows_in(int param_1)



{

  int iVar1;

  

  iVar1 = *(int *)(param_1 + 4);

  if (iVar1 != 0) {

    *(int *)(param_1 + 4) = iVar1 + -4;

  }

  return iVar1 == 0;

}





/* slide_enter @ 0x02360018 */



undefined4 slide_enter(int *param_1,int *param_2)



{

  ushort uVar1;

  undefined4 uVar2;

  int iVar3;

  

  uVar2 = 0;

  iVar3 = *param_2;

  if ((iVar3 + 1 < 0x10) || (DAT_0200754c < *param_1)) {

    if (iVar3 + 1 < 0x10) {

      quotient = bios_div((iVar3 + 1) * 0x10,0xf);

      *DAT_02007550/*REG_SUB_BLDALPHA*/ = quotient | (0x10 - quotient) * 0x100;

    }

    *param_1 = DAT_02007554 * *param_1 >> 0xc;

  }

  else {

    *param_1 = 0;

    uVar2 = 1;

  }

  *param_2 = iVar3 + 1;

  return uVar2;

}





/* slide_init @ 0x02360078 */



void slide_init(undefined4 *param_1)



{

  param_1[1] = 0x20;

  *param_1 = DAT_02007564;

  return;

}





/* arrow_pltt @ 0x02360088 */



undefined4 arrow_pltt(undefined4 param_1,undefined4 param_2,undefined4 param_3)



{

  int iVar1;

  undefined4 uVar2;

  

  uVar2 = 2;

  iVar1 = bios_check_timer(param_3);

  if (iVar1 != 0) {

    uVar2 = 3;

  }

  iVar1 = bios_check_dpad2(param_1,param_2);

  if ((iVar1 == 0) || (iVar1 == 1)) {

    uVar2 = 3;

  }

  else if (iVar1 == 2) {

    uVar2 = 0xf;

  }

  return uVar2;

}





/* arrow_pushed @ 0x023600C0 */



undefined4 arrow_pushed(undefined4 param_1,undefined4 param_2,undefined4 param_3)



{

  int iVar1;

  undefined4 result;

  

  iVar1 = bios_check_select_btn(param_3);

  if ((iVar1 == 0) && (iVar1 = bios_check_dpad(param_1,param_2), iVar1 == 0)) {

    result = 0;

  }

  else {

    result = 1;

  }

  return result;

}





/* screen14_setup_start_leave @ 0x023600EC */



undefined4 screen14_setup_start_leave(void)



{

  bios_ds_phat_display();

  return 1;

}





/* screen14_setup_start_run @ 0x023600FC */



undefined4 screen14_setup_start_run(void)



{

  uint *puVar1;

  uint uVar2;

  undefined4 unaff_r4;

  undefined4 uVar3;

  undefined4 unaff_r6;

  

  uVar3 = 0;

  sysinfo = (uint *)bios_get_sysinfo();

  uVar2 = *sysinfo;

  if ((int)(uVar2 << 0x1d) < 0) {

    uVar3 = 6;

    unaff_r4 = 2;

    unaff_r6 = 1;

  }

  else if ((uVar2 & 1) != 0) {

    if ((int)(uVar2 << 0x1e) < 0) {

      bios_clear_screen();

      uVar3 = 0xf;

      unaff_r4 = 0;

      unaff_r6 = 3;

    }

    else {

      uVar3 = 4;

      unaff_r4 = 1;

      unaff_r6 = 2;

    }

  }

  guide_start(unaff_r4);

  guide_go_to_step(unaff_r6);

  return uVar3;

}





/* screen14_setup_start_enter @ 0x0236014C */



bool screen14_setup_start_enter(void)



{

  ushort quotient;

  int iVar2;

  

  iVar2 = *DAT_02007664/*0x02375B00*/ + 1;

  *DAT_02007664 = iVar2;

  if (0xf >= iVar2) {

    quotient = bios_div(iVar2 * 0x10,0xf);

    quotient = quotient | (0x10 - quotient) * 0x100;

    *DAT_02007668/*REG_BLDALPHA*/ = quotient;

    *DAT_0200766c/*REG_SUB_BLDALPHA*/ = quotient;

  }

  return 0xf < iVar2;

}





/* screen14_setup_start_init @ 0x02360190 */



void screen14_setup_start_init(void)



{

  ushort *puVar1;

  uint uVar2;

  

  *DAT_0200771c/*0x02375B00*/ = 0;

  puVar1 = DAT_02007720;

  *DAT_02007720 = *DAT_02007720 & 0x43 | (ushort)DAT_02007724;

  *puVar1 = *puVar1 & 0xfffc;

  *DAT_02007728 = 0;

  bios_memset32(DAT_0200772c/*0x023BBB20*/,0,DAT_02007730/*0x023BBD20*/ - DAT_0200772c);

  bios_memset32(DAT_02007734/*0x0237345C*/,0,2);

  bios_clear_vram_main(DAT_02007738/*0x023AE3A0*/,0,DAT_0200773c/*0x023AFFA0*/ - DAT_02007738);

  bios_clear_vram_sub(DAT_02007740/*0x023B6B20*/,0,DAT_02007744/*0x023B7320*/ - DAT_02007740);

  reg_ptr = DAT_02007748/*REG_SUB_BG0CNT*/;

  *DAT_02007748 = *DAT_02007748 & 0x43 | 0x10;

  *puVar1 = *puVar1 & 0xfffc | 3;

  *DAT_0200774c/*REG_SUB_BG0HOFS*/ = 0;

  uVar2 = DAT_02007754;

  *DAT_02007750/*REG_DISPCNT*/ = *DAT_02007750 & DAT_02007754 | DAT_02007758;

  *DAT_0200775c/*REG_SUB_DISPCNT*/ = *DAT_0200775c & uVar2 | DAT_02007760;

  bios_dma_setup(DAT_02007764/*REG_BLDCNT*/,8,0x20,0,0x10);

  bios_dma_setup(DAT_02007768/*REG_SUB_BLDCNT*/,1,0x20,0,0x10);

  return;

}





/* screen15_setup_intro_leave @ 0x0236028C */



undefined4 screen15_setup_intro_leave(void)



{

  return 1;

}





/* screen15_setup_intro_run @ 0x02360290 */



undefined4 screen15_setup_intro_run(void)



{

  int iVar1;

  undefined4 uVar2;

  

  uVar2 = 0;

  touch = bios_check_touch();

  if (touch == 0) {

    guide_go_to_step(4);

    uVar2 = 7;

  }

  else {

    touch = bios_check_lid_closed();

    if ((touch == 0) &&

       ((touch = bios_check_timer(DAT_020077ac), touch != 0 ||

        (touch = bios_get_touch_pressure(), iVar1 != 0)))) {

      bios_touch_released();

    }

  }

  return uVar2;

}





/* screen15_setup_intro_enter @ 0x023602D0 */



undefined4 screen15_setup_intro_enter(void)



{

  return 1;

}





/* screen15_setup_intro_init @ 0x023602D4 */



void screen15_setup_intro_init(void)



{

  int *piVar1;

  undefined4 uVar2;

  

  sysinfo = (int *)bios_get_sysinfo();

  if (*piVar1 << 0x1d < 0) {

    uVar2 = 0x43;

  }

  else {

    uVar2 = 0x42;

  }

  bios_load_cell_screen(uVar2,1);

  return;

}





/* guide_fade_out_coef @ 0x023602F8 */



undefined2 guide_fade_out_coef(int param_1,int param_2)



{

  undefined2 uVar1;

  

  uVar1 = bios_div((param_2 - param_1) * 0x10);

  return quotient;

}





/* guide_fade_in_coef @ 0x02360310 */



undefined2 guide_fade_in_coef(int param_1)



{

  undefined2 quotient;

  

  quotient = bios_div(param_1 << 4);

  return quotient;

}





/* guide_current_step @ 0x02360324 */



int guide_current_step(void)



{

  return DAT_02007814/*0x02373518*/ + (*(int *)(DAT_02007818/*0x02375B0C*/ + 4) + -4) * 8;

}





/* guide_gauge_full @ 0x0236033C */



undefined4 guide_gauge_full(int param_1)



{

  if ((uint)*(byte *)(param_1 + 2) * 0x10 <= (uint)*(byte *)(param_1 + 1)) {

    return 1;

  }

  return 0;

}





/* guide_gauge_start @ 0x02360350 */



void guide_gauge_start(undefined1 *param_1)



{

  if (param_1[1] == '\0') {

    *param_1 = 1;

  }

  return;

}





/* guide_fill_gauges @ 0x0236035C */



void guide_fill_gauges(void)



{

  int iVar1;

  int iVar2;

  undefined4 uVar3;

  int iVar4;

  uint i;

  int iVar6;

  undefined1 auStack_28 [20];

  

  ctx = DAT_020078d8/*0x02373548*/;

  for (i = 0; i < 5; i = i + 1) {

    iVar6 = i * 0x30;

    iVar4 = iVar1 + iVar6;

    if ((*(char *)(iVar1 + iVar6) != '\0') && (iVar2 = guide_gauge_full(iVar4), iVar2 == 0)) {

      *(char *)(iVar4 + 1) = *(char *)(iVar4 + 1) + '\x04';

    }

    iVar6 = guide_gauge_full(iVar1 + iVar6);

    if (iVar6 != 0) {

      switch(i) {

      case 0:

        uVar3 = bios_clock_get_weekday();

        bios_update_oam(iVar4 + 4,uVar3);

        break;

      case 2:

        bios_clock_get_min(auStack_28);

        bios_update_oam(iVar4 + 4,auStack_28);

        break;

      case 3:

        bios_clock_get_sec(auStack_28);

        bios_update_oam(iVar4 + 4,auStack_28);

        break;

      case 4:

        bios_clock_get_hour(auStack_28);

        bios_update_oam(iVar4 + 4,auStack_28);

      }

    }

  }

  return;

}





/* guide_draw_gauges @ 0x023603FC */



void guide_draw_gauges(void)



{

  int iVar1;

  undefined4 vram;

  int iVar3;

  uint uVar4;

  uint i;

  int iVar6;

  int iVar7;

  undefined4 local_20;

  

  local_20 = 0;

  for (i = 0; i < 5; i = i + 1) {

    iVar7 = i * 0x30;

    iVar6 = DAT_02007974/*0x02373548*/ + iVar7;

    for (iVar3 = local_20; iVar3 < (int)(uint)*(byte *)(iVar6 + 2); iVar3 = iVar3 + 1) {

      iVar1 = (iVar3 + 1) * 0x10;

      uVar4 = (uint)*(byte *)(iVar6 + 1);

      if (iVar1 < (int)uVar4) {

        vram = bios_alloc_vram();

        bios_draw_tile_row(uVar2,DAT_02007978/*0x023C0ED8*/,DAT_0200797c/*0x023A4F6C*/,9,iVar7,-iVar1);

      }

      else {

        vram = bios_alloc_vram();

        bios_draw_tile_row(vram,DAT_02007978,DAT_0200797c,9,iVar7,-(uVar4 & 0xfffffffd),iVar1,

                        uVar4 & 0xfffffffd);

      }

    }

    iVar3 = guide_gauge_full(DAT_02007974 + iVar7);

    if ((iVar3 != 0) || (*(int *)(DAT_02007980/*0x02375B0C*/ + 4) == 9)) {

      bios_set_oam_pos(iVar6 + 4,0,0,0,0);

    }

  }

  return;

}





/* guide_update_steps @ 0x023604A4 */



void guide_update_steps(void)



{

  undefined4 uVar1;

  undefined4 vram;

  int iVar3;

  int iVar4;

  

  *DAT_02007bac/*REG_BLDCNT*/ = 0;

  guide_fill_gauges();

  iVar4 = *(int *)(DAT_02007bb0/*0x02375B1C*/ + 0x68);

  iVar3 = *(int *)(DAT_02007bb0 + 0x60);

  if (iVar4 < iVar3) {

    *(int *)(DAT_02007bb0 + 0x60) = iVar3 + -4;

    if (iVar3 + -4 == iVar4) {

      iVar3 = guide_current_step();

      *(int *)(DAT_02007bb0 + 0x58) = (int)*(char *)(iVar3 + 2);

      iVar3 = guide_current_step();

      *(uint *)(DAT_02007bb0 + 0x5c) = (uint)*(byte *)(iVar3 + 3);

      iVar3 = guide_current_step();

      uVar1 = bios_load_char_glyph(*(undefined2 *)(iVar3 + 4));

      bios_update_oam(DAT_02007bb0,uVar1);

      iVar3 = guide_current_step();

      uVar1 = bios_load_char_glyph(*(undefined2 *)(iVar3 + 6));

      bios_update_oam(DAT_02007bb4/*0x02375B48*/,uVar1);

    }

  }

  else if (iVar3 < iVar4) {

    *(int *)(DAT_02007bb0 + 0x60) = iVar3 + 4;

    if (iVar3 + 4 == iVar4) {

      iVar3 = guide_current_step();

      *(int *)(DAT_02007bb0 + 0x58) = (int)*(char *)(iVar3 + 2);

      iVar3 = guide_current_step();

      *(uint *)(DAT_02007bb0 + 0x5c) = (uint)*(byte *)(iVar3 + 3);

      iVar3 = guide_current_step();

      uVar1 = bios_load_char_glyph(*(undefined2 *)(iVar3 + 4));

      bios_update_oam(DAT_02007bb0,uVar1);

      iVar3 = guide_current_step();

      uVar1 = bios_load_char_glyph(*(undefined2 *)(iVar3 + 6));

      bios_update_oam(DAT_02007bb4,uVar1);

    }

  }

  iVar3 = *(int *)(DAT_02007bb0 + 100);

  if (*(int *)(DAT_02007bb0 + 0x6c) < iVar3) {

    *(int *)(DAT_02007bb0 + 100) = iVar3 + -4;

  }

  else if (iVar3 < *(int *)(DAT_02007bb0 + 0x6c)) {

    *(int *)(DAT_02007bb0 + 100) = iVar3 + 4;

  }

  bios_set_oam_pos(DAT_02007bb0,0,-*(int *)(DAT_02007bb0 + 100),0,0);

  bios_set_oam_pos(DAT_02007bb4,0,-*(int *)(DAT_02007bb0 + 100),0,0);

  if (*(int *)(DAT_02007bb0 + 0x60) < 0x21) {

    uVar1 = 2;

  }

  else {

    uVar1 = 4;

  }

  vram = bios_alloc_vram();

  bios_set_text_color(vram,DAT_02007bb8/*0x023C0ED8*/,DAT_02007bbc/*0x023A4F6C*/,0,uVar1);

  if (*(int *)(DAT_02007bb0 + 0x60) < 0x51) {

    uVar1 = 2;

  }

  else {

    uVar1 = 4;

  }

  vram = bios_alloc_vram();

  bios_set_text_color(vram,DAT_02007bb8,DAT_02007bbc,1,uVar1);

  if (*(int *)(DAT_02007bb0 + 0x60) < 0x81) {

    uVar1 = 2;

  }

  else {

    uVar1 = 4;

  }

  vram = bios_alloc_vram();

  bios_set_text_color(vram,DAT_02007bb8,DAT_02007bbc,2,uVar1);

  if (*(int *)(DAT_02007bb0 + 0x60) < 0xb1) {

    uVar1 = 2;

  }

  else {

    uVar1 = 4;

  }

  vram = bios_alloc_vram();

  bios_set_text_color(vram,DAT_02007bb8,DAT_02007bbc,3,uVar1);

  if (*(int *)(DAT_02007bc0/*0x02375B0C*/ + 4) == 9) {

    uVar1 = 4;

  }

  else {

    uVar1 = 2;

  }

  vram = bios_alloc_vram();

  bios_set_text_color(vram,DAT_02007bb8,DAT_02007bbc,4,uVar1);

  if (*(int *)(DAT_02007bb0 + 0x60) < 0x21) {

    uVar1 = bios_alloc_vram();

    bios_draw_line(uVar1,DAT_02007bb8,DAT_02007bbc,5);

  }

  if (*(int *)(DAT_02007bb0 + 0x60) < 0x51) {

    uVar1 = bios_alloc_vram();

    bios_draw_line(uVar1,DAT_02007bb8,DAT_02007bbc,6);

  }

  if (*(int *)(DAT_02007bb0 + 0x60) < 0x81) {

    uVar1 = bios_alloc_vram();

    bios_draw_line(uVar1,DAT_02007bb8,DAT_02007bbc,7);

  }

  if (*(int *)(DAT_02007bb0 + 0x60) < 0xb1) {

    uVar1 = bios_alloc_vram();

    bios_draw_line(uVar1,DAT_02007bb8,DAT_02007bbc,8);

  }

  uVar1 = bios_alloc_vram();

  bios_draw_tile_row(uVar1,DAT_02007bb8,DAT_02007bbc,10,*(undefined4 *)(DAT_02007bb0 + 0x60),

                  -*(int *)(DAT_02007bb0 + 100));

  vram = bios_alloc_vram();

  bios_draw_animated(vram,DAT_02007bb8,DAT_02007bc4/*0x023A4FCC*/,*(undefined4 *)(DAT_02007bb0 + 0x58),0,

                  -*(int *)(DAT_02007bb0 + 100),*(undefined4 *)(DAT_02007bb0 + 0x5c));

  vram = bios_alloc_vram();

  bios_draw_tile_row(vram,DAT_02007bb8,DAT_02007bc4,0x10,0,-*(int *)(DAT_02007bb0 + 100));

  guide_draw_gauges();

  return;

}





/* guide_page_fade_out @ 0x023606E8 */



void guide_page_fade_out(void)



{

  undefined4 *ctx;

  int iVar2;

  undefined4 uVar3;

  undefined4 uVar4;

  

  ctx = DAT_02007ce0/*0x02375B0C*/;

  iVar2 = DAT_02007ce0[3] + 1;

  DAT_02007ce0[3] = iVar2;

  if (ctx[1] == 3) {

    uVar3 = guide_fade_out_coef(iVar2,8);

    uVar4 = guide_fade_in_coef(DAT_02007ce0[3],8);

    bios_dma_setup(DAT_02007ce4/*REG_BLDCNT*/,0x10,8,uVar4,uVar3);

    uVar3 = bios_alloc_vram();

    bios_draw_line(uVar3,DAT_02007ce8/*0x023C0ED8*/,DAT_02007cec/*0x023A4F6C*/,0);

    uVar3 = bios_alloc_vram();

    bios_draw_line(uVar3,DAT_02007ce8,DAT_02007cec,1);

    uVar3 = bios_alloc_vram();

    bios_draw_line(uVar3,DAT_02007ce8,DAT_02007cec,2);

    uVar3 = bios_alloc_vram();

    bios_draw_line(uVar3,DAT_02007ce8,DAT_02007cec,3);

    uVar3 = bios_alloc_vram();

    bios_draw_line(uVar3,DAT_02007ce8,DAT_02007cec,4);

    uVar3 = bios_alloc_vram();

    bios_draw_line(uVar3,DAT_02007ce8,DAT_02007cec,5);

    uVar3 = bios_alloc_vram();

    bios_draw_line(uVar3,DAT_02007ce8,DAT_02007cec,6);

    uVar3 = bios_alloc_vram();

    bios_draw_line(uVar3,DAT_02007ce8,DAT_02007cec,7);

    uVar3 = bios_alloc_vram();

    bios_draw_line(uVar3,DAT_02007ce8,DAT_02007cec,8);

  }

  else {

    uVar3 = guide_fade_in_coef(iVar2,8);

    uVar4 = guide_fade_out_coef(DAT_02007ce0[3],8);

    bios_dma_setup(DAT_02007ce4,0x10,8,uVar4,uVar3);

  }

  guide_draw_page();

  if (7 < (int)DAT_02007ce0[3]) {

    if (DAT_02007ce0[1] == 3) {

      uVar3 = bios_load_char_glyph(0x8b);

      bios_update_oam(DAT_02007cf0/*0x02375B1C*/,uVar3);

      uVar3 = bios_load_char_glyph(0x75);

      bios_update_oam(DAT_02007cf4/*0x02375B48*/,uVar3);

    }

    puVar1 = DAT_02007ce0;

    *DAT_02007ce0 = 1;

    puVar1[3] = 0;

    puVar1[1] = puVar1[2];

    puVar1[2] = 0;

  }

  return;

}





/* guide_draw_page @ 0x02360818 */



void guide_draw_page(void)



{

  int ctx;

  int ctx;

  uint i;

  

  ctx = DAT_02007d60/*0x02375B8C*/;

  ctx = DAT_02007d5c/*0x02375C94*/;

  if (*(int *)(DAT_02007d58/*0x02375B0C*/ + 4) == 1) {

    for (i = 0; i < 6; i = i + 1) {

      bios_set_oam_pos(ctx + i * 0x2c,0,0,0,0);

    }

  }

  else if (*(int *)(DAT_02007d58 + 4) == 2) {

    for (i = 0; i < 6; i = i + 1) {

      bios_set_oam_pos(ctx + i * 0x2c,0,0,0,0);

    }

  }

  return;

}





/* guide_page_fade_in @ 0x02360884 */



void guide_page_fade_in(void)



{

  int ctx;

  undefined4 uVar2;

  undefined4 uVar3;

  

  ctx = DAT_02007da8/*0x02375B0C*/[3];

  DAT_02007da8[3] = ctx + 1;

  uVar2 = guide_fade_out_coef(ctx + 1,8);

  uVar3 = guide_fade_in_coef(DAT_02007da8[3],8);

  bios_dma_setup(DAT_02007dac/*REG_BLDCNT*/,0x10,8,uVar3,uVar2);

  guide_draw_page();

  if (7 < (int)DAT_02007da8[3]) {

    *DAT_02007da8 = 2;

  }

  return;

}





/* guide_go_to_step @ 0x023608D0 */



void guide_go_to_step(int param_1)



{

  undefined4 *ctx;

  

  ctx = DAT_02007dc4/*0x02375B0C*/;

  if (DAT_02007dc4[2] != param_1) {

    DAT_02007dc4[2] = param_1;

    *ctx = 3;

    ctx[3] = 0;

  }

  return;

}





/* guide_update @ 0x023608E8 */



void guide_update(void)



{

  int *piVar1;

  int iVar2;

  int iVar3;

  

  if (*DAT_02007e40/*0x02375B08*/ == 0) {

    return;

  }

  if (DAT_02007e44/*0x02375B0C*/[1] < 4) {

    iVar2 = *DAT_02007e44;

    if (iVar2 == 1) {

      guide_page_fade_in();

      return;

    }

    if (iVar2 != 2) {

      if (iVar2 != 3) {

        return;

      }

      guide_page_fade_out();

      return;

    }

    guide_draw_page();

    return;

  }

  iVar2 = *DAT_02007e44;

  if (iVar2 != 1) {

    if (iVar2 == 2) goto LAB_02007e36;

    if (iVar2 != 3) {

      return;

    }

  }

  if (DAT_02007e44[2] != 0) {

    DAT_02007e44[1] = DAT_02007e44[2];

  }

  piVar1 = DAT_02007e44;

  DAT_02007e44[2] = 0;

  *piVar1 = 2;

  piVar1[3] = 0;

  ctx = DAT_02007e4c/*0x02375B1C*/;

  iVar3 = (piVar1[1] + -4) * 8;

  *(uint *)(DAT_02007e4c + 0x68) = (uint)*(byte *)(DAT_02007e48/*0x02373519*/ + iVar3);

  *(int *)(ctx + 0x6c) = (int)*(char *)(DAT_02007e50/*0x02373518*/ + iVar3);

LAB_02007e36:

  guide_update_steps();

  return;

}





/* guide_complete_step @ 0x02360974 */



void guide_complete_step(int param_1)



{

  int iVar1;

  

  iVar1 = *(int *)(DAT_02007e78/*0x02375B0C*/ + 4);

  if ((3 < iVar1) && (iVar1 < param_1)) {

    guide_gauge_start(DAT_02007e7c/*0x02373548*/ + (iVar1 + -4) * 0x30);

  }

  return;

}





/* guide_start @ 0x023609A0 */



void guide_start(int param_1)



{

  byte bVar1;

  undefined4 *puVar2;

  ushort *puVar3;

  undefined2 *ctx;

  int iVar5;

  undefined4 uVar6;

  int vram;

  uint uVar8;

  

  bios_memset_struct(0,DAT_02008000/*0x02375B0C*/,0x10);

  *DAT_02008004/*REG_DISPCNT*/ = *DAT_02008004 & DAT_02008008 | DAT_0200800c;

  puVar3 = DAT_02008010;

  *DAT_02008010 = *DAT_02008010 & 0x43 | (ushort)DAT_02008014;

  *puVar3 = *puVar3 & 0xfffc | 3;

  bios_dma_fill16(DAT_02008018/*0x023BC520*/,0,DAT_0200801c/*0x023BC720*/ - DAT_02008018);

  bios_memset32(DAT_02008020/*0x023BBB20*/,0,DAT_02008024/*0x023BBD20*/ - DAT_02008020);

  ctx = DAT_0200802c/*0x02375B04*/;

  *DAT_0200802c = (short)DAT_02008028;

  bios_dma_flush(ctx,2);

  bios_memset32(DAT_0200802c,0,2);

  bios_clear_vram_main(DAT_02008030/*0x023AE3A0*/,0,DAT_02008034/*0x023AFFA0*/ - DAT_02008030);

  bios_clear_vram_sub(DAT_02008038/*0x023B6B20*/,0,DAT_0200803c/*0x023B7320*/ - DAT_02008038);

  bios_alloc_vram();

  bios_init_bg_system();

  uVar6 = bios_alloc_vram();

  bios_setup_bg_data(uVar6,DAT_02008040/*0x023C0ED8*/);

  uVar6 = bios_read_input();

  vram = bios_alloc_vram();

  bios_setup_cell_sys(uVar6,*(undefined4 *)(vram + DAT_02008044));

  vram = DAT_02008048/*0x02375C94*/;

  for (i = 0; ctx = DAT_02008050/*0x02375B8C*/, i < 6; i = i + 1) {

    uVar6 = bios_read_input();

    bios_set_cell_frame(uVar6,vram + i * 0x2c,DAT_0200804c/*0x023A5C30*/,i);

  }

  for (i = 0; vram = DAT_02008058/*0x02373548*/, i < 6; i = i + 1) {

    uVar6 = bios_read_input();

    bios_set_cell_frame(uVar6,ctx + i * 0x2c,DAT_02008054/*0x023A59F4*/,i);

  }

  for (i = 0; i < 5; i = i + 1) {

    uVar6 = bios_read_input();

    bios_set_cell_frame(uVar6,vram + i * 0x30 + 4,DAT_0200805c/*0x023A5BA4*/,i);

  }

  uVar6 = bios_read_input();

  bios_create_sprite(uVar6,DAT_02008060/*0x02375B1C*/,DAT_02008064/*0x023A5ED4*/,0x95);

  uVar6 = bios_read_input();

  bios_create_sprite(uVar6,DAT_02008068/*0x02375B48*/,DAT_02008064,0x7f);

  uVar6 = bios_load_char_glyph(0x8b);

  bios_update_oam(DAT_02008060,uVar6);

  uVar6 = bios_load_char_glyph(0x75);

  bios_update_oam(DAT_02008068,uVar6);

  ctx = DAT_0200806c/*0x02373518*/;

  vram = DAT_02008060;

  bVar1 = *(byte *)(DAT_0200806c + 1);

  *(uint *)(DAT_02008060 + 0x68) = (uint)bVar1;

  *(uint *)(vram + 0x60) = (uint)bVar1;

  *(undefined4 *)(iVar7 + 0x6c) = 0xffffffc0;

  *(undefined4 *)(iVar7 + 100) = 0xffffffc0;

  *(int *)(iVar7 + 0x58) = (int)*(char *)(ctx + 2);

  *(uint *)(iVar7 + 0x5c) = (uint)*(byte *)(ctx + 3);

  *DAT_02008070/*0x02375B08*/ = 1;

  puVar2 = DAT_02008000;

  if (param_1 == 0) {

    DAT_02008000[1] = 3;

    puVar2[2] = 3;

    *puVar2 = 1;

    puVar2[3] = 0;

  }

  return;

}





/* melody_set_note_length @ 0x02360B94 */



void melody_set_note_length(int param_1)



{

  short sVar1;

  short sVar2;

  int extraout_r1;

  int iVar3;

  

  iVar3 = DAT_020080c0/*0x02375DA4*/ + param_1 * 0x30;

  sVar1 = *(short *)(iVar3 + 0x2a);

  if ((*(byte *)(iVar3 + 8) & 2) == 0) {

    *(short *)(iVar3 + 0x28) = sVar1;

  }

  else {

    bios_div(*(undefined1 *)(iVar3 + 0x2c));

    if (extraout_r1 == 0) {

      quotient = bios_div(sVar1,3);

      *(short *)(iVar3 + 0x28) = sVar1 - quotient;

    }

    else {

      quotient = bios_div(sVar1,3);

      *(short *)(iVar3 + 0x28) = sVar1 + quotient;

    }

  }

  return;

}





/* melody_update @ 0x02360BE4 */



void melody_update(void)



{

  byte bVar1;

  uint extraout_r1;

  int iVar2;

  int iVar3;

  int iVar4;

  uint uVar5;

  int local_20;

  

  uVar5 = 0;

  local_20 = 0;

  do {

    iVar2 = DAT_020081fc/*0x02375DA4*/ + uVar5 * 0x30;

    if (*(int *)(iVar2 + 0x24) != 0) {

      if (*(short *)(iVar2 + 0x28) == 0) {

        if (*(char *)(iVar2 + 0x2c) == '\0') {

          *(ushort *)(iVar2 + 0x2a) = (ushort)*(byte *)(iVar2 + 5);

        }

        bVar1 = *(byte *)(iVar2 + 0x2c);

        if (bVar1 < 0x11) {

          *(char *)(iVar2 + 0x2c) = *(char *)(iVar2 + 0x2c) + '\x01';

          iVar3 = (int)*(char *)(iVar2 + (uint)bVar1 + 10);

        }

        else {

          iVar3 = 0x1b;

        }

        if (iVar3 < 0x19) {

          melody_set_note_length(uVar5);

          bios_decompress_data(iVar2,0);

          bios_setup_spi_bus(iVar2,uVar5,0,0x60,0,0);

          if ((*(byte *)(iVar2 + 8) & 1) != 0) {

            bios_mod(*DAT_02008200/*0x02375DA0*/,*(undefined1 *)(iVar2 + 0x2d));

            *(char *)(iVar2 + 0x2d) = *(char *)(iVar2 + 0x2d) + '\x01';

            iVar4 = (iVar3 + ((int)(((extraout_r1 & 3) - 2) * 0x1000000) >> 0x18)) * 0x1000000 >>

                    0x18;

            iVar3 = local_20;

            if ((-1 < iVar4) && (iVar3 = iVar4, 0x18 < iVar4)) {

              iVar3 = 0x18;

            }

          }

          bios_huffman_decompress(iVar2,1,iVar3 << 6);

          if ((*(byte *)(iVar2 + 8) & 4) != 0) {

            bios_lz77_decompress(iVar2,1,0x28);

          }

        }

        else if (iVar3 == 0x1a) {

          melody_set_note_length(uVar5);

          bios_decompress_data(iVar2,0);

        }

        else if (iVar3 == 0x19) {

          melody_set_note_length(uVar5);

        }

        else if (iVar3 == 0x1b) {

          *(undefined4 *)(iVar2 + 0x24) = 0;

          bios_decompress_data(iVar2,0);

        }

      }

      else {

        *(short *)(iVar2 + 0x28) = *(short *)(iVar2 + 0x28) + -1;

      }

    }

    i = i + 1 & 0xff;

  } while (i < 4);

  *DAT_02008200 = *DAT_02008200 + 1;

  bios_get_sprite_anim();

  return;

}





/* melody_start_requested @ 0x02360D24 */



void melody_start_requested(void)



{

  undefined1 uVar1;

  undefined4 *ctx;

  int iVar3;

  uint uVar4;

  uint i;

  undefined1 *puVar6;

  uint j;

  undefined1 *puVar8;

  uint uVar9;

  

  if (*DAT_0200828c/*0x02375D9C*/ != 0) {

    j = 0;

    i = 0;

    uVar4 = 0xffffffff;

    while ((j < 4 && (iVar3 = DAT_02008290/*0x02375DA4*/ + j * 0x30, *(int *)(iVar3 + 0x24) != 0))) {

      uVar9 = *(uint *)(iVar3 + 0x20);

      if (uVar9 < uVar4) {

        uVar4 = uVar9;

        i = j;

      }

      j = j + 1 & 0xff;

    }

    if (j == 4) {

      j = i;

    }

    iVar3 = DAT_02008290 + j * 0x30;

    *(undefined4 *)(iVar3 + 0x24) = 1;

    *(undefined2 *)(iVar3 + 0x28) = 0;

    *(undefined1 *)(iVar3 + 0x2c) = 0;

    ctx = DAT_02008294/*0x02375DA0*/;

    *(byte *)(iVar3 + 0x2d) = ((byte)*DAT_02008294 & 0xf) + 3;

    *(undefined4 *)(iVar3 + 0x20) = *puVar2;

    puVar8 = (undefined1 *)*DAT_0200828c;

    puVar6 = (undefined1 *)(iVar3 + 4);

    iVar3 = 0x1a;

    do {

      uVar1 = *puVar8;

      puVar8 = puVar8 + 1;

      *puVar6 = uVar1;

      puVar6 = puVar6 + 1;

      iVar3 = iVar3 + -1;

    } while (iVar3 != 0);

    *DAT_0200828c = 0;

  }

  return;

}





/* melody_note_count @ 0x02360DB8 */



uint melody_note_count(int param_1)



{

  uint uVar1;

  uint ctx;

  

  if ((*(byte *)(param_1 + 1) == 0) || (ctx = 0, 0x30 < *(byte *)(param_1 + 1))) {

    return 0;

  }

  do {

    uVar1 = ctx + 1 & 0xff;

    if (*(char *)(param_1 + ctx + 6) == '\x1b') break;

    ctx = result;

  } while (result < 0x11);

  ctx = 0;

  while( true ) {

    if (result <= ctx) {

      if (0x10 < result) {

        result = 0;

      }

      return result;

    }

    if (0x1c < *(byte *)(param_1 + ctx + 6)) break;

    uVar2 = uVar2 + 1 & 0xff;

  }

  return 0;

}





/* melody_request @ 0x02360E00 */



void melody_request(char *param_1)



{

  int iVar1;

  

  if (*param_1 == '\x01') {

    *DAT_02008310/*0x02375D9C*/ = DAT_0200830c/*0x02373638*/;

  }

  else {

    iVar1 = melody_note_count();

    if (iVar1 == 0) {

      *DAT_02008310 = 0;

    }

    else {

      *DAT_02008310 = param_1;

    }

  }

  return;

}





/* kbd_update_pending @ 0x02360F18 */



void kbd_update_pending(int *param_1)



{

  undefined4 uVar1;

  undefined4 uVar2;

  int iVar3;

  uint uVar4;

  int iVar5;

  

  uVar1 = bios_get_touch_x();

  ty = bios_get_touch_y();

  iVar3 = kbd_key_at(param_1,uVar1,ty);

  iVar5 = *param_1;

  if ((iVar5 != 0) &&

     (((iVar3 == 0 || (iVar5 != iVar3)) &&

      (uVar4 = kbd_key_to_char(param_1,*(undefined2 *)(iVar5 + 6)), 0x1f < uVar4)))) {

    *(short *)(param_1 + 9) = (short)uVar4;

  }

  return;

}





/* kbd_play_key_sound @ 0x02360F58 */



void kbd_play_key_sound(uint param_1)



{

  int iVar1;

  

  if (param_1 == 1) {

    if ((*(int *)(DAT_0200849c/*0x02375E8C*/ + 0x34) == 0) || (iVar1 = text_get_length(), iVar1 != 0)) {

      bios_play_sfx(8);

    }

  }

  else if (param_1 == 2) {

    if (*(int *)(DAT_0200849c + 0x34) == 0) {

      bios_play_sfx(10);

    }

    else {

      bios_play_sfx(0xf);

    }

  }

  else if ((param_1 == 0) || (*(ushort *)(*(int *)(DAT_0200849c + 8) + 0xc) < param_1)) {

    if (param_1 != 0) {

      bios_play_sfx(6);

    }

  }

  else {

    bios_play_sfx(6);

  }

  return;

}





/* kbd_convert_pair @ 0x02360FC0 */



uint kbd_convert_pair(int param_1,uint param_2)



{

  int iVar1;

  uint uVar2;

  int i;

  

  i = 0;

  while( true ) {

    if (1 < i) {

      return param_2;

    }

    iVar1 = bios_spi_write_byte(*(undefined4 *)(param_1 + i * 4),param_2);

    if (quotient != 0) break;

    i = i + 1;

  }

  quotient = bios_div(quotient - *(int *)(param_1 + i * 4),2);

  uVar2 = (uint)*(ushort *)(*(int *)(param_1 + (1 - i) * 4) + quotient * 2);

  if (uVar2 != DAT_020084ec) {

    return uVar2;

  }

  return param_2;

}





/* kbd_update_shift @ 0x02361014 */



void kbd_update_shift(int param_1,int *param_2)



{

  short sVar1;

  

  sVar1 = *(short *)(param_1 + 0x26);

  if (sVar1 == 0) {

    if (*(short *)(param_1 + 0x20) == 4) {

      *(undefined2 *)(param_1 + 0x26) = 4;

    }

    else if (*(short *)(param_1 + 0x20) == 5) {

      *(undefined2 *)(param_1 + 0x26) = 5;

    }

  }

  else if (sVar1 == 4) {

    if (*(short *)(param_1 + 0x20) == 4) {

      *(undefined2 *)(param_1 + 0x26) = 0;

    }

    else if (*(short *)(param_1 + 0x20) == 5) {

      *(undefined2 *)(param_1 + 0x26) = 5;

    }

    else {

      *(undefined2 *)(param_1 + 0x26) = 0;

    }

  }

  else if (sVar1 == 5) {

    if (*(short *)(param_1 + 0x20) == 4) {

      *(undefined2 *)(param_1 + 0x26) = 4;

    }

    else if (*(short *)(param_1 + 0x20) == 5) {

      *(undefined2 *)(param_1 + 0x26) = 0;

    }

  }

  sVar1 = *(short *)(param_1 + 0x26);

  if (sVar1 == 0) {

    *(int *)(param_1 + 0x14) = *param_2 + 2;

  }

  else if (sVar1 == 4) {

    *(int *)(param_1 + 0x14) = param_2[1] + 2;

  }

  else if (sVar1 == 5) {

    *(int *)(param_1 + 0x14) = param_2[2] + 2;

  }

                    /* WARNING: Could not recover jumptable at 0x02008572. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02008574/*0x02361FC5*/)();

  return;

}





/* kbd_draw_latin @ 0x0236109C */



void kbd_draw_latin(undefined4 param_1)



{

  undefined4 local_18;

  undefined4 uStack_14;

  undefined4 local_10;

  

  local_18 = *DAT_020085a0/*0x023736BC*/;

  uStack_14 = DAT_020085a0[1];

  local_10 = DAT_020085a0[2];

  kbd_update_shift(param_1,&local_18);

  return;

}





/* kbd_draw_kana @ 0x023610C4 */



void kbd_draw_kana(int param_1)



{

  ushort uVar1;

  

  uVar1 = *(ushort *)(param_1 + 0x20);

  if ((3 < uVar1) && (uVar1 < 6)) {

    if (uVar1 == 4) {

      *(int *)(param_1 + 0x14) = DAT_020085dc/*0x023AB628*/ + 2;

      *(undefined2 *)(param_1 + 0x26) = 4;

    }

    else if (uVar1 == 5) {

      *(int *)(param_1 + 0x14) = DAT_020085e0/*0x023AB690*/ + 2;

      *(undefined2 *)(param_1 + 0x26) = 5;

    }

    kbd_draw_key_chars();

  }

  return;

}





/* kbd_select_pictograms @ 0x02361104 */



void kbd_select_pictograms(int param_1)



{

  *(undefined4 *)(param_1 + 8) = DAT_020085f0/*0x02373764*/;

  *(int *)(param_1 + 0x14) = DAT_020085f4/*0x023AB6F8*/ + 2;

  return;

}





/* kbd_select_symbols @ 0x02361118 */



void kbd_select_symbols(int param_1)



{

  *(undefined4 *)(param_1 + 8) = DAT_02008604/*0x02373754*/;

  *(int *)(param_1 + 0x14) = DAT_02008608/*0x023AB768*/ + 2;

  return;

}





/* kbd_select_accented @ 0x0236112C */



void kbd_select_accented(int param_1)



{

  *(undefined4 *)(param_1 + 8) = DAT_02008618/*0x02373744*/;

  *(int *)(param_1 + 0x14) = DAT_0200861c/*0x023AB5B8*/ + 2;

  return;

}





/* kbd_select_kana @ 0x02361140 */



void kbd_select_kana(int param_1)



{

  *(undefined4 *)(param_1 + 8) = DAT_02008630/*0x02373734*/;

  *(int *)(param_1 + 0x14) = DAT_02008634/*0x023AB628*/ + 2;

  *(undefined2 *)(param_1 + 0x26) = 4;

  return;

}





/* kbd_select_latin @ 0x02361158 */



void kbd_select_latin(int param_1)



{

  *(undefined4 *)(param_1 + 8) = DAT_02008644/*0x02373724*/;

  *(int *)(param_1 + 0x14) = DAT_02008648/*0x023AB500*/ + 2;

  return;

}





/* kbd_find_key_towards @ 0x0236116C */



byte * kbd_find_key_towards(uint param_1,byte *param_2)



{

  int iVar1;

  byte *pbVar2;

  int iVar3;

  int iVar4;

  int unaff_r4;

  int unaff_r7;

  int local_28;

  int local_24;

  int local_20;

  int local_1c;

  

  bios_play_sfx(0x28);

  if ((param_1 & 0x40) == 0) {

    if ((param_1 & 0x80) == 0) {

      if ((param_1 & 0x20) == 0) {

        if ((param_1 & 0x10) != 0) {

          local_20 = 8;

          local_1c = 8;

          local_28 = *DAT_020087a8/*0x02375E6C*/ + (uint)*param_2 + (uint)param_2[2];

          unaff_r4 = local_28 + 0x50;

          quotient = bios_div((uint)param_2[1] * 2 + (uint)param_2[3],2);

          unaff_r7 = *DAT_020087ac/*0x02375E70*/ + quotient;

          local_24 = unaff_r7 + 0x10;

        }

      }

      else {

        local_20 = -8;

        local_1c = 8;

        local_28 = *DAT_020087a8 + (uint)*param_2;

        unaff_r4 = local_28 + -0x50;

        quotient = bios_div((uint)param_2[1] * 2 + (uint)param_2[3],2);

        unaff_r7 = *DAT_020087ac + quotient;

        local_24 = unaff_r7 + 0x10;

      }

    }

    else {

      local_20 = 8;

      local_1c = 8;

      quotient = bios_div((uint)*param_2 * 2 + (uint)param_2[2],2);

      local_28 = *DAT_020087a8 + quotient;

      unaff_r4 = local_28 + 0x10;

      unaff_r7 = *DAT_020087ac + (uint)param_2[1] + (uint)param_2[3];

      local_24 = unaff_r7 + 0x50;

    }

  }

  else {

    local_20 = -8;

    local_1c = -8;

    quotient = bios_div((uint)*param_2 * 2 + (uint)param_2[2],2);

    local_28 = *DAT_020087a8 + quotient;

    unaff_r4 = local_28 + -0x10;

    unaff_r7 = *DAT_020087ac + (uint)param_2[1];

    local_24 = unaff_r7 + -0x50;

  }

  do {

    quotient = local_28;

    if (unaff_r7 == local_24) {

      return param_2;

    }

    for (; quotient != unaff_r4; quotient = quotient + local_20) {

      if (quotient - *DAT_020087a8 < 0) {

        iVar3 = quotient + 200;

      }

      else {

        iVar3 = quotient;

        if (200 < quotient - *DAT_020087a8) {

          iVar3 = quotient + -200;

        }

      }

      if (unaff_r7 - *DAT_020087ac < 0) {

        iVar4 = unaff_r7 + 0x6a;

      }

      else {

        iVar4 = unaff_r7;

        if (0x6a < unaff_r7 - *DAT_020087ac) {

          iVar4 = unaff_r7 + -0x6a;

        }

      }

      pbVar2 = (byte *)kbd_key_at(DAT_020087b0/*0x02375E8C*/,iVar3,iVar4);

      if ((pbVar2 != (byte *)0x0) && (pbVar2 != param_2)) {

        return pbVar2;

      }

    }

    unaff_r7 = unaff_r7 + local_1c;

  } while( true );

}





/* kbd_place_cursor @ 0x023612D4 */



void kbd_place_cursor(int param_1)



{

  int quotient;

  int iVar2;

  byte *pbVar3;

  

  pbVar3 = *(byte **)(param_1 + 0x2c);

  quotient = bios_div((uint)*pbVar3 * 2 + (uint)pbVar3[2],2);

  iVar2 = bios_div((uint)pbVar3[1] * 2 + (uint)pbVar3[3],2);

  quotient = kbd_key_at(param_1,*DAT_0200880c/*0x02375E6C*/ + quotient + 3,*DAT_02008810/*0x02375E70*/ + iVar2 + -3);

  if (quotient == 0) {

    *(uint *)(param_1 + 0x2c) =

         **(int **)(param_1 + 8) + (uint)*(ushort *)(*(int **)(param_1 + 8) + 3) * 8;

  }

  else {

    *(int *)(param_1 + 0x2c) = quotient;

  }

  return;

}





/* kbd_tint_rect @ 0x02361334 */



void kbd_tint_rect(int param_1,int param_2,undefined4 param_3,int param_4,int param_5,int param_6,

                   int param_7)



{

  int iVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  int iVar5;

  int iVar6;

  int iVar7;

  int iVar8;

  

  if ((param_4 < param_6) && (param_5 < param_7)) {

    for (iVar7 = param_5 >> 3; iVar7 < (param_7 + -1 >> 3) + 1; iVar7 = iVar7 + 1) {

      iVar1 = param_5 + iVar7 * -8;

      iVar2 = param_7 + iVar7 * -8;

      for (iVar8 = param_4 >> 3; iVar8 < (param_6 + -1 >> 3) + 1; iVar8 = iVar8 + 1) {

        iVar5 = param_4 + iVar8 * -8;

        if (iVar5 < 0) {

          iVar5 = 0;

        }

        iVar6 = iVar1;

        if (iVar1 < 0) {

          iVar6 = 0;

        }

        iVar4 = param_6 + iVar8 * -8;

        if (8 < iVar4) {

          iVar4 = 8;

        }

        iVar3 = iVar2;

        if (8 < iVar2) {

          iVar3 = 8;

        }

        kbd_tint_char(param_1 + (iVar8 + (param_2 >> 3) * iVar7) * 0x20,param_3,iVar5,iVar6,iVar4,

                     iVar3);

      }

    }

  }

  return;

}





/* kbd_tint_char @ 0x023613E0 */



void kbd_tint_char(int param_1,int param_2,uint param_3,int param_4,int param_5,int param_6)



{

  uint uVar1;

  int *piVar2;

  uint uVar3;

  uint i;

  

  uVar3 = 0;

  for (i = 0; (int)i < (int)(param_5 - param_3); i = i + 1) {

    uVar3 = uVar3 | param_2 << ((i & 0x3f) << 2);

  }

  uVar3 = uVar3 << ((param_3 & 0x3f) << 2);

  for (; param_4 < param_6; param_4 = param_4 + 1) {

    piVar2 = (int *)(param_1 + param_4 * 4);

    uVar1 = *(uint *)(param_1 + param_4 * 4);

    uVar4 = uVar3;

    if ((uVar1 & DAT_0200897c) == 0) {

      uVar4 = uVar3 & DAT_02008980;

    }

    if ((uVar1 & DAT_02008984) == 0) {

      uVar4 = uVar4 & DAT_02008988;

    }

    if ((uVar1 & DAT_0200898c) == 0) {

      uVar4 = uVar4 & DAT_02008990;

    }

    if ((uVar1 & DAT_02008994) == 0) {

      uVar4 = uVar4 & DAT_02008998;

    }

    if ((uVar1 & DAT_0200899c) == 0) {

      uVar4 = uVar4 & DAT_020089a0;

    }

    if ((uVar1 & DAT_020089a4) == 0) {

      uVar4 = uVar4 & DAT_020089a8;

    }

    if ((uVar1 & 0xf0) == 0) {

      uVar4 = uVar4 & 0xffffff0f;

    }

    if ((uVar1 & 0xf) == 0) {

      uVar4 = uVar4 & 0xfffffff0;

    }

    *piVar2 = *piVar2 + uVar4;

  }

  return;

}





/* kbd_press_cursor_key @ 0x023614CC */



void kbd_press_cursor_key(void)



{

  *(undefined4 *)(DAT_020089b4/*0x02375E8C*/ + 0x30) = 1;

  return;

}





/* kbd_is_small @ 0x023614D8 */



bool kbd_is_small(undefined4 param_1)



{

  int iVar1;

  

  iVar1 = bios_spi_write_byte(*(undefined4 *)(DAT_020089d8/*0x02375E84*/ + 4),param_1);

  return iVar1 != 0;

}





/* kbd_is_semi_voiced @ 0x023614FC */



bool kbd_is_semi_voiced(undefined4 param_1)



{

  int iVar1;

  

  iVar1 = bios_spi_write_byte(*(undefined4 *)(DAT_020089fc/*0x02375E7C*/ + 4),param_1);

  return iVar1 != 0;

}





/* kbd_is_voiced @ 0x02361520 */



bool kbd_is_voiced(undefined4 param_1)



{

  int iVar1;

  

  iVar1 = bios_spi_write_byte(*(undefined4 *)(DAT_02008a20/*0x02375E74*/ + 4),param_1);

  return iVar1 != 0;

}





/* kbd_next_kana_form @ 0x02361544 */



uint kbd_next_kana_form(uint param_1)



{

  int extraout_r1;

  int iVar1;

  int iVar2;

  int i;

  int unaff_r6;

  

  if (param_1 != DAT_02008a94) {

    for (i = 0; i < 4; i = i + 1) {

      iVar2 = bios_spi_write_byte(*(undefined4 *)(DAT_02008a98/*0x023736C8*/ + i * 4),param_1);

      if (iVar2 != 0) {

        unaff_r6 = bios_div(iVar2 - *(int *)(DAT_02008a98 + iVar3 * 4),2);

        break;

      }

    }

    if (iVar3 < 4) {

      for (iVar2 = 1; iVar2 < 4; iVar2 = iVar2 + 1) {

        bios_div(iVar3 + iVar2,4);

        iVar1 = *(int *)(DAT_02008a98 + extraout_r1 * 4);

        if (*(ushort *)(unaff_r6 * 2 + iVar1) != DAT_02008a94) {

          return (uint)*(ushort *)(iVar1 + unaff_r6 * 2);

        }

      }

    }

  }

  return param_1;

}





/* kbd_toggle_small @ 0x023615BC */



int kbd_toggle_small(int param_1)



{

  int iVar1;

  int iVar2;

  

  iVar1 = param_1;

  if (param_1 != DAT_02008ad8) {

    iVar1 = kbd_is_voiced();

    if (iVar1 == 0) {

      iVar1 = kbd_convert_pair(DAT_02008adc/*0x02375E84*/,param_1);

    }

    else {

      iVar2 = kbd_toggle_voiced(param_1);

      iVar1 = kbd_convert_pair(DAT_02008adc,iVar2);

      if (iVar1 == iVar2) {

        iVar1 = param_1;

      }

    }

  }

  return iVar1;

}





/* kbd_toggle_semi_voiced @ 0x02361600 */



int kbd_toggle_semi_voiced(int param_1)



{

  int iVar1;

  int iVar2;

  

  iVar1 = param_1;

  if (param_1 != DAT_02008b1c) {

    iVar1 = kbd_is_voiced();

    if (iVar1 == 0) {

      iVar1 = kbd_convert_pair(DAT_02008b20/*0x02375E7C*/,param_1);

    }

    else {

      iVar2 = kbd_toggle_voiced(param_1);

      iVar1 = kbd_convert_pair(DAT_02008b20,iVar2);

      if (iVar1 == iVar2) {

        iVar1 = param_1;

      }

    }

  }

  return iVar1;

}





/* kbd_toggle_voiced @ 0x02361644 */



int kbd_toggle_voiced(int param_1)



{

  int iVar1;

  int iVar2;

  

  iVar1 = param_1;

  if (param_1 != DAT_02008b84) {

    iVar1 = kbd_is_semi_voiced();

    if (iVar1 == 0) {

      iVar1 = kbd_is_small(param_1);

      if (iVar1 == 0) {

        iVar1 = kbd_convert_pair(DAT_02008b88/*0x02375E74*/,param_1);

      }

      else {

        iVar2 = kbd_toggle_small(param_1);

        iVar1 = kbd_convert_pair(DAT_02008b88,iVar2);

        if (iVar1 == iVar2) {

          iVar1 = param_1;

        }

      }

    }

    else {

      iVar2 = kbd_toggle_semi_voiced(param_1);

      iVar1 = kbd_convert_pair(DAT_02008b88,ctx);

      if (iVar1 == ctx) {

        iVar1 = param_1;

      }

    }

  }

  return iVar1;

}





/* kbd_get_cursor_corners @ 0x023616AC */



void kbd_get_cursor_corners(short *param_1)



{

  undefined4 *ctx;

  int ctx;

  undefined4 *base;

  

  ctx = DAT_02008c00/*0x02375E8C*/;

  ctx = DAT_02008bfc/*0x02375E6C*/;

  *param_1 = (short)*DAT_02008bfc + (ushort)**(byte **)(DAT_02008c00 + 0x2c);

  base = DAT_02008c04/*0x02375E70*/;

  param_1[1] = (short)*DAT_02008c04 + (ushort)*(byte *)(*(int *)(ctx + 0x2c) + 1);

  param_1[2] = (short)*ctx +

               (ushort)**(byte **)(ctx + 0x2c) + (ushort)(*(byte **)(ctx + 0x2c))[2];

  param_1[3] = (short)*base + (ushort)*(byte *)(*(int *)(iVar2 + 0x2c) + 1);

  param_1[4] = (short)*ctx + (ushort)**(byte **)(iVar2 + 0x2c);

  param_1[5] = (short)*base +

               (ushort)*(byte *)(*(int *)(iVar2 + 0x2c) + 1) +

               (ushort)*(byte *)(*(int *)(iVar2 + 0x2c) + 3);

  param_1[6] = (short)*puVar1 +

               (ushort)**(byte **)(iVar2 + 0x2c) + (ushort)(*(byte **)(iVar2 + 0x2c))[2];

  param_1[7] = (short)*puVar3 +

               (ushort)*(byte *)(*(int *)(iVar2 + 0x2c) + 1) +

               (ushort)*(byte *)(*(int *)(iVar2 + 0x2c) + 3);

  return;

}





/* kbd_chr_size @ 0x02361728 */



undefined4 kbd_chr_size(void)



{

  return DAT_02008c0c;

}





/* kbd_get_chr @ 0x02361730 */



undefined4 kbd_get_chr(void)



{

  bios_dma_flush(DAT_02008c24/*0x02378144*/,DAT_02008c28);

  return DAT_02008c24;

}





/* kbd_key_to_char @ 0x02361760 */



uint kbd_key_to_char(int param_1,uint param_2)



{

  uint uVar1;

  

  if (param_2 == 0) {

    return 0;

  }

  uVar1 = (uint)*(ushort *)(*(int *)(param_1 + 8) + 0xc);

  if (uVar1 < param_2) {

    uVar1 = (uint)*(ushort *)(*(int *)(param_1 + 0x14) + ((param_2 - uVar1) + -1) * 2);

    if (uVar1 < 0x21) {

      return 0;

    }

  }

  else {

    switch(param_2) {

    default:

      return 0;

    case 1:

      return 8;

    case 2:

      return 10;

    case 3:

      if (*(int *)(param_1 + 0x28) == 1) {

        return DAT_02008cc4;

      }

      return 0x20;

    case 6:

      if (*(int *)(param_1 + 0x28) == 1) {

        return 7;

      }

      break;

    case 7:

      if (*(int *)(param_1 + 0x28) == 1) {

        return 9;

      }

      break;

    case 8:

      if (*(int *)(param_1 + 0x28) == 1) {

        return 0xb;

      }

    }

    result = 0;

  }

  return result;

}





/* kbd_get_char @ 0x023617E8 */



undefined2 kbd_get_char(void)



{

  return *(undefined2 *)(DAT_02008cd0/*0x02375E8C*/ + 0x22);

}





/* kbd_update @ 0x023617F4 */



void kbd_update(void)



{

  short sVar1;

  ushort uVar2;

  int *ctx;

  undefined2 uVar4;

  uint anim_val;

  int iVar6;

  undefined4 tx;

  undefined4 ty;

  int iVar9;

  

  ctx = DAT_02008fcc/*0x02375E8C*/;

  *(undefined2 *)(DAT_02008fcc + 8) = 0;

  *(undefined2 *)((int)ctx + 0x22) = 0;

  if (ctx[0xc] == 0) {

    anim_val = repeat_get_keys();

    ctx = DAT_02008fcc;

    if ((anim_val & 2) == 0) {

      anim_val = repeat_get_keys();

      if ((anim_val & DAT_02008fd0) == 0) {

        anim_val = repeat_get_keys();

        if ((anim_val & 0x40) == 0) {

          anim_val = repeat_get_keys();

          if ((anim_val & 0x80) == 0) {

            anim_val = repeat_get_keys();

            if ((anim_val & 0x20) == 0) {

              anim_val = repeat_get_keys();

              if ((anim_val & 0x10) == 0) {

                btn = bios_check_button(8);

                if ((btn != 0) && (DAT_02008fcc[0xd] != 0)) {

                  DAT_02008fcc[0xb] = DAT_02008fd4/*0x023736D8*/;

                }

              }

              else {

                btn = kbd_find_key_towards(0x10,DAT_02008fcc[0xb],*(undefined4 *)DAT_02008fcc[2]);

                DAT_02008fcc[0xb] = btn;

              }

            }

            else {

              btn = kbd_find_key_towards(0x20,DAT_02008fcc[0xb],*(undefined4 *)DAT_02008fcc[2]);

              DAT_02008fcc[0xb] = btn;

            }

          }

          else {

            btn = kbd_find_key_towards(0x80,DAT_02008fcc[0xb],*(undefined4 *)DAT_02008fcc[2]);

            DAT_02008fcc[0xb] = btn;

          }

        }

        else {

          btn = kbd_find_key_towards(0x40,DAT_02008fcc[0xb],*(undefined4 *)DAT_02008fcc[2]);

          DAT_02008fcc[0xb] = btn;

        }

      }

      else {

        if (DAT_02008fcc[10] == 0) {

          sVar1 = *(short *)((int)DAT_02008fcc + 0x26);

          if (sVar1 == 0) {

            *(undefined2 *)(DAT_02008fcc + 8) = 4;

          }

          else if (sVar1 == 4) {

            *(undefined2 *)(DAT_02008fcc + 8) = 5;

          }

          else if (sVar1 == 5) {

            *(undefined2 *)(DAT_02008fcc + 8) = 5;

          }

        }

        bios_play_sfx(6);

      }

    }

    else {

      *(undefined2 *)(DAT_02008fcc + 8) = 1;

      if ((ctx[0xd] == 0) || (btn = text_get_length(), btn != 0)) {

        bios_play_sfx(8);

      }

    }

  }

  else {

    ctx[0xc] = 0;

    *(undefined2 *)(ctx + 8) = *(undefined2 *)(ctx[0xb] + 6);

    if (*(short *)(ctx[0xb] + 6) != 0) {

      kbd_play_key_sound((short)ctx[8]);

    }

  }

  btn = bios_get_touch_pressure();

  if (btn != 0) {

    tx = bios_get_touch_x();

    ty = bios_get_touch_y();

    btn = kbd_key_at(DAT_02008fcc,tx,ty);

    DAT_02008fcc[1] = btn;

  }

  btn = bios_get_touch_state();

  if (btn == 1) {

    tx = bios_get_touch_x();

    ty = bios_get_touch_y();

    btn = kbd_key_at(DAT_02008fcc,tx,ty);

    ctx = DAT_02008fcc;

    *DAT_02008fcc = btn;

    if (btn != 0) {

      uVar2 = *(ushort *)(btn + 6);

      if (uVar2 == 1) {

        if ((ctx[0xd] == 0) || (btn = text_get_length(), btn != 0)) {

          bios_play_sfx(8);

        }

      }

      else if (uVar2 == 2) {

        if (ctx[0xd] == 0) {

          bios_play_sfx(10);

        }

      }

      else if ((uVar2 == 0) || (*(ushort *)(ctx[2] + 0xc) < uVar2)) {

        if (uVar2 != 0) {

          bios_play_sfx(6);

        }

      }

      else {

        bios_play_sfx(6);

      }

    }

  }

  else {

    btn = bios_get_touch_state();

    if (btn == 3) {

      if ((*DAT_02008fcc != 0) && (btn = repeat_counter_fired(DAT_02008fd8/*0x02375EA4*/), btn == 0)) {

        tx = bios_get_touch_x();

        ty = bios_get_touch_y();

        btn = kbd_key_at(DAT_02008fcc,tx,ty);

        ctx = DAT_02008fcc;

        if (btn != 0) {

          iVar9 = *DAT_02008fcc;

          sVar1 = *(short *)(iVar9 + 6);

          if (*(short *)(btn + 6) == sVar1) {

            *(short *)(DAT_02008fcc + 8) = sVar1;

            uVar2 = *(ushort *)(iVar9 + 6);

            if (uVar2 == 1) {

              if ((ctx[0xd] == 0) || (btn = text_get_length(), btn != 0)) {

                bios_play_sfx(9);

              }

            }

            else if (uVar2 == 2) {

              if (ctx[0xd] == 0) {

                bios_play_sfx(0xb);

              }

            }

            else if ((uVar2 == 0) || (*(ushort *)(ctx[2] + 0xc) < uVar2)) {

              if (uVar2 != 0) {

                bios_play_sfx(7);

              }

            }

            else {

              bios_play_sfx(7);

            }

          }

        }

      }

      if ((DAT_02008fcc[3] != 0) && ((short)DAT_02008fcc[9] != 0)) {

        tx = bios_get_touch_x();

        ty = bios_get_touch_y();

        (*(code *)DAT_02008fcc[3])(DAT_02008fcc[4],(short)DAT_02008fcc[9],tx,ty);

      }

      ctx = DAT_02008fcc;

      *(undefined2 *)(DAT_02008fcc + 9) = 0;

      *ctx = 0;

    }

  }

  btn = kbd_key_held(DAT_02008fcc);

  if (btn == 0) {

    repeat_counter_reset(DAT_02008fd8);

  }

  else {

    repeat_counter_step(DAT_02008fd8);

    btn = repeat_counter_is_firing(DAT_02008fd8);

    ctx = DAT_02008fcc;

    if (btn != 0) {

      btn = *DAT_02008fcc;

      *(undefined2 *)(DAT_02008fcc + 8) = *(undefined2 *)(btn + 6);

      uVar2 = *(ushort *)(btn + 6);

      if (uVar2 == 1) {

        if ((ctx[0xd] == 0) || (btn = text_get_length(), btn != 0)) {

          bios_play_sfx(8);

        }

      }

      else if (uVar2 == 2) {

        if (ctx[0xd] == 0) {

          bios_play_sfx(10);

        }

      }

      else if ((uVar2 == 0) || (*(ushort *)(ctx[2] + 0xc) < uVar2)) {

        if (uVar2 != 0) {

          bios_play_sfx(6);

        }

      }

      else {

        bios_play_sfx(6);

      }

    }

  }

  kbd_update_pending(DAT_02008fcc);

  uVar4 = kbd_key_to_char(DAT_02008fcc,(short)DAT_02008fcc[8]);

  piVar3 = DAT_02008fcc;

  *(undefined2 *)((int)DAT_02008fcc + 0x22) = uVar4;

  if ((short)piVar3[8] != 0) {

    (**(code **)(piVar3[2] + 8))(piVar3);

  }

  kbd_refresh_display(DAT_02008ffc/*0x02375E8C*/);

  return;

}





/* kbd_get_page @ 0x02361B20 */



undefined4 kbd_get_page(void)



{

  return *(undefined4 *)(DAT_02009008/*0x02375E8C*/ + 0x28);

}





/* kbd_next_page @ 0x02361B2C */



void kbd_next_page(void)



{

  undefined4 uVar1;

  undefined4 uVar2;

  int iVar3;

  undefined4 *puVar4;

  undefined4 *ctx;

  undefined4 local_30 [5];

  undefined4 auStack_1c [5];

  

  puVar4 = local_30;

  iVar3 = 5;

  ctx = DAT_02009058/*0x023736FC*/;

  do {

    uVar1 = *ctx;

    uVar2 = ctx[1];

    ctx = ctx + 2;

    *puVar4 = uVar1;

    puVar4[1] = uVar2;

    puVar4 = puVar4 + 2;

    iVar3 = iVar3 + -1;

  } while (iVar3 != 0);

  if ((*DAT_0200905c/*FW_LANG_FLAGS*/ & 7) == 0) {

    iVar3 = kbd_get_page();

    kbd_show_page(local_30[kbd_state]);

  }

  else {

    kbd_state = kbd_get_page();

    kbd_show_page(auStack_1c[kbd_state]);

  }

  bios_play_sfx(0x14);

  return;

}





/* kbd_select_tab @ 0x02361B80 */



void kbd_select_tab(int param_1)



{

  undefined4 uVar1;

  undefined4 uVar2;

  int kbd_state;

  undefined4 *puVar4;

  undefined4 *ctx;

  undefined4 local_20 [5];

  

  puVar4 = local_20;

  kbd_state = 2;

  ctx = DAT_020090ac/*0x023736E8*/;

  do {

    uVar1 = *ctx;

    uVar2 = ctx[1];

    ctx = ctx + 2;

    *puVar4 = uVar1;

    puVar4[1] = uVar2;

    puVar4 = puVar4 + 2;

    kbd_state = kbd_state + -1;

  } while (kbd_state != 0);

  *puVar4 = *ctx;

  if ((*DAT_020090b0/*FW_LANG_FLAGS*/ & 7) == 0) {

    local_20[0] = 1;

    local_20[1] = 0;

    local_20[2] = 2;

  }

  kbd_show_page(local_20[param_1]);

  bios_play_sfx(0x14);

  return;

}





/* kbd_show_page @ 0x02361BD4 */



void kbd_show_page(undefined4 param_1)



{

  undefined4 *ctx;

  

  ctx = DAT_02009130/*0x02375E8C*/;

  DAT_02009130[10] = param_1;

  *ctx = 0;

  ctx[1] = 0;

  *(undefined2 *)(ctx + 8) = 0;

  *(undefined2 *)((int)ctx + 0x22) = 0;

  *(undefined2 *)((int)ctx + 0x26) = 0;

  *(undefined2 *)(ctx + 9) = 0;

  repeat_counter_init(DAT_02009134/*0x02375EA4*/,0x28,5);

  switch(param_1) {

  case 0:

    kbd_select_latin(DAT_02009130);

    break;

  case 1:

    kbd_select_kana(DAT_02009130);

    break;

  case 2:

    kbd_select_accented(DAT_02009130);

    break;

  case 3:

    kbd_select_symbols(DAT_02009130);

    break;

  case 4:

    kbd_select_pictograms(DAT_02009130);

  }

  kbd_draw_key_chars(DAT_02009130);

  kbd_refresh_display(DAT_02009130);

  kbd_place_cursor(DAT_02009130);

  return;

}





/* kbd_load_palette @ 0x02361C58 */



void kbd_load_palette(void)



{

  int iVar1;

  

  iVar1 = bios_clock_get_ampm();

  bios_dma_copy32(DAT_02009154/*0x023BC120*/ + iVar1 * 0x20,DAT_02009158,0x20);

  return;

}





/* kbd_setup @ 0x02361C7C */



void kbd_setup(uint param_1,uint param_2,undefined4 param_3)



{

  short sVar1;

  int ctx;

  undefined4 *puVar3;

  undefined4 *puVar4;

  undefined4 *puVar5;

  undefined4 *puVar6;

  int *base;

  undefined4 uVar8;

  byte *pbVar9;

  

  *DAT_02009280/*0x02375E6C*/ = param_1 & 0xffff;

  *DAT_02009284/*0x02375E70*/ = param_2 & 0xffff;

  ctx = DAT_02009288/*0x02375E8C*/;

  *(undefined4 *)(DAT_02009288 + 0x30) = 0;

  *(undefined4 *)(ctx + 0x34) = param_3;

  if (*DAT_0200928c/*0x02375E68*/ == 0) {

    *DAT_0200928c = 1;

    puVar4 = DAT_02009294/*0x02375E84*/;

    puVar3 = DAT_02009290/*0x023736C8*/;

    uVar8 = *DAT_02009290;

    *DAT_02009294 = uVar8;

    puVar5 = DAT_02009298/*0x02375E7C*/;

    *DAT_02009298 = uVar8;

    puVar6 = DAT_0200929c/*0x02375E74*/;

    *DAT_0200929c = uVar8;

    puVar6[1] = puVar3[1];

    puVar5[1] = puVar3[2];

    puVar4[1] = puVar3[3];

    base = DAT_020092a8/*0x02373724*/;

    *(short *)((int)DAT_020092a8 + 0xe) = (short)((uint)(DAT_020092a0/*0x023BCEB0*/ - DAT_020092a4/*0x023BCD20*/) >> 3);

    *(short *)((int)base + 0x1e) = (short)((uint)(DAT_020092ac/*0x023BD088*/ - DAT_020092b0/*0x023BCEB0*/) >> 3);

    sVar1 = (short)((uint)(DAT_020092b4/*0x023BD258*/ - DAT_020092b8/*0x023BD088*/) >> 3);

    *(short *)((int)base + 0x2e) = sVar1 + -3;

    *(short *)((int)base + 0x3e) = sVar1;

    *(short *)(DAT_020092bc/*0x02373764*/ + 0xe) = sVar1;

    bios_memset8(DAT_020092c0/*0x023B48A0*/,DAT_020092c4/*0x02375EC4*/,DAT_020092c8/*0x023B6B20*/ - DAT_020092c0);

    pbVar9 = (byte *)(DAT_020092a8[0xc] + DAT_020092cc);

    kbd_tint_rect(DAT_020092c4,200,2,(uint)*pbVar9,pbVar9[1] + 1,(uint)*pbVar9 + (uint)pbVar9[2],

                   (uint)pbVar9[1] + (uint)pbVar9[3] + 1);

    kbd_tint_rect(DAT_020092c4,200,2,(uint)pbVar9[8],pbVar9[9] + 1,

                   (uint)pbVar9[8] + (uint)pbVar9[10],(uint)pbVar9[9] + (uint)pbVar9[0xb] + 1);

    kbd_tint_rect(DAT_020092c4,200,2,(uint)pbVar9[0x10],pbVar9[0x11] + 1,

                   (uint)pbVar9[0x10] + (uint)pbVar9[0x12],

                   (uint)pbVar9[0x11] + (uint)pbVar9[0x13] + 1);

    ctx = DAT_02009288;

    *(undefined4 *)(DAT_02009288 + 0xc) = 0;

    *(undefined4 *)(ctx + 0x10) = 0;

    if ((*DAT_020092d0/*FW_LANG_FLAGS*/ & 7) == 0) {

      *(uint *)(ctx + 0x2c) = DAT_020092a8[4] + (uint)*(ushort *)(DAT_020092a8 + 7) * 8;

      kbd_show_page(1);

    }

    else {

      *(uint *)(iVar2 + 0x2c) = *DAT_020092a8 + (uint)*(ushort *)(DAT_020092a8 + 3) * 8;

      kbd_show_page();

    }

  }

  return;

}





/* kbd_build_screen @ 0x02361E00 */



void kbd_build_screen(int param_1,short param_2,short param_3)



{

  int i;

  int iVar2;

  

  bios_memset16(DAT_0200933c & 0xffff,param_1,DAT_02009340);

  i = 0;

  do {

    iVar2 = 0;

    do {

      *(short *)(param_1 + i * 0x40 + iVar2 * 2) =

           param_2 * 0x1000 | (short)iVar2 + param_3 + (short)i * 0x19;

      iVar2 = iVar2 + 1;

    } while (iVar2 < 0x19);

    i = i + 1;

  } while (i < 0xb);

  bios_dma_flush(param_1,DAT_02009340);

  return;

}





/* kbd_key_held @ 0x02361E64 */



undefined4 kbd_key_held(int *param_1)



{

  bool bVar1;

  undefined4 result;

  

  result = 0;

  bVar1 = false;

  if ((*param_1 != 0) && (param_1[1] != 0)) {

    bVar1 = true;

  }

  if ((bVar1) && (*(short *)(param_1[1] + 6) == *(short *)(*param_1 + 6))) {

    result = 1;

  }

  return result;

}





/* kbd_refresh_display @ 0x02361E9C */



void kbd_refresh_display(undefined4 *param_1)



{

  short sVar1;

  short sVar2;

  undefined4 uVar3;

  int iVar4;

  int iVar5;

  uint uVar6;

  int *piVar7;

  byte *pbVar8;

  

  piVar7 = (int *)param_1[2];

  bios_memcmp(DAT_02009498/*0x0237A3C4*/,DAT_0200949c/*0x02378144*/,DAT_020094a0);

  if (*(ushort *)((int)param_1 + 0x26) != 0) {

    iVar5 = (*(ushort *)((int)param_1 + 0x26) - 1) * 8;

    iVar4 = *piVar7 + iVar5;

    uVar6 = (uint)*(byte *)(*piVar7 + iVar5);

    kbd_tint_rect(DAT_0200949c,200,8,uVar6,(uint)*(byte *)(iVar4 + 1),uVar6 + *(byte *)(iVar4 + 2),

                   (uint)*(byte *)(iVar4 + 1) + (uint)*(byte *)(iVar4 + 3));

  }

  uVar3 = DAT_0200949c;

  pbVar8 = (byte *)*param_1;

  if ((pbVar8 != (byte *)0x0) && (param_1[1] != 0)) {

    sVar1 = *(short *)(param_1[1] + 6);

    if ((sVar1 != *(short *)((int)param_1 + 0x26)) &&

       ((sVar2 = *(short *)(pbVar8 + 6), sVar2 != *(short *)((int)param_1 + 0x26) && (sVar2 != 0))))

    {

      if (sVar2 == sVar1) {

        do {

          kbd_tint_rect(uVar3,200,8,(uint)*pbVar8,(uint)pbVar8[1],(uint)*pbVar8 + (uint)pbVar8[2],

                         (uint)pbVar8[1] + (uint)pbVar8[3]);

          pbVar8 = pbVar8 + *(short *)(pbVar8 + 4) * 8;

        } while (pbVar8 != (byte *)*param_1);

      }

      else {

        do {

          kbd_tint_rect(DAT_0200949c,200,8,(uint)*pbVar8,(uint)pbVar8[1],

                         (uint)*pbVar8 + (uint)pbVar8[2],pbVar8[1] + 1);

          kbd_tint_rect(DAT_0200949c,200,8,(uint)*pbVar8,(uint)pbVar8[1] + (uint)pbVar8[3] + -1,

                         (uint)*pbVar8 + (uint)pbVar8[2],(uint)pbVar8[1] + (uint)pbVar8[3]);

          kbd_tint_rect(DAT_0200949c,200,8,(uint)*pbVar8,pbVar8[1] + 1,*pbVar8 + 1,

                         (uint)pbVar8[1] + (uint)pbVar8[3] + -1);

          kbd_tint_rect(DAT_0200949c,200,8,(uint)*pbVar8 + (uint)pbVar8[2] + -1,pbVar8[1] + 1,

                         (uint)*pbVar8 + (uint)pbVar8[2],(uint)pbVar8[1] + (uint)pbVar8[3] + -1);

          pbVar8 = pbVar8 + *(short *)(pbVar8 + 4) * 8;

        } while (pbVar8 != (byte *)*param_1);

      }

    }

  }

  return;

}





/* kbd_draw_key_chars @ 0x02361FC4 */



void kbd_draw_key_chars(int param_1)



{

  byte bVar1;

  byte bVar2;

  ushort uVar3;

  undefined2 uVar4;

  int iVar5;

  undefined4 uVar6;

  int iVar7;

  int iVar8;

  int iVar9;

  undefined4 uVar10;

  int iVar11;

  int iVar12;

  int iVar13;

  int iVar14;

  int *piVar15;

  undefined1 auStack_24 [16];

  

  iVar5 = bios_get_oam_count();

  uVar3 = *(ushort *)(iVar5 + 0x16);

  piVar15 = *(int **)(param_1 + 8);

  bios_memcmp(piVar15[1],DAT_02009570/*0x0237A3C4*/,DAT_02009574);

  uVar6 = bios_get_oam_entry();

  bios_load_gui_tilemap(auStack_24,DAT_02009570,200,0x58,0,uVar6);

  iVar5 = kbd_first_char_key(*(undefined4 *)(param_1 + 8));

  iVar7 = bios_div(((uint)uVar3 << 0x16) >> 0x1b,2);

  for (i = 0; i < (int)((uint)*(ushort *)((int)piVar15 + 0xe) - iVar5);

      i = i + 1) {

    iVar8 = *piVar15;

    iVar9 = (iVar5 + i) * 8;

    iVar13 = iVar8 + iVar9;

    uVar4 = *(undefined2 *)(*(int *)(param_1 + 0x14) + i * 2);

    uVar6 = bios_get_oam_count();

    uVar6 = bios_load_font_data(uVar6,uVar4);

    uVar10 = bios_get_oam_count();

    iVar11 = bios_get_gui_data_ptr(uVar10,uVar4);

    quotient = bios_div(uVar6,2);

    bVar2 = *(byte *)(iVar8 + iVar9);

    bVar1 = *(byte *)(iVar13 + 2);

    uVar6 = bios_get_oam_count();

    bios_load_gui_tiles(uVar6,auStack_24,(((uint)bVar2 + (uint)(bVar1 >> 1)) - quotient) - iVar11,

                    ((uint)*(byte *)(iVar13 + 1) + (uint)(*(byte *)(iVar13 + 3) >> 1)) - iVar7,uVar4

                    ,7);

  }

  return;

}





/* kbd_key_at @ 0x02362098 */



byte * kbd_key_at(int param_1,int param_2,int param_3)



{

  byte *pbVar1;

  int ctx;

  int ctx;

  int iVar4;

  uint j;

  

  iVar4 = 0;

  ctx = *DAT_02009610/*0x02375E70*/;

  ctx = *DAT_02009614/*0x02375E6C*/;

  while( true ) {

    if ((int)(uint)*(ushort *)((int)*(int **)(param_1 + 8) + 0xe) <= iVar4) {

      if (*(int *)(param_1 + 0x34) != 0) {

        for (j = 0; j < 2; j = j + 1) {

          pbVar1 = (byte *)(DAT_02009618/*0x023736D8*/ + j * 8);

          if ((((int)(ctx + (uint)pbVar1[1]) <= param_3) &&

              (param_3 < (int)(ctx + (uint)pbVar1[1] + (uint)pbVar1[3]))) &&

             (((int)(iVar2 + (uint)*pbVar1) <= param_2 &&

              (param_2 < (int)(iVar2 + (uint)*pbVar1 + (uint)pbVar1[2]))))) {

            return pbVar1;

          }

        }

      }

      return (byte *)0x0;

    }

    pbVar1 = (byte *)(**(int **)(param_1 + 8) + iVar4 * 8);

    if (((((int)(ctx + (uint)pbVar1[1]) <= param_3) &&

         (param_3 < (int)(ctx + (uint)pbVar1[1] + (uint)pbVar1[3]))) &&

        ((int)(iVar2 + (uint)*pbVar1) <= param_2)) &&

       (param_2 < (int)(iVar2 + (uint)*pbVar1 + (uint)pbVar1[2]))) break;

    iVar4 = iVar4 + 1;

  }

  return pbVar1;

}





/* kbd_first_char_key @ 0x0236213C */



uint kbd_first_char_key(int *param_1)



{

  uint result;

  

  result = 0;

  while( true ) {

    if (*(ushort *)((int)param_1 + 0xe) <= result) {

      return 0;

    }

    if (*(ushort *)(param_1 + 3) + 1 == (uint)*(ushort *)(*param_1 + result * 8 + 6)) break;

    result = result + 1 & 0xffff;

  }

  return result;

}





/* rooms_cursor_step @ 0x02362A14 */



void rooms_cursor_step(int *param_1)



{

  int quotient;

  

  quotient = bios_div(param_1[1] * 8 + *param_1 * 2,10);

  param_1[1] = quotient;

  return;

}





/* repeat_get_keys @ 0x02362E48 */



uint repeat_get_keys(void)



{

  int quotient;

  uint uVar2;

  

  quotient = bios_check_button(DAT_0200a34c);

  if (quotient == 0) {

    uVar2 = repeat_get_repeated();

  }

  else {

    btn = bios_check_button(DAT_0200a34c);

    btn = btn & 0xffff;

  }

  return btn;

}





/* repeat_get_repeated @ 0x02362E70 */



undefined2 repeat_get_repeated(void)



{

  undefined2 uVar1;

  int ctx;

  

  ctx = repeat_counter_is_firing(DAT_0200a374/*0x0237C840*/);

  if (ctx == 0) {

    result = 0;

  }

  else {

    result = bios_check_timer(*(undefined2 *)(DAT_0200a374 + 10));

  }

  return result;

}





/* repeat_update @ 0x02362E98 */



void repeat_update(void)



{

  undefined2 btn;

  int iVar2;

  

  if ((*(short *)(DAT_0200a3c4/*0x0237C840*/ + 10) == 0) &&

     (iVar2 = bios_check_button(*(undefined2 *)(DAT_0200a3c4 + 8)), iVar2 != 0)) {

    btn = bios_check_button(*(undefined2 *)(DAT_0200a3c4 + 8));

    *(undefined2 *)(DAT_0200a3c4 + 10) = btn;

  }

  else {

    iVar2 = bios_check_timer(*(undefined2 *)(DAT_0200a3c4 + 10));

    if (iVar2 == 0) {

      repeat_counter_reset(DAT_0200a3c4);

      *(undefined2 *)(DAT_0200a3c4 + 10) = 0;

    }

    else {

      repeat_counter_step(DAT_0200a3c4);

    }

  }

  return;

}





/* repeat_set_keys @ 0x02362EE8 */



void repeat_set_keys(undefined2 param_1)



{

  int iVar1;

  

  repeat_counter_init_default(DAT_0200a3e0/*0x0237C840*/);

  iVar1 = DAT_0200a3e0;

  *(undefined2 *)(DAT_0200a3e0 + 8) = param_1;

  *(undefined2 *)(iVar1 + 10) = 0;

  return;

}





/* repeat_counter_fired @ 0x02362F04 */



undefined2 repeat_counter_fired(int param_1)



{

  return *(undefined2 *)(param_1 + 6);

}





/* repeat_counter_is_firing @ 0x02362F08 */



undefined4 repeat_counter_is_firing(short *param_1)



{

  if ((*param_1 != param_1[1]) && (*param_1 != param_1[2])) {

    return 0;

  }

  return 1;

}





/* repeat_counter_reset @ 0x02362F20 */



void repeat_counter_reset(undefined2 *param_1)



{

  *param_1 = 0;

  param_1[3] = 0;

  return;

}





/* repeat_counter_step @ 0x02362F28 */



void repeat_counter_step(ushort *param_1)



{

  *param_1 = *param_1 + 1;

  if ((*param_1 == param_1[1]) || (*param_1 == param_1[2])) {

    param_1[3] = 1;

  }

  if (param_1[2] < *param_1) {

    *param_1 = param_1[1] + 1;

  }

  return;

}





/* repeat_counter_init @ 0x02362F50 */



void repeat_counter_init(undefined2 *param_1,short param_2,short param_3)



{

  *param_1 = 0;

  param_1[3] = 0;

  param_1[1] = param_2;

  param_1[2] = param_2 + param_3;

  return;

}





/* repeat_counter_init_default @ 0x02362F60 */



void repeat_counter_init_default(undefined2 *param_1)



{

  *param_1 = 0;

  param_1[3] = 0;

  param_1[1] = 0x28;

  param_1[2] = 0x2d;

  return;

}





/* board_update_idle @ 0x02362F70 */



void board_update_idle(int param_1)



{

  undefined4 tx;

  undefined4 ty;

  int iVar3;

  ushort *puVar4;

  

  if ((int)((uint)*(ushort *)(param_1 + 0x48) << 0x17) < 0) {

    tx = bios_get_touch_x();

    ty = bios_get_touch_y();

    iVar3 = board_in_draw_area(tx,ty);

    if (iVar3 == 0) {

      puVar4 = (ushort *)(param_1 + DAT_0200a4a0);

      if (0x3b < *puVar4) {

        return;

      }

      *puVar4 = *puVar4 + 1;

      if (*puVar4 != 0x3c) {

        return;

      }

      bios_setup_irq();

      return;

    }

  }

  *(undefined2 *)(param_1 + DAT_0200a4a0) = 0;

  return;

}





/* board_last_char @ 0x02362FC4 */



undefined2 board_last_char(int param_1)



{

  uint uVar1;

  

  param_1 = param_1 + DAT_0200a4cc * (uint)*(ushort *)(param_1 + DAT_0200a4c8);

  uVar1 = (uint)*(ushort *)(param_1 + DAT_0200a4d0);

  if (uVar1 == 0) {

    return 0;

  }

  return *(undefined2 *)(param_1 + (uVar1 - 1) * 2 + 0x56);

}





/* point_distance @ 0x02362FF4 */



undefined4 point_distance(int param_1,int param_2,int param_3,int param_4)



{

  undefined2 uVar1;

  undefined2 *puVar2;

  

  puVar2 = DAT_0200a510;

  uVar1 = *DAT_0200a510;

  *DAT_0200a510 = 0;

  *DAT_0200a514 =

       (param_3 - param_1) * (param_3 - param_1) + (param_4 - param_2) * (param_4 - param_2);

  *puVar2 = uVar1;

  do {

  } while ((*DAT_0200a518 & DAT_0200a51c) != 0);

  return *DAT_0200a520;

}





/* board_in_draw_area @ 0x02363050 */



undefined4 board_in_draw_area(int param_1,int param_2)



{

  int iVar1;

  undefined4 uVar2;

  

  if ((((param_1 < 0x18) || (0xfb < param_1)) || (param_2 < 0x12)) || (0x61 < param_2)) {

    uVar2 = 0;

  }

  else if ((param_2 < 0x22) && (iVar1 = room_own_name_width(), param_1 < iVar1 + 0x18)) {

    result = 0;

  }

  else {

    result = 1;

  }

  return result;

}





/* board_in_text_area @ 0x02363084 */



undefined4 board_in_text_area(int param_1,int param_2)



{

  int iVar1;

  undefined4 result;

  

  if ((((param_1 < 0x18) || (0xed < param_1)) || (param_2 < 0x12)) || (0x53 < param_2)) {

    result = 0;

  }

  else if ((param_2 < 0x22) && (iVar1 = room_own_name_width(), param_1 < iVar1 + 0x18)) {

    result = 0;

  }

  else {

    result = 1;

  }

  return result;

}





/* buffer_is_empty @ 0x023630B8 */



undefined4 buffer_is_empty(int *param_1,int param_2)



{

  int iVar1;

  

  iVar1 = param_2 + 3 >> 2;

  while( true ) {

    if (iVar1 == 0) {

      return 1;

    }

    if (*param_1 != 0) break;

    param_1 = param_1 + 1;

    iVar1 = iVar1 + -1;

  }

  return 0;

}





/* board_used_pages @ 0x023630D8 */



int board_used_pages(int param_1,int *param_2,int param_3)



{

  uint uVar1;

  int quotient;

  int iVar3;

  

  uVar1 = room_own_name_width();

  quotient = bios_div((uVar1 & 0xfffffff8) + 0x18,8);

  quotient = quotient * 0x20;

  if (param_3 != 0) {

    bios_memset_struct(0,param_1,quotient);

    bios_memset_struct(0,param_1 + DAT_0200a674,quotient);

  }

  *param_2 = 5;

  while ((iVar3 = buffer_is_empty(param_1,DAT_0200a678), iVar3 != 0 && (*param_2 != 0))) {

    param_1 = param_1 + DAT_0200a678;

    *param_2 = *param_2 + -1;

  }

  if (*param_2 == 0) {

    param_1 = 0;

  }

  else if (0 < *param_2) {

    while (iVar3 = buffer_is_empty(param_1 + (*param_2 + -1) * 0x800,DAT_0200a678), iVar3 != 0) {

      *param_2 = *param_2 + -1;

    }

    if ((param_3 != 0) &&

       ((iVar3 = buffer_is_empty(param_1,quotient), iVar3 == 0 ||

        (quotient = buffer_is_empty(param_1 + DAT_0200a674,quotient), quotient == 0)))) {

      *param_2 = *param_2 + 1;

      param_1 = param_1 - DAT_0200a678;

    }

  }

  return param_1;

}





/* board_drop_char @ 0x0236319C */



void board_drop_char(int param_1,undefined4 param_2,int param_3,int param_4)



{

  undefined4 uVar1;

  int quotient;

  int iVar3;

  

  uVar1 = bios_get_oam_count();

  uVar1 = bios_load_font_data(uVar1,param_2);

  quotient = bios_div(uVar1,2);

  iVar3 = board_in_text_area((param_3 - quotient) + -1,param_4 + -8);

  if (iVar3 != 0) {

    buffer_or(*(undefined4 *)(param_1 + 0x10),*(undefined4 *)(param_1 + 0x24),

                 *(undefined4 *)(param_1 + 0x44));

    board_start_message(param_1,(param_3 - quotient) + -0x19,param_4 + -0x18);

    board_add_char(param_1,param_2);

    bios_play_sfx(0x19);

  }

  return;

}





/* board_type_char @ 0x023631F8 */



void board_type_char(undefined4 param_1,uint param_2)



{

  if (0 < (int)param_2) {

    switch(param_2) {

    case 7:

      board_toggle_voiced();

      break;

    case 8:

      board_erase_char(param_1,1);

      break;

    case 9:

      board_toggle_semi_voiced();

      break;

    case 10:

      board_new_line();

      break;

    case 0xb:

      board_toggle_small();

      break;

    default:

      board_add_char(param_1,param_2 & 0xffff);

    }

  }

  return;

}





/* board_toggle_small @ 0x0236324C */



void board_toggle_small(undefined4 param_1)



{

  int iVar1;

  int iVar2;

  

  iVar1 = board_last_char();

  if ((iVar1 != 0) && (iVar2 = kbd_toggle_small(), iVar2 != iVar1)) {

    board_erase_char(param_1,0);

    board_add_char(param_1,iVar2);

  }

  return;

}





/* board_toggle_semi_voiced @ 0x0236327C */



void board_toggle_semi_voiced(undefined4 param_1)



{

  int iVar1;

  int iVar2;

  

  iVar1 = board_last_char();

  if ((iVar1 != 0) && (iVar2 = kbd_toggle_semi_voiced(), iVar2 != iVar1)) {

    board_erase_char(param_1,0);

    board_add_char(param_1,iVar2);

  }

  return;

}





/* board_toggle_voiced @ 0x023632AC */



void board_toggle_voiced(undefined4 param_1)



{

  int iVar1;

  int iVar2;

  

  iVar1 = board_last_char();

  if ((iVar1 != 0) && (iVar2 = kbd_toggle_voiced(), iVar2 != iVar1)) {

    board_erase_char(param_1,0);

    board_add_char(param_1,iVar2);

  }

  return;

}





/* board_add_char @ 0x023632DC */



void board_add_char(int param_1,undefined4 param_2)



{

  ushort uVar1;

  ushort uVar2;

  undefined4 uVar3;

  uint uVar4;

  int iVar5;

  ushort *puVar6;

  

  uVar3 = bios_get_oam_count();

  uVar2 = bios_load_font_data(uVar3,param_2);

  uVar3 = bios_get_oam_count();

  uVar4 = bios_get_gui_data_ptr(uVar3,param_2);

  if (((uint)uVar2 +

       (uint)*(ushort *)

              (param_1 + DAT_0200a874 * (uint)*(ushort *)(param_1 + DAT_0200a870) + DAT_0200a878) <

       0xe2) || (iVar5 = board_new_line(param_1), iVar5 != 0)) {

    puVar6 = (ushort *)(param_1 + DAT_0200a870);

    uVar1 = *(ushort *)(param_1 + DAT_0200a87c + DAT_0200a874 * (uint)*puVar6);

    *(ushort *)(param_1 + DAT_0200a87c + DAT_0200a874 * (uint)*puVar6) = uVar1 + 1;

    *(short *)(param_1 + DAT_0200a874 * (uint)*puVar6 + (uint)uVar1 * 2 + 0x56) = (short)param_2;

    uVar1 = *puVar6;

    uVar3 = bios_get_oam_count();

    bios_load_gui_tiles(uVar3,param_1 + 0x14,

                    (*(ushort *)(param_1 + DAT_0200a874 * (uint)uVar1 + DAT_0200a878) + 0x18) -

                    (uVar4 & 0xffff),(uint)*(ushort *)(param_1 + DAT_0200a880) + (uint)uVar1 * 0x10,

                    param_2,1);

    iVar5 = DAT_0200a874 * (uint)*(ushort *)(param_1 + DAT_0200a870);

    *(ushort *)(param_1 + DAT_0200a878 + iVar5) =

         *(short *)(param_1 + DAT_0200a878 + iVar5) + uVar2 + 1;

  }

  return;

}





/* board_new_line @ 0x023633A4 */



undefined4 board_new_line(int param_1)



{

  short sVar1;

  

  sVar1 = *(short *)(param_1 + DAT_0200a89c);

  if (sVar1 == 4) {

    return 0;

  }

  *(short *)(param_1 + DAT_0200a89c) = sVar1 + 1;

  return 1;

}





/* board_start_message @ 0x023633C0 */



void board_start_message(int param_1,undefined2 param_2,undefined2 param_3)



{

  int iVar1;

  int iVar2;

  int iVar3;

  

  bios_memset_struct(0,param_1 + 0x56,DAT_0200a8f4);

  bios_memset_struct(0,*(undefined4 *)(param_1 + 0x24),*(undefined4 *)(param_1 + 0x44));

  iVar1 = DAT_0200a8f8;

  *(undefined2 *)(param_1 + DAT_0200a8f8) = param_2;

  iVar2 = DAT_0200a8fc;

  iVar3 = 1;

  do {

    *(undefined2 *)(param_1 + iVar2 * iVar3 + iVar1) = 3;

    iVar3 = iVar3 + 1;

  } while (iVar3 < 5);

  *(undefined2 *)(param_1 + DAT_0200a900) = 0;

  *(undefined2 *)(param_1 + DAT_0200a904) = param_3;

  return;

}





/* board_erase_char @ 0x02363428 */



void board_erase_char(int param_1,int param_2)



{

  undefined2 uVar1;

  ushort uVar2;

  short sVar3;

  undefined4 uVar4;

  ushort *puVar5;

  uint uVar6;

  int iVar7;

  int iVar8;

  int iVar9;

  

  iVar9 = DAT_0200a9e0;

  iVar8 = DAT_0200a9dc;

  if ((*(ushort *)(param_1 + DAT_0200a9d8) != 0) || (*(short *)(param_1 + DAT_0200a9e0) != 0)) {

    iVar7 = DAT_0200a9dc * (uint)*(ushort *)(param_1 + DAT_0200a9d8);

    sVar3 = *(short *)(param_1 + DAT_0200a9e0 + iVar7);

    if (sVar3 != 0) {

      *(short *)(param_1 + DAT_0200a9e0 + iVar7) = sVar3 + -1;

      iVar8 = param_1 + iVar8 * (uint)*(ushort *)(param_1 + DAT_0200a9d8);

      uVar1 = *(undefined2 *)(iVar8 + (uint)*(ushort *)(iVar8 + iVar9) * 2 + 0x56);

      uVar4 = bios_get_oam_count();

      sVar3 = bios_load_font_data(uVar4,uVar1);

      iVar8 = DAT_0200a9e4;

      puVar5 = (ushort *)(param_1 + DAT_0200a9d8);

      iVar9 = DAT_0200a9dc * (uint)*puVar5;

      *(short *)(param_1 + DAT_0200a9e4 + iVar9) =

           *(short *)(param_1 + DAT_0200a9e4 + iVar9) - (sVar3 + 1);

      uVar6 = (uint)*puVar5;

      iVar9 = *(ushort *)(param_1 + DAT_0200a9dc * uVar6 + iVar8) + 0x18;

      iVar7 = uVar6 * 0x10;

      uVar4 = bios_get_oam_count();

      iVar8 = bios_load_font_data(uVar4,uVar1);

      bios_load_ext_pal(param_1 + 0x14,iVar9,(uint)*(ushort *)(param_1 + DAT_0200a9e8) + iVar7,

                      iVar9 + iVar8,(uint)*(ushort *)(param_1 + DAT_0200a9e8) + iVar7 + 0x10,0);

    }

    if (param_2 != 0) {

      uVar2 = *(ushort *)(param_1 + DAT_0200a9d8);

      if ((*(short *)(param_1 + DAT_0200a9dc * (uint)uVar2 + DAT_0200a9e0) == 0) && (uVar2 != 0)) {

        *(ushort *)(param_1 + DAT_0200a9d8) = uVar2 - 1;

      }

    }

  }

  return;

}





/* board_cycle_kana @ 0x0236350C */



void board_cycle_kana(undefined4 param_1)



{

  int iVar1;

  int kbd_state;

  undefined4 uVar3;

  

  iVar1 = board_last_char();

  kbd_state = kbd_get_page();

  if ((kbd_state == 1) && (iVar1 != 0)) {

    board_erase_char(param_1,0);

    uVar3 = kbd_next_kana_form(iVar1);

    board_add_char(param_1,uVar3);

  }

  return;

}





/* buffer_or @ 0x02363544 */



void buffer_or(uint *param_1,uint *param_2,int param_3)



{

  uint uVar1;

  uint *puVar2;

  int i;

  

  puVar2 = param_1;

  for (i = 0; i < param_3 >> 2; i = i + 1) {

    uVar1 = *param_2;

    param_2 = param_2 + 1;

    *puVar2 = *puVar2 | uVar1;

    puVar2 = puVar2 + 1;

  }

  bios_dma_flush2(param_1,param_3);

  return;

}





/* board_init_screen @ 0x0236357C */



void board_init_screen(void)



{

  int ctx;

  int i;

  int j;

  

  ctx = DAT_0200aa9c/*0x0237C84C*/;

  j = 0;

  do {

    i = 0;

    do {

      *(short *)(ctx + j * 0x40 + i * 2) = (short)i + (short)j * 0x20;

      i = i + 1;

    } while (i < 0x20);

    j = j + 1;

  } while (j < 10);

  bios_dma_flush(DAT_0200aa9c,DAT_0200aaa0);

  bios_clear_oam_sub(DAT_0200aa9c,0,DAT_0200aaa0);

  return;

}





/* board_brush_dot @ 0x02363848 */



void board_brush_dot(int param_1,int param_2,int param_3)



{

  uint uVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  int i;

  undefined4 local_24;

  

  local_24 = 0;

  iVar4 = 1;

  uVar1 = ((uint)*(ushort *)(param_1 + 0x48) << 0x18) >> 0x1c;

  if (uVar1 == 2) {

    local_24 = 1;

    iVar4 = 2;

  }

  else if (uVar1 == 3) {

    iVar4 = 4;

  }

  if ((*(ushort *)(param_1 + 0x48) & 0xf) == 0) {

    board_plot(*(undefined4 *)(param_1 + 0x10),param_2,param_3,local_24);

  }

  else if ((*(ushort *)(param_1 + 0x48) & 0xf) == 1) {

    quotient = bios_div(iVar4,2);

    for (i = 0; i < iVar4; i = i + 1) {

      for (i = 0; i < iVar4; i = i + 1) {

        board_plot(*(undefined4 *)(param_1 + 0x10),i + (param_2 - iVar2),

                         i + (param_3 - iVar2),local_24);

      }

    }

  }

  return;

}





/* board_plot @ 0x02363984 */



void board_plot(int param_1,uint param_2,int param_3,uint param_4)



{

  int iVar1;

  int iVar2;

  uint uVar3;

  

  if (((((param_3 + -0x10 < 0) || (0xf < param_3 + -0x10)) || ((int)param_2 < 0x18)) ||

      (iVar1 = room_own_name_width(), iVar1 + 0x18 <= (int)param_2)) &&

     (((uVar3 = param_3 - 0x10, -1 < (int)uVar3 && ((int)uVar3 < 0x50)) &&

      ((0x17 < (int)param_2 && ((int)param_2 < 0xfc)))))) {

    param_1 = param_1 + (((int)param_2 >> 3) * 0x10 + ((int)uVar3 >> 3) * 0x200) * 2;

    iVar2 = (((int)param_2 >> 2 & 1U) + (uVar3 & 7) * 2) * 2;

    iVar1 = (param_2 & 3) << 2;

    *(ushort *)(param_1 + iVar2) =

         *(ushort *)(param_1 + iVar2) & ~(ushort)(0xf << result) | (ushort)((param_4 & 0xf) << result)

    ;

  }

  return;

}





/* room_own_name_width @ 0x02366C8C */



int room_own_name_width(void)



{

  int result;

  

  if (*(byte *)(DAT_0200e190/*0x02380924*/ + 0xc) < 0x33) {

    result = 0;

  }

  else {

    result = bios_div((*(byte *)(DAT_0200e190 + 0xc) - 0x32) * 2,2);

  }

  return result + 0x37;

}





/* dl_sleep @ 0x02367A74 */



void dl_sleep(void)



{

  int result;

  

  bios_write_scroll_pair(DAT_0200efec,0);

  bios_write_scroll_pair(DAT_0200eff0,0);

  result = DAT_0200eff4/*0x0238A5BC*/;

  if (*(int *)(DAT_0200eff4 + 0x70) == 0) {

    if ((((*(int *)(DAT_0200eff4 + 0x68) != 0) && (*(int *)(DAT_0200eff4 + 0x5c) == 0)) &&

        (*(int *)(DAT_0200eff4 + 0x58) == 0)) && (*(int *)(DAT_0200eff4 + 0x6c) == 0)) {

      event_queue_reset();

      iVar1 = DAT_0200eff4;

      *(undefined4 *)(DAT_0200eff4 + 0x58) = 0;

      *(undefined4 *)(iVar1 + 0x5c) = 0;

      *(undefined4 *)(iVar1 + 0x60) = 0;

      *(undefined4 *)(iVar1 + 100) = 0;

      *(undefined4 *)(ctx + 0x68) = 0;

      *(undefined4 *)(ctx + 0x50) = 0;

      *(undefined4 *)(ctx + 0x48) = 0x15;

      *(undefined4 *)(ctx + 0x4c) = 0x13;

      bios_clear_cells();

      gamelist_empty(DAT_0200eff8/*0x023897D8*/);

      bios_sprite_visible(DAT_0200effc/*0x0238A63C*/);

      bios_wifi_init(0);

      if (*(int *)(DAT_0200eff4 + 0x78) == 0) {

        do {

        } while (*(int *)(DAT_0200eff4 + 0x7c) != 0);

        dl_end_child();

      }

    }

  }

  else {

    *(undefined4 *)(DAT_0200eff4 + 0x50) = 0;

    *(undefined4 *)(ctx + 0x48) = 0x15;

    *(undefined4 *)(ctx + 0x4c) = 0x13;

    bios_clear_cells();

    gamelist_empty(DAT_0200eff8);

  }

  return;

}





/* event_queue_peek @ 0x02367B20 */



undefined4 event_queue_peek(void)



{

  undefined4 uVar1;

  

  uVar1 = 0xffffffff;

  if (*DAT_0200f018/*0x0238A640*/ != 0) {

    uVar1 = *(undefined4 *)(DAT_0200f01c/*0x0238A64C*/ + DAT_0200f018[1] * 4);

  }

  return uVar1;

}





/* event_queue_dequeue @ 0x02367B40 */



undefined4 event_queue_dequeue(void)



{

  int *ctx;

  int iVar2;

  undefined4 uVar3;

  

  uVar3 = 0xffffffff;

  bios_irq_disable();

  ctx = DAT_0200f060/*0x0238A640*/;

  if (*DAT_0200f060 != 0) {

    iVar2 = DAT_0200f060[1];

    DAT_0200f060[1] = DAT_0200f060[1] + 1;

    uVar3 = *(undefined4 *)(DAT_0200f064/*0x0238A64C*/ + iVar2 * 4);

    if (3 < ctx[1]) {

      ctx[1] = 0;

    }

    *DAT_0200f060 = *DAT_0200f060 + -1;

  }

  bios_irq_enable();

  return uVar3;

}





/* queue_event @ 0x02367B88 */



undefined4 queue_event(undefined4 param_1)



{

  int *ctx;

  int iVar2;

  undefined4 uVar3;

  

  uVar3 = 0;

  bios_irq_disable();

  ctx = DAT_0200f0ac/*0x0238A640*/;

  if (*DAT_0200f0ac < 4) {

    iVar2 = DAT_0200f0ac[2];

    DAT_0200f0ac[2] = DAT_0200f0ac[2] + 1;

    *(undefined4 *)(DAT_0200f0b0/*0x0238A64C*/ + iVar2 * 4) = param_1;

    if (3 < ctx[2]) {

      ctx[2] = 0;

    }

    *DAT_0200f0ac = *DAT_0200f0ac + 1;

    uVar3 = 1;

  }

  bios_irq_enable();

  return uVar3;

}





/* event_queue_reset @ 0x02367BD4 */



void event_queue_reset(void)



{

  undefined4 *ctx;

  int iVar2;

  

  ctx = DAT_0200f0d4/*0x0238A640*/;

  i = 0;

  DAT_0200f0d4[2] = 0;

  ctx[1] = ctx[2];

  *ctx = ctx[1];

  do {

    ctx[i + 3] = 0xffffffff;

    i = i + 1;

  } while (i < 4);

  return;

}





/* gamelist_choose @ 0x02367BF8 */



undefined4 gamelist_choose(int param_1)



{

  int trans_done;

  int i;

  undefined4 ty;

  undefined4 result;

  

  result = 0;

  if (*(int *)(param_1 + DAT_0200f160) == 0) {

    trans_done = bios_check_transition(0);

    if (trans_done == 0) {

      trans_done = *(int *)(param_1 + DAT_0200f164);

      while( true ) {

        if (*(int *)(param_1 + DAT_0200f164) + 3 <= iVar1) {

          return 0;

        }

        if (*(int *)(param_1 + DAT_0200f17c) <= iVar1) break;

        *(ushort *)(*(int *)(param_1 + DAT_0200f168) + 2) =

             *(ushort *)(*(int *)(param_1 + DAT_0200f168) + 2) & (ushort)DAT_0200f16c |

             (ushort)((uint)(((iVar1 - *(int *)(param_1 + DAT_0200f164)) * 0x20 + 0x30) * 0x10000)

                     >> 0x10) & (ushort)DAT_0200f170;

        touch_state = bios_get_touch_state();

        if (touch_state == 1) {

          result = bios_get_touch_x();

          ty = bios_get_touch_y();

          touch_state = bios_touch_hit_test(DAT_0200f174/*0x023A490C*/,result,ty);

          if (touch_state == 0) {

            *(int *)(param_1 + DAT_0200f178) = iVar1;

            return 1;

          }

        }

        iVar1 = iVar1 + 1;

      }

      return 0;

    }

    result = 1;

  }

  return result;

}





/* gamelist_selected_game @ 0x02367CA0 */



undefined4 gamelist_selected_game(int param_1)



{

  int iVar1;

  undefined4 uVar2;

  

  uVar2 = 0xffffffff;

  iVar1 = gamelist_node_at(param_1,*(undefined4 *)(param_1 + DAT_0200f19c));

  if (iVar1 != 0) {

    uVar2 = *(undefined4 *)(iVar1 + 0x1c);

  }

  return uVar2;

}





/* gamelist_draw @ 0x02367CC0 */



void gamelist_draw(int param_1)



{

  undefined4 uVar1;

  int iVar2;

  undefined4 uVar3;

  uint *puVar4;

  undefined4 *puVar5;

  uint uVar6;

  int iVar7;

  undefined4 local_24;

  uint local_1c;

  ushort local_18;

  

  vram_handle = bios_get_resource();

  iVar2 = gamelist_node_at(param_1,*(undefined4 *)(param_1 + DAT_0200f2f0));

  if (iVar2 != 0) {

    bios_draw_tile_row(uVar1,DAT_0200f2f8/*0x023C0ED8*/,DAT_0200f2fc/*0x023A4F24*/,7,0,*(undefined4 *)(param_1 + DAT_0200f2f4));

  }

  uVar3 = bios_get_scroll_anim(param_1 + DAT_0200f300,1);

  bios_draw_animated(uVar1,DAT_0200f2f8,DAT_0200f2fc,2,0,*(undefined4 *)(param_1 + DAT_0200f304),uVar3)

  ;

  uVar3 = bios_get_scroll_anim(param_1 + DAT_0200f300,2);

  bios_draw_animated(uVar1,DAT_0200f2f8,DAT_0200f2fc,1,0,*(undefined4 *)(param_1 + DAT_0200f308),uVar3)

  ;

  for (puVar5 = *(undefined4 **)(param_1 + DAT_0200f30c); puVar5 != (undefined4 *)0x0;

      puVar5 = (undefined4 *)*puVar5) {

    iVar2 = (int)puVar5[6] >> 0xc;

    puVar4 = (uint *)puVar5[2];

    if (puVar4 != (uint *)0x0) {

      uVar6 = (uint)(puVar5[10] != 0);

      local_1c = iVar2 + 0x30U & 0xff | uVar6 << 10 | DAT_0200f310;

      local_18 = (ushort)(puVar4[1] << 0xc) | (ushort)(*puVar4 >> 7);

      vram_handle = bios_get_resource();

      bios_set_sprite_priority(uVar3,&local_1c,0);

      switch(*(undefined2 *)(puVar5[3] + DAT_0200f314)) {

      case 0:

        local_24 = 3;

        break;

      case 1:

        local_24 = 4;

        break;

      case 2:

        local_24 = 5;

        break;

      case 3:

        local_24 = 6;

      }

      bios_draw_text(uVar1,DAT_0200f2f8,DAT_0200f2fc,local_24,0,iVar2,uVar6);

      if (puVar5[2] != 0) {

        i = 0;

        do {

          bios_set_oam_pos(puVar5[2] + DAT_0200f318 + i * 0x2c,0,iVar2,0,uVar6);

          i = i + 1;

        } while (i < 3);

      }

      bios_draw_text(uVar1,DAT_0200f2f8,DAT_0200f2fc,0,0,iVar2,uVar6);

    }

  }

  return;

}





/* gamelist_update @ 0x02367E3C */



void gamelist_update(int param_1,undefined4 param_2)



{

  int iVar1;

  

  iVar1 = *(int *)(param_1 + DAT_0200f358);

  if (iVar1 == 0) {

    gamelist_idle();

  }

  else if (iVar1 == 1) {

    gamelist_scroll_step();

  }

  else if (iVar1 == 2) {

    gamelist_remove_step();

  }

  gamelist_update_players(param_1,param_2);

  return;

}





/* gamelist_move_cursor @ 0x02367E7C */



void gamelist_move_cursor(int param_1)



{

  undefined4 uVar1;

  

  gamelist_arrows_step(param_1 + DAT_0200f388,*(undefined4 *)(param_1 + DAT_0200f38c),

               *(undefined4 *)(param_1 + DAT_0200f390));

  uVar1 = gamelist_node_at(param_1,*(undefined4 *)(param_1 + DAT_0200f394));

  gamelist_cursor_step(uVar1,param_1 + DAT_0200f398);

  return;

}





/* gamelist_unlink @ 0x02367EBC */



void gamelist_unlink(int param_1,int *param_2,int *param_3)



{

  if (((int *)*param_2 == param_3) && ((int *)param_2[1] == param_3)) {

    param_2[1] = 0;

    *param_2 = param_2[1];

  }

  else if ((int *)*param_2 == param_3) {

    *(undefined4 *)(*param_3 + 4) = 0;

    *param_2 = *param_3;

  }

  else if ((int *)param_2[1] == param_3) {

    *(undefined4 *)param_3[1] = 0;

    param_2[1] = param_3[1];

  }

  else {

    *(int *)param_3[1] = *param_3;

    *(int *)(*param_3 + 4) = param_3[1];

  }

  *(int *)(param_1 + DAT_0200f3f4) = *(int *)(param_1 + DAT_0200f3f4) + -1;

  return;

}





/* gamelist_append @ 0x02367F18 */



void gamelist_append(int param_1,int *param_2,int param_3)



{

  gamelist_clear_node(param_3);

  if (*param_2 == 0) {

    param_2[1] = param_3;

    *param_2 = param_2[1];

  }

  else {

    *(int *)param_2[1] = param_3;

    *(int *)(param_3 + 4) = param_2[1];

    param_2[1] = param_3;

  }

  *(int *)(param_1 + DAT_0200f430) = *(int *)(param_1 + DAT_0200f430) + 1;

  return;

}





/* gamelist_clear_node @ 0x02367F54 */



void gamelist_clear_node(int param_1)



{

  bios_memset_struct(0,param_1,0x2c);

  *(undefined4 *)(param_1 + 0x10) = DAT_0200f458;

  *(undefined4 *)(param_1 + 0x18) = *(undefined4 *)(param_1 + 0x10);

  return;

}





/* gamelist_remove_all @ 0x02367F7C */



void gamelist_remove_all(int param_1)



{

  undefined4 *puVar1;

  

  *DAT_0200f480/*REG_SUB_BLDALPHA*/ = 0x10;

  for (puVar1 = *(undefined4 **)(param_1 + DAT_0200f484); puVar1 != (undefined4 *)0x0;

      puVar1 = (undefined4 *)*puVar1) {

    puVar1[10] = 1;

  }

  *(undefined4 *)(param_1 + DAT_0200f488) = 2;

  *(undefined4 *)(param_1 + DAT_0200f48c) = 0;

  return;

}





/* gamelist_empty @ 0x02367FB0 */



void gamelist_empty(int param_1)



{

  int i;

  int iVar2;

  int i;

  int iVar4;

  

  i = 0;

  do {

    gamelist_clear_node(param_1 + i * 0x2c);

    i = i + 1;

  } while (i < 0x10);

  i = 0;

  *(undefined4 *)(param_1 + DAT_0200f4e8) = 0;

  *(undefined4 *)(param_1 + DAT_0200f4ec) = 0;

  *(undefined4 *)(param_1 + DAT_0200f4f0) = 0;

  *(undefined4 *)(param_1 + DAT_0200f4f4) = 0;

  *(undefined4 *)(param_1 + DAT_0200f4f8) = 0;

  *(undefined4 *)(param_1 + DAT_0200f4fc) = 0;

  iVar3 = DAT_0200f504;

  iVar4 = param_1 + DAT_0200f500;

  do {

    iVar2 = iVar4 + iVar3 * i;

    *(undefined4 *)(iVar2 + 8) = 0;

    *(undefined4 *)(iVar2 + 0xc) = 0;

    i = i + 1;

  } while (i < 4);

  gamelist_reset_ui(param_1);

  return;

}





/* gamelist_init @ 0x02368028 */



void gamelist_init(int param_1)



{

  undefined4 uVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  int i;

  undefined4 local_20;

  

  sprite_sys = bios_get_sprite_sys();

  bios_memset_struct(0,param_1,DAT_0200f580);

  i = 0;

  local_20 = 0;

  do {

    iVar2 = DAT_0200f584 * i;

    iVar3 = param_1 + DAT_0200f588;

    iVar4 = local_20;

    do {

      bios_set_cell_frame(uVar1,iVar3 + iVar2 + iVar4 * 0x2c,DAT_0200f58c/*0x023A5958*/,

                      *(undefined1 *)(DAT_0200f590/*0x02373460*/ + iVar4));

      iVar4 = iVar4 + 1;

    } while (iVar4 < 3);

    iVar2 = param_1 + iVar2;

    *(int *)(iVar2 + DAT_0200f598) = i * 0x200 + DAT_0200f594;

    *(int *)(iVar2 + DAT_0200f59c) = i + 10;

    i = i + 1;

  } while (i < 4);

  gamelist_reset_ui(param_1);

  return;

}





/* gamelist_reset_ui @ 0x023680C0 */



void gamelist_reset_ui(int param_1)



{

  undefined4 ctx;

  

  gamelist_arrows_reset(param_1 + DAT_0200f5d0);

  gamelist_cursor_reset(param_1 + DAT_0200f5d4);

  bios_load_pal_set(param_1 + DAT_0200f5d8);

  ctx = bios_get_gui_resource(DAT_0200f5dc/*0x023A490C*/,0);

  *(undefined4 *)(param_1 + DAT_0200f5e0) = ctx;

  return;

}





/* gamelist_vblank @ 0x02368104 */



void gamelist_vblank(int param_1)



{

  int iVar1;

  int *piVar2;

  int i;

  

  iVar1 = DAT_0200f62c;

  i = 0;

  do {

    piVar2 = (int *)(param_1 + DAT_0200f630 + iVar1 * i);

    if ((piVar2[3] != 0) && (*piVar2 != 0)) {

      bios_copy_pal_data(piVar2 + 4,*piVar2,DAT_0200f634);

      bios_dma_copy16((int)piVar2 + DAT_0200f638,piVar2[1] << 5,0x20);

    }

    i = i + 1;

  } while (i < 4);

  return;

}





/* gamelist_remove_step @ 0x0236815C */



void gamelist_remove_step(int param_1)



{

  int iVar1;

  short quotient;

  int *piVar3;

  int *piVar4;

  

  piVar3 = (int *)(param_1 + DAT_0200f6a4);

  *piVar3 = *piVar3 + 1;

  if (*piVar3 < 0xb) {

    quotient = bios_div(*piVar3 << 4,10);

    *DAT_0200f6a8/*REG_SUB_BLDALPHA*/ = 0x10U - quotient | quotient << 8;

  }

  else {

    *piVar3 = 0;

    iVar1 = DAT_0200f6ac;

    piVar3 = (int *)*(int *)(param_1 + DAT_0200f6ac);

    while (piVar4 = piVar3, piVar4 != (int *)0x0) {

      piVar3 = (int *)*piVar4;

      if (piVar4[10] != 0) {

        if (piVar4[2] != 0) {

          *(undefined4 *)(piVar4[2] + 8) = 0;

        }

        piVar4[2] = 0;

        piVar4[9] = 0;

        piVar4[10] = 0;

        gamelist_unlink(param_1,param_1 + iVar1);

      }

    }

    *(undefined4 *)(param_1 + DAT_0200f6b0) = 0;

  }

  return;

}





/* gamelist_scroll_step @ 0x023681D4 */



void gamelist_scroll_step(int param_1)



{

  int iVar1;

  int *piVar2;

  undefined4 uVar3;

  undefined4 *puVar4;

  

  iVar1 = DAT_0200f734;

  piVar2 = (int *)(param_1 + DAT_0200f734);

  *piVar2 = *piVar2 + 1;

  if (*piVar2 < 0x11) {

    for (puVar4 = *(undefined4 **)(param_1 + DAT_0200f738); puVar4 != (undefined4 *)0x0;

        puVar4 = (undefined4 *)*puVar4) {

      if (puVar4[6] != puVar4[4]) {

        uVar3 = bios_div(*(int *)(param_1 + iVar1) * puVar4[4] +

                                (0x10 - *(int *)(param_1 + iVar1)) * puVar4[5],0x10);

        puVar4[6] = uVar3;

      }

    }

  }

  else {

    piVar2 = (int *)(param_1 + DAT_0200f73c);

    for (puVar4 = *(undefined4 **)(param_1 + DAT_0200f738); puVar4 != (undefined4 *)0x0;

        puVar4 = (undefined4 *)*puVar4) {

      if ((((int)puVar4[8] < *piVar2) || (*piVar2 + 3 <= (int)puVar4[8])) && (puVar4[2] != 0)) {

        *(undefined4 *)(puVar4[2] + 8) = 0;

        puVar4[2] = 0;

      }

    }

    bios_get_scroll_pos(0xc0);

    *(undefined4 *)(param_1 + DAT_0200f740) = 0;

  }

  return;

}





/* gamelist_idle @ 0x02368264 */



void gamelist_idle(int param_1,int *param_2)



{

  bool bVar1;

  int *piVar2;

  bool nibble;

  undefined4 *puVar4;

  int *piVar5;

  uint i;

  int iVar7;

  

  iVar7 = *param_2;

  bVar1 = false;

  i = 0;

  do {

    if (((uint)*(ushort *)(iVar7 + 2) & 1 << (i & 0xff)) != 0) {

      nibble = false;

      for (puVar4 = *(undefined4 **)(param_1 + DAT_0200f8bc); puVar4 != (undefined4 *)0x0;

          puVar4 = (undefined4 *)*puVar4) {

        if (puVar4[7] == i) {

          nibble = true;

        }

      }

      if (!nibble) {

        bios_play_sfx(0x22);

        gamelist_add_game(param_1,param_2,i);

      }

    }

    i = i + 1;

  } while ((int)i < 0x10);

  piVar2 = (int *)*(int *)(param_1 + DAT_0200f8bc);

  while (piVar5 = piVar2, piVar5 != (int *)0x0) {

    piVar2 = (int *)*piVar5;

    if (((uint)*(ushort *)(iVar7 + 2) & 1 << (piVar5[7] & 0xffU)) == 0) {

      bVar1 = true;

      piVar5[10] = 1;

    }

  }

  gamelist_number_rows(param_1);

  if (bVar1) {

    *(undefined4 *)(param_1 + DAT_0200f8c0) = 0;

    *(undefined4 *)(param_1 + DAT_0200f8c4) = 2;

  }

  else {

    bios_update_input(param_1 + DAT_0200f8c8,DAT_0200f8cc/*0x023A490C*/);

    if ((*(int *)(param_1 + DAT_0200f8d0) < 1) || (iVar7 = bios_check_select_btn(0x40), iVar7 == 0)) {

      if ((*(int *)(param_1 + DAT_0200f8d0) < *(int *)(param_1 + DAT_0200f8d4) + -1) &&

         (iVar7 = bios_check_select_btn(0x80), iVar7 != 0)) {

        bios_play_sfx(0x1d);

        *(int *)(param_1 + DAT_0200f8d0) = *(int *)(param_1 + DAT_0200f8d0) + 1;

        gamelist_keep_top(param_1);

      }

      else if (((*(int *)(param_1 + DAT_0200f8d4) - *(int *)(param_1 + DAT_0200f8d8) < 4) ||

               (*(int *)(param_1 + DAT_0200f8dc) != 0)) ||

              (iVar7 = bios_check_dpad(param_1 + DAT_0200f8c8,2), iVar7 == 0)) {

        if (((*(int *)(param_1 + DAT_0200f8d8) != 0) && (*(int *)(param_1 + DAT_0200f8e0) == 0)) &&

           (iVar7 = bios_check_dpad(param_1 + DAT_0200f8c8,1), iVar7 != 0)) {

          bios_play_sfx(0x1d);

          *(int *)(param_1 + DAT_0200f8d8) = *(int *)(param_1 + DAT_0200f8d8) + -1;

          gamelist_keep_selection(param_1);

        }

      }

      else {

        bios_play_sfx(0x1d);

        *(int *)(param_1 + DAT_0200f8d8) = *(int *)(param_1 + DAT_0200f8d8) + 1;

        gamelist_keep_selection(param_1);

      }

    }

    else {

      bios_play_sfx(0x1d);

      *(int *)(param_1 + DAT_0200f8d0) = *(int *)(param_1 + DAT_0200f8d0) + -1;

      gamelist_keep_top(param_1);

    }

    iVar7 = gamelist_place_rows(param_1);

    if (iVar7 != 0) {

      *(undefined4 *)(param_1 + DAT_0200f8c0) = 0;

      *(undefined4 *)(param_1 + DAT_0200f8c4) = 1;

    }

  }

  return;

}





/* gamelist_place_rows @ 0x02368404 */



undefined4 gamelist_place_rows(int param_1)



{

  int iVar1;

  int iVar2;

  int iVar3;

  int *piVar4;

  int iVar5;

  undefined4 result;

  undefined4 *puVar7;

  

  result = 0;

  if (*(int *)(param_1 + DAT_0200f9a0) == 0) {

    *(undefined4 *)(param_1 + DAT_0200f9a4) = 0;

  }

  iVar3 = *(int *)(param_1 + DAT_0200f9a4);

  if ((*(int *)(param_1 + DAT_0200f9a0) <= iVar3) && (0 < iVar3)) {

    *(int *)(param_1 + DAT_0200f9a4) = *(int *)(param_1 + DAT_0200f9a0) + -1;

  }

  piVar4 = (int *)(param_1 + DAT_0200f9a8);

  if ((*piVar4 != 0) && (iVar3 = *(int *)(param_1 + DAT_0200f9a0), iVar3 - *piVar4 < 3)) {

    if (iVar3 < 4) {

      *piVar4 = 0;

    }

    else {

      *piVar4 = iVar3 + -3;

    }

  }

  iVar1 = DAT_0200f9b4;

  iVar3 = DAT_0200f9b0;

  for (puVar7 = *(undefined4 **)(param_1 + DAT_0200f9ac); puVar7 != (undefined4 *)0x0;

      puVar7 = (undefined4 *)*puVar7) {

    iVar5 = *(int *)(param_1 + DAT_0200f9a8);

    iVar2 = puVar7[8];

    if (iVar2 < iVar5) {

      if (puVar7[4] != i) {

        puVar7[5] = puVar7[4];

        puVar7[4] = i;

        result = 1;

      }

    }

    else if (iVar5 + 2 < iVar2) {

      if (puVar7[4] != iVar3) {

        puVar7[5] = puVar7[4];

        puVar7[4] = iVar3;

        result = 1;

      }

    }

    else if (puVar7[4] != (iVar2 - iVar5) * 0x20000) {

      if (puVar7[2] == 0) {

        gamelist_show_row(param_1,puVar7);

      }

      puVar7[5] = puVar7[4];

      puVar7[4] = (puVar7[8] - *(int *)(param_1 + DAT_0200f9a8)) * 0x20000;

      result = 1;

    }

  }

  return result;

}





/* gamelist_add_game @ 0x023684D8 */



void gamelist_add_game(int param_1,int *param_2,int param_3)



{

  int i;

  int iVar2;

  int iVar3;

  

  iVar3 = *param_2;

  i = 0;

  while( true ) {

    if (0xf < i) {

      return;

    }

    iVar2 = param_1 + i * 0x2c;

    if (*(int *)(iVar2 + 0x24) == 0) break;

    i = i + 1;

  }

  gamelist_append(param_1,param_1 + DAT_0200f9fc,iVar2);

  *(undefined4 *)(iVar2 + 0x24) = 1;

  *(int *)(iVar2 + 0x1c) = param_3;

  *(int *)(iVar2 + 0xc) = iVar3 + 0x10 + DAT_0200fa00 * param_3;

  return;

}





/* gamelist_show_row @ 0x02368524 */



void gamelist_show_row(int param_1,int param_2)



{

  int i;

  int iVar2;

  int iVar3;

  int iVar4;

  undefined2 local_90 [11];

  undefined2 local_7a [51];

  

  i = 0;

  while( true ) {

    if (3 < i) {

      return;

    }

    iVar3 = DAT_0200fad0 * i;

    if (*(int *)(param_1 + iVar3 + DAT_0200fad4) == 0) break;

    i = i + 1;

  }

  iVar4 = *(int *)(param_2 + 0xc);

  *(int *)(param_2 + 8) = param_1 + DAT_0200fad8 + iVar3;

  bios_memcmp(iVar4 + 0x20,*(int *)(param_2 + 8) + 0x10,DAT_0200fadc);

  bios_memcmp(iVar4,*(int *)(param_2 + 8) + DAT_0200fae0,0x20);

  i = 0;

  i = 0;

  do {

    local_7a[i] = 0;

    i = i + 1;

  } while (i < 0x31);

  i = 0;

  do {

    local_90[i] = 0;

    i = i + 1;

  } while (i < 0xb);

  do {

    local_7a[iVar2] = *(undefined2 *)(iVar4 + iVar2 * 2 + DAT_0200fae4);

    iVar2 = iVar2 + 1;

  } while (iVar2 < 0x30);

  i = 0;

  do {

    local_90[i] = *(undefined2 *)(iVar4 + i * 2 + DAT_0200fae8);

    i = i + 1;

  } while (i < 10);

  bios_update_oam(param_1 + DAT_0200faec + iVar3,local_7a);

  bios_update_oam(param_1 + DAT_0200faf0 + iVar3,local_90);

  bios_update_oam(param_1 + DAT_0200faf4 + iVar3,DAT_0200faf8/*0x023739E4*/);

  *(undefined4 *)(*(int *)(param_2 + 8) + 8) = 1;

  *(undefined4 *)(*(int *)(param_2 + 8) + 0xc) = 1;

  return;

}





/* gamelist_update_players @ 0x0236861C */



void gamelist_update_players(int param_1,int *param_2)



{

  int i;

  undefined4 *puVar2;

  int iVar3;

  undefined1 auStack_20 [4];

  undefined2 local_1c;

  undefined1 auStack_1a [4];

  undefined2 local_16;

  

  i = *param_2;

  for (puVar2 = *(undefined4 **)(param_1 + DAT_0200fb58); puVar2 != (undefined4 *)0x0;

      puVar2 = (undefined4 *)*puVar2) {

    if ((puVar2[2] != 0) && (((uint)*(ushort *)(i + 2) & 1 << (puVar2[7] & 0xff)) != 0)) {

      iVar3 = puVar2[3];

      bios_format_time_str(auStack_20,*(undefined1 *)(iVar3 + DAT_0200fb5c));

      bios_format_time_str(auStack_1a,*(undefined1 *)(iVar3 + DAT_0200fb60));

      local_1c = 0x2f;

      local_16 = 0;

      bios_update_oam(puVar2[2] + DAT_0200fb64,auStack_20);

    }

  }

  return;

}





/* gamelist_number_rows @ 0x02368688 */



void gamelist_number_rows(int param_1)



{

  undefined4 *puVar1;

  int i;

  

  i = 0;

  for (puVar1 = *(undefined4 **)(param_1 + DAT_0200fb7c); puVar1 != (undefined4 *)0x0;

      puVar1 = (undefined4 *)*puVar1) {

    puVar1[8] = i;

    i = i + 1;

  }

  return;

}





/* gamelist_keep_selection @ 0x023686A0 */



void gamelist_keep_selection(int param_1)



{

  int *piVar1;

  int i;

  

  piVar1 = (int *)(param_1 + DAT_0200fba4);

  i = *piVar1;

  if (2 < i - *(int *)(param_1 + DAT_0200fba0)) {

    *piVar1 = i + -1;

    return;

  }

  if (i < *(int *)(param_1 + DAT_0200fba0)) {

    *piVar1 = i + 1;

  }

  return;

}





/* gamelist_keep_top @ 0x023686C8 */



void gamelist_keep_top(int param_1)



{

  int *piVar1;

  int i;

  

  piVar1 = (int *)(param_1 + DAT_0200fbc8);

  i = *piVar1;

  if (2 < *(int *)(param_1 + DAT_0200fbcc) - iVar2) {

    *piVar1 = iVar2 + 1;

    return;

  }

  if (*(int *)(param_1 + DAT_0200fbcc) < iVar2) {

    *piVar1 = iVar2 + -1;

  }

  return;

}





/* gamelist_node_at @ 0x023686F0 */



undefined4 * gamelist_node_at(int param_1,int param_2)



{

  undefined4 *puVar1;

  

  puVar1 = *(undefined4 **)(param_1 + DAT_0200fbe8);

  while( true ) {

    if (puVar1 == (undefined4 *)0x0) {

      return (undefined4 *)0x0;

    }

    if (puVar1[8] == param_2) break;

    puVar1 = (undefined4 *)*puVar1;

  }

  return puVar1;

}





/* gamelist_cursor_step @ 0x0236870C */



void gamelist_cursor_step(int param_1,int *param_2)



{

  int iVar1;

  int iVar2;

  

  if (param_1 == 0) {

    gamelist_cursor_reset(param_2);

  }

  else {

    iVar2 = *(int *)(param_1 + 0x10) >> 0xc;

    iVar1 = *param_2;

    if (iVar1 < iVar2) {

      *param_2 = iVar1 + 8;

    }

    else if (iVar2 < iVar1) {

      *param_2 = iVar1 + -8;

    }

  }

  return;

}





/* gamelist_cursor_reset @ 0x0236873C */



void gamelist_cursor_reset(undefined4 *param_1)



{

  *param_1 = 0x80;

  return;

}





/* gamelist_arrows_step @ 0x02368744 */



void gamelist_arrows_step(int param_1,int param_2,int param_3)



{

  int i;

  int iVar2;

  int *piVar3;

  int local_18 [3];

  

  if (param_2 == 0) {

    local_18[0] = -0x30;

  }

  else {

    local_18[0] = 0;

  }

  if (param_2 + 3 < param_3) {

    local_18[1] = 0;

  }

  else {

    local_18[1] = 0x30;

  }

  i = 0;

  do {

    piVar3 = (int *)(param_1 + i * 4);

    iVar2 = *(int *)(param_1 + i * 4);

    if (iVar2 < local_18[i]) {

      *piVar3 = iVar2 + 4;

    }

    else if (local_18[i] < iVar2) {

      *piVar3 = iVar2 + -4;

    }

    i = i + 1;

  } while (i < 2);

  return;

}





/* gamelist_arrows_reset @ 0x02368794 */



void gamelist_arrows_reset(undefined4 *param_1)



{

  *param_1 = 0xffffffd0;

  param_1[1] = 0x30;

  return;

}





/* dl_change_state @ 0x023687A0 */



void dl_change_state(int *param_1)



{

  int iVar1;

  

  switch(*(undefined4 *)((int)param_1 + DAT_0200ff28)) {

  case 1:

    bios_setup_sub_disp2();

    bios_load_bg(0x2a,1);

    *(undefined4 *)((int)param_1 + DAT_0200ff2c) = 1;

    break;

  case 3:

    bios_load_cell_screen(0x4a,1);

    bios_clear_screen();

    bios_setup_sub_disp2();

    *(undefined4 *)((int)param_1 + DAT_0200ff2c) = 3;

    break;

  case 4:

    bios_wifi_init(0);

    bios_load_bg(0x23,0);

    bios_setup_sub_disp();

    *(undefined4 *)((int)param_1 + DAT_0200ff2c) = 4;

    break;

  case 5:

    iVar1 = gamelist_selected_game(param_1 + 7);

    bios_sprite_visible((int)param_1 + DAT_0200ff30);

    bios_wifi_init(*param_1 + 0x10 + DAT_0200ff34 * iVar1);

    bios_load_cell_screen(0x45,1);

    bios_setup_sub_disp();

    bios_setup_sub_disp2();

    *(undefined4 *)((int)param_1 + DAT_0200ff2c) = 5;

    break;

  case 6:

    bios_sprite_hidden(0x1f,(int)param_1 + DAT_0200ff30);

    gamelist_selected_game(param_1 + 7);

    MB_CommDownloadRequest();

    bios_clear_screen();

    bios_setup_sub_disp2();

    bios_load_bg(0x27,1);

    bios_load_cell_screen(0x3e,1);

    *(undefined4 *)((int)param_1 + DAT_0200ff38) = 1;

    *(undefined4 *)((int)param_1 + DAT_0200ff2c) = 6;

    break;

  case 7:

    event_queue_dequeue();

    *(undefined4 *)((int)param_1 + DAT_0200ff2c) = 7;

    break;

  case 8:

    ctx = acsign_decrypt_info(DAT_0200ff3c/*0x0238A660*/,DAT_0200ff40/*0x0238A674*/);

    if (ctx == 0) {

      *(undefined4 *)((int)param_1 + DAT_0200ff44) = 0;

    }

    event_queue_dequeue();

    MB_CommStartDownload();

    *(undefined4 *)((int)param_1 + DAT_0200ff2c) = 8;

    break;

  case 9:

    if ((*(int *)((int)param_1 + DAT_0200ff44) != 0) &&

       (ctx = acsign_check_digest(DAT_0200ff3c,DAT_0200ff40), ctx == 0)) {

      *(undefined4 *)((int)param_1 + DAT_0200ff44) = 0;

    }

    event_queue_dequeue();

    *(undefined4 *)((int)param_1 + DAT_0200ff2c) = 9;

    break;

  case 0xb:

    bios_sprite_visible((int)param_1 + DAT_0200ff30);

    bios_play_sfx(0x21);

    *(undefined4 *)((int)param_1 + DAT_0200ff48) = 0;

    *(undefined4 *)((int)param_1 + DAT_0200ff2c) = 0xb;

    break;

  case 0xe:

    gamelist_remove_all(param_1 + 7);

    bios_sprite_visible((int)param_1 + DAT_0200ff30);

    bios_play_sfx(0x23);

    bios_wifi_init(0);

    event_queue_dequeue();

    bios_clear_screen();

    bios_setup_main_disp();

    bios_load_cell_screen(0x47,0);

    *(undefined4 *)((int)param_1 + DAT_0200ff2c) = 0xe;

    break;

  case 0xf:

    gamelist_remove_all(param_1 + 7);

    bios_sprite_visible((int)param_1 + DAT_0200ff30);

    bios_play_sfx(0x23);

    bios_wifi_init(0);

    event_queue_dequeue();

    bios_clear_screen();

    bios_setup_main_disp();

    bios_load_cell_screen(0x47,0);

    *(undefined4 *)((int)param_1 + DAT_0200ff2c) = 0xe;

    break;

  case 0x10:

    gamelist_remove_all(param_1 + 7);

    bios_sprite_visible((int)param_1 + DAT_0200ff30);

    bios_wifi_init(0);

    event_queue_dequeue();

    bios_clear_screen();

    bios_setup_main_disp();

    bios_load_cell_screen(0x3f,0);

    *(undefined4 *)((int)param_1 + DAT_0200ff2c) = 0xe;

    break;

  case 0x11:

    bios_sprite_visible((int)param_1 + DAT_0200ff30);

    bios_load_cell_screen(0x48,1);

    bios_load_bg(0x25,0);

    bios_load_bg(0x27,1);

    bios_setup_sub_disp();

    bios_setup_sub_disp2();

    *(undefined4 *)((int)param_1 + DAT_0200ff2c) = 0x11;

    break;

  case 0x13:

    bios_load_cell_screen(0x46,1);

    bios_setup_sub_disp();

    bios_setup_sub_disp2();

    bios_load_bg(0x25,0);

    bios_load_bg(0x29,1);

    *(undefined4 *)((int)param_1 + DAT_0200ff4c) = 1;

    *(undefined4 *)((int)param_1 + DAT_0200ff2c) = 0x13;

    break;

  case 0x14:

    bios_load_cell_screen(0x48,1);

    bios_load_bg(0x25,0);

    bios_load_bg(0x27,1);

    bios_setup_sub_disp();

    bios_setup_sub_disp2();

    *(undefined4 *)((int)param_1 + DAT_0200ff2c) = 0x14;

  }

  *(undefined4 *)((int)param_1 + DAT_0200ff28) = 0xffffffff;

  return;

}





/* dl_state_power_confirm @ 0x02368A70 */



void dl_state_power_confirm(int param_1)



{

  int ctx;

  

  ctx = bios_check_touch();

  if (ctx == 0) {

    *(undefined4 *)(param_1 + DAT_0200ffac) = 0x15;

  }

  else {

    ctx = bios_check_lid_closed();

    if (ctx == 0) {

      ctx = bios_check_transition(0);

      if (ctx == 0) {

        ctx = bios_check_transition(1);

        if (ctx != 0) {

          bios_play_sfx(0x20);

          bios_touch_released();

          *(undefined4 *)(param_1 + DAT_0200ffb4) = 0x13;

        }

      }

      else {

        bios_play_sfx(0x1c);

        *(undefined4 *)(param_1 + DAT_0200ffb0) = 0;

        *(undefined4 *)(param_1 + DAT_0200ffac) = 0x12;

      }

    }

  }

  return;

}





/* dl_state_lid_closed @ 0x02368AD8 */



void dl_state_lid_closed(int param_1)



{

  int ctx;

  

  ctx = bios_check_touch();

  if (ctx == 0) {

    *(undefined4 *)(param_1 + DAT_02010010) = 0x15;

  }

  else {

    lid_closed = bios_check_lid_closed();

    if (lid_closed == 0) {

      lid_closed = bios_check_transition(0);

      if (lid_closed == 0) {

        lid_closed = bios_check_transition(1);

        if (lid_closed != 0) {

          bios_play_sfx(0x20);

          bios_touch_released();

          *(undefined4 *)(param_1 + DAT_02010014) = 0x14;

        }

      }

      else {

        bios_play_sfx(0x1a);

        bios_touch_released();

        *(undefined4 *)(param_1 + DAT_02010014) = 1;

      }

    }

  }

  return;

}





/* dl_state_power_off @ 0x02368B38 */



void dl_state_power_off(int param_1)



{

  int *piVar1;

  undefined4 quotient;

  

  piVar1 = (int *)(param_1 + DAT_02010054);

  *piVar1 = *piVar1 + 1;

  if (*piVar1 < 0x1f) {

    quotient = bios_div(*piVar1 * -0x10,0x1e);

    bios_write_scroll_pair(DAT_02010058,quotient);

    bios_write_scroll_pair(DAT_0201005c,quotient);

  }

  else {

    bios_crc16();

  }

  return;

}





/* dl_state_quit_confirm @ 0x02368B80 */



void dl_state_quit_confirm(int *param_1)



{

  int touch;

  

  touch = bios_check_touch();

  if (touch == 0) {

    if (*(short *)(*param_1 + 2) == 0) {

      *(undefined4 *)((int)param_1 + DAT_020100f8) = 3;

      *(undefined4 *)((int)param_1 + DAT_020100fc) = 0x15;

    }

    else {

      *(undefined4 *)((int)param_1 + DAT_020100f8) = 4;

      *(undefined4 *)((int)param_1 + DAT_020100fc) = 0x15;

    }

  }

  else {

    touch = bios_check_lid_closed();

    if (touch == 0) {

      touch = bios_check_transition(0);

      if (trans_done == 0) {

        trans_done = bios_check_transition(1);

        if (trans_done != 0) {

          bios_sprite_hidden(0x1e,(int)param_1 + DAT_02010104);

          bios_play_sfx(0x20);

          bios_load_bg(0x2a,1);

          bios_load_bg(0x23,0);

          if (*(short *)(*param_1 + 2) == 0) {

            bios_clear_screen();

          }

          bios_touch_released();

        }

      }

      else {

        bios_play_sfx(0x1c);

        *(undefined4 *)((int)param_1 + DAT_02010100) = 0;

        *(undefined4 *)((int)param_1 + DAT_020100fc) = 0x12;

      }

    }

  }

  return;

}





/* dl_state_error @ 0x02368C28 */



void dl_state_error(int param_1)



{

  int touch;

  

  touch = bios_check_touch();

  if (touch == 0) {

    if (*(int *)(param_1 + DAT_0201013c) == 2) {

      gamelist_update(param_1 + 0x1c,param_1);

    }

    else {

      *(undefined4 *)(param_1 + DAT_02010140) = 1;

      *(undefined4 *)(param_1 + DAT_02010144) = 0x15;

    }

  }

  return;

}





/* dl_state_boot @ 0x02368C68 */



void dl_state_boot(int param_1)



{

  bios_setup_dma3();

  *DAT_0201016c/*REG_SUB_DISPCNT*/ = *DAT_0201016c & DAT_02010170;

  dl_boot_downloaded();

  *(undefined4 *)(param_1 + DAT_02010174) = 1;

  return;

}





/* dl_state_boot_wait @ 0x02368C98 */



void dl_state_boot_wait(int param_1)



{

  int iVar1;

  

  iVar1 = dl_boot_brightness_step();

  if (((iVar1 != 0) && (*(int *)(param_1 + DAT_020101a4) != 0)) &&

     (iVar1 = bios_draw_number_padded(DAT_020101a8), iVar1 != 0)) {

    *(undefined4 *)(param_1 + DAT_020101ac) = 0xd;

  }

  return;

}





/* dl_state_fade_out @ 0x02368CD0 */



void dl_state_fade_out(int param_1)



{

  uint uVar1;

  int *piVar2;

  undefined4 quotient;

  

  piVar2 = (int *)(param_1 + DAT_02010238);

  *piVar2 = *piVar2 + 1;

  if (*piVar2 < 0x1f) {

    quotient = bios_div(*piVar2 << 4,0x1e);

    bios_write_scroll_pair(DAT_0201023c,quotient);

    bios_write_scroll_pair(DAT_02010240,quotient);

  }

  else {

    bios_clock_get_date();

    uVar1 = DAT_02010248;

    *DAT_02010244/*REG_DISPCNT*/ = *DAT_02010244 & DAT_02010248 | DAT_0201024c;

    *DAT_02010250/*REG_SUB_DISPCNT*/ = *DAT_02010250 & uVar1;

    bios_memset32(DAT_02010254/*0x02373464*/,0,2);

    bios_dma_copy32(DAT_02010254,0,2);

    bios_alloc_vram();

    bios_init_bg_system();

    vram = bios_alloc_vram();

    bios_setup_bg_data(vram,DAT_02010258/*0x023D3970*/);

    *(undefined4 *)(param_1 + DAT_0201025c) = 1;

    *(undefined4 *)(param_1 + DAT_02010238) = 0;

    *(undefined4 *)(param_1 + DAT_02010260) = 0xc;

  }

  return;

}





/* dl_state_wait_boot @ 0x02368D84 */



void dl_state_wait_boot(int param_1)



{

  int touch;

  

  touch = bios_check_touch();

  if (touch == 0) {

    *(undefined4 *)(param_1 + DAT_020102d0) = 0x15;

  }

  else {

    touch = bios_check_lid_closed();

    if (touch == 0) {

      touch = event_queue_peek();

      if (touch == -1) {

        if ((*(int *)(param_1 + DAT_020102d8) == 0) && (touch = bios_check_transition(1), touch != 0)) {

          dl_cancel();

        }

      }

      else if (touch == 6) {

        bios_touch_released();

        *(undefined4 *)(param_1 + DAT_020102d4) = 0x10;

      }

      else if (touch == 9) {

        bios_touch_released();

        *(undefined4 *)(param_1 + DAT_020102d4) = 0xb;

      }

      else {

        event_queue_dequeue();

      }

    }

  }

  return;

}





/* dl_boot_brightness_step @ 0x023692DC */



undefined4 dl_boot_brightness_step(int param_1)



{

  int *piVar1;

  int iVar2;

  undefined4 quotient;

  undefined4 result;

  

  result = 0;

  piVar1 = (int *)(param_1 + DAT_02010834);

  *piVar1 = *piVar1 + 1;

  iVar2 = *piVar1;

  if (iVar2 < 0x10) {

    iVar2 = bios_div(iVar2 << 4,0x1e);

    bios_write_scroll_pair(DAT_02010838,0x10 - iVar2);

    bios_write_scroll_pair(DAT_0201083c,0x10 - iVar2);

  }

  else if (iVar2 < 0x4c) {

    bios_write_scroll_pair(DAT_02010838,0);

    bios_write_scroll_pair(DAT_0201083c,0);

  }

  else if (iVar2 < 0x5b) {

    quotient = bios_div((iVar2 + -0x4b) * 0x10,0x1e);

    bios_write_scroll_pair(DAT_02010838,quotient);

    bios_write_scroll_pair(DAT_0201083c,quotient);

  }

  else {

    result = 1;

  }

  return result;

}





/* dl_cancel @ 0x02369360 */



void dl_cancel(void)



{

  bios_play_sfx(0x20);

  dl_end_child();

  return;

}





/* dl_end_child @ 0x02369374 */



void dl_end_child(void)



{

  undefined4 uVar1;

  int iVar2;

  

  uVar1 = bios_irq_disable();

  iVar2 = MB_IsEnd();

  if (iVar2 == 0) {

    *(undefined4 *)(DAT_02010898/*0x0238A5BC*/ + 0x74) = 1;

    iVar2 = MB_End();

    if (iVar2 == 0) {

      bios_irq_enable(uVar1);

      do {

      } while (*(int *)(DAT_02010898 + 0x74) != 0);

      *(undefined4 *)(DAT_02010898 + 0x78) = 1;

      return;

    }

  }

  *(undefined4 *)(DAT_02010898 + 0x74) = 0;

  bios_irq_enable(uVar1);

  return;

}





/* dl_child_state_callback @ 0x023693BC */



void dl_child_state_callback(int param_1,undefined4 param_2)



{

  if (param_1 == 0xc) {

    queue_event(6);

    *(undefined4 *)(DAT_02010960/*0x0238A5BC*/ + 0x74) = 0;

  }

  else if (param_1 == 0x13) {

    queue_event(10);

  }

  if (*(int *)(DAT_02010960 + 0x74) == 0) {

    switch(param_1) {

    case 1:

      queue_event(0);

      *(undefined4 *)(DAT_02010960 + 0x7c) = 0;

      break;

    case 2:

      queue_event(1);

      break;

    case 3:

      queue_event(2);

      break;

    case 4:

      queue_event(7);

      break;

    case 6:

      queue_event(4);

      break;

    case 7:

      queue_event(3);

      bios_memcpy16(param_2,DAT_02010964/*0x0238A674*/,0xe4);

      break;

    case 9:

      queue_event(8);

      break;

    case 10:

      *(undefined4 *)(DAT_02010960 + 0x6c) = 1;

      break;

    case 0xb:

      queue_event(9);

      break;

    case 0xe:

      queue_event(5);

    }

  }

  return;

}





/* wm_is_error @ 0x02369488 */



undefined4 wm_is_error(void)



{

  if (0xb < *DAT_02010978/*0x0239076C*/) {

    return 1;

  }

  return 0;

}





/* wm_set_state_unless_fatal @ 0x0236949C */



void wm_set_state_unless_fatal(int param_1)



{

  if (*DAT_02010988/*0x0239076C*/ != 0xe) {

    *DAT_02010988 = param_1;

  }

  return;

}





/* wm_set_state @ 0x023694AC */



void wm_set_state(int new_substate)



{

  if (*DAT_02010998/*0x0239076C*/ < 0xc) {

    *DAT_02010998 = new_substate;

  }

  return;

}





/* wm_end_reset @ 0x023694BC */



void wm_end_reset(void)



{

  *DAT_020109a4/*0x02390768*/ = 0;

  return;

}





/* wm_reset_callback @ 0x023694C8 */



void wm_reset_callback(int param_1)



{

  int *piVar1;

  

  *DAT_02010a08/*0x02390770*/ = 0;

  wm_end_reset();

  ctx = DAT_02010a0c/*0x02390778*/;

  if (*(short *)(param_1 + 2) == 0) {

    *DAT_02010a0c = 0;

    wm_set_state(1);

    if ((*DAT_02010a10/*0x02390760*/ == 0) || (*DAT_02010a10 == 0xb)) {

      wm_end();

      return;

    }

  }

  else {

    *DAT_02010a0c = *DAT_02010a0c + 1;

    if (0x10 < *ctx) {

      wm_set_state(0xe);

      return;

    }

    wm_reset(DAT_02010a14/*0x023694C9*/,1);

  }

  return;

}





/* wm_reset @ 0x02369538 */



void wm_reset(undefined4 param_1,int param_2)



{

  int iVar1;

  

  if (*DAT_02010a5c/*0x02390768*/ == 0) {

    if (param_2 == 0) {

      iVar1 = wm_get_state();

      if (0xb < iVar1) {

        return;

      }

    }

    else {

      wm_set_state_unless_fatal(2);

    }

    iVar1 = WM_Reset(param_1);

    *DAT_02010a5c = 1;

    if (iVar1 != 2) {

      wm_set_state(0xc);

      *DAT_02010a5c = 0;

    }

  }

  return;

}





/* wm_end_callback @ 0x02369580 */



void wm_end_callback(int param_1)



{

  if (*(short *)(param_1 + 2) == 0) {

    if (*DAT_02010aa0/*0x02390760*/ == 0) {

      wm_release();

      wm_set_state(0);

      return;

    }

    if (*DAT_02010aa0 == 0xb) {

      wm_set_state(0xb);

      return;

    }

  }

  else {

    wm_set_state(0xc);

  }

  return;

}





/* wm_end @ 0x023695C4 */



undefined4 wm_end(void)



{

  int ctx;

  

  ctx = WM_End(DAT_02010ac8/*0x02369581*/);

  if (ctx != 2) {

    wm_set_state(0xc);

    return 0;

  }

  return 1;

}





/* wm_initialize_callback @ 0x023695EC */



void wm_initialize_callback(int param_1)



{

  int ctx;

  

  if (*(short *)(param_1 + 2) == 0) {

    wm_set_state(1);

    ctx = wm_get_status();

    *DAT_02010b14/*0x0239077C*/ = *(undefined2 *)(ctx + 0xe0);

    ctx = wm_get_status();

    DAT_02010b14[1] = *(undefined2 *)(iVar1 + 0xe2);

    iVar1 = wm_get_status();

    DAT_02010b14[2] = *(undefined2 *)(iVar1 + 0xe4);

    return;

  }

  wm_set_state(0);

  return;

}





/* wm_initialize @ 0x02369638 */



undefined4 wm_initialize(void)



{

  undefined4 *puVar1;

  undefined4 uVar2;

  undefined2 *base;

  int iVar4;

  

  base = DAT_02010b50/*0x02390758*/;

  uVar2 = DAT_02010b4c/*0x023695ED*/;

  ctx = DAT_02010b48/*0x0239075C*/;

  do {

    iVar4 = WM_Initialize(*ctx,uVar2,*base);

  } while (iVar4 == 4);

  if (iVar4 != 2) {

    wm_set_state(0);

    return 0;

  }

  return 1;

}





/* wm_room_member_count @ 0x02369674 */



undefined1 wm_room_member_count(int param_1)



{

  undefined1 auStack_10 [5];

  undefined1 local_b;

  

  if (param_1 != 0) {

    bios_memcpy(param_1 + 0x70,auStack_10,8);

    return local_b;

  }

  return 0;

}





/* wm_get_link_level @ 0x023696CC */



undefined4 wm_get_link_level(void)



{

  int iVar1;

  undefined4 uVar2;

  

  iVar1 = wm_get_state();

  if ((iVar1 == 0) || (iVar1 = wm_get_state(), 0xb < iVar1)) {

    return 5;

  }

  iVar1 = wm_get_state();

  if ((iVar1 != 7) && (iVar1 = wm_get_state(), iVar1 != 6)) {

    return 4;

  }

  uVar2 = WM_GetLinkLevel();

  switch(uVar2) {

  case 0:

    return 0;

  case 1:

    return 1;

  case 2:

    return 2;

  case 3:

    return 3;

  default:

    return 5;

  }

}





/* wm_get_status @ 0x02369768 */



undefined4 wm_get_status(void)



{

  bios_spi_seek(*(undefined4 *)(*DAT_02010c64/*0x0239075C*/ + 4),DAT_02010c68);

  return *(undefined4 *)(*DAT_02010c64 + 4);

}





/* wm_get_state @ 0x0236978C */



/* WARNING: Unknown calling convention -- yet parameter storage is locked */



int wm_get_state(void)



{

  return *DAT_02010c74/*0x0239076C*/;

}





/* wm_wait_idle @ 0x02369798 */



void wm_wait_idle(int param_1)



{

  int iVar1;

  uint uVar2;

  longlong lVar3;

  longlong lVar4;

  undefined8 uVar5;

  

  lVar3 = bios_wait_timer();

  while ((iVar1 = wm_get_state(), iVar1 != 1 &&

         (((param_1 == 0 || (iVar1 = wm_get_state(), iVar1 != 0)) &&

          (iVar1 = wm_get_state(), iVar1 != 0xe))))) {

    if ((param_1 == 0) && (iVar1 = wm_get_state(), iVar1 == 0)) {

      wm_set_state(0xe);

      return;

    }

    lVar4 = bios_wait_timer();

    uVar2 = (uint)(lVar4 - lVar3);

    uVar5 = bios_spi_flash_erase(uVar2 * 0x40,

                            (int)((ulonglong)(lVar4 - lVar3) >> 0x20) * 0x40 | uVar2 >> 0x1a,

                            DAT_02010d10,0);

    if (((uint)((uint)uVar5 <= DAT_02010d14) <= (uint)-(int)((ulonglong)uVar5 >> 0x20)) ||

       (iVar1 = wm_get_state(), 0xb < iVar1)) {

      *DAT_02010d18/*0x02390768*/ = 0;

      wm_reset_to_idle();

      wm_set_state(2);

      lVar3 = bios_wait_timer();

    }

  }

  return;

}





/* wm_reset_to_idle @ 0x0236983C */



void wm_reset_to_idle(void)



{

  int iVar1;

  

  iVar1 = wm_get_state();

  if (iVar1 != 0) {

    wm_reset(DAT_02010d38/*0x023694C9*/,1);

  }

  return;

}





/* wm_release @ 0x0236985C */



void wm_release(void)



{

  (*(code *)*DAT_02010d68/*0x02390764*/)(*DAT_02010d64/*0x0239075C*/);

  wm_free_mp();

  wm_free_scan();

  *DAT_02010d6c/*0x02390774*/ = 0;

  *DAT_02010d68 = 0;

  return;

}





/* wm_reset_to_stop @ 0x02369890 */



void wm_reset_to_stop(void)



{

  int iVar1;

  

  iVar1 = wm_get_state();

  if (iVar1 != 0) {

    *DAT_02010d90/*0x02390760*/ = 0xb;

    wm_reset(DAT_02010d94/*0x023694C9*/,1);

  }

  return;

}





/* wm_reset_to_end @ 0x023698B8 */



void wm_reset_to_end(void)



{

  int iVar1;

  

  iVar1 = wm_get_state();

  if (iVar1 != 0) {

    *DAT_02010db8/*0x02390760*/ = 0;

    wm_reset(DAT_02010dbc/*0x023694C9*/,1);

  }

  return;

}





/* wm_handle_pending_reset @ 0x023698E0 */



undefined4 wm_handle_pending_reset(void)



{

  int iVar1;

  

  if (*DAT_02010e10/*0x02390768*/ != 0) {

    return 1;

  }

  ctx = *DAT_02010e14/*0x02390770*/;

  if (ctx == 1) {

    wm_reset_to_idle(0);

    return 1;

  }

  if (ctx == 2) {

    wm_reset_to_end();

    return 1;

  }

  if (ctx != 3) {

    return 0;

  }

  wm_reset_to_stop();

  return 1;

}





/* wm_restart @ 0x02369938 */



void wm_restart(void)



{

  *DAT_02010e34/*0x02390760*/ = 1;

  wm_initialize();

  wm_wait_idle(0);

  return;

}





/* wm_shutdown @ 0x02369958 */



void wm_shutdown(void)



{

  int iVar1;

  

  iVar1 = wm_get_state();

  if (iVar1 != 0xb) {

    wm_stop();

    wm_wait_idle(1);

    iVar1 = wm_get_state();

    if (iVar1 != 0) {

      wm_reset_to_stop();

      do {

        iVar1 = wm_get_state();

      } while (iVar1 != 0xb);

    }

  }

  return;

}





/* wm_request_reset @ 0x02369988 */



void wm_request_reset(void)



{

  int iVar1;

  

  *DAT_02010eb0/*0x02390760*/ = 1;

  iVar1 = wm_get_state();

  if ((iVar1 != 1) &&

     ((iVar1 = wm_get_state(), iVar1 < 0xc || (iVar1 = wm_get_state(), iVar1 == 0xe)))) {

    iVar1 = wm_get_state();

    if ((iVar1 != 0) && (iVar1 = wm_get_state(), iVar1 < 0xc)) {

      *DAT_02010eb4/*0x02390770*/ = 1;

    }

    return;

  }

  wm_reset_to_idle();

  return;

}





/* wm_init @ 0x023699D8 */



undefined4 wm_init(undefined2 param_1,code *param_2,undefined4 param_3)



{

  int iVar1;

  undefined4 uVar2;

  

  bios_reset_timer();

  bios_spi_read_data();

  *DAT_02010f1c/*0x02390778*/ = 0;

  iVar1 = wm_get_state();

  if (iVar1 == 0) {

    *DAT_02010f20/*0x02390758*/ = param_1;

    *DAT_02010f24/*0x02390774*/ = param_2;

    *DAT_02010f28/*0x02390764*/ = param_3;

    *DAT_02010f2c/*0x02390760*/ = 1;

    uVar2 = (*param_2)(DAT_02010f30,0x20);

    *DAT_02010f34/*0x0239075C*/ = uVar2;

    iVar1 = wm_initialize();

    if (iVar1 != 0) {

      wm_alloc_scan(4,8);

      wm_alloc_mp();

      return 1;

    }

    wm_release();

  }

  return 0;

}





/* wm_idle_callback @ 0x02369A58 */



void wm_idle_callback(int param_1)



{

  int iVar1;

  int iVar2;

  

  iVar1 = wm_handle_pending_reset();

  if (iVar1 == 0) {

    if (*(short *)(param_1 + 2) == 0) {

      iVar1 = 0;

      wm_set_state(1);

      if ((*DAT_02010f98/*0x0239079C*/ != 0) &&

         (iVar2 = wm_parents_count(*DAT_02010f9c/*0x023907BC*/ + (uint)*DAT_02010fa0/*0x0239078C*/ * 0x10), 0 < iVar2)) {

        iVar1 = wm_connect_best_parent();

      }

      if ((*DAT_02010fa4/*0x02390794*/ != 0) && (iVar1 == 0)) {

        wm_open_room(1);

        return;

      }

    }

    else {

      wm_set_state(0xc);

    }

  }

  return;

}





/* wm_end_scan @ 0x02369AC8 */



void wm_end_scan(void)



{

  int iVar1;

  

  iVar1 = wm_is_error();

  if ((iVar1 == 0) && (iVar1 = WM_EndScan(DAT_02010fcc/*0x02369A59*/), iVar1 != 2)) {

    wm_set_state(0xc);

  }

  return;

}





/* wm_scan_callback @ 0x02369AF0 */



void wm_scan_callback(int param_1)



{

  int iVar1;

  

  iVar1 = wm_handle_pending_reset();

  if (quotient == 0) {

    if (*(short *)(param_1 + 2) == 0) {

      if ((*DAT_02011050/*0x023907B4*/ != 0) && (0 < *DAT_02011054/*0x023907B8*/)) {

        *DAT_02011050 = 0;

        bios_start_timer(DAT_02011058/*0x023907EC*/);

        quotient = bios_div(DAT_0201105c * *DAT_02011054,0x40);

        bios_set_timer_callback(DAT_02011058,quotient,quotient >> 0x1f,DAT_02011060/*0x02369EAD*/,0);

      }

      if (*(short *)(param_1 + 8) == 4) {

        wm_scan_next();

        return;

      }

      if (*(short *)(param_1 + 8) == 5) {

        wm_parent_found(param_1);

        return;

      }

    }

    else {

      wm_set_state(0xc);

    }

  }

  return;

}





/* wm_start_scan @ 0x02369B84 */



void wm_start_scan(void)



{

  int quotient;

  

  quotient = wm_is_error();

  if (iVar1 == 0) {

    wm_set_scan_param();

    ctx = WM_StartScan(DAT_02011090/*0x02369AF1*/,*DAT_02011094/*0x023907A4*/);

    if (ctx != 2) {

      wm_set_state(0xc);

    }

  }

  return;

}





/* wm_find_room_parent @ 0x02369BB8 */



short * wm_find_room_parent(int param_1)



{

  int *piVar1;

  int *piVar2;

  uint uVar3;

  byte i;

  short *psVar5;

  

  uVar3 = DAT_020110f0;

  ctx = DAT_020110ec/*0x023907BC*/;

  i = 0;

  while ((psVar5 = (short *)wm_parents_get(*ctx + param_1 * 0x10,i), piVar2 = DAT_020110ec,

         *psVar5 == 0 || ((ushort)psVar5[4] != uVar3))) {

    i = i + 1;

    if (7 < i) {

      i = 0;

      do {

        psVar5 = (short *)wm_parents_get(*piVar2 + param_1 * 0x10,i);

        if (*psVar5 != 0) {

          return psVar5;

        }

        i = i + 1;

      } while (i < 8);

      return (short *)0x0;

    }

  }

  return psVar5;

}





/* wm_accept_parent @ 0x02369C14 */



undefined4 wm_accept_parent(undefined4 param_1,int param_2)



{

  uint uVar1;

  undefined4 uVar2;

  

  if (*(short *)(*DAT_0201114c/*0x023907B0*/ + 0x44) == 0) {

    if (((*(short *)(*DAT_0201114c + 0x46) == 0) &&

        (uVar1 = wm_get_room(), *(byte *)(param_2 + 4) == uVar1)) && (*(short *)(param_2 + 6) == 4)

       ) {

      if ((code *)*DAT_02011150/*0x023907AC*/ != (code *)0x0) {

        uVar2 = (*(code *)*DAT_02011150)(param_1);

        return uVar2;

      }

      return 1;

    }

  }

  return 0;

}





/* wm_connect_best_parent @ 0x02369C74 */



undefined4 wm_connect_best_parent(void)



{

  int *piVar1;

  byte *pbVar2;

  byte bVar3;

  short *psVar4;

  short *psVar5;

  short *psVar6;

  

  pbVar2 = DAT_020111d8/*0x0239078C*/;

  ctx = DAT_020111d4/*0x023907BC*/;

  i = 0;

  psVar5 = (short *)0x0;

  do {

    psVar4 = (short *)wm_parents_get(*ctx + (uint)*pbVar2 * 0x10,i);

    psVar6 = psVar5;

    if (*psVar4 != 0) {

      if ((ushort)psVar4[4] == DAT_020111dc) break;

      if ((((ushort)psVar4[4] == DAT_020111e0) && (psVar6 = psVar4, psVar5 != (short *)0x0)) &&

         (psVar6 = psVar5, CONCAT22(psVar5[2],psVar5[3]) < CONCAT22(psVar4[2],psVar4[3]))) {

        psVar6 = psVar4;

      }

    }

    i = i + 1;

    psVar4 = psVar6;

    psVar5 = psVar6;

  } while (i < 8);

  if (psVar4 == (short *)0x0) {

    return 0;

  }

  wm_connect_parent(psVar4,1);

  return 1;

}





/* wm_join_found_host @ 0x02369D04 */



void wm_join_found_host(void)



{

  *DAT_02011200/*0x0239079C*/ = 1;

  bios_start_timer(DAT_02011204/*0x023907C0*/);

  wm_stop_scan();

  return;

}





/* wm_parent_found @ 0x02369D30 */



void wm_parent_found(int param_1)



{

  int iVar1;

  ushort local_18 [6];

  

  bios_spi_seek(*DAT_020112b8/*0x023907B0*/,0xc0);

  if (*(short *)(*DAT_020112b8 + 0x3c) != 0) {

    bios_memcpy(*DAT_020112b8 + 0x50,local_18,8);

    bios_dma_flush(local_18,8);

    iVar1 = wm_accept_parent(param_1,local_18);

    if (iVar1 != 0) {

      wm_parents_add(*DAT_020112bc/*0x023907BC*/ + (uint)*DAT_020112c0/*0x0239078C*/ * 0x10,DAT_020112c4,param_1 + 10,local_18[0],

                   *(undefined2 *)(param_1 + 0x12),*DAT_020112b8);

      if (*DAT_020112c8/*0x023907A8*/ != 0) {

        if (local_18[0] == DAT_020112cc) {

          wm_join_found_host();

        }

        else if ((local_18[0] == DAT_020112d0) && (*DAT_020112d4/*0x023907A0*/ == 0)) {

          bios_start_timer(DAT_020112d8/*0x023907C0*/);

          bios_set_timer_callback(DAT_020112d8,DAT_020112dc,0,DAT_020112e0/*0x02369D29*/,0);

          *DAT_020112d4 = 1;

        }

      }

    }

  }

  wm_scan_next();

  return;

}





/* wm_set_scan_param @ 0x02369E04 */



void wm_set_scan_param(void)



{

  undefined2 uVar1;

  int *ctx;

  

  ctx = DAT_02011310/*0x023907A4*/;

  *(undefined4 *)*DAT_02011310 = *DAT_0201130c/*0x023907B0*/;

  *(undefined2 *)(*piVar2 + 4) = *DAT_02011314/*0x02390790*/;

  *(undefined2 *)(*piVar2 + 6) = 0x14;

  uVar1 = (undefined2)DAT_02011318;

  *(undefined2 *)(*piVar2 + 8) = uVar1;

  *(undefined2 *)(*piVar2 + 10) = uVar1;

  *(undefined2 *)(*piVar2 + 0xc) = uVar1;

  return;

}





/* wm_stop_scan @ 0x02369E3C */



undefined4 wm_stop_scan(void)



{

  *DAT_02011334/*0x02390798*/ = 1;

  bios_start_timer(DAT_02011338/*0x023907EC*/);

  return 1;

}





/* wm_scan_next @ 0x02369E5C */



undefined4 wm_scan_next(void)



{

  if (*DAT_02011380/*0x02390798*/ == 0) {

    wm_start_scan();

    return 1;

  }

  if (*DAT_02011380 == 1) {

    wm_parents_cancel_timeouts(*DAT_02011384/*0x023907BC*/ + (uint)*DAT_02011388/*0x0239078C*/ * 0x10);

    wm_end_scan();

    return 1;

  }

  return 0;

}





/* wm_scan_alarm @ 0x02369EAC */



void wm_scan_alarm(void)



{

  if (*DAT_020113a4/*0x023907A0*/ == 0) {

    wm_stop_scan();

  }

  return;

}





/* wm_start_search @ 0x02369EC8 */



undefined4 wm_start_search(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)



{

  int iVar1;

  

  wm_wait_idle(0);

  iVar1 = wm_get_state();

  if (iVar1 == 1) {

    wm_select_room(param_1);

    wm_set_state(3);

    if (param_2 == 0) {

      wm_parents_restart_timeouts(*DAT_02011434/*0x023907BC*/ + (uint)*DAT_02011438/*0x0239078C*/ * 0x10,DAT_0201143c);

      wm_set_parent_filter(0);

    }

    else {

      wm_parents_clear(*DAT_02011434 + (uint)*DAT_02011438 * 0x10);

    }

    *DAT_02011440/*0x02390798*/ = 0;

    *DAT_02011444/*0x023907A8*/ = param_2;

    *DAT_02011448/*0x023907A0*/ = 0;

    bios_start_timer(DAT_0201144c/*0x023907C0*/);

    *DAT_02011450/*0x0239079C*/ = 0;

    *DAT_02011454/*0x02390794*/ = param_3;

    *DAT_02011458/*0x023907B4*/ = 1;

    *DAT_0201145c/*0x023907B8*/ = param_4;

    wm_start_scan();

  }

  return 1;

}





/* wm_get_room @ 0x02369F80 */



undefined1 wm_get_room(void)



{

  return *DAT_02011468/*0x0239078C*/;

}





/* wm_select_room @ 0x02369F8C */



void wm_select_room(int param_1)



{

  int iVar1;

  uint uVar2;

  uint i;

  uint uVar4;

  

  iVar1 = wm_get_state();

  if ((iVar1 == 0) || (iVar1 = wm_get_state(), iVar1 == 1)) {

    uVar2 = WM_GetAllowedChannel();

    if (uVar2 != 0) {

      i = 0;

      *DAT_020114dc/*0x0239078C*/ = (char)param_1;

      if (2 < param_1) {

        param_1 = param_1 + 1;

      }

      do {

        for (; (uVar2 & 1 << i) == 0; i = i + 1 & 0xf) {

        }

        uVar4 = i + 1;

        i = uVar4 & 0xf;

        param_1 = param_1 + -1;

      } while (-1 < param_1);

      wm_set_channel(uVar4);

      wm_set_parent_channel(uVar4);

      return;

    }

    wm_set_state(0xe);

  }

  return;

}





/* wm_set_channel @ 0x0236A000 */



void wm_set_channel(undefined2 param_1)



{

  int iVar1;

  

  iVar1 = wm_get_state();

  if ((iVar1 == 0) || (iVar1 = wm_get_state(), iVar1 == 1)) {

    *DAT_02011500/*0x02390790*/ = param_1;

  }

  return;

}





/* wm_set_parent_filter @ 0x0236A024 */



void wm_set_parent_filter(undefined4 param_1)



{

  bios_irq_disable();

  *DAT_0201151c/*0x023907AC*/ = param_1;

  bios_irq_enable();

  return;

}





/* wm_free_scan @ 0x0236A040 */



void wm_free_scan(void)



{

  byte *pbVar1;

  int *ctx;

  uint i;

  

  ctx = DAT_0201159c/*0x023907BC*/;

  pbVar1 = DAT_02011598/*0x02390784*/;

  if (*DAT_02011594/*0x02390764*/ != 0) {

    i = 0;

    if (*DAT_02011598 != 0) {

      do {

        wm_parents_free(*piVar2 + i * 0x10);

        i = i + 1 & 0xff;

      } while (i < *pbVar1);

    }

    (*(code *)*DAT_02011594)(*DAT_0201159c);

    (*(code *)*DAT_02011594)(*DAT_020115a0/*0x023907A4*/);

    (*(code *)*DAT_02011594)(*DAT_020115a4/*0x023907B0*/);

  }

  *DAT_020115a8/*0x023907AC*/ = 0;

  *DAT_020115ac/*0x023907A8*/ = 0;

  *DAT_020115b0/*0x023907A0*/ = 0;

  bios_start_timer(DAT_020115b4/*0x023907C0*/);

  *DAT_020115b8/*0x02390794*/ = 0;

  *DAT_020115bc/*0x023907B4*/ = 0;

  bios_start_timer(DAT_020115c0/*0x023907EC*/);

  return;

}





/* wm_alloc_scan @ 0x0236A0E4 */



void wm_alloc_scan(byte param_1,undefined1 param_2)



{

  undefined1 *puVar1;

  byte *pbVar2;

  int *piVar3;

  undefined4 uVar4;

  int iVar5;

  uint i;

  

  *DAT_02011648/*0x02390788*/ = param_2;

  *DAT_0201164c/*0x02390784*/ = param_1;

  *DAT_02011650/*0x02390790*/ = 8;

  *DAT_02011654/*0x0239078C*/ = 0;

  if ((code *)*DAT_02011658/*0x02390774*/ != (code *)0x0) {

    uVar4 = (*(code *)*DAT_02011658)(0x20,0x20);

    *DAT_0201165c/*0x023907A4*/ = uVar4;

    uVar4 = (*(code *)*DAT_02011658)(0xc0,0x20);

    *DAT_02011660/*0x023907B0*/ = uVar4;

    iVar5 = (*(code *)*DAT_02011658)((uint)*DAT_0201164c << 4,4);

    ctx = DAT_02011664/*0x023907BC*/;

    *DAT_02011664 = iVar5;

    pbVar2 = DAT_0201164c;

    puVar1 = DAT_02011648;

    i = 0;

    if (*DAT_0201164c != 0) {

      do {

        wm_parents_init(*ctx + i * 0x10,i,*puVar1);

        i = i + 1 & 0xff;

      } while (i < *pbVar2);

    }

    bios_spi_read(DAT_02011668/*0x023907C0*/);

    bios_spi_read(DAT_0201166c/*0x023907EC*/);

  }

  return;

}





/* wm_rejoin_callback @ 0x0236A190 */



void wm_rejoin_callback(int param_1)



{

  undefined4 uVar1;

  

  wm_end_reset();

  if (*(short *)(param_1 + 2) == 0) {

    wm_set_state(1);

    if (*DAT_020116c8/*0x0239086C*/ != 0) {

      bios_start_timer(DAT_020116cc/*0x023908B0*/);

      bios_set_timer_callback(DAT_020116cc,DAT_020116d0,0,DAT_020116d4/*0x0236AD0D*/,0);

    }

    uVar1 = wm_get_room();

    wm_start_search(uVar1,1,1,DAT_020116d8);

    return;

  }

  wm_set_state(0xc);

  return;

}





/* wm_reform_callback @ 0x0236A1FC */



void wm_reform_callback(int param_1)



{

  int iVar1;

  undefined4 uVar2;

  int extraout_r1;

  

  wm_end_reset();

  if (*(short *)(param_1 + 2) != 0) {

    wm_set_state(0xc);

    return;

  }

  wm_set_state(1);

  if (*DAT_0201177c/*0x0239086C*/ != 0) {

    iVar1 = wm_get_mac_rank();

    wm_set_parent_filter(DAT_02011780/*0x0236AD7D*/);

    uVar2 = wm_get_room();

    wm_start_search(uVar2,1,1,DAT_02011784 * iVar1);

    bios_start_timer(DAT_02011788/*0x023908B0*/);

    bios_set_timer_callback(DAT_02011788,DAT_0201178c,0,DAT_02011790/*0x0236AD0D*/,0);

    return;

  }

  *DAT_02011794/*0x0239084C*/ = DAT_02011798 * *DAT_02011794 + DAT_0201179c;

  uVar2 = wm_get_room();

  bios_mod(*DAT_02011794,200);

  wm_start_search(uVar2,1,1,extraout_r1 * 2 + DAT_020117a0);

  return;

}





/* wm_get_mac_rank @ 0x0236A2C4 */



int wm_get_mac_rank(void)



{

  int iVar1;

  int ctx;

  int iVar3;

  

  iVar1 = 1;

  iVar3 = 0;

  ctx = DAT_020117ec/*0x0239093C*/;

  do {

    if (CONCAT22(*(undefined2 *)(DAT_020117e4/*0x0239093E*/ + (uint)*DAT_020117e0/*0x02390824*/ * 6),

                 *(undefined2 *)(DAT_020117e8/*0x02390940*/ + (uint)*DAT_020117e0 * 6)) <

        CONCAT22(*(undefined2 *)(iVar2 + 2),*(undefined2 *)(iVar2 + 4))) {

      iVar1 = iVar1 + 1;

    }

    iVar2 = iVar2 + 6;

    iVar3 = iVar3 + 1;

  } while (iVar3 < 0x10);

  return iVar1;

}





/* wm_end_mp_callback @ 0x0236A310 */



void wm_end_mp_callback(int param_1)



{

  int iVar1;

  

  iVar1 = wm_handle_pending_reset();

  if (iVar1 == 0) {

    if (*(short *)(param_1 + 2) == 0) {

      if (*DAT_0201183c/*0x0239085C*/ != 0) {

        if (*DAT_02011840/*0x02390824*/ == 0) {

          wm_end_parent();

          return;

        }

        if (*DAT_02011840 != 0) {

          wm_disconnect(0);

          return;

        }

      }

    }

    else {

      wm_set_state(0xc);

    }

  }

  return;

}





/* wm_end_mp @ 0x0236A364 */



void wm_end_mp(void)



{

  int iVar1;

  

  iVar1 = wm_is_error();

  if ((iVar1 == 0) && (iVar1 = WM_EndMP(DAT_02011868/*0x0236A311*/), iVar1 != 2)) {

    wm_set_state(0xc);

  }

  return;

}





/* wm_mp_callback @ 0x0236A38C */



void wm_mp_callback(int param_1)



{

  short sVar1;

  int iVar2;

  

  iVar2 = wm_handle_pending_reset();

  if (iVar2 == 0) {

    sVar1 = *(short *)(param_1 + 2);

    if (sVar1 == 0) {

      switch(*(undefined2 *)(param_1 + 4)) {

      case 10:

        *DAT_02011924/*0x02390838*/ = 0;

        *DAT_02011928/*0x02390840*/ = 1;

        if (*DAT_0201192c/*0x02390824*/ != 0) {

          iVar2 = wm_get_state();

          if (iVar2 == 8) {

            wm_set_state(9);

          }

          wm_send_hello();

          return;

        }

        iVar2 = wm_get_status();

        wm_set_member_mac(0,iVar2 + 0xe0);

        iVar2 = wm_get_state();

        if (iVar2 == 8) {

          wm_set_state(10);

          return;

        }

        break;

      case 0xb:

        wm_check_leaving();

        iVar2 = mp_send_idle();

        if (iVar2 != 0) {

          wm_send_close();

          return;

        }

        break;

      case 0xc:

        wm_check_leaving();

        return;

      }

    }

    else if (((sVar1 != 9) && (sVar1 != 0xd)) && (sVar1 != 0xf)) {

      wm_set_state(0xc);

    }

  }

  return;

}





/* wm_start_mp @ 0x0236A450 */



void wm_start_mp(void)



{

  int iVar1;

  

  iVar1 = wm_is_error();

  if (iVar1 == 0) {

    xfer_reset();

    mp_send_reset();

    *DAT_02011988/*0x0239083C*/ = 0;

    *DAT_0201198c/*0x02390848*/ = 0;

    iVar1 = WM_StartMPEx(DAT_02011994/*0x0236A38D*/,*DAT_02011998/*0x02390844*/,*DAT_0201199c/*0x02390820*/,*DAT_020119a0/*0x02390834*/,*DAT_02011990/*0x0239081C*/,4,4,1,

                         1,1,0);

    if (iVar1 != 2) {

      wm_set_state(0xc);

    }

  }

  return;

}





/* wm_game_info_callback @ 0x0236A4C4 */



void wm_game_info_callback(int param_1)



{

  int iVar1;

  

  iVar1 = wm_handle_pending_reset();

  if (iVar1 == 0) {

    if (*(short *)(param_1 + 2) == 0) {

      if (*DAT_020119dc/*0x02390838*/ != 0) {

        wm_start_mp();

        return;

      }

    }

    else if (*DAT_020119dc != 0) {

      wm_set_state(0xc);

    }

  }

  return;

}





/* wm_set_game_info @ 0x0236A500 */



void wm_set_game_info(void)



{

  int iVar1;

  

  iVar1 = wm_is_error();

  if (ctx == 0) {

    ctx = WM_SetGameInfo(DAT_02011a1c/*0x0236A4C5*/,*DAT_02011a20/*0x02390858*/,*DAT_02011a24/*0x02390828*/,0,0,*DAT_02011a18/*0x0239082C*/,1);

    if (ctx != 2) {

      wm_set_state(0xc);

    }

  }

  return;

}





/* wm_disconnect_callback @ 0x0236A548 */



void wm_disconnect_callback(int param_1)



{

  int ctx;

  

  ctx = wm_handle_pending_reset();

  if (ctx == 0) {

    if (*(short *)(param_1 + 2) == 0) {

      wm_set_state(1);

      *DAT_02011a60/*0x0239085C*/ = 0;

      *DAT_02011a64/*0x02390854*/ = 0;

      wm_reset_mp();

      return;

    }

    wm_set_state(0xc);

  }

  return;

}





/* wm_disconnect @ 0x0236A588 */



void wm_disconnect(undefined4 param_1)



{

  int iVar1;

  

  iVar1 = wm_is_error();

  if ((iVar1 == 0) && (iVar1 = WM_Disconnect(DAT_02011a8c/*0x0236A549*/,param_1), iVar1 != 2)) {

    wm_set_state(0xc);

  }

  return;

}





/* wm_connect_callback @ 0x0236A5B0 */



void wm_connect_callback(int param_1)



{

  short sVar1;

  int iVar2;

  

  iVar2 = wm_handle_pending_reset();

  if (iVar2 == 0) {

    sVar1 = *(short *)(param_1 + 2);

    if (((sVar1 == 0) && (*(short *)(param_1 + 8) == 9)) && (*DAT_02011b64/*0x0239085C*/ != 0)) {

      wm_request_reset();

      return;

    }

    if (sVar1 == 0) {

      switch(*(undefined2 *)(param_1 + 8)) {

      default:

        wm_set_state(0xc);

        return;

      case 6:

        wm_connect_started(param_1);

        return;

      case 7:

        wm_child_connected(param_1);

        return;

      case 8:

        wm_connect_beacon_lost(param_1);

        return;

      case 9:

        wm_child_disconnected(param_1);

        return;

      }

    }

    if (sVar1 == 1) {

      if (*DAT_02011b68/*0x02390850*/ != 0) {

        wm_reset(DAT_02011b6c/*0x0236A191*/,0);

        return;

      }

      wm_set_state(1);

      return;

    }

    if (sVar1 == 0xc) {

      wm_set_state(0xd);

      return;

    }

    wm_set_state(0xc);

  }

  return;

}





/* wm_start_connect @ 0x0236A690 */



void wm_start_connect(undefined4 param_1)



{

  int iVar1;

  

  iVar1 = wm_is_error();

  if ((iVar1 == 0) && (iVar1 = WM_StartConnect(DAT_02011b98/*0x0236A5B1*/,param_1,0), iVar1 != 2)) {

    wm_set_state(0xc);

  }

  return;

}





/* wm_leave_callback @ 0x0236A6BC */



void wm_leave_callback(short *param_1)



{

  int iVar1;

  undefined4 uVar2;

  int extraout_r1;

  

  if (*param_1 == 1) {

    wm_end_reset();

  }

  iVar1 = wm_handle_pending_reset();

  if (iVar1 == 0) {

    if (param_1[1] == 0) {

      wm_set_state(1);

      *DAT_02011c28/*0x02390824*/ = (short)DAT_02011c24;

      *DAT_02011c2c/*0x0239085C*/ = 0;

      *DAT_02011c30/*0x02390854*/ = 0;

      if (*DAT_02011c34/*0x02390864*/ != 0) {

        *DAT_02011c38/*0x0239084C*/ = DAT_02011c3c * *DAT_02011c38 + DAT_02011c40;

        uVar2 = wm_get_room();

        bios_mod(*DAT_02011c38,200);

        wm_start_search(uVar2,1,1,extraout_r1 * 2 + DAT_02011c44);

        return;

      }

      wm_reset_mp();

      return;

    }

    wm_set_state(0xc);

  }

  return;

}





/* wm_end_parent @ 0x0236A768 */



void wm_end_parent(void)



{

  int ctx;

  

  ctx = WM_EndParent(DAT_02011c64/*0x0236A6BD*/);

  if (ctx != 2) {

    wm_set_state(0xc);

  }

  return;

}





/* wm_parent_callback @ 0x0236A788 */



void wm_parent_callback(int param_1)



{

  ushort uVar1;

  int iVar2;

  

  iVar2 = wm_handle_pending_reset();

  if (iVar2 != 0) {

    wm_cancel_alone_alarm();

    return;

  }

  if (((*(short *)(param_1 + 2) != 0) || (*(short *)(param_1 + 8) != 9)) || (*DAT_02011cfc/*0x0239085C*/ == 0)) {

    if (*(short *)(param_1 + 2) == 0) {

      uVar1 = *(ushort *)(param_1 + 8);

      if (7 < uVar1) {

        if (uVar1 == 9) {

          wm_member_left(param_1);

          return;

        }

        return;

      }

      if (6 < uVar1) {

        wm_member_joined(param_1);

        return;

      }

      if (uVar1 < 3) {

        if (uVar1 == 0) {

          wm_parent_started(param_1);

          return;

        }

        if (uVar1 == 2) {

          wm_beacon_sent(param_1);

          return;

        }

        return;

      }

    }

    else {

      wm_set_state(0xc);

    }

  }

  return;

}





/* wm_start_parent @ 0x0236A820 */



void wm_start_parent(void)



{

  int iVar1;

  

  iVar1 = wm_is_error();

  if (ctx == 0) {

    *DAT_02011d28/*0x02390878*/ = 0;

    ctx = WM_StartParent(DAT_02011d2c/*0x0236A789*/);

    if (ctx != 2) {

      wm_set_state(0xc);

    }

  }

  return;

}





/* wm_parent_param_callback @ 0x0236A850 */



void wm_parent_param_callback(int param_1)



{

  if (*(short *)(param_1 + 2) == 0) {

    wm_start_parent();

    return;

  }

  wm_set_state(0xc);

  return;

}





/* wm_set_parent_param @ 0x0236A870 */



void wm_set_parent_param(void)



{

  int ctx;

  

  ctx = wm_is_error();

  if ((ctx == 0) && (ctx = WM_SetParentParameter(DAT_02011d78/*0x0236A851*/,*DAT_02011d7c/*0x02390870*/), ctx != 2)) {

    wm_set_state(0xc);

  }

  return;

}





/* wm_check_leaving @ 0x0236A8A0 */



undefined4 wm_check_leaving(void)



{

  if (*DAT_02011db4/*0x02390854*/ != 0) {

    return 1;

  }

  if (*DAT_02011db8/*0x0239085C*/ != 0) {

    *DAT_02011db4 = 1;

    wm_end_mp();

    return 1;

  }

  return 0;

}





/* wm_recv_mac_table @ 0x0236A8DC */



void wm_recv_mac_table(int param_1)



{

  int iVar1;

  undefined1 auStack_10 [8];

  

  bios_memcpy(param_1,auStack_10,8);

  bios_memcpy(param_1 + 8,DAT_02011df8/*0x0239093C*/,0x60);

  wm_dump_mac_table();

  iVar1 = wm_get_state();

  if ((iVar1 == 8) || (iVar1 = wm_get_state(), iVar1 == 9)) {

    wm_set_state(6);

  }

  return;

}





/* wm_child_port_recv @ 0x0236A91C */



void wm_child_port_recv(int param_1)



{

  short local_10 [4];

  

  if (*(short *)(param_1 + 0x10) != 0) {

    bios_memcpy(*(undefined4 *)(param_1 + 0xc),local_10,4);

    if (local_10[0] == 4) {

      wm_recv_mac_table(*(undefined4 *)(param_1 + 0xc));

    }

    else if (local_10[0] != 5) {

      return;

    }

  }

  return;

}





/* wm_child_disconnected @ 0x0236A958 */



void wm_child_disconnected(void)



{

  int iVar1;

  

  xfer_reset();

  wm_set_member_mac(0,0);

  if (*DAT_02011e6c/*0x0239085C*/ == 0) {

    iVar1 = wm_get_state();

    if (iVar1 == 6) {

      *DAT_02011e70/*0x0239086C*/ = 1;

    }

    wm_reset(DAT_02011e74/*0x0236A1FD*/,0);

  }

  return;

}





/* wm_connect_beacon_lost @ 0x0236A998 */



void wm_connect_beacon_lost(void)



{

  return;

}





/* wm_child_connected @ 0x0236A99C */



void wm_child_connected(int param_1)



{

  wm_set_state(8);

  *DAT_02011e98/*0x02390824*/ = *(undefined2 *)(param_1 + 10);

  wm_start_mp();

  return;

}





/* wm_connect_started @ 0x0236A9BC */



void wm_connect_started(void)



{

  return;

}





/* wm_recv_hello @ 0x0236A9C0 */



void wm_recv_hello(undefined4 param_1)



{

  int iVar1;

  undefined1 auStack_10 [16];

  

  bios_memcpy(param_1,auStack_10,8);

  wm_send_mac_table();

  iVar1 = wm_get_state();

  if (iVar1 == 10) {

    wm_set_state(7);

  }

  return;

}





/* wm_parent_port_recv @ 0x0236A9E4 */



void wm_parent_port_recv(int param_1)



{

  short local_10 [4];

  

  if (*(short *)(param_1 + 0x10) != 0) {

    bios_memcpy(*(undefined4 *)(param_1 + 0xc),local_10,4);

    if (((local_10[0] != 4) && (local_10[0] != 5)) && (local_10[0] == 6)) {

      wm_recv_hello(*(undefined4 *)(param_1 + 0xc));

    }

  }

  return;

}





/* wm_member_left @ 0x0236AA18 */



void wm_member_left(int param_1)



{

  ushort *puVar1;

  

  wm_set_member_mac(*(undefined2 *)(param_1 + 0x10),0);

  wm_send_mac_table();

  puVar1 = DAT_02011f3c/*0x02390818*/;

  *DAT_02011f3c = *DAT_02011f3c - 1;

  *DAT_02011f40/*0x02390868*/ = 1;

  if (*puVar1 < 2) {

    wm_set_state(2);

    if (*DAT_02011f44/*0x0239085C*/ == 0) {

      xfer_reset();

      wm_reset(DAT_02011f48/*0x0236A1FD*/,0);

    }

  }

  return;

}





/* wm_member_joined @ 0x0236AA6C */



void wm_member_joined(int param_1)



{

  int iVar1;

  

  *DAT_02011fac/*0x02390818*/ = *DAT_02011fac + 1;

  *DAT_02011fb0/*0x02390868*/ = 1;

  iVar1 = wm_get_state();

  if (iVar1 == 4) {

    wm_cancel_alone_alarm();

    wm_set_state(8);

    *DAT_02011fb4/*0x02390824*/ = 0;

    *DAT_02011fb8/*0x02390864*/ = 0;

    mp_send_reset();

    wm_clear_mac_table();

    *DAT_02011fbc/*0x02390838*/ = 1;

    wm_set_room_info(DAT_02011fc0,*DAT_02011fac & 0xff);

    wm_set_game_info();

  }

  wm_set_member_mac(*(undefined2 *)(param_1 + 0x10),param_1 + 10);

  return;

}





/* wm_beacon_sent @ 0x0236AAE4 */



void wm_beacon_sent(void)



{

  int iVar1;

  uint uVar2;

  uint ctx;

  longlong lVar4;

  undefined8 uVar5;

  

  if (*DAT_0201203c/*0x02390878*/ != 0) {

    wm_cancel_alone_alarm();

    iVar1 = wm_get_state();

    if (iVar1 == 4) {

      lVar4 = bios_wait_timer();

      ctx = (uint)(lVar4 - *DAT_02012040/*0x0239087C*/);

      uVar5 = bios_spi_flash_erase(ctx * 0x40,

                              (int)((ulonglong)(lVar4 - *DAT_02012040) >> 0x20) * 0x40 |

                              uVar3 >> 0x1a,DAT_02012044,0);

      uVar3 = (uint)((ulonglong)uVar5 >> 0x20);

      uVar2 = (int)*DAT_0201203c >> 0x1f;

      if (uVar2 <= uVar3 && (uint)((uint)uVar5 <= *DAT_0201203c) <= uVar2 - uVar3) {

        wm_set_state(2);

        wm_reset(DAT_02012048/*0x0236A6BD*/,0);

      }

    }

    if (*DAT_0201204c/*0x02390868*/ != 0) {

      wm_set_room_info(DAT_02012050,*DAT_02012054/*0x02390818*/ & 0xff);

      wm_set_game_info();

      *DAT_0201204c = 0;

    }

  }

  return;

}





/* wm_parent_started @ 0x0236AB78 */



void wm_parent_started(void)



{

  int iVar1;

  int extraout_r1;

  undefined8 uVar2;

  

  uVar2 = bios_wait_timer();

  *DAT_020120b0/*0x0239087C*/ = uVar2;

  iVar1 = DAT_020120b8 * *DAT_020120b4/*0x0239084C*/ + DAT_020120bc;

  *DAT_020120b4 = iVar1;

  bios_mod(iVar1,200);

  *DAT_020120c4/*0x02390878*/ = extraout_r1 * 5 + DAT_020120c0;

  *DAT_020120c8/*0x02390838*/ = 0;

  *DAT_020120cc/*0x02390840*/ = 0;

  if (*DAT_020120d0/*0x02390874*/ == 0) {

    *DAT_020120d0 = 1;

    bios_set_timer_callback(DAT_020120d4/*0x02390884*/,DAT_020120d8,0,DAT_020120dc/*0x0236AC29*/,0);

  }

  return;

}





/* wm_cancel_alone_alarm @ 0x0236AC00 */



void wm_cancel_alone_alarm(void)



{

  if (*DAT_02012100/*0x02390874*/ != 0) {

    bios_start_timer(DAT_02012104/*0x02390884*/);

    *DAT_02012100 = 0;

  }

  return;

}





/* wm_alone_alarm @ 0x0236AC28 */



void wm_alone_alarm(void)



{

  int iVar1;

  

  if ((*DAT_02012134/*0x02390874*/ != 0) && (iVar1 = wm_get_state(), iVar1 == 4)) {

    wm_set_state(2);

    wm_reset(DAT_02012138/*0x0236A6BD*/,0);

  }

  wm_cancel_alone_alarm();

  return;

}





/* wm_port_callback @ 0x0236AC5C */



void wm_port_callback(int param_1)



{

  int iVar1;

  

  iVar1 = wm_handle_pending_reset();

  if ((((iVar1 == 0) && (iVar1 = wm_check_leaving(), iVar1 == 0)) &&

      ((iVar1 = wm_get_state(), iVar1 == 7 || (((iVar1 == 6 || (iVar1 == 10)) || (iVar1 == 9))))))

     && (*(short *)(param_1 + 4) == 0x15)) {

    if ((*DAT_02012190/*0x02390824*/ != 0) && (*DAT_02012190 < 0x10)) {

      wm_child_port_recv(param_1);

      return;

    }

    wm_parent_port_recv(param_1);

  }

  return;

}





/* wm_clear_mac_table @ 0x0236ACB4 */



void wm_clear_mac_table(void)



{

  if (*DAT_020121cc/*0x0239086C*/ != 0) {

    bios_memset16(0,DAT_020121d0/*0x023908DC*/,0x60);

    return;

  }

  bios_memset16(0,DAT_020121d4/*0x0239093C*/,0x60);

  return;

}





/* wm_dump_mac_table @ 0x0236ACF8 */



undefined2 wm_dump_mac_table(void)



{

  undefined2 uVar1;

  undefined2 *ctx;

  int i;

  

  i = 0;

  ctx = DAT_020121e8/*0x0239093C*/;

  do {

    uVar1 = *puVar2;

    puVar2 = puVar2 + 3;

    i = i + 1;

  } while (i < 0x10);

  return uVar1;

}





/* wm_reform_alarm @ 0x0236AD0C */



void wm_reform_alarm(void)



{

  int iVar1;

  

  *DAT_02012248/*0x0239086C*/ = 0;

  wm_set_parent_filter();

  if ((*DAT_0201224c/*0x02390824*/ == 0) && (iVar1 = wm_get_state(), iVar1 == 7)) {

    bios_memcpy(DAT_02012250/*0x023908DC*/,DAT_02012254/*0x0239093C*/,0x60);

    wm_send_mac_table();

    wm_dump_mac_table();

    return;

  }

  iVar1 = wm_get_state();

  if (iVar1 != 6) {

    *DAT_0201224c = (short)DAT_02012258;

    wm_clear_mac_table();

    iVar1 = wm_get_status();

    wm_set_member_mac(0,iVar1 + 0xe0);

  }

  return;

}





/* wm_send_close @ 0x0236ADB4 */



void wm_send_close(void)



{

  undefined2 local_c;

  undefined2 local_a;

  int local_8;

  

  local_c = 5;

  local_a = 0x68;

  local_8 = DAT_020122e8 * *DAT_020122e4/*0x0239084C*/ + DAT_020122ec;

  *DAT_020122e4 = local_8;

  bios_memcpy(&local_c,*DAT_020122f0/*0x02390860*/,8);

  bios_memcpy(DAT_020122f4/*0x0239093C*/,*DAT_020122f0 + 8,0x60);

  mp_send(0xc,*DAT_020122f0,0x68,DAT_020122f8,0);

  return;

}





/* wm_table_sent @ 0x0236AE1C */



void wm_table_sent(void)



{

  *DAT_02012318/*0x0239083C*/ = 0;

  if (*DAT_0201231c/*0x02390848*/ != 0) {

    wm_send_mac_table();

  }

  return;

}





/* wm_send_mac_table @ 0x0236AE40 */



void wm_send_mac_table(void)



{

  undefined2 local_c;

  undefined2 local_a;

  int local_8;

  

  if (*DAT_02012390/*0x0239083C*/ == 0) {

    *DAT_02012390 = 1;

    *DAT_02012394/*0x02390848*/ = 0;

    local_c = 4;

    local_a = 0x68;

    local_8 = DAT_0201239c * *DAT_02012398/*0x0239084C*/ + DAT_020123a0;

    *DAT_02012398 = local_8;

    bios_memcpy(&local_c,*DAT_020123a4/*0x02390860*/,8);

    bios_memcpy(DAT_020123a8/*0x0239093C*/,*DAT_020123a4 + 8,0x60);

    mp_send(0xc,*DAT_020123a4,0x68,DAT_020123b0,DAT_020123ac/*0x0236AE1D*/);

    return;

  }

  *DAT_02012394 = 1;

  return;

}





/* wm_send_hello @ 0x0236AED4 */



void wm_send_hello(void)



{

  undefined2 local_c;

  undefined2 local_a;

  int local_8;

  

  local_c = 6;

  local_a = 0x68;

  local_8 = DAT_02012408 * *DAT_02012404/*0x0239084C*/ + DAT_0201240c;

  *DAT_02012404 = local_8;

  bios_memcpy(&local_c,*DAT_02012410/*0x02390860*/,8);

  bios_memcpy(DAT_02012414/*0x0239093C*/,*DAT_02012410 + 8,0x60);

  mp_send(0xc,*DAT_02012410,0x68,1,0);

  return;

}





/* wm_set_member_mac @ 0x0236AF38 */



void wm_set_member_mac(int param_1,short *param_2)



{

  short sVar1;

  short sVar2;

  short sVar3;

  short *psVar4;

  short *psVar5;

  short *psVar6;

  int iVar7;

  short local_18;

  short local_16;

  short local_14;

  

  psVar4 = DAT_02012584/*0x0239093C*/;

  if (param_2 == (short *)0x0) {

    local_18 = 0;

    local_16 = 0;

    local_14 = 0;

  }

  else {

    local_18 = *param_2;

    local_16 = param_2[1];

    local_14 = param_2[2];

  }

  if (*DAT_0201257c/*0x0239086C*/ == 0) {

    DAT_02012584[param_1 * 3] = local_18;

    psVar4[param_1 * 3 + 1] = local_16;

    psVar4[param_1 * 3 + 2] = local_14;

    wm_dump_mac_table();

  }

  else {

    if (param_2 == (short *)0x0) {

      i = 0;

      psVar5 = (short *)(DAT_02012580/*0x023908DC*/ + param_1 * 6);

      psVar6 = DAT_02012584;

      while (((*psVar6 != *psVar5 || (psVar6[1] != psVar5[1])) || (psVar6[2] != psVar5[2]))) {

        psVar6 = psVar6 + 3;

        i = i + 1;

        if (0xf < i) {

LAB_02012544:

          *psVar5 = local_18;

          psVar5[1] = local_16;

          psVar5[2] = local_14;

          return;

        }

      }

      DAT_02012584[i * 3] = local_18;

      psVar4[i * 3 + 1] = local_16;

      psVar4[i * 3 + 2] = local_14;

      goto LAB_02012544;

    }

    i = DAT_02012580 + param_1 * 6;

    *(short *)(DAT_02012580 + param_1 * 6) = local_18;

    *(short *)(i + 2) = local_16;

    *(short *)(i + 4) = local_14;

    psVar4 = DAT_02012584;

    i = 0;

    psVar6 = DAT_02012584;

    while (((local_18 != *psVar6 || (local_16 != psVar6[1])) || (local_14 != psVar6[2]))) {

      psVar6 = psVar6 + 3;

      i = i + 1;

      if (0xf < i) {

        i = 0;

        psVar6 = DAT_02012584;

        while (((*psVar6 != 0 || (psVar6[1] != 0)) || (psVar6[2] != 0))) {

          psVar6 = psVar6 + 3;

          i = i + 1;

          if (0xf < i) {

            return;

          }

        }

        DAT_02012584[i * 3] = local_18;

        psVar4[i * 3 + 1] = local_16;

        psVar4[i * 3 + 2] = local_14;

        return;

      }

    }

    if (param_1 == 0) {

      sVar3 = DAT_02012584[i * 3];

      sVar1 = DAT_02012584[i * 3 + 1];

      sVar2 = DAT_02012584[i * 3 + 2];

      DAT_02012584[i * 3] = *DAT_02012584;

      psVar4[i * 3 + 1] = psVar4[1];

      psVar4[i * 3 + 2] = psVar4[2];

      *psVar4 = sVar3;

      psVar4[1] = sVar1;

      psVar4[2] = sVar2;

      return;

    }

  }

  return;

}





/* wm_connect_parent @ 0x0236B0A8 */



void wm_connect_parent(int param_1,undefined4 param_2)



{

  int iVar1;

  

  iVar1 = wm_get_state();

  if (iVar1 == 1) {

    wm_set_state(5);

    *DAT_020125b4/*0x02390850*/ = param_2;

    wm_start_connect(param_1 + 0x20);

  }

  return;

}





/* wm_open_room @ 0x0236B0D8 */



void wm_open_room(undefined4 param_1)



{

  int iVar1;

  

  iVar1 = wm_get_state();

  if (iVar1 == 1) {

    wm_cancel_alone_alarm();

    wm_set_state(4);

    *DAT_020125e0/*0x02390864*/ = param_1;

    wm_init_parent_param();

    wm_set_parent_param();

  }

  return;

}





/* wm_init_parent_param @ 0x0236B104 */



void wm_init_parent_param(void)



{

  ushort *ctx;

  int *piVar2;

  short *psVar3;

  undefined4 uVar4;

  short extraout_r1;

  

  ctx = DAT_02012670/*0x02390818*/;

  *DAT_02012670 = 1;

  wm_set_room_info(DAT_02012674,*ctx & 0xff);

  *DAT_02012678/*0x02390828*/ = 8;

  bios_memset_struct(0,*DAT_0201267c/*0x02390870*/,0x40);

  piVar2 = DAT_0201267c;

  *(undefined2 *)(*DAT_0201267c + 6) = 0;

  *(undefined2 *)(*piVar2 + 8) = 0;

  *(undefined2 *)(*piVar2 + 0xc) = 1;

  *(undefined2 *)(*piVar2 + 0xe) = 0xf;

  uVar4 = wm_random();

  bios_mod(uVar4,10);

  piVar2 = DAT_0201267c;

  *(short *)(*DAT_0201267c + 0x16) = extraout_r1 + 100;

  *(undefined2 *)(*piVar2 + 0x32) = 0xc0;

  *(undefined2 *)(*piVar2 + 0x34) = 0xc0;

  psVar3 = DAT_02012680/*0x0239082C*/;

  *DAT_02012680 = *DAT_02012680 + 1;

  *(short *)(*piVar2 + 10) = *psVar3;

  *(undefined2 *)(*piVar2 + 0x30) = *DAT_02012684/*0x02390830*/;

  *(undefined4 *)*piVar2 = *DAT_02012688/*0x02390858*/;

  *(undefined2 *)(*piVar2 + 4) = *DAT_02012678;

  return;

}





/* wm_set_room_info @ 0x0236B1AC */



void wm_set_room_info(int param_1,undefined1 param_2)



{

  int iVar1;

  undefined2 local_10;

  undefined2 local_e;

  undefined1 local_c;

  undefined1 local_b;

  undefined2 local_a;

  

  if (param_1 == DAT_020126e0) {

    bios_memcpy(*DAT_020126e4/*0x02390858*/,&local_10,8);

  }

  else {

    local_10 = (undefined2)param_1;

  }

  iVar1 = DAT_020126ec * *DAT_020126e8/*0x0239084C*/ + DAT_020126f0;

  *DAT_020126e8 = iVar1;

  local_e = (undefined2)iVar1;

  local_c = wm_get_room();

  local_a = 4;

  local_b = param_2;

  bios_memcpy(&local_10,*DAT_020126e4,8);

  return;

}





/* wm_set_parent_channel @ 0x0236B214 */



void wm_set_parent_channel(undefined2 param_1)



{

  int iVar1;

  

  iVar1 = wm_get_state();

  if ((iVar1 == 0) || (iVar1 = wm_get_state(), iVar1 == 1)) {

    *DAT_02012714/*0x02390830*/ = param_1;

  }

  return;

}





/* wm_get_aid @ 0x0236B240 */



undefined2 wm_get_aid(void)



{

  return *DAT_02012728/*0x02390824*/;

}





/* wm_random @ 0x0236B24C */



void wm_random(void)



{

  *DAT_0201273c/*0x0239084C*/ = DAT_02012740 * *DAT_0201273c + DAT_02012744;

  return;

}





/* wm_leave_room @ 0x0236B268 */



void wm_leave_room(void)



{

  int iVar1;

  undefined4 uVar2;

  

  iVar1 = wm_get_state();

  if (iVar1 == 7) {

    uVar2 = bios_irq_disable();

    *DAT_0201278c/*0x0239086C*/ = 0;

    bios_start_timer(DAT_02012790/*0x023908B0*/);

    wm_set_parent_filter(0);

    *DAT_02012794/*0x0239085C*/ = 1;

    *DAT_02012798/*0x02390864*/ = 0;

    bios_irq_enable(uVar2);

    *DAT_0201279c/*0x02390854*/ = 1;

    wm_end_mp();

  }

  return;

}





/* wm_stop @ 0x0236B2C0 */



void wm_stop(void)



{

  undefined4 uVar1;

  int iVar2;

  

  uVar1 = bios_irq_disable();

  *DAT_020127f8/*0x0239086C*/ = 0;

  bios_start_timer(DAT_020127fc/*0x023908B0*/);

  wm_set_parent_filter(0);

  iVar2 = wm_get_state();

  if (iVar2 == 7) {

    *DAT_02012800/*0x0239085C*/ = 1;

    *DAT_02012804/*0x02390864*/ = 0;

  }

  else {

    iVar2 = wm_get_state();

    if ((iVar2 != 0) && (iVar2 = wm_get_state(), iVar2 != 1)) {

      wm_request_reset();

    }

  }

  bios_irq_enable(uVar1);

  wm_wait_idle(0);

  return;

}





/* wm_enter_room @ 0x0236B328 */



undefined4 wm_enter_room(undefined4 param_1,int param_2)



{

  int iVar1;

  undefined4 uVar2;

  int extraout_r1;

  

  *DAT_020128c0/*0x0239086C*/ = 0;

  bios_start_timer(DAT_020128c4/*0x023908B0*/);

  wm_set_parent_filter(0);

  *DAT_020128c8/*0x02390874*/ = 0;

  bios_start_timer(DAT_020128cc/*0x02390884*/);

  *DAT_020128d0/*0x0239085C*/ = 0;

  *DAT_020128d4/*0x02390854*/ = 0;

  wm_wait_idle();

  iVar1 = wm_get_state();

  if (iVar1 != 1) {

    return 0;

  }

  iVar1 = bios_wait_timer();

  *DAT_020128d8/*0x0239084C*/ = iVar1;

  WM_SetPortCallback(0xc,DAT_020128dc/*0x0236AC5D*/,0);

  wm_select_room(param_1);

  xfer_reset();

  mp_send_reset();

  *DAT_020128e0/*0x0239083C*/ = 0;

  *DAT_020128e4/*0x02390848*/ = 0;

  wm_clear_mac_table();

  if (param_2 == 0) {

    iVar1 = DAT_020128e8 * *DAT_020128d8 + DAT_020128ec;

    *DAT_020128d8 = iVar1;

    bios_mod(iVar1,200);

    uVar2 = wm_start_search(param_1,1,1,extraout_r1 * 2 + DAT_020128f0);

    return uVar2;

  }

  wm_connect_parent(param_2,0);

  return 1;

}





/* wm_free_mp @ 0x0236B414 */



void wm_free_mp(void)



{

  if (*DAT_0201294c/*0x02390764*/ != 0) {

    mp_send_free();

    xfer_free();

    (*(code *)*DAT_0201294c)(*DAT_02012950/*0x02390860*/);

    (*(code *)*DAT_0201294c)(*DAT_02012954/*0x02390834*/);

    (*(code *)*DAT_0201294c)(*DAT_02012958/*0x02390844*/);

    (*(code *)*DAT_0201294c)(*DAT_0201295c/*0x02390858*/);

    (*(code *)*DAT_0201294c)(*DAT_02012960/*0x02390870*/);

  }

  WM_SetPortCallback(0xc,0,0);

  return;

}





/* wm_alloc_mp @ 0x0236B484 */



void wm_alloc_mp(void)



{

  undefined2 *puVar1;

  undefined4 uVar2;

  

  if ((code *)*DAT_020129ec/*0x02390774*/ != (code *)0x0) {

    uVar2 = (*(code *)*DAT_020129ec)(0x40,0x20);

    *DAT_020129f0/*0x02390870*/ = uVar2;

    uVar2 = (*(code *)*DAT_020129ec)(0x70,0x20);

    *DAT_020129f4/*0x02390858*/ = uVar2;

    ctx = DAT_020129fc/*0x02390820*/;

    *DAT_020129fc = (short)DAT_020129f8;

    uVar2 = (*(code *)*DAT_020129ec)(*ctx,0x20);

    *DAT_02012a00/*0x02390844*/ = uVar2;

    ctx = DAT_02012a04/*0x0239081C*/;

    *DAT_02012a04 = 0xe0;

    uVar2 = (*(code *)*DAT_020129ec)(*ctx,0x20);

    *DAT_02012a08/*0x02390834*/ = uVar2;

    uVar2 = (*(code *)*DAT_020129ec)(0xc0,0x20);

    *DAT_02012a0c/*0x02390860*/ = uVar2;

    xfer_alloc(DAT_02012a10);

    mp_send_init();

  }

  bios_spi_read(DAT_02012a14/*0x023908B0*/);

  *DAT_02012a18/*0x02390874*/ = 0;

  bios_spi_read(DAT_02012a1c/*0x02390884*/);

  uVar2 = bios_wait_timer();

  *DAT_02012a20/*0x0239084C*/ = uVar2;

  wm_reset_mp();

  return;

}





/* wm_reset_mp @ 0x0236B544 */



void wm_reset_mp(void)



{

  undefined4 *ctx;

  undefined2 *puVar2;

  undefined2 *puVar3;

  int iVar4;

  undefined2 local_18;

  undefined2 local_16;

  undefined2 local_14;

  undefined2 local_12;

  undefined2 local_10;

  undefined2 local_e;

  

  *DAT_02012abc/*0x02390824*/ = (short)DAT_02012ab8;

  *DAT_02012ac0/*0x02390868*/ = 0;

  *DAT_02012ac4/*0x0239085C*/ = 0;

  *DAT_02012ac8/*0x02390854*/ = 0;

  *DAT_02012acc/*0x02390864*/ = 0;

  *DAT_02012ad0/*0x02390850*/ = 0;

  *DAT_02012ad4/*0x0239086C*/ = 0;

  *DAT_02012ad8/*0x02390838*/ = 0;

  *DAT_02012adc/*0x02390840*/ = 0;

  *DAT_02012ae0/*0x0239083C*/ = 0;

  *DAT_02012ae4/*0x02390848*/ = 0;

  *DAT_02012ae8/*0x02390830*/ = 8;

  ctx = DAT_02012aec/*0x0239087C*/;

  *DAT_02012aec = 0;

  ctx[1] = 0;

  *DAT_02012af0/*0x02390878*/ = 0;

  bios_strlen16(&local_18,0,6);

  i = 0;

  local_12 = local_18;

  local_10 = local_16;

  local_e = local_14;

  base = DAT_02012af8/*0x023908DC*/;

  puVar3 = DAT_02012af4/*0x0239093C*/;

  do {

    *puVar3 = local_18;

    puVar3[1] = local_16;

    puVar3[2] = local_14;

    *base = local_18;

    base[1] = local_16;

    base[2] = local_14;

    puVar3 = puVar3 + 3;

    base = base + 3;

    i = i + 1;

  } while (i < 0x10);

  xfer_reset();

  mp_send_reset();

  return;

}





/* wm_parents_restart_timeouts @ 0x0236B61C */



void wm_parents_restart_timeouts(byte *param_1,int param_2)



{

  int quotient;

  int iVar2;

  int iVar3;

  int i;

  

  i = 0;

  if (param_1[2] != 0) {

    iVar3 = 0;

    iVar2 = 0;

    quotient = bios_div(DAT_02012b64 * param_2,0x40);

    do {

      if (*(short *)(*(int *)(param_1 + 4) + iVar3) == 1) {

        bios_start_timer(*(int *)(param_1 + 8) + iVar2);

        bios_set_timer_callback(*(int *)(param_1 + 8) + iVar2,quotient,quotient >> 0x1f,DAT_02012b68/*0x0236B6E5*/,

                        *(int *)(param_1 + 4) + iVar3);

        bios_stop_timer(*(int *)(param_1 + 8) + iVar2,*param_1 + 0x80);

      }

      iVar3 = iVar3 + 0xe0;

      iVar2 = iVar2 + 0x2c;

      iVar4 = iVar4 + 1;

    } while (iVar4 < (int)(uint)param_1[2]);

  }

  return;

}





/* wm_parents_clear @ 0x0236B68C */



void wm_parents_clear(int param_1)



{

  wm_parents_cancel_timeouts();

  *(undefined1 *)(param_1 + 1) = 0;

  bios_memset_struct(0,*(undefined4 *)(param_1 + 4),(uint)*(byte *)(param_1 + 2) * 0xe0);

  bios_dma_flush(*(undefined4 *)(param_1 + 4),(uint)*(byte *)(param_1 + 2) * 0xe0);

  return;

}





/* wm_parents_cancel_timeouts @ 0x0236B6C0 */



void wm_parents_cancel_timeouts(byte *param_1)



{

                    /* WARNING: Could not recover jumptable at 0x02012ba6. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02012ba8/*0x0232C0CD*/)(*param_1 + 0x80);

  return;

}





/* wm_parents_get @ 0x0236B6CC */



int wm_parents_get(int param_1,uint param_2)



{

  if (*(byte *)(param_1 + 2) < param_2) {

    return 0;

  }

  return *(int *)(param_1 + 4) + param_2 * 0xe0;

}





/* wm_parents_count @ 0x0236B6E0 */



undefined1 wm_parents_count(int param_1)



{

  return *(undefined1 *)(param_1 + 1);

}





/* wm_parent_timeout @ 0x0236B6E4 */



void wm_parent_timeout(short *param_1)



{

  int iVar1;

  

  iVar1 = *(int *)(param_1 + 10);

  if (*param_1 == 1) {

    *(char *)(iVar1 + 1) = *(char *)(iVar1 + 1) + -1;

    *param_1 = 0;

    if (*(code **)(iVar1 + 0xc) != (code *)0x0) {

      (**(code **)(iVar1 + 0xc))();

    }

  }

  return;

}





/* wm_parents_add @ 0x0236B708 */



undefined4

wm_parents_add(byte *param_1,int param_2,short *param_3,undefined2 param_4,ushort param_5,

            undefined4 param_6)



{

  undefined1 uVar1;

  undefined4 uVar2;

  int iVar3;

  uint extraout_r1;

  short *psVar4;

  short *psVar5;

  int iVar6;

  int iVar7;

  int iVar8;

  int iVar9;

  

  if (0xff < param_5) {

    param_5 = 0xff;

  }

  uVar1 = (undefined1)param_5;

  if ((param_1[1] != 0) && (i = 0, param_1[2] != 0)) {

    psVar5 = *(short **)(param_1 + 4);

    iVar3 = 0;

    psVar4 = psVar5;

    do {

      if ((((*psVar4 == 1) && (*param_3 == *(short *)((int)psVar5 + iVar3 + 2))) &&

          (param_3[1] == *(short *)((int)psVar5 + iVar3 + 4))) &&

         (param_3[2] == *(short *)((int)psVar5 + iVar3 + 6))) {

        bios_start_timer(*(int *)(param_1 + 8) + i * 0x2c);

        uVar2 = bios_irq_disable();

        iVar7 = i * 0xe0;

        *(undefined2 *)(*(int *)(param_1 + 4) + iVar7 + 8) = param_4;

        iVar6 = 0;

        iVar3 = *(int *)(param_1 + 4);

        bios_div(*(char *)(i + 0xb + iVar7) + '\x01',6);

        *(char *)(i + 0xb + iVar7) = (char)extraout_r1;

        *(undefined1 *)(*(int *)(param_1 + 4) + iVar7 + (extraout_r1 & 0xff) + 0xc) = quotient;

        i = 0;

        iVar9 = *(int *)(param_1 + 4);

        iVar7 = iVar9 + iVar7;

        do {

          iVar6 = iVar6 + (uint)*(byte *)(iVar7 + 0xc);

          iVar7 = iVar7 + 1;

          i = i + 1;

        } while (i < 6);

        iVar7 = i * 0xe0;

        quotient = bios_div(iVar6,6);

        *(undefined1 *)(iVar9 + iVar7 + 10) = quotient;

        bios_memcmp(param_6,*(int *)(param_1 + 4) + iVar7 + 0x20,0xc0);

        bios_dma_flush(*(int *)(param_1 + 4) + iVar7 + 0x20,0xc0);

        bios_irq_enable(uVar2);

        param_2 = DAT_02012e14 * param_2;

        i = bios_div(param_2,0x40);

        bios_set_timer_callback(*(int *)(param_1 + 8) + i * 0x2c,i,i >> 0x1f,DAT_02012e18/*0x0236B6E5*/,

                        *(int *)(param_1 + 4) + iVar7,param_2);

        bios_stop_timer(*(int *)(param_1 + 8) + i * 0x2c,*param_1 + 0x80);

        return 1;

      }

      psVar4 = psVar4 + 0x70;

      i = i + 0xe0;

      i = i + 1;

    } while (i < (int)(uint)param_1[2]);

  }

  i = 0;

  if (param_1[2] != 0) {

    psVar4 = *(short **)(param_1 + 4);

    do {

      if (*psVar4 == 0) {

        uVar2 = bios_irq_disable();

        param_1[1] = param_1[1] + 1;

        iVar9 = i * 0xe0;

        *(undefined2 *)(*(int *)(param_1 + 4) + iVar9) = 1;

        *(short *)(*(int *)(param_1 + 4) + iVar9 + 2) = *param_3;

        *(short *)(*(int *)(param_1 + 4) + iVar9 + 4) = param_3[1];

        *(short *)(*(int *)(param_1 + 4) + iVar9 + 6) = param_3[2];

        *(undefined2 *)(*(int *)(param_1 + 4) + iVar9 + 8) = param_4;

        *(byte **)(*(int *)(param_1 + 4) + iVar9 + 0x14) = param_1;

        i = 0;

        *(undefined1 *)(*(int *)(param_1 + 4) + iVar9 + 0xb) = 0;

        do {

          *(undefined1 *)(i + iVar9 + *(int *)(param_1 + 4) + 0xc) = quotient;

          i = i + 1;

        } while (i < 6);

        iVar7 = i * 0xe0;

        *(undefined1 *)(*(int *)(param_1 + 4) + iVar7 + 10) = quotient;

        bios_memcmp(param_6,*(int *)(param_1 + 4) + iVar7 + 0x20,0xc0);

        bios_dma_flush(*(int *)(param_1 + 4) + iVar7 + 0x20,0xc0);

        bios_irq_enable(uVar2);

        i = i * 0x2c;

        bios_start_timer(*(int *)(param_1 + 8) + i);

        param_2 = DAT_02012e14 * param_2;

        i = bios_div(param_2,0x40);

        bios_set_timer_callback(*(int *)(param_1 + 8) + i,i,i >> 0x1f,DAT_02012e18,

                        *(int *)(param_1 + 4) + iVar7,param_2);

        bios_stop_timer(*(int *)(param_1 + 8) + i,*param_1 + 0x80);

        if (*(code **)(param_1 + 0xc) != (code *)0x0) {

          (**(code **)(param_1 + 0xc))(*(int *)(param_1 + 4) + iVar9);

        }

        return 1;

      }

      psVar4 = psVar4 + 0x70;

      i = i + 1;

    } while (i < (int)(uint)param_1[2]);

  }

  return 0;

}





/* wm_parents_free @ 0x0236B93C */



void wm_parents_free(byte *param_1)



{

  param_1[1] = 0;

  param_1[2] = 0;

  bios_pause_timer(*param_1 + 0x80);

  if ((code *)*DAT_02012e48/*0x02390764*/ != (code *)0x0) {

    (*(code *)*DAT_02012e48)(*(undefined4 *)(param_1 + 4));

    (*(code *)*DAT_02012e48)(*(undefined4 *)(param_1 + 8));

  }

  return;

}





/* wm_parents_init @ 0x0236B96C */



void wm_parents_init(undefined1 *param_1,undefined1 param_2,int param_3)



{

  undefined4 quotient;

  int iVar2;

  int i;

  

  *param_1 = param_2;

  param_1[1] = 0;

  param_1[2] = (char)param_3;

  *(undefined4 *)(param_1 + 0xc) = 0;

  if ((code *)*DAT_02012ebc/*0x02390774*/ != (code *)0x0) {

    iVar2 = param_3 * 0xe0;

    quotient = (*(code *)*DAT_02012ebc)(iVar2,0x20);

    *(undefined4 *)(param_1 + 4) = quotient;

    quotient = (*(code *)*DAT_02012ebc)(param_3 * 0x2c,0x20);

    *(undefined4 *)(param_1 + 8) = quotient;

    bios_memset_struct(0,*(undefined4 *)(param_1 + 4),i);

    bios_dma_flush(*(undefined4 *)(param_1 + 4),i);

    i = 0;

    if (0 < param_3) {

      iVar3 = 0;

      do {

        bios_spi_read(*(int *)(param_1 + 8) + iVar3);

        iVar3 = iVar3 + 0x2c;

        i = i + 1;

      } while (i < param_3);

    }

  }

  return;

}





/* xfer_queue_reset @ 0x0236B9E0 */



void xfer_queue_reset(int param_1)



{

  *(undefined2 *)(param_1 + 8) = 0;

  *(undefined2 *)(param_1 + 10) = 0;

  return;

}





/* xfer_queue_empty @ 0x0236B9E8 */



bool xfer_queue_empty(int param_1)



{

  short sVar1;

  short sVar2;

  

  bios_irq_disable();

  sVar1 = *(short *)(param_1 + 8);

  sVar2 = *(short *)(param_1 + 10);

  bios_irq_enable();

  return sVar1 == sVar2;

}





/* xfer_queue_get @ 0x0236BA0C */



undefined4 xfer_queue_get(int *param_1,undefined4 param_2,undefined4 param_3)



{

  undefined4 uVar1;

  

  uVar1 = bios_irq_disable();

  if (*(short *)((int)param_1 + 10) == (short)param_1[2]) {

    bios_irq_enable();

    return 0;

  }

  bios_memcpy(*param_1 + (uint)*(ushort *)(param_1 + 2) * param_1[1],param_2,param_3);

  *(ushort *)(param_1 + 2) = (short)param_1[2] + 1U & (short)param_1[3] - 1U;

  bios_irq_enable(uVar1);

  return 1;

}





/* xfer_queue_put @ 0x0236BA60 */



undefined4 xfer_queue_put(int *param_1,undefined4 param_2,undefined4 param_3)



{

  undefined4 uVar1;

  ushort uVar2;

  

  uVar1 = bios_irq_disable();

  uVar2 = *(short *)((int)param_1 + 10) + 1U & (short)param_1[3] - 1U;

  if (uVar2 == *(ushort *)(param_1 + 2)) {

    bios_irq_enable();

    return 0;

  }

  bios_memcpy(param_2,*param_1 + (uint)*(ushort *)((int)param_1 + 10) * param_1[1],param_3);

  bios_dma_flush(*param_1 + (uint)*(ushort *)((int)param_1 + 10) * param_1[1],param_3);

  *(ushort *)((int)param_1 + 10) = uVar2;

  bios_irq_enable(uVar1);

  return 1;

}





/* xfer_queue_free @ 0x0236BAC8 */



void xfer_queue_free(undefined4 *param_1)



{

  if ((code *)*DAT_02012fc4/*0x02390764*/ != (code *)0x0) {

    (*(code *)*DAT_02012fc4)(*param_1);

  }

  *param_1 = 0;

  return;

}





/* xfer_queue_init @ 0x0236BAE8 */



void xfer_queue_init(undefined4 *param_1,int param_2,int param_3)



{

  undefined4 uVar1;

  

  if ((code *)*DAT_02012ff4/*0x02390774*/ != (code *)0x0) {

    uVar1 = (*(code *)*DAT_02012ff4)(param_2 * param_3,4);

    *param_1 = uVar1;

  }

  *(undefined2 *)(param_1 + 2) = 0;

  *(undefined2 *)((int)param_1 + 10) = 0;

  param_1[1] = param_2;

  *(short *)(param_1 + 3) = (short)param_3;

  return;

}





/* xfer_sent_callback @ 0x0236BB18 */



void xfer_sent_callback(int param_1)



{

  int iVar1;

  undefined1 auStack_14 [8];

  undefined4 local_c;

  

  if (*(short *)(param_1 + 10) == 0xe) {

    if (*DAT_02013118/*0x023909C0*/ == 0) {

      if ((((*DAT_0201312c/*0x023909C8*/ == *DAT_02013130/*0x023909B8*/) && (*DAT_0201312c != 0)) &&

          (iVar1 = wm_get_aid(), iVar1 == 0)) && (*DAT_02013134/*0x023909B0*/ == 2)) {

        if ((code *)*DAT_02013138/*0x023909DC*/ != (code *)0x0) {

          (*(code *)*DAT_02013138)(0,*DAT_0201313c/*0x023909C4*/,*DAT_0201312c);

        }

        if (*DAT_02013140/*0x023909CC*/ == 0) {

          *DAT_02013144/*0x023909D8*/ = 0;

        }

        else {

          *DAT_02013144 = 3;

        }

        *DAT_02013134 = 0;

        *DAT_0201312c = 0;

        *DAT_02013130 = 0;

        *DAT_02013148/*0x023909BC*/ = 0xffffffff;

        xfer_grant_next();

        return;

      }

      iVar1 = wm_get_aid();

      if (iVar1 == 0) {

        bios_memcpy(*(undefined4 *)(param_1 + 0x10),auStack_14,0xc);

        *DAT_02013148 = local_c;

      }

      xfer_send_data_chunk();

      return;

    }

    *DAT_02013118 = 0;

    ctx = xfer_queue_empty(DAT_0201311c/*0x023909E0*/);

    if (ctx == 0) {

      *DAT_02013118 = 1;

      xfer_queue_get(DAT_0201311c,*DAT_02013120/*0x023909AC*/,0xac);

      bios_memcpy(*DAT_02013120,auStack_14,0xc);

      mp_send(0xe,*DAT_02013120,0xac,DAT_02013128,DAT_02013124/*0x0236BB19*/);

      return;

    }

  }

  else if ((*(short *)(param_1 + 10) == 0xd) && (*(int *)(param_1 + 0x10) == *DAT_0201314c/*0x023909A8*/)) {

    *DAT_02013140 = 0;

    if ((*DAT_02013144 == 3) && (ctx = wm_get_aid(), ctx == 0)) {

      *DAT_02013144 = 0;

      xfer_grant_next();

    }

  }

  return;

}





/* xfer_send_data_chunk @ 0x0236BC70 */



void xfer_send_data_chunk(void)



{

  uint uVar1;

  int iVar2;

  int ctx;

  undefined2 local_1c;

  undefined2 local_1a;

  undefined1 local_18;

  undefined1 local_16;

  undefined1 local_15;

  int local_14;

  

  ctx = *DAT_0201320c/*0x023909C8*/ - *DAT_02013210/*0x023909B8*/;

  iVar2 = ctx;

  if (0xa0 < ctx) {

    iVar2 = 0xa0;

  }

  if (0 < iVar2) {

    local_1c = 2;

    uVar1 = iVar2 + 0xc;

    local_1a = (undefined2)uVar1;

    local_18 = wm_get_aid();

    local_16 = (undefined1)iVar2;

    local_15 = iVar3 - iVar2 < 1;

    local_14 = *DAT_02013210;

    bios_memcpy(&local_1c,*DAT_02013214/*0x023909AC*/,0xc);

    bios_memcpy(*DAT_02013218/*0x023909C4*/ + *DAT_02013210,*DAT_02013214 + 0xc,iVar2);

    iVar3 = wm_get_aid();

    if (iVar3 == 0) {

      mp_send(0xe,*DAT_02013214,uVar1 & 0xffff,DAT_02013220,DAT_0201321c/*0x0236BB19*/);

    }

    else {

      mp_send(0xe,*DAT_02013214,uVar1 & 0xffff,1,DAT_0201321c);

    }

    if (*DAT_02013210 < *DAT_02013224/*0x023909BC*/ + DAT_02013228) {

      *DAT_02013210 = *DAT_02013210 + iVar2;

    }

  }

  return;

}





/* xfer_send_done @ 0x0236BD4C */



void xfer_send_done(undefined1 param_1)



{

  undefined2 local_1c;

  undefined2 local_1a;

  undefined1 local_18;

  undefined2 local_16;

  undefined1 local_10;

  

  local_1c = 3;

  local_1a = 0x14;

  local_18 = wm_get_aid();

  local_16 = (undefined2)DAT_02013270;

  local_10 = param_1;

  bios_memcpy(&local_1c,*DAT_02013274/*0x023909A8*/,0x14);

  mp_send(0xd,*DAT_02013274,0x14,1,DAT_02013278/*0x0236BB19*/);

  return;

}





/* xfer_grant_next @ 0x0236BD9C */



void xfer_grant_next(void)



{

  int *piVar1;

  undefined4 uVar2;

  int ctx;

  uint uVar4;

  

  uVar2 = bios_irq_disable();

  ctx = xfer_queue_empty(DAT_02013384/*0x023909F0*/);

  if ((ctx != 0) || (*DAT_02013388/*0x023909D8*/ != 0)) {

    bios_irq_enable(uVar2);

    return;

  }

  *DAT_02013388 = 2;

  *DAT_0201338c/*0x023909BC*/ = 0xffffffff;

  if (*DAT_02013390/*0x023909CC*/ != 0) {

    bios_irq_restore();

  }

  *DAT_02013390 = 1;

  xfer_queue_get(DAT_02013384,*DAT_02013394/*0x023909A8*/,0x14);

  bios_irq_enable(uVar2);

  piVar1 = DAT_02013394;

  *(undefined2 *)*DAT_02013394 = 1;

  uVar4 = (uint)*(byte *)(*piVar1 + 4);

  if (uVar4 == 0) {

    mp_send(0xd,*piVar1,0x14,DAT_020133a4,DAT_020133a0/*0x0236BB19*/);

    if (*DAT_020133a8/*0x023909B0*/ != 1) {

      return;

    }

    *DAT_020133a8 = 2;

    *DAT_02013398/*0x0239099C*/ = 0;

    xfer_send_data_chunk();

    return;

  }

  uVar4 = 1 << uVar4 & 0xffff;

  iVar3 = wm_get_status();

  if (uVar4 == (uVar4 & *(ushort *)(iVar3 + 0x8a))) {

    iVar3 = *DAT_02013394;

    *DAT_02013398 = (ushort)*(byte *)(iVar3 + 4);

    *DAT_0201339c/*0x023909B4*/ = *(undefined4 *)(iVar3 + 8);

    mp_send(0xd,iVar3,0x14,DAT_020133a4,DAT_020133a0);

    return;

  }

  *DAT_02013390 = 0;

  iVar3 = xfer_queue_empty(DAT_02013384);

  if (iVar3 != 0) {

    *DAT_02013388 = 0;

    *DAT_0201338c = 0xffffffff;

    return;

  }

  *DAT_02013388 = 0;

  xfer_grant_next();

  return;

}





/* xfer_send_request @ 0x0236BECC */



void xfer_send_request(void)



{

  int iVar1;

  undefined2 local_1c;

  undefined2 local_1a;

  undefined1 local_18;

  undefined2 local_16;

  undefined4 local_14;

  undefined4 local_c;

  

  local_1c = 0;

  local_1a = 0x14;

  local_18 = wm_get_aid();

  local_16 = (undefined2)DAT_02013434;

  local_14 = *DAT_02013438/*0x023909C8*/;

  local_c = wm_random();

  *DAT_0201343c/*0x023909A0*/ = local_c;

  iVar1 = wm_get_aid();

  if (ctx != 0) {

    bios_memcpy(&local_1c,*DAT_02013440/*0x023909D4*/,0x14);

    mp_send(0xd,*DAT_02013440,0x14,1,DAT_02013444/*0x0236BB19*/);

    return;

  }

  ctx = xfer_queue_put(DAT_02013448/*0x023909F0*/,&local_1c,0x14);

  if (ctx == 0) {

    wm_leave_room();

    wm_set_state(0xc);

    return;

  }

  if (*DAT_0201344c/*0x023909D8*/ == 0) {

    xfer_grant_next();

  }

  return;

}





/* xfer_data_port_callback @ 0x0236BF70 */



void xfer_data_port_callback(int param_1)



{

  short sVar1;

  int iVar2;

  

  iVar2 = wm_handle_pending_reset();

  if (((iVar2 == 0) && (*(short *)(param_1 + 2) == 0)) &&

     (sVar1 = *(short *)(param_1 + 4), sVar1 != 7)) {

    if (sVar1 == 9) {

      xfer_member_left(param_1);

    }

    else if (sVar1 == 0x15) {

      xfer_recv_data(param_1);

      return;

    }

  }

  return;

}





/* xfer_member_left @ 0x0236BFA8 */



void xfer_member_left(int param_1)



{

  if (*DAT_020134cc/*0x0239099C*/ == *(short *)(param_1 + 0x12)) {

    *DAT_020134cc = (short)DAT_020134d0;

    if (*DAT_020134d4/*0x023909D8*/ != 0) {

      if (*DAT_020134d8/*0x023909CC*/ == 0) {

        *DAT_020134d4 = 0;

      }

      else {

        *DAT_020134d4 = 3;

      }

    }

    *DAT_020134dc/*0x023909BC*/ = 0xffffffff;

    xfer_queue_reset(DAT_020134e0/*0x023909E0*/);

    xfer_grant_next();

  }

  return;

}





/* xfer_recv_data @ 0x0236C004 */



void xfer_recv_data(int param_1)



{

  int iVar1;

  uint uVar2;

  undefined1 auStack_14 [4];

  byte local_10;

  undefined1 local_e;

  char local_d;

  int local_c;

  

  if (*(short *)(param_1 + 0x10) != 0) {

    bios_memcpy(*(undefined4 *)(param_1 + 0xc),auStack_14,0xc);

    bios_memcpy(*(int *)(param_1 + 0xc) + 0xc,*DAT_020135d8/*0x023909D0*/ + local_c,local_e);

    iVar1 = wm_get_aid();

    if (iVar1 == 0) {

      if (*DAT_020135dc/*0x023909BC*/ != local_c) {

        *DAT_020135dc = local_c;

        if (*DAT_020135e0/*0x023909C0*/ == 0) {

          *DAT_020135e0 = 1;

          bios_memcpy(*(undefined4 *)(param_1 + 0xc),*DAT_020135e4/*0x023909AC*/,

                          *(undefined2 *)(param_1 + 0x10));

          mp_send(0xe,*DAT_020135e4,*(undefined2 *)(param_1 + 0x10),DAT_020135ec,

                           DAT_020135e8/*0x0236BB19*/);

          return;

        }

        iVar1 = xfer_queue_put(DAT_020135f0/*0x023909E0*/,*(undefined4 *)(param_1 + 0xc),

                             *(undefined2 *)(param_1 + 0x10));

        if (iVar1 == 0) {

          wm_leave_room();

          wm_set_state(0xc);

          return;

        }

      }

    }

    else {

      *DAT_020135dc = local_c;

      if (local_d == '\x01') {

        if (*DAT_020135f4/*0x0239099C*/ != DAT_020135ec) {

          uVar2 = wm_get_aid();

          if (local_10 == uVar2) {

            if (*DAT_020135f8/*0x023909B0*/ == 2) {

              *DAT_020135f8 = 0;

            }

            xfer_send_done(1);

          }

          if ((code *)*DAT_020135fc/*0x023909DC*/ != (code *)0x0) {

            (*(code *)*DAT_020135fc)(*DAT_020135f4,*DAT_020135d8,*DAT_02013600/*0x023909B4*/);

          }

          *DAT_020135f4 = (ushort)DAT_020135ec;

          *DAT_020135dc = -1;

        }

      }

    }

  }

  return;

}





/* xfer_ctrl_port_callback @ 0x0236C124 */



void xfer_ctrl_port_callback(int param_1)



{

  int iVar1;

  undefined1 auStack_30 [20];

  short local_1c [10];

  

  iVar1 = wm_handle_pending_reset();

  if (iVar1 == 0) {

    if (((*(short *)(param_1 + 2) == 0) && (*(short *)(param_1 + 0x10) != 0)) &&

       (*(short *)(param_1 + 4) == 0x15)) {

      bios_memcpy(*(undefined4 *)(param_1 + 0xc),auStack_30,0x14);

    }

    if (((*(short *)(param_1 + 2) == 0) && (*(short *)(param_1 + 0x10) != 0)) &&

       (*(short *)(param_1 + 4) == 0x15)) {

      bios_memcpy(*(undefined4 *)(param_1 + 0xc),local_1c,0x14);

      if (local_1c[0] == 0) {

        xfer_recv_request(param_1,local_1c);

        return;

      }

      if (local_1c[0] == 1) {

        xfer_recv_grant(param_1,local_1c);

        return;

      }

      if (local_1c[0] != 3) {

        return;

      }

      xfer_recv_done(param_1,local_1c);

    }

  }

  return;

}





/* xfer_recv_done @ 0x0236C1B4 */



void xfer_recv_done(undefined4 param_1,int param_2)



{

  int iVar1;

  

  if (*DAT_020136f8/*0x023909CC*/ == 0) {

    *DAT_020136fc/*0x023909D8*/ = 0;

  }

  else {

    *DAT_020136fc = 3;

  }

  *DAT_02013700/*0x023909BC*/ = 0xffffffff;

  if (((code *)*DAT_02013704/*0x023909DC*/ != (code *)0x0) && (*(char *)(param_2 + 0xc) != '\0')) {

    (*(code *)*DAT_02013704)(*DAT_02013708/*0x0239099C*/,*DAT_0201370c/*0x023909D0*/,*DAT_02013710/*0x023909B4*/);

  }

  iVar1 = wm_get_aid();

  if (iVar1 == 0) {

    if (*DAT_02013714/*0x023909B0*/ == 2) {

      *DAT_02013714 = 0;

      *DAT_02013708 = (short)DAT_02013718;

    }

  }

  xfer_grant_next();

  return;

}





/* xfer_recv_grant @ 0x0236C23C */



void xfer_recv_grant(undefined4 param_1,int param_2)



{

  uint uVar1;

  

  *DAT_0201376c/*0x023909B4*/ = *(undefined4 *)(param_2 + 8);

  *DAT_02013770/*0x0239099C*/ = (ushort)*(byte *)(param_2 + 4);

  uVar1 = wm_get_aid();

  if (*(byte *)(param_2 + 4) == uVar1) {

    if ((*DAT_02013774/*0x023909B0*/ == 1) && (*(int *)(param_2 + 0x10) == *DAT_02013778/*0x023909A0*/)) {

      *DAT_02013774 = 2;

      xfer_send_data_chunk();

      return;

    }

    if (*DAT_02013774 < 2) {

      xfer_send_done(0);

    }

  }

  return;

}





/* xfer_recv_request @ 0x0236C29C */



void xfer_recv_request(int param_1)



{

  int iVar1;

  

  iVar1 = wm_get_aid();

  if (iVar1 == 0) {

    iVar1 = xfer_queue_put(DAT_020137b8/*0x023909F0*/,*(undefined4 *)(param_1 + 0xc),*(undefined2 *)(param_1 + 0x10)

                        );

    if (iVar1 == 0) {

      wm_leave_room();

      wm_set_state(0xc);

      return;

    }

    if (*DAT_020137bc/*0x023909D8*/ == 0) {

      xfer_grant_next();

    }

  }

  return;

}





/* xfer_reset @ 0x0236C2E0 */



void xfer_reset(void)



{

  undefined4 uVar1;

  

  uVar1 = bios_irq_disable();

  *DAT_02013814/*0x0239099C*/ = (short)DAT_02013810;

  *DAT_02013818/*0x023909B0*/ = 0;

  *DAT_0201381c/*0x023909D8*/ = 0;

  *DAT_02013820/*0x023909A0*/ = 0;

  *DAT_02013824/*0x023909C0*/ = 0;

  *DAT_02013828/*0x023909CC*/ = 0;

  xfer_queue_reset(DAT_0201382c/*0x023909E0*/);

  xfer_queue_reset(DAT_02013830/*0x023909F0*/);

  bios_irq_enable(uVar1);

  WM_SetPortCallback(0xd,DAT_02013834/*0x0236C125*/,0);

  WM_SetPortCallback(0xe,DAT_02013838/*0x0236BF71*/,0);

  return;

}





/* xfer_set_recv_callback @ 0x0236C35C */



void xfer_set_recv_callback(undefined4 param_1)



{

  bios_irq_disable();

  *DAT_02013854/*0x023909DC*/ = param_1;

  bios_irq_enable();

  return;

}





/* xfer_send @ 0x0236C378 */



undefined4 xfer_send(undefined4 param_1,undefined4 param_2)



{

  undefined4 uVar1;

  int iVar2;

  

  uVar1 = bios_irq_disable();

  iVar2 = xfer_can_send();

  if (iVar2 != 0) {

    *DAT_020138a8/*0x023909B0*/ = 1;

    *DAT_020138ac/*0x023909C8*/ = param_2;

    *DAT_020138b0/*0x023909C4*/ = param_1;

    *DAT_020138b4/*0x023909B8*/ = 0;

    *DAT_020138b8/*0x023909BC*/ = 0xffffffff;

    xfer_send_request();

    bios_irq_enable(uVar1);

    return 1;

  }

  bios_irq_enable(uVar1);

  return 0;

}





/* xfer_can_send @ 0x0236C3DC */



undefined4 xfer_can_send(void)



{

  int iVar1;

  

  iVar1 = wm_get_state();

  if (((iVar1 == 6) || (iVar1 = wm_get_state(), iVar1 == 7)) && (*DAT_020138e8/*0x023909B0*/ == 0)) {

    return 1;

  }

  return 0;

}





/* xfer_free @ 0x0236C40C */



void xfer_free(void)



{

  WM_SetPortCallback(0xd,0,0);

  WM_SetPortCallback(0xe,0,0);

  xfer_queue_free(DAT_02013944/*0x023909E0*/);

  xfer_queue_free(DAT_02013948/*0x023909F0*/);

  if ((code *)*DAT_0201394c/*0x02390764*/ != (code *)0x0) {

    (*(code *)*DAT_0201394c)(*DAT_02013950/*0x023909AC*/);

    (*(code *)*DAT_0201394c)(*DAT_02013954/*0x023909A8*/);

    (*(code *)*DAT_0201394c)(*DAT_02013958/*0x023909D4*/);

    (*(code *)*DAT_0201394c)(*DAT_0201395c/*0x023909D0*/);

  }

  return;

}





/* xfer_alloc @ 0x0236C480 */



void xfer_alloc(undefined4 param_1)



{

  undefined4 uVar1;

  

  *DAT_020139f4/*0x023909B0*/ = 0;

  *DAT_020139f8/*0x023909D8*/ = 0;

  *DAT_02013a00/*0x0239099C*/ = (short)DAT_020139fc;

  *DAT_02013a04/*0x023909A0*/ = 0;

  *DAT_02013a08/*0x023909DC*/ = 0;

  *DAT_02013a0c/*0x023909BC*/ = 0xffffffff;

  if ((code *)*DAT_02013a10/*0x02390774*/ != (code *)0x0) {

    uVar1 = (*(code *)*DAT_02013a10)(param_1,0x20);

    *DAT_02013a14/*0x023909D0*/ = uVar1;

    uVar1 = (*(code *)*DAT_02013a10)(0xc0,0x20);

    *DAT_02013a18/*0x023909D4*/ = uVar1;

    uVar1 = (*(code *)*DAT_02013a10)(0xc0,0x20);

    *DAT_02013a1c/*0x023909A8*/ = uVar1;

    uVar1 = (*(code *)*DAT_02013a10)(0xc0,0x20);

    *DAT_02013a20/*0x023909AC*/ = uVar1;

  }

  *DAT_02013a24/*0x023909A4*/ = 0xc0;

  xfer_queue_init(DAT_02013a28/*0x023909F0*/,0x14,0x40);

  xfer_queue_init(DAT_02013a2c/*0x023909E0*/,*DAT_02013a24,0x40);

  WM_SetPortCallback(0xd,DAT_02013a30/*0x0236C125*/,0);

  WM_SetPortCallback(0xe,DAT_02013a34/*0x0236BF71*/,0);

  return;

}





/* mp_send_callback @ 0x0236C558 */



void mp_send_callback(int param_1)



{

  if (*(short *)(param_1 + 2) == 0) {

    *DAT_02013a70/*0x02390A00*/ = 0;

    if (*(code **)(param_1 + 0x18) != (code *)0x0) {

      (**(code **)(param_1 + 0x18))();

    }

    if (*DAT_02013a70 == 0) {

      mp_send_next();

      return;

    }

  }

  else {

    wm_set_state(0xc);

  }

  return;

}





/* mp_send_next @ 0x0236C594 */



void mp_send_next(void)



{

  int ctx;

  undefined4 local_14;

  undefined4 local_10;

  undefined2 local_a;

  undefined2 local_8;

  undefined2 local_6;

  

  ctx = xfer_queue_empty(DAT_02013ac4/*0x02390A04*/);

  if (ctx == 0) {

    bios_strlen16(&local_14,0,0x10);

    xfer_queue_get(DAT_02013ac4,&local_14,0x10);

    ctx = WM_SetMPDataToPortEx(DAT_02013ac8/*0x0236C559*/,local_10,local_14,local_8,local_6,local_a,2);

    if ((ctx == 2) || (ctx == 7)) {

      *DAT_02013acc/*0x02390A00*/ = 1;

    }

  }

  return;

}





/* mp_send @ 0x0236C5F0 */



undefined4

mp_send(undefined2 param_1,undefined4 param_2,undefined2 param_3,int param_4,

                undefined4 param_5)



{

  int iVar1;

  uint uVar2;

  int iVar3;

  undefined4 local_28;

  undefined4 local_24;

  undefined2 local_20;

  undefined2 local_1e;

  undefined2 local_1c;

  undefined2 local_1a;

  

  iVar3 = 0;

  local_20 = 0;

  local_28 = param_2;

  local_1e = param_1;

  local_1c = param_3;

  if (param_4 == 1) {

    local_1a = 1;

    local_24 = param_5;

    ctx = xfer_queue_put(DAT_02013b50/*0x02390A04*/,&local_28,0x10);

    if (ctx == 0) {

      wm_set_state(0xc);

    }

  }

  else {

    uVar2 = 1;

    do {

      local_1a = (undefined2)(7 << (uVar2 & 0xff));

      if (ctx == 4) {

        local_24 = param_5;

      }

      else {

        local_24 = 0;

      }

      iVar1 = xfer_queue_put(DAT_02013b50,&local_28,0x10);

      if (iVar1 == 0) {

        wm_leave_room();

        wm_set_state(0xc);

      }

      uVar2 = uVar2 + 3;

      ctx = ctx + 1;

    } while (ctx < 5);

  }

  if (*DAT_02013b54/*0x02390A00*/ == 0) {

    mp_send_next();

  }

  return 1;

}





/* mp_send_idle @ 0x0236C678 */



undefined4 mp_send_idle(void)



{

  int ctx;

  

  ctx = xfer_queue_empty(DAT_02013b80/*0x02390A04*/);

  if ((ctx != 0) && (*DAT_02013b84/*0x02390A00*/ == 0)) {

    return 1;

  }

  return 0;

}





/* mp_send_reset @ 0x0236C6A8 */



void mp_send_reset(void)



{

  *DAT_02013b94/*0x02390A00*/ = 0;

                    /* WARNING: Could not recover jumptable at 0x02013b92. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02013b9c/*0x0236B9E1*/)(DAT_02013b98/*0x02390A04*/);

  return;

}





/* mp_send_free @ 0x0236C6C0 */



void mp_send_free(void)



{

                    /* WARNING: Could not recover jumptable at 0x02013ba4. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02013bac/*0x0236BAC9*/)(DAT_02013ba8/*0x02390A04*/);

  return;

}





/* mp_send_init @ 0x0236C6D0 */



void mp_send_init(void)



{

  *DAT_02013bc0/*0x02390A00*/ = 0;

                    /* WARNING: Could not recover jumptable at 0x02013bbe. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02013bc8/*0x0236BAE9*/)(DAT_02013bc4/*0x02390A04*/,0x10,0x40);

  return;

}





/* dl_boot_downloaded @ 0x0236C6F4 */



void dl_boot_downloaded(void)



{

  undefined2 *puVar1;

  

  *DAT_02013c00 = 0;

  puVar1 = DAT_02013c04;

  *DAT_02013c04 = 2;

  bios_memcpy(DAT_02013c08/*0x023FE800*/,puVar1 + 1,0x3c);

  bios_sjis_to_utf16(1,1,0);

  return;

}





/* rtc_is_leap_year @ 0x0236C72C */



undefined4 rtc_is_leap_year(uint param_1)



{

  if (((param_1 & 3) == 0) && (param_1 != 100)) {

    return 1;

  }

  return 0;

}





/* rtc_days_in_month @ 0x0236C744 */



undefined4 rtc_days_in_month(undefined4 param_1,int param_2)



{

  int iVar1;

  undefined4 uVar2;

  

  uVar2 = 0x1f;

  if (param_2 == 2) {

    iVar1 = rtc_is_leap_year();

    if (iVar1 == 0) {

      uVar2 = 0x1c;

    }

    else {

      uVar2 = 0x1d;

    }

  }

  else if ((((param_2 == 4) || (param_2 == 6)) || (param_2 == 9)) || (param_2 == 0xb)) {

    uVar2 = 0x1e;

  }

  return uVar2;

}





/* rtc_to_seconds @ 0x0236C778 */



int rtc_to_seconds(int *param_1,int *param_2)



{

  int iVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  uint uVar5;

  int iVar6;

  int iVar7;

  

  iVar7 = 0;

  iVar1 = param_2[2];

  iVar4 = param_2[1];

  iVar3 = *param_2;

  iVar6 = param_1[2] + -1;

  uVar5 = 1;

  if (1 < (uint)param_1[1]) {

    do {

      iVar2 = rtc_days_in_month(*param_1,uVar5);

      iVar6 = iVar6 + iVar2;

      uVar5 = uVar5 + 1;

    } while (uVar5 < (uint)param_1[1]);

  }

  iVar2 = *param_1;

  if (iVar2 != 0) {

    iVar7 = (iVar2 - 1U >> 2) + 1;

  }

  return iVar1 + (iVar4 + iVar3 * 0x3c) * 0x3c +

         DAT_02013cc4 * (iVar6 + iVar7 + DAT_02013cc0 * iVar2);

}





/* rtc_offset_for @ 0x0236C7E8 */



longlong rtc_offset_for(undefined4 *param_1,undefined4 param_2)



{

  longlong lVar1;

  longlong lVar2;

  uint local_30 [4];

  undefined1 auStack_20 [8];

  undefined4 local_18;

  

  bios_wifi_connect(local_30,auStack_20);

  bios_wifi_scan(param_1,param_2);

  local_18 = 0;

  if ((local_30[0] < *DAT_02013d30/*FW_YEAR*/) && ((int)((uint)*DAT_02013d34/*FW_LANG_FLAGS*/ << 0x11) < 0)) {

    local_30[0] = local_30[0] + 100;

  }

  *DAT_02013d30 = (byte)*param_1;

  lVar1 = rtc_to_seconds(local_30,auStack_20);

  lVar2 = rtc_to_seconds(param_1,param_2);

  return (lVar2 + *DAT_02013d38/*FW_RTC_OFF*/) - lVar1;

}





/* settings_clear_owner @ 0x0236C85C */



void settings_clear_owner(void)



{

  int fw_settings_base;

  

  bios_memset16(0,DAT_02013d90/*FW_VERSION*/ + 2,0x50);

  fw_settings_base = DAT_02013d90;

  *(undefined1 *)(DAT_02013d90 + 3) = 1;

  *(undefined1 *)(fw_settings_base + 4) = 1;

  *(ushort *)(fw_settings_base + 100) = *(ushort *)(fw_settings_base + 100) & (ushort)DAT_02013d94;

  *(ushort *)(fw_settings_base + 100) = *(ushort *)(fw_settings_base + 100) & (ushort)DAT_02013d98;

  *(ushort *)(fw_settings_base + 100) = *(ushort *)(fw_settings_base + 100) & (ushort)DAT_02013d9c;

  return;

}





/* acsign_compare @ 0x0236C8C0 */



undefined4 acsign_compare(char *param_1,char *param_2)



{

  char cVar1;

  char cVar2;

  int i;

  

  if (param_1 == (char *)0x0) {

    return 0;

  }

  if (param_2 != (char *)0x0) {

    i = 0;

    do {

      cVar1 = *param_1;

      param_1 = param_1 + 1;

      cVar2 = *param_2;

      param_2 = param_2 + 1;

      if (cVar1 != cVar2) {

        return 0;

      }

      i = i + 1;

    } while (i < 0x14);

    return 1;

  }

  return 0;

}





/* acsign_digest @ 0x0236C8F8 */



undefined4

acsign_digest(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,

            undefined4 param_7)



{

  undefined1 auStack_bc [20];

  undefined1 auStack_a8 [20];

  undefined1 auStack_94 [20];

  undefined1 local_80;

  undefined1 local_7f;

  undefined1 local_7e;

  undefined1 local_7d;

  undefined1 auStack_7c [104];

  

  if (param_1 == 0) {

    return 0;

  }

  if (param_2 == 0) {

    return 0;

  }

  if ((param_3 == 0) || (param_4 == 0)) {

    return 0;

  }

  if ((param_5 != 0) && (param_6 != 0)) {

    acsign_sha1_init(auStack_7c);

    acsign_sha1_update(auStack_7c,param_2,DAT_02013eac);

    acsign_sha1_final(auStack_bc,auStack_7c);

    acsign_sha1_init(auStack_7c);

    acsign_sha1_update(auStack_7c,param_3,param_4);

    acsign_sha1_final(auStack_a8,auStack_7c);

    acsign_sha1_init(auStack_7c);

    acsign_sha1_update(auStack_7c,param_5,param_6);

    acsign_sha1_final(auStack_94,auStack_7c);

    local_80 = (undefined1)param_7;

    local_7f = (undefined1)((uint)param_7 >> 8);

    local_7e = (undefined1)((uint)param_7 >> 0x10);

    local_7d = (undefined1)((uint)param_7 >> 0x18);

    acsign_sha1_init(auStack_7c);

    acsign_sha1_update(auStack_7c,auStack_bc,0x40);

    acsign_sha1_final(param_1,auStack_7c);

    return 1;

  }

  return 0;

}





/* acsign_decrypt @ 0x0236C9D0 */



undefined4 acsign_decrypt(int param_1,int param_2,int param_3)



{

  undefined4 uVar1;

  int iVar2;

  undefined4 local_278;

  undefined4 local_274;

  int local_270;

  undefined4 local_26c;

  undefined1 auStack_268 [20];

  undefined1 auStack_254 [20];

  undefined1 auStack_240 [20];

  undefined1 auStack_22c [20];

  undefined1 auStack_218 [256];

  undefined1 auStack_118 [260];

  

  uVar1 = 0;

  local_274 = 0;

  local_270 = 0;

  local_26c = DAT_02013fcc;

  if (((param_1 != 0) && (param_2 != 0)) && (param_3 != 0)) {

    acsign_heap_init();

    acsign_memset(auStack_218,0,DAT_02013fd0);

    acsign_memset(auStack_118,0,DAT_02013fd0);

    iVar2 = BN_CTX_new();

    acsign_bn_init(auStack_268);

    acsign_bn_init(auStack_254);

    acsign_bn_init(auStack_240);

    acsign_bn_init(auStack_22c);

    BN_bin2bn(param_2,0x80,auStack_268);

    BN_bin2bn(&local_26c,3,auStack_240);

    BN_bin2bn(param_3,0x80,auStack_22c);

    BN_mod_exp(auStack_254,auStack_268,auStack_240,auStack_22c,iVar2);

    uVar1 = BN_bn2bin(auStack_254,auStack_218);

    BN_free(auStack_268);

    BN_free(auStack_254);

    BN_free(auStack_240);

    BN_free(auStack_22c);

    if (iVar2 != 0) {

      BN_CTX_free(iVar2);

    }

    iVar2 = acsign_unpad(auStack_118,&local_278,auStack_218,uVar1,0x80);

    if (iVar2 == 0) {

      return 0;

    }

    iVar2 = ParseSignHash(auStack_118,local_278,0,0,&local_274,&local_270);

    if (iVar2 == 0) {

      return 0;

    }

    if (local_270 != 0x14) {

      return 0;

    }

    acsign_memcpy(param_1,local_274,0x14);

    uVar1 = 1;

  }

  return uVar1;

}





/* ParseSignHash @ 0x0236CAF4 */



undefined4

ParseSignHash(int param_1,uint param_2,int *param_3,uint *param_4,int *param_5,uint *param_6)



{

  int iVar1;

  uint local_20;

  int local_10;

  uint local_c;

  int *piStack_8;

  uint *puStack_4;

  

  local_10 = param_1;

  local_c = param_2;

  piStack_8 = param_3;

  puStack_4 = param_4;

  iVar1 = ASN1Skip(&local_10,&local_c,0x30,0);

  if (iVar1 == 0) {

    return 0;

  }

  iVar1 = ASN1Skip(&local_10,&local_c,0x30,0);

  if (iVar1 == 0) {

    return 0;

  }

  iVar1 = ASN1Skip(&local_10,&local_c,6,&local_20);

  if (iVar1 == 0) {

    return 0;

  }

  if (param_3 != (int *)0x0) {

    *param_3 = local_10;

  }

  if (param_4 != (uint *)0x0) {

    *param_4 = local_20;

  }

  local_10 = local_10 + local_20;

  if (local_c < local_20) {

    return 0;

  }

  local_c = local_c - local_20;

  iVar1 = ASN1Skip(&local_10,&local_c,5,&local_20);

  if (iVar1 == 0) {

    return 0;

  }

  local_10 = local_10 + local_20;

  if (local_c < local_20) {

    return 0;

  }

  local_c = local_c - local_20;

  iVar1 = ASN1Skip(&local_10,&local_c,4,&local_20);

  if (iVar1 == 0) {

    return 0;

  }

  if (param_5 != (int *)0x0) {

    *param_5 = local_10;

  }

  if (param_6 != (uint *)0x0) {

    *param_6 = local_20;

  }

  return 1;

}





/* ASN1Skip @ 0x0236CBF8 */



undefined4 ASN1Skip(undefined4 *param_1,int *param_2,uint param_3,uint *param_4)



{

  byte bVar1;

  byte *pbVar2;

  uint uVar3;

  uint uVar4;

  int iVar5;

  byte *pbVar6;

  uint uVar7;

  

  pbVar2 = (byte *)*param_1;

  iVar5 = *param_2;

  uVar4 = 0;

  if (*pbVar2 != param_3) {

    return 0;

  }

  if (iVar5 != 0) {

    uVar3 = iVar5 - 1;

    bVar1 = pbVar2[1];

    if ((bVar1 & 0x80) == 0) {

      pbVar6 = pbVar2 + 2;

      if (uVar3 == 0) {

        return 0;

      }

      iVar5 = iVar5 + -2;

      uVar4 = (uint)bVar1;

    }

    else {

      uVar7 = bVar1 & 0x7f;

      if (uVar3 < uVar7 + 1) {

        return 0;

      }

      iVar5 = uVar3 - uVar7;

      if (param_4 == (uint *)0x0) {

        pbVar6 = pbVar2 + 1 + uVar7;

      }

      else {

        pbVar6 = pbVar2 + 2;

        do {

          uVar4 = uVar4 * 0x80 + (pbVar2[2] & 0x7f);

          uVar7 = uVar7 - 1 & 0xff;

        } while (uVar7 != 0);

      }

    }

    *param_1 = pbVar6;

    *param_2 = iVar5;

    if (param_4 != (uint *)0x0) {

      *param_4 = uVar4;

    }

    return 1;

  }

  return 0;

}





/* acsign_unpad @ 0x0236CC98 */



undefined4 acsign_unpad(char *param_1,int *param_2,char *param_3,uint param_4,uint param_5)



{

  char cVar1;

  char *pcVar2;

  char *pcVar3;

  int i;

  

  if (param_5 <= param_4) {

    return 0;

  }

  if (param_4 < 10) {

    return 0;

  }

  pcVar3 = param_3 + param_4;

  if (*param_3 != '\x01') {

    return 0;

  }

  param_3 = param_3 + 1;

  i = 0;

  do {

    cVar1 = *param_3;

    param_3 = param_3 + 1;

    if (cVar1 != -1) {

      return 0;

    }

    i = i + 1;

  } while (i < 8);

  for (; (param_3 != pcVar3 && (*param_3 == -1)); param_3 = param_3 + 1) {

  }

  if (param_3 == pcVar3) {

    return 0;

  }

  pcVar2 = param_3 + 1;

  if (*param_3 != '\0') {

    return 0;

  }

  *param_2 = (int)pcVar3 - (int)pcVar2;

  for (; pcVar2 != pcVar3; pcVar2 = pcVar2 + 1) {

    *param_1 = *pcVar2;

    param_1 = param_1 + 1;

  }

  return 1;

}





/* BN_mod_exp_mont @ 0x0236CD18 */



undefined4

data_process_2(undefined4 *param_1,int *param_2,undefined4 *param_3,int *param_4,int *param_5,

            int param_6)



{

  byte bVar1;

  int iVar2;

  uint uVar3;

  int *piVar4;

  int *piVar5;

  int iVar6;

  undefined4 uVar7;

  undefined4 uVar8;

  int iVar9;

  int iVar10;

  uint uVar11;

  byte *pbVar12;

  undefined4 *puVar13;

  int *piVar14;

  int iVar15;

  int *piVar16;

  int iVar17;

  int *piVar18;

  int iVar19;

  undefined4 local_94;

  int *local_84;

  int local_70;

  undefined4 *local_6c;

  int local_68;

  byte *local_58;

  int local_54 [16];

  

  local_94 = 0;

  local_58 = (byte *)0x0;

  local_6c = (undefined4 *)0x0;

  local_68 = 0;

  if ((*(uint *)*param_4 & 1) == 0) {

    return 0;

  }

  iVar2 = *param_5;

  if ((param_2[1] == 0) || ((param_2[1] == 1 && (*(int *)*param_2 == 0)))) {

    BN_set_word(param_1,0);

    return 1;

  }

  iVar9 = param_3[1];

  if ((iVar9 == 0) || ((iVar9 == 1 && (*(int *)*param_3 == 0)))) {

    BN_set_word(param_1,1);

    return 1;

  }

  if ((iVar9 == 1) && (*(int *)*param_3 == 1)) {

    BN_copy(param_1,param_2);

    return 1;

  }

  local_70 = param_6;

  if ((param_6 != 0) ||

     ((local_70 = BN_MONT_CTX_new(), local_70 != 0 &&

      (iVar9 = BN_MONT_CTX_set_word(local_70,param_4,param_5), iVar9 != 0)))) {

    local_6c = *(undefined4 **)((int)param_5 + DAT_02014618);

    iVar9 = BN_gen_exp_bits(param_3,&local_58,0,param_5);

    if (iVar9 != 0) {

      *param_5 = *param_5 + 1;

      uVar3 = (uint)local_58[3];

      iVar9 = bios_div(local_58[2] + 0x3f);

      local_58 = local_58 + 4;

      iVar15 = *(int *)(local_70 + 0x24);

      if ((param_2[1] != iVar15) ||

         (i = (iVar15 + -1) * 4, local_84 = param_2,

         *(uint *)(*param_4 + i) <= *(uint *)(*param_2 + i))) {

        if (param_2[1] < iVar15) {

          i = *param_5;

          *param_5 = i + 1;

          local_84 = param_5 + i * 5 + 1;

          local_84[1] = param_2[1];

          bn_zexpand(local_84,iVar15);

          i = 0;

          if (0 < param_2[1]) {

            iVar6 = 0;

            do {

              *(undefined4 *)(*local_84 + iVar6) = *(undefined4 *)(*param_2 + iVar6);

              iVar6 = iVar6 + 4;

              i = i + 1;

            } while (i < param_2[1]);

          }

        }

        else {

          i = *param_5;

          *param_5 = i + 1;

          local_84 = param_5 + i * 5 + 1;

          i = BN_mod(local_84,param_2,param_4,param_5);

          if (i == 0) goto LAB_02014698;

          bn_zexpand(local_84,iVar15);

        }

      }

      iVar9 = bios_div(iVar9 * param_3[1] * 2 + 7,4);

      iVar9 = iVar15 * uVar3 + iVar9;

      i = *param_5;

      *param_5 = i + 1;

      piVar4 = param_5 + i * 5 + 1;

      i = *param_5;

      *param_5 = i + 1;

      piVar14 = param_5 + i * 5 + 1;

      i = *param_5;

      *param_5 = i + 1;

      piVar16 = param_5 + i * 5 + 1;

      i = *param_5;

      *param_5 = i + 1;

      piVar18 = param_5 + i * 5 + 1;

      k = param_1;

      if ((int)param_1[2] < iVar15) {

        k = (undefined4 *)bn_expand2(param_1,iVar15);

      }

      if (k != (undefined4 *)0x0) {

        piVar5 = piVar14;

        if (iVar15 * 4 - piVar14[2] != 0 && piVar14[2] <= iVar15 * 4) {

          piVar5 = (int *)bn_expand2(piVar14);

        }

        if (piVar5 != (int *)0x0) {

          i = iVar15 * 2;

          piVar5 = piVar16;

          if (i - piVar16[2] != 0 && piVar16[2] <= i) {

            piVar5 = (int *)bn_expand2(piVar16,i);

          }

          if (piVar5 != (int *)0x0) {

            piVar5 = piVar4;

            if (piVar4[2] < iVar9) {

              piVar5 = (int *)bn_expand2(piVar4,iVar9);

            }

            if (piVar5 != (int *)0x0) {

              piVar5 = piVar18;

              if (piVar18[2] < i) {

                piVar5 = (int *)bn_expand2(piVar18,i);

              }

              if (piVar5 != (int *)0x0) {

                iVar9 = *piVar14;

                iVar6 = *piVar16;

                iVar19 = *piVar18;

                uVar7 = *(undefined4 *)(local_70 + 0x48);

                uVar8 = *(undefined4 *)(local_70 + 0x20);

                local_54[0] = *piVar4;

                bn_mul_normal(iVar19,*local_84,iVar15,*(undefined4 *)(local_70 + 0xc),iVar15);

                bn_from_montgomery_words(local_54[0],iVar19,uVar8,iVar15,uVar7);

                if (1 < uVar3) {

                  bn_sqr_normal(iVar19,local_54[0],iVar15,iVar9);

                  bn_from_montgomery_words(iVar9,iVar19,uVar8,iVar15,uVar7);

                  j = 1;

                  if (1 < uVar3) {

                    piVar4 = local_54;

                    do {

                      piVar4 = piVar4 + 1;

                      *piVar4 = local_54[j + -1] + iVar15 * 4;

                      bn_mul_normal(iVar19,local_54[j + -1],iVar15,iVar9,iVar15);

                      bn_from_montgomery_words(*piVar4,iVar19,uVar8,iVar15,uVar7);

                      j = j + 1;

                    } while (j < (int)uVar3);

                  }

                }

                uVar11 = (uint)*local_58;

                pbVar12 = local_58 + 2;

                uVar3 = (uint)local_58[1];

                if ((uVar3 == 0xff) && (uVar11 == 0)) {

                  j = 0xff;

                  bVar1 = *pbVar12;

                  local_58 = local_58 + 3;

                  while ((uVar11 = (uint)bVar1, *local_58 == 0xff && (uVar11 == 0))) {

                    j = j + DAT_0201461c;

                    bVar1 = local_58[1];

                    local_58 = local_58 + 2;

                  }

                  uVar3 = j + *local_58 + 1;

                  pbVar12 = local_58 + 1;

                }

                local_58 = pbVar12;

                acsign_memcpy(iVar6,local_54[(int)uVar11 >> 1],iVar15 << 2);

                while (uVar3 != 0) {

                  if (local_6c != (undefined4 *)0x0) {

                    j = (*(code *)*local_6c)(local_6c,0xff,local_68);

                    local_68 = local_68 + 1;

                    if (j != 0) goto LAB_02014698;

                  }

                  if ((*(uint *)((int)param_5 + DAT_02014620) & DAT_02014624) != 0)

                  goto LAB_02014698;

                  j = 0;

                  if (0 < (int)uVar3) {

                    do {

                      bn_sqr_normal(iVar19,iVar6,iVar15,iVar9);

                      bn_from_montgomery_words(iVar6,iVar19,uVar8,iVar15,uVar7);

                      j = j + 1;

                    } while (j < (int)uVar3);

                  }

                  uVar11 = (uint)*local_58;

                  pbVar12 = local_58 + 2;

                  uVar3 = (uint)local_58[1];

                  if ((uVar3 == 0xff) && (uVar11 == 0)) {

                    j = 0xff;

                    bVar1 = *pbVar12;

                    local_58 = local_58 + 3;

                    while ((uVar11 = (uint)bVar1, *local_58 == 0xff && (uVar11 == 0))) {

                      j = j + DAT_0201461c;

                      bVar1 = local_58[1];

                      local_58 = local_58 + 2;

                    }

                    uVar3 = j + *local_58 + 1;

                    pbVar12 = local_58 + 1;

                  }

                  local_58 = pbVar12;

                  if ((uVar11 == 0) && (uVar3 == 0)) break;

                  if ((uVar3 == 0) && (uVar11 == 1)) {

                    bn_mul_normal(iVar19,iVar6,iVar15,*local_84,iVar15);

                    bn_from_montgomery_words(*param_1,iVar19,uVar8,iVar15,uVar7);

                    goto LAB_0201467e;

                  }

                  bn_mul_normal(iVar19,iVar6,iVar15,local_54[(int)uVar11 >> 1],iVar15);

                  bn_from_montgomery_words(iVar6,iVar19,uVar8,iVar15,uVar7);

                }

                if (iVar15 < i) {

                  k = (undefined4 *)(iVar6 + iVar15 * 4);

                  iVar9 = iVar15;

                  do {

                    *k = 0;

                    k = k + 1;

                    iVar9 = iVar9 + 1;

                  } while (iVar9 < i);

                }

                bn_from_montgomery_words(*param_1,iVar6,uVar8,iVar15,uVar7);

LAB_0201467e:

                if ((*(uint *)((int)param_5 + DAT_020146d4) & DAT_020146d8) == 0) {

                  param_1[1] = iVar15;

                  bn_fix_top();

                  local_94 = 1;

                }

              }

            }

          }

        }

      }

    }

  }

LAB_02014698:

  if ((local_6c != (undefined4 *)0x0) &&

     (iVar9 = (*(code *)*local_6c)(local_6c,0xff,0xffffffff), iVar9 != 0)) {

    local_94 = 0;

  }

  if ((param_6 == 0) && (local_70 != 0)) {

    BN_MONT_CTX_free();

  }

  *param_5 = iVar2;

  return local_94;

}





/* BN_mod_exp_recp @ 0x0236D1FC */



undefined4

data_process_3(undefined4 param_1,undefined4 *param_2,undefined4 *param_3,undefined4 param_4,

            int *param_5)



{

  bool bVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  int iVar5;

  uint uVar6;

  undefined1 *puVar7;

  int iVar8;

  undefined4 local_1a0;

  uint local_19c;

  int local_194;

  undefined1 auStack_18c [52];

  undefined1 auStack_158 [20];

  undefined1 auStack_144 [304];

  

  local_1a0 = 0;

  local_194 = 0;

  iVar2 = BN_num_bits(param_3);

  if ((param_2[1] == 0) || ((param_2[1] == 1 && (*(int *)*param_2 == 0)))) {

    BN_set_word(param_1,0);

    return 1;

  }

  iVar5 = param_3[1];

  if ((iVar5 == 0) || ((iVar5 == 1 && (*(int *)*param_3 == 0)))) {

    BN_set_word(param_1,1);

    return 1;

  }

  if ((iVar5 == 1) && (*(int *)*param_3 == 1)) {

    BN_copy(param_1,param_2);

    return 1;

  }

  BN_RECP_CTX_init(auStack_18c);

  iVar5 = BN_RECP_CTX_set(auStack_18c,param_4,param_5);

  if (0 < iVar5) {

    acsign_bn_init(auStack_158);

    local_194 = 1;

    iVar5 = *param_5;

    *param_5 = iVar5 + 1;

    iVar3 = BN_mod(auStack_158,param_2,param_4,param_5);

    if ((iVar3 != 0) &&

       (iVar3 = BN_mod_mul_reciprocal(param_5 + iVar5 * 5 + 1,auStack_158,auStack_158,auStack_18c,param_5),

       iVar3 != 0)) {

      if (i < 0x12) {

        local_19c = 1;

      }

      else if (i < DAT_02014920) {

        if (i < 0x80) {

          local_19c = 3;

        }

        else {

          local_19c = 4;

        }

      }

      else {

        local_19c = 5;

      }

      iVar3 = 1;

      iVar8 = 1 << (local_19c - 1 & 0xff);

      if (1 < iVar8) {

        puVar7 = auStack_144;

        do {

          acsign_bn_init(puVar7);

          iVar4 = BN_mod_mul_reciprocal(puVar7,auStack_158 + (iVar3 + -1) * 0x14,param_5 + iVar5 * 5 + 1,

                               auStack_18c,param_5);

          if (iVar4 == 0) goto LAB_020148ea;

          puVar7 = puVar7 + 0x14;

          iVar3 = iVar3 + 1;

        } while (iVar3 < iVar8);

      }

      bVar1 = true;

      i = i + -1;

      iVar5 = BN_set_word(param_1,1);

      local_194 = iVar3;

      if (iVar5 != 0) {

        do {

          while (iVar5 = BN_is_bit_set(param_3,i), iVar5 == 0) {

            if ((!bVar1) &&

               (iVar5 = BN_mod_mul_reciprocal(param_1,param_1,param_1,auStack_18c,param_5), iVar5 == 0))

            goto LAB_020148ea;

            if (i == 0) goto LAB_020148e6;

            i = i + -1;

          }

          uVar6 = 1;

          iVar5 = 0;

          iVar3 = 1;

          if (1 < local_19c) {

            do {

              if (i - iVar3 < 0) break;

              iVar8 = BN_is_bit_set(param_3);

              if (iVar8 != 0) {

                uVar6 = uVar6 << (iVar3 - iVar5 & 0xffU) | 1;

                iVar5 = iVar3;

              }

              iVar3 = iVar3 + 1;

            } while (iVar3 < (int)local_19c);

          }

          if ((!bVar1) && (iVar3 = 0, 0 < iVar5 + 1)) {

            do {

              iVar8 = BN_mod_mul_reciprocal(param_1,param_1,param_1,auStack_18c,param_5);

              if (iVar8 == 0) goto LAB_020148ea;

              iVar3 = iVar3 + 1;

            } while (iVar3 < iVar5 + 1);

          }

          iVar3 = BN_mod_mul_reciprocal(param_1,param_1,auStack_158 + ((int)uVar6 >> 1) * 0x14,auStack_18c,

                               param_5);

          if (iVar3 == 0) goto LAB_020148ea;

          i = i - (iVar5 + 1);

          bVar1 = false;

        } while (-1 < i);

LAB_020148e6:

        local_1a0 = 1;

      }

    }

  }

LAB_020148ea:

  *param_5 = *param_5 + -1;

  i = 0;

  if (0 < local_194) {

    puVar7 = auStack_158;

    do {

      BN_clear_free(puVar7);

      puVar7 = puVar7 + 0x14;

      i = i + 1;

    } while (i < local_194);

  }

  BN_RECP_CTX_free(auStack_18c);

  return local_1a0;

}





/* bn_div_words @ 0x0236D444 */



uint bn_div_words(uint param_1,uint param_2,uint param_3)



{

  uint uVar1;

  uint uVar2;

  uint uVar3;

  uint uVar4;

  uint uVar5;

  int iVar6;

  uint local_30;

  uint local_2c;

  uint local_24;

  int local_20;

  

  local_24 = 0;

  local_20 = 2;

  if (param_3 == 0) {

    return 0xffffffff;

  }

  uVar1 = BN_num_bits_word();

  if ((uVar1 != 0x20) && ((uint)(1 << (uVar1 & 0xff)) < param_1)) {

    return 0;

  }

  uVar1 = 0x20 - uVar1;

  if (param_3 <= param_1) {

    param_1 = param_1 - param_3;

  }

  local_30 = param_2;

  local_2c = param_3;

  if (uVar1 != 0) {

    local_2c = param_3 << (uVar1 & 0xff);

    param_1 = param_1 << (uVar1 & 0xff) | param_2 >> (0x20 - uVar1 & 0xff);

    local_30 = param_2 << (uVar1 & 0xff);

  }

  uVar1 = local_2c >> 0x10 & DAT_02014a50;

  uVar2 = local_2c & DAT_02014a50;

  while( true ) {

    uVar3 = DAT_02014a50;

    if (param_1 >> 0x10 != uVar1) {

      uVar3 = bios_mod(param_1,uVar1);

    }

    uVar4 = uVar2 * uVar3;

    for (iVar6 = uVar1 * uVar3;

        ((param_1 - iVar6 & DAT_02014a54) == 0 &&

        ((param_1 - iVar6) * 0x10000 + (local_30 >> 0x10 & DAT_02014a50) < uVar4));

        iVar6 = iVar6 - uVar1) {

      uVar4 = uVar4 - uVar2;

      uVar3 = uVar3 - 1;

    }

    uVar5 = uVar2 * uVar3 & DAT_02014a50;

    uVar4 = uVar1 * uVar3 + (uVar2 * uVar3 >> 0x10);

    if (local_30 < uVar5 * 0x10000) {

      uVar4 = uVar4 + 1;

    }

    local_30 = local_30 + uVar5 * -0x10000;

    if (param_1 < uVar4) {

      param_1 = param_1 + local_2c;

      uVar3 = uVar3 - 1;

    }

    local_20 = local_20 + -1;

    if (local_20 == 0) break;

    local_24 = (uVar3 & DAT_02014a50) << 0x10;

    param_1 = (param_1 - uVar4) * 0x10000 | local_30 >> 0x10;

    local_30 = (local_30 & DAT_02014a50) << 0x10;

  }

  return local_24 | uVar3;

}





/* BN_reciprocal @ 0x0236D578 */



undefined4 BN_reciprocal(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)



{

  int iVar1;

  undefined4 uVar2;

  undefined1 auStack_28 [20];

  

  acsign_bn_init(auStack_28);

  BN_set_word(auStack_28,0);

  iVar1 = BN_set_bit(auStack_28,param_3);

  uVar2 = 0xffffffff;

  if (iVar1 != 0) {

    iVar1 = BN_div(param_1,0,auStack_28,param_2,param_4);

    if (iVar1 != 0) {

      uVar2 = param_3;

    }

  }

  BN_free(auStack_28);

  return uVar2;

}





/* BN_div_recp @ 0x0236D5C8 */



undefined4 BN_div_recp(int *param_1,int *param_2,int param_3,int param_4,int *param_5)



{

  bool bVar1;

  int iVar2;

  int *piVar3;

  int iVar4;

  undefined4 uVar5;

  int iVar6;

  undefined4 local_2c;

  int local_28;

  

  local_2c = 0;

  iVar2 = *param_5;

  *param_5 = iVar2 + 1;

  iVar6 = *param_5;

  *param_5 = iVar6 + 1;

  piVar3 = param_5 + iVar6 * 5 + 1;

  if (param_1 == (int *)0x0) {

    iVar6 = *param_5;

    *param_5 = iVar6 + 1;

    param_1 = param_5 + iVar6 * 5 + 1;

  }

  if (param_2 == (int *)0x0) {

    iVar6 = *param_5;

    *param_5 = iVar6 + 1;

    param_2 = param_5 + iVar6 * 5 + 1;

  }

  iVar6 = BN_ucmp(param_3,param_4);

  if (iVar6 < 0) {

    BN_set_word(param_1,0);

    BN_copy(param_2,param_3);

    *param_5 = iVar2;

    return 1;

  }

  iVar6 = BN_num_bits(param_3);

  iVar4 = *(int *)(param_4 + 0x28) * 2;

  if (iVar4 - i == 0 || iVar4 < i) {

    local_28 = bios_div(i + *(int *)(param_4 + 0x28) * -2,2);

  }

  else {

    local_28 = 0;

    i = iVar4;

  }

  iVar4 = bios_div(i,2);

  if (i != *(int *)(param_4 + 0x2c)) {

    uVar5 = BN_reciprocal(param_4 + 0x14,param_4,i,param_5);

    *(undefined4 *)(param_4 + 0x2c) = uVar5;

  }

  i = BN_rshift(param_5 + iVar2 * 5 + 1,param_3,iVar4 - local_28);

  if (((i != 0) &&

      (i = BN_mul(piVar3,param_5 + iVar2 * 5 + 1,param_4 + 0x14,param_5), i != 0)) &&

     (i = BN_rshift(param_1,piVar3,iVar4 + local_28), i != 0)) {

    param_1[3] = 0;

    i = BN_mul(piVar3,param_4,param_1,param_5);

    if ((i != 0) && (i = BN_usub(param_2,param_3,piVar3), i != 0)) {

      param_2[3] = 0;

      iVar4 = BN_ucmp(param_2,param_4);

      i = 0;

      while (-1 < iVar4) {

        if (((2 < i) || (iVar4 = BN_usub(param_2,param_2,param_4), iVar4 == 0)) ||

           (iVar4 = BN_add_word(param_1,1), iVar4 == 0)) goto LAB_02014c3e;

        iVar4 = BN_ucmp(param_2,param_4);

        i = i + 1;

      }

      bVar1 = true;

      if ((param_2[1] != 0) && ((param_2[1] != 1 || (*(int *)*param_2 != 0)))) {

        bVar1 = false;

      }

      if (bVar1) {

        i = 0;

      }

      else {

        i = *(int *)(param_3 + 0xc);

      }

      param_2[3] = i;

      param_1[3] = *(uint *)(param_3 + 0xc) ^ *(uint *)(param_4 + 0xc);

      local_2c = 1;

    }

  }

LAB_02014c3e:

  *param_5 = iVar2;

  return local_2c;

}





/* BN_mod_mul_reciprocal @ 0x0236D770 */



undefined4

BN_mod_mul_reciprocal(undefined4 param_1,int *param_2,int *param_3,undefined4 param_4,int *param_5)



{

  int *piVar1;

  int iVar2;

  undefined4 result;

  

  result = 0;

  iVar2 = *param_5;

  *param_5 = iVar2 + 1;

  piVar1 = param_5 + iVar2 * 5 + 1;

  if (param_3 != (int *)0x0) {

    if (param_2 == param_3) {

      iVar2 = BN_sqr(piVar1,param_2,param_5);

    }

    else {

      iVar2 = BN_mul(piVar1,param_2,param_3,param_5);

    }

    param_2 = piVar1;

    if (iVar2 == 0) goto LAB_02014ca2;

  }

  BN_div_recp(0,param_1,param_2,param_4,param_5);

  result = 1;

LAB_02014ca2:

  *param_5 = *param_5 + -1;

  return result;

}





/* BN_RECP_CTX_set @ 0x0236D7D4 */



undefined4 BN_RECP_CTX_set(int param_1,undefined4 param_2)



{

  undefined4 uVar1;

  

  BN_copy();

  BN_set_word(param_1 + 0x14,0);

  uVar1 = BN_num_bits(param_2);

  *(undefined4 *)(param_1 + 0x28) = uVar1;

  *(undefined4 *)(param_1 + 0x2c) = 0;

  return 1;

}





/* BN_RECP_CTX_free @ 0x0236D800 */



void BN_RECP_CTX_free(void *param_1)



{

  BN_free();

  BN_free((int)param_1 + 0x14);

  if ((*(uint *)((int)param_1 + 0x30) & 1) != 0) {

    acsign_free(param_1);

  }

  return;

}





/* BN_RECP_CTX_init @ 0x0236D828 */



void BN_RECP_CTX_init(int param_1)



{

  acsign_bn_init();

  acsign_bn_init(param_1 + 0x14);

  *(undefined4 *)(param_1 + 0x28) = 0;

  *(undefined4 *)(param_1 + 0x30) = 0;

  return;

}





/* BN_MONT_CTX_free @ 0x0236D844 */



void BN_MONT_CTX_free(void *param_1)



{

  BN_free((int)param_1 + 0xc);

  BN_free((int)param_1 + 0x20);

  BN_free((int)param_1 + 0x34);

  if ((*(uint *)((int)param_1 + 0x4c) & 1) != 0) {

    acsign_free(param_1);

  }

  return;

}





/* BN_MONT_CTX_init @ 0x0236D874 */



void BN_MONT_CTX_init(undefined4 *param_1)



{

  *param_1 = 0;

  param_1[2] = 0;

  acsign_bn_init(param_1 + 3);

  acsign_bn_init(param_1 + 8);

  acsign_bn_init(param_1 + 0xd);

  param_1[0x13] = 0;

  return;

}





/* BN_MONT_CTX_new @ 0x0236D8A0 */



void * BN_MONT_CTX_new(void)



{

  void *pvVar1;

  

  pvVar1 = acsign_alloc(0x50);

  if (pvVar1 == (void *)0x0) {

    return (void *)0x0;

  }

  BN_MONT_CTX_init();

  *(undefined4 *)((int)pvVar1 + 0x4c) = 1;

  return pvVar1;

}





/* BN_MONT_CTX_set_word @ 0x0236D8C8 */



undefined4 BN_MONT_CTX_set_word(undefined4 *param_1,undefined4 *param_2,undefined4 param_3)



{

  int iVar1;

  undefined4 uVar2;

  int iVar3;

  undefined4 uVar4;

  int *local_28;

  int local_24;

  

  if (param_2[1] == 0) {

    return 0;

  }

  iVar1 = BN_copy(param_1 + 8);

  if (iVar1 == 0) {

    return 0;

  }

  acsign_bn_init(&local_28);

  *param_1 = 1;

  iVar1 = BN_num_bits(param_2);

  quotient = bios_div(iVar1 + 0x1f,0x20);

  param_1[2] = quotient;

  iVar1 = BN_set_word(param_1 + 3,0);

  if (iVar1 == 0) {

    return 0;

  }

  iVar1 = BN_set_bit(param_1 + 3,0x20);

  if (iVar1 != 0) {

    uVar4 = *(undefined4 *)*param_2;

    uVar2 = BN_mod_inverse_word(uVar4);

    iVar1 = BN_set_word(&local_28,uVar2);

    if ((iVar1 != 0) && (iVar1 = BN_lshift(&local_28,&local_28,0x20), iVar1 != 0)) {

      if ((local_24 == 0) || ((local_24 == 1 && (*local_28 == 0)))) {

        iVar1 = BN_set_word(&local_28,0xffffffff);

        if (iVar1 == 0) goto LAB_02014ebc;

      }

      else {

        BN_sub_word(&local_28,1);

      }

      if (local_24 < 1) {

        iVar1 = 0;

      }

      else {

        iVar1 = *local_28;

      }

      if (local_24 < 2) {

        i = 0;

      }

      else {

        i = local_28[1];

      }

      uVar2 = bn_div_words(i,iVar1,uVar4);

      param_1[0x12] = uVar2;

      BN_set_word(param_1 + 3,0);

      iVar1 = BN_set_bit(param_1 + 3,param_1[2] << 6);

      if (iVar1 != 0) {

        BN_mod(param_1 + 3,param_1 + 3,param_1 + 8,param_3);

        bn_zexpand(param_1 + 3,param_1[2]);

      }

    }

  }

LAB_02014ebc:

  BN_free(&local_28);

  return 1;

}





/* BN_gen_exp_string @ 0x0236D9EC */



int BN_gen_exp_string(char *param_1,int *param_2,uint param_3)



{

  uint uVar1;

  int iVar2;

  int i;

  uint *puVar4;

  uint uVar5;

  uint uVar6;

  char *pcVar7;

  uint uVar8;

  char *pcVar9;

  uint uVar10;

  char *local_48;

  uint local_44;

  uint local_38;

  uint local_34;

  uint *local_30;

  int local_1c;

  

  local_44 = param_3;

  if (6 < (int)param_3) {

    local_44 = 6;

  }

  iVar2 = *(int *)(DAT_02015040/*0x023739E8*/ + local_44 * 4);

  uVar10 = 0;

  i = bios_div(local_44 + param_2[1] * 0x20 + -1,local_44);

  i = i * 2;

  local_38 = 0;

  param_1[i + 2] = '\0';

  pcVar7 = param_1 + i;

  param_1[i + 1] = '\0';

  uVar1 = DAT_02015044;

  local_1c = param_2[1];

  puVar4 = (uint *)*param_2;

  local_34 = *puVar4;

  local_30 = puVar4 + 1;

  if (1 < local_1c) {

    local_30 = puVar4 + 2;

    local_38 = puVar4[1];

  }

  uVar5 = 0;

  uVar6 = local_34;

  do {

    while( true ) {

      uVar6 = uVar6 & (1 << (local_44 & 0xff)) - 1U;

      uVar8 = (uint)*(byte *)(iVar2 + uVar6);

      if (uVar8 == 0) break;

      uVar5 = uVar5 + uVar8;

      uVar10 = uVar10 + uVar8;

      if (0x1f < uVar10) {

        if (local_1c < 2) break;

        local_1c = local_1c + -1;

        local_34 = local_38;

        if (local_1c < 2) {

          local_38 = 0;

        }

        else {

          local_38 = *local_30;

          local_30 = local_30 + 1;

        }

        uVar10 = uVar10 - 0x20;

      }

      uVar6 = local_34;

      if (uVar10 != 0) {

        uVar6 = local_34 >> (uVar10 & 0xff) | local_38 << (0x20 - uVar10 & 0xff);

      }

    }

    if (uVar6 == 0) goto LAB_0201500c;

    *pcVar7 = (char)uVar5;

    pcVar9 = pcVar7 + -1;

    pcVar7 = pcVar7 + -2;

    *pcVar9 = (char)uVar6;

    if (uVar1 <= uVar5) {

      for (; uVar1 <= uVar5; uVar5 = uVar5 - uVar1) {

        *pcVar7 = -1;

        pcVar9 = pcVar7 + -1;

        pcVar7 = pcVar7 + -2;

        *pcVar9 = '\0';

      }

    }

    uVar10 = uVar10 + local_44;

    if (0x1f < uVar10) {

      if (local_1c < 2) {

LAB_0201500c:

        iVar2 = 2;

        local_48 = param_1;

        for (pcVar7 = pcVar7 + 1; (*pcVar7 != '\0' || (pcVar7[1] != '\0')); pcVar7 = pcVar7 + 2) {

          *local_48 = *pcVar7;

          local_48[1] = pcVar7[1];

          local_48 = local_48 + 2;

          iVar2 = iVar2 + 2;

        }

        *local_48 = '\0';

        local_48[1] = '\0';

        return iVar2;

      }

      local_1c = local_1c + -1;

      local_34 = local_38;

      if (local_1c < 2) {

        local_38 = 0;

      }

      else {

        local_38 = *local_30;

        local_30 = local_30 + 1;

      }

      uVar10 = uVar10 - 0x20;

    }

    uVar5 = local_44;

    uVar6 = local_34;

    if (uVar10 != 0) {

      uVar6 = local_34 >> (uVar10 & 0xff) | local_38 << (0x20 - uVar10 & 0xff);

    }

  } while( true );

}





/* BN_gen_exp_bits @ 0x0236DB68 */



int BN_gen_exp_bits(undefined4 *param_1,undefined4 *param_2,undefined4 param_3,int *param_4)



{

  int iVar1;

  int *piVar2;

  int iVar3;

  undefined1 *puVar4;

  undefined1 *ctx;

  undefined1 uVar6;

  undefined1 local_1c;

  

  puVar4 = (undefined1 *)0x0;

  iVar1 = param_1[1];

  param_4 = param_4 + *param_4 * 5 + 1;

  if (iVar1 == 0) {

    return 0;

  }

  if (iVar1 == 1) {

    ctx = DAT_0201512c/*0x02373478*/;

    if (((*(int *)*param_1 != DAT_02015128) && (ctx = DAT_02015130/*0x02373484*/, *(int *)*param_1 != 0x11)) &&

       (ctx = puVar4, *(int *)*param_1 == 3)) {

      ctx = DAT_02015134/*0x0237346C*/;

    }

    uVar6 = 1;

    local_1c = 1;

    iVar3 = 0x20;

    puVar4 = ctx;

  }

  else if (iVar1 * 0x20 < DAT_02015138) {

    if (iVar1 * 0x20 < 0x80) {

      uVar6 = 3;

      local_1c = 4;

      iVar3 = 0xb;

    }

    else {

      uVar6 = 4;

      iVar3 = 8;

      local_1c = 8;

    }

  }

  else {

    uVar6 = 5;

    local_1c = 0x10;

    iVar3 = 7;

  }

  quotient = bios_div(iVar3 * quotient * 2 + 7,4);

  if (puVar4 == (undefined1 *)0x0) {

    piVar2 = param_4;

    if (param_4[2] < quotient) {

      piVar2 = (int *)bn_expand2(param_4);

    }

    if (piVar2 == (int *)0x0) {

      return 0;

    }

    puVar4 = (undefined1 *)*param_4;

    quotient = BN_gen_exp_string(puVar4 + 4,param_1,uVar6);

    quotient = quotient + 2;

    *puVar4 = (char)((uint)quotient >> 8);

    puVar4[1] = (char)quotient;

    puVar4[2] = uVar6;

    puVar4[3] = local_1c;

  }

  else {

    quotient = 8;

  }

  *param_2 = puVar4;

  return quotient + 2;

}





/* BN_mod_inverse_word @ 0x0236DC5C */



undefined4 BN_mod_inverse_word(int param_1)



{

  int quotient;

  int iVar2;

  int iVar3;

  int iVar4;

  int iVar5;

  int extraout_r1;

  int extraout_r1_00;

  undefined4 extraout_r1_01;

  undefined4 uVar6;

  undefined4 local_1c;

  undefined4 local_18;

  

  bios_mod(-param_1,param_1);

  local_1c = 0;

  local_18 = -1;

  iVar3 = 1;

  iVar4 = extraout_r1;

  iVar5 = param_1;

  while (iVar2 = iVar4, quotient = iVar3, iVar2 != 0) {

    bios_mod(iVar5,iVar2);

    iVar5 = bios_mod(iVar5,iVar2);

    local_18 = -local_18;

    iVar3 = local_1c + quotient * iVar5;

    iVar4 = extraout_r1_00;

    iVar5 = iVar2;

    local_1c = quotient;

  }

  if (local_18 < 0) {

    local_1c = param_1 - local_1c;

  }

  if (iVar5 == 1) {

    bios_mod(local_1c,param_1);

    uVar6 = extraout_r1_01;

  }

  else {

    uVar6 = 0;

  }

  return uVar6;

}





/* bn_from_montgomery_words @ 0x0236DCD0 */



void bn_from_montgomery_words(undefined4 *param_1,undefined4 *param_2,int param_3,int param_4)



{

  int iVar1;

  uint uVar2;

  int *piVar3;

  uint i;

  int *piVar5;

  uint *puVar6;

  undefined4 *local_30;

  int local_28;

  

  i = 0;

  puVar6 = param_2 + param_4;

  local_28 = 0;

  if (0 < param_4) {

    do {

      iVar1 = bn_mul_add_words(param_2,param_3,param_4);

      uVar2 = iVar1 + i;

      i = (uint)(uVar2 < i);

      *puVar6 = *puVar6 + uVar2;

      if (*puVar6 < uVar2) {

        i = i + 1;

      }

      param_2 = param_2 + 1;

      puVar6 = puVar6 + 1;

      local_28 = local_28 + 1;

    } while (local_28 < param_4);

  }

  iVar1 = param_4 + -1;

  if (i == 0) {

    if ((param_2[iVar1] == *(int *)(param_3 + iVar1 * 4)) && (0 < iVar1)) {

      piVar5 = (int *)(param_3 + iVar1 * 4);

      piVar3 = param_2 + iVar1;

      do {

        if (*piVar3 != *piVar5) break;

        piVar5 = piVar5 + -1;

        piVar3 = piVar3 + -1;

        iVar1 = iVar1 + -1;

      } while (0 < iVar1);

    }

    if ((uint)param_2[iVar1] < *(uint *)(param_3 + iVar1 * 4)) {

      uVar4 = 0;

    }

    else {

      uVar4 = 1;

    }

  }

  if (uVar4 != 0) {

    bn_sub_words(param_1,param_2,param_3,param_4);

    return;

  }

  i = 0;

  local_30 = param_1;

  if (0 < param_4) {

    do {

      *local_30 = *param_2;

      local_30 = local_30 + 1;

      param_2 = param_2 + 1;

      i = i + 1;

    } while (i < param_4);

  }

  return;

}





/* bn_sqr_normal @ 0x0236DDAC */



void bn_sqr_normal(undefined4 *param_1,undefined4 *param_2,int param_3,undefined4 param_4)



{

  int i;

  undefined4 uVar2;

  undefined4 *puVar3;

  int iVar4;

  int iVar5;

  int iVar6;

  undefined4 *local_1c;

  

  i = param_3 * 2;

  param_1[i + -1] = 0;

  *param_1 = param_1[i + -1];

  puVar3 = param_1 + 1;

  iVar4 = param_3 + -1;

  local_1c = param_2;

  if (0 < iVar4) {

    local_1c = param_2 + 1;

    uVar2 = bn_mul_words(puVar3,local_1c,iVar4,*param_2);

    puVar3[iVar4] = uVar2;

    puVar3 = param_1 + 3;

  }

  iVar6 = param_3 + -2;

  if (0 < iVar6) {

    iVar5 = iVar4 * 4;

    do {

      iVar5 = iVar5 + -4;

      iVar4 = iVar4 + -1;

      uVar2 = bn_mul_add_words(puVar3,local_1c + 1,iVar4,*local_1c);

      *(undefined4 *)((int)puVar3 + iVar5) = uVar2;

      puVar3 = puVar3 + 2;

      iVar6 = iVar6 + -1;

      local_1c = local_1c + 1;

    } while (0 < iVar6);

  }

  bn_add_words(param_1,param_1,param_1,i);

  bn_sqr_words(param_4,param_2,param_3);

  bn_add_words(param_1,param_1,param_4,i);

  return;

}





/* BN_sqr @ 0x0236DE4C */



undefined4 BN_sqr(int *param_1,int *param_2,int *param_3)



{

  int i;

  int *piVar2;

  int *piVar3;

  int iVar4;

  int *piVar5;

  undefined1 auStack_78 [32];

  undefined1 auStack_58 [68];

  

  piVar3 = param_3 + *param_3 * 5 + 1;

  piVar5 = param_1;

  if (param_2 == param_1) {

    piVar5 = param_3 + (*param_3 + 1) * 5 + 1;

  }

  iVar1 = param_2[1];

  if (iVar1 < 1) {

    param_1[1] = 0;

    return 1;

  }

  iVar4 = iVar1 * 2;

  piVar2 = piVar5;

  if (iVar4 - piVar5[2] != 0 && piVar5[2] <= iVar4) {

    piVar2 = (int *)bn_expand2(piVar5,iVar4);

  }

  if (piVar2 != (int *)0x0) {

    piVar5[1] = iVar4;

    piVar5[3] = 0;

    if (iVar1 == 4) {

      bn_sqr_normal(*piVar5,*param_2,4,auStack_78);

    }

    else if (iVar1 == 8) {

      bn_sqr_normal(*piVar5,*param_2,8,auStack_58);

    }

    else {

      piVar2 = piVar3;

      if (iVar4 - piVar3[2] != 0 && piVar3[2] <= iVar4) {

        piVar2 = (int *)bn_expand2(piVar3,iVar4);

      }

      if (piVar2 == (int *)0x0) {

        return 0;

      }

      bn_sqr_normal(*piVar5,*param_2,iVar1,*piVar3);

    }

    if ((0 < iVar4) && (*(int *)(*piVar5 + (iVar4 + -1) * 4) == 0)) {

      piVar5[1] = piVar5[1] + -1;

    }

    if (piVar5 != param_1) {

      BN_copy(param_1,piVar5);

    }

    return 1;

  }

  return 0;

}





/* BN_mod_exp @ 0x0236DF30 */



void BN_mod_exp(void)



{

  undefined4 *in_r3;

  

  if ((0 < (int)in_r3[1]) && ((*(uint *)*in_r3 & 1) != 0)) {

    BN_mod_exp_mont();

    return;

  }

  BN_mod_exp_recp();

  return;

}





/* BN_mod @ 0x0236DF6C */



void BN_mod(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)



{

  BN_div(0,param_1,param_2,param_3,param_4);

  return;

}





/* BN_div @ 0x0236DF8C */



undefined4 BN_div(int *param_1,int param_2,int param_3,undefined4 *param_4,int *param_5)



{

  int iVar1;

  undefined4 uVar2;

  int iVar3;

  int *piVar4;

  uint uVar5;

  uint uVar6;

  uint uVar7;

  int iVar8;

  int *piVar9;

  int extraout_r1;

  uint uVar10;

  uint uVar11;

  uint uVar12;

  uint uVar13;

  uint uVar14;

  uint uVar15;

  int *piVar16;

  int *piVar17;

  uint uVar18;

  uint uVar19;

  uint uVar20;

  uint uVar21;

  uint uVar22;

  int iVar23;

  int local_6c;

  uint *local_58;

  uint *local_54;

  int local_28;

  int local_24;

  int local_20;

  int local_1c;

  

  if ((param_4[1] == 0) || ((param_4[1] == 1 && (*(int *)*param_4 == 0)))) {

    return 0;

  }

  iVar1 = BN_ucmp(param_3,param_4);

  if (iVar1 < 0) {

    if ((param_2 != 0) && (iVar1 = BN_copy(param_2,param_3), iVar1 == 0)) {

      return 0;

    }

    if (param_1 != (int *)0x0) {

      BN_set_word(param_1,0);

    }

    return 1;

  }

  piVar9 = param_5 + *param_5 * 5 + 1;

  piVar9[3] = 0;

  iVar1 = *param_5;

  piVar16 = param_5 + (iVar1 + 1) * 5 + 1;

  piVar17 = param_5 + (iVar1 + 2) * 5 + 1;

  if (param_1 == (int *)0x0) {

    param_1 = param_5 + (iVar1 + 3) * 5 + 1;

  }

  uVar2 = BN_num_bits(param_4);

  bios_div(uVar2,0x20);

  iVar1 = BN_lshift(piVar17,param_4,-extraout_r1 + 0x20);

  if (iVar1 == 0) {

    return 0;

  }

  piVar17[3] = 0;

  iVar1 = BN_lshift(piVar16,param_3,-extraout_r1 + 0x40);

  if (iVar1 == 0) {

    return 0;

  }

  piVar16[3] = 0;

  iVar1 = piVar17[1];

  iVar23 = piVar16[1];

  iVar3 = iVar23 - iVar1;

  acsign_bn_init(&local_28);

  local_28 = *piVar16 + iVar3 * 4;

  local_20 = piVar16[2] + 1;

  uVar10 = *(uint *)(*piVar17 + (iVar1 + -1) * 4);

  if (iVar1 == 1) {

    uVar20 = 0;

  }

  else {

    uVar20 = *(uint *)(*piVar17 + (iVar1 + -2) * 4);

  }

  local_54 = (uint *)(*piVar16 + (iVar23 + -1) * 4);

  piVar4 = param_1;

  local_24 = iVar1;

  if (param_1[2] < iVar3 + 1) {

    piVar4 = (int *)bn_expand2(param_1);

  }

  if (piVar4 != (int *)0x0) {

    param_1[3] = *(uint *)(param_3 + 0xc) ^ param_4[3];

    param_1[1] = iVar3;

    local_58 = (uint *)(*param_1 + (iVar3 + -1) * 4);

    piVar4 = piVar9;

    if (piVar9[2] < iVar1 + 1) {

      piVar4 = (int *)bn_expand2(piVar9);

    }

    if (piVar4 != (int *)0x0) {

      iVar23 = BN_ucmp(&local_28,piVar17);

      if (iVar23 < 0) {

        param_1[1] = param_1[1] + -1;

      }

      else {

        iVar23 = BN_usub(&local_28,&local_28,piVar17);

        if (iVar23 == 0) {

          return 0;

        }

        *local_58 = 1;

        *(undefined4 *)(*param_1 + (param_1[1] + -1) * 4) = 1;

      }

      local_6c = 0;

      if (0 < iVar3 + -1) {

        uVar13 = uVar20 & DAT_02015810;

        uVar20 = uVar20 >> 0x10 & DAT_02015810;

        uVar14 = uVar10 & DAT_02015810;

        if (0 < iVar3 + -1) {

          uVar11 = uVar10 >> 0x10 & DAT_02015810;

          do {

            local_58 = local_58 + -1;

            local_28 = local_28 + -4;

            local_24 = local_24 + 1;

            uVar5 = *local_54;

            uVar6 = local_54[-1];

            uVar18 = 0xffffffff;

            if (uVar5 != uVar10) {

              uVar18 = bn_div_words(uVar5,uVar6,uVar10);

            }

            while( true ) {

              uVar21 = uVar18 & DAT_02015810;

              uVar19 = uVar18 >> 0x10 & DAT_02015810;

              uVar7 = uVar20 * uVar21;

              iVar23 = uVar19 * uVar20;

              uVar12 = uVar13 * uVar19 + uVar7;

              if (uVar12 < uVar7) {

                iVar23 = iVar23 + DAT_02015814;

              }

              uVar15 = iVar23 + (uVar12 >> 0x10 & DAT_02015810);

              uVar7 = (uVar12 & DAT_02015810) * 0x10000;

              uVar12 = uVar21 * uVar13 + uVar7;

              if (uVar12 < uVar7) {

                uVar15 = uVar15 + 1;

              }

              uVar22 = uVar11 * uVar21;

              iVar23 = uVar19 * uVar11;

              uVar7 = uVar14 * uVar19 + uVar22;

              if (uVar7 < uVar22) {

                iVar23 = iVar23 + DAT_02015814;

              }

              uVar19 = iVar23 + (uVar7 >> 0x10 & DAT_02015810);

              uVar22 = (uVar7 & DAT_02015810) * 0x10000;

              uVar7 = uVar21 * uVar14 + uVar22;

              if (uVar7 < uVar22) {

                uVar19 = uVar19 + 1;

              }

              uVar7 = uVar6 - uVar7;

              if (uVar6 < uVar7) {

                uVar19 = uVar19 + 1;

              }

              if (((uVar5 != uVar19) || (uVar15 < uVar7)) ||

                 ((uVar15 == uVar7 && (uVar12 <= local_54[-2])))) break;

              uVar18 = uVar18 - 1;

            }

            uVar2 = bn_mul_words(*piVar9,*piVar17,iVar1,uVar18);

            iVar23 = local_24;

            *(undefined4 *)(iVar1 * 4 + *piVar9) = uVar2;

            iVar8 = iVar1 + 1;

            if (0 < iVar8) {

              do {

                if (*(int *)(*piVar9 + (iVar8 + -1) * 4) != 0) break;

                iVar8 = iVar8 + -1;

              } while (0 < iVar8);

            }

            piVar9[1] = iVar8;

            BN_sub(&local_28,&local_28,piVar9);

            iVar8 = local_24;

            piVar16[1] = (piVar16[1] + local_24) - iVar23;

            if (local_1c != 0) {

              uVar18 = uVar18 - 1;

              BN_add(&local_28,&local_28,piVar17);

              piVar16[1] = piVar16[1] + (local_24 - iVar8);

            }

            *local_58 = uVar18;

            local_54 = local_54 + -1;

            local_6c = local_6c + 1;

          } while (local_6c < iVar3 + -1);

        }

      }

      bn_fix_top(piVar16);

      if (param_2 != 0) {

        uVar2 = *(undefined4 *)(param_3 + 0xc);

        iVar1 = BN_rshift(param_2,piVar16);

        if (iVar1 == 0) {

          return 0;

        }

        *(undefined4 *)(param_2 + 0xc) = uVar2;

      }

      return 1;

    }

  }

  return 0;

}





/* bn_mul_normal @ 0x0236E338 */



void bn_mul_normal(int param_1,undefined4 *param_2,int param_3,undefined4 *param_4,int param_5)



{

  undefined4 uVar1;

  undefined4 *puVar2;

  int iVar3;

  undefined4 *local_20;

  int local_1c;

  

  puVar2 = param_4;

  local_20 = param_2;

  local_1c = param_3;

  if (param_3 < param_5) {

    local_1c = param_5;

    puVar2 = param_2;

    param_5 = param_3;

    local_20 = param_4;

  }

  iVar3 = param_1 + local_1c * 4;

  uVar1 = bn_mul_words(param_1,local_20,local_1c,*puVar2);

  *(undefined4 *)(param_1 + local_1c * 4) = uVar1;

  while( true ) {

    if (param_5 + -1 < 1) {

      return;

    }

    uVar1 = bn_mul_add_words(param_1 + 4,local_20,local_1c,puVar2[1]);

    *(undefined4 *)(iVar3 + 4) = uVar1;

    if (param_5 + -2 < 1) {

      return;

    }

    uVar1 = bn_mul_add_words(param_1 + 8,local_20,local_1c,puVar2[2]);

    *(undefined4 *)(iVar3 + 8) = uVar1;

    if (param_5 + -3 < 1) {

      return;

    }

    uVar1 = bn_mul_add_words(param_1 + 0xc,local_20,local_1c,puVar2[3]);

    *(undefined4 *)(iVar3 + 0xc) = uVar1;

    param_5 = param_5 + -4;

    if (param_5 < 1) break;

    uVar1 = bn_mul_add_words(param_1 + 0x10,local_20,local_1c,puVar2[4]);

    *(undefined4 *)(iVar3 + 0x10) = uVar1;

    iVar3 = iVar3 + 0x10;

    param_1 = param_1 + 0x10;

    puVar2 = puVar2 + 4;

  }

  return;

}





/* BN_mul @ 0x0236E3D4 */



undefined4 BN_mul(int *param_1,int *param_2,int *param_3,int *param_4)



{

  int iVar1;

  int iVar2;

  int iVar3;

  uint uVar4;

  int *piVar5;

  uint uVar6;

  int *piVar7;

  

  iVar1 = param_2[1];

  iVar2 = param_3[1];

  if ((iVar1 == 0) || (iVar2 == 0)) {

    BN_set_word(param_1,0);

    return 1;

  }

  iVar3 = iVar1 + iVar2;

  uVar4 = param_2[3];

  uVar6 = param_3[3];

  if ((param_1 == param_2) || (piVar7 = param_1, param_1 == param_3)) {

    piVar7 = param_4 + (*param_4 + 1) * 5 + 1;

  }

  piVar5 = piVar7;

  if (piVar7[2] < iVar3) {

    piVar5 = (int *)bn_expand2(piVar7,iVar3);

  }

  if (piVar5 != (int *)0x0) {

    piVar7[1] = iVar3;

    bn_mul_normal(*piVar7,*param_2,iVar1,*param_3,iVar2);

    param_1[3] = uVar4 ^ uVar6;

    bn_fix_top(piVar7);

    if (param_1 != piVar7) {

      BN_copy(param_1,piVar7);

    }

    return 1;

  }

  return 0;

}





/* BN_sub @ 0x0236E484 */



undefined4 BN_sub(int param_1,int param_2,int param_3)



{

  bool bVar1;

  int iVar2;

  int iVar3;

  int iVar4;

  int iVar5;

  undefined4 uVar6;

  

  bVar1 = false;

  uVar6 = 0;

  iVar2 = param_3;

  iVar5 = param_2;

  if (*(int *)(param_2 + 0xc) == 0) {

    if (*(int *)(param_3 + 0xc) != 0) {

      bVar1 = true;

    }

  }

  else {

    iVar2 = param_2;

    iVar5 = param_3;

    if (*(int *)(param_3 + 0xc) == 0) {

      bVar1 = true;

      uVar6 = 1;

      iVar2 = param_3;

      iVar5 = param_2;

    }

  }

  if (!bVar1) {

    iVar4 = *(int *)(iVar5 + 4);

    if (*(int *)(iVar5 + 4) <= *(int *)(iVar2 + 4)) {

      iVar4 = *(int *)(iVar2 + 4);

    }

    iVar3 = param_1;

    if (*(int *)(param_1 + 8) < iVar4) {

      iVar3 = bn_expand2(param_1);

    }

    if (iVar3 != 0) {

      iVar4 = BN_ucmp(iVar5,iVar2);

      if (iVar4 < 0) {

        iVar2 = BN_usub(param_1,iVar2,iVar5);

        if (iVar2 == 0) {

          return 0;

        }

        *(undefined4 *)(param_1 + 0xc) = 1;

      }

      else {

        iVar2 = BN_usub(param_1,iVar5,iVar2);

        if (iVar2 == 0) {

          return 0;

        }

        *(undefined4 *)(param_1 + 0xc) = 0;

      }

      return 1;

    }

    return 0;

  }

  iVar2 = BN_uadd(param_1,iVar5,iVar2);

  if (iVar2 != 0) {

    *(undefined4 *)(param_1 + 0xc) = uVar6;

    return 1;

  }

  return 0;

}





/* BN_usub @ 0x0236E554 */



undefined4 BN_usub(int *param_1,int *param_2,undefined4 *param_3)



{

  int *piVar1;

  int iVar2;

  int iVar3;

  uint *puVar4;

  uint *puVar5;

  uint uVar6;

  int iVar7;

  uint uVar8;

  uint *puVar9;

  bool bVar10;

  

  iVar3 = param_3[1];

  iVar7 = param_2[1];

  if (iVar7 < iVar3) {

    return 0;

  }

  piVar1 = param_1;

  if (param_1[2] < iVar7) {

    piVar1 = (int *)bn_expand2(param_1,iVar7);

  }

  if (piVar1 == (int *)0x0) {

    return 0;

  }

  puVar5 = (uint *)*param_2;

  puVar9 = (uint *)*param_3;

  puVar4 = (uint *)*param_1;

  bVar10 = false;

  iVar2 = 0;

  if (0 < iVar3) {

    do {

      uVar8 = *puVar5;

      puVar5 = puVar5 + 1;

      uVar6 = *puVar9;

      puVar9 = puVar9 + 1;

      if (bVar10) {

        bVar10 = uVar6 < uVar8;

        uVar8 = (uVar8 - uVar6) - 1;

      }

      else {

        bVar10 = uVar6 <= uVar8;

        uVar8 = uVar8 - uVar6;

      }

      bVar10 = !bVar10;

      *puVar4 = uVar8;

      puVar4 = puVar4 + 1;

      iVar2 = iVar2 + 1;

    } while (iVar2 < iVar3);

  }

  if (bVar10) {

    do {

      if (iVar7 <= iVar2) break;

      iVar2 = iVar2 + 1;

      uVar8 = *puVar5;

      puVar5 = puVar5 + 1;

      uVar6 = uVar8 - 1;

      *puVar4 = uVar6;

      puVar4 = puVar4 + 1;

    } while (uVar8 <= uVar6);

  }

  if (puVar4 != puVar5) {

    while (((iVar2 < iVar7 && (*puVar4 = *puVar5, iVar2 + 1 < iVar7)) &&

           (puVar4[1] = puVar5[1], iVar2 + 2 < iVar7))) {

      puVar4[2] = puVar5[2];

      iVar3 = iVar2 + 3;

      iVar2 = iVar2 + 4;

      if (iVar7 <= iVar3) break;

      puVar4[3] = puVar5[3];

      puVar4 = puVar4 + 4;

      puVar5 = puVar5 + 4;

    }

  }

  param_1[1] = iVar7;

  bn_fix_top();

  return 1;

}





/* BN_uadd @ 0x0236E634 */



undefined4 BN_uadd(int *param_1,int *param_2,int *param_3)



{

  uint *puVar1;

  int *piVar2;

  int iVar3;

  uint uVar4;

  uint uVar5;

  int *piVar6;

  int iVar7;

  uint *puVar8;

  int iVar9;

  int iVar10;

  uint *puVar11;

  int iVar12;

  int *local_1c;

  

  piVar6 = param_2;

  local_1c = param_3;

  if (param_2[1] < param_3[1]) {

    piVar6 = param_3;

    local_1c = param_2;

  }

  iVar12 = piVar6[1];

  iVar9 = local_1c[1];

  piVar2 = param_1;

  if (param_1[2] < iVar12 + 1) {

    piVar2 = (int *)bn_expand2(param_1);

  }

  if (piVar2 == (int *)0x0) {

    return 0;

  }

  param_1[1] = iVar12;

  iVar10 = *piVar6;

  iVar7 = *param_1;

  iVar3 = bn_add_words(iVar7,iVar10,*local_1c,iVar9);

  puVar8 = (uint *)(iVar7 + iVar9 * 4);

  puVar11 = (uint *)(iVar10 + iVar9 * 4);

  puVar1 = puVar8;

  if (iVar3 != 0) {

    do {

      puVar8 = puVar1;

      if (iVar12 <= iVar9) goto LAB_02015b96;

      iVar9 = iVar9 + 1;

      uVar5 = *puVar11;

      puVar11 = puVar11 + 1;

      *puVar1 = uVar5 + 1;

      puVar8 = puVar1 + 1;

      uVar4 = *puVar1;

      puVar1 = puVar8;

    } while (uVar4 < uVar5);

    iVar3 = 0;

LAB_02015b96:

    if ((iVar12 <= iVar9) && (iVar3 != 0)) {

      *puVar8 = 1;

      puVar8 = puVar8 + 1;

      param_1[1] = param_1[1] + 1;

    }

  }

  if (puVar8 != puVar11) {

    for (; iVar9 < iVar12; iVar9 = iVar9 + 1) {

      uVar4 = *puVar11;

      puVar11 = puVar11 + 1;

      *puVar8 = uVar4;

      puVar8 = puVar8 + 1;

    }

  }

  return 1;

}





/* BN_add @ 0x0236E6EC */



undefined4 BN_add(int param_1,int param_2,int param_3)



{

  int iVar1;

  int iVar2;

  

  iVar1 = *(int *)(param_2 + 0xc);

  if (iVar1 != *(int *)(param_3 + 0xc)) {

    iVar2 = param_2;

    if (iVar1 != 0) {

      iVar2 = param_3;

      param_3 = param_2;

    }

    iVar1 = BN_ucmp(iVar2,param_3);

    if (iVar1 < 0) {

      iVar1 = BN_usub(param_1,param_3,iVar2);

      if (iVar1 == 0) {

        return 0;

      }

      *(undefined4 *)(param_1 + 0xc) = 1;

    }

    else {

      iVar1 = BN_usub(param_1,iVar2,param_3);

      if (iVar1 == 0) {

        return 0;

      }

      *(undefined4 *)(param_1 + 0xc) = 0;

    }

    return 1;

  }

  if (iVar1 == 0) {

    *(undefined4 *)(param_1 + 0xc) = 0;

  }

  else {

    *(undefined4 *)(param_1 + 0xc) = 1;

  }

  iVar1 = BN_uadd(param_1,param_2,param_3);

  if (iVar1 == 0) {

    return 0;

  }

  return 1;

}





/* BN_sub_word @ 0x0236E780 */



undefined4 BN_sub_word(int *param_1,uint param_2)



{

  undefined4 uVar1;

  int *piVar2;

  uint uVar3;

  int iVar4;

  int iVar5;

  int iVar6;

  

  if (param_2 == 0) {

    return 1;

  }

  if (param_1[3] != 0) {

    param_1[3] = 0;

    uVar1 = BN_add_word();

    param_1[3] = 1;

    return uVar1;

  }

  if (1 < param_1[1]) {

    i = 0;

    iVar6 = 0;

    while( true ) {

      iVar4 = *param_1;

      if (param_2 <= *(uint *)(iVar4 + iVar6)) break;

      *(uint *)(iVar4 + iVar6) = *(uint *)(iVar4 + iVar6) - param_2;

      iVar6 = iVar6 + 4;

      i = i + 1;

      param_2 = 1;

    }

    iVar6 = i * 4;

    *(uint *)(iVar4 + iVar6) = *(int *)(iVar4 + iVar6) - param_2;

    if ((*(int *)(*param_1 + iVar6) == 0) && (i == param_1[1] + -1)) {

      param_1[1] = param_1[1] + -1;

    }

    return 1;

  }

  if (param_1[1] == 0) {

    piVar2 = param_1;

    if (param_1[2] < 1) {

      piVar2 = (int *)bn_expand2(param_1,1);

    }

    if (piVar2 == (int *)0x0) {

      return 0;

    }

    *(uint *)*param_1 = param_2;

    param_1[3] = 1;

    param_1[1] = 1;

    return 1;

  }

  uVar3 = *(uint *)*param_1;

  if (uVar3 == param_2) {

    param_1[1] = 0;

  }

  else if (param_2 < uVar3) {

    *(uint *)*param_1 = uVar3 - param_2;

  }

  else {

    param_1[3] = 1;

    *(uint *)*param_1 = param_2 - uVar3;

  }

  return 1;

}





/* BN_add_word @ 0x0236E854 */



undefined4 BN_add_word(int *param_1,uint param_2)



{

  undefined4 uVar1;

  int *piVar2;

  int i;

  uint uVar4;

  int iVar5;

  

  if (param_2 == 0) {

    return 1;

  }

  if (param_1[3] != 0) {

    if (1 < param_1[1]) {

      param_1[3] = 0;

      uVar1 = BN_sub_word();

      param_1[3] = 1;

      return uVar1;

    }

    uVar4 = *(uint *)*param_1;

    if (param_2 < uVar4) {

      *(uint *)*param_1 = uVar4 - param_2;

    }

    else if (uVar4 < param_2) {

      param_1[3] = 0;

      *(uint *)*param_1 = param_2 - uVar4;

    }

    else {

      param_1[3] = 0;

      param_1[1] = 0;

    }

    return 1;

  }

  piVar2 = param_1;

  if (param_1[2] < param_1[1] + 1) {

    piVar2 = (int *)bn_expand2();

  }

  if (piVar2 == (int *)0x0) {

    return 0;

  }

  i = 0;

  *(undefined4 *)(*param_1 + param_1[1] * 4) = 0;

  iVar5 = 0;

  while (uVar4 = param_2 + *(int *)(*param_1 + iVar5), *(uint *)(*param_1 + iVar5) = uVar4,

        uVar4 < param_2) {

    iVar5 = iVar5 + 4;

    i = i + 1;

    param_2 = 1;

  }

  if (param_1[1] <= i) {

    param_1[1] = param_1[1] + 1;

  }

  return 1;

}





/* BN_rshift @ 0x0236E900 */



undefined4 BN_rshift(int *param_1,int *param_2,undefined4 param_3)



{

  int quotient;

  int *piVar2;

  uint *puVar3;

  uint uVar4;

  uint extraout_r1;

  uint uVar5;

  int iVar6;

  uint *puVar7;

  

  quotient = bios_div(param_3,0x20);

  bios_div(param_3,0x20);

  if (param_2[1] < quotient) {

    BN_set_word(param_1,0);

    return 1;

  }

  if (param_1 != param_2) {

    piVar2 = param_1;

    if (param_1[2] < (param_2[1] - quotient) + 2) {

      piVar2 = (int *)bn_expand2(param_1);

    }

    if (piVar2 == (int *)0x0) {

      return 0;

    }

    param_1[3] = param_2[3];

  }

  puVar3 = (uint *)(*param_2 + quotient * 4);

  puVar7 = (uint *)*param_1;

  quotient = param_2[1] - quotient;

  param_1[1] = quotient;

  if (extraout_r1 == 0) {

    for (quotient = quotient + 1; 0 < quotient; quotient = quotient + -1) {

      uVar4 = *puVar3;

      puVar3 = puVar3 + 1;

      *puVar7 = uVar4;

      puVar7 = puVar7 + 1;

    }

  }

  else {

    uVar4 = *puVar3;

    iVar6 = 1;

    if (1 < quotient) {

      do {

        puVar3 = puVar3 + 1;

        uVar5 = uVar4 >> (extraout_r1 & 0xff);

        uVar4 = *puVar3;

        *puVar7 = uVar5 | uVar4 << (0x20 - extraout_r1 & 0xff);

        puVar7 = puVar7 + 1;

        iVar6 = iVar6 + 1;

      } while (iVar6 < quotient);

    }

    *puVar7 = uVar4 >> (extraout_r1 & 0xff);

    puVar7[1] = 0;

  }

  bn_fix_top(param_1);

  return 1;

}





/* BN_lshift @ 0x0236E9E4 */



undefined4 BN_lshift(int *param_1,int *param_2,undefined4 param_3)



{

  int iVar1;

  int *piVar2;

  int iVar3;

  uint extraout_r1;

  int iVar4;

  undefined4 *puVar5;

  uint uVar6;

  uint *puVar7;

  int iVar8;

  

  iVar1 = bios_div(param_3,0x20);

  piVar2 = param_1;

  if (param_1[2] < param_2[1] + iVar1 + 1) {

    piVar2 = (int *)bn_expand2(param_1);

  }

  if (piVar2 != (int *)0x0) {

    param_1[3] = param_2[3];

    bios_div(param_3,0x20);

    iVar4 = *param_2;

    iVar8 = *param_1;

    *(undefined4 *)(iVar8 + (param_2[1] + iVar1) * 4) = 0;

    if (extraout_r1 == 0) {

      iVar3 = param_2[1] + -1;

      if (-1 < iVar3) {

        puVar5 = (undefined4 *)(iVar4 + iVar3 * 4);

        do {

          *(undefined4 *)(iVar8 + (iVar1 + iVar3) * 4) = *puVar5;

          puVar5 = puVar5 + -1;

          iVar3 = iVar3 + -1;

        } while (-1 < iVar3);

      }

    }

    else {

      iVar3 = param_2[1] + -1;

      if (-1 < iVar3) {

        puVar7 = (uint *)(iVar4 + iVar3 * 4);

        do {

          uVar6 = *puVar7;

          iVar4 = (iVar1 + iVar3 + 1) * 4;

          *(uint *)(iVar8 + iVar4) = *(uint *)(iVar8 + iVar4) | uVar6 >> (0x20 - extraout_r1 & 0xff)

          ;

          *(uint *)(iVar8 + (result + iVar3) * 4) = uVar6 << (extraout_r1 & 0xff);

          puVar7 = puVar7 + -1;

          iVar3 = iVar3 + -1;

        } while (-1 < iVar3);

      }

    }

    acsign_memset(iVar8,0,result << 2);

    param_1[1] = param_2[1] + result + 1;

    bn_fix_top();

    return 1;

  }

  return 0;

}





/* bn_sub_words @ 0x0236EAD8 */



int bn_sub_words(int *param_1,uint *param_2,uint *param_3,int param_4)



{

  int result;

  uint uVar2;

  uint uVar3;

  

  if (param_4 < 1) {

    return 0;

  }

  result = 0;

  while( true ) {

    uVar3 = *param_2;

    uVar2 = *param_3;

    *param_1 = (uVar3 - uVar2) - result;

    if (uVar3 != uVar2) {

      if (uVar3 < uVar2) {

        result = 1;

      }

      else {

        result = 0;

      }

    }

    if (param_4 + -1 < 1) {

      return result;

    }

    uVar3 = param_2[1];

    uVar2 = param_3[1];

    param_1[1] = (uVar3 - uVar2) - result;

    if (uVar3 != uVar2) {

      if (uVar3 < uVar2) {

        result = 1;

      }

      else {

        result = 0;

      }

    }

    if (param_4 + -2 < 1) break;

    uVar3 = param_2[2];

    uVar2 = param_3[2];

    param_1[2] = (uVar3 - uVar2) - result;

    if (uVar3 != uVar2) {

      if (uVar3 < uVar2) {

        result = 1;

      }

      else {

        result = 0;

      }

    }

    if (param_4 + -3 < 1) {

      return result;

    }

    uVar3 = param_2[3];

    uVar2 = param_3[3];

    param_1[3] = (uVar3 - uVar2) - result;

    if (uVar3 != uVar2) {

      if (uVar3 < uVar2) {

        result = 1;

      }

      else {

        result = 0;

      }

    }

    param_4 = param_4 + -4;

    if (param_4 < 1) {

      return iVar1;

    }

    param_2 = param_2 + 4;

    param_3 = param_3 + 4;

    param_1 = param_1 + 4;

  }

  return iVar1;

}





/* bn_add_words @ 0x0236EB80 */



uint bn_add_words(uint *param_1,int *param_2,int *param_3,int param_4)



{

  uint result;

  uint uVar2;

  

  if (param_4 < 1) {

    return 0;

  }

  result = 0;

  while( true ) {

    uVar2 = *param_2 + result;

    result = (uint)(uVar2 < result) + (uint)(uVar2 + *param_3 < uVar2);

    *param_1 = uVar2 + *param_3;

    if (param_4 + -1 < 1) {

      return result;

    }

    uVar2 = param_2[1] + result;

    result = (uint)(uVar2 < result) + (uint)(uVar2 + param_3[1] < uVar2);

    param_1[1] = uVar2 + param_3[1];

    if (param_4 + -2 < 1) {

      return result;

    }

    uVar2 = param_2[2] + result;

    result = (uint)(uVar2 < result) + (uint)(uVar2 + param_3[2] < uVar2);

    param_1[2] = uVar2 + param_3[2];

    if (param_4 + -3 < 1) {

      return result;

    }

    uVar2 = param_2[3] + result;

    result = (uint)(uVar2 < result) + (uint)(uVar2 + param_3[3] < uVar2);

    param_1[3] = uVar2 + param_3[3];

    param_4 = param_4 + -4;

    if (param_4 < 1) break;

    param_2 = param_2 + 4;

    param_3 = param_3 + 4;

    param_1 = param_1 + 4;

  }

  return result;

}





/* bn_sqr_words @ 0x0236EC54 */



void bn_sqr_words(uint *param_1,uint *param_2,int param_3)



{

  uint result;

  uint uVar2;

  uint uVar3;

  uint uVar4;

  int local_18;

  

  uVar1 = DAT_02016244;

  local_18 = param_3;

  if (0 < param_3) {

    while( true ) {

      uVar3 = *param_2 & uVar1;

      uVar2 = *param_2 >> 0x10 & uVar1;

      uVar4 = uVar2 * uVar2 + ((uVar2 * uVar3 & DAT_02016248) >> 0xf);

      uVar2 = (uVar2 * uVar3 & uVar1) * 0x20000;

      uVar3 = uVar3 * uVar3 + uVar2;

      if (uVar3 < uVar2) {

        uVar4 = uVar4 + 1;

      }

      *param_1 = uVar3;

      param_1[1] = uVar4;

      if (local_18 == 1) break;

      uVar3 = param_2[1] & uVar1;

      uVar2 = param_2[1] >> 0x10 & uVar1;

      uVar4 = uVar2 * uVar2 + ((uVar2 * uVar3 & DAT_02016248) >> 0xf);

      uVar2 = (uVar2 * uVar3 & uVar1) * 0x20000;

      uVar3 = uVar3 * uVar3 + uVar2;

      if (uVar3 < uVar2) {

        uVar4 = uVar4 + 1;

      }

      param_1[2] = uVar3;

      param_1[3] = uVar4;

      if (local_18 == 2) {

        return;

      }

      uVar3 = param_2[2] & uVar1;

      uVar2 = param_2[2] >> 0x10 & uVar1;

      uVar4 = uVar2 * uVar2 + ((uVar2 * uVar3 & DAT_02016248) >> 0xf);

      uVar2 = (uVar2 * uVar3 & uVar1) * 0x20000;

      uVar3 = uVar3 * uVar3 + uVar2;

      if (uVar3 < uVar2) {

        uVar4 = uVar4 + 1;

      }

      param_1[4] = uVar3;

      param_1[5] = uVar4;

      if (local_18 == 3) {

        return;

      }

      uVar3 = param_2[3] & uVar1;

      uVar2 = param_2[3] >> 0x10 & uVar1;

      uVar4 = uVar2 * uVar2 + ((uVar2 * uVar3 & DAT_02016248) >> 0xf);

      uVar2 = (uVar2 * uVar3 & uVar1) * 0x20000;

      uVar3 = uVar3 * uVar3 + uVar2;

      if (uVar3 < uVar2) {

        uVar4 = uVar4 + 1;

      }

      param_1[6] = uVar3;

      param_1[7] = uVar4;

      local_18 = local_18 + -4;

      if (local_18 == 0) {

        return;

      }

      param_2 = param_2 + 4;

      param_1 = param_1 + 8;

    }

  }

  return;

}





/* bn_mul_words @ 0x0236ED6C */



uint bn_mul_words(uint *param_1,uint *param_2,int param_3,uint param_4)



{

  uint uVar1;

  uint uVar2;

  int iVar3;

  uint uVar4;

  uint uVar5;

  uint uVar6;

  uint uVar7;

  uint uVar8;

  uint uVar9;

  uint *local_20;

  uint *local_1c;

  int local_18;

  

  uVar1 = DAT_020163ac;

  uVar7 = 0;

  if (param_3 < 1) {

    return 0;

  }

  uVar6 = param_4 & DAT_020163ac;

  uVar5 = param_4 >> 0x10 & DAT_020163ac;

  local_20 = param_1;

  local_1c = param_2;

  local_18 = param_3;

  while( true ) {

    uVar4 = *local_1c & uVar1;

    uVar2 = *local_1c >> 0x10 & uVar1;

    uVar8 = uVar2 * uVar6;

    iVar3 = uVar5 * uVar2;

    uVar2 = uVar4 * uVar5 + uVar8;

    if (uVar2 < uVar8) {

      iVar3 = iVar3 + DAT_020163b0;

    }

    uVar8 = iVar3 + (uVar2 >> 0x10 & uVar1);

    uVar9 = (uVar2 & uVar1) * 0x10000;

    uVar2 = uVar6 * uVar4 + uVar9;

    if (uVar2 < uVar9) {

      uVar8 = uVar8 + 1;

    }

    uVar2 = uVar2 + uVar7;

    if (uVar2 < uVar7) {

      uVar8 = uVar8 + 1;

    }

    *local_20 = uVar2;

    if (local_18 == 1) {

      return uVar8;

    }

    uVar7 = local_1c[1] & uVar1;

    uVar2 = local_1c[1] >> 0x10 & uVar1;

    uVar4 = uVar2 * uVar6;

    iVar3 = uVar5 * uVar2;

    uVar2 = uVar7 * uVar5 + uVar4;

    if (uVar2 < uVar4) {

      iVar3 = iVar3 + DAT_020163b0;

    }

    uVar4 = iVar3 + (uVar2 >> 0x10 & uVar1);

    uVar2 = (uVar2 & uVar1) * 0x10000;

    uVar7 = uVar6 * uVar7 + uVar2;

    if (uVar7 < uVar2) {

      uVar4 = uVar4 + 1;

    }

    uVar7 = uVar7 + uVar8;

    if (uVar7 < uVar8) {

      uVar4 = uVar4 + 1;

    }

    local_20[1] = uVar7;

    if (local_18 == 2) break;

    uVar2 = local_1c[2] & uVar1;

    uVar7 = local_1c[2] >> 0x10 & uVar1;

    uVar8 = uVar7 * uVar6;

    iVar3 = uVar5 * uVar7;

    uVar7 = uVar2 * uVar5 + uVar8;

    if (uVar7 < uVar8) {

      iVar3 = iVar3 + DAT_020163b0;

    }

    uVar8 = iVar3 + (uVar7 >> 0x10 & uVar1);

    uVar9 = (uVar7 & uVar1) * 0x10000;

    uVar7 = uVar6 * uVar2 + uVar9;

    if (uVar7 < uVar9) {

      uVar8 = uVar8 + 1;

    }

    uVar7 = uVar7 + uVar4;

    if (uVar7 < uVar4) {

      uVar8 = uVar8 + 1;

    }

    local_20[2] = uVar7;

    if (local_18 == 3) {

      return uVar8;

    }

    uVar2 = local_1c[3] & uVar1;

    uVar7 = local_1c[3] >> 0x10 & uVar1;

    uVar4 = uVar7 * uVar6;

    iVar3 = uVar5 * uVar7;

    uVar9 = uVar2 * uVar5 + uVar4;

    if (uVar9 < uVar4) {

      iVar3 = iVar3 + DAT_020163b0;

    }

    uVar7 = iVar3 + (uVar9 >> 0x10 & uVar1);

    uVar4 = (uVar9 & uVar1) * 0x10000;

    uVar2 = uVar6 * uVar2 + uVar4;

    if (uVar2 < uVar4) {

      uVar7 = uVar7 + 1;

    }

    uVar2 = uVar2 + uVar8;

    if (uVar2 < uVar8) {

      uVar7 = uVar7 + 1;

    }

    local_20[3] = uVar2;

    local_18 = local_18 + -4;

    if (local_18 == 0) {

      return uVar7;

    }

    local_1c = local_1c + 4;

    local_20 = local_20 + 4;

  }

  return uVar4;

}





/* bn_mul_add_words @ 0x0236EED4 */



uint bn_mul_add_words(uint *param_1,uint *param_2,int param_3,uint param_4)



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

  uint *local_40;

  int local_3c;

  

  uVar1 = DAT_02016554;

  uVar5 = 0;

  if (param_3 < 1) {

    return 0;

  }

  uVar2 = param_4 & DAT_02016554;

  uVar6 = param_4 >> 0x10 & DAT_02016554;

  local_40 = param_2;

  local_3c = param_3;

  while( true ) {

    uVar7 = *local_40 & uVar1;

    uVar3 = *local_40 >> 0x10 & uVar1;

    uVar8 = uVar3 * uVar2;

    iVar4 = uVar6 * uVar3;

    uVar3 = uVar7 * uVar6 + uVar8;

    if (uVar3 < uVar8) {

      iVar4 = iVar4 + DAT_02016558;

    }

    uVar8 = iVar4 + (uVar3 >> 0x10 & uVar1);

    uVar3 = (uVar3 & uVar1) * 0x10000;

    uVar7 = uVar2 * uVar7 + uVar3;

    if (uVar7 < uVar3) {

      uVar8 = uVar8 + 1;

    }

    uVar7 = uVar7 + uVar5;

    if (uVar7 < uVar5) {

      uVar8 = uVar8 + 1;

    }

    uVar7 = uVar7 + *param_1;

    if (uVar7 < *param_1) {

      uVar8 = uVar8 + 1;

    }

    *param_1 = uVar7;

    if (local_3c == 1) {

      return uVar8;

    }

    uVar3 = local_40[1] & uVar1;

    uVar5 = local_40[1] >> 0x10 & uVar1;

    uVar7 = uVar5 * uVar2;

    iVar4 = uVar6 * uVar5;

    uVar5 = uVar3 * uVar6 + uVar7;

    if (uVar5 < uVar7) {

      iVar4 = iVar4 + DAT_02016558;

    }

    uVar7 = iVar4 + (uVar5 >> 0x10 & uVar1);

    uVar5 = (uVar5 & uVar1) * 0x10000;

    uVar3 = uVar2 * uVar3 + uVar5;

    if (uVar3 < uVar5) {

      uVar7 = uVar7 + 1;

    }

    uVar3 = uVar3 + uVar8;

    if (uVar3 < uVar8) {

      uVar7 = uVar7 + 1;

    }

    uVar3 = uVar3 + param_1[1];

    if (uVar3 < param_1[1]) {

      uVar7 = uVar7 + 1;

    }

    param_1[1] = uVar3;

    if (local_3c == 2) {

      return uVar7;

    }

    uVar3 = local_40[2] & uVar1;

    uVar5 = local_40[2] >> 0x10 & uVar1;

    uVar8 = uVar5 * uVar2;

    iVar4 = uVar6 * uVar5;

    uVar5 = uVar3 * uVar6 + uVar8;

    if (uVar5 < uVar8) {

      iVar4 = iVar4 + DAT_02016558;

    }

    uVar8 = iVar4 + (uVar5 >> 0x10 & uVar1);

    uVar5 = (uVar5 & uVar1) * 0x10000;

    uVar3 = uVar2 * uVar3 + uVar5;

    if (uVar3 < uVar5) {

      uVar8 = uVar8 + 1;

    }

    uVar3 = uVar3 + uVar7;

    if (uVar3 < uVar7) {

      uVar8 = uVar8 + 1;

    }

    uVar3 = uVar3 + param_1[2];

    if (uVar3 < param_1[2]) {

      uVar8 = uVar8 + 1;

    }

    param_1[2] = uVar3;

    if (local_3c == 3) break;

    uVar7 = local_40[3] & uVar1;

    uVar5 = local_40[3] >> 0x10 & uVar1;

    uVar9 = uVar5 * uVar2;

    iVar4 = uVar6 * uVar5;

    uVar3 = uVar7 * uVar6 + uVar9;

    if (uVar3 < uVar9) {

      iVar4 = iVar4 + DAT_02016558;

    }

    uVar5 = iVar4 + (uVar3 >> 0x10 & uVar1);

    uVar3 = (uVar3 & uVar1) * 0x10000;

    uVar7 = uVar2 * uVar7 + uVar3;

    if (uVar7 < uVar3) {

      uVar5 = uVar5 + 1;

    }

    uVar7 = uVar7 + uVar8;

    if (uVar7 < uVar8) {

      uVar5 = uVar5 + 1;

    }

    uVar7 = uVar7 + param_1[3];

    if (uVar7 < param_1[3]) {

      uVar5 = uVar5 + 1;

    }

    param_1[3] = uVar7;

    local_3c = local_3c + -4;

    if (local_3c == 0) {

      return uVar5;

    }

    local_40 = local_40 + 4;

    param_1 = param_1 + 4;

  }

  return uVar8;

}





/* BN_is_bit_set @ 0x0236F07C */



bool BN_is_bit_set(int *param_1,int param_2)



{

  int quotient;

  uint extraout_r1;

  

  if (param_2 < 0) {

    return false;

  }

  quotient = bios_div(param_2,0x20);

  bios_div(param_2,0x20);

  if (param_1[1] <= quotient) {

    return false;

  }

  return (1 << (extraout_r1 & 0xff) & *(uint *)(*param_1 + quotient * 4)) != 0;

}





/* BN_set_bit @ 0x0236F0C8 */



undefined4 BN_set_bit(int *param_1,undefined4 param_2)



{

  int quotient;

  int *piVar2;

  uint extraout_r1;

  int iVar3;

  int iVar4;

  

  quotient = bios_div(param_2,0x20);

  bios_div(param_2,0x20);

  if (param_1[1] <= quotient) {

    piVar2 = param_1;

    if (param_1[2] < quotient + 1) {

      piVar2 = (int *)bn_expand2(param_1);

    }

    if (piVar2 == (int *)0x0) {

      return 0;

    }

    iVar4 = param_1[1];

    if (iVar4 < quotient + 1) {

      iVar3 = iVar4 << 2;

      do {

        *(undefined4 *)(*param_1 + iVar3) = 0;

        iVar3 = iVar3 + 4;

        iVar4 = iVar4 + 1;

      } while (iVar4 < quotient + 1);

    }

    param_1[1] = quotient + 1;

  }

  *(uint *)(*param_1 + quotient * 4) = *(uint *)(*param_1 + quotient * 4) | 1 << (extraout_r1 & 0xff);

  return 1;

}





/* BN_ucmp @ 0x0236F140 */



int BN_ucmp(int *param_1,int *param_2)



{

  int iVar1;

  uint *puVar2;

  uint *puVar3;

  

  iVar1 = param_1[1] - param_2[1];

  if (iVar1 != 0) {

    return iVar1;

  }

  iVar1 = param_1[1] + -1;

  if (-1 < iVar1) {

    puVar3 = (uint *)(*param_1 + iVar1 * 4);

    puVar2 = (uint *)(*param_2 + iVar1 * 4);

    do {

      if (*puVar3 != *puVar2) {

        if (*puVar2 < *puVar3) {

          return 1;

        }

        return -1;

      }

      puVar3 = puVar3 + -1;

      puVar2 = puVar2 + -1;

      iVar1 = iVar1 + -1;

    } while (-1 < iVar1);

  }

  return 0;

}





/* BN_bn2bin @ 0x0236F198 */



int BN_bn2bin(int *param_1,undefined1 *param_2)



{

  int iVar1;

  int quotient;

  int iVar3;

  uint extraout_r1;

  

  iVar1 = BN_num_bits();

  quotient = bios_div(iVar1 + 7,8);

  iVar1 = quotient;

  while (0 < iVar1) {

    iVar1 = iVar1 + -1;

    iVar3 = bios_div(iVar1,4);

    bios_div(iVar1,4);

    *param_2 = (char)(*(uint *)(*param_1 + iVar3 * 4) >> ((extraout_r1 & 0x1f) << 3));

    param_2 = param_2 + 1;

  }

  return quotient;

}





/* BN_bin2bn @ 0x0236F1E8 */



int * BN_bin2bn(byte *param_1,int param_2,int *param_3)



{

  byte bVar1;

  int iVar2;

  int quotient;

  int *piVar4;

  uint uVar5;

  uint uVar6;

  uint uVar7;

  

  if (param_3 == (int *)0x0) {

    param_3 = (int *)BN_new();

  }

  if (param_3 == (int *)0x0) {

    return (int *)0x0;

  }

  uVar7 = 0;

  if (param_2 == 0) {

    param_3[1] = 0;

    return param_3;

  }

  iVar2 = (param_2 + 2) * 8;

  quotient = bios_div(iVar2 + 0x1f,0x20);

  piVar4 = param_3;

  if (param_3[2] < quotient) {

    iVar2 = bios_div(iVar2,0x20);

    piVar4 = (int *)bn_expand2(param_3,iVar2 + 1);

  }

  if (piVar4 != (int *)0x0) {

    iVar2 = (param_2 - 1U >> 2) + 1;

    param_3[1] = iVar2;

    if (param_2 != 0) {

      iVar2 = iVar2 * 4;

      uVar5 = param_2 - 1U & 3;

      do {

        param_2 = param_2 + -1;

        bVar1 = *param_1;

        param_1 = param_1 + 1;

        uVar7 = uVar7 << 8 | (uint)bVar1;

        uVar6 = uVar5 - 1;

        if (uVar5 == 0) {

          iVar2 = iVar2 + -4;

          *(uint *)(*param_3 + iVar2) = uVar7;

          uVar7 = 0;

          uVar6 = 3;

        }

        uVar5 = uVar6;

      } while (param_2 != 0);

    }

    bn_fix_top(param_3);

    return param_3;

  }

  return (int *)0x0;

}





/* BN_set_word @ 0x0236F2A0 */



undefined4 BN_set_word(undefined4 *param_1,undefined4 param_2)



{

  undefined4 *puVar1;

  

  puVar1 = param_1;

  if ((int)param_1[2] < 1) {

    puVar1 = (undefined4 *)bn_expand2(param_1,2);

  }

  if (puVar1 == (undefined4 *)0x0) {

    return 0;

  }

  param_1[3] = 0;

  param_1[1] = 0;

  *(undefined4 *)*param_1 = param_2;

  if (*(int *)*param_1 != 0) {

    param_1[1] = 1;

  }

  return 1;

}





/* BN_clear @ 0x0236F2E4 */



void BN_clear(int *param_1)



{

  if (*param_1 != 0) {

    acsign_memset(*param_1,0,param_1[2] << 2);

  }

  param_1[1] = 0;

  param_1[3] = 0;

  return;

}





/* BN_copy @ 0x0236F304 */



undefined4 * BN_copy(undefined4 *param_1,undefined4 *param_2)



{

  undefined4 *puVar1;

  

  if (param_1 != param_2) {

    puVar1 = param_1;

    if ((int)param_1[2] < (int)param_2[1]) {

      puVar1 = (undefined4 *)bn_expand2();

    }

    if (puVar1 == (undefined4 *)0x0) {

      return (undefined4 *)0x0;

    }

    acsign_memcpy(*param_1,*param_2,param_2[1] << 2);

    param_1[1] = param_2[1];

    if ((param_1[1] == 0) && ((undefined4 *)*param_1 != (undefined4 *)0x0)) {

      *(undefined4 *)*param_1 = 0;

    }

    param_1[3] = param_2[3];

  }

  return param_1;

}





/* bn_expand2 @ 0x0236F358 */



int * bn_expand2(int *param_1,int param_2)



{

  void *pvVar1;

  

  if (param_1[2] < param_2) {

    if ((param_1[4] & 2U) != 0) {

      return (int *)0x0;

    }

    pvVar1 = acsign_alloc((param_2 + 1) * 4);

    if (pvVar1 == (void *)0x0) {

      return (int *)0x0;

    }

    if (*param_1 != 0) {

      acsign_memcpy(pvVar1,*param_1,param_1[1] << 2);

      acsign_free((void *)*param_1);

    }

    *param_1 = (int)pvVar1;

    param_1[2] = param_2;

  }

  return param_1;

}





/* BN_CTX_free @ 0x0236F3AC */



void BN_CTX_free(void *param_1)



{

  int iVar1;

  int i;

  

  i = 0;

  iVar1 = (int)param_1 + 4;

  do {

    BN_clear_free(iVar1);

    iVar1 = iVar1 + 0x14;

    i = i + 1;

  } while (i < 0xc);

  if ((*(uint *)((int)param_1 + DAT_020168bc) & 1) != 0) {

    acsign_free(param_1);

  }

  return;

}





/* BN_CTX_init @ 0x0236F3E0 */



void BN_CTX_init(undefined4 *param_1)



{

  acsign_memset(param_1,0,DAT_020168dc);

  *param_1 = 0;

  *(undefined4 *)((int)param_1 + DAT_020168e0) = 0;

  return;

}





/* BN_CTX_new @ 0x0236F404 */



void * BN_CTX_new(void)



{

  void *pvVar1;

  

  pvVar1 = acsign_alloc(DAT_0201690c);

  if (pvVar1 == (void *)0x0) {

    return (void *)0x0;

  }

  BN_CTX_init();

  *(undefined4 *)((int)pvVar1 + DAT_02016910) = 1;

  return pvVar1;

}





/* BN_new @ 0x0236F434 */



undefined4 * BN_new(void)



{

  undefined4 *puVar1;

  

  puVar1 = acsign_alloc(0x14);

  if (result == (undefined4 *)0x0) {

    return (undefined4 *)0x0;

  }

  result[4] = 1;

  result[1] = 0;

  result[3] = 0;

  result[2] = 0;

  *result = 0;

  return result;

}





/* acsign_bn_init @ 0x0236F460 */



void acsign_bn_init(undefined4 param_1)



{

                    /* WARNING: Could not recover jumptable at 0x02016946. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_02016948/*0x0236FD35*/)(param_1,0,0x14);

  return;

}





/* bn_fix_top @ 0x0236F46C */



void bn_fix_top(int *param_1)



{

  int iVar1;

  int *piVar2;

  

  iVar1 = param_1[1];

  if ((0 < iVar1) && (piVar2 = (int *)(*param_1 + (iVar1 + -1) * 4), 0 < iVar1)) {

    do {

      iVar1 = *piVar2;

      piVar2 = piVar2 + -1;

      if (iVar1 != 0) {

        return;

      }

      param_1[1] = param_1[1] + -1;

    } while (0 < param_1[1]);

  }

  return;

}





/* bn_zexpand @ 0x0236F4A0 */



void bn_zexpand(int *param_1,int param_2)



{

  int iVar1;

  int iVar2;

  

  if (param_1[1] < param_2) {

    if (param_1[2] < param_2) {

      bn_expand2();

    }

    if ((*param_1 != 0) && (iVar2 = param_1[1], iVar2 < param_2)) {

      iVar1 = iVar2 << 2;

      do {

        *(undefined4 *)(*param_1 + iVar1) = 0;

        iVar1 = iVar1 + 4;

        iVar2 = iVar2 + 1;

      } while (iVar2 < param_2);

    }

  }

  return;

}





/* BN_free @ 0x0236F4DC */



void BN_free(undefined4 *param_1)



{

  if (param_1 != (undefined4 *)0x0) {

    if (((void *)*param_1 != (void *)0x0) && ((param_1[4] & 2) == 0)) {

      acsign_free((void *)*param_1);

    }

    param_1[4] = param_1[4] | DAT_020169f8;

    if ((param_1[4] & 1) != 0) {

      acsign_free(param_1);

    }

  }

  return;

}





/* BN_clear_free @ 0x0236F51C */



void BN_clear_free(int param_1)



{

  if (param_1 != 0) {

    BN_clear();

    BN_free(param_1);

  }

  return;

}





/* BN_num_bits @ 0x0236F534 */



int BN_num_bits(int *param_1)



{

  int iVar1;

  int iVar2;

  

  if (param_1[1] == 0) {

    return 0;

  }

  iVar2 = param_1[1] + -1;

  iVar1 = BN_num_bits_word(*(undefined4 *)(*param_1 + iVar2 * 4));

  return iVar2 * 0x20 + iVar1;

}





/* BN_num_bits_word @ 0x0236F55C */



int BN_num_bits_word(uint param_1)



{

  int iVar1;

  

  if ((param_1 & DAT_02016a88) == 0) {

    if ((param_1 & DAT_02016a90) == 0) {

      iVar1 = 0;

    }

    else {

      iVar1 = 8;

    }

  }

  else if ((param_1 & DAT_02016a8c) == 0) {

    iVar1 = 0x10;

  }

  else {

    iVar1 = 0x18;

  }

  param_1 = param_1 >> iVar1;

  if ((param_1 & 0xf0) != 0) {

    return *(char *)(DAT_02016a94/*0x02373490*/ + (param_1 >> 4)) + iVar1 + 4;

  }

  return *(char *)(DAT_02016a94 + param_1) + iVar1;

}





/* acsign_sha1_final @ 0x0236F5B8 */



void acsign_sha1_final(undefined1 *param_1,undefined4 *param_2)



{

  byte *pbVar1;

  byte *pbVar2;

  uint uVar3;

  undefined4 *puVar4;

  undefined4 uVar5;

  int iVar6;

  undefined4 *puVar7;

  

  puVar7 = param_2 + 7;

  iVar6 = (int)param_2[0x17] >> 2;

  uVar3 = puVar7[iVar6];

  pbVar2 = DAT_02016b98/*0x02373468*/;

  pbVar1 = DAT_02016b98;

  switch(param_2[0x17] & 3) {

  case 0:

    pbVar2 = DAT_02016b98 + 1;

    uVar3 = (uint)*DAT_02016b98 << 0x18;

  case 1:

    pbVar1 = pbVar2 + 1;

    uVar3 = uVar3 | (uint)*pbVar2 << 0x10;

  case 2:

    pbVar2 = pbVar1 + 1;

    uVar3 = uVar3 | (uint)*pbVar1 << 8;

  case 3:

    uVar3 = uVar3 | *pbVar2;

  default:

    puVar7[iVar6] = uVar3;

    iVar6 = iVar6 + 1;

    if (0x37 < (int)param_2[0x17]) {

      if (iVar6 < 0x10) {

        i = puVar7 + iVar6;

        do {

          *i = 0;

          i = i + 1;

          iVar6 = iVar6 + 1;

        } while (iVar6 < 0x10);

      }

      (*(code *)param_2[0x18])(param_2,puVar7,0x40);

      i = 0;

    }

    if (i < 0xe) {

      j = puVar7 + i;

      do {

        *j = 0;

        j = j + 1;

        i = i + 1;

      } while (i < 0xe);

    }

    param_2[0x15] = param_2[6];

    param_2[0x16] = param_2[5];

    (*(code *)param_2[0x18])(param_2,puVar7,0x40);

    uVar5 = *param_2;

    *param_1 = (char)((uint)uVar5 >> 0x18);

    param_1[1] = (char)((uint)uVar5 >> 0x10);

    param_1[2] = (char)((uint)uVar5 >> 8);

    param_1[3] = (char)uVar5;

    uVar5 = param_2[1];

    param_1[4] = (char)((uint)uVar5 >> 0x18);

    param_1[5] = (char)((uint)uVar5 >> 0x10);

    param_1[6] = (char)((uint)uVar5 >> 8);

    param_1[7] = (char)uVar5;

    uVar5 = param_2[2];

    param_1[8] = (char)((uint)uVar5 >> 0x18);

    param_1[9] = (char)((uint)uVar5 >> 0x10);

    param_1[10] = (char)((uint)uVar5 >> 8);

    param_1[0xb] = (char)uVar5;

    uVar5 = param_2[3];

    param_1[0xc] = (char)((uint)uVar5 >> 0x18);

    param_1[0xd] = (char)((uint)uVar5 >> 0x10);

    param_1[0xe] = (char)((uint)uVar5 >> 8);

    param_1[0xf] = (char)uVar5;

    uVar5 = param_2[4];

    param_1[0x10] = (char)((uint)uVar5 >> 0x18);

    param_1[0x11] = (char)((uint)uVar5 >> 0x10);

    param_1[0x12] = (char)((uint)uVar5 >> 8);

    param_1[0x13] = (char)uVar5;

    param_2[0x17] = 0;

    return;

  }

}





/* acsign_sha1_update @ 0x0236FA3C */



void acsign_sha1_update(int param_1,byte *param_2,uint param_3)



{

  byte *pbVar1;

  byte *pbVar2;

  byte bVar3;

  uint uVar4;

  int iVar5;

  int i;

  int iVar7;

  uint uVar8;

  uint *puVar9;

  byte *pbVar10;

  uint *puVar11;

  uint uVar12;

  int iVar13;

  byte *pbVar14;

  

  if (param_3 == 0) {

    return;

  }

  uVar4 = *(uint *)(param_1 + 0x14) + param_3 * 8;

  if (uVar4 < *(uint *)(param_1 + 0x14)) {

    *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0x18) + 1;

  }

  *(uint *)(param_1 + 0x18) = *(int *)(param_1 + 0x18) + (param_3 >> 0x1d);

  *(uint *)(param_1 + 0x14) = uVar4;

  uVar4 = *(uint *)(param_1 + 0x5c);

  if (uVar4 != 0) {

    iVar13 = param_1 + 0x1c;

    iVar7 = (int)uVar4 >> 2;

    uVar8 = uVar4 & 3;

    if (uVar4 + param_3 < 0x40) {

      *(uint *)(param_1 + 0x5c) = uVar4 + param_3;

      if (3 < uVar8 + param_3) {

        iVar5 = (int)*(uint *)(param_1 + 0x5c) >> 2;

        uVar4 = *(uint *)(param_1 + 0x5c) & 3;

        uVar12 = *(uint *)(iVar13 + i * 4);

        switch(uVar8) {

        case 0:

          bVar3 = *param_2;

          param_2 = param_2 + 1;

          uVar12 = (uint)bVar3 << 0x18;

        case 1:

          bVar3 = *param_2;

          param_2 = param_2 + 1;

          uVar12 = uVar12 | (uint)bVar3 << 0x10;

        case 2:

          bVar3 = *param_2;

          param_2 = param_2 + 1;

          uVar12 = uVar12 | (uint)bVar3 << 8;

        case 3:

          bVar3 = *param_2;

          param_2 = param_2 + 1;

          uVar12 = uVar12 | bVar3;

        }

        iVar6 = i + 1;

        *(uint *)(iVar13 + i * 4) = uVar12;

        if (iVar6 < iVar5) {

          puVar9 = (uint *)(iVar13 + iVar6 * 4);

          do {

            bVar3 = *param_2;

            pbVar1 = param_2 + 1;

            pbVar2 = param_2 + 2;

            pbVar14 = param_2 + 3;

            param_2 = param_2 + 4;

            *puVar9 = (uint)bVar3 << 0x18 | (uint)*pbVar1 << 0x10 | (uint)*pbVar2 << 8 |

                      (uint)*pbVar14;

            puVar9 = puVar9 + 1;

            iVar6 = iVar6 + 1;

          } while (iVar6 < iVar5);

        }

        if (uVar4 == 0) {

          return;

        }

        uVar8 = 0;

        param_2 = param_2 + uVar4;

        if (uVar4 != 1) {

          if (uVar4 != 2) {

            if (uVar4 != 3) goto LAB_020170be;

            param_2 = param_2 + -1;

            uVar8 = (uint)*param_2 << 8;

          }

          param_2 = param_2 + -1;

          uVar8 = uVar8 | (uint)*param_2 << 0x10;

        }

        uVar8 = uVar8 | (uint)param_2[-1] << 0x18;

LAB_020170be:

        *(uint *)(iVar13 + iVar6 * 4) = uVar8;

        return;

      }

      uVar4 = *(uint *)(iVar13 + i * 4);

      if (uVar8 == 0) {

        bVar3 = *param_2;

        param_2 = param_2 + 1;

        uVar4 = (uint)bVar3 << 0x18;

        param_3 = param_3 - 1;

        if (param_3 == 0) goto LAB_0201701a;

LAB_02017006:

        bVar3 = *param_2;

        param_2 = param_2 + 1;

        uVar4 = uVar4 | (uint)bVar3 << 0x10;

        if (param_3 == 1) goto LAB_0201701a;

      }

      else {

        if (uVar8 == 1) goto LAB_02017006;

        if (uVar8 != 2) goto LAB_0201701a;

      }

      uVar4 = uVar4 | (uint)*param_2 << 8;

LAB_0201701a:

      *(uint *)(iVar13 + i * 4) = uVar4;

      return;

    }

    uVar4 = *(uint *)(iVar13 + i * 4);

    switch(uVar8) {

    case 0:

      bVar3 = *param_2;

      param_2 = param_2 + 1;

      uVar4 = (uint)bVar3 << 0x18;

    case 1:

      bVar3 = *param_2;

      param_2 = param_2 + 1;

      uVar4 = uVar4 | (uint)bVar3 << 0x10;

    case 2:

      bVar3 = *param_2;

      param_2 = param_2 + 1;

      uVar4 = uVar4 | (uint)bVar3 << 8;

    case 3:

      bVar3 = *param_2;

      param_2 = param_2 + 1;

      uVar4 = uVar4 | bVar3;

    default:

      iVar5 = i + 1;

      *(uint *)(iVar13 + i * 4) = uVar4;

      if (iVar5 < 0x10) {

        puVar9 = (uint *)(iVar13 + iVar5 * 4);

        do {

          bVar3 = *param_2;

          pbVar1 = param_2 + 1;

          pbVar2 = param_2 + 2;

          pbVar14 = param_2 + 3;

          param_2 = param_2 + 4;

          *puVar9 = (uint)bVar3 << 0x18 | (uint)*pbVar1 << 0x10 | (uint)*pbVar2 << 8 |

                    (uint)*pbVar14;

          puVar9 = puVar9 + 1;

          iVar5 = iVar5 + 1;

        } while (iVar5 < 0x10);

      }

      param_3 = param_3 - (0x40 - *(int *)(param_1 + 0x5c));

      (**(code **)(param_1 + 0x60))(param_1,iVar13);

      *(undefined4 *)(param_1 + 0x5c) = 0;

    }

  }

  for (; 0x3f < param_3; param_3 = param_3 - 0x40) {

    puVar9 = (uint *)(param_1 + 0x1c);

    i = 4;

    do {

      *puVar9 = (uint)*param_2 << 0x18 | (uint)param_2[1] << 0x10 | (uint)param_2[2] << 8 |

                (uint)param_2[3];

      puVar9[1] = (uint)param_2[4] << 0x18 | (uint)param_2[5] << 0x10 | (uint)param_2[6] << 8 |

                  (uint)param_2[7];

      puVar9[2] = (uint)param_2[8] << 0x18 | (uint)param_2[9] << 0x10 | (uint)param_2[10] << 8 |

                  (uint)param_2[0xb];

      pbVar1 = param_2 + 0xc;

      pbVar2 = param_2 + 0xd;

      pbVar14 = param_2 + 0xe;

      pbVar10 = param_2 + 0xf;

      param_2 = param_2 + 0x10;

      puVar11 = puVar9 + 3;

      puVar9 = puVar9 + 4;

      *puVar11 = (uint)*pbVar1 << 0x18 | (uint)*pbVar2 << 0x10 | (uint)*pbVar14 << 8 |

                 (uint)*pbVar10;

      i = i + -1;

    } while (0 < i);

    (**(code **)(param_1 + 0x60))(param_1,param_1 + 0x1c,0x40);

  }

  *(uint *)(param_1 + 0x5c) = param_3;

  i = 0;

  puVar9 = (uint *)(param_1 + 0x1c);

  if (0 < (int)param_3 >> 2) {

    do {

      bVar3 = *param_2;

      pbVar1 = param_2 + 1;

      pbVar2 = param_2 + 2;

      pbVar14 = param_2 + 3;

      param_2 = param_2 + 4;

      *puVar9 = (uint)bVar3 << 0x18 | (uint)*pbVar1 << 0x10 | (uint)*pbVar2 << 8 | (uint)*pbVar14;

      i = i + 1;

      puVar9 = puVar9 + 1;

    } while (i < (int)param_3 >> 2);

  }

  uVar4 = 0;

  param_3 = param_3 & 3;

  param_2 = param_2 + param_3;

  if (param_3 != 1) {

    if (param_3 != 2) {

      if (param_3 != 3) goto LAB_020171a8;

      param_2 = param_2 + -1;

      uVar4 = (uint)*param_2 << 8;

    }

    param_2 = param_2 + -1;

    uVar4 = uVar4 | (uint)*param_2 << 0x10;

  }

  uVar4 = uVar4 | (uint)param_2[-1] << 0x18;

LAB_020171a8:

  ((uint *)(param_1 + 0x1c))[i] = uVar4;

  return;

}





/* acsign_sha1_init @ 0x0236FCD4 */



void acsign_sha1_init(undefined4 *param_1)



{

  *param_1 = DAT_020171d8;

  param_1[1] = DAT_020171dc;

  param_1[2] = DAT_020171e0;

  param_1[3] = DAT_020171e4;

  param_1[4] = DAT_020171e8;

  param_1[5] = 0;

  param_1[6] = 0;

  param_1[0x17] = 0;

  param_1[0x18] = DAT_020171ec/*0x0236F6BD*/;

  return;

}





/* acsign_memcpy @ 0x0236FD10 */



int acsign_memcpy(int param_1,int param_2)



{

  if ((param_1 != 0) && (param_2 != 0)) {

    bios_memcpy(param_2,param_1);

    return param_1;

  }

  return 0;

}





/* acsign_memset @ 0x0236FD34 */



int acsign_memset(int param_1,undefined1 param_2)



{

  if (param_1 == 0) {

    return 0;

  }

  bios_strlen16(param_1,param_2);

  return param_1;

}





/* acsign_free @ 0x0236FD54 */



void acsign_free(void *ptr)



{

  int iVar1;

  int *piVar2;

  int *piVar3;

  int *piVar4;

  

  if (ptr != (void *)0x0) {

    piVar3 = (int *)((int)ptr + -8);

    piVar2 = piVar3 + *(int *)((int)ptr + -8);

    iVar1 = *(int *)((int)ptr + -8);

    if ((*(int *)((int)ptr + -8) == piVar2[-1]) && (*(int *)((int)ptr + -4) == piVar2[-2])) {

      if ((piVar3 != DAT_020172bc/*0x02390A14*/) &&

         (piVar4 = piVar3 + -*(int *)((int)ptr + -0xc), piVar4[1] == DAT_020172c0)) {

        iVar1 = iVar1 + *piVar4;

        piVar3 = piVar4;

      }

      if ((piVar2 != DAT_020172c4/*0x02398A14*/) && (piVar4 = piVar2 + *piVar2, piVar4[-2] == DAT_020172c0)) {

        iVar1 = iVar1 + piVar4[-1];

        piVar2 = piVar4;

      }

      piVar2[-1] = iVar1;

      *piVar3 = piVar2[-1];

      piVar2[-2] = DAT_020172c0;

      piVar3[1] = piVar2[-2];

    }

  }

  return;

}





/* acsign_alloc @ 0x0236FDE8 */



void * acsign_alloc(int size)



{

  uint *puVar1;

  uint uVar2;

  uint *puVar3;

  uint uVar4;

  uint uVar5;

  uint uVar6;

  uint *puVar7;

  uint uVar8;

  

  ctx = DAT_02017374/*0x02398A14*/;

  if (size == 0) {

    return (void *)0x0;

  }

  if (size < 0x10) {

    size = 0x10;

  }

  uVar2 = size + 3U >> 2;

  uVar5 = uVar2 + 4;

  base = DAT_02017370/*0x02390A14*/;

  while (base < DAT_02017374) {

    uVar8 = *base;

    if (base[1] == DAT_02017378) {

      base = base + uVar8;

    }

    else {

      if (uVar2 + 0xc <= uVar8) goto LAB_02017314;

      base = base + uVar8;

    }

  }

  base = (uint *)0x0;

LAB_02017314:

  if (base == (uint *)0x0) {

    return (void *)0x0;

  }

  uVar6 = *base;

  uVar4 = base[1];

  *base = uVar5;

  uVar8 = DAT_02017378;

  base[1] = DAT_02017378;

  puVar3 = base + *base;

  puVar3[-1] = uVar5;

  puVar3[-2] = uVar8;

  if (puVar3 < ctx) {

    *puVar3 = uVar6 - uVar5;

    puVar3[1] = uVar4;

    uVar8 = *puVar3;

    puVar3[uVar8 - 1] = uVar6 - uVar5;

    puVar3[uVar8 - 2] = uVar4;

  }

  acsign_memset(puVar7 + 2,0,base * 4);

  return puVar7 + 2;

}





/* acsign_heap_init @ 0x0236FE9C */



void acsign_heap_init(void)



{

  int ctx;

  uint *ctx;

  uint uVar3;

  uint uVar4;

  

  ctx = DAT_02017398/*0x02390A14*/;

  ctx = DAT_02017394/*0x02398A14*/;

  uVar4 = (uint)(DAT_02017394 - (int)DAT_02017398) >> 2;

  *DAT_02017398 = uVar4;

  uVar3 = DAT_0201739c;

  ctx[1] = DAT_0201739c;

  *(uint *)(ctx + -4) = uVar4;

  *(uint *)(ctx + -8) = uVar3;

  return;

}





/* acsign_check_digest @ 0x0236FEC0 */



void acsign_check_digest(undefined4 param_1,int param_2)



{

  int ctx;

  undefined1 auStack_1c [20];

  

  ctx = acsign_digest(auStack_1c,*(undefined4 *)(param_2 + 0xc),*(undefined4 *)(param_2 + 0x1c),

                       *(undefined4 *)(param_2 + 0x24),*(undefined4 *)(param_2 + 0x2c),

                       *(undefined4 *)(param_2 + 0x34),*(undefined4 *)(param_2 + 0xc0));

  if (ctx != 0) {

    acsign_compare(param_1,auStack_1c);

  }

  return;

}





/* acsign_decrypt_info @ 0x0236FEF8 */



void acsign_decrypt_info(undefined4 param_1,int param_2)



{

                    /* WARNING: Could not recover jumptable at 0x020173e0. Too many branches */

                    /* WARNING: Treating indirect jump as call */

  (*DAT_020173e8/*0x0236C9D1*/)(param_1,param_2 + 0x40,DAT_020173e4/*0x02373A04*/);

  return;

}





/* WmClearFifoRecvFlag @ 0x0236FF0C */



void WmClearFifoRecvFlag(void)



{

  if ((*DAT_02017400 & 1) != 0) {

    *DAT_02017400 = *DAT_02017400 & 0xfffe;

  }

  return;

}





/* WmReceiveFifo @ 0x0236FF24 */



void WmReceiveFifo(undefined4 param_1,ushort *param_2,int param_3)



{

  ushort uVar1;

  int *piVar2;

  undefined2 *puVar3;

  code *pcVar4;

  int iVar5;

  uint unaff_r4;

  uint uVar6;

  ushort unaff_r6;

  ushort *unaff_r7;

  

  if (param_3 == 0) {

    bios_spi_seek(*(undefined4 *)(*DAT_02017594/*0x02398A18*/ + 0x10),DAT_02017598);

    bios_spi_seek(*(undefined4 *)(*DAT_02017594 + 4),DAT_0201759c);

    piVar2 = DAT_02017594;

    uVar1 = *param_2;

    if (uVar1 < 0x26) {

      if (((uVar1 == 0xe) && (((uint)param_2[2] + DAT_020175a0 & 0xffff) < 2)) && (param_2[1] == 0))

      {

        bios_spi_seek(*(undefined4 *)(param_2 + 4),

                        *(undefined2 *)(*(int *)(*DAT_02017594 + 4) + 0x4a));

      }

      pcVar4 = *(code **)(*DAT_02017594 + (uint)*param_2 * 4 + 0x14);

      if (pcVar4 != (code *)0x0) {

        (*pcVar4)(param_2);

      }

      ctx = DAT_020175a4/*0x02398A58*/;

      uVar1 = *param_2;

      if ((uVar1 == 8) || (uVar1 == 0xc)) {

        if (uVar1 == 8) {

          unaff_r4 = (uint)param_2[4];

          unaff_r6 = param_2[8];

          unaff_r7 = param_2 + 5;

        }

        else if (uVar1 == 0xc) {

          unaff_r4 = (uint)param_2[4];

          unaff_r6 = param_2[8];

          unaff_r7 = param_2 + 5;

        }

        if ((unaff_r4 == 7) || (unaff_r4 == 9)) {

          *DAT_020175a4 = 0x82;

          puVar3[1] = 0;

          puVar3[2] = (short)unaff_r4;

          *(undefined4 *)(puVar3 + 4) = 0;

          *(undefined4 *)(puVar3 + 6) = 0;

          puVar3[8] = 0;

          puVar3[9] = unaff_r6;

          puVar3[0xd] = (short)DAT_020175a8;

          bios_memcpy16(unaff_r7,DAT_020175ac/*0x02398A6C*/,6);

          puVar3 = DAT_020175a4;

          piVar2 = DAT_02017594;

          i = 0;

          do {

            puVar3[3] = (short)i;

            iVar5 = *piVar2 + i * 4;

            if (*(int *)(iVar5 + 0xb0) != 0) {

              *(undefined4 *)(puVar3 + 0xe) = *(undefined4 *)(iVar5 + 0xf0);

              (**(code **)(iVar5 + 0xb0))(puVar3);

            }

            i = i + 1 & 0xffff;

          } while (i < 0x10);

        }

      }

      if ((*param_2 == 2) && (param_2[1] == 0)) {

        WM_Finish();

        return;

      }

    }

    else if (uVar1 == 0x80) {

      if (param_2[1] == 0x13) {

        bios_irq_restore();

      }

      if (*(code **)(*DAT_02017594 + 0xac) != (code *)0x0) {

        (**(code **)(*DAT_02017594 + 0xac))(param_2);

      }

    }

    else if (uVar1 == 0x82) {

      iVar5 = *DAT_02017594 + (uint)param_2[3] * 4;

      if (*(int *)(iVar5 + 0xb0) != 0) {

        *(undefined4 *)(param_2 + 0xe) = *(undefined4 *)(iVar5 + 0xf0);

        bios_spi_seek(*(undefined4 *)(param_2 + 4),*(undefined2 *)(*(int *)(*piVar2 + 4) + 0x4a));

        (**(code **)(*DAT_02017594 + (uint)param_2[3] * 4 + 0xb0))(param_2);

      }

    }

    else if (uVar1 == 0x81) {

      *param_2 = 0xf;

      if (*(code **)(param_2 + 10) != (code *)0x0) {

        (**(code **)(param_2 + 10))(param_2);

      }

    }

    bios_spi_seek(*(undefined4 *)(*DAT_02017594 + 0x10),DAT_02017598);

    WmClearFifoRecvFlag();

  }

  return;

}





/* WMi_CheckStateEx @ 0x023700D0 */



int WMi_CheckStateEx(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)



{

  uint *puVar1;

  int iVar2;

  uint local_c [3];

  

  local_c[0] = param_2;

  local_c[1] = param_3;

  local_c[2] = param_4;

  iVar2 = WMi_CheckInitialized();

  if (iVar2 == 0) {

    bios_spi_seek(*(undefined4 *)(*DAT_02017600/*0x02398A18*/ + 4),2);

    iVar2 = 3;

    puVar1 = local_c;

    for (; param_1 != 0; param_1 = param_1 + -1) {

      if (*puVar1 == (uint)**(ushort **)(*DAT_02017600 + 4)) {

        iVar2 = 0;

      }

      puVar1 = puVar1 + 1;

    }

  }

  return iVar2;

}





/* WMi_CheckIdle @ 0x02370124 */



int WMi_CheckIdle(void)



{

  int iVar1;

  

  iVar1 = WMi_CheckInitialized();

  if (iVar1 == 0) {

    bios_spi_seek(*(undefined4 *)(*DAT_02017638/*0x02398A18*/ + 4),2);

    if (**(ushort **)(*DAT_02017638 + 4) < 2) {

      return 3;

    }

    iVar1 = 0;

  }

  return iVar1;

}





/* WMi_CheckInitialized @ 0x0237015C */



undefined4 WMi_CheckInitialized(void)



{

  if (*DAT_0201764c/*0x02398A14*/ != 0) {

    return 0;

  }

  return 3;

}





/* WMi_GetSystemWork @ 0x02370170 */



undefined4 WMi_GetSystemWork(void)



{

  return *DAT_02017658/*0x02398A18*/;

}





/* WMi_SendCommand @ 0x0237017C */



undefined4 WMi_SendCommand(undefined2 param_1,ushort param_2,undefined4 param_3,undefined4 param_4)



{

  int iVar1;

  int iVar2;

  undefined4 *puVar3;

  undefined2 *local_20;

  undefined4 local_8 [2];

  

  local_8[0] = param_3;

  local_8[1] = param_4;

  bios_spi_open(DAT_02017704/*0x02398A1C*/,&local_20,1);

  if (param_2 == 0) {

    bios_dma_flush(*(undefined4 *)(*DAT_02017708/*0x02398A18*/ + 0xc),DAT_0201770c);

    bios_spi_seek(local_20,DAT_0201770c);

    bios_memset_fast(*(undefined2 *)(*DAT_02017708 + DAT_02017710),

                    *(undefined4 *)(*DAT_02017708 + 0xc),local_20,DAT_0201770c);

  }

  *local_20 = param_1;

  i = 0;

  if (param_2 != 0) {

    iVar1 = 0;

    puVar3 = local_8;

    do {

      *(undefined4 *)((int)local_20 + iVar1 + 4) = *puVar3;

      iVar1 = iVar1 + 4;

      i = i + 1;

      puVar3 = puVar3 + 1;

    } while (i < (int)(uint)param_2);

  }

  bios_dma_flush(local_20,DAT_0201770c);

  iVar2 = bios_sjis_to_utf16(10,local_20,0);

  bios_spi_transfer(DAT_02017704,local_20,1);

  if (iVar2 < 0) {

    return 8;

  }

  return 2;

}





/* WMi_SetCallbackTable @ 0x02370234 */



void WMi_SetCallbackTable(int param_1,undefined4 param_2)



{

  *(undefined4 *)(*DAT_02017720/*0x02398A18*/ + param_1 * 4 + 0x14) = param_2;

  return;

}





/* WM_Finish @ 0x02370244 */



int WM_Finish(void)



{

  int iVar1;

  

  iVar1 = WMi_CheckInitialized();

  if (iVar1 != 0) {

    return 3;

  }

  iVar1 = WMi_CheckStateEx(1,0);

  if (iVar1 == 0) {

    WmClearFifoRecvFlag();

    bios_utf16_to_sjis(10,0);

    iVar1 = 0;

    *DAT_02017760/*0x02398A18*/ = 0;

    *DAT_02017764/*0x02398A14*/ = 0;

  }

  return iVar1;

}





/* WM_Init @ 0x02370288 */



undefined4 WM_Init(int *param_1,uint param_2)



{

  short *psVar1;

  uint *puVar2;

  undefined4 uVar3;

  int iVar4;

  int iVar5;

  uint uVar6;

  int iVar7;

  

  psVar1 = DAT_0201787c/*0x02398A14*/;

  if (*DAT_0201787c != 0) {

    return 3;

  }

  *DAT_0201787c = 1;

  if (param_1 == (int *)0x0) {

    *psVar1 = 0;

    return 6;

  }

  if (3 < param_2) {

    *psVar1 = 0;

    return 6;

  }

  if (((uint)param_1 & 0x1f) != 0) {

    *psVar1 = 0;

    return 6;

  }

  bios_utf16_strlen();

  iVar4 = bios_utf16_compare(10,1);

  if (iVar4 == 0) {

    *DAT_0201787c = 0;

    return 4;

  }

  bios_spi_seek(param_1,DAT_02017880);

  bios_memzero(0,param_1,DAT_02017880);

  ctx = DAT_02017884/*0x02398A18*/;

  *DAT_02017884 = (uint)param_1;

  *param_1 = (int)param_1 + DAT_02017888;

  iVar4 = DAT_0201788c;

  ((int *)*puVar2)[1] = *(int *)*puVar2 + DAT_0201788c;

  *(int *)(*puVar2 + 0xc) = *(int *)(*puVar2 + 4) + DAT_02017890;

  *(int *)(*puVar2 + 0x10) = *(int *)(*puVar2 + 0xc) + iVar4;

  WmClearFifoRecvFlag();

  puVar2 = DAT_02017884;

  *(short *)(*DAT_02017884 + DAT_02017894) = (short)param_2;

  i = 0;

  *(undefined4 *)(*puVar2 + DAT_02017898) = 0;

  do {

    WM_SetPortCallback(i & 0xffff,0,0);

    i = i + 1;

  } while ((int)i < 0x10);

  bios_spi_complete(DAT_0201789c/*0x02398A1C*/,DAT_020178a0/*0x02398A30*/,10);

  uVar3 = DAT_0201789c;

  iVar4 = DAT_0201788c;

  i = 0;

  ctx = DAT_020178a4/*0x02398AA0*/;

  do {

    bios_spi_transfer(uVar3,ctx,1);

    ctx = ctx + iVar4;

    i = i + 1;

  } while (i < 10);

  bios_utf16_to_sjis(10,DAT_020178a8/*0x0236FF25*/);

  return 0;

}





/* WM_GetLinkLevel @ 0x023703CC */



undefined2 WM_GetLinkLevel(void)



{

  short sVar1;

  int iVar2;

  int iVar3;

  short *psVar4;

  

  iVar2 = WMi_GetSystemWork();

  iVar3 = WMi_CheckInitialized();

  if (iVar3 != 0) {

    return 0;

  }

  bios_spi_seek(*(undefined4 *)(iVar2 + 4),2);

  psVar4 = *(short **)(iVar2 + 4);

  sVar1 = *psVar4;

  if (sVar1 == 9) {

    bios_spi_seek((int)psVar4 + DAT_02017918,2);

    psVar4 = *(short **)(iVar2 + 4);

    if (*(short *)((int)psVar4 + DAT_02017918) == 0) {

      return 0;

    }

  }

  else if ((sVar1 != 10) && (sVar1 != 0xb)) {

    return 0;

  }

  bios_spi_seek(psVar4 + 0x5e,2);

  return *(undefined2 *)(*(int *)(iVar2 + 4) + 0xbc);

}





/* WM_GetAllowedChannel @ 0x0237043C */



undefined2 WM_GetAllowedChannel(void)



{

  int iVar1;

  int iVar2;

  

  iVar1 = WMi_GetSystemWork();

  iVar2 = WMi_CheckIdle();

  if (iVar2 != 0) {

    return 0;

  }

  bios_spi_seek(*(int *)(iVar1 + 4) + DAT_0201794c,2);

  return *(undefined2 *)(*(int *)(iVar1 + 4) + DAT_0201794c);

}





/* WM_GetMPReceiveBufferSize @ 0x02370470 */



int WM_GetMPReceiveBufferSize(void)



{

  short sVar1;

  int iVar2;

  int iVar3;

  uint uVar4;

  

  iVar2 = WMi_GetSystemWork();

  iVar3 = WMi_CheckStateEx(2,7,8);

  if (iVar3 != 0) {

    return 0;

  }

  bios_spi_seek(*(int *)(iVar2 + 4) + 0x10,4);

  if (*(int *)(*(int *)(iVar2 + 4) + 0x10) == 1) {

    return 0;

  }

  bios_spi_seek(*(int *)(iVar2 + 4) + DAT_020179e4,2);

  sVar1 = *(short *)(*(int *)(iVar2 + 4) + DAT_020179e4);

  bios_spi_seek(*(int *)(iVar2 + 4) + DAT_020179e8,2);

  uVar4 = (uint)*(ushort *)(*(int *)(iVar2 + 4) + DAT_020179e8);

  if (sVar1 == 0) {

    bios_spi_seek(*(int *)(iVar2 + 4) + 0xf6,2);

    return ((uint)*(ushort *)(*(int *)(iVar2 + 4) + 0xf6) * (uVar4 + 0xc) + 0x29 & 0xffffffe0) << 1;

  }

  return (uVar4 + 0x51 & 0xffffffe0) << 1;

}





/* WM_GetMPSendBufferSize @ 0x0237050C */



uint WM_GetMPSendBufferSize(void)



{

  int iVar1;

  int iVar2;

  

  iVar1 = WMi_GetSystemWork();

  iVar2 = WMi_CheckStateEx(2,7,8);

  if (iVar2 != 0) {

    return 0;

  }

  bios_spi_seek(*(int *)(iVar1 + 4) + 0x10,4);

  if (*(int *)(*(int *)(iVar1 + 4) + 0x10) == 1) {

    return 0;

  }

  bios_spi_seek(*(int *)(iVar1 + 4) + DAT_02017a40,4);

  return *(ushort *)(*(int *)(iVar1 + 4) + DAT_02017a40) + 0x1f & 0xffffffe0;

}





/* WM_ReadStatus @ 0x02370564 */



int WM_ReadStatus(int param_1)



{

  int iVar1;

  int iVar2;

  

  iVar1 = WMi_GetSystemWork();

  iVar2 = WMi_CheckInitialized();

  if (iVar2 == 0) {

    if (param_1 == 0) {

      return 6;

    }

    bios_spi_seek(*(undefined4 *)(iVar1 + 4),DAT_02017a84);

    bios_memcmp(*(undefined4 *)(iVar1 + 4),param_1,DAT_02017a84);

    iVar2 = 0;

  }

  return iVar2;

}





/* WM_SetPortCallback @ 0x023705A8 */



int WM_SetPortCallback(int param_1,undefined4 param_2,undefined4 param_3)



{

  undefined4 uVar1;

  int iVar2;

  

  uVar1 = bios_irq_disable();

  iVar2 = WMi_CheckInitialized();

  if (iVar2 != 0) {

    bios_irq_enable(uVar1);

    return iVar2;

  }

  iVar2 = WMi_GetSystemWork();

  iVar2 = iVar2 + param_1 * 4;

  *(undefined4 *)(iVar2 + 0xb0) = param_2;

  *(undefined4 *)(iVar2 + 0xf0) = param_3;

  bios_irq_enable(uVar1);

  return 0;

}





/* WM_SetIndCallback @ 0x023705F4 */



int WM_SetIndCallback(undefined4 param_1)



{

  undefined4 uVar1;

  int iVar2;

  

  uVar1 = bios_irq_disable();

  iVar2 = WMi_CheckInitialized();

  if (iVar2 != 0) {

    bios_irq_enable(uVar1);

    return iVar2;

  }

  iVar2 = WMi_GetSystemWork();

  *(undefined4 *)(iVar2 + 0xac) = param_1;

  bios_irq_enable(uVar1);

  return 0;

}





/* WM_Disconnect @ 0x0237062C */



int WM_Disconnect(undefined4 param_1,uint param_2)



{

  short sVar1;

  int iVar2;

  int iVar3;

  

  iVar2 = WMi_GetSystemWork();

  iVar3 = WMi_CheckStateEx(5,7,9,8,10,0xb);

  if (iVar3 == 0) {

    sVar1 = **(short **)(iVar2 + 4);

    if ((sVar1 == 7) || (sVar1 == 9)) {

      if ((param_2 == 0) || (0xf < param_2)) {

        return 6;

      }

      bios_spi_seek((int)*(short **)(iVar2 + 4) + DAT_02017ba4,2);

      if (((uint)*(ushort *)(*(int *)(iVar2 + 4) + DAT_02017ba4) & 1 << (param_2 & 0xff)) == 0) {

        return 7;

      }

    }

    else if (param_2 != 0) {

      return 6;

    }

    WMi_SetCallbackTable(0xd,param_1);

    iVar3 = WMi_SendCommand(0xd,1,1 << (param_2 & 0xff));

    if (iVar3 == 0) {

      iVar3 = 2;

    }

  }

  return iVar3;

}





/* WM_StartConnect @ 0x023706C8 */



int WM_StartConnect(undefined4 param_1,int param_2,int param_3)



{

  int iVar1;

  undefined2 *puVar2;

  

  iVar1 = WMi_CheckStateEx(1,2);

  if (iVar1 == 0) {

    if (param_2 == 0) {

      return 6;

    }

    bios_dma_flush(param_2,0xc0);

    WMi_SetCallbackTable(0xc,param_1);

    iVar1 = WMi_GetSystemWork();

    puVar2 = *(undefined2 **)(iVar1 + 0xc);

    *puVar2 = 0xc;

    *(int *)(puVar2 + 2) = param_2;

    if (param_3 == 0) {

      bios_strlen16(puVar2 + 4,0,0x18);

    }

    else {

      bios_memcpy(param_3,puVar2 + 4,0x18);

    }

    iVar1 = WMi_SendCommand(0xc,0);

    if (iVar1 == 0) {

      iVar1 = 2;

    }

  }

  return iVar1;

}





/* WM_EndScan @ 0x02370734 */



int WM_EndScan(undefined4 param_1)



{

  int iVar1;

  

  iVar1 = WMi_CheckStateEx(1,5);

  if (iVar1 == 0) {

    WMi_SetCallbackTable(0xb,param_1);

    iVar1 = WMi_SendCommand(0xb,0);

    if (iVar1 == 0) {

      iVar1 = 2;

    }

  }

  return iVar1;

}





/* WM_StartScan @ 0x02370760 */



int WM_StartScan(undefined4 param_1,int *param_2)



{

  int iVar1;

  undefined2 *puVar2;

  

  iVar1 = WMi_CheckStateEx(3,2,3,5);

  if (iVar1 == 0) {

    if (param_2 == (int *)0x0) {

      return 6;

    }

    if (*param_2 == 0) {

      return 6;

    }

    if ((*(ushort *)(param_2 + 1) == 0) || (0xe < *(ushort *)(param_2 + 1))) {

      return 6;

    }

    bios_dma_flush(param_2,0x20);

    WMi_SetCallbackTable(10,param_1);

    iVar1 = WMi_GetSystemWork();

    puVar2 = *(undefined2 **)(iVar1 + 0xc);

    *puVar2 = 10;

    puVar2[1] = (short)param_2[1];

    *(int *)(puVar2 + 2) = *param_2;

    puVar2[4] = *(undefined2 *)((int)param_2 + 6);

    puVar2[5] = (short)param_2[2];

    puVar2[6] = *(undefined2 *)((int)param_2 + 10);

    puVar2[7] = (short)param_2[3];

    iVar1 = WMi_SendCommand(10,0);

    if (iVar1 == 0) {

      iVar1 = 2;

    }

  }

  return iVar1;

}





/* WM_EndParent @ 0x023707F0 */



int WM_EndParent(undefined4 param_1)



{

  int iVar1;

  

  iVar1 = WMi_CheckStateEx(1,7);

  if (iVar1 == 0) {

    WMi_SetCallbackTable(9,param_1);

    iVar1 = WMi_SendCommand(9,0);

    if (iVar1 == 0) {

      iVar1 = 2;

    }

  }

  return iVar1;

}





/* WM_StartParent @ 0x0237081C */



int WM_StartParent(undefined4 param_1)



{

  int iVar1;

  

  iVar1 = WMi_CheckStateEx(1,2);

  if (iVar1 == 0) {

    WMi_SetCallbackTable(8,param_1);

    iVar1 = WMi_SendCommand(8,0);

    if (iVar1 == 0) {

      iVar1 = 2;

    }

  }

  return iVar1;

}





/* WmCheckParentParameter @ 0x02370848 */



undefined4 WmCheckParentParameter(int param_1)



{

  if (0x70 < *(ushort *)(param_1 + 4)) {

    return 0;

  }

  if ((9 < *(ushort *)(param_1 + 0x16)) && (*(ushort *)(param_1 + 0x16) <= DAT_02017d78)) {

    if ((*(ushort *)(param_1 + 0x30) != 0) && (*(ushort *)(param_1 + 0x30) < 0xf)) {

      if ((int)((*(ushort *)(param_1 + 0x32) + 0x26) * 4 + DAT_02017d7c +

               ((*(ushort *)(param_1 + 0x34) + 0x20) * 4 + 0x70) * (uint)*(ushort *)(param_1 + 0xe))

          <= DAT_02017d80) {

        return 1;

      }

      return 0;

    }

    return 0;

  }

  return 0;

}





/* WM_SetParentParameter @ 0x023708A4 */



int WM_SetParentParameter(undefined4 param_1,int *param_2)



{

  int iVar1;

  

  iVar1 = WMi_CheckStateEx(1,2);

  if (iVar1 != 0) {

    return iVar1;

  }

  if (param_2 != (int *)0x0) {

    if (((short)param_2[1] != 0) && (*param_2 == 0)) {

      return 6;

    }

    if (*(short *)((int)param_2 + 0x12) == 0) {

      iVar1 = 0;

    }

    else {

      iVar1 = 0x2a;

    }

    if ((int)((uint)*(ushort *)((int)param_2 + 0x32) + iVar1) <= DAT_02017e2c) {

      if (*(short *)((int)param_2 + 0x12) == 0) {

        iVar1 = 0;

      }

      else {

        iVar1 = 6;

      }

      if ((int)((uint)*(ushort *)(param_2 + 0xd) + iVar1) <= DAT_02017e2c) {

        WmCheckParentParameter(param_2);

        WMi_SetCallbackTable(7,param_1);

        bios_dma_flush(param_2,0x40);

        if ((short)param_2[1] != 0) {

          bios_dma_flush(*param_2);

        }

        iVar1 = WMi_SendCommand(7,1,param_2);

        if (iVar1 != 0) {

          return iVar1;

        }

        return 2;

      }

    }

    return 6;

  }

  return 6;

}





/* WM_End @ 0x02370950 */



int WM_End(undefined4 param_1)



{

  int iVar1;

  

  iVar1 = WMi_CheckStateEx(1,2);

  if (iVar1 == 0) {

    WMi_SetCallbackTable(2,param_1);

    iVar1 = WMi_SendCommand(2,0);

    if (iVar1 == 0) {

      iVar1 = 2;

    }

  }

  return iVar1;

}





/* WM_Reset @ 0x0237097C */



int WM_Reset(undefined4 param_1)



{

  int iVar1;

  

  iVar1 = WMi_CheckIdle();

  if (iVar1 == 0) {

    WMi_SetCallbackTable(1,param_1);

    iVar1 = WMi_SendCommand(1,0);

    if (iVar1 == 0) {

      iVar1 = 2;

    }

  }

  return iVar1;

}





/* WM_Initialize @ 0x023709A4 */



int WM_Initialize(undefined4 param_1,undefined4 param_2,undefined4 param_3)



{

  int iVar1;

  undefined4 *puVar2;

  

  iVar1 = WM_Init(param_1,param_3);

  if (iVar1 == 0) {

    WMi_SetCallbackTable(0,param_2);

    puVar2 = (undefined4 *)WMi_GetSystemWork();

    iVar1 = WMi_SendCommand(0,3,*puVar2,puVar2[1],puVar2[4]);

    if (iVar1 == 0) {

      iVar1 = 2;

    }

  }

  return iVar1;

}





/* WM_EndMP @ 0x023709E0 */



int WM_EndMP(undefined4 param_1)



{

  int iVar1;

  int iVar2;

  

  iVar1 = WMi_GetSystemWork();

  iVar2 = WMi_CheckStateEx(2,9,10);

  if (iVar2 == 0) {

    bios_spi_seek(*(int *)(iVar1 + 4) + 0x10,4);

    if (*(int *)(*(int *)(iVar1 + 4) + 0x10) == 0) {

      return 3;

    }

    WMi_SetCallbackTable(0x10,param_1);

    iVar2 = WMi_SendCommand(0x10,0);

    if (iVar2 == 0) {

      iVar2 = 2;

    }

  }

  return iVar2;

}





/* WM_SetMPDataToPort @ 0x02370A34 */



void WM_SetMPDataToPort(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,

                 undefined2 param_5,undefined2 param_6)



{

  WM_SetMPDataToPortEx(param_1,0,param_2,param_3,param_4,param_5,param_6);

  return;

}





/* WM_SetMPDataToPortEx @ 0x02370A5C */



int WM_SetMPDataToPortEx(undefined4 param_1,undefined4 param_2,int param_3,int param_4,undefined2 param_5,

                undefined2 param_6,undefined2 param_7)



{

  ushort uVar1;

  short sVar2;

  int iVar3;

  int iVar4;

  bool bVar5;

  

  sVar2 = 1;

  iVar3 = WMi_GetSystemWork();

  iVar4 = WMi_CheckStateEx(2,9,10);

  if (iVar4 == 0) {

    bios_spi_seek(*(int *)(iVar3 + 4) + DAT_02018020,2);

    uVar1 = *(ushort *)(*(int *)(iVar3 + 4) + DAT_02018020);

    bios_spi_seek(*(int *)(iVar3 + 4) + DAT_02018024,2);

    bVar5 = *(short *)(*(int *)(iVar3 + 4) + DAT_02018024) != 0;

    if (!bVar5) {

      bios_spi_seek(*(int *)(iVar3 + 4) + DAT_02018028,2);

      sVar2 = *(short *)(*(int *)(iVar3 + 4) + DAT_02018028);

      bios_spi_seek(*(int *)(iVar3 + 4) + 0x8a,2);

    }

    if (param_3 == 0) {

      return 6;

    }

    if (sVar2 == 0) {

      return 7;

    }

    if (bVar5) {

      iVar3 = 2;

    }

    else {

      iVar3 = 4;

    }

    if ((int)(uint)uVar1 < param_4 + iVar3) {

      return 6;

    }

    bios_dma_flush(param_3,param_4);

    iVar4 = WMi_SendCommand(0xf,7,param_3,param_4,param_5,param_6,param_7,param_1,param_2);

    if (iVar4 == 0) {

      iVar4 = 2;

    }

  }

  return iVar4;

}





/* WM_StartMPEx @ 0x02370B4C */



int WM_StartMPEx(undefined4 param_1,undefined4 param_2,uint param_3,undefined4 param_4,

                ushort param_5,undefined2 param_6,undefined2 param_7,undefined4 param_8,

                undefined4 param_9,undefined4 param_10,undefined4 param_11)



{

  int iVar1;

  int iVar2;

  

  iVar1 = WMi_GetSystemWork();

  iVar2 = WMi_CheckStateEx(2,7,8);

  if (iVar2 == 0) {

    bios_spi_seek(*(int *)(iVar1 + 4) + 0x10,4);

    if (*(int *)(*(int *)(iVar1 + 4) + 0x10) == 1) {

      return 3;

    }

    iVar1 = WM_GetMPReceiveBufferSize();

    if ((int)param_3 < iVar1) {

      return 6;

    }

    if ((param_3 & 0x3f) != 0) {

      return 6;

    }

    iVar1 = WM_GetMPSendBufferSize();

    if ((int)(uint)param_5 < iVar1) {

      return 6;

    }

    if ((param_5 & 0x1f) != 0) {

      return 6;

    }

    WMi_SetCallbackTable(0xe,param_1);

    iVar2 = WMi_SendCommand(0xe,10,param_2,param_3 >> 1,param_4,param_5,param_6,param_7,param_8,param_9

                         ,param_10,param_11);

    if (iVar2 == 0) {

      iVar2 = 2;

    }

  }

  return iVar2;

}





/* WM_SetLifeTime @ 0x02370C18 */



int WM_SetLifeTime(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)



{

  int iVar1;

  

  iVar1 = WMi_CheckIdle();

  if (iVar1 == 0) {

    WMi_SetCallbackTable(0x1d,param_1);

    iVar1 = WMi_SendCommand(0x1d,3,param_2,param_3,param_4);

    if (iVar1 == 0) {

      iVar1 = 2;

    }

  }

  return iVar1;

}





/* WM_SetGameInfo @ 0x02370C50 */



int WM_SetGameInfo(undefined4 param_1,int param_2,uint param_3,undefined4 param_4,undefined2 param_5,

                undefined2 param_6,undefined1 param_7)



{

  int iVar1;

  

  iVar1 = WMi_CheckStateEx(2,7,9);

  if (iVar1 == 0) {

    if (param_2 == 0) {

      return 6;

    }

    if (0x70 < param_3) {

      return 6;

    }

    bios_memset8(param_2,DAT_020181ac/*0x023994A0*/,param_3);

    bios_dma_flush(DAT_020181ac,param_3);

    WMi_SetCallbackTable(0x18,param_1);

    iVar1 = WMi_SendCommand(0x18,6,DAT_020181ac,param_3,param_4,param_5,param_6,param_7);

    if (iVar1 == 0) {

      iVar1 = 2;

    }

  }

  return iVar1;

}





/* MBi_MakeChildSendBuffer @ 0x02370D24 */



undefined1 * MBi_MakeChildSendBuffer(undefined1 *param_1,undefined1 *param_2)



{

  undefined1 *puVar1;

  

  puVar1 = param_2 + 1;

  *param_2 = *param_1;

  switch(*param_1) {

  default:

    return (undefined1 *)0x0;

  case 7:

    *puVar1 = param_1[2];

    if (*(int *)(*DAT_020182b0/*0x023A4724*/ + DAT_020182b4) < (int)(uint)(byte)param_1[2]) {

      return (undefined1 *)0x0;

    }

    bios_memcpy(param_1 + 3,param_2 + 2,*(undefined4 *)(*DAT_020182b0 + DAT_020182b8));

    puVar1 = param_2 + 2 + *(int *)(*DAT_020182b0 + DAT_020182b8);

    break;

  case 8:

  case 10:

  case 0xb:

    break;

  case 9:

    *puVar1 = (char)*(undefined2 *)(param_1 + 2);

    param_2[2] = (byte)((ushort)*(undefined2 *)(param_1 + 2) >> 8) & (byte)((uint)DAT_020182bc >> 8)

    ;

    bios_memcpy(param_1 + 4,param_2 + 3,*(undefined4 *)(*DAT_020182b0 + DAT_020182b8));

    puVar1 = param_2 + 3 + *(int *)(*DAT_020182b0 + DAT_020182b8);

  }

  return puVar1;

}





/* MBi_SendRequestDataPiece @ 0x02370DE0 */



undefined1 MBi_SendRequestDataPiece(undefined4 param_1,int param_2)



{

  int iVar1;

  undefined1 extraout_r1;

  int ctx;

  

  ctx = *DAT_02018300/*0x023A4724*/;

  bios_div(*(byte *)(ctx + DAT_02018304) + 1,*(undefined4 *)(ctx + DAT_02018308));

  iVar1 = DAT_02018304;

  *(undefined1 *)(iVar2 + DAT_02018304) = extraout_r1;

  bios_memcpy(param_2 + *(int *)(*DAT_02018300 + DAT_0201830c) *

                            (uint)*(byte *)(*DAT_02018300 + iVar1),param_1);

  return *(undefined1 *)(*DAT_02018300 + DAT_02018304);

}





/* MBi_CommCallChildError @ 0x02370E30 */



void MBi_CommCallChildError(undefined2 param_1)



{

  undefined2 local_8 [4];

  

  local_8[0] = param_1;

  MBi_CommChangeChildStateCallbackOnly(0x13,local_8);

  return;

}





/* MBi_CommChangeChildStateCallbackOnly @ 0x0237158C */



void MBi_CommChangeChildStateCallbackOnly(void)



{

  if (*(code **)(*DAT_02018a84/*0x023A4724*/ + DAT_02018a88) != (code *)0x0) {

    (**(code **)(*DAT_02018a84 + DAT_02018a88))();

  }

  return;

}





/* MB_CommStartDownload @ 0x023715C4 */



undefined4 MB_CommStartDownload(void)



{

  int iVar1;

  undefined4 uVar2;

  

  uVar2 = 0;

  bios_irq_disable();

  iVar1 = *DAT_02018ad8/*0x023A4724*/;

  if ((iVar1 != 0) && (*(int *)(iVar1 + DAT_02018adc) == 7)) {

    if (*(short *)(iVar1 + DAT_02018ae0) == 0) {

      uVar2 = 1;

      *(short *)(iVar1 + DAT_02018ae0) = 1;

    }

  }

  bios_irq_enable();

  return uVar2;

}





/* MB_CommSetChildStateCallback @ 0x02371620 */



void MB_CommSetChildStateCallback(undefined4 param_1)



{

  bios_irq_disable();

  *(undefined4 *)(*DAT_02018b1c/*0x023A4724*/ + DAT_02018b20) = param_1;

  bios_irq_enable();

  return;

}





/* MBi_CommRequestFile @ 0x02371644 */



undefined4 MBi_CommRequestFile(undefined1 param_1,undefined4 param_2)



{

  int iVar1;

  undefined4 uVar2;

  undefined1 local_40 [2];

  undefined1 local_3e;

  undefined1 auStack_3d [17];

  undefined4 local_2c;

  undefined1 auStack_28 [22];

  undefined2 local_12;

  undefined1 local_10;

  

  local_2c = param_2;

  bios_memcpy(*DAT_02018b84/*0x023A4724*/ + DAT_02018b88,auStack_28,0x16);

  local_12 = 2;

  local_40[0] = 7;

  local_10 = param_1;

  local_3e = MBi_SendRequestDataPiece(auStack_3d);

  iVar1 = MBi_MakeChildSendBuffer(local_40,*DAT_02018b84);

  if (iVar1 == 0) {

    return 0x15;

  }

  uVar2 = MBi_BlockHeaderEnd(8,DAT_02018b8c,*DAT_02018b84);

  return uVar2;

}





/* MB_CommDownloadRequest @ 0x023716B0 */



undefined4 MB_CommDownloadRequest(int param_1)



{

  undefined1 uVar1;

  int *piVar2;

  undefined4 uVar3;

  int iVar4;

  undefined4 uVar5;

  int iVar6;

  

  uVar3 = bios_irq_disable();

  iVar4 = MB_GetBeaconRecvStatus();

  piVar2 = DAT_02018c00/*0x023A4724*/;

  iVar6 = DAT_02018bf8 * param_1;

  uVar1 = *(undefined1 *)(iVar4 + iVar6 + DAT_02018bfc);

  *(int *)(*DAT_02018c00 + DAT_02018c04) = param_1;

  *(undefined1 *)(*piVar2 + DAT_02018c08) = uVar1;

  *(undefined4 *)(*piVar2 + DAT_02018c0c) = 0xffffffff;

  bios_memcpy16(iVar4 + DAT_02018c10 + iVar6,*piVar2 + DAT_02018c14,0xc0);

  uVar5 = MBw_CommConnectToParent(*DAT_02018c00 + DAT_02018c14);

  bios_irq_enable(uVar3);

  return uVar5;

}





/* MBi_calc_cksum @ 0x0237198C */



uint MBi_calc_cksum(ushort *param_1,int param_2)



{

  ushort uVar1;

  uint uVar2;

  

  uVar2 = 0;

  for (param_2 = param_2 >> 1; 0 < param_2; param_2 = param_2 + -1) {

    uVar1 = *param_1;

    param_1 = param_1 + 1;

    uVar2 = uVar2 + uVar1;

  }

  uVar2 = (uVar2 >> 0x10) + (uVar2 & DAT_02018e94);

  return (uVar2 + (uVar2 >> 0x10) ^ DAT_02018e94) & 0xffff;

}





/* MBi_BlockHeaderEnd @ 0x023719B8 */



void MBi_BlockHeaderEnd(int param_1,undefined4 param_2,undefined4 param_3)



{

  bios_dma_flush2(param_3,param_1 + 0x1fU & 0xffffffe0);

  bios_dma_sync();

  MBw_SendMP(param_3,param_1,param_2);

  return;

}





/* MB_DeleteRecvGameInfoWithoutBssdesc @ 0x023719E4 */



void MB_DeleteRecvGameInfoWithoutBssdesc(uint param_1)



{

  ushort uVar1;

  int ctx;

  

  ctx = DAT_02018f08/*0x0239EE90*/;

  uVar1 = (ushort)(1 << (param_1 & 0xff));

  *(ushort *)(DAT_02018f08 + 2) = *(ushort *)(DAT_02018f08 + 2) & ~uVar1;

  *(ushort *)(ctx + 4) = *(ushort *)(ctx + 4) & ~uVar1;

  ctx = DAT_02018f0c * param_1;

  *(undefined4 *)(DAT_02018f10/*0x0239F418*/ + ctx) = 0;

  *(undefined4 *)(DAT_02018f14/*0x0239F41C*/ + ctx) = 0;

  *(undefined2 *)(DAT_02018f18/*0x0239F420*/ + ctx) = 0;

  *(undefined2 *)(DAT_02018f1c/*0x0239F424*/ + ctx) = 0;

  bios_memset16(0,DAT_02018f20/*0x0239EEA0*/ + ctx,DAT_02018f24);

  return;

}





/* MB_DeleteRecvGameInfo @ 0x02371A48 */



void MB_DeleteRecvGameInfo(uint param_1)



{

  ushort uVar1;

  int ctx;

  

  ctx = DAT_02018f5c/*0x0239EE90*/;

  uVar1 = (ushort)(1 << (param_1 & 0xff));

  *(ushort *)(DAT_02018f5c + 2) = *(ushort *)(DAT_02018f5c + 2) & ~uVar1;

  *(ushort *)(ctx + 4) = *(ushort *)(ctx + 4) & ~uVar1;

  bios_memset16(0,DAT_02018f60/*0x0239EEA0*/ + DAT_02018f64 * param_1);

  return;

}





/* MBi_UnlockScanTarget @ 0x02371A88 */



void MBi_UnlockScanTarget(void)



{

  int iVar1;

  

  if (*(short *)(DAT_02018f98/*0x0239EE90*/ + 6) != 0) {

    MBw_SetScanChannelSeek(1);

    MBw_SetScanBss(0);

    MBw_SetMaxScanTime(10);

    iVar1 = DAT_02018f98;

    *(undefined2 *)(DAT_02018f98 + 0xc) = 1;

    *(undefined2 *)(iVar1 + 6) = 0;

    *(undefined2 *)(iVar1 + 10) = 0;

  }

  return;

}





/* MBi_LockScanTarget @ 0x02371ABC */



void MBi_LockScanTarget(uint param_1)



{

  int iVar1;

  

  if (*(short *)(DAT_02018fdc/*0x0239EE90*/ + 6) == 0) {

    MBw_SetMaxScanTime(0xdc);

    *(undefined2 *)(DAT_02018fdc + 0xc) = 0x16;

    MBw_SetScanChannelSeek(0);

    MBw_SetScanBss(DAT_02018fe0/*0x0239F35C*/ + DAT_02018fe4 * param_1);

    iVar1 = DAT_02018fdc;

    *(short *)(DAT_02018fdc + 6) = (short)(1 << (param_1 & 0xff));

    *(short *)(iVar1 + 8) = (short)DAT_02018fe8;

  }

  return;

}





/* MBi_RecvVolatBeacon @ 0x02371B0C */



void MBi_RecvVolatBeacon(uint param_1)



{

  char cVar1;

  uint uVar2;

  uint uVar3;

  int iVar4;

  int iVar5;

  

  iVar4 = DAT_02019110/*0x0239EEA0*/ + DAT_02019114 * param_1;

  cVar1 = *(char *)(*DAT_02019118/*0x02399520*/ + 6);

  if (*(char *)(iVar4 + DAT_0201911c) == cVar1) {

    if (*(short *)(iVar4 + DAT_02019124) == *(short *)(*DAT_02019118 + 0xc)) {

      return;

    }

  }

  else {

    if ((char)(*(char *)(iVar4 + DAT_0201911c) + '\x01') == cVar1) {

      i = 0;

      iVar5 = iVar4 + DAT_02019120;

      do {

        if (((uint)*(ushort *)(*DAT_02019118 + 0xe) & 2 << (i & 0xff)) != 0) {

          bios_memset16(0,iVar5,0x16);

        }

        iVar5 = iVar5 + 0x16;

        i = i + 1;

      } while ((int)i < 0xf);

      *(ushort *)(iVar4 + DAT_02019124) =

           *(ushort *)(iVar4 + DAT_02019124) & ~*(ushort *)(*DAT_02019118 + 0xe);

      *(ushort *)(DAT_02019128/*0x0239EE90*/ + 4) =

           *(ushort *)(DAT_02019128 + 4) & ~(ushort)(1 << (param_1 & 0xff));

    }

    else {

      bios_memset16(0,iVar4 + DAT_02019120,DAT_0201912c);

      *(undefined2 *)(iVar4 + DAT_02019124) = 0;

      *(ushort *)(DAT_02019128 + 4) =

           *(ushort *)(DAT_02019128 + 4) & ~(ushort)(1 << (param_1 & 0xff));

    }

    *(undefined1 *)(iVar4 + DAT_0201911c) = *(undefined1 *)(*DAT_02019118 + 6);

  }

  *(undefined1 *)(iVar4 + DAT_02019130) = *(undefined1 *)(*DAT_02019118 + 10);

  *(undefined2 *)(iVar4 + DAT_02019134) = *(undefined2 *)(*DAT_02019118 + 0xc);

  *(undefined2 *)(iVar4 + DAT_02019138) = *(undefined2 *)(*DAT_02019118 + 0xe);

  *(ushort *)(iVar4 + DAT_02019124) = *(ushort *)(iVar4 + DAT_02019124) | 1;

  i = 0;

  iVar5 = 0;

  do {

    uVar3 = ((uint)*(byte *)(*DAT_02019118 + 0x10 + iVar5) << 0x18) >> 0x1c;

    if (uVar3 != 0) {

      bios_memcpy16(*DAT_02019118 + 0x10 + iVar5,iVar4 + DAT_02019120 + (uVar3 - 1) * 0x16,0x16);

      *(ushort *)(iVar4 + DAT_02019124) = *(ushort *)(iVar4 + DAT_02019124) | (ushort)(1 << uVar3);

    }

    iVar5 = iVar5 + 0x16;

    i = i + 1;

  } while (i < 4);

  return;

}





/* MBi_RecvFixedBeacon @ 0x02371C5C */



void MBi_RecvFixedBeacon(int param_1)



{

  int *piVar1;

  int ctx;

  int iVar3;

  int iVar4;

  

  iVar4 = DAT_020191c8/*0x0239EEA0*/ + DAT_020191cc * param_1;

  ctx = *DAT_020191d4/*0x02399520*/;

  if ((*(char *)(iVar4 + DAT_020191d8) != *(char *)(ctx + 5)) ||

     ((*(uint *)(iVar4 + DAT_020191dc) & 1 << *(sbyte *)(ctx + 10)) == 0)) {

    iVar3 = iVar4;

    if ((*(byte *)(ctx + 4) & 3) != 0) {

      iVar3 = iVar4 + DAT_020191e0;

    }

    if (iVar3 + (uint)*(byte *)(*DAT_020191d4 + 10) * 0x62 + (uint)*(byte *)(*DAT_020191d4 + 0xc) <=

        (uint)(iVar4 + DAT_020191d0)) {

      bios_memcpy16(ctx + 0xe);

      piVar1 = DAT_020191d4;

      *(byte *)(iVar4 + DAT_020191e4) = *(byte *)(*DAT_020191d4 + 4) & 3;

      *(uint *)(iVar4 + DAT_020191dc) =

           *(uint *)(iVar4 + DAT_020191dc) | 1 << *(sbyte *)(*piVar1 + 10);

      *(int *)(iVar4 + DAT_020191e8) = (1 << *(sbyte *)(*piVar1 + 0xb)) + -1;

    }

  }

  return;

}





/* MBi_InvalidateGameInfoBssID @ 0x02371D0C */



void MBi_InvalidateGameInfoBssID(short *param_1)



{

  short sVar1;

  short sVar2;

  ushort *puVar3;

  ushort *puVar4;

  short *psVar5;

  short *psVar6;

  int iVar7;

  uint i;

  short *psVar9;

  

  ctx = DAT_02019244/*0x0239EE90*/;

  i = 0;

  puVar4 = DAT_02019244;

  psVar9 = DAT_02019240/*0x0239F35C*/;

  do {

    if (((uint)*ctx & 1 << (i & 0xff)) != 0) {

      i = 0;

      psVar5 = psVar9;

      psVar6 = param_1;

      do {

        sVar1 = *psVar6;

        psVar6 = psVar6 + 1;

        sVar2 = *psVar5;

        psVar5 = psVar5 + 1;

        if (sVar1 != sVar2) break;

        i = i + 1;

      } while (i < 3);

      if (i == 3) {

        *(undefined2 *)((int)puVar4 + DAT_02019248) = 0;

      }

    }

    psVar9 = (short *)((int)psVar9 + DAT_0201924c);

    puVar4 = (ushort *)((int)puVar4 + DAT_0201924c);

    i = i + 1;

    if (0xf < (int)i) {

      return;

    }

  } while( true );

}





/* MBi_CheckSeqNoVolat @ 0x02371D70 */



void MBi_CheckSeqNoVolat(int param_1)



{

  if (*(char *)(*DAT_02019274/*0x02399520*/ + 6) != *(char *)(DAT_0201927c/*0x0239F34C*/ + DAT_02019278 * param_1)) {

    MBi_LockScanTarget();

  }

  return;

}





/* MBi_CheckSeqNoFixed @ 0x02371DA0 */



void MBi_CheckSeqNoFixed(int param_1)



{

  undefined1 *puVar1;

  

  puVar1 = (undefined1 *)(DAT_020192b8/*0x0239F34B*/ + DAT_020192bc * param_1);

  if (*(char *)(*DAT_020192c0/*0x02399520*/ + 5) != *(char *)(DAT_020192b8 + DAT_020192bc * param_1)) {

    MB_DeleteRecvGameInfoWithoutBssdesc();

    MBi_LockScanTarget(param_1);

    *puVar1 = *(undefined1 *)(*DAT_020192c0 + 5);

  }

  return;

}





/* MBi_CheckTGID @ 0x02371DE4 */



void MBi_CheckTGID(int param_1,int param_2)



{

  int iVar1;

  

  iVar1 = DAT_020192fc * param_2;

  if (*(short *)(param_1 + 0x48) != *(short *)(DAT_02019300/*0x0239F3A0*/ + iVar1)) {

    MB_DeleteRecvGameInfoWithoutBssdesc(param_2);

    bios_memcpy16(param_1,DAT_02019304/*0x0239F358*/ + iVar1,0xc0);

    MBi_LockScanTarget(param_2);

  }

  return;

}





/* MBi_AnalyzeBeacon @ 0x02371E28 */



void MBi_AnalyzeBeacon(undefined4 param_1,uint param_2,undefined2 param_3)



{

  int iVar1;

  int iVar2;

  undefined4 *puVar3;

  

  MBi_CheckTGID();

  MBi_CheckSeqNoFixed(param_2);

  MBi_CheckSeqNoVolat(param_2);

  ctx = DAT_020193dc/*0x0239F427*/;

  if (((uint)*(ushort *)(DAT_020193cc/*0x0239EE90*/ + 6) & 1 << (param_2 & 0xff)) != 0) {

    iVar2 = DAT_020193d0 * param_2;

    if (*(char *)(*DAT_020193d4/*0x02399520*/ + 7) == *(char *)(DAT_020193d8/*0x0239F426*/ + iVar2)) {

      *(char *)(DAT_020193dc + iVar2) = *(char *)(DAT_020193dc + iVar2) + '\x01';

      if (3 < *(byte *)(iVar1 + iVar2)) {

        *(undefined2 *)(DAT_020193e0/*0x0239F422*/ + iVar2) = 0;

        MBi_InvalidateGameInfoBssID(DAT_020193e4/*0x0239F35C*/ + iVar2);

        return;

      }

    }

    else {

      *(undefined1 *)(DAT_020193dc + iVar2) = 0;

    }

  }

  puVar3 = (undefined4 *)*DAT_020193d4;

  iVar2 = DAT_020193d0 * param_2;

  *(undefined1 *)(DAT_020193d8 + iVar2) = *(undefined1 *)((int)puVar3 + 7);

  *(short *)(DAT_020193e0 + iVar2) = (short)DAT_020193e8;

  ctx = DAT_020193ec/*0x0239F350*/;

  *(undefined4 *)(DAT_020193ec + iVar2) = *puVar3;

  *(byte *)(DAT_020193f0/*0x0239F34D*/ + iVar2) = *(byte *)(puVar3 + 1) >> 2;

  *(undefined2 *)(DAT_020193f4/*0x0239F424*/ + iVar2) = param_3;

  MBi_SetSSIDToBssDesc(DAT_020193f8/*0x0239F358*/ + iVar2,*(undefined4 *)(iVar1 + iVar2));

  if ((*(byte *)(*DAT_020193d4 + 4) & 3) == 2) {

    MBi_RecvVolatBeacon(param_2);

    return;

  }

  MBi_RecvFixedBeacon(param_2);

  return;

}





/* MB_CountGameInfoLifetime @ 0x02371F1C */



void MB_CountGameInfoLifetime(code *param_1,int param_2)



{

  bool bVar1;

  ushort *ctx;

  ushort *puVar3;

  int iVar4;

  uint uVar5;

  ushort *puVar6;

  uint i;

  uint uVar8;

  

  ctx = DAT_020194d8/*0x0239EE90*/;

  bVar1 = false;

  if ((char)DAT_020194d8[7] == '\0') {

    i = 0;

    puVar6 = DAT_020194d8;

    do {

      iVar4 = DAT_020194dc;

      uVar5 = 1 << (i & 0xff);

      uVar8 = uVar5 & 0xffff;

      if (((*ctx & uVar8) != 0) &&

         (*(ushort *)((int)puVar6 + DAT_020194dc) =

               *(short *)((int)puVar6 + DAT_020194dc) - ctx[6],

         *(short *)((int)puVar6 + iVar4) < 0)) {

        *(undefined2 *)((int)puVar6 + DAT_020194dc) = 0;

        if (((ctx[2] & uVar8) != 0) && (param_1 != (code *)0x0)) {

          (*param_1)(3,0,i);

        }

        if ((ctx[3] & uVar8) != 0) {

          bVar1 = true;

        }

        *ctx = *ctx & ~(ushort)uVar5;

        MB_DeleteRecvGameInfo(i);

      }

      puVar3 = DAT_020194d8;

      puVar6 = (ushort *)((int)puVar6 + DAT_020194e0);

      i = i + 1;

    } while ((int)i < 0x10);

    if ((DAT_020194d8[3] != 0) && (0 < (short)DAT_020194d8[4])) {

      DAT_020194d8[4] = DAT_020194d8[4] - DAT_020194d8[6];

      if ((short)puVar3[4] < 0) {

        bVar1 = true;

      }

      else if (param_2 == 5) {

        puVar3[5] = puVar3[5] + 1;

        if (4 < (short)puVar3[5]) {

          bVar1 = true;

        }

      }

      else {

        puVar3[5] = 0;

      }

    }

    if (bVar1) {

      DAT_020194d8[4] = 0;

      MBi_UnlockScanTarget();

    }

  }

  return;

}





/* MBi_CheckCompleteGameInfoFlagments @ 0x02372004 */



void MBi_CheckCompleteGameInfoFlagments(uint param_1,code *param_2)



{

  ushort uVar1;

  int ctx;

  uint uVar3;

  int iVar4;

  

  ctx = DAT_02019580/*0x0239EE90*/;

  iVar4 = DAT_0201956c * param_1;

  if ((((*(int *)(DAT_02019570/*0x0239F418*/ + iVar4) == *(int *)(DAT_02019574/*0x0239F41C*/ + iVar4)) &&

       (*(int *)(DAT_02019570 + iVar4) != 0)) && (*(short *)(DAT_02019578/*0x0239F1FA*/ + iVar4) != 0)) &&

     (*(short *)(DAT_0201957c/*0x0239F420*/ + iVar4) == *(short *)(DAT_02019578 + iVar4))) {

    uVar3 = 1 << (param_1 & 0xff);

    if ((*(ushort *)(DAT_02019580 + 4) & uVar3) == 0) {

      uVar1 = (ushort)uVar3;

      *(ushort *)(DAT_02019580 + 4) = *(ushort *)(DAT_02019580 + 4) | uVar1;

      *(ushort *)(ctx + 2) = *(ushort *)(ctx + 2) | uVar1;

      MBi_UnlockScanTarget();

      if (param_2 != (code *)0x0) {

        (*param_2)(1,DAT_02019584/*0x0239EEA0*/ + iVar4,param_1);

        return;

      }

    }

  }

  else {

    uVar3 = 1 << (param_1 & 0xff);

    if (((*(ushort *)(DAT_02019580 + 4) & uVar3) != 0) &&

       (*(ushort *)(DAT_02019580 + 4) = *(ushort *)(DAT_02019580 + 4) ^ (ushort)uVar3,

       param_2 != (code *)0x0)) {

      (*param_2)(2,DAT_02019584 + iVar4,param_1);

    }

  }

  return;

}





/* MBi_GetStoreElement @ 0x023720A8 */



uint MBi_GetStoreElement(int param_1,code *param_2)



{

  uint uVar1;

  int ctx;

  ushort *puVar3;

  ushort *ctx;

  uint uVar5;

  int i;

  uint local_28;

  

  local_28 = 0;

  ctx = DAT_02019680/*0x0239EE90*/;

  do {

    uVar1 = 1 << (local_28 & 0xff);

    if (((*DAT_02019680 & uVar1) != 0) &&

       (*(int *)*DAT_02019684/*0x02399520*/ == *(int *)((int)ctx + DAT_0201968c))) {

      i = 0;

      iVar2 = param_1;

      puVar3 = ctx;

      do {

        if (*(short *)(iVar2 + 4) != *(short *)((int)puVar3 + DAT_02019688)) break;

        puVar3 = puVar3 + 1;

        iVar2 = iVar2 + 2;

        i = i + 1;

      } while (i < 3);

      if ((i == 3) &&

         (((uint)*(byte *)((int *)*DAT_02019684 + 1) << 0x18) >> 0x1a ==

          (uint)*(byte *)((int)ctx + DAT_02019690))) {

        if ((DAT_02019680[2] & uVar1) == 0) {

          MBi_LockScanTarget(local_28);

        }

        return local_28;

      }

    }

    ctx = (ushort *)((int)ctx + DAT_02019694);

    local_28 = local_28 + 1;

    if (0xf < (int)local_28) {

      uVar1 = 0;

      do {

        uVar5 = 1 << (uVar1 & 0xff);

        if ((*DAT_02019680 & uVar5) == 0) {

          iVar2 = DAT_02019694 * uVar1;

          bios_memcpy16(param_1,DAT_02019698/*0x0239F358*/ + iVar2,0xc0);

          *(undefined1 *)(DAT_0201969c/*0x0239F34B*/ + iVar2) = *(undefined1 *)(*DAT_02019684 + 5);

          *DAT_02019680 = *DAT_02019680 | (ushort)uVar5;

          MBi_LockScanTarget(uVar1);

          return uVar1;

        }

        uVar1 = uVar1 + 1;

      } while ((int)uVar1 < 0x10);

      if (param_2 != (code *)0x0) {

        (*param_2)(4,0,0);

      }

      return 0xffffffff;

    }

  } while( true );

}





/* MBi_SetSSIDToBssDesc @ 0x023721C0 */



void MBi_SetSSIDToBssDesc(int param_1,undefined4 param_2)



{

  *(undefined2 *)(param_1 + 10) = 0x20;

  *(short *)(param_1 + 0xc) = (short)param_2;

  *(ushort *)(param_1 + 0xe) =

       (ushort)((uint)param_2 >> 0x10) & (ushort)((uint)DAT_020196b8 >> 0x10);

  *(undefined2 *)(param_1 + 0x10) = *(undefined2 *)(param_1 + 0x48);

  return;

}





/* MBi_CheckMBParent @ 0x023721DC */



undefined4 MBi_CheckMBParent(int param_1)



{

  if (((*(byte *)(param_1 + 0x4b) & 2) != 0) && (*(short *)(param_1 + 0x40) == 1)) {

    return 1;

  }

  return 0;

}





/* MB_RecvGameInfoBeacon @ 0x023721FC */



undefined4 MB_RecvGameInfoBeacon(undefined4 param_1,undefined4 param_2)



{

  undefined4 uVar1;

  int iVar2;

  

  uVar1 = MBw_GetParentBssDesc();

  if (*(char *)(DAT_0201976c/*0x0239EE90*/ + 0xe) != '\0') {

    return 0;

  }

  iVar2 = MBi_CheckMBParent();

  if (iVar2 == 0) {

    return 0;

  }

  bios_memcpy16(uVar1,DAT_02019770/*0x02399540*/,0xc0);

  iVar2 = DAT_02019774/*0x02399590*/;

  uVar1 = DAT_02019770;

  *DAT_02019778/*0x02399520*/ = DAT_02019774;

  iVar2 = MBi_calc_cksum(iVar2 + 8,0x68);

  if (iVar2 != 0) {

    return 0;

  }

  iVar2 = MBi_GetStoreElement(uVar1,param_1);

  if (iVar2 < 0) {

    return 0;

  }

  MBi_AnalyzeBeacon(uVar1,iVar2,param_2);

  MBi_CheckCompleteGameInfoFlagments(iVar2,param_1);

  return 1;

}





/* MB_InitRecvGameInfoStatus @ 0x023722A8 */



void MB_InitRecvGameInfoStatus(void)



{

  bios_memset_struct(0,DAT_020197b4/*0x0239EE90*/,DAT_020197b8);

  bios_memset_struct(0,DAT_020197bc/*0x02399600*/,DAT_020197b8);

  *(undefined2 *)(DAT_020197b4 + 0xc) = 1;

  return;

}





/* MB_GetBeaconRecvStatus @ 0x023722E0 */



undefined4 MB_GetBeaconRecvStatus(void)



{

  return DAT_020197c4/*0x0239EE90*/;

}





/* check_WMAPI_errcode @ 0x02372324 */



void check_WMAPI_errcode(undefined2 param_1,int param_2)



{

  undefined2 local_8;

  undefined2 local_6;

  

  if ((param_2 != 2) && (param_2 != 0)) {

    local_6 = (undefined2)param_2;

    local_8 = param_1;

    (**(code **)(*DAT_0201982c/*0x023A4728*/ + DAT_02019830))(0xff,&local_8);

  }

  return;

}





/* MBw_SetMaxScanTime @ 0x02372368 */



void MBw_SetMaxScanTime(undefined2 param_1)



{

  *(undefined2 *)(DAT_02019850/*0x023A4740*/ + 6) = param_1;

  return;

}





/* MBw_RestartScan @ 0x02372374 */



int MBw_RestartScan(void)



{

  int *ctx;

  int ctx;

  undefined4 uVar3;

  

  ctx = DAT_02019898/*0x023A4728*/;

  *(undefined4 *)(*DAT_02019898 + DAT_0201989c) = 1;

  if ((*(int *)(*ctx + DAT_020198a0) != 0) && (ctx = changeScanChannel(DAT_020198a4/*0x023A4740*/), ctx == 0)) {

    uVar3 = MBi_CommEnd();

    check_WMAPI_errcode(2,uVar3);

  }

  ctx = WM_StartScan(DAT_020198a8/*0x02372961*/,DAT_020198a4);

  if (ctx == 2) {

    ctx = 0;

  }

  return ctx;

}





/* MBw_CommConnectToParent @ 0x023723CC */



int MBw_CommConnectToParent(int param_1)



{

  int *piVar1;

  int iVar2;

  int *piVar3;

  undefined4 uVar4;

  int iVar5;

  

  iVar5 = DAT_0201994c;

  ctx = DAT_02019948/*0x023A4728*/;

  *(undefined2 *)(*DAT_02019948 + DAT_0201994c) = *(undefined2 *)(param_1 + 0x4c);

  iVar2 = DAT_02019950;

  *(undefined2 *)(*piVar1 + DAT_02019950) = *(undefined2 *)(param_1 + 0x4e);

  ctx = DAT_02019954/*0x023A4724*/;

  *(uint *)(*DAT_02019954 + DAT_02019958) = *(ushort *)(*piVar1 + iVar5) - 6;

  *(uint *)(*ctx + DAT_0201995c) = *(ushort *)(*piVar1 + iVar2) - 2;

  quotient = bios_div(0x1e,*(ushort *)(*piVar1 + iVar2) - 2);

  *(undefined4 *)(*DAT_02019954 + DAT_02019960) = quotient;

  piVar1 = DAT_02019948;

  *(ushort *)(*DAT_02019948 + DAT_02019964) = (*(short *)(param_1 + 0x4c) + 0x55U & 0xffe0) << 1;

  *(ushort *)(*piVar1 + DAT_02019968) = *(short *)(param_1 + 0x4e) + 0x21U & 0xffe0;

  *(int *)(*piVar1 + DAT_0201996c) = param_1;

  *(undefined2 *)(*piVar1 + DAT_02019970) = *(undefined2 *)(param_1 + 0x48);

  *(undefined4 *)(*piVar1 + DAT_02019974) = 0;

  iVar5 = WM_EndScan(*(undefined4 *)(*piVar1 + DAT_02019978));

  if (iVar5 == 2) {

    iVar5 = 0;

  }

  return iVar5;

}





/* MBw_SendMP @ 0x0237249C */



int MBw_SendMP(undefined4 param_1,undefined2 param_2,undefined2 param_3)



{

  int ctx;

  uint uVar2;

  

  ctx = *DAT_02019a28/*0x023A4728*/;

  if ((*(short *)(ctx + DAT_02019a2c) == 0) || (*(short *)(ctx + DAT_02019a30) == 1)) {

    return 1;

  }

  if (*(short *)(ctx + DAT_02019a34) == 1) {

    uVar2 = DAT_02019a3c;

    if (*(short *)(ctx + DAT_02019a38) != 0) {

      uVar2 = 0;

    }

    ctx = MBi_SetMPData(*(undefined4 *)(ctx + DAT_02019a40),param_1,param_2,uVar2 & 0xffff,

                         param_3);

    if (ctx == 2) {

      *(undefined1 *)(*DAT_02019a28 + DAT_02019a44) = 1;

      return 0;

    }

  }

  else if (*(short *)(ctx + DAT_02019a34) == 2) {

    ctx = MBi_SetMPData(DAT_02019a48/*0x02372961*/,param_1,param_2,0,param_3);

    if (ctx == 2) {

      *(undefined1 *)(*DAT_02019a28 + DAT_02019a44) = 1;

      return 0;

    }

  }

  else {

    ctx = 1;

  }

  return ctx;

}





/* MBi_SetMPData @ 0x0237256C */



void MBi_SetMPData(void)



{

  WM_SetMPDataToPort();

  return;

}





/* MBw_SetScanBss @ 0x02372588 */



void MBw_SetScanBss(undefined2 *param_1)



{

  int ctx;

  

  ctx = DAT_02019a84/*0x023A4740*/;

  if (param_1 == (undefined2 *)0x0) {

    param_1 = DAT_02019a80/*0x023734EC*/;

  }

  *(undefined2 *)(DAT_02019a84 + 8) = *param_1;

  *(undefined2 *)(ctx + 10) = param_1[1];

  *(undefined2 *)(ctx + 0xc) = param_1[2];

  return;

}





/* MBw_SetScanChannelSeek @ 0x023725A8 */



void MBw_SetScanChannelSeek(undefined4 param_1)



{

  *(undefined4 *)(*DAT_02019a94/*0x023A4728*/ + DAT_02019a98) = param_1;

  return;

}





/* MBw_GetParentBssDesc @ 0x023725BC */



int MBw_GetParentBssDesc(void)



{

  return *DAT_02019aa8/*0x023A4728*/ + DAT_02019aac;

}





/* MB_End @ 0x023725D0 */



undefined4 MB_End(void)



{

  undefined4 uVar1;

  undefined4 uVar2;

  

  uVar1 = bios_irq_disable();

  uVar2 = MBi_CommEnd();

  bios_irq_enable(uVar1);

  return uVar2;

}





/* MB_IsEnd @ 0x023725F0 */



undefined4 MB_IsEnd(void)



{

  bool bVar1;

  

  bVar1 = true;

  if ((*DAT_02019af0/*0x023A4724*/ != 0) && (*(short *)(*DAT_02019af0 + DAT_02019af4) != 0)) {

    bVar1 = false;

  }

  if (bVar1) {

    return 1;

  }

  return 0;

}





/* MBi_CommEnd @ 0x02372618 */



int MBi_CommEnd(void)



{

  int *piVar1;

  int iVar2;

  

  iVar2 = DAT_02019b5c;

  ctx = DAT_02019b58/*0x023A4728*/;

  if (((*DAT_02019b50/*0x023A4724*/ == 0) || (*(short *)(*DAT_02019b50 + DAT_02019b54) == 0)) ||

     (*(short *)(*DAT_02019b58 + DAT_02019b5c) != 0)) {

    return 1;

  }

  *(undefined4 *)(*DAT_02019b58 + DAT_02019b60) = 0;

  *(undefined2 *)(*ctx + iVar2) = 1;

  iVar2 = WM_Reset(*(undefined4 *)(*piVar1 + DAT_02019b64));

  if (iVar2 == 2) {

    iVar2 = 0;

  }

  if (iVar2 == 0) {

    return 0;

  }

  *(undefined2 *)(*DAT_02019b58 + DAT_02019b5c) = 0;

  return iVar2;

}





/* MB_StartChild @ 0x02372688 */



undefined4 MB_StartChild(void)



{

  int *piVar1;

  undefined4 uVar2;

  undefined4 uVar3;

  

  uVar2 = bios_irq_disable();

  uVar3 = *(undefined4 *)(*DAT_02019be0/*0x023A4724*/ + DAT_02019be4);

  bios_memset16(0,*DAT_02019be0 + DAT_02019be8,DAT_02019bec);

  MB_CommSetChildStateCallback(uVar3);

  *(undefined4 *)(*DAT_02019be0 + DAT_02019bf0) = 0;

  ctx = DAT_02019bf4/*0x023A4728*/;

  *(undefined2 *)(*DAT_02019bf4 + DAT_02019bf8) = 2;

  *(undefined4 *)(*ctx + DAT_02019c00) = DAT_02019bfc/*0x0237136D*/;

  *(undefined4 *)(*ctx + DAT_02019c08) = DAT_02019c04/*0x02372961*/;

  *(undefined4 *)(*ctx + DAT_02019c0c) = 0;

  *(undefined4 *)(*ctx + DAT_02019c10) = 1;

  MB_InitRecvGameInfoStatus();

  uVar3 = MBi_StartCommon();

  bios_irq_enable(uVar2);

  return uVar3;

}





/* MBi_StartCommon @ 0x02372734 */



undefined4 MBi_StartCommon(void)



{

  int *ctx;

  undefined2 *base;

  int iVar3;

  int iVar4;

  

  ctx = DAT_02019c78/*0x023A4728*/;

  *(undefined2 *)(*DAT_02019c78 + DAT_02019c7c) = 0;

  *(undefined2 *)(*ctx + DAT_02019c80) = 0;

  *(undefined2 *)(*ctx + DAT_02019c84) = 0;

  *(undefined2 *)(*ctx + DAT_02019c88) = 0;

  MBw_SetMaxScanTime(10);

  iVar3 = DAT_02019c90;

  base = DAT_02019c8c/*0x023A4720*/;

  ctx = DAT_02019c78;

  do {

    iVar4 = WM_Initialize(*piVar1,*(undefined4 *)(*piVar1 + iVar3),*puVar2);

  } while (iVar4 == 4);

  if (iVar4 != 2) {

    return 8;

  }

  WM_SetIndCallback(*(undefined4 *)(*DAT_02019c78 + DAT_02019c90));

  *(undefined1 *)(*DAT_02019c78 + DAT_02019c94) = 1;

  return 0;

}





/* MB_Init @ 0x023727B8 */



undefined4

MB_Init(int param_1,int param_2,undefined2 param_3,undefined2 param_4,undefined2 param_5,

            undefined2 param_6)



{

  undefined4 *puVar1;

  short sVar2;

  undefined4 uVar3;

  short *psVar4;

  int iVar5;

  short *psVar6;

  int iVar7;

  uint uVar8;

  uint uVar9;

  

  if ((*DAT_02019db0/*0x023A4724*/ != 0) && (*(short *)(*DAT_02019db0 + DAT_02019db4) != 0)) {

    return 2;

  }

  uVar9 = param_1 + 0x1fU & 0xffffffe0;

  uVar8 = uVar9 + DAT_02019db8 & 0xffffffe0;

  uVar3 = bios_irq_disable();

  *DAT_02019dbc/*0x023A4720*/ = param_6;

  *DAT_02019dc0/*0x023A4728*/ = uVar9;

  *DAT_02019db0 = uVar8;

  bios_memzero(0,uVar9,DAT_02019dc4);

  bios_memset16(0,uVar8,DAT_02019dc8);

  psVar6 = (short *)(uVar9 + DAT_02019dcc);

  i = 0;

  i = param_2;

  do {

    if (*(short *)(i + 2) == 0) break;

    *psVar6 = *(short *)(i + 2);

    psVar6 = psVar6 + 1;

    i = i + 2;

    i = i + 1;

  } while (i < 10);

  ctx = DAT_02019dd4/*0x02373A84*/;

  psVar6 = (short *)(uVar9 + DAT_02019dd0);

  i = 0;

  do {

    psVar4 = (short *)*ctx;

    if (*psVar4 == 0) break;

    *ctx = psVar4 + 1;

    *psVar6 = *psVar4;

    psVar6 = psVar6 + 1;

    i = i + 1;

  } while (i < 0x10);

  bios_memcpy(param_2,uVar8 + DAT_02019dd8,0x16);

  *(short *)(uVar9 + DAT_02019de0) = (short)DAT_02019ddc;

  *(undefined2 *)(uVar9 + DAT_02019de4) = 8;

  *(undefined2 *)(uVar9 + DAT_02019de8) = 0;

  *(undefined2 *)(uVar9 + DAT_02019dec) = 0;

  *(undefined2 *)(uVar9 + DAT_02019df0) = 1;

  *(uint *)(uVar9 + DAT_02019df4) = uVar8;

  *(uint *)(uVar9 + DAT_02019dfc) = uVar8 + DAT_02019df8;

  iVar5 = uVar9 + DAT_02019dd8;

  *(undefined2 *)(iVar5 + 0x14) = 1;

  *(undefined2 *)(iVar5 + 0x12) = 0;

  *(undefined2 *)(iVar5 + 6) = param_3;

  *(undefined2 *)(iVar5 + 8) = param_4;

  *(undefined2 *)(iVar5 + 10) = param_5;

  *(undefined2 *)(iVar5 + 0xc) = 1;

  *(undefined2 *)(iVar5 + 0x10) = 0;

  sVar2 = MbGetBeaconPeriodDispersion();

  *(short *)(iVar5 + 0x16) = sVar2 + 200;

  *(undefined2 *)(iVar5 + 0xe) = 0xf;

  *(undefined1 *)(uVar9 + DAT_02019e00) = 0;

  *(undefined1 *)(uVar9 + DAT_02019e04) = 0;

  bios_irq_enable(uVar3);

  *(undefined2 *)(uVar8 + DAT_02019db4) = 1;

  return 0;

}





/* MbGetBeaconPeriodDispersion @ 0x02372928 */



undefined4 MbGetBeaconPeriodDispersion(void)



{

  byte *pbVar1;

  undefined4 extraout_r1;

  int i;

  int iVar3;

  byte local_10 [16];

  

  pbVar1 = local_10;

  bios_get_mac_addr(local_10);

  i = 0;

  iVar3 = 0;

  do {

    iVar3 = iVar3 + (uint)*pbVar1;

    pbVar1 = pbVar1 + 1;

    i = i + 1;

  } while (i < 6);

  bios_mod((iVar3 + *DAT_02019e3c) * 7,0x14);

  return extraout_r1;

}





/* MBi_ChildCallback @ 0x02372960 */



void MBi_ChildCallback(ushort *param_1)



{

  ushort uVar1;

  undefined2 uVar2;

  int *ctx;

  undefined4 base;

  int iVar5;

  short *psVar6;

  int ctx;

  

  ctx = DAT_0201a1dc/*0x023A4740*/;

  ctx = *DAT_0201a1b0/*0x023A4728*/;

  psVar6 = (short *)(ctx + DAT_0201a1b4);

  if (*psVar6 != 0) {

    if (*param_1 == 1) {

      if (param_1[1] != 0) {

        *psVar6 = 0;

        (**(code **)(ctx + DAT_0201a1c0))(DAT_0201a1bc,param_1);

        return;

      }

      base = WM_End(DAT_0201a1b8/*0x02372961*/);

      check_WMAPI_errcode(2,base);

      return;

    }

    if (*param_1 != 2) {

      return;

    }

    if (param_1[1] != 0) {

      *psVar6 = 0;

      (**(code **)(ctx + DAT_0201a1c0))(DAT_0201a1bc,param_1);

      return;

    }

    *(undefined1 *)(ctx + DAT_0201a1c4) = 0;

    *(undefined2 *)(*DAT_0201a1c8/*0x023A4724*/ + DAT_0201a1cc) = 0;

    *psVar6 = 0;

    (**(code **)(ctx + DAT_0201a1c0))(0x11,param_1);

    return;

  }

  uVar1 = *param_1;

  if (uVar1 < 0x16) {

    switch(uVar1) {

    case 10:

      if (param_1[1] != 0) {

        (**(code **)(iVar7 + DAT_0201a1c0))(DAT_0201a1bc,param_1);

        return;

      }

      uVar1 = param_1[4];

      if (uVar1 != 3) {

        if (uVar1 == 4) {

          (**(code **)(iVar7 + DAT_0201a1c0))(5,param_1);

          if (*(int *)(iVar7 + DAT_0201a1e0) != 0) {

            if ((*(int *)(iVar7 + DAT_0201a1e4) != 0) &&

               (iVar7 = changeScanChannel(DAT_0201a1dc), iVar7 == 0)) {

              uVar4 = MBi_CommEnd();

              check_WMAPI_errcode(2,uVar4);

            }

            uVar4 = WM_StartScan(DAT_0201a1b8,DAT_0201a1dc);

            check_WMAPI_errcode(10,uVar4);

            return;

          }

        }

        else {

          if (uVar1 != 5) {

            (**(code **)(iVar7 + DAT_0201a1c0))(DAT_0201a1bc,param_1);

            return;

          }

          bios_spi_seek(iVar7 + DAT_0201a1d8,0xc0);

          (**(code **)(iVar7 + DAT_0201a1c0))(4,param_1);

          if (*(int *)(iVar7 + DAT_0201a1e0) != 0) {

            if ((*(int *)(iVar7 + DAT_0201a1e4) != 0) &&

               (iVar7 = changeScanChannel(DAT_0201a1dc), iVar7 == 0)) {

              uVar4 = MBi_CommEnd();

              check_WMAPI_errcode(2,uVar4);

            }

            uVar4 = WM_StartScan(DAT_0201a1b8,DAT_0201a1dc);

            check_WMAPI_errcode(10,uVar4);

            return;

          }

        }

      }

      break;

    case 0xb:

      if (param_1[1] != 0) {

        (**(code **)(iVar7 + DAT_0201a1c0))(DAT_0201a1bc,param_1);

        return;

      }

      uVar4 = WM_StartConnect(DAT_0201a1b8,*(undefined4 *)(iVar7 + DAT_0201a1e8),0);

      check_WMAPI_errcode(0xc,uVar4);

      return;

    case 0xc:

      if (param_1[1] != 0) {

        (**(code **)(iVar7 + DAT_0201a1c0))(0xb,param_1);

        return;

      }

      uVar1 = param_1[4];

      if (uVar1 != 6) {

        if (uVar1 != 7) {

          if (uVar1 == 9) {

            (**(code **)(iVar7 + DAT_0201a1c0))(10,param_1);

            *(undefined2 *)(iVar7 + DAT_0201a1f0) = 0;

            return;

          }

          (**(code **)(iVar7 + DAT_0201a1c0))(DAT_0201a1bc,param_1);

          return;

        }

        *(ushort *)(iVar7 + DAT_0201a1ec) = param_1[5];

        (**(code **)(iVar7 + DAT_0201a1c0))(6,param_1);

        *(undefined2 *)(iVar7 + DAT_0201a1f0) = 1;

        ctx = WM_SetPortCallback(1,DAT_0201a1f4/*0x02372DDD*/,0);

        if (ctx == 0) {

          uVar4 = WM_StartMPEx(DAT_0201a1b8,*(undefined4 *)(iVar7 + DAT_0201a200),

                               *(undefined2 *)(iVar7 + DAT_0201a204),

                               *(undefined4 *)(iVar7 + DAT_0201a208),

                               *(undefined2 *)(iVar7 + DAT_0201a1fc),

                               *(short *)(iVar7 + DAT_0201a1f8) == 0,0,0,0,1,1);

          check_WMAPI_errcode(0xe,uVar4);

          return;

        }

      }

      break;

    case 0xe:

      uVar1 = param_1[2];

      if (uVar1 == 10) {

        *(undefined2 *)(iVar7 + DAT_0201a20c) = 1;

        ctx = MBi_IsSendEnabled();

        if (ctx != 0) {

          (**(code **)(iVar7 + DAT_0201a2b0))(0x19,0);

          return;

        }

      }

      else if ((uVar1 != 0xc) && (uVar1 != 0xd)) {

        (**(code **)(iVar7 + DAT_0201a2b0))(DAT_0201a2b4,param_1);

        return;

      }

      break;

    case 0xf:

      *(undefined1 *)(iVar7 + DAT_0201a2b8) = 0;

      if (param_1[1] == 0) {

        (**(code **)(iVar7 + DAT_0201a2b0))(8,param_1);

      }

      else if (param_1[1] == 9) {

        (**(code **)(iVar7 + DAT_0201a2b0))(0x29,param_1);

      }

      else {

        (**(code **)(iVar7 + DAT_0201a2b0))(0x12,param_1);

      }

      (**(code **)(iVar7 + DAT_0201a2b0))(0x19,0);

      return;

    case 0x15:

      ctx = MBi_IsSendEnabled();

      if (ctx != 0) {

        (**(code **)(iVar7 + DAT_0201a2b0))(0x19,0);

        return;

      }

      break;

    default:

      if (uVar1 == 0) {

        if (param_1[1] != 0) {

          (**(code **)(iVar7 + DAT_0201a1c0))(DAT_0201a1bc,param_1);

          return;

        }

        (**(code **)(iVar7 + DAT_0201a1c0))(0x15,param_1);

        uVar4 = WM_ReadStatus(iVar7 + DAT_0201a1d0);

        check_WMAPI_errcode(0x83,uVar4);

        uVar4 = WM_SetLifeTime(DAT_0201a1b8,DAT_0201a1d4,0x28,5);

        check_WMAPI_errcode(0x1d,uVar4);

        return;

      }

    case 0xd:

    case 0x10:

    case 0x11:

    case 0x12:

    case 0x13:

    case 0x14:

switchD_02019eea_caseD_d:

      (**(code **)(iVar7 + DAT_0201a2b0))(DAT_0201a2b4,param_1);

    }

    return;

  }

  if (uVar1 < 0x1e) {

    if (uVar1 == 0x1d) {

      if (param_1[1] != 0) {

        (**(code **)(iVar7 + DAT_0201a1c0))(DAT_0201a1bc,param_1);

        return;

      }

      *DAT_0201a1dc = iVar7 + DAT_0201a1d8;

      if ((short)piVar3[1] == 0) {

        *(undefined2 *)(piVar3 + 1) = 1;

      }

      if (*(short *)((int)DAT_0201a1dc + 6) == 0) {

        *(undefined2 *)((int)DAT_0201a1dc + 6) = 200;

      }

      piVar3 = DAT_0201a1dc;

      i = (undefined2)DAT_0201a1d4;

      *(undefined2 *)(DAT_0201a1dc + 2) = i;

      *(undefined2 *)((int)piVar3 + 10) = i;

      *(undefined2 *)(piVar3 + 3) = i;

      *(undefined4 *)(iVar7 + DAT_0201a1e0) = 1;

      *(undefined4 *)(iVar7 + DAT_0201a1e4) = 1;

      uVar4 = WM_StartScan(DAT_0201a1b8);

      check_WMAPI_errcode(10,uVar4);

      return;

    }

  }

  else if (uVar1 == 0x80) {

    return;

  }

  goto switchD_02019eea_caseD_d;

}





/* MBi_ChildPortCallback @ 0x02372DDC */



void MBi_ChildPortCallback(int param_1)



{

  short sVar1;

  

  if ((((*(short *)(param_1 + 2) == 0) && (sVar1 = *(short *)(param_1 + 4), sVar1 != 7)) &&

      (sVar1 != 9)) && (sVar1 == 0x15)) {

    (**(code **)(*DAT_0201a2e8/*0x023A4728*/ + DAT_0201a2ec))(9);

  }

  return;

}





/* MBi_IsSendEnabled @ 0x02372E10 */



undefined4 MBi_IsSendEnabled(void)



{

  bool bVar1;

  bool bVar2;

  undefined4 result;

  int ctx;

  

  result = 0;

  bVar2 = false;

  bVar1 = false;

  ctx = *DAT_0201a334/*0x023A4728*/;

  if ((*(short *)(ctx + DAT_0201a338) == 1) && (*(char *)(ctx + DAT_0201a33c) == '\0')) {

    bVar1 = true;

  }

  if ((bVar1) && (*(short *)(ctx + DAT_0201a340) == 0)) {

    bVar2 = true;

  }

  if ((bVar2) && (*(short *)(ctx + DAT_0201a344) != 0)) {

    result = 1;

  }

  return result;

}





/* changeScanChannel @ 0x02372E68 */



undefined4 changeScanChannel(int param_1)



{

  uint uVar1;

  ushort i;

  uint result;

  

  uVar1 = WM_GetAllowedChannel();

  if (uVar1 == 0) {

    return 0;

  }

  i = 0;

  result = (uint)*(ushort *)(param_1 + 4);

  do {

    if (((uVar1 & 1 << (result - 1 & 0xff)) != 0) && (*(ushort *)(param_1 + 4) != result)) {

      *(short *)(param_1 + 4) = (short)result;

      return 1;

    }

    i = i + 1;

    if (result == 0x10) {

      result = 1;

    }

    else {

      result = result + 1;

    }

    result = result & 0xffff;

  } while (uVar2 < 0x10);

  return 1;

}




