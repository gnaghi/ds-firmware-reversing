/*
 * fw_extract -- Nintendo DS firmware binary extractor.
 *
 * Reads a firmware binary and extracts all parts into separate files:
 *   - header.bin              (first 0x200 bytes)
 *   - wifi_calibration.bin    (bytes 0x2A..0x1FF of the header)
 *   - part1_arm9boot.bin      (decrypted+decompressed ARM9 boot code)
 *   - part2_arm7boot.bin      (decrypted+decompressed ARM7 boot code)
 *   - part3_arm9gui.bin       (decompressed ARM9 GUI code)
 *   - part4_arm7wifi.bin      (decompressed ARM7 WiFi code)
 *   - part5_guidata.bin       (decompressed GUI data / graphics)
 *   - user_settings_0.bin     (first user settings copy)
 *   - user_settings_1.bin     (second user settings copy)
 *   - wifi_ap1.bin .. wifi_ap3.bin  (WiFi access-point settings)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/stat.h>
#include <sys/types.h>

#include "firmware.h"
#include "crc16.h"
#include "lz77.h"
#include "huffman.h"
#include "blowfish.h"

/* ------------------------------------------------------------------ */
/* helpers                                                            */
/* ------------------------------------------------------------------ */

static int make_directory(const char *path)
{
#ifdef _WIN32
    return mkdir(path);
#else
    return mkdir(path, 0755);
#endif
}

static int write_file(const char *dir, const char *name,
                      const uint8_t *data, size_t len)
{
    char path[512];
    snprintf(path, sizeof(path), "%s/%s", dir, name);
    FILE *f = fopen(path, "wb");
    if (!f) {
        fprintf(stderr, "ERROR: cannot create %s\n", path);
        return -1;
    }
    fwrite(data, 1, len, f);
    fclose(f);
    printf("  wrote %s (%zu bytes)\n", path, len);
    return 0;
}

/* ------------------------------------------------------------------ */
/* Compute the end address of a compressed part 3/4/5 block.          */
/* We walk the Huffman header to find the second-stream offset and    */
/* then estimate a conservative upper bound.  For extraction of the   */
/* raw (encrypted) parts 1/2 we simply go up to the next known part.  */
/* ------------------------------------------------------------------ */

/* ------------------------------------------------------------------ */
/* main                                                               */
/* ------------------------------------------------------------------ */

static void print_crc(const char *what, uint16_t stored, uint16_t calc)
{
    printf("  %s : stored=0x%04X  calc=0x%04X  %s\n",
           what, stored, calc, (stored == calc) ? "OK" : "MISMATCH");
}

int main(int argc, char *argv[])
{
    uint8_t *part_buf[6] = { NULL };   /* decompressed parts, index = part number */
    uint32_t part_len[6] = { 0 };

    printf("Nintendo DS Firmware Extractor\n");
    printf("==============================\n\n");

    if (argc < 2 || argc > 3) {
        fprintf(stderr, "Usage: %s <firmware.bin> [output_dir]\n", argv[0]);
        return 1;
    }

    const char *fw_path = argv[1];
    const char *out_dir = (argc >= 3) ? argv[2] : "fw_out";

    /* ---- read firmware ---- */
    FILE *f = fopen(fw_path, "rb");
    if (!f) {
        fprintf(stderr, "ERROR: cannot open %s\n", fw_path);
        return 1;
    }
    fseek(f, 0, SEEK_END);
    long fw_size = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *fw = (uint8_t *)malloc((size_t)fw_size);
    if (!fw) { fclose(f); return 1; }
    fread(fw, 1, (size_t)fw_size, f);
    fclose(f);

    printf("Firmware file : %s\n", fw_path);
    printf("Firmware size : 0x%08lX (%ld bytes)\n\n", (unsigned long)fw_size, fw_size);

    if (fw_size < FW_HEADER_SIZE) {
        fprintf(stderr, "ERROR: file too small to contain a firmware header.\n");
        free(fw);
        return 1;
    }

    /* ---- parse header ---- */
    const FirmwareHeader *hdr = (const FirmwareHeader *)fw;

    uint32_t shift1 = (hdr->shift_amounts >> 0) & 7;
    uint32_t shift2 = (hdr->shift_amounts >> 3) & 7;
    uint32_t shift3 = (hdr->shift_amounts >> 6) & 7;
    uint32_t shift4 = (hdr->shift_amounts >> 9) & 7;

    uint32_t part1_rom = (uint32_t)hdr->part1_romaddr * (4u << shift1);
    uint32_t part1_ram = 0x02800000 - (uint32_t)hdr->part1_ramaddr * (4u << shift2);

    uint32_t part2_rom = (uint32_t)hdr->part2_romaddr * (4u << shift3);
    uint32_t part2_ram_base = (hdr->shift_amounts & 0x1000) ? 0x02800000 : 0x03810000;
    uint32_t part2_ram = part2_ram_base - (uint32_t)hdr->part2_ramaddr * (4u << shift4);

    uint32_t part3_rom = (uint32_t)hdr->part3_romaddr * 8;
    uint32_t part4_rom = (uint32_t)hdr->part4_romaddr * 8;
    uint32_t part5_rom = (uint32_t)hdr->part5_romaddr * 8;

    uint32_t user_off  = (uint32_t)hdr->user_settings_off * 8;

    printf("--- Header fields ---\n");
    printf("Identifier     : %c%c%c%c (0x%02X%02X%02X%02X)\n",
           hdr->identifier[0], hdr->identifier[1],
           hdr->identifier[2], hdr->identifier[3],
           hdr->identifier[0], hdr->identifier[1],
           hdr->identifier[2], hdr->identifier[3]);
    printf("Console type   : 0x%02X", hdr->console_type);
    switch (hdr->console_type) {
        case 0xFF: printf(" (DS original)\n"); break;
        case 0x20: printf(" (DS Lite)\n"); break;
        case 0x43: printf(" (iQue DS)\n"); break;
        case 0x63: printf(" (iQue DS Lite)\n"); break;
        case 0x57: printf(" (DSi)\n"); break;
        default:   printf(" (unknown)\n"); break;
    }
    printf("Timestamp      : %02X/%02X/%02X%02X %02X:00\n",
           hdr->timestamp[1], hdr->timestamp[0],
           hdr->timestamp[3], hdr->timestamp[2],
           hdr->timestamp[4]);
    printf("Shift amounts  : 0x%04X\n", hdr->shift_amounts);
    printf("\n");

    printf("--- Part addresses ---\n");
    printf("Part 1 (ARM9 boot)  : ROM 0x%08X  -> RAM 0x%08X\n", part1_rom, part1_ram);
    printf("Part 2 (ARM7 boot)  : ROM 0x%08X  -> RAM 0x%08X\n", part2_rom, part2_ram);
    printf("Part 3 (ARM9 GUI)   : ROM 0x%08X\n", part3_rom);
    printf("Part 4 (ARM7 WiFi)  : ROM 0x%08X\n", part4_rom);
    printf("Part 5 (GUI data)   : ROM 0x%08X\n", part5_rom);
    printf("User settings       : ROM 0x%08X\n", user_off);
    printf("\n");

    /* The header CRCs cover the decompressed parts: they are checked after
       the extraction (see "CRC16 validation" below). */

    /* ---- create output directory ---- */
    make_directory(out_dir);

    /* ---- extract header ---- */
    printf("--- Extracting parts ---\n");
    write_file(out_dir, "header.bin", fw, FW_HEADER_SIZE);

    /* ---- WiFi calibration data (0x2A..0x1FF) ---- */
    write_file(out_dir, "wifi_calibration.bin", fw + 0x2A, FW_HEADER_SIZE - 0x2A);

    /* ---- Init Blowfish for boot code decryption ---- */
    /* idcode is the firmware identifier at offset 8, read as a little-endian u32 */
    {
        uint32_t idcode = (uint32_t)fw[8]
                        | ((uint32_t)fw[9]  << 8)
                        | ((uint32_t)fw[10] << 16)
                        | ((uint32_t)fw[11] << 24);
        blowfish_init_keycode(idcode, 2, 0x0C);
        printf("Blowfish key initialised (idcode=0x%08X, level=2)\n\n", idcode);
    }

    /* ---- Part 2: ARM7 boot (decrypt + LZ77 decompress) ---- */
    /* NOTE: ARM7 must be decompressed first (same as fwunpack) because
       the keycode state is sequential. */
    {
        uint32_t p2_end = part3_rom;
        if (part1_rom > part2_rom && part1_rom < p2_end) p2_end = part1_rom;
        if (p2_end > (uint32_t)fw_size) p2_end = (uint32_t)fw_size;
        uint32_t p2_avail = (p2_end > part2_rom) ? (p2_end - part2_rom) : 0;

        if (part2_rom < (uint32_t)fw_size && p2_avail > 0) {
            uint32_t dec_size = lz77_decrypt_decompress(
                fw + part2_rom, NULL, p2_avail);
            printf("  Part 2 (ARM7 boot) decompressed size: 0x%08X (%u bytes)\n",
                   dec_size, dec_size);
            if (dec_size > 0) {
                uint8_t *buf = (uint8_t *)malloc(dec_size);
                if (buf) {
                    lz77_decrypt_decompress(fw + part2_rom, buf, p2_avail);
                    write_file(out_dir, "part2_arm7boot.bin", buf, dec_size);
                    part_buf[2] = buf;   /* kept for the CRC checks */
                    part_len[2] = dec_size;
                }
            }
        } else {
            printf("  WARNING: Part 2 address 0x%08X out of range\n", part2_rom);
        }
    }

    /* ---- Part 1: ARM9 boot (decrypt + LZ77 decompress) ---- */
    {
        uint32_t p1_end = part3_rom;
        if (part2_rom > part1_rom && part2_rom < p1_end) p1_end = part2_rom;
        if (p1_end > (uint32_t)fw_size) p1_end = (uint32_t)fw_size;
        uint32_t p1_avail = (p1_end > part1_rom) ? (p1_end - part1_rom) : 0;

        if (part1_rom < (uint32_t)fw_size && p1_avail > 0) {
            uint32_t dec_size = lz77_decrypt_decompress(
                fw + part1_rom, NULL, p1_avail);
            printf("  Part 1 (ARM9 boot) decompressed size: 0x%08X (%u bytes)\n",
                   dec_size, dec_size);
            if (dec_size > 0) {
                uint8_t *buf = (uint8_t *)malloc(dec_size);
                if (buf) {
                    lz77_decrypt_decompress(fw + part1_rom, buf, p1_avail);
                    write_file(out_dir, "part1_arm9boot.bin", buf, dec_size);
                    part_buf[1] = buf;   /* kept for the CRC checks */
                    part_len[1] = dec_size;
                }
            }
        } else {
            printf("  WARNING: Part 1 address 0x%08X out of range\n", part1_rom);
        }
    }

    /* ---- Part 3: ARM9 GUI (Huffman decompressed) ---- */
    if (part3_rom < (uint32_t)fw_size) {
        uint32_t dec_size = huffman_decompress(NULL, fw + part3_rom);
        printf("  Part 3 decompressed size: 0x%08X (%u bytes)\n", dec_size, dec_size);
        if (dec_size > 0) {
            uint8_t *buf = (uint8_t *)malloc(dec_size);
            if (buf) {
                huffman_decompress(buf, fw + part3_rom);
                write_file(out_dir, "part3_arm9gui.bin", buf, dec_size);
                part_buf[3] = buf;   /* kept for the CRC checks */
                part_len[3] = dec_size;
            }
        }
    } else {
        printf("  WARNING: Part 3 address 0x%08X out of range\n", part3_rom);
    }

    /* ---- Part 4: ARM7 WiFi (Huffman decompressed) ---- */
    if (part4_rom < (uint32_t)fw_size) {
        uint32_t dec_size = huffman_decompress(NULL, fw + part4_rom);
        printf("  Part 4 decompressed size: 0x%08X (%u bytes)\n", dec_size, dec_size);
        if (dec_size > 0) {
            uint8_t *buf = (uint8_t *)malloc(dec_size);
            if (buf) {
                huffman_decompress(buf, fw + part4_rom);
                write_file(out_dir, "part4_arm7wifi.bin", buf, dec_size);
                part_buf[4] = buf;   /* kept for the CRC checks */
                part_len[4] = dec_size;
            }
        }
    } else {
        printf("  WARNING: Part 4 address 0x%08X out of range\n", part4_rom);
    }

    /* ---- Part 5: GUI data (Huffman decompressed) ---- */
    if (part5_rom < (uint32_t)fw_size) {
        uint32_t dec_size = huffman_decompress(NULL, fw + part5_rom);
        printf("  Part 5 decompressed size: 0x%08X (%u bytes)\n", dec_size, dec_size);
        if (dec_size > 0) {
            uint8_t *buf = (uint8_t *)malloc(dec_size);
            if (buf) {
                huffman_decompress(buf, fw + part5_rom);
                write_file(out_dir, "part5_guidata.bin", buf, dec_size);
                part_buf[5] = buf;   /* kept for the CRC checks */
                part_len[5] = dec_size;
            }
        }
    } else {
        printf("  WARNING: Part 5 address 0x%08X out of range\n", part5_rom);
    }

    /* ---- User settings (two copies, each 0x100 bytes) ---- */
    if (user_off + 0x200 <= (uint32_t)fw_size) {
        write_file(out_dir, "user_settings_0.bin", fw + user_off, 0x100);
        write_file(out_dir, "user_settings_1.bin", fw + user_off + 0x100, 0x100);

        /* Validate user settings CRC (first 0x70 bytes, CRC at 0x72) */
        for (int copy = 0; copy < 2; copy++) {
            const uint8_t *us = fw + user_off + copy * 0x100;
            uint16_t stored_crc = (uint16_t)us[0x72] | ((uint16_t)us[0x73] << 8);
            uint16_t calc_crc   = crc16(0xFFFF, us, 0x70);
            printf("  User settings %d CRC16: stored=0x%04X  calc=0x%04X  %s\n",
                   copy, stored_crc, calc_crc,
                   (stored_crc == calc_crc) ? "OK" : "MISMATCH");
        }
    } else if (user_off < (uint32_t)fw_size) {
        printf("  WARNING: user settings partially out of range\n");
    } else {
        printf("  WARNING: user settings address 0x%08X out of range\n", user_off);
    }

    /* ---- WiFi access point settings (3 slots, each 0x100 bytes) ---- */
    /* Located right after the header at offset 0x1 in the user_settings area?
       No -- WiFi AP settings are typically at firmware offset 0x3FA00 (for 256K
       firmware) or more generally at user_off - 0x400.  Each slot is 0x100 bytes.
       Actually, according to GBATEK, WiFi AP slots are at:
         user_off - 0x400 + slot*0x100
       for slots 0..2.  But in practice the location can vary.  We'll use the
       common formula: they reside 0x400 bytes before the user settings area. */
    {
        uint32_t wifi_ap_base = user_off - 0x400;
        if (wifi_ap_base + 0x300 <= (uint32_t)fw_size) {
            const char *ap_names[] = { "wifi_ap1.bin", "wifi_ap2.bin", "wifi_ap3.bin" };
            for (int i = 0; i < 3; i++) {
                write_file(out_dir, ap_names[i],
                           fw + wifi_ap_base + (uint32_t)(i * 0x100), 0x100);
            }
        } else {
            printf("  WARNING: WiFi AP settings out of range (base 0x%08X)\n",
                   wifi_ap_base);
        }
    }

    /* ---- CRC16 checks (kameware/docs/spec/02_flash_image.md section 2.5) ---- */
    printf("\n--- CRC16 validation ---\n");
    {
        /* header 0x06: decompressed part 1 then part 2, init 0xFFFF */
        uint16_t crc = crc16(0xFFFF, part_buf[1], part_len[1]);
        crc = crc16(crc, part_buf[2], part_len[2]);
        print_crc("Parts 1+2 (header 0x06)", hdr->part12_crc16, crc);

        /* header 0x04: decompressed part 3 then part 4, init 0xFFFF */
        crc = crc16(0xFFFF, part_buf[3], part_len[3]);
        crc = crc16(crc, part_buf[4], part_len[4]);
        print_crc("Parts 3+4 (header 0x04)", hdr->part34_crc16, crc);

        /* header 0x26: decompressed part 5, init 0xFFFF */
        crc = crc16(0xFFFF, part_buf[5], part_len[5]);
        print_crc("Part 5    (header 0x26)", hdr->part5_crc16, crc);

        /* flash 0x2A: WiFi calibration [0x2C, 0x2C + size), init 0 */
        uint16_t wifi_size = (uint16_t)(fw[0x2C] | (fw[0x2D] << 8));
        if (0x2Cu + wifi_size <= (uint32_t)fw_size) {
            crc = crc16(0x0000, fw + 0x2C, wifi_size);
            print_crc("WiFi calibration (0x2A)", (uint16_t)(fw[0x2A] | (fw[0x2B] << 8)), crc);
        }

        /* access points: bytes 0x00..0xFD of each slot, CRC at +0xFE, init 0
           (not checked by the firmware itself) */
        uint32_t ap_base = user_off - 0x400;
        for (int i = 0; i < 3 && ap_base + 0x300 <= (uint32_t)fw_size; i++) {
            const uint8_t *ap = fw + ap_base + (uint32_t)(i * 0x100);
            char label[32];
            snprintf(label, sizeof label, "Access point %d (+0xFE)  ", i + 1);
            print_crc(label, (uint16_t)(ap[0xFE] | (ap[0xFF] << 8)), crc16(0x0000, ap, 0xFE));
        }
    }

    for (int i = 0; i < 6; i++)
        free(part_buf[i]);

    printf("\nDone.\n");

    free(fw);
    return 0;
}
