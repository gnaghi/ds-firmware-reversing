/* nioufw-flags: -opt speed */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_acsign_sha1.c

  SHA-1 of the signature check of DS Download Play (older NitroCrypto build):
  OpenSSL md32 style context (big-endian words, block function pointer),
  rolled block function.

  Original functions: 0x0236F5B8 .. 0x0236FCF5 (Thumb, emitted in reverse
  source order).
  Compiler: mwccarm 1.2/base, -thumb -opt speed, NitroSDK 2.0 headers.
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_acsign_sha1.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

#define SHA1_BLOCK_SIZE         64      /* bytes */
#define SHA1_BLOCK_WORDS        16

/* SHA-1 context (same layout as ACSha1 in gui_acsign.c) */
typedef struct Sha1Context
{
    u32         h[5];                   /* chaining value */
    u32         lengthLow;              /* message length in bits, low word */
    u32         lengthHigh;             /* message length in bits, high word */
    u32         block[SHA1_BLOCK_WORDS];        /* pending block, big-endian words */
    int         blockBytes;             /* bytes pending in block */
    void        (*processBlocks) (struct Sha1Context *context, const u32 *words, int size);
    u32         rsv64;
}
Sha1Context;

void            acsign_sha1_init(Sha1Context *context);
void            acsign_sha1_update(Sha1Context *context, const void *data, u32 size);
void            acsign_sha1_block(Sha1Context *context, const u32 *words, int size);
void            acsign_sha1_final(u8 *digest, Sha1Context *context);

#define ROTL(x, n)              (((x) << (n)) | ((x) >> (32 - (n))))

/* OpenSSL sha_locl.h round functions */
#define F_00_19(b, c, d)        ((((c) ^ (d)) & (b)) ^ (d))
#define F_20_39(b, c, d)        ((b) ^ (c) ^ (d))
#define F_40_59(b, c, d)        (((b) & (c)) | (((b) | (c)) & (d)))
#define F_60_79(b, c, d)        F_20_39(b, c, d)

#define SHA1_K_00_19            0x5A827999
#define SHA1_K_20_39            0x6ED9EBA1
#define SHA1_K_40_59            0x8F1BBCDC
#define SHA1_K_60_79            0xCA62C1D6

/* bytes -> big-endian word (OpenSSL HOST_c2l and its partial forms) */
#define LOAD_WORD(p, word)      ((word) = (u32)*(p)++ << 24, (word) |= (u32)*(p)++ << 16,                                  (word) |= (u32)*(p)++ << 8, (word) |= (u32)*(p)++)

/*---------------------------------------------------------------------------*
  Name:         acsign_sha1_init

  Original:     0x0236FCD4
 *---------------------------------------------------------------------------*/
void acsign_sha1_init(Sha1Context *context)
{
    context->h[0] = 0x67452301;
    context->h[1] = 0xEFCDAB89;
    context->h[2] = 0x98BADCFE;
    context->h[3] = 0x10325476;
    context->h[4] = 0xC3D2E1F0;
    context->lengthLow = 0;
    context->lengthHigh = 0;
    context->blockBytes = 0;
    context->processBlocks = acsign_sha1_block;
}

/*---------------------------------------------------------------------------*
  Name:         acsign_sha1_update

  Original:     0x0236FA3C
 *---------------------------------------------------------------------------*/
void acsign_sha1_update(Sha1Context *context, const void *data, u32 size)
{
    const u8   *bytes = (const u8 *)data;
    u32        *words;
    u32         word;           /* also the new message length */
    int         wordIndex, byteIndex, endWord, endByte;

    if (size == 0)
    {
        return;
    }
    word = context->lengthLow + (size << 3);
    if (word < context->lengthLow)
    {
        context->lengthHigh++;
    }
    context->lengthHigh += size >> 29;
    context->lengthLow = word;

    if (context->blockBytes != 0)
    {
        words = context->block;
        wordIndex = context->blockBytes >> 2;
        byteIndex = context->blockBytes & 3;

        if (context->blockBytes + size >= SHA1_BLOCK_SIZE)
        {
            word = words[wordIndex];
            switch (byteIndex)
            {
            case 0:
                word = (u32)*bytes++ << 24;
            case 1:
                word |= (u32)*bytes++ << 16;
            case 2:
                word |= (u32)*bytes++ << 8;
            case 3:
                word |= (u32)*bytes++;
            }
            words[wordIndex++] = word;
            for (; wordIndex < SHA1_BLOCK_WORDS; wordIndex++)
            {
                LOAD_WORD(bytes, word);
                words[wordIndex] = word;
            }
            size -= SHA1_BLOCK_SIZE - context->blockBytes;
            context->processBlocks(context, words, SHA1_BLOCK_SIZE);
            context->blockBytes = 0;
        }
        else
        {
            context->blockBytes += size;
            if (byteIndex + size < 4)
            {
                word = words[wordIndex];
                switch (byteIndex)
                {
                case 0:
                    word = (u32)*bytes++ << 24;
                    if (--size == 0)
                    {
                        break;
                    }
                case 1:
                    word |= (u32)*bytes++ << 16;
                    if (--size == 0)
                    {
                        break;
                    }
                case 2:
                    word |= (u32)*bytes++ << 8;
                }
                words[wordIndex] = word;
            }
            else
            {
                endWord = context->blockBytes >> 2;
                endByte = context->blockBytes & 3;
                word = words[wordIndex];
                switch (byteIndex)
                {
                case 0:
                    word = (u32)*bytes++ << 24;
                case 1:
                    word |= (u32)*bytes++ << 16;
                case 2:
                    word |= (u32)*bytes++ << 8;
                case 3:
                    word |= (u32)*bytes++;
                }
                words[wordIndex++] = word;
                for (; wordIndex < endWord; wordIndex++)
                {
                    LOAD_WORD(bytes, word);
                    words[wordIndex] = word;
                }
                if (endByte)
                {
                    word = 0;
                    bytes += endByte;
                    switch (endByte)
                    {
                    case 3:
                        word = (u32)*--bytes << 8;
                    case 2:
                        word |= (u32)*--bytes << 16;
                    case 1:
                        word |= (u32)*--bytes << 24;
                    }
                    words[wordIndex] = word;
                }
            }
            return;
        }
    }

    words = context->block;
    for (; size >= SHA1_BLOCK_SIZE; size -= SHA1_BLOCK_SIZE)
    {
        for (wordIndex = SHA1_BLOCK_WORDS / 4; wordIndex > 0; wordIndex--)
        {
            LOAD_WORD(bytes, word);
            *words++ = word;
            LOAD_WORD(bytes, word);
            *words++ = word;
            LOAD_WORD(bytes, word);
            *words++ = word;
            LOAD_WORD(bytes, word);
            *words++ = word;
        }
        words = context->block;
        context->processBlocks(context, words, SHA1_BLOCK_SIZE);
    }

    context->blockBytes = (int)size;
    endWord = (int)size >> 2;
    for (wordIndex = 0; wordIndex < endWord; wordIndex++)
    {
        LOAD_WORD(bytes, word);
        words[wordIndex] = word;
    }
    word = 0;
    endByte = (int)size & 3;
    bytes += endByte;
    switch (endByte)
    {
    case 3:
        word = (u32)*--bytes << 8;
    case 2:
        word |= (u32)*--bytes << 16;
    case 1:
        word |= (u32)*--bytes << 24;
    }
    words[wordIndex] = word;
}

/*---------------------------------------------------------------------------*
  Name:         acsign_sha1_block

  Description:  processes size bytes of big-endian words (a multiple of 64).
                The message schedule W[t & 15] overwrites the 16-word
                window; the inputs still read from the caller's words until
                each of them has been replaced.

  Note:         not byte-identical to the original (code generation only:
                register allocation of a..e and some stack slots); same behaviour, checked by emulation with
                tools/match/emucheck.py (tools/match/emucheck_suite.txt).

  Original:     0x0236F6BC
 *---------------------------------------------------------------------------*/
void acsign_sha1_block(Sha1Context *context, const u32 *words, int size)
{
    u32         a;
    u32         b;
    u32         c;
    u32         d;
    u32         e;
    u32         temp;
    u32         schedule[SHA1_BLOCK_WORDS];
    const u32  *wordsMinus3;
    const u32  *wordsMinus14;
    const u32  *wordsMinus8;
    int         t;
    const u32  *wordsMinus16;

    a = context->h[0];
    b = context->h[1];
    c = context->h[2];
    d = context->h[3];
    e = context->h[4];
    for (;;)
    {
        for (t = 0; t < 16; t++)
        {
            temp = words[t] + e + SHA1_K_00_19 + ROTL(a, 5) + F_00_19(b, c, d);
            e = d;
            d = c;
            c = ROTL(b, 30);
            b = a;
            a = temp;
        }
        wordsMinus3 = words;
        for (t = 16; t < 20; t++)
        {
            if (t == 19)
            {
                wordsMinus3 = schedule;
            }
            temp = words[t & 15] ^ words[(t + 2) & 15] ^ words[(t + 8) & 15] ^ wordsMinus3[(t + 13) & 15];
            schedule[t & 15] = temp = ROTL(temp, 1);
            temp += e + SHA1_K_00_19 + ROTL(a, 5) + F_00_19(b, c, d);
            e = d;
            d = c;
            c = ROTL(b, 30);
            b = a;
            a = temp;
        }
        wordsMinus8 = words;
        wordsMinus14 = words;
        wordsMinus16 = words;
        for (t = 20; t < 40; t++)
        {
            if (t == 24)
            {
                wordsMinus8 = schedule;
            }
            if (t == 30)
            {
                wordsMinus14 = schedule;
            }
            if (t == 32)
            {
                wordsMinus16 = schedule;
            }
            temp = wordsMinus16[t & 15] ^ wordsMinus14[(t + 2) & 15] ^ wordsMinus8[(t + 8) & 15] ^ schedule[(t + 13) & 15];
            schedule[t & 15] = temp = ROTL(temp, 1);
            temp += e + SHA1_K_20_39 + ROTL(a, 5) + F_20_39(b, c, d);
            e = d;
            d = c;
            c = ROTL(b, 30);
            b = a;
            a = temp;
        }
        for (t = 40; t < 60; t++)
        {
            temp = schedule[t & 15] ^ schedule[(t + 2) & 15] ^ schedule[(t + 8) & 15] ^ schedule[(t + 13) & 15];
            schedule[t & 15] = temp = ROTL(temp, 1);
            temp += e + SHA1_K_40_59 + ROTL(a, 5) + F_40_59(b, c, d);
            e = d;
            d = c;
            c = ROTL(b, 30);
            b = a;
            a = temp;
        }
        for (t = 60; t < 80; t++)
        {
            temp = schedule[t & 15] ^ schedule[(t + 2) & 15] ^ schedule[(t + 8) & 15] ^ schedule[(t + 13) & 15];
            schedule[t & 15] = temp = ROTL(temp, 1);
            temp += e + SHA1_K_60_79 + ROTL(a, 5) + F_60_79(b, c, d);
            e = d;
            d = c;
            c = ROTL(b, 30);
            b = a;
            a = temp;
        }
        context->h[0] += a;
        context->h[1] += b;
        context->h[2] += c;
        context->h[3] += d;
        context->h[4] += e;
        size -= SHA1_BLOCK_SIZE;
        if (size <= 0)
        {
            break;
        }
        a = context->h[0];
        b = context->h[1];
        c = context->h[2];
        d = context->h[3];
        e = context->h[4];
        words += SHA1_BLOCK_WORDS;
    }
}

/*---------------------------------------------------------------------------*
  Name:         acsign_sha1_final

  Original:     0x0236F5B8
 *---------------------------------------------------------------------------*/
void acsign_sha1_final(u8 *digest, Sha1Context *context)
{
    static const u8 padding[4] = { 0x80, 0, 0, 0 };     /* 0x02373468 */
    u32        *words;
    int         wordIndex;
    u32         word;
    const u8   *pad;

    pad = padding;
    words = context->block;
    wordIndex = context->blockBytes >> 2;
    word = words[wordIndex];

    switch (context->blockBytes & 3)
    {
    case 0:
        word = (u32)*pad++ << 24;
    case 1:
        word |= (u32)*pad++ << 16;
    case 2:
        word |= (u32)*pad++ << 8;
    case 3:
        word |= (u32)*pad++;
    }
    words[wordIndex] = word;
    wordIndex++;
    if (context->blockBytes >= SHA1_BLOCK_SIZE - 8)
    {
        for (; wordIndex < SHA1_BLOCK_WORDS; wordIndex++)
        {
            words[wordIndex] = 0;
        }
        context->processBlocks(context, words, SHA1_BLOCK_SIZE);
        wordIndex = 0;
    }
    for (; wordIndex < SHA1_BLOCK_WORDS - 2; wordIndex++)
    {
        words[wordIndex] = 0;
    }
    words[SHA1_BLOCK_WORDS - 2] = context->lengthHigh;
    words[SHA1_BLOCK_WORDS - 1] = context->lengthLow;
    context->processBlocks(context, words, SHA1_BLOCK_SIZE);

    word = context->h[0];
    *digest++ = (u8)(word >> 24);
    *digest++ = (u8)(word >> 16);
    *digest++ = (u8)(word >> 8);
    *digest++ = (u8)word;
    word = context->h[1];
    *digest++ = (u8)(word >> 24);
    *digest++ = (u8)(word >> 16);
    *digest++ = (u8)(word >> 8);
    *digest++ = (u8)word;
    word = context->h[2];
    *digest++ = (u8)(word >> 24);
    *digest++ = (u8)(word >> 16);
    *digest++ = (u8)(word >> 8);
    *digest++ = (u8)word;
    word = context->h[3];
    *digest++ = (u8)(word >> 24);
    *digest++ = (u8)(word >> 16);
    *digest++ = (u8)(word >> 8);
    *digest++ = (u8)word;
    word = context->h[4];
    *digest++ = (u8)(word >> 24);
    *digest++ = (u8)(word >> 16);
    *digest++ = (u8)(word >> 8);
    *digest++ = (u8)word;
    context->blockBytes = 0;
}
