#include "lz77.h"
#include "blowfish.h"
#include <string.h>

uint32_t lz77_get_decompressed_size(const uint8_t *src)
{
    if ((src[0] & 0xF0) != 0x10) {
        return 0;
    }
    return (uint32_t)src[1] | ((uint32_t)src[2] << 8) | ((uint32_t)src[3] << 16);
}

uint32_t lz77_decompress(const uint8_t *src, uint8_t *dest, size_t src_size)
{
    if (src_size < 4) return 0;
    if ((src[0] & 0xF0) != 0x10) return 0;

    uint32_t decomp_size = lz77_get_decompressed_size(src);
    if (decomp_size == 0) return 0;

    uint32_t src_pos = 4;
    uint32_t dst_pos = 0;

    while (dst_pos < decomp_size && src_pos < src_size) {
        uint8_t flags = src[src_pos++];

        for (int i = 0; i < 8 && dst_pos < decomp_size; i++) {
            if (flags & 0x80) {
                /* Back-reference */
                if (src_pos + 1 >= src_size) return dst_pos;

                uint8_t b0 = src[src_pos++];
                uint8_t b1 = src[src_pos++];

                uint32_t length = ((b0 >> 4) & 0x0F) + 3;
                uint32_t offset = (((uint32_t)(b0 & 0x0F) << 8) | b1) + 1;

                if (offset > dst_pos) return 0; /* invalid reference */

                for (uint32_t j = 0; j < length && dst_pos < decomp_size; j++) {
                    dest[dst_pos] = dest[dst_pos - offset];
                    dst_pos++;
                }
            } else {
                /* Literal byte */
                if (src_pos >= src_size) return dst_pos;
                dest[dst_pos++] = src[src_pos++];
            }
            flags <<= 1;
        }
    }

    return dst_pos;
}

/* ------------------------------------------------------------------ */
/* Encrypted streaming reader (mirrors fwunpack get_encrypted_data)    */
/* ------------------------------------------------------------------ */

typedef struct {
    const uint8_t *base;     /* start of encrypted data in firmware   */
    size_t         max;      /* bytes available from base              */
    size_t         offset;   /* next 8-byte block to load from base   */
    uint8_t        buf[8];   /* decrypted 8-byte block                */
    int            pos;      /* next byte position inside buf (0..7)  */
} EncReader;

static void enc_init(EncReader *r, const uint8_t *src, size_t src_size)
{
    r->base   = src;
    r->max    = src_size;
    r->offset = 0;
    r->pos    = 0;

    /* Load and decrypt the first block */
    if (src_size >= 8) {
        memcpy(r->buf, src, 8);
        blowfish_decrypt_64bit(r->buf);
    }
    r->offset = 8;
}

static uint8_t enc_get_u8(EncReader *r)
{
    if (r->pos >= 8) {
        /* Load next 8-byte block */
        if (r->offset + 8 <= r->max) {
            memcpy(r->buf, r->base + r->offset, 8);
        } else {
            memset(r->buf, 0, 8);
            size_t avail = (r->offset < r->max) ? (r->max - r->offset) : 0;
            if (avail > 0) memcpy(r->buf, r->base + r->offset, avail);
        }
        blowfish_decrypt_64bit(r->buf);
        r->offset += 8;
        r->pos = 0;
    }
    return r->buf[r->pos++];
}

/* ------------------------------------------------------------------ */
/* LZ77 decompress from encrypted stream (16-bit write variant)        */
/* This matches the DS BIOS SWI 12h / fwunpack decrypt_decompress.     */
/* ------------------------------------------------------------------ */

uint32_t lz77_decrypt_decompress(const uint8_t *src, uint8_t *dest,
                                  size_t src_size)
{
    EncReader rd;
    enc_init(&rd, src, src_size);

    /* Read the 4-byte LZ77 header through the encrypted stream */
    uint8_t type_byte = enc_get_u8(&rd);
    uint8_t s0        = enc_get_u8(&rd);
    uint8_t s1        = enc_get_u8(&rd);
    uint8_t s2        = enc_get_u8(&rd);

    if ((type_byte & 0xF0) != 0x10)
        return 0;

    uint32_t decomp_size = (uint32_t)s0 | ((uint32_t)s1 << 8) | ((uint32_t)s2 << 16);
    if (decomp_size == 0)
        return 0;

    if (!dest)
        return decomp_size;  /* size-query mode */

    /*
     * 16-bit write LZ77 decompressor, reading byte-by-byte from the
     * encrypted stream.  Accumulates 2 bytes before writing to dest.
     */
    int      byte_count  = 0;
    int      byte_shift  = 0;
    uint32_t write_value = 0;
    uint32_t len         = decomp_size;

    while (len > 0) {
        uint8_t flags = enc_get_u8(&rd);

        if (flags == 0) {
            /* All 8 blocks are literals */
            for (int i = 0; i < 8; i++) {
                write_value |= ((uint32_t)enc_get_u8(&rd) << byte_shift);
                byte_shift += 8;
                byte_count++;
                if (byte_count == 2) {
                    dest[0] = (uint8_t)(write_value);
                    dest[1] = (uint8_t)(write_value >> 8);
                    dest += 2;
                    byte_count  = 0;
                    byte_shift  = 0;
                    write_value = 0;
                }
                if (--len == 0) return decomp_size;
            }
        } else {
            for (int i = 0; i < 8; i++) {
                if (flags & 0x80) {
                    /* Back-reference */
                    uint16_t data = (uint16_t)enc_get_u8(&rd) << 8;
                    data |= enc_get_u8(&rd);
                    int      length = (data >> 12) + 3;
                    int      offset = (data & 0x0FFF);
                    uint8_t *window = dest + byte_count - offset - 1;

                    for (int j = 0; j < length; j++) {
                        write_value |= ((uint32_t)(*(window++)) << byte_shift);
                        byte_shift += 8;
                        byte_count++;
                        if (byte_count == 2) {
                            dest[0] = (uint8_t)(write_value);
                            dest[1] = (uint8_t)(write_value >> 8);
                            dest += 2;
                            byte_count  = 0;
                            byte_shift  = 0;
                            write_value = 0;
                        }
                        if (--len == 0) return decomp_size;
                    }
                } else {
                    /* Literal */
                    write_value |= ((uint32_t)enc_get_u8(&rd) << byte_shift);
                    byte_shift += 8;
                    byte_count++;
                    if (byte_count == 2) {
                        dest[0] = (uint8_t)(write_value);
                        dest[1] = (uint8_t)(write_value >> 8);
                        dest += 2;
                        byte_count  = 0;
                        byte_shift  = 0;
                        write_value = 0;
                    }
                    if (--len == 0) return decomp_size;
                }
                flags <<= 1;
            }
        }
    }

    return decomp_size;
}
