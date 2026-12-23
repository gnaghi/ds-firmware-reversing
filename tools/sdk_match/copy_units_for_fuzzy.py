"""
Copy into src/match/<part>/sdk/<lib>/ the SDK source units of the functions proposed by
tools/match/fuzzy_id.py (rename and hint tiers), so that tools/match/sdk_pass.py can try to
recompile them. Uses the archive/member/source lookup of copy_sources.py. Hand-adapted files
("nioufw:" note) are never overwritten.

Usage: python tools/sdk_match/copy_units_for_fuzzy.py --fuzzy-dir <dir with fuzzy_<part>.tsv>
"""
import argparse, os, shutil, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import copy_sources as cs  # noqa: E402


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--fuzzy-dir', required=True)
    ap.add_argument('--parts', default='arm9boot,arm7gui,arm7boot,arm9gui')
    a = ap.parse_args()
    for part in a.parts.split(','):
        path = os.path.join(a.fuzzy_dir, f'fuzzy_{part}.tsv')
        if not os.path.exists(path):
            continue
        proc = 'ARM9' if part.startswith('arm9') else 'ARM7'
        copied, missing, kept = set(), collections.Counter(), 0
        for l in open(path, encoding='utf-8'):
            c = l.rstrip('\n').split('\t')
            if len(c) < 8:
                continue
            name, lib = c[3], c[6]
            top = lib.split('/')[0]
            sdk_key = 'WL' if 'NitroWireless' in lib else top
            member = cs.member_of(lib, name)
            src = cs.find_source(sdk_key, member, proc) if member else None
            if not src:
                missing[lib.split('/')[-1]] += 1
                continue
            libname = os.path.basename(lib).replace('.thumb', '').replace('.a', '')
            dst_rel = f'src/match/{part}/sdk/{libname}/{os.path.basename(src)}'
            if dst_rel in copied:
                continue
            copied.add(dst_rel)
            dst = os.path.join(cs.ROOT, dst_rel)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            if os.path.exists(dst) and 'nioufw:' in open(dst, encoding='utf-8', errors='replace').read(400):
                kept += 1
                continue
            shutil.copyfile(os.path.join(cs.SDK, src), dst)
        print(f'{part}: {len(copied)} units ({kept} kept), no source for {dict(missing)}')


if __name__ == '__main__':
    main()
