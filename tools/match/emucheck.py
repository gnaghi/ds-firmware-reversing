"""
Behavioural check of a reconstructed function against the firmware by emulation (Unicorn).

The unit is compiled; the code of FUNC is extracted and its relocations are resolved from the
firmware function itself: the k-th call (BL/BLX) of the compiled code gets the target of the k-th call
of the firmware code, and the k-th literal-pool word gets the k-th firmware pool word (both pools are
checked to have the same non-relocated words). The ARM9 memory is built from the firmware parts
(ARM9 boot at 0x02320000, ARM9 GUI at 0x02358B20, GUI data at 0x023A4760, BSS zeroed). For every
trial the firmware function and the compiled copy run from the same initial state with the same
arguments; the return registers r0/r1 and every byte of memory outside the stack must be identical.

Usage (repository root):
  python tools/match/emucheck.py --part arm9gui UNIT.c FUNC [--args SPEC] [--trials 50] [--ret none|r0|r0r1]
         [--rand ADDR:SIZE ...] [--seed N] [--steps N]
SPEC: comma list, one item per argument (r0, r1, ... then stack):
  int:LO:HI     random integer in [LO, HI]
  val:X         fixed value
  buf:N         pointer to N random bytes (scratch area)
  zbuf:N        pointer to N zero bytes
  words:N       pointer to N random 32-bit words (same as buf:4N)
  sbuf:N:OFF=LO~HI[/OFF@W=LO~HI...]  random N bytes with some fields (W bytes, default 4) in a range
--pre ADDR...   firmware functions (no arguments) run before the test in both runs (initialisation)
--via ADDR      run this firmware caller (with --args) instead; FUNC is redirected to the compiled copy
                in the second run by a veneer written over its entry
--stub ADDR:VAL a firmware (Thumb) function replaced by `return VAL` in both runs (hardware waits)
--set ADDR:HEX  bytes written before each trial (before the --pre functions; --rand/--rint after them)
--rint ADDR:LO~HI[@W]  random integer in [LO, HI] written (W bytes) before each trial
--rand ADDR:SIZE fills a global memory range with random bytes before each trial (both runs see the
same bytes). Calls of the function go to the real firmware callees.
"""
import argparse, os, random, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import check
from unicorn import Uc, UcError, UC_ARCH_ARM, UC_MODE_THUMB, UC_HOOK_CODE
from unicorn.arm_const import *
import capstone

RAM = (0x02000000, 0x00800000)          # main memory + DTCM area (0x027E0000) + mirrors used here
REGIONS = [RAM, (0x01FF8000, 0x8000), (0x04000000, 0x01000000), (0x05000000, 0x03000000),
           (0x08000000, 0x03000000), (0xFFFF0000, 0x10000), (0x00000000, 0x10000),
           (0x03000000, 0x01000000), (0x02800000, 0x00800000)]
SCRATCH = 0x02500000                     # argument buffers
CODE = 0x02480000                        # compiled copy (within BL range of both parts)
STACK_TOP = 0x02700000
STACK_LOW = STACK_TOP - 0x10000
AUTOLOAD = 0x0232C798                    # do_autoload of the ARM9 boot crt0 (ARM code)
MAGIC = 0x02600000                       # return address (a halt loop is never executed: emu stops)
PARTS9 = [('arm9boot.bin', 0x02320000), ('arm9gui.bin', 0x02358B20), ('gui_data.bin', 0x023A4760)]
R_ARM_ABS32, R_ARM_THM_CALL = 2, 10


def elf_func_relocs(obj, name):
    """(code bytes, [(offset, type)]) of one function of a relocatable object."""
    e_shoff, = struct.unpack_from('<I', obj, 0x20)
    e_shentsize, e_shnum, _ = struct.unpack_from('<HHH', obj, 0x2e)
    sh = [struct.unpack_from('<IIIIIIIIII', obj, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    symtab = next(s for s in sh if s[1] == 2)
    strtab = sh[symtab[6]]
    syms = []
    for j in range(symtab[5] // 16):
        st_name, val, size, info, _, shndx = struct.unpack_from('<IIIBBH', obj, symtab[4] + j * 16)
        e = obj.find(b'\0', strtab[4] + st_name)
        syms.append((obj[strtab[4] + st_name:e].decode('latin1'), val & ~1, size, shndx))
    for sname, val, size, shndx in syms:
        if sname != name or shndx == 0 or shndx >= len(sh):
            continue
        sec = sh[shndx]
        data = obj[sec[4]:sec[4] + sec[5]]
        if not size:
            nxt = sorted(v for n, v, s, x in syms if x == shndx and v > val and n and n[0] not in '$.')
            size = (nxt[0] if nxt else len(data)) - val
        rel = []
        for s in sh:
            if s[1] in (9, 4) and s[7] == shndx:
                ent = 8 if s[1] == 9 else 12
                for k in range(s[5] // ent):
                    off, info = struct.unpack_from('<II', obj, s[4] + k * ent)
                    if val <= off < val + size:
                        rel.append((off - val, info & 0xff))
        return data[val:val + size], sorted(rel)
    raise SystemExit(f'{name}: not in the object')


def thumb_insns(code, base):
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB)
    md.skipdata = True
    return list(md.disasm(code, base))


def analyze(code, base, limit):
    """(calls, pool word offsets) of Thumb code with literal pools anywhere in it: the pool words are
    the targets of `ldr rX, [pc, #imm]`, the rest is decoded instruction by instruction."""
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB)
    pool = set()
    for _ in range(2):                          # second pass: decode without the pool words found
        calls, off = [], 0
        while off < limit:
            if off in pool:
                off += 4
                continue
            ins = next(md.disasm(code[off:off + 4], base + off, 1), None)
            if ins is None:
                off += 2
                continue
            if ins.mnemonic == 'ldr' and '[pc' in ins.op_str:
                imm = int(ins.op_str.split('#')[-1].rstrip(']'), 0) if '#' in ins.op_str else 0
                t = ((ins.address + 4) & ~3) + imm - base
                if 0 <= t <= len(code) - 4:
                    pool.add(t)
            if ins.mnemonic in ('bl', 'blx') and ins.size == 4:
                calls.append((off, ins.mnemonic, int(ins.op_str.lstrip('#'), 0)))
            off += ins.size
    return calls, sorted(pool)


def enc_bl(src, dst, blx):
    off = dst - (src + 4)
    if blx:
        off = (dst & ~3) - ((src + 4) & ~3)
    off >>= 1
    hi = 0xF000 | ((off >> 11) & 0x7FF)
    lo = (0xE800 if blx else 0xF800) | (off & 0x7FF)
    return struct.pack('<HH', hi, lo)


def build_copy(part, unit, func):
    obj = os.path.join(HERE, '_emucheck.o')
    ok, log = check.compile_unit(part, os.path.abspath(unit), obj)
    if not ok:
        raise SystemExit(log)
    code, rel = elf_func_relocs(open(obj, 'rb').read(), func)
    addr, gsize, mode = check.firmware_addrs(part)[func]
    fw = load_image()
    fwcode = fw_read(fw, addr, max(gsize, len(code)) + 512)
    code = bytearray(code)
    ours_c, ours_p = analyze(bytes(code), CODE, len(code))
    fw_len = max(gsize, len(code))            # Ghidra may stop at a pool in the middle of the code
    for _ in range(4):                          # Ghidra's size may stop before the last pool
        _, fp = analyze(fwcode, addr, fw_len)
        if not fp or fp[-1] + 4 <= fw_len:
            break
        fw_len = fp[-1] + 4
    fw_c, fw_p = analyze(fwcode, addr, fw_len)
    if len(ours_c) != len(fw_c):
        raise SystemExit(f'{func}: {len(ours_c)} calls compiled, {len(fw_c)} in the firmware')
    if len(ours_p) != len(fw_p):
        raise SystemExit(f'{func}: {len(ours_p)} pool words compiled, {len(fw_p)} in the firmware')
    for (o, _, _), (_, mn, tgt) in zip(ours_c, fw_c):
        code[o:o + 4] = enc_bl(CODE + o, tgt, mn == 'blx')
    relocated = {ro for ro, rt in rel if rt == R_ARM_ABS32}
    for o, fo in zip(ours_p, fw_p):
        fwword = struct.unpack_from('<I', fwcode, fo)[0]
        ourword = struct.unpack_from('<I', code, o)[0]
        if o in relocated:
            code[o:o + 4] = struct.pack('<I', fwword)
        elif ourword != fwword:
            raise SystemExit(f'{func}: pool word at +{o} differs ({ourword:08x} / {fwword:08x})')
    others = [(o, t) for o, t in rel if t not in (R_ARM_ABS32, R_ARM_THM_CALL)]
    if {o for o, t in rel if t == R_ARM_THM_CALL} != {o for o, _, _ in ours_c}:
        raise SystemExit(f'{func}: decoded calls do not match the call relocations')
    if others:
        raise SystemExit(f'{func}: unhandled relocations {others}')
    os.remove(obj)
    return addr, bytes(code)


_IMAGE = None
TRACE = None                             # debugging: a collections.deque receiving (block, lr)


def load_image():
    global _IMAGE
    if _IMAGE is None:
        img = bytearray(RAM[1])
        for f, base in PARTS9:
            data = open(check.DUMP + f, 'rb').read()
            img[base - RAM[0]:base - RAM[0] + len(data)] = data
        _IMAGE = img
    return _IMAGE


def fw_read(img, addr, n):
    return bytes(img[addr - RAM[0]:addr - RAM[0] + n])


def swi_sites():
    """Addresses of the Thumb `swi` instructions (0xDFnn) of the loaded ARM9 parts."""
    img = load_image()
    out = {}
    for f, base in PARTS9[:2]:
        n = len(open(check.DUMP + f, 'rb').read())
        off = base - RAM[0]
        for i in range(off, off + n - 1, 2):
            if img[i + 1] == 0xDF:
                out[RAM[0] + i] = img[i]
    return out


def bios(uc, num):
    """High-level emulation of the BIOS calls used by the firmware code."""
    r = [uc.reg_read(x) for x in (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3)]
    if num in (0x03, 0x04, 0x05, 0x06):         # WaitByLoop, IntrWait, VBlankIntrWait, Halt
        return True
    if num == 0x09:                             # Div
        n, d = r[0] - (1 << 32) * (r[0] >> 31), r[1] - (1 << 32) * (r[1] >> 31)
        if d == 0:
            return False
        q = abs(n) // abs(d) * (1 if (n < 0) == (d < 0) else -1)
        uc.reg_write(UC_ARM_REG_R0, q & 0xFFFFFFFF)
        uc.reg_write(UC_ARM_REG_R1, (n - q * d) & 0xFFFFFFFF)
        uc.reg_write(UC_ARM_REG_R3, abs(q) & 0xFFFFFFFF)
        return True
    if num == 0x0D:                             # Sqrt
        import math
        uc.reg_write(UC_ARM_REG_R0, math.isqrt(r[0]))
        return True
    if num in (0x0B, 0x0C):                     # CpuSet, CpuFastSet
        src, dst, ctl = r[0], r[1], r[2]
        count = ctl & 0x1FFFFF
        width = 4 if (num == 0x0C or ctl & (1 << 26)) else 2
        if num == 0x0C:
            count = (count + 7) & ~7
        fill = ctl & (1 << 24)
        if fill:
            v = bytes(uc.mem_read(src, width))
            uc.mem_write(dst, v * count)
        else:
            uc.mem_write(dst, bytes(uc.mem_read(src, width * count)))
        return True
    return False


DMA_REGS = [(0x040000B0 + 12 * ch) for ch in range(4)]       # SAD, DAD, CNT per channel


def dma_write(uc, access, addr, size, value, data):
    """Immediate DMA: performed when the control word is written with the enable bit."""
    for base in DMA_REGS:
        if addr == base + 8 and size == 4 and value & 0x80000000:
            src = struct.unpack('<I', bytes(uc.mem_read(base, 4)))[0]
            dst = struct.unpack('<I', bytes(uc.mem_read(base + 4, 4)))[0]
            count = value & 0x1FFFFF or 0x200000
            width = 4 if value & (1 << 26) else 2
            sstep = {0: width, 1: -width, 2: 0, 3: width}[(value >> 23) & 3]
            dstep = {0: width, 1: -width, 2: 0, 3: width}[(value >> 21) & 3]
            if (value >> 27) & 7:
                return                          # timed transfers are not emulated
            for i in range(count):
                uc.mem_write(dst + i * dstep, bytes(uc.mem_read(src + i * sstep, width)))
            data.add(base + 8)


def dma_read(uc, access, addr, size, value, data):
    if addr in data:                            # the transfer is over: enable bit cleared
        v = struct.unpack('<I', bytes(uc.mem_read(addr, 4)))[0] & 0x7FFFFFFF
        uc.mem_write(addr, struct.pack('<I', v))
        data.discard(addr)


def veneer(addr, target):
    """Thumb code at addr that jumps to the Thumb function target, registers untouched."""
    arm = struct.pack('<I', 0xE51FF004) + struct.pack('<I', target | 1)     # ldr pc, [pc, #-4]; .word
    if addr % 4 == 0:
        return bytes.fromhex('7847c046') + arm                       # bx pc; nop
    return bytes.fromhex('c0467847c046') + arm                       # nop; bx pc; pad (ARM code at addr + 6)


def run(entry, args, setup, steps, pre=(), count_at=None):
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    hits = [0]
    if TRACE is not None:
        from unicorn import UC_HOOK_BLOCK
        uc.hook_add(UC_HOOK_BLOCK, lambda u, ad, sz, d: TRACE.append((ad, u.reg_read(UC_ARM_REG_LR))))
    if count_at is not None:
        uc.hook_add(UC_HOOK_CODE, lambda u, a, sz, d: hits.__setitem__(0, hits[0] + 1), begin=count_at, end=count_at)
    for base, size in REGIONS:
        uc.mem_map(base, size)
    uc.mem_write(RAM[0], bytes(load_image()))
    regs = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3]
    sp = STACK_TOP - 0x100
    # crt0 autoload (ARM): copies the ITCM/DTCM sections of the ARM9 boot to their run addresses
    uc.reg_write(UC_ARM_REG_SP, sp)
    uc.reg_write(UC_ARM_REG_LR, MAGIC | 1)
    try:
        uc.emu_start(AUTOLOAD, MAGIC, count=steps)
    except UcError as e:
        return 'autoload fault ' + str(e), 0, 0, b'', b'', 0
    for addr, data, *when in setup:
        if when:
            continue
        uc.mem_write(addr, data)
    from unicorn import UC_HOOK_MEM_WRITE, UC_HOOK_MEM_READ
    done = set()
    uc.hook_add(UC_HOOK_MEM_WRITE, dma_write, done, begin=0x040000B0, end=0x040000DF)
    uc.hook_add(UC_HOOK_MEM_READ, dma_read, done, begin=0x040000B0, end=0x040000DF)

    def on_swi(u, addr, size, sites):
        if not bios(u, sites[addr]):
            u.emu_stop()
            fault[0] = f'unemulated swi {sites[addr]:#x} at {addr:#x}'
            return
        u.reg_write(UC_ARM_REG_PC, (addr + 2) | 1)
    fault = [None]
    sites = swi_sites()
    for sa in sites:
        uc.hook_add(UC_HOOK_CODE, on_swi, sites, begin=sa, end=sa)
    for p in pre:
        uc.reg_write(UC_ARM_REG_SP, sp)
        uc.reg_write(UC_ARM_REG_LR, MAGIC | 1)
        try:
            uc.emu_start(p | 1, MAGIC, count=steps)
        except UcError as e:
            return 'pre-fault ' + str(e), 0, 0, b'', b'', 0
        if (uc.reg_read(UC_ARM_REG_PC) & ~1) != MAGIC:
            return 'pre-function did not return', 0, 0, b'', b'', 0
    for addr, data, *when in setup:
        if when:
            uc.mem_write(addr, data)
    for i, v in enumerate(args):
        if i < 4:
            uc.reg_write(regs[i], v & 0xFFFFFFFF)
        else:
            uc.mem_write(sp + 4 * (i - 4), struct.pack('<I', v & 0xFFFFFFFF))
    uc.reg_write(UC_ARM_REG_SP, sp)
    uc.reg_write(UC_ARM_REG_LR, MAGIC | 1)
    err = None
    try:
        uc.emu_start(entry | 1, MAGIC, count=steps)
    except UcError as e:
        err = f'{e} at pc {uc.reg_read(UC_ARM_REG_PC):#x}'
    pc = uc.reg_read(UC_ARM_REG_PC)
    status = 'ret' if (pc & ~1) == MAGIC else ('fault ' + err if err else (fault[0] or 'steps'))
    mem = bytearray(uc.mem_read(RAM[0], RAM[1]))
    mem[STACK_LOW - RAM[0]:STACK_TOP - RAM[0]] = bytes(STACK_TOP - STACK_LOW)
    extra = b''.join(bytes(uc.mem_read(b, s)) for b, s in REGIONS[1:] if b not in (0x05000000, 0x08000000))
    extra += bytes(uc.mem_read(0x05000000, 0x02800000))
    return status, uc.reg_read(UC_ARM_REG_R0), uc.reg_read(UC_ARM_REG_R1), mem, extra, hits[0]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--part', required=True)
    ap.add_argument('unit')
    ap.add_argument('func')
    ap.add_argument('--args', default='')
    ap.add_argument('--trials', type=int, default=50)
    ap.add_argument('--rand', nargs='*', default=[])
    ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--steps', type=int, default=5000000)
    ap.add_argument('--pre', nargs='*', default=[], help='firmware functions run first (no arguments)')
    ap.add_argument('--via', help='firmware caller run instead of FUNC; in the second run FUNC is redirected to the copy')
    ap.add_argument('--rint', nargs='*', default=[], help='ADDR:LO~HI[@W] random integer (W bytes, default 4) written before each trial')
    ap.add_argument('--stub', nargs='*', default=[], help='ADDR:VAL firmware function replaced by "return VAL" (both runs)')
    ap.add_argument('--set', nargs='*', default=[], help='ADDR:HEXBYTES written before each trial')
    ap.add_argument('--ret', choices=('none', 'r0', 'r0r1'), default='r0', help='return registers compared (none for void functions)')
    a = ap.parse_args()
    addr, copy = build_copy(a.part, a.unit, a.func)
    rng = random.Random(a.seed)
    stats = {'same': 0, 'diff': 0}
    entered = 0
    returned = 0
    for trial in range(a.trials):
        args, setup, scratch = [], [], SCRATCH
        for item in [x for x in a.args.split(',') if x]:
            k, *p = item.split(':')
            if k == 'int':
                args.append(rng.randint(int(p[0], 0), int(p[1], 0)))
            elif k == 'val':
                args.append(int(p[0], 0))
            elif k == 'sbuf':
                n = int(p[0], 0)
                data = bytearray(rng.getrandbits(8) for _ in range(n))
                for fld in (p[1].split('/') if len(p) > 1 else []):
                    off, rngs = fld.split('=')
                    lo, hi = (int(x, 0) for x in rngs.split('~'))
                    w = 4
                    if '@' in off:
                        off, w = off.split('@'); w = int(w)
                    data[int(off, 0):int(off, 0) + w] = (rng.randint(lo, hi) & ((1 << 8 * w) - 1)).to_bytes(w, 'little')
                setup.append((scratch, bytes(data)))
                args.append(scratch)
                scratch += (n + 0x3F) & ~0x1F
            elif k in ('buf', 'zbuf', 'words'):
                n = int(p[0], 0) * (4 if k == 'words' else 1)
                data = bytes(n) if k == 'zbuf' else bytes(rng.getrandbits(8) for _ in range(n))
                setup.append((scratch, data))
                args.append(scratch)
                scratch += (n + 0x3F) & ~0x1F
            else:
                raise SystemExit('bad arg spec ' + item)
        for r in a.rand:
            ra, rs = (int(x, 0) for x in r.split(':'))
            setup.append((ra, bytes(rng.getrandbits(8) for _ in range(rs)), 'after'))
        for ri in a.rint:
            ra, rr = ri.split(':')
            w = 4
            if '@' in rr:
                rr, w = rr.split('@'); w = int(w)
            lo, hi = (int(x, 0) for x in rr.split('~'))
            setup.append((int(ra, 0), (rng.randint(lo, hi) & ((1 << 8 * w) - 1)).to_bytes(w, 'little'), 'after'))
        for st in a.stub:
            sa, sv = (int(x, 0) for x in st.split(':'))
            setup.append((sa & ~1, bytes([sv & 0xFF, 0x20]) + bytes.fromhex('7047')))   # movs r0, #VAL; bx lr
        for st in a.set:
            sa, sb = st.split(':')
            setup.append((int(sa, 0), bytes.fromhex(sb)))
        pre = [int(x, 0) for x in a.pre]
        setup_ours = setup + [(CODE, copy)]
        if a.via:
            via = int(a.via, 0)
            r1 = run(via, args, setup_ours, a.steps, pre)
            r2 = run(via, args, setup_ours + [(addr, veneer(addr, CODE))], a.steps, pre, CODE)
            if r2[3]:                                   # the veneer bytes are not a difference
                n = len(veneer(addr, CODE))
                r2[3][addr - RAM[0]:addr - RAM[0] + n] = r1[3][addr - RAM[0]:addr - RAM[0] + n]
        else:
            r1 = run(addr, args, setup_ours, a.steps, pre)
            r2 = run(CODE, args, setup_ours, a.steps, pre, CODE)
        nret = {'none': 0, 'r0': 1, 'r0r1': 2}[a.ret]
        same = r1[0] == r2[0] and r1[1:1 + nret] == r2[1:1 + nret] and r1[3] == r2[3] and r1[4] == r2[4]
        stats['same' if same else 'diff'] += 1
        entered += r2[5] > 0
        returned += r1[0] == 'ret'
        if not same:
            where = next((i for i in range(len(r1[3])) if r1[3][i] != r2[3][i]), None)
            print(f'trial {trial}: args {[hex(x) for x in args]} firmware {r1[0]} r0={r1[1]:#x} / '
                  f'compiled {r2[0]} r0={r2[1]:#x}' + (f'; first memory difference at {RAM[0] + where:#x}' if where is not None else ''))
        elif trial == 0:
            print(f'trial 0: {r1[0]}, r0={r1[1]:#x}')
    print(f'{a.func}: {stats["same"]}/{a.trials} identical (compiled copy executed in {entered}, normal return in {returned})')
    sys.exit(0 if stats['diff'] == 0 else 1)


if __name__ == '__main__':
    main()
