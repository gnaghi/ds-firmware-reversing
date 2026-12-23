"""
Broad sweep: for every object of the <libdir>/*.thumb.a libraries of a NitroSDK (objects built
by Nintendo), find the matching .c source in build/libraries, compile it with every mwccarm of
the chosen series and count, per version, identical / different functions. Goal: tell the
CodeWarrior service packs apart.

Usage: python broad_sweep.py --sdk <NitroSDK-3_2> --mwcc <mwccarm> [--only 1.2] [--proc arm7tdmi]
       [--libdir lib/ARM7-TS/Rom] [--srcglob "build/libraries/*/ARM7/src/*.c,..."] [--defs ...]
"""
import argparse, glob, os, sys, collections, subprocess
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from sweep import elf_funcs, masked_eq, win, DEFAULT_FLAGS, DEFAULT_DEFS


def ar_members(data):
    off = 8
    while off + 60 <= len(data):
        hdr = data[off:off + 60]
        name = hdr[:16].decode('latin1').strip().rstrip('/')
        size = int(hdr[48:58])
        body = data[off + 60:off + 60 + size]
        off += 60 + size + (size & 1)
        if name and not name.startswith('/'):
            yield name, body


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--sdk', required=True)
    ap.add_argument('--mwcc', required=True)
    ap.add_argument('--only', default='1.2')
    ap.add_argument('--proc', default='arm7tdmi')
    ap.add_argument('--libdir', default='lib/ARM7-TS/Rom')
    ap.add_argument('--srcglob', default='build/libraries/*/ARM7/src/*.c,build/libraries/*/common/src/*.c')
    ap.add_argument('--defs', default=None, help='SDK defines (default: ARM7 or ARM9 according to --proc)')
    ap.add_argument('--extra', default='')
    a = ap.parse_args()
    here = os.path.dirname(os.path.abspath(__file__))
    stubs = os.path.join(here, 'stubs')
    flags = DEFAULT_FLAGS.format(opt='speed' if a.proc.startswith('arm9') else 'space')
    if a.defs is None:
        a.defs = DEFAULT_DEFS.replace('SDK_ARM7', 'SDK_ARM9') if a.proc.startswith('arm9') else DEFAULT_DEFS
    # sources by base name
    srcs = {}
    for g in a.srcglob.split(','):
        for f in glob.glob(os.path.join(a.sdk, g)):
            srcs.setdefault(os.path.basename(f)[:-2], f)
    compilers = [c for c in sorted(glob.glob(os.path.join(a.mwcc, '**', 'mwccarm.exe'), recursive=True))
                 if a.only in os.path.relpath(c, a.mwcc).replace(os.sep, '/')]
    env = dict(os.environ, MWCIncludes=win(stubs))
    lic = os.path.join(a.mwcc, 'license.dat')
    if os.path.exists(lic):
        env.setdefault('LM_LICENSE_FILE', win(lic))
    incs = ['-I' + win(os.path.join(a.sdk, 'include')), '-I' + win(stubs)]
    tally = {os.path.relpath(os.path.dirname(c), a.mwcc).replace(os.sep, '/'): collections.Counter() for c in compilers}
    per_file = []
    for lib in sorted(glob.glob(os.path.join(a.sdk, a.libdir, '*.thumb.a'))):
        for mname, obj in ar_members(open(lib, 'rb').read()):
            base = mname[:-2] if mname.endswith('.o') else mname
            if base not in srcs:
                continue
            target = elf_funcs(obj)
            if not target:
                continue
            row = [os.path.basename(lib) + ':' + base]
            for cc in compilers:
                ver = os.path.relpath(os.path.dirname(cc), a.mwcc).replace(os.sep, '/')
                out = os.path.join(here, 'out', ver, base + '.o')
                os.makedirs(os.path.dirname(out), exist_ok=True)
                cmd = [cc, '-proc', a.proc] + flags.split() + a.defs.split() + a.extra.split() + incs + ['-c', win(srcs[base]), '-o', win(out)]
                r = subprocess.run(cmd, capture_output=True, text=True, env=env)
                if r.returncode or not os.path.exists(out):
                    tally[ver]['error'] += 1
                    row.append('ERR')
                    continue
                got = elf_funcs(open(out, 'rb').read())
                same = sum(1 for n in target if n in got and masked_eq(target[n], got[n]))
                diff = sum(1 for n in target if n in got and not masked_eq(target[n], got[n]))
                tally[ver]['identical'] += same
                tally[ver]['different'] += diff
                row.append(f'{same}/{same + diff}')
                try:
                    os.remove(out)
                except OSError:
                    pass
            per_file.append(row)
    vers = list(tally)
    print('file'.ljust(34) + ''.join(v.rjust(12) for v in vers))
    for row in per_file:
        if len(set(row[1:])) > 1 or any(x == 'ERR' or (x != 'ERR' and x.split('/')[0] != x.split('/')[1]) for x in row[1:]):
            print(row[0].ljust(34) + ''.join(x.rjust(12) for x in row[1:]))
    print()
    for v in vers:
        print(f"{v:16s} {dict(tally[v])}")


if __name__ == '__main__':
    main()
