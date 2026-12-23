#ifndef LZ77_ENC_H
#define LZ77_ENC_H

#include <stdint.h>
#include <stddef.h>

/*
 * LZ77 encoder for firmware parts 1 and 2, in the format the BIOS decodes
 * (kameware/docs/spec/02_flash_image.md section 2.3.1): type byte 0x10, 24-bit size, groups of one flag
 * byte (bit 7 first) and 8 tokens; a reference is 2 bytes, length 3..18, distance 2..4096
 * (distance 1 is never used: the BIOS writes 16 bits at a time).
 *
 * The input size must be even. Returns a malloc'ed stream and its size in *out_size,
 * or NULL on error.
 */
uint8_t *lz77_encode(const uint8_t *data, size_t size, size_t *out_size);

#endif /* LZ77_ENC_H */
