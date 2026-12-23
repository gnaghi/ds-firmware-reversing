#!/usr/bin/env python3
"""Mass rename auto-generated variables in decompiled C files."""

import re, sys, os

def rename_vars_in_file(filepath):
    with open(filepath) as f:
        code = f.read()

    count = 0

    # Per-function variable renames
    func_starts = [(m.start(), m.group(1), m.group(2))
                   for m in re.finditer(r'/\* (\w+) @ (0x[0-9a-f]+) \*/', code)]

    for idx, (start, fname, addr) in enumerate(func_starts):
        end = func_starts[idx+1][0] if idx+1 < len(func_starts) else len(code)
        block = code[start:end]
        new_block = block
        used = set()

        auto_vars = sorted(set(re.findall(
            r'\b(iVar\d+|uVar\d+|puVar\d+|piVar\d+|bVar\d+|sVar\d+)\b', block)))

        for var in auto_vars:
            assign_m = re.search(rf'{var}\s*=\s*(.+?);', block)
            if not assign_m:
                continue
            rhs = assign_m.group(1).strip()

            new_name = None

            # BIOS/API return values
            for pattern, name in [
                ('bios_check_button', 'btn'), ('bios_check_btn_held', 'btn'),
                ('bios_check_transition', 'trans_done'), ('bios_check_anim_done', 'anim_done'),
                ('bios_check_touch', 'touch'), ('bios_get_touch_state', 'touch_state'),
                ('bios_get_touch_x', 'tx'), ('bios_get_touch_y', 'ty'),
                ('bios_div(', 'quotient'), ('bios_mod(', 'remainder'),
                ('bios_touch_hit_test', 'hit_idx'), ('bios_days_in_month', 'max_day'),
                ('anim_get_value', 'anim_val'), ('keyboard_get_state', 'kbd_state'),
                ('get_console_info', 'sysinfo'), ('bios_get_sysinfo', 'sysinfo'),
                ('bios_get_sprite_sys', 'sprite_sys'), ('bios_get_sprite_system', 'sprite_sys'),
                ('bios_get_rtc', 'time_val'), ('bios_read_time', 'time_val'),
                ('bios_get_resource', 'vram'), ('bios_alloc_vram', 'vram'),
                ('bios_check_lid_closed', 'lid_closed'), ('check_autoboot', 'has_game'),
                ('bios_strlen16', 'str_len'), ('bios_utf16_strlen', 'str_len'),
                ('bios_crc16', 'crc'), ('bios_get_mac_addr', 'mac'),
                ('tilemap_flush', 'tm_buf'), ('get_tile_buffer', 'tile_buf'),
            ]:
                if pattern in rhs:
                    new_name = name
                    break

            if not new_name:
                # HW register reads
                for pattern, name in [
                    ('REG_KEYINPUT', 'keys'), ('REG_EXTKEYIN', 'keys'),
                    ('REG_VCOUNT', 'scanline'), ('REG_DISPSTAT', 'disp_stat'),
                    ('REG_IPCFIFORECV', 'ipc_msg'), ('REG_SPIDATA', 'spi_byte'),
                    ('REG_AUXSPIDATA', 'spi_byte'), ('REG_RTC', 'rtc_val'),
                    ('REG_DIV_RESULT', 'div_result'),
                ]:
                    if pattern in rhs:
                        new_name = name
                        break

            if not new_name:
                # FW settings reads
                for pattern, name in [
                    ('FW_FAV_COLOR', 'theme'), ('FW_LANG_FLAGS', 'lang_flags'),
                    ('FW_BDAY_MONTH', 'month'), ('FW_BDAY_DAY', 'day'),
                    ('FW_ALARM_HOUR', 'alarm_hour'), ('FW_ALARM_MIN', 'alarm_min'),
                    ('FW_NICK_LEN', 'nick_len'), ('FW_MSG_LEN', 'msg_len'),
                    ('FW_CRC16', 'fw_crc'), ('FW_TOUCH_CAL', 'cal_data'),
                    ('FW_RTC_OFF', 'rtc_offset'), ('FW_YEAR', 'year'),
                    ('FW_VERSION', 'fw_ver'),
                ]:
                    if pattern in rhs:
                        new_name = name
                        break

            if not new_name:
                # Common patterns
                if rhs == '0' and f'return {var}' in block:
                    new_name = 'result'
                elif (re.search(rf'{var}\s*=\s*0\s*;', block) and
                      re.search(rf'{var}\s*=\s*{var}\s*\+\s*1', block)):
                    for n in ['i', 'j', 'k', 'n']:
                        if n not in used:
                            new_name = n
                            break
                elif 'DAT_' in rhs and ('/*0x02' in rhs or '/*0x03' in rhs or '/*RUNTIME' in rhs) and '+' not in rhs:
                    if 'ctx' not in used:
                        new_name = 'ctx'
                    elif 'base' not in used:
                        new_name = 'base'
                elif var.startswith('puVar') and '/*REG_' in rhs:
                    new_name = 'reg_ptr' if 'reg_ptr' not in used else None
                elif var.startswith('bVar') and '& 0xf' in block[block.find(var):block.find(var)+200]:
                    new_name = 'nibble' if 'nibble' not in used else None

            if new_name and new_name not in used:
                # Check no collision
                pattern_check = r'\b' + re.escape(new_name) + r'\b'
                if not re.search(pattern_check, new_block) or new_name in ('i','j','k','n','result','ctx'):
                    new_block = re.sub(r'\b' + re.escape(var) + r'\b', new_name, new_block)
                    used.add(new_name)
                    count += 1

        if new_block != block:
            code = code.replace(block, new_block)

    with open(filepath, 'w') as f:
        f.write(code)

    remaining = len(set(re.findall(
        r'\b(iVar\d+|uVar\d+|puVar\d+|piVar\d+|bVar\d+|sVar\d+)\b', code)))
    return count, remaining

# Process all 4 decomp files
base = "D:/projets/programmation/DS/firmware/nioufw/src/legacy"
files = [
    f"{base}/arm9/source/arm9gui_decomp.c",
    f"{base}/arm9/source/arm9boot_decomp.c",
    f"{base}/arm7/source/arm7boot_decomp.c",
    f"{base}/arm7/source/arm7gui_decomp.c",
]

total_renamed = 0
total_remaining = 0
for path in files:
    name = os.path.basename(path)
    renamed, remaining = rename_vars_in_file(path)
    total_renamed += renamed
    total_remaining += remaining
    print(f"  {name:30s}  renamed: {renamed:4d}  remaining: {remaining:3d}")

print(f"\n  TOTAL:  renamed: {total_renamed}  auto-vars remaining: {total_remaining}")
