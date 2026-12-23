# GDB trace script for DS firmware ARM9 (port 3333)
# Usage: arm-none-eabi-gdb -x gdb_trace_arm9.gdb

set pagination off
set confirm off
target remote localhost:3333

# ====== Key ARM9 GUI functions ======

# Entry point and main loop
break *0x02000000
break *0x02000080

# Screen lifecycle
break *0x020038c8
# Main menu
break *0x02000684
break *0x02000624
break *0x0200052c

# Theme select
break *0x020029d4
break *0x02002768
break *0x02002b54

# Settings
break *0x02001ac0
break *0x02001a88

# FW save
break *0x01FCF828

# Per-frame
break *0x02003894

commands 1
  printf ">>> gui_main entered\n"
  continue
end

commands 2
  printf ">>> gui_state_dispatch: state=[%d, %d, %d]\n", *(int*)$r0, *((int*)$r0+1), *((int*)$r0+2)
  continue
end

commands 3
  printf ">>> gui_state_common_init\n"
  continue
end

commands 4
  printf ">>> screen1_main_menu_init\n"
  continue
end

commands 5
  printf ">>> screen1_main_menu_update\n"
  continue
end

commands 6
  printf ">>> screen1_main_menu_get_next\n"
  continue
end

commands 7
  printf ">>> screen5_theme_select_init\n"
  continue
end

commands 8
  printf ">>> screen5_theme_select_update\n"
  continue
end

commands 9
  printf ">>> theme_handle_input\n"
  continue
end

commands 10
  printf ">>> screen2_settings_list_init\n"
  continue
end

commands 11
  printf ">>> screen2_settings_list_update\n"
  continue
end

commands 12
  printf ">>> bios_fw_save called!\n"
  continue
end

commands 13
  printf ">>> gui_pre_dispatch\n"
  continue
end

printf "Breakpoints set. Continuing execution...\n"
printf "Interact with the DS menu in melonDS to see traces.\n"
continue
