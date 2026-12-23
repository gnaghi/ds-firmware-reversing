#!/usr/bin/env python3
# annotate_dats.py -- Annotates the DAT_ of the reference decompilations with the
# name of the pointed register (map from gen_hw_regmap.py). Idempotent, in place.
#
#   DAT_037fda5c  ->  DAT_037fda5c/*REG_IME*/
#
# Only touches pool constants pointing to a KNOWN register
# (in-scope HW/WiFi/settings); leaves work RAM unchanged.

import os, re, struct, importlib.util

HERE = os.path.dirname(__file__)
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
DUMP = os.environ.get('DS_DUMP_DIR', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'dump', 'dumped'))

# Reuses the gen_hw_regmap tables without re-running it.
spec = importlib.util.spec_from_file_location('ghr', os.path.join(HERE, 'gen_hw_regmap.py'))
ghr = importlib.util.module_from_spec(spec); spec.loader.exec_module(ghr)
CORE, WIFI, SHARED = ghr.build_core_io(), ghr.build_wifi(), ghr.build_shared()

# (binary, base, cpu, [decomp files])
TARGETS = [
    ('arm9boot.bin',         0x02320000, 'ARM9', ['src/legacy/arm9/source/arm9boot_decomp.c']),
    ('arm7boot_rebased.bin', 0x037FA800, 'ARM7',
        [f'src/arm7/boot/sdk/{f}' for f in os.listdir(os.path.join(ROOT, 'src/arm7/boot/sdk'))] +
        [f'src/arm7/boot/user/{f}' for f in os.listdir(os.path.join(ROOT, 'src/arm7/boot/user'))]),
    ('arm7gui.bin',          0x02300200, 'ARM7', ['src/legacy/arm7gui/arm7gui_decomp.c']),
]

def main():
    for binname, base, cpu, files in TARGETS:
        b = open(os.path.join(DUMP, binname), 'rb').read()
        for rel in files:
            if not rel.endswith('.c'):
                continue
            path = os.path.join(ROOT, rel)
            code = open(path, encoding='utf-8', errors='replace').read()
            done = 0
            for dat in sorted(set(re.findall(r'DAT_([0-9a-f]{8})', code))):
                # Already annotated?
                if f'DAT_{dat}/*' in code:
                    continue
                off = int(dat, 16) - base
                if off < 0 or off + 4 > len(b):
                    continue
                v = struct.unpack_from('<I', b, off)[0]
                if not ghr.in_hw_range(v):
                    continue
                nm, known = ghr.classify(v, cpu, CORE, WIFI, SHARED)
                if not known:
                    continue
                code = code.replace(f'DAT_{dat}', f'DAT_{dat}/*{nm}*/', 1)
                done += 1
            if done:
                open(path, 'w', encoding='utf-8').write(code)
            print(f'{rel}: +{done}')

if __name__ == '__main__':
    main()
