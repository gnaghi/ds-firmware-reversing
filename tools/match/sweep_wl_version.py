"""For every Marionea WL version of the NitroSDK-3_2 add-ins, compile the WL units used by the firmware with
that version's own headers and compare with the arm7gui / arm7boot firmware bytes (Ghidra names).
Output: <out>.tsv (version, part, unit, ok, total, diff-list) and a per-version summary."""
import sys, os, glob, io, contextlib, shutil
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))  # tools/match: check.py
import harness
S = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
ADD = os.environ.get('NIOUFW_SDKDIR', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'sdk')) + '/NitroSDK-3_2/add-ins/NitroWireless'
UNITS = sorted(os.path.basename(f) for f in glob.glob(ROOT + '/src/match/arm7gui/sdk/libwl_sp/*.c'))
out = sys.argv[1]
rows = []; summary = {}
tmp = os.path.join(S, 'wl_unit.c')
for vd in sorted(glob.glob(ADD + '/Marionea-2.*')):
    ver = os.path.basename(vd)
    inc = ['-I' + vd + '/WL/inc', '-I' + vd + '/WL/local_inc', '-I' + vd + '/WL/src']
    tot = {'arm7gui': [0, 0], 'arm7boot': [0, 0]}
    for u in UNITS:
        src = os.path.join(vd, 'WL', 'src', u)
        if not os.path.exists(src):
            rows.append(f'{ver}\t-\t{u}\tabsent\t\t'); continue
        shutil.copy(src, tmp)
        for part in ('arm7gui', 'arm7boot'):
            buf = io.StringIO()
            with contextlib.redirect_stdout(buf):
                r = harness.run(part, tmp, inc, show=False)
            if 'COMPILE FAIL' in buf.getvalue():
                rows.append(f'{ver}\t{part}\t{u}\tFAIL\t\t'); continue
            if not r: continue
            ok = [k for k, v in r.items() if v[0] == 'OK']; bad = [f'{k}({v[1]}+{v[2]})' for k, v in r.items() if v[0] != 'OK']
            tot[part][0] += len(ok); tot[part][1] += len(r)
            rows.append(f'{ver}\t{part}\t{u}\t{len(ok)}/{len(r)}\t{",".join(ok)}\t{",".join(bad)}')
    summary[ver] = tot
    print(f'{ver}: arm7gui {tot["arm7gui"][0]}/{tot["arm7gui"][1]}  arm7boot {tot["arm7boot"][0]}/{tot["arm7boot"][1]}', flush=True)
open(out, 'w', encoding='utf-8').write('\n'.join(rows) + '\n')
print('written', out)
