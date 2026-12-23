/*
 * fw_pack -- builds a flashable 256 KB Nintendo DS firmware image (the inverse of fw_extract).
 *
 * Specification: kameware/docs/spec/02_flash_image.md (sections 2.1-2.5, checklist in 2.10).
 *
 * Inputs:
 *   - the five decompressed parts (the files written by fw_extract, or replacements);
 *   - a dump of the target console's flash ("template"): header fields kept as they are
 *     (key, shifts, RAM addresses, timestamp, console type...), WiFi calibration block, access
 *     points and user settings are copied from it;
 *   - an ARM7 BIOS dump: the initial Blowfish tables are read from it (offset 0x30).
 * Output: the image, then a self-check that decodes every part back and compares it.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "lz77_enc.h"
#include "huff_enc.h"
#include "../../fw_extract/src/blowfish.h"
#include "../../fw_extract/src/crc16.h"
#include "../../fw_extract/src/huffman.h"
#include "../../fw_extract/src/lz77.h"

#define FLASH_SIZE          0x40000
#define WIFI_BLOCK_START    0x2A
#define PARTS_START         0x200
#define AP_SLOTS_START      0x3FA00
#define BIOS7_TABLES        0x30
#define BLOWFISH_TABLE_SIZE 0x1048

/* load limits (spec 02 sections 2.3.1, 2.3.2, 2.3.3) */
#define LOAD_BUFFER_SIZE    0x40000      /* parts 3+4 and part 5 staging buffer */
#define PART5_MAX_SIZE      0x3A7C0      /* decompressed, below the decoder work area */
#define BIOS_MAIN_RAM_END   0x027FEFE0
#define BIOS_WRAM_END       0x0380FBE0

typedef struct {
    const char *name;
    uint8_t    *data;     /* decompressed */
    size_t      size;
    uint8_t    *packed;   /* as stored in the flash */
    size_t      packed_size;
    uint32_t    offset;   /* flash offset */
} Part;

static uint8_t *read_file(const char *path, size_t *size)
{
    FILE *f = fopen(path, "rb");
    if (!f) { fprintf(stderr, "error: cannot open %s\n", path); exit(1); }
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *buf = malloc((size_t)n + 1);
    if (fread(buf, 1, (size_t)n, f) != (size_t)n) { fprintf(stderr, "error: cannot read %s\n", path); exit(1); }
    fclose(f);
    *size = (size_t)n;
    return buf;
}

static uint16_t get16(const uint8_t *p) { return (uint16_t)(p[0] | p[1] << 8); }
static void put16(uint8_t *p, uint32_t v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }
static uint32_t align_up(uint32_t v, uint32_t a) { return (v + a - 1) / a * a; }

static void usage(void)
{
    fprintf(stderr,
        "usage: fw_pack -t <console_dump.bin> -b <bios7.bin> -d <parts_dir> -o <out.bin>\n"
        "               [-1 part1.bin] [-2 part2.bin] [-3 part3.bin] [-4 part4.bin] [-5 part5.bin]\n"
        "  parts_dir holds the fw_extract outputs part1_arm9boot.bin .. part5_guidata.bin;\n"
        "               [-r9 addr] [-r7 addr]\n"
        "  -1..-5 override single parts. Header fields, WiFi calibration, access points and\n"
        "  user settings come from the console dump. -r9 / -r7 set the RAM address (= entry\n"
        "  point) of part 1 / part 2; an ARM7 address below 0x03000000 selects main memory.\n");
    exit(2);
}

/*
 * Write the RAM address of part 1 (cpu 9) or part 2 (cpu 7) into the header: distance below the
 * end of the area in units of 4 << shift (spec 02 section 2.1.2). The smallest shift that makes
 * the distance an exact 16-bit count is chosen. Returns non-zero if the address cannot be encoded.
 */
static int set_ram_address(uint8_t *header, int cpu, uint32_t address)
{
    uint16_t shifts = get16(header + 0x14);
    int main_memory = cpu == 9 || address < 0x03000000;
    uint32_t end = main_memory ? 0x02800000 : 0x03810000;
    int field_shift = cpu == 9 ? 3 : 9;

    if (address >= end) { fprintf(stderr, "error: RAM address 0x%08X is above the area end\n", address); return 1; }
    for (uint32_t s = 0; s < 8; s++) {
        uint32_t unit = 4u << s;
        uint32_t count = (end - address) / unit;
        if ((end - address) % unit || count > 0xFFFF)
            continue;
        shifts = (uint16_t)((shifts & ~(7u << field_shift)) | s << field_shift);
        if (cpu == 7)
            shifts = (uint16_t)(main_memory ? shifts | 0x1000 : shifts & ~0x1000u);
        put16(header + 0x14, shifts);
        put16(header + (cpu == 9 ? 0x0E : 0x12), count);
        return 0;
    }
    fprintf(stderr, "error: RAM address 0x%08X cannot be encoded in the header\n", address);
    return 1;
}

int main(int argc, char *argv[])
{
    const char *template_path = NULL, *bios_path = NULL, *dir = NULL, *out_path = NULL;
    const char *ram9_arg = NULL, *ram7_arg = NULL;
    const char *part_path[6] = { NULL };
    static const char *default_name[6] = { NULL, "part1_arm9boot.bin", "part2_arm7boot.bin",
        "part3_arm9gui.bin", "part4_arm7wifi.bin", "part5_guidata.bin" };

    for (int i = 1; i < argc; i++) {
        if (i + 1 >= argc) usage();
        if (!strcmp(argv[i], "-t")) template_path = argv[++i];
        else if (!strcmp(argv[i], "-b")) bios_path = argv[++i];
        else if (!strcmp(argv[i], "-d")) dir = argv[++i];
        else if (!strcmp(argv[i], "-o")) out_path = argv[++i];
        else if (!strcmp(argv[i], "-r9")) ram9_arg = argv[++i];
        else if (!strcmp(argv[i], "-r7")) ram7_arg = argv[++i];
        else if (argv[i][0] == '-' && argv[i][1] >= '1' && argv[i][1] <= '5' && !argv[i][2])
            { int p = argv[i][1] - '0'; part_path[p] = argv[++i]; }
        else usage();
    }
    if (!template_path || !bios_path || !out_path) usage();

    size_t template_size, bios_size;
    uint8_t *tmpl = read_file(template_path, &template_size);
    uint8_t *bios = read_file(bios_path, &bios_size);
    if (template_size != FLASH_SIZE) { fprintf(stderr, "error: the console dump must be 0x40000 bytes\n"); return 1; }
    if (bios_size < BIOS7_TABLES + BLOWFISH_TABLE_SIZE) { fprintf(stderr, "error: ARM7 BIOS dump too small\n"); return 1; }

    Part part[6] = { { NULL } };
    static const char *label[6] = { NULL, "part 1 ARM9 boot", "part 2 ARM7 boot",
        "part 3 ARM9 GUI", "part 4 ARM7 wireless", "part 5 GUI data" };
    for (int p = 1; p <= 5; p++) {
        char path[1024];
        if (part_path[p]) snprintf(path, sizeof path, "%s", part_path[p]);
        else if (dir) snprintf(path, sizeof path, "%s/%s", dir, default_name[p]);
        else usage();
        part[p].name = label[p];
        part[p].data = read_file(path, &part[p].size);
    }

    /* header fields kept from the console dump (spec 02 section 2.1.2) */
    uint8_t header[WIFI_BLOCK_START];
    memcpy(header, tmpl, sizeof header);
    if (ram9_arg && set_ram_address(header, 9, strtoul(ram9_arg, NULL, 0))) return 1;
    if (ram7_arg && set_ram_address(header, 7, strtoul(ram7_arg, NULL, 0))) return 1;
    uint16_t shifts = get16(header + 0x14);
    uint32_t a9rom_unit = 4u << (shifts & 7);
    uint32_t a9ram_unit = 4u << ((shifts >> 3) & 7);
    uint32_t a7rom_unit = 4u << ((shifts >> 6) & 7);
    uint32_t a7ram_unit = 4u << ((shifts >> 9) & 7);
    uint32_t a7_end = (shifts & 0x1000) ? 0x02800000 : 0x03810000;
    uint32_t ram1 = 0x02800000 - get16(header + 0x0E) * a9ram_unit;
    uint32_t ram2 = a7_end - get16(header + 0x12) * a7ram_unit;
    uint32_t key = header[8] | header[9] << 8 | header[10] << 16 | (uint32_t)header[11] << 24;
    uint32_t settings_offset = get16(header + 0x20) * 8u;

    /* parts 1/2: BIOS LZ77, padded to 8 bytes, Blowfish-ECB with the console key */
    blowfish_set_tables(bios + BIOS7_TABLES);
    blowfish_init_keycode(key, 2, 0x0C);
    for (int p = 1; p <= 2; p++) {
        if (part[p].size & 1) { fprintf(stderr, "error: %s size must be even\n", part[p].name); return 1; }
        size_t n;
        uint8_t *lz = lz77_encode(part[p].data, part[p].size, &n);
        if (!lz) { fprintf(stderr, "error: LZ77 encoding of %s failed\n", part[p].name); return 1; }
        size_t padded = align_up((uint32_t)n, 8);
        part[p].packed = calloc(padded, 1);
        memcpy(part[p].packed, lz, n);
        free(lz);
        for (size_t b = 0; b < padded; b += 8)
            blowfish_encrypt_64bit(part[p].packed + b);
        part[p].packed_size = padded;
    }
    /* parts 3/4/5: firmware Huffman + LZ */
    for (int p = 3; p <= 5; p++) {
        part[p].packed = huff_encode(part[p].data, part[p].size, &part[p].packed_size);
        if (!part[p].packed) { fprintf(stderr, "error: encoding of %s failed\n", part[p].name); return 1; }
    }

    /* limits (spec 02 sections 2.3, 2.10) */
    int errors = 0;
    if (ram1 + part[1].size > BIOS_MAIN_RAM_END) { fprintf(stderr, "error: part 1 overflows the BIOS load range\n"); errors++; }
    if (ram2 >= 0x03000000 ? ram2 + part[2].size > BIOS_WRAM_END : ram2 + part[2].size > BIOS_MAIN_RAM_END) {
        fprintf(stderr, "error: part 2 overflows the BIOS load range\n"); errors++;
    }
    if (part[3].packed_size > LOAD_BUFFER_SIZE || part[5].packed_size > LOAD_BUFFER_SIZE) {
        fprintf(stderr, "error: part 3 or 5 does not fit the 0x40000-byte load buffer\n"); errors++;
    }
    if (part[4].packed_size > LOAD_BUFFER_SIZE - part[3].packed_size) {
        fprintf(stderr, "error: parts 3+4 do not fit the load buffer together\n"); errors++;
    }
    if (part[5].size > PART5_MAX_SIZE) { fprintf(stderr, "error: part 5 is larger than 0x3A7C0 bytes\n"); errors++; }

    /* layout: parts in the order of the original image (1, 2, 5, 3, 4) */
    uint32_t pos = align_up(PARTS_START, a9rom_unit);
    part[1].offset = pos; pos = align_up(pos + (uint32_t)part[1].packed_size, a7rom_unit);
    part[2].offset = pos; pos = align_up(pos + (uint32_t)part[2].packed_size, 8);
    part[5].offset = pos; pos = align_up(pos + (uint32_t)part[5].packed_size, 8);
    part[3].offset = pos; pos = align_up(pos + (uint32_t)part[3].packed_size, 8);
    part[4].offset = pos; pos = pos + (uint32_t)part[4].packed_size;
    uint32_t limit = settings_offset < AP_SLOTS_START ? settings_offset : AP_SLOTS_START;
    if (pos > limit) {
        fprintf(stderr, "error: the parts end at 0x%05X, past 0x%05X (%u bytes too many)\n", pos, limit, pos - limit);
        errors++;
    }
    if (errors) return 1;

    uint8_t *image = malloc(FLASH_SIZE);
    memset(image, 0xFF, FLASH_SIZE);
    memcpy(image + WIFI_BLOCK_START, tmpl + WIFI_BLOCK_START, PARTS_START - WIFI_BLOCK_START);
    memcpy(image + AP_SLOTS_START, tmpl + AP_SLOTS_START, FLASH_SIZE - AP_SLOTS_START);
    for (int p = 1; p <= 5; p++)
        memcpy(image + part[p].offset, part[p].packed, part[p].packed_size);

    put16(header + 0x00, part[3].offset / 8);
    put16(header + 0x02, part[4].offset / 8);
    put16(header + 0x0C, part[1].offset / a9rom_unit);
    put16(header + 0x10, part[2].offset / a7rom_unit);
    put16(header + 0x16, part[5].offset / 8);
    uint16_t crc = crc16(0xFFFF, part[1].data, part[1].size);
    put16(header + 0x06, crc16(crc, part[2].data, part[2].size));
    crc = crc16(0xFFFF, part[3].data, part[3].size);
    put16(header + 0x04, crc16(crc, part[4].data, part[4].size));
    put16(header + 0x26, crc16(0xFFFF, part[5].data, part[5].size));
    memcpy(image, header, sizeof header);

    /* self-check: decode every part from the image and compare */
    int bad = 0;
    for (int p = 1; p <= 5; p++) {
        uint8_t *back = malloc(part[p].size + 16);
        uint32_t n = (p <= 2) ? lz77_decrypt_decompress(image + part[p].offset, back, FLASH_SIZE - part[p].offset)
                              : huffman_decompress(back, image + part[p].offset);
        int same = n == part[p].size && !memcmp(back, part[p].data, part[p].size);
        bad |= !same;
        printf("%-22s %6zu -> %6zu bytes at 0x%05X  %s\n", part[p].name, part[p].size,
               part[p].packed_size, part[p].offset, same ? "verified" : "MISMATCH");
        free(back);
    }
    printf("parts end at 0x%05X, %u bytes free before 0x%05X\n", pos, limit - pos, limit);
    printf("CRC 0x06=%04X 0x04=%04X 0x26=%04X\n", get16(header + 6), get16(header + 4), get16(header + 0x26));
    if (bad) { fprintf(stderr, "error: self-check failed, image not written\n"); return 1; }

    FILE *f = fopen(out_path, "wb");
    if (!f || fwrite(image, 1, FLASH_SIZE, f) != FLASH_SIZE) { fprintf(stderr, "error: cannot write %s\n", out_path); return 1; }
    fclose(f);
    printf("wrote %s\n", out_path);
    return 0;
}
