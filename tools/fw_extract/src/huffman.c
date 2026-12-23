/*
 * Dual-Huffman decompression for NDS firmware parts 3, 4, 5.
 *
 * Reimplemented in C from fwunpack's part345_comp.cpp.
 *
 * The compressed format uses two separate Huffman-coded bitstreams:
 *   - Stream 0 (starting at offset 12): encodes literal bytes and
 *     back-reference length tokens.
 *   - Stream 1 (starting at the offset stored at bytes 8-11, big-endian):
 *     encodes back-reference distances.
 *
 * Each stream carries its own Huffman tree embedded in the bitstream
 * (built on-the-fly from the leading bits).
 *
 * Literal values 0x000..0x0FF represent raw bytes.
 * Values 0x100..0x1FF trigger a back-reference whose copy length is
 * (value - 253) and whose distance comes from stream 1.
 */

#include "huffman.h"
#include <string.h>

/* ---- helpers ---- */

static uint32_t get_u32_be(const uint8_t *data, int offset)
{
    return ((uint32_t)data[offset + 0] << 24)
         | ((uint32_t)data[offset + 1] << 16)
         | ((uint32_t)data[offset + 2] <<  8)
         | ((uint32_t)data[offset + 3] <<  0);
}

/* ---- bitstream reader ---- */

typedef struct {
    uint32_t shift;
    uint32_t dat1;          /* tree-node base index */
    const uint8_t *addr;    /* next read pointer    */
    uint32_t data;          /* current 32-bit window (MSB first) */
    uint32_t dat4;          /* root of the decoded tree */
} DataBits;

static uint8_t get_bit(DataBits *db)
{
    uint8_t bit = (uint8_t)(db->data >> 31);
    if (db->shift == 31) {
        db->data = get_u32_be(db->addr, 0);
        db->addr += 4;
        db->shift = 0;
    } else {
        db->data <<= 1;
        db->shift += 1;
    }
    return bit;
}

static uint32_t get_bits(DataBits *db, uint32_t num_bits)
{
    uint32_t retval = db->data >> (32 - num_bits);

    if ((db->shift + num_bits) == 32) {
        db->data = get_u32_be(db->addr, 0);
        db->addr += 4;
        db->shift = 0;
    } else if ((db->shift + num_bits) < 32) {
        db->data <<= num_bits;
        db->shift += num_bits;
    } else {
        /* 32 < (shift + num_bits) < 64 */
        uint32_t temp = get_u32_be(db->addr, 0);
        db->addr += 4;
        retval |= temp >> (64 - (db->shift + num_bits));
        db->shift += (num_bits - 32);
        db->data = temp << db->shift;
    }
    return retval;
}

/* ---- tables ---- */

static uint16_t data_table_0[0x100];    /* temp stack for tree building  */
static uint16_t data_table_1[0x800];    /* tree 0: left children         */
static uint16_t data_table_2[0x800];    /* tree 0: right children        */
static uint16_t data_table_3[0x2000];   /* tree 1: left children         */
static uint16_t data_table_4[0x2000];   /* tree 1: right children        */

/* ---- main entry point ---- */

uint32_t huffman_decompress(uint8_t *dest, const uint8_t *src)
{
    uint32_t decompressed_size;
    uint32_t size;
    uint32_t offset;
    uint32_t bits;
    uint16_t data;
    uint32_t temp_data;
    int loop;
    uint16_t *temp_table;

    /* Decompressed size is 24-bit big-endian at offset 4 (top byte ignored). */
    size = get_u32_be(src, 4) & 0x00FFFFFF;
    decompressed_size = size;

    if (dest == NULL) {
        return decompressed_size;
    }

    /* Offset to the second bitstream. */
    offset = get_u32_be(src, 8);

    /* Initialise stream 0. */
    DataBits db0;
    db0.shift = 0;
    db0.dat1  = 0x200;
    db0.addr  = src + 12;
    db0.data  = 0;

    /* Initialise stream 1. */
    DataBits db1;
    db1.shift = 0;
    db1.dat1  = 0x800;
    db1.addr  = src + offset;
    db1.data  = 0;

    /* Prime both bitstreams (read first 32 bits). */
    get_bits(&db0, 0x20);
    get_bits(&db1, 0x20);

    /* ---- Build Huffman tree 0 (literal / length) ---- */
    temp_table = data_table_0;
    data = (uint16_t)db0.dat1;
    loop = 1;
    while (loop) {
        while ((bits = get_bit(&db0)) != 0) {
            *(temp_table++) = (uint16_t)(data | 0x8000);
            *(temp_table++) = (uint16_t)(data | 0x4000);
            data += 1;
        }

        bits = get_bits(&db0, 9);

        do {
            temp_data = *(--temp_table);
            if ((temp_data & 0x8000) == 0) {
                data_table_1[temp_data & 0x3FFF] = (uint16_t)bits;
                break;
            }
            data_table_2[temp_data & 0x3FFF] = (uint16_t)bits;
            bits = temp_data & 0x3FFF;
            if (temp_table == data_table_0) {
                loop = 0;
                break;
            }
        } while (temp_table != data_table_0);
    }
    db0.dat4 = bits;

    /* ---- Build Huffman tree 1 (distance) ---- */
    temp_table = data_table_0;
    data = (uint16_t)db1.dat1;
    loop = 1;
    while (loop) {
        while ((bits = get_bit(&db1)) != 0) {
            *(temp_table++) = (uint16_t)(data | 0x8000);
            *(temp_table++) = (uint16_t)(data | 0x4000);
            data += 1;
        }

        bits = get_bits(&db1, 11);

        do {
            temp_data = *(--temp_table);
            if ((temp_data & 0x8000) == 0) {
                data_table_3[temp_data & 0x3FFF] = (uint16_t)bits;
                break;
            }
            data_table_4[temp_data & 0x3FFF] = (uint16_t)bits;
            bits = temp_data & 0x3FFF;
            if (temp_table == data_table_0) {
                loop = 0;
                break;
            }
        } while (temp_table != data_table_0);
    }
    db1.dat4 = bits;

    /* ---- Decompress ---- */
    while (size > 0) {
        data = (uint16_t)db0.dat4;

        while (data >= 0x200) {
            bits = get_bit(&db0);
            if (bits == 0) {
                data = data_table_1[data];
            } else {
                data = data_table_2[data];
            }
        }

        if (data < 0x100) {
            /* Literal byte. */
            *(dest++) = (uint8_t)data;
            size--;
        } else {
            /* Back-reference. */
            temp_data = db1.dat4;

            while (temp_data >= 0x800) {
                bits = get_bit(&db1);
                if (bits == 0) {
                    temp_data = data_table_3[temp_data];
                } else {
                    temp_data = data_table_4[temp_data];
                }
            }

            uint32_t copy_length = data - 253;
            uint8_t *copy_source = (dest - temp_data) - 1;
            size -= copy_length;

            while (copy_length != 0) {
                *(dest++) = *(copy_source++);
                copy_length--;
            }
        }
    }

    return decompressed_size;
}
