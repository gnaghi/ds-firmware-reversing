#include <nds.h>
#include <fat.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Firmware is 256KB (0x40000 bytes) for NDS/NDS Lite
// Could be 512KB for iQue DS
#define FW_SIZE_256K  0x40000
#define FW_SIZE_512K  0x80000

int main(void)
{
    consoleDemoInit();

    iprintf("=== DS Firmware Dumper ===\n\n");

    // Initialize FAT for SD card access
    if (!fatInitDefault()) {
        iprintf("FAT init failed!\n");
        iprintf("Insert SD card and retry.\n");
        while (1)
            swiWaitForVBlank();
    }
    iprintf("SD card initialized.\n\n");

    // Read firmware header first to determine size
    u8 header[0x200];
    readFirmware(0, header, 0x200);

    // Console type at offset 0x1D
    u8 console_type = header[0x1D];

    // Chip size from header at offset 0x14, bits 12-15 encode a multiplier
    u16 shift_data = *(u16 *)(header + 0x14);
    u32 chip_size = (u32)(((shift_data >> 12) & 0xF) * 128 * 1024);
    if (chip_size == 0)
        chip_size = FW_SIZE_256K;

    iprintf("Console type: ");
    switch (console_type) {
    case 0xFF: iprintf("Nintendo DS\n"); break;
    case 0x20: iprintf("Nintendo DS Lite\n"); break;
    case 0x57: iprintf("Nintendo DSi\n"); break;
    case 0x43: iprintf("iQue DS\n"); break;
    case 0x63: iprintf("iQue DS Lite\n"); break;
    default:   iprintf("Unknown (0x%02X)\n", console_type); break;
    }
    iprintf("Firmware size: %lu KB\n", (unsigned long)(chip_size / 1024));
    iprintf("Identifier: %c%c%c%c\n\n",
            header[8], header[9], header[10], header[11]);

    // Allocate buffer for full firmware
    iprintf("Reading firmware...\n");
    u8 *fw_buf = (u8 *)malloc(chip_size);
    if (!fw_buf) {
        iprintf("Memory allocation failed!\n");
        while (1)
            swiWaitForVBlank();
    }

    // Read in 4KB chunks with progress display
    u32 chunk = 4096;
    for (u32 offset = 0; offset < chip_size; offset += chunk) {
        u32 len = (offset + chunk > chip_size) ? (chip_size - offset) : chunk;
        readFirmware(offset, fw_buf + offset, len);

        if ((offset % 0x10000) == 0) {
            iprintf("\r  %lu / %lu KB",
                    (unsigned long)(offset / 1024),
                    (unsigned long)(chip_size / 1024));
        }
    }
    iprintf("\r  %lu / %lu KB\n",
            (unsigned long)(chip_size / 1024),
            (unsigned long)(chip_size / 1024));
    iprintf("Firmware read complete!\n\n");

    // Generate output filename based on console type
    char filename[64];
    snprintf(filename, sizeof(filename), "/firmware_%02X.bin", console_type);

    // Write firmware dump to SD card
    iprintf("Writing to %s ...\n", filename);
    FILE *f = fopen(filename, "wb");
    if (!f) {
        iprintf("Failed to open file!\n");
        free(fw_buf);
        while (1)
            swiWaitForVBlank();
    }

    size_t written = fwrite(fw_buf, 1, chip_size, f);
    fclose(f);
    free(fw_buf);

    if (written == chip_size) {
        iprintf("Success! %lu bytes written.\n\n", (unsigned long)written);
    } else {
        iprintf("Write error: only %lu bytes.\n\n", (unsigned long)written);
    }

    // Display firmware header information
    u16 user_settings_offset = (*(u16 *)(header + 0x20)) * 8;
    iprintf("--- Header Info ---\n");
    iprintf("User Settings: 0x%05X\n", user_settings_offset);

    // Parse shift amounts from offset 0x14
    u16 shifts = *(u16 *)(header + 0x14);
    u8 shift1 = shifts & 7;
    u8 shift2 = (shifts >> 3) & 7;
    u8 shift3 = (shifts >> 6) & 7;
    u8 shift4 = (shifts >> 9) & 7;
    (void)shift2;
    (void)shift4;

    u32 part1_rom = (u32)(*(u16 *)(header + 0x0C)) << (2 + shift1);
    u32 part2_rom = (u32)(*(u16 *)(header + 0x10)) << (2 + shift3);
    u32 part3_rom = (u32)(*(u16 *)(header + 0x00)) * 8;
    u32 part4_rom = (u32)(*(u16 *)(header + 0x02)) * 8;
    u32 part5_rom = (u32)(*(u16 *)(header + 0x16)) * 8;

    iprintf("Part1 (ARM9 boot): 0x%05lX\n", (unsigned long)part1_rom);
    iprintf("Part2 (ARM7 boot): 0x%05lX\n", (unsigned long)part2_rom);
    iprintf("Part3 (ARM9 GUI):  0x%05lX\n", (unsigned long)part3_rom);
    iprintf("Part4 (ARM7 WiFi): 0x%05lX\n", (unsigned long)part4_rom);
    iprintf("Part5 (GFX data):  0x%05lX\n", (unsigned long)part5_rom);

    iprintf("\nPress START to exit.\n");
    while (1) {
        swiWaitForVBlank();
        scanKeys();
        if (keysDown() & KEY_START)
            break;
    }

    return 0;
}
