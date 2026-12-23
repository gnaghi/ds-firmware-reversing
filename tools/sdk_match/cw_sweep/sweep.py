"""
mwccarm version sweep: compile one SDK source with every compiler found under
<mwcc>/<ver>/mwccarm.exe and compare the produced object with the target object
(relocated words masked). Used to identify the exact CodeWarrior for NINTENDO DS
service pack used for the firmware (engine "2.0.0.74").

Usage:
  python sweep.py --sdk D:/projets/programmation/DS/sdk/NitroSDK-3_2 \
                  --mwcc D:/projets/programmation/DS/sdk/mwccarm \
                  --src build/libraries/snd/ARM7/src/snd_global.c \
                  --target targets/snd_global_rom74.o \
                  [--proc arm7tdmi] [--extra "-O4 -opt speed"] [--only 1.2] [--dump]

Per version: number of identical / different functions and the -version banner.
Standard headers (stdio.h...) come from ./stubs (plain C; the MSL is not in the zip).
"""
import argparse, glob, os, struct, subprocess, sys, collections

# The SDK uses -opt space for ARM7 and -opt speed for ARM9 (commondefs.cctype.CW).
DEFAULT_FLAGS = ("-lang c -gccinc -thumb -nopic -nopid -interworking "
                 "-O4 -opt {opt} -inline on,noauto "
                 "-msgstyle std -w all -enc ascii -char signed "
                 "-stdinc -enum int -stdkeywords off")
DEFAULT_DEFS = "-DSDK_TS -DSDK_4M -DSDK_ARM7 -DSDK_CODE_THUMB -DSDK_CW -DSDK_FINALROM"


def elf_funcs(obj):
    """Return {name: (bytes, mask)} for every function of the executable sections."""
    if obj[:4] != b'\x7fELF':
        return {}
    e_shoff, = struct.unpack_from('<I', obj, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from('<HHH', obj, 0x2e)
    sh = [struct.unpack_from('<IIIIIIIIII', obj, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    symtab = next((s for s in sh if s[1] == 2), None)
    if not symtab:
        return {}
    strtab = sh[symtab[6]]

    def nm(o):
        e = obj.find(b'\0', strtab[4] + o)
        return obj[strtab[4] + o:e].decode('latin1')

    syms = []
    for j in range(symtab[5] // 16):
        st_name, st_value, st_size, st_info, _, st_shndx = struct.unpack_from('<IIIBBH', obj, symtab[4] + j * 16)
        syms.append((st_shndx, st_value, st_size, st_info & 0xf, nm(st_name)))
    relocs = collections.defaultdict(list)
    for s in sh:
        if s[1] == 9:
            for k in range(s[5] // 8):
                r_off, r_info = struct.unpack_from('<II', obj, s[4] + k * 8)
                relocs[s[7]].append((r_off, r_info & 0xff))
        elif s[1] == 4:
            for k in range(s[5] // 12):
                r_off, r_info, _ = struct.unpack_from('<III', obj, s[4] + k * 12)
                relocs[s[7]].append((r_off, r_info & 0xff))
    out = {}
    for shndx, s in enumerate(sh):
        if not (s[2] & 4) or s[1] == 8:
            continue
        sec = obj[s[4]:s[4] + s[5]]
        mask = bytearray(b'\xff' * len(sec))
        for r_off, rt in relocs[shndx]:
            n = 3 if rt in (1, 27, 28, 29) else 4
            for b in range(n):
                if r_off + b < len(sec):
                    mask[r_off + b] = 0
        fs = sorted([x for x in syms if x[0] == shndx and x[3] in (0, 2) and x[4] and x[4][0] not in '$.'],
                    key=lambda x: x[1])
        for i, (_, val, size, _, name) in enumerate(fs):
            val &= ~1
            if size:
                end = val + size
            else:
                nxt = [y[1] & ~1 for y in fs[i + 1:] if (y[1] & ~1) > val]
                end = nxt[0] if nxt else len(sec)
            if end > val:
                out[name] = (sec[val:end], bytes(mask[val:end]))
    return out


def masked_eq(a, b):
    if len(a[0]) != len(b[0]):
        return False
    return all((x & (p & q)) == (y & (p & q)) for x, y, p, q in zip(a[0], b[0], a[1], b[1]))


def win(p):
    return os.path.abspath(p).replace('/', '\\')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--sdk', required=True)
    ap.add_argument('--mwcc', required=True)
    ap.add_argument('--src', required=True)
    ap.add_argument('--target', required=True)
    ap.add_argument('--proc', default='arm7tdmi')
    ap.add_argument('--flags', default=None)
    ap.add_argument('--defs', default=DEFAULT_DEFS)
    ap.add_argument('--extra', default='')
    ap.add_argument('--only', default='', help='substring filtering the versions (e.g. 1.2)')
    ap.add_argument('--dump', action='store_true')
    a = ap.parse_args()

    if a.flags is None:
        a.flags = DEFAULT_FLAGS.format(opt='speed' if a.proc.startswith('arm9') else 'space')
    target = elf_funcs(open(a.target, 'rb').read())
    src = a.src if os.path.isabs(a.src) else os.path.join(a.sdk, a.src)
    here = os.path.dirname(os.path.abspath(__file__))
    stubs = os.path.join(here, 'stubs')
    compilers = sorted(glob.glob(os.path.join(a.mwcc, '**', 'mwccarm.exe'), recursive=True))
    if not compilers:
        sys.exit(f"no mwccarm.exe under {a.mwcc}")
    env = dict(os.environ, MWCIncludes=win(stubs))
    lic = os.path.join(a.mwcc, 'license.dat')
    if os.path.exists(lic):
        env.setdefault('LM_LICENSE_FILE', win(lic))

    for cc in compilers:
        ver = os.path.relpath(os.path.dirname(cc), a.mwcc).replace(os.sep, '/')
        if a.only and a.only not in ver:
            continue
        outdir = os.path.join(here, 'out', ver)
        os.makedirs(outdir, exist_ok=True)
        obj = os.path.join(outdir, os.path.basename(src)[:-2] + '.o')
        cmd = [cc, '-proc', a.proc] + a.flags.split() + a.defs.split() + a.extra.split() + \
              ['-I' + win(os.path.join(a.sdk, 'include')), '-I' + win(stubs), '-c', win(src), '-o', win(obj)]
        r = subprocess.run(cmd, capture_output=True, text=True, env=env)
        if r.returncode or not os.path.exists(obj):
            msg = (r.stdout + r.stderr).strip().splitlines()[:12]
            print(f"{ver:16s} ERROR:")
            for l in msg:
                print('    ' + l)
            continue
        got = elf_funcs(open(obj, 'rb').read())
        same = [n for n in target if n in got and masked_eq(target[n], got[n])]
        diff = [n for n in target if n in got and not masked_eq(target[n], got[n])]
        miss = [n for n in target if n not in got]
        banner = subprocess.run([cc, '-version'], capture_output=True, text=True, env=env).stdout
        banner = next((l.strip() for l in banner.splitlines() if 'build' in l.lower()), '')
        print(f"{ver:16s} {len(same):3d} identical / {len(diff):3d} different / {len(miss)} missing   {banner}")
        if diff:
            print("                 diff:", ' '.join(diff)[:200])
        if not a.dump:
            try:
                os.remove(obj)
            except OSError:
                pass


if __name__ == '__main__':
    main()
