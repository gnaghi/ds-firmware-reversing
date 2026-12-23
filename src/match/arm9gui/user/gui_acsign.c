/* nioufw-flags: -opt speed */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_acsign.c

  Signature check of the programs received by DS Download Play: SHA-1 digest
  of the header and of the ARM9 / ARM7 programs, RSA (e = 65537, 1024 bits)
  decryption of the signature, PKCS#1 padding. The big-number code itself is an older build of the
  NitroCrypto sign.o (BN_* functions, SDK-exact in sdk/MANIFEST.tsv).

  Original functions: 0x0236C8C0 .. 0x0236CAF3, 0x0236CC98 .. 0x0236CD17,
                      0x0236F460, 0x0236FD10 .. 0x0236FD53, 0x0236FEC0 .. 0x0236FF0B
                      (Thumb); the heap is in gui_acsign_heap.c.
  Compiler: mwccarm 1.2/base, -thumb -O4 -opt speed, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_acsign.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

#define ACSIGN_HASH_SIZE        20      /* SHA-1 */
#define ACSIGN_KEY_SIZE         0x80    /* RSA modulus and signature */
#define ACSIGN_BUFFER_SIZE      0x100
#define ACSIGN_HEADER_SIZE      0x160   /* digested part of the ROM header */
#define ACSIGN_EXPONENT         0x00010001      /* 65537, 3 bytes big endian */


/* big number (OpenSSL layout) */
typedef struct ACBigNum
{
    u32        *d;
    int         top;
    int         dmax;
    int         neg;
    int         flags;
}
ACBigNum;

/* SHA-1 context */
typedef struct ACSha1
{
    u32         h[5];
    u32         lengthLow;
    u32         lengthHigh;
    u8          block[64];
    u32         index;
    void        (*transform) (struct ACSha1 *context);
    u32         rsv64;
}
ACSha1;

/* download info received by DS Download Play (MB) */
typedef struct ACDownloadInfo
{
    u8          rsv00[0x0C];
    const void *header;                 /* +0x0C */
    u8          rsv10[0x0C];
    const void *arm9;                   /* +0x1C */
    u8          rsv20[4];
    u32         arm9Size;               /* +0x24 */
    u8          rsv28[4];
    const void *arm7;                   /* +0x2C */
    u8          rsv30[4];
    u32         arm7Size;               /* +0x34 */
    u8          rsv38[4];
    struct
    {
        u32         rsv;
        u8          signature[ACSIGN_KEY_SIZE];     /* +0x40 */
    }
    auth;                               /* +0x3C */
    int         id;                     /* +0xC0 */
}
ACDownloadInfo;

BOOL            acsign_compare(const u8 *hash, const u8 *digest);
BOOL            acsign_digest(u8 *digest, const void *header, const void *arm9, u32 arm9Size, const void *arm7,
                              u32 arm7Size, int id);
BOOL            acsign_decrypt(u8 *hash, const u8 *signature, const u8 *publicKey);
BOOL            acsign_unpad(u8 *out, u32 *outLength, const u8 *in, u32 inLength, u32 maxLength);
void            acsign_bn_init(ACBigNum *bn);
void           *acsign_memcpy(void *dest, const void *src, u32 size);
void           *acsign_memset(void *dest, int value, u32 size);
void            acsign_free(void *ptr);
void           *acsign_alloc(int size);
void            acsign_heap_init(void);
BOOL            acsign_check_digest(const u8 *hash, const ACDownloadInfo *info);
BOOL            acsign_decrypt_info(u8 *hash, const ACDownloadInfo *info);

/* SHA-1 (next unit) */
extern void     acsign_sha1_init(ACSha1 *context);
extern void     acsign_sha1_update(ACSha1 *context, const void *data, u32 size);
extern void     acsign_sha1_final(u8 *digest, ACSha1 *context);

/* big numbers (sign.o) */
extern void    *BN_CTX_new(void);
extern void     BN_CTX_free(void *context);
extern ACBigNum *BN_bin2bn(const u8 *data, int length, ACBigNum *bn);
extern int      BN_bn2bin(const ACBigNum *bn, u8 *data);
extern int      BN_mod_exp(ACBigNum *result, const ACBigNum *base, const ACBigNum *exponent, const ACBigNum *modulus,
                           void *context);
extern void     BN_free(ACBigNum *bn);
extern BOOL     ParseSignHash(const u8 *data, u32 length, void *a, void *b, const u8 **hash, u32 *hashLength);

extern const u8 gui_acsign_public_key[ACSIGN_KEY_SIZE];     /* 0x02373A04 */


/*---------------------------------------------------------------------------*
  Name:         acsign_compare

  Original:     0x0236C8C0
 *---------------------------------------------------------------------------*/
BOOL acsign_compare(const u8 *hash, const u8 *digest)
{
    int     i;
    BOOL    same = TRUE;

    if (hash == NULL)
    {
        return FALSE;
    }
    if (digest == NULL)
    {
        return FALSE;
    }
    for (i = 0; i < ACSIGN_HASH_SIZE; i++)
    {
        if (*hash++ != *digest++)
        {
            same = FALSE;
            break;
        }
    }
    return same;
}

/*---------------------------------------------------------------------------*
  Name:         acsign_digest

  Description:  SHA-1 of the SHA-1 of the header, of the ARM9 and ARM7
                programs, and of the id.

  Original:     0x0236C8F8
 *---------------------------------------------------------------------------*/
BOOL acsign_digest(u8 *digest, const void *header, const void *arm9, u32 arm9Size, const void *arm7,
                   u32 arm7Size, int id)
{
    u8      hashes[ACSIGN_HASH_SIZE * 3 + 4];
    ACSha1  context;

    if (digest == NULL)
    {
        return FALSE;
    }
    if (header == NULL)
    {
        return FALSE;
    }
    if (arm9 == NULL || arm9Size == 0)
    {
        return FALSE;
    }
    if (arm7 == NULL || arm7Size == 0)
    {
        return FALSE;
    }
    acsign_sha1_init(&context);
    acsign_sha1_update(&context, header, ACSIGN_HEADER_SIZE);
    acsign_sha1_final(hashes, &context);
    acsign_sha1_init(&context);
    acsign_sha1_update(&context, arm9, arm9Size);
    /* the (u8 *) casts keep "base + offset" computed at run time, as in the original */
    acsign_sha1_final((u8 *)hashes + ACSIGN_HASH_SIZE, &context);
    acsign_sha1_init(&context);
    acsign_sha1_update(&context, arm7, arm7Size);
    acsign_sha1_final((u8 *)hashes + ACSIGN_HASH_SIZE * 2, &context);
    hashes[ACSIGN_HASH_SIZE * 3 + 0] = (u8)id;
    hashes[ACSIGN_HASH_SIZE * 3 + 1] = (u8)(id >> 8);
    hashes[ACSIGN_HASH_SIZE * 3 + 2] = (u8)(id >> 16);
    hashes[ACSIGN_HASH_SIZE * 3 + 3] = (u8)(id >> 24);
    acsign_sha1_init(&context);
    acsign_sha1_update(&context, hashes, sizeof(hashes));
    acsign_sha1_final(digest, &context);
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         acsign_decrypt

  Description:  RSA public key operation on the signature; returns the
                SHA-1 hash found in it.

  Original:     0x0236C9D0
 *---------------------------------------------------------------------------*/
BOOL acsign_decrypt(u8 *hash, const u8 *signature, const u8 *publicKey)
{
    BOOL    result = FALSE;
    u32     length;
    const u8 *found = NULL;
    u32     foundLength = 0;
    u32     exponent = ACSIGN_EXPONENT;
    ACBigNum message;
    ACBigNum decrypted;
    ACBigNum exponentBn;
    ACBigNum modulus;
    u8      buffer[ACSIGN_BUFFER_SIZE];
    u8      unpadded[ACSIGN_BUFFER_SIZE + 4];

    if (hash != NULL && signature != NULL && publicKey != NULL)
    {
        void   *context;
        int     size;

        acsign_heap_init();
        (void)acsign_memset(buffer, 0, ACSIGN_BUFFER_SIZE);
        (void)acsign_memset(unpadded, 0, ACSIGN_BUFFER_SIZE);
        context = BN_CTX_new();
        acsign_bn_init(&message);
        acsign_bn_init(&decrypted);
        acsign_bn_init(&exponentBn);
        acsign_bn_init(&modulus);
        (void)BN_bin2bn(signature, ACSIGN_KEY_SIZE, &message);
        (void)BN_bin2bn((u8 *)&exponent, 3, &exponentBn);
        (void)BN_bin2bn(publicKey, ACSIGN_KEY_SIZE, &modulus);
        (void)BN_mod_exp(&decrypted, &message, &exponentBn, &modulus, context);
        size = BN_bn2bin(&decrypted, buffer);
        BN_free(&message);
        BN_free(&decrypted);
        BN_free(&exponentBn);
        BN_free(&modulus);
        if (context)
        {
            BN_CTX_free(context);
        }
        if (!acsign_unpad(unpadded, &length, buffer, (u32)size, ACSIGN_KEY_SIZE))
        {
            return FALSE;
        }
        if (!ParseSignHash(unpadded, length, NULL, NULL, &found, &foundLength))
        {
            return FALSE;
        }
        if (foundLength != ACSIGN_HASH_SIZE)
        {
            return FALSE;
        }
        (void)acsign_memcpy(hash, found, ACSIGN_HASH_SIZE);
        result = TRUE;
    }
    return result;
}

/*---------------------------------------------------------------------------*
  Name:         acsign_unpad

  Description:  PKCS#1 block type 1: 01 FF..FF 00 data.

  Original:     0x0236CC98
 *---------------------------------------------------------------------------*/
BOOL acsign_unpad(u8 *out, u32 *outLength, const u8 *in, u32 inLength, u32 maxLength)
{
    const u8 *end;
    int     i;

    if (inLength >= maxLength)
    {
        return FALSE;
    }
    if (inLength < 10)
    {
        return FALSE;
    }
    end = in + inLength;
    if (*in != 1)
    {
        return FALSE;
    }
    in++;
    for (i = 0; i < 8; i++)
    {
        if (*in++ != 0xFF)
        {
            return FALSE;
        }
    }
    if (in != end)
    {
        do
        {
            if (*in != 0xFF)
            {
                break;
            }
            in++;
        }
        while (in != end);
    }
    if (in == end)
    {
        return FALSE;
    }
    if (*in++ != 0)
    {
        return FALSE;
    }
    *outLength = (u32)(end - in);
    while (in != end)
    {
        *out++ = *in++;
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*
  Name:         acsign_bn_init

  Original:     0x0236F460
 *---------------------------------------------------------------------------*/
void acsign_bn_init(ACBigNum *bn)
{
    (void)acsign_memset(bn, 0, sizeof(ACBigNum));
}

/*---------------------------------------------------------------------------*
  Name:         acsign_memcpy, acsign_memset

  Original:     0x0236FD10, 0x0236FD34
 *---------------------------------------------------------------------------*/
void *acsign_memcpy(void *dest, const void *src, u32 size)
{
    if (dest == NULL || src == NULL)
    {
        return NULL;
    }
    MI_CpuCopy8(src, dest, size);
    return dest;
}

void *acsign_memset(void *dest, int value, u32 size)
{
    if (dest == NULL)
    {
        return NULL;
    }
    MI_CpuFill8(dest, (u8)value, size);
    return dest;
}

/*---------------------------------------------------------------------------*
  Name:         acsign_check_digest, acsign_decrypt_info

  Description:  checks a received program against the hash of its signature.

  Original:     0x0236FEC0, 0x0236FEF8
 *---------------------------------------------------------------------------*/
BOOL acsign_check_digest(const u8 *hash, const ACDownloadInfo *info)
{
    u8      digest[ACSIGN_HASH_SIZE];
    BOOL    result = acsign_digest(digest, info->header, info->arm9, info->arm9Size, info->arm7, info->arm7Size,
                                   info->id);

    if (result)
    {
        result = acsign_compare(hash, digest);
    }
    return result;
}

BOOL acsign_decrypt_info(u8 *hash, const ACDownloadInfo *info)
{
    return acsign_decrypt(hash, (const u8 *)&info->auth + 4, gui_acsign_public_key);
}
