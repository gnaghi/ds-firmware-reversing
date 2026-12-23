"""Compares the OpenSSL / SSLeay big-number sources of several versions with the firmware.

Usage (repository root): python tools/match/osslsweep.py out.tsv [--part arm9gui] [--flags "-opt speed"]
For every version directory under SDKDIR (openssl-*, ssleay-*), the crypto/bn/*.c files are compiled
with mwccarm (part flags + --flags) against minimal stand-in headers (32-bit words, no long long,
no FILE API: the configuration of the NitroCrypto build) and every function is compared with the
firmware function of the same name. Writes one line per (version, file, function, status, diff)."""
import os, re, shutil, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import check

CONF = '''#define THIRTY_TWO_BIT
#undef BN_LLONG
#undef SIXTY_FOUR_BIT
#undef SIXTY_FOUR_BIT_LONG
#define NO_FP_API
#define OPENSSL_NO_FP_API
'''
CRYPTLIB = '''#include <stdlib.h>
#include <string.h>
#define BNerr(f, r)             ((void)0)
#define OPENSSL_malloc(n)       malloc(n)
#define OPENSSL_free(p)         free(p)
#define OPENSSL_realloc(p, n)   realloc(p, n)
#define Malloc(n)               malloc(n)
#define Free(p)                 free(p)
#define Realloc(p, n)           realloc(p, n)
#define CRYPTO_LOCK_BN          0
#define CRYPTO_w_lock(x)
#define CRYPTO_w_unlock(x)
#define CRYPTO_r_lock(x)
#define CRYPTO_r_unlock(x)
#define OPENSSL_VERSION_PTEXT   " part of OpenSSL"
#define MS_STATIC               static
#define NOPROTO_DISABLED
void   *malloc(unsigned long size);
void    free(void *p);
void   *realloc(void *p, unsigned long size);
int     sprintf(char *s, const char *format, ...);
void    OPENSSL_cleanse(void *p, unsigned long len);
'''


def main():
    args = sys.argv[1:]
    out = args.pop(0)
    part = 'arm9gui'
    extra = '-opt speed'
    if '--part' in args:
        i = args.index('--part'); part = args[i + 1]; del args[i:i + 2]
    if '--flags' in args:
        i = args.index('--flags'); extra = args[i + 1]; del args[i:i + 2]
    versions = sorted(d for d in os.listdir(check.SDKDIR) if re.match(r'(openssl|ssleay)-', d))
    with open(out, 'w') as f:
        for v in versions:
            bn = os.path.join(check.SDKDIR, v, 'crypto', 'bn')
            if not os.path.isdir(bn):
                continue
            work = tempfile.mkdtemp(prefix='ossl_')
            os.makedirs(os.path.join(work, 'openssl'))
            for h in ('bn.h',):
                shutil.copy(os.path.join(bn, h), os.path.join(work, 'openssl', h))
            for e in ('e_os2.h',):
                src = os.path.join(check.SDKDIR, v, e)
                if os.path.exists(src):
                    shutil.copy(src, os.path.join(work, 'openssl', e))
            open(os.path.join(work, 'openssl', 'opensslconf.h'), 'w').write(CONF)
            open(os.path.join(work, 'cryptlib.h'), 'w').write(CRYPTLIB)
            open(os.path.join(work, 'assert.h'), 'w').write('#define assert(x) ((void)0)\n')
            for h in os.listdir(bn):
                if h.endswith('.h') and h != 'bn.h':
                    shutil.copy(os.path.join(bn, h), work)
            for c in sorted(os.listdir(bn)):
                if not (c.startswith('bn_') and c.endswith('.c')):
                    continue
                shutil.copy(os.path.join(bn, c), work)
                env = dict(os.environ, NIOUFW_FLAGS=extra + ' -I' + check.win(work))
                r = subprocess.run([sys.executable, os.path.join(HERE, 'check.py'), '--part', part,
                                    os.path.join(work, c)], capture_output=True, text=True, env=env,
                                   stdin=subprocess.DEVNULL)
                n = 0
                for m in re.finditer(r'^(OK|DIFF) +(\S+) +@\S+ code +\d+ B \(diff (\d+)\)', r.stdout, re.M):
                    f.write(f'{v}\t{c}\t{m.group(2)}\t{m.group(1)}\t{m.group(3)}\n')
                    n += 1
                if n == 0 and 'Error' in r.stdout:
                    f.write(f'{v}\t{c}\t-\tERROR\t-\n')
                f.flush()
            shutil.rmtree(work, ignore_errors=True)


if __name__ == '__main__':
    main()
