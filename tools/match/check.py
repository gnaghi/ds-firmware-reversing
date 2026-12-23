"""
Compile a C unit of src/match/<part>/user/ with mwccarm 1.2/base (SDK flags) and compare every
function of the object with the firmware bytes at its address (relocated words masked), with an
assembly diff on request.

Usage:
  python tools/match/check.py --part arm7boot src/match/arm7boot/user/boot_load.c [--keep] [--asm]
Target addresses come from tools/progress/ghidra_funcs_<part>.tsv (Ghidra name == C name).
Code [0:ghidra_size] and literal pool [ghidra_size:] are compared separately. A function is "OK"
when every non-relocated byte of both is identical.
"""
import argparse, os, subprocess, sys, re
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'sdk_match', 'cw_sweep'))
from sweep import elf_funcs, win  # noqa: E402

# Toolchain (CodeWarrior compilers, licence file): outside the repository.
SDKDIR = os.environ.get('NIOUFW_SDKDIR', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'sdk'))
MWCC = SDKDIR + '/mwccarm/1.2/base/mwccarm.exe'
OBJDUMP = os.environ.get('DEVKITARM', 'C:/devkitPro/devkitARM') + '/bin/arm-none-eabi-objdump'
# Headers: src/match is self-contained. Every SDK header used by a unit is copied (same relative path)
# under src/match/sdk_include by tools/match/vendor_headers.py; include roots named relative to the SDK
# tree (part roots, `nioufw-include:` directives) resolve there. NIOUFW_EXTERNAL_INCLUDES=1 uses the
# original SDK trees instead (to vendor new headers).
SDKDIR_EXT = SDKDIR
EXTERNAL = bool(os.environ.get('NIOUFW_EXTERNAL_INCLUDES'))
INCDIR = SDKDIR_EXT if EXTERNAL else os.path.join(ROOT, 'src', 'match', 'sdk_include')
STUBS = (os.path.join(ROOT, 'tools', 'sdk_match', 'cw_sweep', 'stubs') if EXTERNAL
         else os.path.join(INCDIR, 'stubs'))
PARTS = {  # part: (bin, base, proc, defines, sdk include)
# SDK_SMALL_BUILD: proven by OS_Init (ARM7 boot 2026-09-19, ARM9 boot 2026-09-23) which is byte-exact only with it (no OS_InitReset call).
    'arm7boot': ('arm7boot_rebased.bin', 0x037FA800, 'arm7tdmi', '-DSDK_TS -DSDK_4M -DSDK_ARM7 -DSDK_CODE_THUMB -DSDK_CW -DSDK_FINALROM -DSDK_SMALL_BUILD', INCDIR + '/NitroSDK-3_2/include'),
    'arm7gui':  ('arm7gui.bin', 0x02300200, 'arm7tdmi', '-DSDK_TS -DSDK_4M -DSDK_ARM7 -DSDK_CODE_THUMB -DSDK_CW -DSDK_FINALROM -DSDK_SMALL_BUILD', INCDIR + '/NitroSDK-3_2/include'),
    'arm9boot': ('arm9boot.bin', 0x02320000, 'arm946e', '-DSDK_TS -DSDK_4M -DSDK_ARM9 -DSDK_CODE_THUMB -DSDK_CW -DSDK_FINALROM -DNNS_FINALROM -DSDK_SMALL_BUILD', INCDIR + '/NitroSDK-3_0-060125/NitroSDK/include'),
    'arm9gui':  ('arm9gui.bin', 0x02358B20, 'arm946e', '-DSDK_TS -DSDK_4M -DSDK_ARM9 -DSDK_CODE_THUMB -DSDK_CW -DSDK_FINALROM -DNNS_FINALROM -DSDK_SMALL_BUILD', INCDIR + '/NitroSDK-3_0-060125/NitroSDK/include'),
}
DUMP = os.environ.get('DS_DUMP_DIR', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'dump', 'dumped')) + '/'


def flags(part, thumb=True):
    _, _, proc, defs, _ = PARTS[part]
    opt = 'speed' if proc.startswith('arm9') else 'space'
    return (f'-proc {proc} -lang c -gccinc {"-thumb" if thumb else "-nothumb"} -nopic -nopid -interworking '
            f'-O4 -opt {opt} -inline on,noauto -msgstyle std -w all -enc ascii -char signed '
            f'-stdinc -enum int -stdkeywords off {defs}').split()


def compile_unit(part, src, out, extra=(), thumb=True):
    env = dict(os.environ, MWCIncludes=win(STUBS), LM_LICENSE_FILE=win(SDKDIR + '/mwccarm/license.dat'))
    # unit dir, then the part's private SDK headers (src/match/<part>/sdk/include[/wl]), then the SDK
    priv = os.path.join(ROOT, 'src', 'match', part, 'sdk', 'include')
    # A unit may ask for other SDK headers first with a directive in its first lines:
    #   /* nioufw-include: NITRO SDK v2.0RC3/include */   (path relative to the SDK tree, one per line)
    head = open(src, encoding='utf-8', errors='replace').read(2000)
    #   /* nioufw-include-local: ../include_nns */          (path relative to the unit, searched first)
    unit_inc = ['-I' + win(os.path.normpath(os.path.join(os.path.dirname(src), m.strip())))
                for m in re.findall(r'nioufw-include-local:\s*([^*\n]+)', head)]
    unit_inc += ['-I' + win(os.path.join(INCDIR, m.strip())) for m in re.findall(r'nioufw-include:\s*([^*\n]+)', head)]
    inc =['-I' + win(os.path.dirname(src))] + unit_inc + ['-I' + win(priv), '-I' + win(os.path.join(priv, 'wl')),
           '-I' + win(PARTS[part][4]), '-I' + win(STUBS)]
    # ... and another target processor (runtime objects built for ARMv5 but linked in an ARM7 part):
    #   /* nioufw-proc: arm946e */
    proc = re.findall(r'nioufw-proc:\s*([A-Za-z0-9_]+)', head)
    unit_proc = ['-proc', proc[0]] if proc else []
    # ... and another compiler (a library built with an older CodeWarrior), path under SDKDIR/mwccarm:
    #   /* nioufw-cc: 2004/b56 */
    cc = re.findall(r'nioufw-cc:\s*([A-Za-z0-9_./]+)', head)
    mwcc = SDKDIR + '/mwccarm/' + cc[0] + '/mwccarm.exe' if cc else MWCC
    # ... and ARM code instead of Thumb (same as --arm):
    #   /* nioufw-arm */
    if re.search(r'nioufw-arm\b', head):
        thumb = False
    if os.environ.get('NIOUFW_CC'):
        mwcc = SDKDIR + '/mwccarm/' + os.environ['NIOUFW_CC'] + '/mwccarm.exe'
    # ... and extra compiler options for the unit, after the part flags (the firmware's own code of the
    # ARM9 boot is built with -opt space while the ARM9 SDK libraries use -opt speed):
    #   /* nioufw-flags: -opt space */
    unit_flags = [o for m in re.findall(r'nioufw-flags:\s*([^*\n]+)', head) for o in m.split()]
    # experiments: extra options from the environment (NIOUFW_FLAGS="-opt level=2")
    extra = list(extra) + unit_flags + os.environ.get('NIOUFW_FLAGS', '').split()
    cmd = [win(mwcc)] + flags(part, thumb) + unit_proc + extra + inc + ['-c', win(src), '-o', win(out)]
    r = subprocess.run(cmd, capture_output=True, text=True, env=env)
    return r.returncode == 0 and os.path.exists(out), (r.stdout + r.stderr)


def mask_blx(b, m, mode):
    """ARM mode: a relocated `bl` (top byte 0xEB, offset masked) may have been turned into `blx` by the
    linker when the target is Thumb (top byte 0xFA/0xFB): mask the whole word so the call is not
    counted as a difference."""
    if mode != 'arm':
        return m
    m = bytearray(m)
    for i in range(0, len(b) - 3, 4):
        if b[i + 3] == 0xEB and m[i] == 0 and m[i + 1] == 0 and m[i + 2] == 0:
            m[i + 3] = 0
    return bytes(m)


def firmware_addrs(part):
    m = {}
    for l in open(os.path.join(ROOT, 'tools', 'progress', f'ghidra_funcs_{part}.tsv'), encoding='utf-8', errors='replace'):
        c = l.rstrip('\n').split('\t')
        if len(c) >= 4:
            if len(c) >= 5 and c[4] == 'thunk':     # veneers carry their target's name: never map to them
                continue
            m[c[1]] = (int(c[0], 16), int(c[2]), c[3])
    return m


def disasm_obj(obj, name):
    r = subprocess.run([OBJDUMP, '-d', '--no-show-raw-insn', obj], capture_output=True, text=True)
    out, on = [], False
    for l in r.stdout.splitlines():
        if re.match(r'^[0-9a-f]+ <(.+)>:$', l):
            on = l.endswith(f'<{name}>:')
            continue
        if on and re.match(r'^\s*[0-9a-f]+:', l):
            out.append(re.sub(r'^\s*[0-9a-f]+:\s*', '', l).strip())
    return out


def disasm_fw(part, addr, size, thumb):
    binf, base, proc, _, _ = PARTS[part]
    arch = 'armv4t' if proc.startswith('arm7') else 'armv5te'
    cmd = [OBJDUMP, '-D', '-b', 'binary', '-m', arch, '--no-show-raw-insn', f'--adjust-vma=0x{base:x}',
           f'--start-address=0x{addr:x}', f'--stop-address=0x{addr + size:x}'] + (['-M', 'force-thumb'] if thumb else []) + [DUMP + binf]
    r = subprocess.run(cmd, capture_output=True, text=True)
    return [re.sub(r'^\s*[0-9a-f]+:\s*', '', l).strip() for l in r.stdout.splitlines() if re.match(r'^\s*[0-9a-f]+:', l)]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True, choices=PARTS)
    ap.add_argument('src')
    ap.add_argument('--asm', action='store_true', help='show the assembly diff of non-matching functions')
    ap.add_argument('--keep', action='store_true')
    ap.add_argument('--arm', action='store_true', help='unit compiled as ARM (-nothumb)')
    a = ap.parse_args()
    src = os.path.abspath(a.src)
    obj = src[:-2] + '.o'
    ok, log = compile_unit(a.part, src, obj, thumb=not a.arm)
    if not ok:
        print(log); sys.exit(1)
    if log.strip():
        print(log.strip())
    fw = open(DUMP + PARTS[a.part][0], 'rb').read()
    base = PARTS[a.part][1]
    addrs = firmware_addrs(a.part)
    funcs = elf_funcs(open(obj, 'rb').read())
    allok = True
    import difflib
    for name, (b, m) in funcs.items():
        if name not in addrs:
            print(f'{name:36s} ?? no firmware address (different Ghidra name?)'); allok = False; continue
        addr, gsize, mode = addrs[name]
        m = mask_blx(b, m, mode)
        tgt = fw[addr - base: addr - base + len(b)]
        # Ghidra's size excludes the literal pool: compare code [0:gsize] and pool [gsize:] separately.
        code_n = min(gsize, len(b))
        cdiff = sum(1 for x, y, mm in zip(b[:code_n], tgt[:code_n], m[:code_n]) if (x & mm) != (y & mm))
        pdiff = sum(1 for x, y, mm in zip(b[code_n:], tgt[code_n:], m[code_n:]) if (x & mm) != (y & mm))
        # Ghidra sometimes absorbs the literal pool (or padding) into the function body: a shorter
        # object is accepted when every compared byte is identical and the missing tail is < 8 bytes.
        szok = len(b) >= gsize or (gsize - len(b) < 8 and cdiff == 0)
        status = 'OK ' if cdiff == 0 and pdiff == 0 and szok else 'DIFF'
        allok &= status == 'OK '
        print(f'{status} {name:36s} @{addr:08x} code {gsize:4d} B (diff {cdiff})  pool {len(b) - code_n:3d} B (diff {pdiff})'
              + ('' if len(b) >= gsize else f'  (object {len(b)} B, Ghidra body {gsize} B)'))
        if status != 'OK ' and a.asm:
            if cdiff or not szok:
                left = disasm_obj(obj, name); right = disasm_fw(a.part, addr, gsize, mode == 'thumb')
                for l in difflib.unified_diff(right, left, 'firmware', 'compiled', lineterm='', n=2):
                    print('    ' + l)
            if pdiff:
                print('    firmware pool : ' + ' '.join(f'{int.from_bytes(tgt[i:i+4], "little"):08x}' for i in range(code_n, len(tgt), 4)))
                print('    compiled pool : ' + ' '.join(f'{int.from_bytes(b[i:i+4], "little"):08x}' + ('*' if m[i] != 0xff else '') for i in range(code_n, len(b), 4)) + '   (* = relocated, masked)')
    if not a.keep:
        try: os.remove(obj)
        except OSError: pass
    sys.exit(0 if allok else 2)


if __name__ == '__main__':
    main()
