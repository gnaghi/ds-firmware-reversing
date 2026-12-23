#ifndef LZ77_H
#define LZ77_H

#include <stdint.h>
#include <stddef.h>

/*
 * Decompress LZ77/LZSS data (type 10h, GBA/NDS format).
 *
 * src points to the compressed data (starting with the 4-byte header:
 *   byte 0 = 0x10, bytes 1-3 = decompressed size in little-endian).
 *
 * dest must be pre-allocated to at least the decompressed size.
 *
 * Returns the decompressed size, or 0 on error.
 */
uint32_t lz77_decompress(const uint8_t *src, uint8_t *dest, size_t src_size);

/*
 * Read the decompressed size from an LZ77-compressed stream without
 * actually decompressing it.
 */
uint32_t lz77_get_decompressed_size(const uint8_t *src);

/*
 * Decrypt (Blowfish) + decompress (LZ77) a firmware boot code section.
 *
 * The data is encrypted in 8-byte blocks; each block is decrypted then
 * fed byte-by-byte into the LZ77 decompressor.  The LZ77 variant here
 * uses 16-bit writes (matching the DS BIOS SWI 12h behaviour).
 *
 * blowfish_init_keycode() must have been called before this function.
 *
 * src        -- pointer to the encrypted+compressed data in the firmware
 * dest       -- pre-allocated output buffer (NULL to query size only)
 * src_size   -- maximum bytes available from src
 *
 * Returns the decompressed size, or 0 on error.
 */
uint32_t lz77_decrypt_decompress(const uint8_t *src, uint8_t *dest,
                                  size_t src_size);

#endif /* LZ77_H */
