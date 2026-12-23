#!/usr/bin/env python3
# gen_hw_regmap.py -- Hardware register map of the NDS firmware.
#
# Goal: identify, in each decompiled part, every pool constant (DAT_)
# that points to a hardware register (MMIO) or a shared area, and gives it
# an explicit name (GBATEK for the NDS core, Marionea WL for WiFi).
# This is IDENTIFICATION (clean room): no SDK code is copied, only
# the register names/offsets are taken from there.
#
# Outputs:
#   - src/dat_map_hw.txt        : DAT_<addr> = <reg_addr> -> <NAME>, per part
#   - docs/analysis/hw_registers.md      : reference of the registers present (per part)
#
# Re-runnable. Identification sources:
#   - core NDS I/O   : GBATEK "DS I/O Map" (public knowledge)
#   - WiFi MMIO      : tools/ghidra_scripts/wifi_mreg_offsets.txt (Marionea WL)
#   - settings/shared: docs/legacy/firmware_format.md + src/legacy/include/fw_settings.h

import os, struct, re

ROOT = os.path.normpath(os.path.join(os.path.dirname(__file__), '..', '..'))
DUMP = os.environ.get('DS_DUMP_DIR', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'dump', 'dumped'))

# (part, binary file, image base, cpu) -- bases confirmed by the firmware
# header (round factors) and the rebased Ghidra programs.
PARTS = [
    ('Part1_ARM9boot', 'arm9boot.bin',         0x02320000, 'ARM9'),
    ('Part2_ARM7boot', 'arm7boot_rebased.bin', 0x037FA800, 'ARM7'),
    ('Part4_ARM7gui',  'arm7gui.bin',          0x02300200, 'ARM7'),
]

# ------------------------------------------------------------------ core I/O
def build_core_io():
    r = {}
    # -- Display engine A (0x04000000) and B (0x04001000, SUB_ prefix) --
    disp = {
        0x00: ('DISPCNT', 32), 0x04: ('DISPSTAT', 16), 0x06: ('VCOUNT', 16),
        0x08: ('BG0CNT', 16), 0x0A: ('BG1CNT', 16), 0x0C: ('BG2CNT', 16), 0x0E: ('BG3CNT', 16),
        0x10: ('BG0HOFS', 16), 0x12: ('BG0VOFS', 16), 0x14: ('BG1HOFS', 16), 0x16: ('BG1VOFS', 16),
        0x18: ('BG2HOFS', 16), 0x1A: ('BG2VOFS', 16), 0x1C: ('BG3HOFS', 16), 0x1E: ('BG3VOFS', 16),
        0x20: ('BG2PA', 16), 0x22: ('BG2PB', 16), 0x24: ('BG2PC', 16), 0x26: ('BG2PD', 16),
        0x28: ('BG2X', 32), 0x2C: ('BG2Y', 32),
        0x30: ('BG3PA', 16), 0x32: ('BG3PB', 16), 0x34: ('BG3PC', 16), 0x36: ('BG3PD', 16),
        0x38: ('BG3X', 32), 0x3C: ('BG3Y', 32),
        0x40: ('WIN0H', 16), 0x42: ('WIN1H', 16), 0x44: ('WIN0V', 16), 0x46: ('WIN1V', 16),
        0x48: ('WININ', 16), 0x4A: ('WINOUT', 16), 0x4C: ('MOSAIC', 16),
        0x50: ('BLDCNT', 16), 0x52: ('BLDALPHA', 16), 0x54: ('BLDY', 16),
        0x60: ('DISP3DCNT', 16), 0x6C: ('MASTER_BRIGHT', 16),
    }
    for off, (nm, _) in disp.items():
        r[0x04000000 + off] = 'REG_' + nm
        if off != 0x60:  # engine B has no DISP3DCNT
            r[0x04001000 + off] = 'REG_SUB_' + nm
    # -- DMA0-3 (0x040000B0), 12 bytes per channel --
    for ch in range(4):
        b = 0x040000B0 + ch * 12
        r[b] = f'REG_DMA{ch}SAD'; r[b+4] = f'REG_DMA{ch}DAD'
        r[b+8] = f'REG_DMA{ch}CNT_L'; r[b+10] = f'REG_DMA{ch}CNT_H'
    r[0x040000E0] = 'REG_DMA0FILL'
    # -- Timers 0-3 --
    for t in range(4):
        b = 0x04000100 + t * 4
        r[b] = f'REG_TM{t}CNT_L'; r[b+2] = f'REG_TM{t}CNT_H'
    # -- SIO / keys --
    r.update({0x04000120: 'REG_SIODATA32', 0x04000128: 'REG_SIOCNT', 0x0400012A: 'REG_SIOMLT_SEND',
              0x04000130: 'REG_KEYINPUT', 0x04000132: 'REG_KEYCNT', 0x04000134: 'REG_RCNT',
              0x04000136: 'REG_EXTKEYIN', 0x04000138: 'REG_RTC'})
    # -- DS-Lite, ARM7: TV-out block (GBATEK "NDS7 DS-Lite 4001080h"; the
    #    other two: docs/analysis/tvout_patch_analysis.md) --
    r.update({0x04001080: 'REG_DSL_TVCTL0', 0x04001090: 'REG_DSL_TVEN',
              0x040010A0: 'REG_DSL_TVMODE'})
    # -- IPC --
    r.update({0x04000180: 'REG_IPCSYNC', 0x04000184: 'REG_IPCFIFOCNT', 0x04000188: 'REG_IPCFIFOSEND'})
    # -- Cartridge / AUXSPI --
    r.update({0x040001A0: 'REG_AUXSPICNT', 0x040001A2: 'REG_AUXSPIDATA', 0x040001A4: 'REG_ROMCTRL',
              0x040001A8: 'REG_CARD_COMMAND'})
    # -- SPI (ARM7: firmware flash / touchscreen / PMIC) --
    r.update({0x040001C0: 'REG_SPICNT', 0x040001C2: 'REG_SPIDATA'})
    # -- Memory control / IRQ --
    r.update({0x04000204: 'REG_EXMEMCNT', 0x04000206: 'REG_WIFIWAITCNT',
              0x04000208: 'REG_IME', 0x04000210: 'REG_IE', 0x04000214: 'REG_IF'})
    # -- VRAMCNT A-I + WRAMCNT (ARM9) --
    for i, nm in enumerate(['A', 'B', 'C', 'D', 'E', 'F', 'G']):
        r[0x04000240 + i] = f'REG_VRAMCNT_{nm}'
    r[0x04000247] = 'REG_WRAMCNT'; r[0x04000248] = 'REG_VRAMCNT_H'; r[0x04000249] = 'REG_VRAMCNT_I'
    # -- Divider / square root (ARM9) --
    r.update({0x04000280: 'REG_DIVCNT', 0x04000290: 'REG_DIV_NUMER', 0x04000298: 'REG_DIV_DENOM',
              0x040002A0: 'REG_DIV_RESULT', 0x040002A8: 'REG_DIVREM_RESULT',
              0x040002B0: 'REG_SQRTCNT', 0x040002B4: 'REG_SQRT_RESULT', 0x040002B8: 'REG_SQRT_PARAM'})
    # -- Miscellaneous system --
    r.update({0x04000300: 'REG_POSTFLG', 0x04000301: 'REG_HALTCNT',
              0x04000304: 'REG_POWCNT'})  # POWCNT1 (ARM9) / POWCNT2 (ARM7) depending on the part
    # -- Sound (ARM7): 16 channels of 16 bytes starting at 0x04000400 --
    for ch in range(16):
        b = 0x04000400 + ch * 16
        r[b] = f'REG_SOUND{ch}CNT'; r[b+4] = f'REG_SOUND{ch}SAD'
        r[b+8] = f'REG_SOUND{ch}TMR'; r[b+10] = f'REG_SOUND{ch}PNT'; r[b+12] = f'REG_SOUND{ch}LEN'
    r.update({0x04000500: 'REG_SOUNDCNT', 0x04000504: 'REG_SOUNDBIAS',
              0x04000508: 'REG_SNDCAP0CNT', 0x04000509: 'REG_SNDCAP1CNT',
              0x04000510: 'REG_SNDCAP0DAD', 0x04000514: 'REG_SNDCAP0LEN',
              0x04000518: 'REG_SNDCAP1DAD', 0x0400051C: 'REG_SNDCAP1LEN'})
    # -- Receive FIFO / card read --
    r.update({0x04100000: 'REG_IPCFIFORECV', 0x04100010: 'REG_CARD_DATA_RD'})
    return r

# ------------------------------------------------------------------ WiFi
def build_wifi():
    r = {}
    ofst = os.path.join(os.path.dirname(__file__), 'wifi_mreg_offsets.txt')
    with open(ofst) as f:
        for line in f:
            m = re.match(r'0x([0-9A-Fa-f]+)\s+(MREG_\S+)', line)
            if m:
                r[0x04808000 + int(m.group(1), 16)] = m.group(2)
    # MAC RAM (0x04804000-0x04805FFF): named areas + generic buffers
    r[0x04804000 + 0x1F60] = 'W_RAM_MAC_WORK'
    for k in range(4):
        r[0x04804000 + 0x1F80 + k * 0x20] = f'W_RAM_WEPKEY_{k}'
    return r

# ------------------------------------------------------------------ shared RAM
def build_shared():
    # User settings block (flash copy) @ 0x027FFC80 -- exact fields from
    # src/legacy/include/fw_settings.h. Each field = FW_SET_<name> at its offset.
    SET = 0x027FFC80
    fields = {
        0x00: 'VERSION', 0x02: 'FAV_COLOR', 0x03: 'BDAY_MONTH', 0x04: 'BDAY_DAY',
        0x06: 'NICKNAME', 0x1A: 'NICKNAME_LEN', 0x1C: 'MESSAGE', 0x50: 'MESSAGE_LEN',
        0x52: 'ALARM_HOUR', 0x53: 'ALARM_MINUTE', 0x56: 'ALARM_ENABLE',
        0x58: 'TOUCH_CAL_ADC1_X', 0x5A: 'TOUCH_CAL_ADC1_Y', 0x5C: 'TOUCH_CAL_SCR1_X',
        0x5D: 'TOUCH_CAL_SCR1_Y', 0x5E: 'TOUCH_CAL_ADC2_X', 0x60: 'TOUCH_CAL_ADC2_Y',
        0x62: 'TOUCH_CAL_SCR2_X', 0x63: 'TOUCH_CAL_SCR2_Y', 0x64: 'LANG_FLAGS',
        0x66: 'YEAR', 0x68: 'RTC_OFFSET', 0x70: 'UPDATE_COUNTER', 0x72: 'CRC16',
    }
    r = {SET + off: 'FW_SET_' + nm for off, nm in fields.items()}
    # Shared ARM9<->ARM7 system region (GBATEK "Main Memory").
    r.update({
        0x027FF800: 'SYS_CHIPID1',        0x027FF804: 'SYS_CHIPID2',
        0x027FF808: 'SYS_HDR_CRC16',      0x027FF80A: 'SYS_SECURE_CRC16',
        0x027FFC00: 'SYS_CHIPID1_COPY',   0x027FFC04: 'SYS_CHIPID2_COPY',
        0x027FFC40: 'SYS_BOOT_INDICATOR',
    })
    return r

def snap(v, table):
    """Maps a byte access (v) back to the register containing it (up to -3)."""
    for d in range(0, 4):
        if v - d in table:
            return v - d, d
    return None, 0

def classify(v, part_cpu, core, wifi, shared):
    def powcnt(nm):
        if nm == 'REG_POWCNT':
            return 'REG_POWCNT1' if part_cpu == 'ARM9' else 'REG_POWCNT2'
        return nm
    if v in core:
        return powcnt(core[v]), True
    if v in wifi:
        return wifi[v], True
    if v in shared:
        return shared[v], True
    # Byte access inside a known register -> register name (+N).
    base, d = snap(v, core)
    if base is not None:
        return f'{powcnt(core[base])}+{d}', True
    base, d = snap(v, shared)
    if base is not None:
        return f'{shared[base]}+{d}', True
    # Unnamed but inside a known range -> honest provisional label.
    if 0x04000000 <= v < 0x04001080 or 0x04100000 <= v < 0x04101000:
        return f'IO_{v:08X}?', False
    if 0x04804000 <= v < 0x04806000:
        return f'W_RAM_{v-0x04804000:04X}?', False
    if 0x04808000 <= v < 0x04808300:
        return f'W_MREG_{v-0x04808000:03X}?', False
    if 0x027FF800 <= v < 0x02800000:
        return f'SHARED_{v:08X}?', False
    return None, False

def in_hw_range(v):
    return (0x04000000 <= v < 0x04001080) or (0x04100000 <= v < 0x04101000) \
        or (0x04001080 <= v <= 0x040010A0) \
        or (0x04804000 <= v < 0x04808300) or (0x027FF800 <= v < 0x02800000)

def main():
    core, wifi, shared = build_core_io(), build_wifi(), build_shared()
    map_lines, doc = [], []
    doc.append('# Hardware register map of the NDS firmware\n')
    doc.append('_Generated by `tools/ghidra_scripts/gen_hw_regmap.py` (re-runnable). '
               'Clean-room identification: GBATEK (core NDS) + Marionea WL (WiFi, '
               'see docs/analysis/arm7_wifi_sdk_match.md). A trailing `?` = address located '
               'in a known area but role to confirm (work RAM, not a '
               'fixed register)._\n')

    def cat(v):
        if 0x04000000 <= v <= 0x040010A0 or 0x04100000 <= v < 0x04101000:
            return 'Core NDS I/O'
        if 0x04808000 <= v < 0x04808300:
            return 'WiFi MMIO (Mitsumi MAC)'
        if 0x04804000 <= v < 0x04808000:
            return 'WiFi RAM (MAC buffers)'
        return 'Shared ARM9<->ARM7 area / settings'
    CAT_ORDER = ['Core NDS I/O', 'WiFi MMIO (Mitsumi MAC)',
                 'WiFi RAM (MAC buffers)', 'Shared ARM9<->ARM7 area / settings']

    for part, fn, base, cpu in PARTS:
        path = os.path.join(DUMP, fn)
        b = open(path, 'rb').read()
        rows, distinct = [], {}
        for off in range(0, len(b) - 3, 4):
            v = struct.unpack('<I', b[off:off+4])[0]
            if not in_hw_range(v):
                continue
            nm, known = classify(v, cpu, core, wifi, shared)
            if nm is None:
                continue
            rows.append((base + off, v, nm))
            distinct[v] = nm
        rows.sort()
        map_lines.append(f'\n# ===== {part} ({fn} @ {base:#010x}, {cpu}) : '
                         f'{len(rows)} pointers, {len(distinct)} registers =====')
        for dat, v, nm in rows:
            map_lines.append(f'DAT_{dat:08x} = {v:#010x} -> PTR_{nm}')
        # doc: distinct registers grouped by category
        named = sum(1 for nm in distinct.values() if '?' not in nm)
        doc.append(f'\n## {part} -- {cpu}\n')
        doc.append(f'{len(distinct)} distinct registers ({named} named, '
                   f'{len(distinct)-named} to confirm), {len(rows)} pool pointers.\n')
        by_cat = {}
        for v in sorted(distinct):
            by_cat.setdefault(cat(v), []).append(v)
        for c in CAT_ORDER:
            if c not in by_cat:
                continue
            doc.append(f'\n### {c}\n')
            doc.append('| Address | Register |')
            doc.append('|---|---|')
            for v in by_cat[c]:
                doc.append(f'| `{v:#010x}` | `{distinct[v]}` |')
    with open(os.path.join(ROOT, 'src', 'dat_map_hw.txt'), 'w', encoding='utf-8') as f:
        f.write('# Map of the hardware register pointers (Parts 1/2/4).\n')
        f.write('# Generated by tools/ghidra_scripts/gen_hw_regmap.py -- re-runnable.\n')
        f.write('# Part 3 (ARM9 GUI) is already mapped in src/dat_map.txt.\n')
        f.write('\n'.join(map_lines) + '\n')
    with open(os.path.join(ROOT, 'docs', 'hw_registers.md'), 'w', encoding='utf-8') as f:
        f.write('\n'.join(doc) + '\n')
    print('OK: src/dat_map_hw.txt + docs/analysis/hw_registers.md')

if __name__ == '__main__':
    main()
