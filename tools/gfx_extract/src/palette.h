#ifndef PALETTE_H
#define PALETTE_H

#include <stdint.h>
#include <stddef.h>

/* RGB888 color */
typedef struct {
    uint8_t r, g, b;
} rgb_color_t;

/* A 16-color or 256-color palette */
typedef struct {
    int num_colors;        /* 16 for 4bpp, 256 for 8bpp */
    uint16_t raw[256];     /* RGB555 raw values */
    rgb_color_t colors[256]; /* Converted RGB888 */
} palette_t;

/*
 * Convert a single RGB555 value to RGB888.
 * NDS RGB555 format: bit 0-4 = R, bit 5-9 = G, bit 10-14 = B
 * Bit 15 is unused (sometimes alpha in OBJ palettes).
 */
rgb_color_t rgb555_to_rgb888(uint16_t color);

/*
 * Read a 16-color (4bpp) palette from raw data.
 * data must point to at least 32 bytes of RGB555 color data.
 */
palette_t palette_read_16(const uint8_t *data);

/*
 * Read a 256-color (8bpp) palette from raw data.
 * data must point to at least 512 bytes of RGB555 color data.
 */
palette_t palette_read_256(const uint8_t *data);

/*
 * Read N colors from raw data.
 */
palette_t palette_read_n(const uint8_t *data, int num_colors);

/*
 * Save palette as raw .gbapal file (RGB555, little-endian 16-bit values).
 * Returns 0 on success, -1 on failure.
 */
int palette_save_raw(const palette_t *pal, const char *filename);

/*
 * Generate a default grayscale palette (for when no palette is available).
 */
palette_t palette_grayscale(int num_colors);

#endif /* PALETTE_H */
