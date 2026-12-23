"""Build, per part, a TSV (addr \t new full plate, lines joined by ' | ') with every French segment of the
Ghidra plate comments translated into English. Free-text segments come from plate_en.txt (index =
position in the free-text list derived from fr_plates.txt), templated segments are translated by rule."""
import re, os, collections
S = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
rows = [l.rstrip('\n').split('\t') for l in open(S + '/fr_plates.txt', encoding='utf-8')]
tmpl_rt = re.compile(r'^Runtime systeme \(NitroSDK OS\) : (.*)\.$')
tmpl_dc = re.compile(r'^(arm7boot|arm7gui|arm9boot|arm9gui) \(Part (\d)\) -- (\S+) \[CODE (.*?)\] Decompilation Ghidra typee de (\S+) \(base (0x[0-9A-Fa-f]+)\)\. Genere le (\S+)\. Cf\. (\S+) \(colonnes CLASS/COMPONENT\)\.(.*)$')
KIND = {'FIRMWARE UTILISATEUR (a RECONSTRUIRE)': 'USER FIRMWARE CODE (to RECONSTRUCT)',
        'SDK NitroSDK (a LIER via lib*_sp.a, ne pas reimplementer)': 'NitroSDK SDK CODE (to LINK through lib*_sp.a, do not reimplement)'}
free = []
trans = {}
for n, parts, seg in rows:
    m = tmpl_rt.match(seg)
    if m:
        trans[seg] = f'NitroSDK OS runtime: {m.group(1)}.'; continue
    m = tmpl_dc.match(seg)
    if m:
        trans[seg] = (f'{m.group(1)} (Part {m.group(2)}) -- {m.group(3)} [{KIND[m.group(4)]}] Typed Ghidra decompilation of '
                      f'{m.group(5)} (base {m.group(6)}). Generated {m.group(7)}. See {m.group(8)} (CLASS/COMPONENT columns).{m.group(9)}')
        continue
    free.append(seg)
en = {}
for l in open(S + '/plate_en.txt', encoding='utf-8'):
    if not l.strip(): continue
    i, t = l.rstrip('\n').split('\t', 1); en[int(i)] = t
assert len(en) == len(free), (len(en), len(free))
for i, seg in enumerate(free):
    trans[seg] = en[i]
# sanity: every translation keeps the [src: x] suffix of its French segment
for fr, e in trans.items():
    ms = re.search(r'\[src: [^\]]+\]\s*$', fr)
    if ms: assert ms.group(0).strip() in e, ('missing [src] suffix', fr[:60])
FR = re.compile(r"é|è|ç|à |Pilote|Runtime systeme|Decompilation|Remplissage|Notifie|Teste s|memoire|donnees|reception|Genere|\bvers\b|\bpour\b|\bdes\b|\ble\b|\bla\b|\bune\b|\bdu\b|\bet\b|\bsur\b|\bavec\b|\bdans\b|\bpar\b|\bsi\b|\bau\b|\baux\b|\bcette\b|\bce\b|\bqui\b|\bque\b")
total = 0
for part in ('arm7boot', 'arm7gui', 'arm9boot', 'arm9gui'):
    out = []
    for l in open(f'{ROOT}/tools/progress/ghidra_funcs_{part}.tsv', encoding='utf-8', errors='replace'):
        c = l.rstrip('\n').split('\t')
        if len(c) < 6 or not c[5]: continue
        segs = c[5].split(' | ')
        new = [trans.get(s, s) for s in segs]
        if new != segs:
            left = [s for s in new if FR.search(s)]
            if left: print('still French:', c[0], left[0][:80])
            out.append(f'{c[0]}\t{" | ".join(new)}')
    open(f'{S}/plates_en_{part}.tsv', 'w', encoding='utf-8').write('\n'.join(out) + ('\n' if out else ''))
    total += len(out); print(part, len(out), 'plates to rewrite')
print('total', total)
