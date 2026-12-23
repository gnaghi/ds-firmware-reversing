#ifndef CRC16_H
#define CRC16_H

#include <stdint.h>
#include <stddef.h>

/* Reflected CRC-16, polynomial 0x8005 (0xA001), no final XOR.
   The firmware uses two initial values: 0xFFFF (header CRCs of the
   decompressed parts, user settings) and 0x0000 (WiFi calibration block,
   access points). Pass the previous result to continue over several
   buffers. See kameware/docs/spec/02_flash_image.md section 2.5. */
uint16_t crc16(uint16_t crc, const uint8_t *data, size_t len);

#endif /* CRC16_H */
