#ifndef BLOWFISH_H
#define BLOWFISH_H

#include <stdint.h>
#include <stddef.h>

/*
 * Initialise the Blowfish key schedule from the NDS firmware key tables.
 *
 *   idcode  -- the 32-bit ID code (usually the firmware identifier cast as u32,
 *              e.g. "MACP" read as a little-endian u32).
 *   level   -- key-schedule depth (1, 2 or 3).
 *   modulo  -- modulo for keycode XOR (typically 0x0C for firmware).
 */
void blowfish_init_keycode(uint32_t idcode, uint32_t level, uint32_t modulo);

/*
 * Use other initial tables (0x1048 bytes: P[18] then S0..S3, little-endian words), e.g. read
 * from an ARM7 BIOS dump at offset 0x30. The pointer must stay valid.
 */
void blowfish_set_tables(const uint8_t *tables);

/*
 * Decrypt an 8-byte (64-bit) block in-place (reverse direction).
 */
void blowfish_decrypt_64bit(uint8_t *ptr);

/*
 * Encrypt an 8-byte (64-bit) block in-place (forward direction).
 */
void blowfish_encrypt_64bit(uint8_t *ptr);

#endif /* BLOWFISH_H */
