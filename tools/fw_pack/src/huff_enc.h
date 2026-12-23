#ifndef HUFF_ENC_H
#define HUFF_ENC_H

#include <stdint.h>
#include <stddef.h>

/*
 * Encoder for firmware parts 3, 4 and 5 (kameware/docs/spec/02_flash_image.md section 2.3.2): LZ tokens
 * (literals, lengths 3..258, distances 1..2048) whose symbols are Huffman-coded in two bit
 * streams, each starting with its own tree; 12-byte part header.
 *
 * Returns a malloc'ed part (header included, length a multiple of 4) and its size in *out_size,
 * or NULL on error.
 */
uint8_t *huff_encode(const uint8_t *data, size_t size, size_t *out_size);

#endif /* HUFF_ENC_H */
