#!/usr/bin/env python3
"""Post-process Ghidra decompilation: rename BIOS funcs, annotate DAT_ values."""

import struct, re, os

BINPATH = "D:/projets/programmation/DS/firmware/dump/dumped/arm9gui.bin"
INPATH  = "D:/projets/programmation/DS/firmware/nioufw/src/arm9gui_decomp_full.c"
OUTPATH = "D:/projets/programmation/DS/firmware/nioufw/src/legacy/arm9/source/arm9gui_decomp.c"

BASE = 0x02000000

with open(BINPATH, 'rb') as f:
    bindata = f.read()
with open(INPATH) as f:
    code = f.read()

# NDS HW registers
nds_regs = {
    0x04000000:'REG_DISPCNT',0x04000050:'REG_BLDCNT',0x04000052:'REG_BLDALPHA',
    0x04000054:'REG_BLDY',0x04001000:'REG_SUB_DISPCNT',
    0x04001008:'REG_SUB_BG0CNT',0x0400100A:'REG_SUB_BG1CNT',
    0x0400100C:'REG_SUB_BG2CNT',0x0400100E:'REG_SUB_BG3CNT',
    0x04001010:'REG_SUB_BG0HOFS',0x04001014:'REG_SUB_BG1HOFS',
    0x04001018:'REG_SUB_BG2HOFS',
    0x04001050:'REG_SUB_BLDCNT',0x04001052:'REG_SUB_BLDALPHA',
}

# FW user settings fields
fw_fields = {
    0x00:'FW_VERSION',0x02:'FW_FAV_COLOR',0x03:'FW_BDAY_MONTH',0x04:'FW_BDAY_DAY',
    0x06:'FW_NICKNAME',0x1A:'FW_NICK_LEN',0x1C:'FW_MESSAGE',0x50:'FW_MSG_LEN',
    0x52:'FW_ALARM_HOUR',0x53:'FW_ALARM_MIN',0x56:'FW_ALARM_EN',
    0x58:'FW_TOUCH_CAL',0x64:'FW_LANG_FLAGS',0x66:'FW_YEAR',0x68:'FW_RTC_OFF',
}

# BIOS runtime library functions (0x01FCxxxx)
bios = {
    'func_0x01fcabc0':'bios_play_sfx', 'func_0x01fcb318':'bios_get_resource',
    'func_0x01fcb360':'bios_vblank_wait', 'func_0x01fcb440':'bios_post_frame',
    'func_0x01fcb5e8':'bios_check_button', 'func_0x01fcb5b0':'bios_get_touch_state',
    'func_0x01fcb5a4':'bios_get_touch_x', 'func_0x01fcb598':'bios_get_touch_y',
    'func_0x01fcb6f8':'bios_setup_irq', 'func_0x01fcb7f8':'bios_check_anim_done',
    'func_0x01fcb80c':'bios_update_input', 'func_0x01fcb8b8':'bios_load_pal_set',
    'func_0x01fcba38':'bios_get_rtc', 'func_0x01fcbf1c':'bios_display_sync',
    'func_0x01fcc094':'bios_create_sprite', 'func_0x01fcc108':'bios_get_sprite_sys',
    'func_0x01fcc124':'bios_read_input', 'func_0x01fcc4f8':'bios_check_touch',
    'func_0x01fcc540':'bios_load_cell_screen', 'func_0x01fcc598':'bios_render_sprites',
    'func_0x01fcc78c':'bios_hide_sprites', 'func_0x01fcc798':'bios_disable_blend',
    'func_0x01fcc7e0':'bios_setup_main_disp', 'func_0x01fcc804':'bios_setup_sub_disp2',
    'func_0x01fcc828':'bios_clear_screen', 'func_0x01fcc84c':'bios_setup_sub_disp',
    'func_0x01fcc890':'bios_check_transition', 'func_0x01fcc900':'bios_load_bg',
    'func_0x01fcc924':'bios_process_cells', 'func_0x01fcc9dc':'bios_update_sprites',
    'func_0x01fccaec':'bios_set_brightness', 'func_0x01fccc14':'bios_get_sysinfo',
    'func_0x01fcddcc':'bios_update_rtc', 'func_0x01fcdfec':'bios_days_in_month',
    'func_0x01fcf828':'bios_fw_save',
    'func_0x01fc9ea8':'bios_set_fade_level', 'func_0x01fc9ef4':'bios_ds_phat_init',
    'func_0x01fc9e24':'bios_ds_phat_per_frame', 'func_0x01fcabd4':'bios_end_frame',
    'func_0x01fd0664':'bios_touch_hit_test', 'func_0x01fd2664':'bios_hw_init_display',
    'func_0x01fd3078':'bios_dma_flush', 'func_0x01fd3930':'bios_irq_disable',
    'func_0x01fd3944':'bios_irq_enable', 'func_0x01fd41ac':'bios_div',
    'func_0x01fd4ddc':'bios_dma_setup', 'func_0x01fd4dfc':'bios_dma_copy_vram',
    'func_0x01fd4f3c':'bios_clear_tilemap', 'func_0x01fd511c':'bios_dma_copy16',
    'func_0x01fd516c':'bios_dma_copy32', 'func_0x01fd5194':'bios_memset32',
    'func_0x01fd528c':'bios_memset16', 'func_0x01fd52ec':'bios_memset_struct',
    'func_0x01fd5388':'bios_memcpy', 'func_0x01fd6058':'bios_init_touch_cal',
    'func_0x01fd62a0':'bios_apply_touch_cal', 'func_0x01fcac1c':'bios_set_oam_pos',
    'func_0x01fcafdc':'bios_set_sprite_anim', 'func_0x01fcb00c':'bios_draw_text',
    'func_0x01fcb038':'bios_draw_text2', 'func_0x01fcb088':'bios_draw_animated',
    'func_0x01fcb0dc':'bios_draw_tile_row', 'func_0x01fcb108':'bios_draw_line',
    'func_0x01fcb320':'bios_alloc_vram', 'func_0x01fcb328':'bios_free_vram',
    'func_0x01fcb45c':'bios_setup_bg_data', 'func_0x01fcb4f0':'bios_init_bg_system',
    'func_0x01fcb55c':'bios_disable_all_bg', 'func_0x01fcb568':'bios_init_touch',
    'func_0x01fcb580':'bios_set_scroll_limit', 'func_0x01fcb5d8':'bios_check_timer',
    'func_0x01fcb710':'bios_enable_touch', 'func_0x01fcb72c':'bios_get_scroll_anim',
    'func_0x01fcb754':'bios_check_dpad', 'func_0x01fcc0c8':'bios_setup_cell_sys',
    'func_0x01fccaa0':'bios_init_cell_anims', 'func_0x01fcc698':'bios_reset_cell_sys',
    'func_0x01fcc6e8':'bios_clear_cells', 'func_0x01fcbfe0':'bios_update_oam',
    'func_0x01fcc414':'bios_update_cells', 'func_0x01fcd530':'bios_setup_alarm_disp',
    'func_0x01fcba40':'bios_set_rtc_mode', 'func_0x01fcbaa4':'bios_init_rtc',
    'func_0x01fcdf0c':'bios_read_time', 'func_0x01fcdf28':'bios_init_alarm',
    'func_0x01fd0630':'bios_load_gui_data', 'func_0x01fd2ebc':'bios_spi_open',
    'func_0x01fd305c':'bios_spi_seek', 'func_0x01fd39bc':'bios_get_mac_addr',
    'func_0x01fd43b8':'bios_mod', 'func_0x01fd507c':'bios_copy_pal_data',
    'func_0x01fc936c':'bios_wifi_init', 'func_0x01fcc880':'bios_ds_phat_display',
    'func_0x01fcaefc':'bios_set_sprite_pos', 'func_0x01fcaed0':'bios_set_sprite_frame',
    'func_0x01fcaad0':'bios_get_sprite_anim', 'func_0x01fcab9c':'bios_sprite_visible',
    'func_0x01fcaba8':'bios_sprite_hidden', 'func_0x01fd4e24':'bios_clear_vram_main',
    'func_0x01fd4f64':'bios_clear_vram_sub', 'func_0x01fcb0b4':'bios_set_text_color',
    'func_0x01fcc518':'bios_touch_released', 'func_0x01fcb7d4':'bios_check_dpad2',
    # Batch 2: remaining 88 BIOS functions identified from context
    'func_0x01fd36b0':'bios_start_timer', 'func_0x01fd4868':'bios_write_scroll_pair',
    'func_0x01fd06e0':'bios_get_gui_resource', 'func_0x01fd52a4':'bios_memcpy16',
    'func_0x01fcc140':'bios_get_oam_count', 'func_0x01fcb7e4':'bios_check_btn_held',
    'func_0x01fd3710':'bios_set_timer_callback', 'func_0x01fcc50c':'bios_check_lid_closed',
    'func_0x01fcc27c':'bios_load_char_glyph', 'func_0x01fd5338':'bios_memcmp',
    'func_0x01fd3474':'bios_wait_timer', 'func_0x01fcc070':'bios_set_cell_frame',
    'func_0x01fd3ea0':'bios_spi_write_byte', 'func_0x01fd3838':'bios_spi_read',
    'func_0x01fd0124':'bios_load_font_data', 'func_0x01fd5370':'bios_strlen16',
    'func_0x01fd6630':'bios_crc16', 'func_0x01fd35fc':'bios_stop_timer',
    'func_0x01fd16dc':'bios_decompress_data', 'func_0x01fcc870':'bios_set_display_mode',
    'func_0x01fcb798':'bios_check_select_btn', 'func_0x01fcb5bc':'bios_get_touch_pressure',
    'func_0x01fd6238':'bios_touch_cal_adjust', 'func_0x01fd6204':'bios_touch_cal_read',
    'func_0x01fd5df8':'bios_utf16_to_sjis', 'func_0x01fd5d38':'bios_sjis_to_utf16',
    'func_0x01fd52d4':'bios_memset8', 'func_0x01fd52c0':'bios_memzero',
    'func_0x01fd5144':'bios_dma_fill16', 'func_0x01fd4644':'bios_setup_dma_channel',
    'func_0x01fca7e0':'bios_get_cell_data', 'func_0x01fd4540':'bios_dma_wait',
    'func_0x01fd45c4':'bios_dma_start', 'func_0x01fcb53c':'bios_get_scroll_pos',
    'func_0x01fd3944':'bios_irq_enable', 'func_0x01fcaefc':'bios_set_sprite_pos',
    'func_0x01fd3f60':'bios_spi_flash_read', 'func_0x01fd40b8':'bios_spi_flash_write',
    'func_0x01fcb088':'bios_draw_animated', 'func_0x01fcc900':'bios_load_bg',
    # Batch 3: final BIOS functions
    'func_0x01fc9da4':'bios_power_standby', 'func_0x01fc9e04':'bios_phat_brightness',
    'func_0x01fc9eb0':'bios_set_fade_mode', 'func_0x01fcae3c':'bios_set_sprite_priority',
    'func_0x01fcb5f8':'bios_per_frame_update', 'func_0x01fcb8c4':'bios_load_ext_pal',
    'func_0x01fcc140':'bios_get_oam_count', 'func_0x01fcc148':'bios_get_oam_entry',
    'func_0x01fcc27c':'bios_load_char_glyph', 'func_0x01fcc28c':'bios_get_glyph_width',
    'func_0x01fcc338':'bios_set_text_pos', 'func_0x01fcc364':'bios_draw_string',
    'func_0x01fccf00':'bios_format_time_str', 'func_0x01fccf40':'bios_init_clock_disp',
    'func_0x01fccfb8':'bios_init_alarm_struct', 'func_0x01fcd044':'bios_alarm_check',
    'func_0x01fcd0fc':'bios_alarm_set_hour', 'func_0x01fcd16c':'bios_alarm_set_min',
    'func_0x01fcd298':'bios_alarm_toggle', 'func_0x01fcd344':'bios_alarm_inc_hour',
    'func_0x01fcd3cc':'bios_alarm_dec_hour', 'func_0x01fcd444':'bios_alarm_save',
    'func_0x01fcd4ac':'bios_alarm_inc_min', 'func_0x01fcd554':'bios_alarm_dec_min',
    'func_0x01fcd830':'bios_clock_get_hour', 'func_0x01fcd878':'bios_clock_get_min',
    'func_0x01fcd8a0':'bios_clock_get_sec', 'func_0x01fcd8c8':'bios_clock_get_ampm',
    'func_0x01fcd90c':'bios_clock_get_weekday', 'func_0x01fcd9cc':'bios_clock_get_date',
    'func_0x01fcda80':'bios_clock_get_year', 'func_0x01fcdf88':'bios_get_month_name',
    'func_0x01fce308':'bios_draw_number', 'func_0x01fce440':'bios_draw_number_padded',
    'func_0x01fd0058':'bios_get_gui_data_ptr', 'func_0x01fd031c':'bios_load_gui_tiles',
    'func_0x01fd049c':'bios_load_gui_tilemap',
    'func_0x01fd163c':'bios_lz77_decompress', 'func_0x01fd1654':'bios_huffman_decompress',
    'func_0x01fd2264':'bios_setup_spi_bus', 'func_0x01fd2f30':'bios_spi_transfer',
    'func_0x01fd2f98':'bios_spi_complete', 'func_0x01fd3094':'bios_dma_flush2',
    'func_0x01fd30b0':'bios_dma_sync', 'func_0x01fd3540':'bios_reset_timer',
    'func_0x01fd35ac':'bios_pause_timer', 'func_0x01fd3840':'bios_spi_read_data',
    'func_0x01fd39ac':'bios_irq_restore', 'func_0x01fd3c4a':'bios_swi_halt',
    'func_0x01fd3f84':'bios_spi_flash_erase', 'func_0x01fd4930':'bios_setup_dma3',
    'func_0x01fd4f8c':'bios_clear_oam_main', 'func_0x01fd4fdc':'bios_clear_oam_sub',
    'func_0x01fd5248':'bios_memset_fast', 'func_0x01fd5c58':'bios_utf16_strlen',
    'func_0x01fd5dcc':'bios_utf16_compare', 'func_0x01fd7168':'bios_wifi_scan',
    'func_0x01fd71fc':'bios_wifi_connect',
}

# 1. Replace BIOS function names
for old, new in bios.items():
    code = code.replace(old, new)

# 2. Annotate DAT_ with resolved values
dats = sorted(set(re.findall(r'DAT_([0-9a-f]+)', code)))
annotated = 0
for dat_hex in dats:
    addr = int(dat_hex, 16)
    off = addr - BASE
    if off < 0 or off + 4 > len(bindata):
        continue
    val = struct.unpack_from('<I', bindata, off)[0]
    tag = None
    if val in nds_regs:
        tag = nds_regs[val]
    elif 0x027FFC80 <= val < 0x027FFD80:
        fw_off = val - 0x027FFC80
        tag = fw_fields.get(fw_off, f"FW+0x{fw_off:02X}")
    if tag:
        old = f"DAT_{dat_hex}"
        code = code.replace(old, f"{old}/*{tag}*/", 1)
        annotated += 1
    elif 0x02300000 <= val < 0x02400000:
        # RAM work area - add value as comment on first occurrence
        old = f"DAT_{dat_hex}"
        code = code.replace(old, f"{old}/*0x{val:08X}*/", 1)
        annotated += 1

# 3. Write output
os.makedirs(os.path.dirname(OUTPATH), exist_ok=True)
with open(OUTPATH, 'w') as f:
    f.write("/* ARM9 GUI - 644 functions decompiled from arm9gui.bin */\n")
    f.write("/* BIOS functions renamed, HW registers & FW settings annotated */\n\n")
    f.write(code)

remaining_funcs = len(set(re.findall(r'func_0x[0-9a-f]+', code)))
remaining_dats = len(set(re.findall(r'DAT_[0-9a-f]+', code)))

print(f"Output: {OUTPATH}")
print(f"  {len(bios)} BIOS functions renamed")
print(f"  {annotated} DAT_ annotated with HW/FW names")
print(f"  {remaining_funcs} unresolved func_0x remaining")
print(f"  {remaining_dats} DAT_ remaining (RAM work area)")
print(f"  File size: {os.path.getsize(OUTPATH):,} bytes")
