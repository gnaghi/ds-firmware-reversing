#ifndef TILES_H
#define TILES_H

#include <stdint.h>
#include <stddef.h>
#include "palette.h"

/*
 * An indexed (palette-based) image: pixel values are palette indices.
 */
typedef struct {
    int width;          /* in pixels */
    int height;         /* in pixels */
    int bpp;            /* 4 or 8 */
    uint8_t *pixels;    /* width * height bytes, one byte per pixel (index) */
} indexed_image_t;

/*
 * An RGB image (for direct output).
 */
typedef struct {
    int width;
    int height;
    uint8_t *data;      /* width * height * 3 bytes (R, G, B) */
    uint8_t *alpha;     /* width * height bytes, or NULL if no alpha */
} rgb_image_t;

/*
 * Decode 4bpp tile data into an indexed image.
 * Tiles are 8x8 pixels; each tile is 32 bytes.
 * width_tiles: number of tiles per row in the output image.
 * tile_count: number of tiles to decode (0 = auto from data_size).
 * Returns a newly allocated indexed_image_t. Caller must free with image_free().
 */
indexed_image_t *tiles_decode_4bpp(const uint8_t *data, size_t data_size,
                                   int width_tiles, int tile_count);

/*
 * Decode 8bpp tile data into an indexed image.
 * Tiles are 8x8 pixels; each tile is 64 bytes.
 */
indexed_image_t *tiles_decode_8bpp(const uint8_t *data, size_t data_size,
                                   int width_tiles, int tile_count);

/*
 * Decode 1bpp bitmap data (used for fonts) into an indexed image.
 * Each byte = 8 pixels. MSB first.
 * width_pixels: width of the output image in pixels.
 */
indexed_image_t *bitmap_decode_1bpp(const uint8_t *data, size_t data_size,
                                    int width_pixels);

/*
 * Apply a palette to an indexed image, producing an RGB image.
 * If transparent_idx >= 0, that palette index gets alpha=0.
 */
rgb_image_t *image_apply_palette(const indexed_image_t *img, const palette_t *pal,
                                 int transparent_idx);

/*
 * Save raw tile data (4bpp or 8bpp) for nitrogfx compatibility.
 * For 4bpp: saves as .4bpp file.
 * For 8bpp: saves as .8bpp file.
 */
int tiles_save_raw(const uint8_t *data, size_t size, const char *filename);

/*
 * Free an indexed image.
 */
void indexed_image_free(indexed_image_t *img);

/*
 * Free an RGB image.
 */
void rgb_image_free(rgb_image_t *img);

#endif /* TILES_H */
