# NitroCrypto big numbers: OpenSSL sources in the NitroCrypto form (phase 1, private)

The big-number code of the ARM9 GUI (ACSign signature check, 0x0236CAF4-0x0236F5B7, object `sign.o`
of NitroCrypto `libcrypto.thumb.a`) is NitroCrypto. It is derived from **OpenSSL 0.9.6**, but much of
it keeps an **OpenSSL 0.9.4** frame:

- temporaries are taken straight from `ctx->bn[ctx->tos++]` (no `BN_CTX_start`/`BN_CTX_get`);
- `TABLE_SIZE` is 16;
- there is no error queue.

Some code is even SSLeay 0.9.0b, for example the quotient estimate of `BN_div` and `bn_div_words`.

The base files are OpenSSL 0.9.6m. Every NitroCrypto difference sits under `#ifdef NIOUFW_NITROCRYPTO`, which is defined in `include/openssl/opensslconf.h`, and the original OpenSSL code stays in the `#else` branch.

Reference trees (shallow clones of the github.com/openssl/openssl tags) are in `sdk/`: `openssl-0.9.6m`, `openssl-0.9.6`, `openssl-0.9.6g`, `openssl-0.9.5a` and `openssl-0.9.7d`. The SSLeay reference is `ssleay-0.9.0b`. The tools that compare against them are `tools/match/osslsweep.py` and `tools/match/bodyswap.py`.

Build configuration (`include/`):

- 32-bit words without `long long` (`THIRTY_TWO_BIT`, no `BN_LLONG`): the firmware multiplies with 16-bit halves;
- no FILE API;
- a stand-in `cryptlib.h`, where allocation, errors and locks are reduced to macros;
- compiler mwccarm 1.2/base with `-opt speed`.

## Status (2026-10-03)

**54 functions are byte-exact from source**, verified with `tools/match/check.py` and marked `[match]` in Ghidra:

- the plain 0.9.6m copies;
- the NitroCrypto forms of `bn_lib`, `bn_ctx`, `bn_mont`, `bn_recp`, `bn_word`, `bn_asm`, `bn_shift`, `bn_sqr` (`bn_sqr_normal`, `BN_sqr`), `bn_mul` (`BN_mul`), `bn_div` (`BN_div`) and `bn_exp` (`BN_mod_exp`, `BN_mod_exp_recp`, `BN_gen_exp_bits`);
- the NitroCrypto additions. In `bn_mont.c`: `BN_mod_inverse_word`, `BN_MONT_CTX_set_word` and `bn_from_montgomery_words`. In `sign.c`: `ParseSignHash` and `ASN1Skip`.

`BN_div_recp` became byte-exact on 2026-10-03 with `volatile int half;` (a volatile local gets its stack slot after the locals spilled by the register allocator, here `tos`).

One function is behaviourally equivalent but not byte-exact. It carries a `Note:` in its comment:

- **`BN_gen_exp_string`**: the registers of `p` and `bits` are swapped (r1/r2; 69 bytes differ, every instruction otherwise identical since 2026-10-03 night: the end mark written as two `*(p--)=` stores gives the original address arithmetic; no declaration order or statement form changes the colouring). It is checked by emulation in `tools/match/emucheck_suite.txt`, including sparse exponents.

`BN_copy`, `bn_expand2` and `BN_mod_exp_mont` are rebuilt in `user/gui_acsign_bn.c`. These are the older build that uses a local memcpy. `BN_mod_exp_mont` has two stack slots swapped and is emulated through `acsign_decrypt` (0x0236C9D0). The 0.9.6m `BN_mod_exp_mont`, `BN_copy` and `bn_expand2` copies in this directory are therefore not the reference.

Exponent strings (`BN_gen_exp_bits`) have this layout:

- a 4-byte header: length (big endian), window size, number of odd powers;
- then (value, count) byte pairs, ended by (0, 0);
- a (0, 255) pair adds 256 squarings.

The exponents 3, 17 and 65537 use precomputed strings.
