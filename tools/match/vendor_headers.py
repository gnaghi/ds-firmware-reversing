"""
Make src/match self-contained for headers: copy every header that a unit of src/match includes from
outside the repository (the SDK trees under SDKDIR, the std stubs of tools/sdk_match/cw_sweep) into
src/match/sdk_include/, keeping its path relative to its tree:

  SDKDIR/<rel>                      -> src/match/sdk_include/<rel>
  tools/sdk_match/cw_sweep/stubs/x  -> src/match/sdk_include/stubs/x

check.py then resolves every include root (part include root, `nioufw-include:` directives, stubs)
inside src/match/sdk_include. Only the headers actually used are copied, so the include resolution is
unchanged (a mirror of a tree that lacks a file still lets the search fall through to the next root,
exactly as before). The dependency list comes from the compiler itself (mwccarm -M).

Run with the external trees still in place (NIOUFW_EXTERNAL_INCLUDES=1 makes check.py use them):
  set NIOUFW_EXTERNAL_INCLUDES=1 && python tools/match/vendor_headers.py
then verify with tools/match/objsnap.py cmp (no object byte may change).
"""
import glob, os, re, shutil, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import check  # noqa: E402

DEST = os.path.join(ROOT, 'src', 'match', 'sdk_include')
STUBS_EXT = os.path.join(ROOT, 'tools', 'sdk_match', 'cw_sweep', 'stubs')


def norm(p):
    return os.path.normcase(os.path.normpath(p))


def deps(part, src, tmp):
    obj = os.path.join(tmp, 'dep.o')
    check.compile_unit(part, src, obj, extra=['-M'])
    if not os.path.exists(obj):
        return []
    lines = open(obj, errors='replace').read().splitlines()
    os.remove(obj)
    # "unit.o: unit.c \" then one dependency per line ending with " \" (paths may contain spaces)
    out = []
    for l in lines[1:]:
        p = l.strip().rstrip('\\').strip().replace('\\ ', ' ')   # spaces are escaped as "\ "
        if p.lower().endswith(('.h', '.hpp', '.inc')):
            out.append(p)
    return out


def main():
    sdk, stubs, root = norm(check.SDKDIR_EXT), norm(STUBS_EXT), norm(ROOT)
    tmp = tempfile.mkdtemp(prefix='vendor_')
    copied, seen = 0, set()
    for part in check.PARTS:
        for src in sorted(glob.glob(os.path.join(ROOT, 'src', 'match', part, '**', '*.c'), recursive=True)):
            for h in deps(part, src, tmp):
                hn = norm(h)
                if hn in seen:
                    continue
                seen.add(hn)
                if hn.startswith(sdk + os.sep):
                    rel = os.path.relpath(h, check.SDKDIR_EXT)
                elif hn.startswith(stubs + os.sep):
                    rel = os.path.join('stubs', os.path.relpath(h, STUBS_EXT))
                elif hn.startswith(root + os.sep):
                    continue                    # already in the repository
                else:
                    print('outside every known tree:', h); continue
                dst = os.path.join(DEST, rel)
                os.makedirs(os.path.dirname(dst), exist_ok=True)
                if not os.path.exists(dst):
                    try:
                        shutil.copy2(h, dst); copied += 1
                    except OSError as e:
                        print("copy failed:", repr(h), e)
        print(f'{part}: done, {len(seen)} headers seen so far, {copied} copied')


if __name__ == '__main__':
    main()
