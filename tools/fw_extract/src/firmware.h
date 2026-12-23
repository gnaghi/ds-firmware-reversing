#ifndef FIRMWARE_H
#define FIRMWARE_H

#include <stdint.h>
#include <stddef.h>

#define FW_HEADER_SIZE 0x200

typedef struct {
    uint16_t part3_romaddr;      /* 000h: / 8 */
    uint16_t part4_romaddr;      /* 002h: / 8 */
    uint16_t part34_crc16;       /* 004h */
    uint16_t part12_crc16;       /* 006h */
    uint8_t  identifier[4];      /* 008h: usually "MACP" */
    uint16_t part1_romaddr;      /* 00Ch: / 2^(2+shift1) */
    uint16_t part1_ramaddr;      /* 00Eh */
    uint16_t part2_romaddr;      /* 010h: / 2^(2+shift3) */
    uint16_t part2_ramaddr;      /* 012h */
    uint16_t shift_amounts;      /* 014h */
    uint16_t part5_romaddr;      /* 016h: / 8 */
    uint8_t  timestamp[5];       /* 018h */
    uint8_t  console_type;       /* 01Dh */
    uint16_t unused1;            /* 01Eh */
    uint16_t user_settings_off;  /* 020h: / 8 */
    uint16_t unknown1;           /* 022h */
    uint16_t unknown2;           /* 024h */
    uint16_t part5_crc16;        /* 026h */
    uint16_t unused2;            /* 028h */
} __attribute__((packed)) FirmwareHeader;

#endif /* FIRMWARE_H */
