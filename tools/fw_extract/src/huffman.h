#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <stdint.h>
#include <stddef.h>

/*
 * Decompress firmware parts 3, 4, 5 using the dual-Huffman scheme.
 *
 * If dest is NULL, only the decompressed size is returned (no decompression).
 * src points to the start of the compressed block in firmware.
 *
 * Returns the decompressed size.
 */
uint32_t huffman_decompress(uint8_t *dest, const uint8_t *src);

#endif /* HUFFMAN_H */
