/*
 * gfx_extract - Nintendo DS Firmware GUI Data Graphics Extractor
 *
 * Extracts graphics (tiles, palettes, tilemaps) from the decompressed
 * firmware GUI data (Part 5 / gui_data.bin).
 *
 * The GUI data has the following structure (after decompression):
 *
 *   0x00000-0x0001F  Zero header (32 bytes)
 *   0x00020-0x003BB  JNBL - Background layout entries (palette refs)
 *   0x003BC-0x0100B  JNCL - Cell/sprite layout entries
 *   0x0100C-0x02C83  JNLL - List layout entries (with UTF-16 text)
 *   0x02C84-0x03027  JNCM - Cell maps (character code tables + tilemaps)
 *   0x03028-0x05CEF  JNFR - Font resources (width tables + 1bpp bitmaps)
 *   0x05CF0-0x06FFF  Font bitmap data (1bpp glyphs, cont.)
 *   0x07000-0x077FF  Character code tables
 *   0x07800-0x17FFF  Background tile data (4bpp, 8x8 tiles)
 *   0x18000-0x185BF  RGB555 palettes (multiple 16-color palettes)
 *   0x185C0-0x18AF7  OAM / cell attribute tables
 *   0x18AF8-0x1C777  JNCD 0 - Cell/sprite tile data (4bpp)
 *   0x1C778-0x2F0BB  JNCD 1 - Cell/sprite tile data (4bpp)
 *   0x2F0BC-0x2F20F  JNCD 2 - Cell/sprite tile data (small)
 *   0x2F210-0x320FF  JNCD 3 - Cell/sprite tile data (4bpp)
 *   0x32100-end      MESG - Message/string data (BMG format)
 *
 * Note: Exact offsets may vary between firmware versions. The tool uses
 * marker scanning (JNBL, JNCL, JNLL, JNFR, JNCM, JNCD, MESG) to
 * locate sections dynamically.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>

#include "tiles.h"
#include "palette.h"
#include "png_export.h"

/* ------------------------------------------------------------------ */
/* Marker tags                                                         */
/* ------------------------------------------------------------------ */

#define TAG_JNBL 0x4C424E4A  /* "JNBL" */
#define TAG_JNCL 0x4C434E4A  /* "JNCL" */
#define TAG_JNLL 0x4C4C4E4A  /* "JNLL" */
#define TAG_JNFR 0x52464E4A  /* "JNFR" */
#define TAG_JNCM 0x4D434E4A  /* "JNCM" */
#define TAG_JNCD 0x44434E4A  /* "JNCD" */
#define TAG_MESG 0x4753454D  /* "MESG" */

static uint32_t read_u32_le(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static uint16_t read_u16_le(const uint8_t *p)
{
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}

/* ------------------------------------------------------------------ */
/* Marker scanning                                                     */
/* ------------------------------------------------------------------ */

typedef struct {
    uint32_t tag;
    uint32_t offset;
    uint16_t flags;
    uint16_t count;
} marker_t;

typedef struct {
    marker_t *entries;
    int count;
    int capacity;
} marker_list_t;

static void marker_list_init(marker_list_t *ml)
{
    ml->entries = NULL;
    ml->count = 0;
    ml->capacity = 0;
}

static void marker_list_add(marker_list_t *ml, uint32_t tag, uint32_t offset,
                            uint16_t flags, uint16_t count)
{
    if (ml->count >= ml->capacity) {
        ml->capacity = ml->capacity ? ml->capacity * 2 : 64;
        ml->entries = realloc(ml->entries, (size_t)ml->capacity * sizeof(marker_t));
    }
    ml->entries[ml->count].tag = tag;
    ml->entries[ml->count].offset = offset;
    ml->entries[ml->count].flags = flags;
    ml->entries[ml->count].count = count;
    ml->count++;
}

static void marker_list_free(marker_list_t *ml)
{
    free(ml->entries);
    ml->entries = NULL;
    ml->count = ml->capacity = 0;
}

/* Suppress unused warnings for utility functions kept for future use */
#define UNUSED_ATTR __attribute__((unused))

UNUSED_ATTR
static const char *tag_name(uint32_t tag)
{
    static char buf[5];
    buf[0] = (char)(tag & 0xFF);
    buf[1] = (char)((tag >> 8) & 0xFF);
    buf[2] = (char)((tag >> 16) & 0xFF);
    buf[3] = (char)((tag >> 24) & 0xFF);
    buf[4] = '\0';
    return buf;
}

static void scan_markers(const uint8_t *data, size_t size, marker_list_t *ml)
{
    static const uint32_t known_tags[] = {
        TAG_JNBL, TAG_JNCL, TAG_JNLL, TAG_JNFR, TAG_JNCM, TAG_JNCD, TAG_MESG
    };
    int num_tags = (int)(sizeof(known_tags) / sizeof(known_tags[0]));

    for (size_t i = 0; i + 8 <= size; i += 4) {
        uint32_t w = read_u32_le(data + i);
        for (int t = 0; t < num_tags; t++) {
            if (w == known_tags[t]) {
                uint16_t flags = read_u16_le(data + i + 4);
                uint16_t count = read_u16_le(data + i + 6);
                marker_list_add(ml, w, (uint32_t)i, flags, count);
                break;
            }
        }
    }
}

/* ------------------------------------------------------------------ */
/* JNCD (Cell Data) structure                                          */
/* ------------------------------------------------------------------ */

typedef struct {
    uint32_t base_offset;   /* offset of JNCD marker in file */
    uint16_t flags;
    uint16_t cell_count;
    uint32_t cell_list_off; /* relative to base */
    uint32_t oam_off;       /* relative to base */
    uint32_t tile_off;      /* relative to base */
    uint32_t tile_size;
    uint32_t bpp_flag;
    /* Computed absolute offsets */
    uint32_t abs_tile_off;
} jncd_info_t;

static int parse_jncd(const uint8_t *data, size_t size, uint32_t offset,
                      jncd_info_t *info)
{
    if (offset + 36 > size)
        return -1;

    info->base_offset = offset;
    info->flags = read_u16_le(data + offset + 4);
    info->cell_count = read_u16_le(data + offset + 6);
    info->cell_list_off = read_u32_le(data + offset + 8);
    info->oam_off = read_u32_le(data + offset + 12);
    info->tile_off = read_u32_le(data + offset + 16);
    info->tile_size = read_u32_le(data + offset + 20);
    info->bpp_flag = read_u32_le(data + offset + 24);
    info->abs_tile_off = offset + info->tile_off;

    if (info->abs_tile_off + info->tile_size > size) {
        fprintf(stderr, "Warning: JNCD at 0x%06x tile data extends beyond file\n",
                offset);
        info->tile_size = (uint32_t)(size - info->abs_tile_off);
    }

    return 0;
}

/* ------------------------------------------------------------------ */
/* Palette region finder                                               */
/* ------------------------------------------------------------------ */

typedef struct {
    uint32_t offset;
    int num_palettes;     /* number of 16-color palettes */
    int total_colors;
} palette_region_t;

/*
 * Score a 32-byte block as a potential 16-color RGB555 palette.
 * Returns a quality score (0 = not a palette, higher = more palette-like).
 *
 * A real NDS palette has these characteristics:
 * - All 16-bit values < 0x8000 (bit 15 clear)
 * - Color 0 is often a "key" color (transparent marker or black)
 * - Remaining colors show a gradient pattern (smooth R/G/B changes)
 * - Colors use a wide range of the 5-bit channels, not just low values
 * - Values are NOT dominated by "paired nibble" patterns (0x1111, 0x3333, etc.)
 *   which indicate 4bpp tile data instead
 */
static int score_palette_block(const uint8_t *data)
{
    uint16_t colors[16];
    int score = 0;

    /* Read and validate all 16 colors */
    for (int c = 0; c < 16; c++) {
        colors[c] = read_u16_le(data + c * 2);
        if (colors[c] > 0x7FFF)
            return 0; /* Invalid RGB555 */
    }

    /* Count non-zero colors */
    int non_zero = 0;
    int zero_count = 0;
    for (int c = 0; c < 16; c++) {
        if (colors[c] != 0) non_zero++;
        else zero_count++;
    }
    if (non_zero < 3)
        return 0; /* Too sparse to be a useful palette */

    /* Check for "paired nibble" pattern typical of 4bpp tile data.
     * In tile data, bytes like 0x33, 0x55, 0x11 dominate, so when read
     * as 16-bit LE, you get values like 0x3333, 0x5533, etc. */
    int paired_count = 0;
    for (int c = 0; c < 16; c++) {
        uint8_t lo = (uint8_t)(colors[c] & 0xFF);
        uint8_t hi = (uint8_t)((colors[c] >> 8) & 0xFF);
        if ((lo & 0xF) == ((lo >> 4) & 0xF) &&
            (hi & 0xF) == ((hi >> 4) & 0xF)) {
            paired_count++;
        }
    }
    if (paired_count > 10)
        return 0; /* Looks like tile data, not palette */

    /* Count unique non-zero values */
    int unique = 0;
    uint16_t seen[16];
    for (int c = 0; c < 16; c++) {
        int found = 0;
        for (int k = 0; k < unique; k++) {
            if (seen[k] == colors[c]) { found = 1; break; }
        }
        if (!found && unique < 16) seen[unique++] = colors[c];
    }

    /* Reject blocks with too many zeros interspersed with non-zero values.
     * Real palettes have color 0 = transparent/key, then mostly non-zero colors.
     * Font/tile data read as 16-bit has many random zeros. */
    if (zero_count > 6 && non_zero < 12)
        return 0; /* Too many zeros = likely not a palette */

    if (unique < 4)
        return 1; /* Very few unique colors -- weak palette */

    score += unique * 2; /* More unique colors = better */

    /* Check for gradient-like patterns: adjacent non-zero colors have small diffs */
    int gradient_score = 0;
    for (int c = 1; c < 15; c++) {
        if (colors[c] == 0 || colors[c + 1] == 0) continue;
        int r1 = colors[c] & 0x1F, r2 = colors[c + 1] & 0x1F;
        int g1 = (colors[c] >> 5) & 0x1F, g2 = (colors[c + 1] >> 5) & 0x1F;
        int b1 = (colors[c] >> 10) & 0x1F, b2 = (colors[c + 1] >> 10) & 0x1F;
        int dr = abs(r1 - r2), dg = abs(g1 - g2), db = abs(b1 - b2);
        if (dr <= 4 && dg <= 4 && db <= 4)
            gradient_score++;
    }
    score += gradient_score * 3;

    /* Check that colors span a reasonable range of the 5-bit channels.
     * Real palettes tend to have bright colors (max channel > 15). */
    int max_r = 0, max_g = 0, max_b = 0;
    for (int c = 0; c < 16; c++) {
        int r = colors[c] & 0x1F;
        int g = (colors[c] >> 5) & 0x1F;
        int b = (colors[c] >> 10) & 0x1F;
        if (r > max_r) max_r = r;
        if (g > max_g) max_g = g;
        if (b > max_b) max_b = b;
    }
    if (max_r > 15 || max_g > 15 || max_b > 15)
        score += 10;

    /* Require a minimum quality: palettes should have good gradients
     * and enough unique colors */
    if (score < 20)
        return 0; /* Too low quality to be a real palette */

    return score;
}

/*
 * Find all palette regions by scanning between font data and JNCD sections.
 * Uses a quality scoring system to distinguish real palettes from tile data.
 *
 * Returns the FIRST valid palette region found (which is typically the
 * theme color palettes). The caller should also look for the entire
 * contiguous palette area.
 */

#define MAX_PAL_REGIONS 8

typedef struct {
    palette_region_t regions[MAX_PAL_REGIONS];
    int count;
    /* Combined region covering all palettes */
    uint32_t combined_offset;
    uint32_t combined_end;
    int combined_num_palettes;
} palette_regions_t;

static palette_regions_t find_all_palette_regions(const uint8_t *data, size_t size,
                                                  const marker_list_t *ml)
{
    palette_regions_t result;
    memset(&result, 0, sizeof(result));

    /* Find the first JNCD marker - palettes sit just before it */
    uint32_t first_jncd = (uint32_t)size;
    for (int i = 0; i < ml->count; i++) {
        if (ml->entries[i].tag == TAG_JNCD) {
            if (ml->entries[i].offset < first_jncd)
                first_jncd = ml->entries[i].offset;
        }
    }

    if (first_jncd >= size)
        return result;

    /*
     * Strategy: search BACKWARDS from first JNCD to find palette data.
     * The palette region is right before JNCD (with possibly an OAM/cell
     * attribute table in between). Palettes consist of blocks of 32 bytes
     * (16 RGB555 values) where colors are valid and form gradients.
     *
     * We look backward from ~0x600 bytes before JNCD (to skip the OAM table).
     */
    uint32_t search_back = first_jncd > 0x2000 ? first_jncd - 0x2000 : 0;

    /* Scan forward in this region for high-quality palette blocks */
    for (uint32_t off = search_back; off + 32 <= first_jncd; off += 32) {
        int block_score = score_palette_block(data + off);
        if (block_score < 20)
            continue;

        /* Count consecutive valid palette blocks */
        int run = 1;
        uint32_t check = off + 32;
        while (check + 32 <= first_jncd) {
            int s = score_palette_block(data + check);
            if (s < 20) break;
            run++;
            check += 32;
        }

        if (run >= 4 && result.count < MAX_PAL_REGIONS) {
            result.regions[result.count].offset = off;
            result.regions[result.count].num_palettes = run;
            result.regions[result.count].total_colors = run * 16;
            result.count++;
        }

        off = check - 32; /* skip ahead */
    }

    /* Compute combined region */
    if (result.count > 0) {
        result.combined_offset = result.regions[0].offset;
        uint32_t last_end = result.regions[result.count - 1].offset +
                            (uint32_t)(result.regions[result.count - 1].num_palettes * 32);
        result.combined_end = last_end;
        result.combined_num_palettes = (int)((last_end - result.combined_offset) / 32);
    }

    return result;
}

/* Compatibility wrapper: return the first region (theme palettes) */
UNUSED_ATTR
static palette_region_t find_palette_region(const uint8_t *data, size_t size,
                                            const marker_list_t *ml)
{
    palette_regions_t all = find_all_palette_regions(data, size, ml);

    /* Return the first region if available */
    if (all.count > 0)
        return all.regions[0];

    palette_region_t empty = {0, 0, 0};
    return empty;
}

/* ------------------------------------------------------------------ */
/* Background tile region finder                                       */
/* ------------------------------------------------------------------ */

typedef struct {
    uint32_t offset;
    uint32_t size;
    int num_tiles;
} bg_tile_region_t;

/*
 * Find the BG tile data region. It's typically the large block of data
 * between the font/charmap data and the palette region.
 */
static bg_tile_region_t find_bg_tiles(const uint8_t *data, size_t size,
                                      const marker_list_t *ml,
                                      const palette_region_t *pal_region)
{
    bg_tile_region_t tr = {0, 0, 0};
    (void)data;

    /* Find the end of JNCM section markers */
    uint32_t last_jncm_end = 0;
    uint32_t last_jnfr_bmp_end = 0;

    for (int i = 0; i < ml->count; i++) {
        if (ml->entries[i].tag == TAG_JNCM) {
            /* Rough estimate: JNCM + 8 + count*variable, look at next marker */
            uint32_t end = ml->entries[i].offset + 8;
            if (end > last_jncm_end)
                last_jncm_end = end;
        }
        if (ml->entries[i].tag == TAG_JNFR) {
            uint32_t end = ml->entries[i].offset + 8 + ml->entries[i].count;
            if (end > last_jnfr_bmp_end)
                last_jnfr_bmp_end = end;
        }
    }

    /*
     * The BG tile data is after the font bitmaps and before the palettes.
     * We'll scan forward from the font data end, looking for the start of
     * recognizable 4bpp tile data (low nibble values, tile-like patterns).
     *
     * In practice, the tile data sits at a known range. We heuristically
     * identify it by looking for large blocks of data with characteristics
     * of 4bpp tiles (byte values where nibbles are palette indices 0-F,
     * typically with limited unique values per tile).
     */

    /* Find start of tile data: scan forward from font data end */
    uint32_t tile_start = 0;
    uint32_t tile_end = pal_region->offset > 0 ? pal_region->offset : (uint32_t)size;

    /*
     * Look through data after fonts for the first region with 4bpp tile patterns.
     *
     * 4bpp tile data has a distinctive pattern: many bytes have "paired nibbles"
     * where each byte encodes two pixels, and pixel values cluster around a small
     * set of palette indices. Common bytes are 0x00, 0x11, 0x22, 0x33, 0x55, etc.
     * (same nibble repeated = two adjacent pixels of the same color).
     *
     * Font bitmap data (1bpp packed as 16-bit words) has very different patterns:
     * sequences of 0xFF, small values, and bit patterns. We can distinguish them
     * by checking for the "paired nibble" characteristic.
     */
    for (uint32_t off = last_jnfr_bmp_end; off + 256 < tile_end; off += 256) {
        int paired_count = 0;  /* bytes where both nibbles are the same */
        int unique_bytes = 0;
        uint8_t seen[256] = {0};

        for (int j = 0; j < 256; j++) {
            if (off + (uint32_t)j >= size) break;
            uint8_t b = data[off + (uint32_t)j];
            if (!seen[b]) { seen[b] = 1; unique_bytes++; }
            /* Check paired nibble pattern (non-zero only).
             * In 4bpp tiles, bytes like 0x11 (two pixels of color 1),
             * 0x33, 0x55, 0x77, 0x99, 0xAA, 0xBB, etc. are very common.
             * Zero bytes (0x00) don't count because font data also has
             * many zero bytes. */
            if (b != 0 && (b & 0xF) == ((b >> 4) & 0xF))
                paired_count++;
        }

        /*
         * In 4bpp tile data:
         * - Many non-zero "paired nibble" bytes (typically 50%+)
         * - Few unique byte values (2-25)
         * In 1bpp font data:
         * - Almost no non-zero paired nibble bytes
         * - Lots of 0x00 bytes and values with only low nibble set
         */
        if (unique_bytes >= 2 && unique_bytes <= 25 && paired_count >= 50) {
            tile_start = off;
            break;
        }
    }

    if (tile_start > 0 && tile_start < tile_end) {
        tr.offset = tile_start;
        tr.size = tile_end - tile_start;
        tr.num_tiles = (int)(tr.size / 32);
    }

    return tr;
}

/* ------------------------------------------------------------------ */
/* Utility: create directory (cross-platform)                          */
/* ------------------------------------------------------------------ */

#ifdef _WIN32
#include <direct.h>
#define mkdir_p(dir) _mkdir(dir)
#else
#include <sys/stat.h>
#define mkdir_p(dir) mkdir(dir, 0755)
#endif

static void ensure_dir(const char *dir)
{
    char tmp[1024];
    snprintf(tmp, sizeof(tmp), "%s", dir);
    size_t len = strlen(tmp);
    if (len > 0 && (tmp[len - 1] == '/' || tmp[len - 1] == '\\'))
        tmp[len - 1] = '\0';
    mkdir_p(tmp);
}

UNUSED_ATTR
static void path_join(char *out, size_t out_size, const char *dir, const char *name)
{
    size_t dlen = strlen(dir);
    if (dlen > 0 && dir[dlen - 1] != '/' && dir[dlen - 1] != '\\')
        snprintf(out, out_size, "%s/%s", dir, name);
    else
        snprintf(out, out_size, "%s%s", dir, name);
}

/* ------------------------------------------------------------------ */
/* Auto extraction                                                     */
/* ------------------------------------------------------------------ */

static int auto_extract(const uint8_t *data, size_t size, const char *outdir)
{
    ensure_dir(outdir);

    char subdir[1024];
    char filepath[1024];

    printf("Scanning gui_data.bin (%zu bytes)...\n", size);

    /* Scan for markers */
    marker_list_t ml;
    marker_list_init(&ml);
    scan_markers(data, size, &ml);

    printf("Found %d markers:\n", ml.count);
    int tag_counts[7] = {0};
    static const uint32_t tag_ids[] = {
        TAG_JNBL, TAG_JNCL, TAG_JNLL, TAG_JNFR, TAG_JNCM, TAG_JNCD, TAG_MESG
    };
    for (int i = 0; i < ml.count; i++) {
        for (int t = 0; t < 7; t++) {
            if (ml.entries[i].tag == tag_ids[t])
                tag_counts[t]++;
        }
    }
    static const char *tag_names[] = {
        "JNBL", "JNCL", "JNLL", "JNFR", "JNCM", "JNCD", "MESG"
    };
    for (int t = 0; t < 7; t++) {
        if (tag_counts[t] > 0)
            printf("  %s: %d\n", tag_names[t], tag_counts[t]);
    }

    /* ---- 1. Find and extract palettes ---- */
    palette_regions_t all_pal = find_all_palette_regions(data, size, &ml);
    palette_region_t pal_region;
    if (all_pal.count > 0) {
        /* Use combined region offset for tile boundary detection */
        pal_region.offset = all_pal.combined_offset;
        pal_region.num_palettes = all_pal.combined_num_palettes;
        pal_region.total_colors = all_pal.combined_num_palettes * 16;

        printf("\nPalette data: %d regions found\n", all_pal.count);
        for (int r = 0; r < all_pal.count; r++) {
            printf("  Region %d at 0x%06x: %d palettes\n", r,
                   all_pal.regions[r].offset, all_pal.regions[r].num_palettes);
        }
    } else {
        memset(&pal_region, 0, sizeof(pal_region));
    }

    if (pal_region.num_palettes > 0) {
        printf("Combined palette area: 0x%06x - 0x%06x (%d palette slots)\n",
               all_pal.combined_offset, all_pal.combined_end,
               all_pal.combined_num_palettes);

        snprintf(subdir, sizeof(subdir), "%s/palettes", outdir);
        ensure_dir(subdir);

        for (int i = 0; i < pal_region.num_palettes; i++) {
            uint32_t pal_off = pal_region.offset + (uint32_t)(i * 32);
            palette_t pal = palette_read_16(data + pal_off);

            /* Check if palette is non-trivial (not all zeros) */
            int non_zero = 0;
            for (int c = 0; c < 16; c++) {
                if (pal.raw[c] != 0) non_zero++;
            }
            if (non_zero < 2) continue;

            /* Save raw palette */
            snprintf(filepath, sizeof(filepath), "%s/palettes/pal_%02d.gbapal",
                     outdir, i);
            palette_save_raw(&pal, filepath);

            /* Save palette preview PNG */
            snprintf(filepath, sizeof(filepath), "%s/palettes/pal_%02d_preview.png",
                     outdir, i);
            png_write_palette_preview(filepath, &pal, 16);

            printf("  Palette %2d at 0x%06x: %d non-zero colors\n",
                   i, pal_off, non_zero);
        }

        /* Also save the entire palette block as one raw file */
        snprintf(filepath, sizeof(filepath), "%s/palettes/all_palettes.gbapal",
                 outdir);
        tiles_save_raw(data + pal_region.offset,
                       (size_t)(pal_region.num_palettes * 32), filepath);
    }

    /* ---- 2. Find and extract BG tiles ---- */
    bg_tile_region_t bg_tiles = find_bg_tiles(data, size, &ml, &pal_region);
    if (bg_tiles.num_tiles > 0) {
        printf("\nBG tile data at 0x%06x: %d tiles (%u bytes)\n",
               bg_tiles.offset, bg_tiles.num_tiles, bg_tiles.size);

        snprintf(subdir, sizeof(subdir), "%s/bg_tiles", outdir);
        ensure_dir(subdir);

        /* Save raw tile data */
        snprintf(filepath, sizeof(filepath), "%s/bg_tiles/bg_tiles.4bpp",
                 outdir);
        tiles_save_raw(data + bg_tiles.offset, bg_tiles.size, filepath);

        /* Render tiles with each available palette */
        indexed_image_t *img = tiles_decode_4bpp(data + bg_tiles.offset,
                                                  bg_tiles.size, 32, 0);
        if (img) {
            /* Use first non-trivial palette */
            int used_pal = -1;
            for (int p = 0; p < pal_region.num_palettes && used_pal < 0; p++) {
                uint32_t po = pal_region.offset + (uint32_t)(p * 32);
                int nz = 0;
                for (int c = 0; c < 16; c++) {
                    if (read_u16_le(data + po + c * 2) != 0) nz++;
                }
                if (nz >= 3) used_pal = p;
            }

            if (used_pal >= 0) {
                palette_t pal = palette_read_16(
                    data + pal_region.offset + (uint32_t)(used_pal * 32));

                /* Indexed PNG */
                snprintf(filepath, sizeof(filepath),
                         "%s/bg_tiles/bg_tiles_pal%02d.png", outdir, used_pal);
                png_write_indexed(filepath, img, &pal, 0);
                printf("  Rendered with palette %d -> %s\n", used_pal, filepath);

                /* Also render with a few more palettes */
                for (int p = 0; p < pal_region.num_palettes && p < 16; p++) {
                    uint32_t po = pal_region.offset + (uint32_t)(p * 32);
                    int nz = 0;
                    for (int c = 0; c < 16; c++) {
                        if (read_u16_le(data + po + c * 2) != 0) nz++;
                    }
                    if (nz < 3) continue;

                    palette_t pal2 = palette_read_16(data + po);
                    snprintf(filepath, sizeof(filepath),
                             "%s/bg_tiles/bg_tiles_pal%02d.png", outdir, p);
                    png_write_indexed(filepath, img, &pal2, 0);
                }
            } else {
                /* Grayscale fallback */
                palette_t gray = palette_grayscale(16);
                snprintf(filepath, sizeof(filepath),
                         "%s/bg_tiles/bg_tiles_gray.png", outdir);
                png_write_indexed(filepath, img, &gray, -1);
            }
            indexed_image_free(img);
        }
    }

    /* ---- 3. Extract JNCD cell tile data ---- */
    int jncd_idx = 0;
    for (int i = 0; i < ml.count; i++) {
        if (ml.entries[i].tag != TAG_JNCD)
            continue;

        jncd_info_t jncd;
        if (parse_jncd(data, size, ml.entries[i].offset, &jncd) < 0)
            continue;

        printf("\nJNCD %d at 0x%06x: %d cells, %u tile bytes (%d tiles)\n",
               jncd_idx, jncd.base_offset, jncd.cell_count,
               jncd.tile_size, jncd.tile_size / 32);

        char cell_dir[1024];
        snprintf(cell_dir, sizeof(cell_dir), "%s/cells_%d", outdir, jncd_idx);
        ensure_dir(cell_dir);

        /* Save raw tile data */
        snprintf(filepath, sizeof(filepath), "%s/cells_%d/tiles.4bpp",
                 outdir, jncd_idx);
        tiles_save_raw(data + jncd.abs_tile_off, jncd.tile_size, filepath);

        /* Render tiles */
        int width_tiles = 16;
        /* For small sets, use narrower width */
        int ntiles = (int)(jncd.tile_size / 32);
        if (ntiles <= 16) width_tiles = ntiles > 0 ? ntiles : 1;
        else if (ntiles <= 64) width_tiles = 8;

        indexed_image_t *img = tiles_decode_4bpp(
            data + jncd.abs_tile_off, jncd.tile_size, width_tiles, 0);

        if (img) {
            /* Try rendering with available palettes */
            if (pal_region.num_palettes > 0) {
                for (int p = 0; p < pal_region.num_palettes && p < 16; p++) {
                    uint32_t po = pal_region.offset + (uint32_t)(p * 32);
                    int nz = 0;
                    for (int c = 0; c < 16; c++) {
                        if (read_u16_le(data + po + c * 2) != 0) nz++;
                    }
                    if (nz < 3) continue;

                    palette_t pal = palette_read_16(data + po);
                    snprintf(filepath, sizeof(filepath),
                             "%s/cells_%d/tiles_pal%02d.png", outdir, jncd_idx, p);
                    png_write_indexed(filepath, img, &pal, 0);
                }
                printf("  Rendered with %d palettes\n",
                       pal_region.num_palettes > 16 ? 16 : pal_region.num_palettes);
            }

            /* Always render grayscale version */
            palette_t gray = palette_grayscale(16);
            snprintf(filepath, sizeof(filepath),
                     "%s/cells_%d/tiles_gray.png", outdir, jncd_idx);
            png_write_indexed(filepath, img, &gray, -1);

            indexed_image_free(img);
        }

        jncd_idx++;
    }

    /* ---- 4. Extract font data ---- */
    int font_idx = 0;
    for (int i = 0; i < ml.count; i++) {
        if (ml.entries[i].tag != TAG_JNFR)
            continue;

        uint32_t off = ml.entries[i].offset;
        uint16_t count = ml.entries[i].count;

        /* Width table is at off+8, bitmap follows at off+8+count */
        uint32_t bmp_start = off + 8 + count;

        /* Find bitmap end: next marker */
        uint32_t bmp_end = (uint32_t)size;
        for (int j = 0; j < ml.count; j++) {
            if (ml.entries[j].offset > bmp_start &&
                ml.entries[j].offset < bmp_end)
                bmp_end = ml.entries[j].offset;
        }

        uint32_t bmp_size = bmp_end - bmp_start;
        if (bmp_size == 0 || bmp_size > 100000)
            continue;

        printf("\nFont %d at 0x%06x: %d chars, bitmap 0x%06x-%06x (%u bytes)\n",
               font_idx, off, count, bmp_start, bmp_end, bmp_size);

        char font_dir[1024];
        snprintf(font_dir, sizeof(font_dir), "%s/fonts", outdir);
        ensure_dir(font_dir);

        /* Save raw font bitmap */
        snprintf(filepath, sizeof(filepath), "%s/fonts/font%d_bitmap.bin",
                 outdir, font_idx);
        tiles_save_raw(data + bmp_start, bmp_size, filepath);

        /* Save width table */
        snprintf(filepath, sizeof(filepath), "%s/fonts/font%d_widths.bin",
                 outdir, font_idx);
        tiles_save_raw(data + off + 8, count, filepath);

        /* Try to render font bitmap as 1bpp image */
        indexed_image_t *img = bitmap_decode_1bpp(data + bmp_start, bmp_size, 128);
        if (img) {
            palette_t bw = palette_grayscale(2);
            /* Invert: background = white, text = black */
            bw.colors[0].r = bw.colors[0].g = bw.colors[0].b = 255;
            bw.colors[1].r = bw.colors[1].g = bw.colors[1].b = 0;

            snprintf(filepath, sizeof(filepath),
                     "%s/fonts/font%d_preview.png", outdir, font_idx);
            png_write_indexed(filepath, img, &bw, -1);

            indexed_image_free(img);
        }

        font_idx++;
    }

    /* ---- 5. Generate nitrogfx conversion script ---- */
    snprintf(filepath, sizeof(filepath), "%s/convert.sh", outdir);
    FILE *script = fopen(filepath, "w");
    if (script) {
        fprintf(script, "#!/bin/bash\n");
        fprintf(script, "# Auto-generated nitrogfx conversion script\n");
        fprintf(script, "# Usage: bash convert.sh\n");
        fprintf(script, "# Requires: nitrogfx in PATH\n\n");
        fprintf(script, "NITROGFX=nitrogfx\n\n");

        /* BG tiles */
        if (bg_tiles.num_tiles > 0) {
            fprintf(script, "# Background tiles (4bpp, %d tiles)\n", bg_tiles.num_tiles);
            fprintf(script, "# Width 32 tiles = 256 pixels\n");
            fprintf(script, "$NITROGFX bg_tiles/bg_tiles.4bpp bg_tiles/bg_tiles_nitro.png"
                    " -width 32\n\n");
        }

        /* JNCD tiles */
        jncd_idx = 0;
        for (int i = 0; i < ml.count; i++) {
            if (ml.entries[i].tag != TAG_JNCD)
                continue;

            jncd_info_t jncd;
            if (parse_jncd(data, size, ml.entries[i].offset, &jncd) < 0)
                continue;

            int ntiles = (int)(jncd.tile_size / 32);
            int w = 16;
            if (ntiles <= 16) w = ntiles > 0 ? ntiles : 1;
            else if (ntiles <= 64) w = 8;

            fprintf(script, "# Cell data %d (%d tiles)\n", jncd_idx, ntiles);
            fprintf(script, "$NITROGFX cells_%d/tiles.4bpp cells_%d/tiles_nitro.png"
                    " -width %d\n\n", jncd_idx, jncd_idx, w);
            jncd_idx++;
        }

        fprintf(script, "echo \"Conversion complete.\"\n");
        fclose(script);
        printf("\nGenerated nitrogfx conversion script: %s\n", filepath);
    }

    /* ---- Summary ---- */
    printf("\n=== Extraction Summary ===\n");
    printf("Output directory: %s\n", outdir);
    if (pal_region.num_palettes > 0)
        printf("  Palettes:  %d (at 0x%06x)\n", pal_region.num_palettes,
               pal_region.offset);
    if (bg_tiles.num_tiles > 0)
        printf("  BG tiles:  %d tiles, %u bytes (at 0x%06x)\n",
               bg_tiles.num_tiles, bg_tiles.size, bg_tiles.offset);
    printf("  Cell data: %d JNCD blocks\n", jncd_idx);
    printf("  Fonts:     %d JNFR blocks\n", font_idx);

    marker_list_free(&ml);
    return 0;
}

/* ------------------------------------------------------------------ */
/* Manual extraction                                                   */
/* ------------------------------------------------------------------ */

static long parse_number(const char *s)
{
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))
        return strtol(s, NULL, 16);
    return strtol(s, NULL, 10);
}

static int manual_extract(const uint8_t *data, size_t size,
                          const char *outfile,
                          long offset, long data_size,
                          int bpp, int width_tiles,
                          long pal_offset, long pal_size)
{
    if (offset < 0 || (size_t)offset >= size) {
        fprintf(stderr, "Error: offset 0x%lx is out of range (file size: 0x%zx)\n",
                offset, size);
        return 1;
    }

    if (data_size <= 0)
        data_size = (long)(size - (size_t)offset);

    if ((size_t)(offset + data_size) > size)
        data_size = (long)(size - (size_t)offset);

    printf("Extracting from offset 0x%06lx, size %ld bytes, %dbpp, width %d tiles\n",
           offset, data_size, bpp, width_tiles);

    /* Decode tiles */
    indexed_image_t *img = NULL;
    if (bpp == 4) {
        img = tiles_decode_4bpp(data + offset, (size_t)data_size, width_tiles, 0);
    } else if (bpp == 8) {
        img = tiles_decode_8bpp(data + offset, (size_t)data_size, width_tiles, 0);
    } else if (bpp == 1) {
        img = bitmap_decode_1bpp(data + offset, (size_t)data_size, width_tiles * 8);
    } else {
        fprintf(stderr, "Error: unsupported bpp %d (use 1, 4, or 8)\n", bpp);
        return 1;
    }

    if (!img) {
        fprintf(stderr, "Error: failed to decode tile data\n");
        return 1;
    }

    printf("Decoded image: %dx%d pixels\n", img->width, img->height);

    /* Get or create palette */
    palette_t pal;
    if (pal_offset >= 0 && (size_t)pal_offset < size) {
        int num_colors = (bpp <= 4) ? 16 : 256;
        if (pal_size > 0)
            num_colors = (int)(pal_size / 2);
        if ((size_t)(pal_offset + num_colors * 2) > size)
            num_colors = (int)((size - (size_t)pal_offset) / 2);

        pal = palette_read_n(data + pal_offset, num_colors);
        printf("Using palette at offset 0x%06lx (%d colors)\n", pal_offset, num_colors);
    } else {
        int num_colors = (bpp <= 4) ? 16 : 256;
        if (bpp == 1) num_colors = 2;
        pal = palette_grayscale(num_colors);
        printf("Using grayscale palette (%d colors)\n", num_colors);
    }

    /* Save raw files alongside the PNG */
    char raw_path[1024];

    /* Raw tile data */
    snprintf(raw_path, sizeof(raw_path), "%.*s.%dbpp",
             (int)(strlen(outfile) - 4), outfile, bpp);
    /* Only save if outfile ends in .png */
    if (strlen(outfile) > 4 &&
        strcmp(outfile + strlen(outfile) - 4, ".png") == 0) {
        tiles_save_raw(data + offset, (size_t)data_size, raw_path);
        printf("Saved raw tiles: %s\n", raw_path);
    }

    /* Raw palette */
    if (pal_offset >= 0) {
        snprintf(raw_path, sizeof(raw_path), "%.*s.gbapal",
                 (int)(strlen(outfile) - 4), outfile);
        if (strlen(outfile) > 4 &&
            strcmp(outfile + strlen(outfile) - 4, ".png") == 0) {
            palette_save_raw(&pal, raw_path);
            printf("Saved raw palette: %s\n", raw_path);
        }
    }

    /* Write PNG */
    int transparent = (bpp >= 4) ? 0 : -1;
    int ret = png_write_indexed(outfile, img, &pal, transparent);
    if (ret == 0)
        printf("Saved PNG: %s\n", outfile);
    else
        fprintf(stderr, "Error writing PNG: %s\n", outfile);

    indexed_image_free(img);
    return ret;
}

/* ------------------------------------------------------------------ */
/* Usage and main                                                      */
/* ------------------------------------------------------------------ */

static void usage(const char *progname)
{
    printf("DS Firmware GUI Data Graphics Extractor\n\n");
    printf("Usage:\n");
    printf("  %s <gui_data.bin> <output_dir>/       Auto-extract all graphics\n",
           progname);
    printf("  %s <gui_data.bin> <output.png> [options]  Manual extraction\n\n",
           progname);
    printf("Manual mode options:\n");
    printf("  -offset <hex>      Tile data offset in file (e.g. 0x7800)\n");
    printf("  -size <hex>        Size of tile data in bytes\n");
    printf("  -bpp <4|8|1>       Bits per pixel (default: 4)\n");
    printf("  -width <n>         Width in tiles (default: 16)\n");
    printf("  -pal_offset <hex>  Palette offset in file\n");
    printf("  -pal_size <n>      Palette size in bytes (default: 32 for 4bpp)\n\n");
    printf("Examples:\n");
    printf("  %s gui_data.bin output/\n", progname);
    printf("  %s gui_data.bin bg.png -offset 0x7800 -size 0x10000 "
           "-bpp 4 -width 32 -pal_offset 0x18000\n", progname);
    printf("  %s gui_data.bin cells.png -offset 0x18EF8 -size 0x3880 "
           "-bpp 4 -width 16 -pal_offset 0x18000\n", progname);
}

int main(int argc, char **argv)
{
    if (argc < 3) {
        usage(argv[0]);
        return 1;
    }

    const char *input_file = argv[1];
    const char *output = argv[2];

    /* Read input file */
    FILE *f = fopen(input_file, "rb");
    if (!f) {
        fprintf(stderr, "Error: cannot open '%s'\n", input_file);
        return 1;
    }

    fseek(f, 0, SEEK_END);
    long fsize = ftell(f);
    rewind(f);

    if (fsize <= 0 || fsize > 16 * 1024 * 1024) {
        fprintf(stderr, "Error: invalid file size (%ld)\n", fsize);
        fclose(f);
        return 1;
    }

    uint8_t *data = malloc((size_t)fsize);
    if (!data) {
        fprintf(stderr, "Error: out of memory\n");
        fclose(f);
        return 1;
    }

    if (fread(data, 1, (size_t)fsize, f) != (size_t)fsize) {
        fprintf(stderr, "Error: failed to read file\n");
        free(data);
        fclose(f);
        return 1;
    }
    fclose(f);

    printf("Loaded %s (%ld bytes)\n", input_file, fsize);

    /* Determine mode: auto if output ends with / or \, manual otherwise */
    size_t outlen = strlen(output);
    int is_auto = (outlen > 0 && (output[outlen - 1] == '/' ||
                                   output[outlen - 1] == '\\'));

    /* Also check if there are no manual options and output has no extension */
    if (!is_auto && argc == 3) {
        /* Check if output has a known image extension */
        const char *dot = strrchr(output, '.');
        if (!dot || (strcmp(dot, ".png") != 0 && strcmp(dot, ".bmp") != 0)) {
            is_auto = 1; /* Treat as directory */
        }
    }

    int ret;
    if (is_auto) {
        /* Strip trailing slash for consistency */
        char outdir[1024];
        snprintf(outdir, sizeof(outdir), "%s", output);
        size_t dl = strlen(outdir);
        if (dl > 0 && (outdir[dl - 1] == '/' || outdir[dl - 1] == '\\'))
            outdir[dl - 1] = '\0';

        ret = auto_extract(data, (size_t)fsize, outdir);
    } else {
        /* Parse manual options */
        long offset = -1;
        long data_size = -1;
        int bpp = 4;
        int width_tiles = 16;
        long pal_offset = -1;
        long pal_size = -1;

        for (int i = 3; i < argc; i++) {
            if (strcmp(argv[i], "-offset") == 0 && i + 1 < argc)
                offset = parse_number(argv[++i]);
            else if (strcmp(argv[i], "-size") == 0 && i + 1 < argc)
                data_size = parse_number(argv[++i]);
            else if (strcmp(argv[i], "-bpp") == 0 && i + 1 < argc)
                bpp = (int)parse_number(argv[++i]);
            else if (strcmp(argv[i], "-width") == 0 && i + 1 < argc)
                width_tiles = (int)parse_number(argv[++i]);
            else if (strcmp(argv[i], "-pal_offset") == 0 && i + 1 < argc)
                pal_offset = parse_number(argv[++i]);
            else if (strcmp(argv[i], "-pal_size") == 0 && i + 1 < argc)
                pal_size = parse_number(argv[++i]);
            else {
                fprintf(stderr, "Unknown option: %s\n", argv[i]);
                usage(argv[0]);
                free(data);
                return 1;
            }
        }

        if (offset < 0) {
            fprintf(stderr, "Error: -offset is required in manual mode\n");
            usage(argv[0]);
            free(data);
            return 1;
        }

        ret = manual_extract(data, (size_t)fsize, output,
                             offset, data_size, bpp, width_tiles,
                             pal_offset, pal_size);
    }

    free(data);
    return ret;
}
