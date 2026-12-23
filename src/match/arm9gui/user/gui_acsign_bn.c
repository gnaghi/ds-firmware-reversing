/* nioufw-flags: -opt speed */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_acsign_bn.c

  Big-number functions of the signature check that differ from NitroCrypto
  1.0 (sign.o): this older build copies with the local memcpy
  (acsign_memcpy, dest first) instead of MI_CpuCopy8. OpenSSL-derived code.

  Original functions: 0x0236F304 .. 0x0236F3AB (Thumb, emitted in reverse
  source order).
  Compiler: mwccarm 1.2/base, -thumb -opt speed, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_acsign_bn.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

#define BN_FLG_STATIC_DATA      0x02    /* the digits are not owned: cannot be reallocated */

typedef u32 BN_ULONG;

/* big number (OpenSSL BIGNUM) */
typedef struct BIGNUM
{
    BN_ULONG   *d;                      /* digits, least significant first */
    int         top;                    /* digits in use */
    int         dmax;                   /* digits allocated */
    int         neg;                    /* negative */
    int         flags;                  /* BN_FLG_* */
}
BIGNUM;

#define BN_CTX_NUM              12
#define BN_EXP_TABLE_SIZE       16      /* precomputed odd powers */
#define BN_CTX_FLG_ABORT        0x4000  /* set by the callback to stop */

/* progress callback (called with 0xFF and a counter, -1 at the end) */
typedef struct BN_CALLBACK
{
    int         (*func) (struct BN_CALLBACK *callback, int stage, int count);
}
BN_CALLBACK;

/* temporary big numbers */
typedef struct BN_CTX
{
    int         tos;                    /* first free temporary */
    BIGNUM      bn[BN_CTX_NUM];
    u8          rsvF4[0x14];
    int         flags;                  /* +0x108: BN_CTX_FLG_* */
    BN_CALLBACK *callback;              /* +0x10C */
}
BN_CTX;

/* Montgomery context */
typedef struct BN_MONT_CTX
{
    int         rsv00[3];
    BIGNUM      RR;                     /* R^2 mod N */
    BIGNUM      N;                      /* modulus */
    BIGNUM      Ni;                     /* R^-1 */
    BN_ULONG    n0;                     /* -N^-1 mod 2^32 */
}
BN_MONT_CTX;

#define BN_CTX_get(ctx)         (&(ctx)->bn[(ctx)->tos++])

BIGNUM         *bn_expand2(BIGNUM *b, int words);

/* makes room for words digits */
#define bn_wexpand(a, words)    ((words) <= (a)->dmax ? (a) : bn_expand2((a), (words)))
BIGNUM         *BN_copy(BIGNUM *a, const BIGNUM *b);
int             BN_mod_exp_mont(BIGNUM *rr, const BIGNUM *a, const BIGNUM *p, const BIGNUM *m,
                                BN_CTX *ctx, BN_MONT_CTX *in_mont);

extern int      BN_set_word(BIGNUM *a, BN_ULONG w);
extern BN_MONT_CTX *BN_MONT_CTX_new(void);
extern void     BN_MONT_CTX_free(BN_MONT_CTX *mont);
extern int      BN_MONT_CTX_set_word(BN_MONT_CTX *mont, const BIGNUM *m, BN_CTX *ctx);
extern int      BN_gen_exp_bits(const BIGNUM *p, const u8 **bits, int flags, BN_CTX *ctx);
extern int      BN_mod(BIGNUM *rem, const BIGNUM *a, const BIGNUM *m, BN_CTX *ctx);
extern BIGNUM  *bn_zexpand(BIGNUM *a, int words);
extern void     bn_fix_top(BIGNUM *a);
extern void     bn_mul_normal(BN_ULONG *r, const BN_ULONG *a, int na, const BN_ULONG *b, int nb);
extern void     bn_sqr_normal(BN_ULONG *r, const BN_ULONG *a, int n, BN_ULONG *tmp);
extern void     bn_from_montgomery_words(BN_ULONG *ret, BN_ULONG *a, const BN_ULONG *n, int num,
                                         BN_ULONG n0);


/*---------------------------------------------------------------------------*
  Name:         bn_expand2

  Description:  grows the digit array of b to words digits (keeps the value).

  Original:     0x0236F358
 *---------------------------------------------------------------------------*/
BIGNUM *bn_expand2(BIGNUM *b, int words)
{
    BN_ULONG   *digits;

    if (words > b->dmax)
    {
        if (b->flags & BN_FLG_STATIC_DATA)
        {
            return NULL;
        }
        digits = (BN_ULONG *)acsign_alloc((int)sizeof(BN_ULONG) * (words + 1));
        if (digits == NULL)
        {
            return NULL;
        }
        if (b->d != NULL)
        {
            (void)acsign_memcpy(digits, b->d, sizeof(b->d[0]) * b->top);
            acsign_free(b->d);
        }
        b->d = digits;
        b->dmax = words;
    }
    return b;
}

/*---------------------------------------------------------------------------*
  Name:         BN_copy

  Description:  a = b.

  Original:     0x0236F304
 *---------------------------------------------------------------------------*/
BIGNUM *BN_copy(BIGNUM *a, const BIGNUM *b)
{
    if (a == b)
    {
        return a;
    }
    if (bn_wexpand(a, b->top) == NULL)
    {
        return NULL;
    }
    (void)acsign_memcpy(a->d, b->d, sizeof(b->d[0]) * b->top);
    a->top = b->top;
    if (a->top == 0 && a->d != NULL)
    {
        a->d[0] = 0;
    }
    a->neg = b->neg;
    return a;
}

/*---------------------------------------------------------------------------*
  Name:         BN_mod_exp_mont

  Description:  rr = a ^ p mod m (Montgomery, sliding window). The window
                encoding of p comes from BN_gen_exp_bits: bytes [2] (window
                bits) and [3] (number of precomputed powers), then pairs
                (window value, squarings before it) with a run-length
                escape (count 0xFF + value 0) for long runs of squarings.

  Note:         not byte-identical to the original (code generation only,
                2 bytes): the operands of the `scratchWords <= powers->dmax`
                compare are swapped. `volatile int scratchWords` gives it the
                original stack slot (after the hoisted `top * 4` loop
                temporary), but a volatile read is always evaluated at its
                source position, so the compare has to be written dmax-first
                to keep the load order. Same behaviour, checked by emulation
                with tools/match/emucheck.py (tools/match/emucheck_suite.txt).

  Original:     0x0236CD18
 *---------------------------------------------------------------------------*/
int BN_mod_exp_mont(BIGNUM *rr, const BIGNUM *a, const BIGNUM *p, const BIGNUM *m, BN_CTX *ctx,
                    BN_MONT_CTX *in_mont)
{
    int         windowBits;
    int         ret;
    int         savedTos;
    int         powerCount;
    BIGNUM     *powers;
    const BIGNUM *aa;
    BN_ULONG   *squareDigits;
    BN_ULONG   *accDigits;
    BN_ULONG    n0;
    BN_ULONG   *modulusDigits;
    BN_MONT_CTX *mont;
    BN_CALLBACK *callback;
    int         callbackCount;
    int         doubleTop;
    volatile int scratchWords;      /* volatile: stack slot after the loop temporary (see Note) */
    const u8   *bits;
    BN_ULONG   *values[BN_EXP_TABLE_SIZE];
    int         top;
    BIGNUM     *square, *acc, *product;
    BN_ULONG   *productDigits;
    int         value, run, i;

    ret = 0;
    bits = NULL;
    callback = NULL;
    callbackCount = 0;
    if (!(m->d[0] & 1))
    {
        return ret;
    }
    savedTos = ctx->tos;
    if (a->top == 0 || (a->top == 1 && a->d[0] == 0))
    {
        (void)BN_set_word(rr, 0);
        return 1;
    }
    if (p->top == 0 || (p->top == 1 && p->d[0] == 0))
    {
        (void)BN_set_word(rr, 1);
        return 1;
    }
    if (p->top == 1 && p->d[0] == 1)
    {
        (void)BN_copy(rr, a);
        return 1;
    }

    mont = in_mont;
    if (mont == NULL)
    {
        mont = BN_MONT_CTX_new();
        if (mont == NULL)
        {
            goto err;
        }
        if (!BN_MONT_CTX_set_word(mont, m, ctx))
        {
            goto err;
        }
    }
    callback = ctx->callback;
    if (!BN_gen_exp_bits(p, &bits, 0, ctx))
    {
        goto err;
    }
    ctx->tos++;
    powerCount = bits[3];
    windowBits = (bits[2] + 63) / bits[2];
    bits += 4;

    top = mont->N.top;
    if (a->top == top && a->d[top - 1] < m->d[top - 1])
    {
        aa = a;
    }
    else if (a->top < top)
    {
        BIGNUM     *copy = BN_CTX_get(ctx);

        aa = copy;
        copy->top = a->top;
        (void)bn_zexpand(copy, top);
        for (i = 0; i < a->top; i++)
        {
            copy->d[i] = a->d[i];
        }
    }
    else
    {
        BIGNUM     *reduced = BN_CTX_get(ctx);

        aa = reduced;
        if (!BN_mod(reduced, a, m, ctx))
        {
            goto err;
        }
        (void)bn_zexpand(reduced, top);
    }

    scratchWords = powerCount * top + (p->top * windowBits * 2 + 7) / 4;
    powers = BN_CTX_get(ctx);
    square = BN_CTX_get(ctx);
    acc = BN_CTX_get(ctx);
    product = BN_CTX_get(ctx);
    if (bn_wexpand(rr, top) == NULL)
    {
        goto err;
    }
    if (bn_wexpand(square, top * 4) == NULL)
    {
        goto err;
    }
    doubleTop = top * 2;
    if (bn_wexpand(acc, doubleTop) == NULL)
    {
        goto err;
    }
    /* bn_wexpand written out so that dmax is read before the volatile */
    if ((powers->dmax >= scratchWords ? powers : bn_expand2(powers, scratchWords)) == NULL)
    {
        goto err;
    }
    if (bn_wexpand(product, doubleTop) == NULL)
    {
        goto err;
    }

    squareDigits = square->d;
    accDigits = acc->d;
    productDigits = product->d;
    n0 = mont->n0;
    modulusDigits = mont->N.d;

    /* values[i] = a^(2i+1) in Montgomery form */
    values[0] = powers->d;
    bn_mul_normal(productDigits, aa->d, top, mont->RR.d, top);
    bn_from_montgomery_words(values[0], productDigits, modulusDigits, top, n0);
    if (powerCount > 1)
    {
        bn_sqr_normal(productDigits, values[0], top, squareDigits);
        bn_from_montgomery_words(squareDigits, productDigits, modulusDigits, top, n0);
        for (i = 1; i < powerCount; i++)
        {
            values[i] = values[i - 1] + top;
            bn_mul_normal(productDigits, values[i - 1], top, squareDigits, top);
            bn_from_montgomery_words(values[i], productDigits, modulusDigits, top, n0);
        }
    }

    value = *bits++;
    run = *bits++;
    if (run == 0xFF && value == 0)
    {
        value = *bits++;
        while (*bits == 0xFF && value == 0)
        {
            run += 0x100;
            { const u8 *pair = bits; bits += 2; value = pair[1]; }
        }
        run += *bits++ + 1;
    }
    (void)acsign_memcpy(accDigits, values[value >> 1], sizeof(BN_ULONG) * top);

    while (run != 0)
    {
        if (callback != NULL && callback->func(callback, 0xFF, callbackCount++))
        {
            goto err;
        }
        if (ctx->flags & BN_CTX_FLG_ABORT)
        {
            goto err;
        }
        for (i = 0; i < run; i++)
        {
            bn_sqr_normal(productDigits, accDigits, top, squareDigits);
            bn_from_montgomery_words(accDigits, productDigits, modulusDigits, top, n0);
        }

        value = *bits++;
        run = *bits++;
        if (run == 0xFF && value == 0)
        {
            value = *bits++;
            while (*bits == 0xFF && value == 0)
            {
                run += 0x100;
                { const u8 *pair = bits; bits += 2; value = pair[1]; }
            }
            run += *bits++ + 1;
        }
        if (value == 0 && run == 0)
        {
            break;
        }
        if (run != 0 || value != 1)
        {
            bn_mul_normal(productDigits, accDigits, top, values[value >> 1], top);
            bn_from_montgomery_words(accDigits, productDigits, modulusDigits, top, n0);
        }
        else
        {
            /* last multiplication by a: directly out of Montgomery form */
            bn_mul_normal(productDigits, accDigits, top, aa->d, top);
            bn_from_montgomery_words(rr->d, productDigits, modulusDigits, top, n0);
            goto done;
        }
    }
    for (i = top; i < doubleTop; i++)
    {
        accDigits[i] = 0;
    }
    bn_from_montgomery_words(rr->d, accDigits, modulusDigits, top, n0);

  done:
    if (!(ctx->flags & BN_CTX_FLG_ABORT))
    {
        rr->top = top;
        bn_fix_top(rr);
        ret = 1;
    }
  err:
    if (callback != NULL && callback->func(callback, 0xFF, -1))
    {
        ret = 0;
    }
    if (in_mont == NULL && mont != NULL)
    {
        BN_MONT_CTX_free(mont);
    }
    ctx->tos = savedTos;
    return ret;
}
