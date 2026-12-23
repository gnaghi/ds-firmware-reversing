#include "tiles.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TILE_SIZE 8 /* pixels per side */

indexed_image_t *tiles_decode_4bpp(const uint8_t *data, size_t data_size,
                                   int width_tiles, int tile_count)
{
    const int bytes_per_tile = 32; /* 4bpp: 8*8/2 = 32 bytes */

    if (tile_count <= 0)
        tile_count = (int)(data_size / bytes_per_tile);

    if (tile_count <= 0)
        return NULL;

    if (width_tiles <= 0)
        width_tiles = 16; /* default: 16 tiles wide = 128 pixels */

    int height_tiles = (tile_count + width_tiles - 1) / width_tiles;

    indexed_image_t *img = calloc(1, sizeof(*img));
    if (!img) return NULL;

    img->width = width_tiles * TILE_SIZE;
    img->height = height_tiles * TILE_SIZE;
    img->bpp = 4;
    img->pixels = calloc((size_t)(img->width * img->height), 1);
    if (!img->pixels) {
        free(img);
        return NULL;
    }

    for (int t = 0; t < tile_count; t++) {
        int tx = t % width_tiles;
        int ty = t / width_tiles;
        int base_x = tx * TILE_SIZE;
        int base_y = ty * TILE_SIZE;

        const uint8_t *tile = data + (size_t)t * bytes_per_tile;
        if ((size_t)t * bytes_per_tile + bytes_per_tile > data_size)
            break;

        for (int row = 0; row < TILE_SIZE; row++) {
            for (int col = 0; col < TILE_SIZE; col += 2) {
                uint8_t byte = tile[row * 4 + col / 2];
                uint8_t lo = byte & 0x0F;        /* left pixel */
                uint8_t hi = (byte >> 4) & 0x0F;  /* right pixel */

                int px = base_x + col;
                int py = base_y + row;
                if (px < img->width && py < img->height) {
                    img->pixels[py * img->width + px] = lo;
                    img->pixels[py * img->width + px + 1] = hi;
                }
            }
        }
    }

    return img;
}

indexed_image_t *tiles_decode_8bpp(const uint8_t *data, size_t data_size,
                                   int width_tiles, int tile_count)
{
    const int bytes_per_tile = 64; /* 8bpp: 8*8 = 64 bytes */

    if (tile_count <= 0)
        tile_count = (int)(data_size / bytes_per_tile);

    if (tile_count <= 0)
        return NULL;

    if (width_tiles <= 0)
        width_tiles = 16;

    int height_tiles = (tile_count + width_tiles - 1) / width_tiles;

    indexed_image_t *img = calloc(1, sizeof(*img));
    if (!img) return NULL;

    img->width = width_tiles * TILE_SIZE;
    img->height = height_tiles * TILE_SIZE;
    img->bpp = 8;
    img->pixels = calloc((size_t)(img->width * img->height), 1);
    if (!img->pixels) {
        free(img);
        return NULL;
    }

    for (int t = 0; t < tile_count; t++) {
        int tx = t % width_tiles;
        int ty = t / width_tiles;
        int base_x = tx * TILE_SIZE;
        int base_y = ty * TILE_SIZE;

        const uint8_t *tile = data + (size_t)t * bytes_per_tile;
        if ((size_t)t * bytes_per_tile + bytes_per_tile > data_size)
            break;

        for (int row = 0; row < TILE_SIZE; row++) {
            for (int col = 0; col < TILE_SIZE; col++) {
                int px = base_x + col;
                int py = base_y + row;
                if (px < img->width && py < img->height)
                    img->pixels[py * img->width + px] = tile[row * 8 + col];
            }
        }
    }

    return img;
}

indexed_image_t *bitmap_decode_1bpp(const uint8_t *data, size_t data_size,
                                    int width_pixels)
{
    if (width_pixels <= 0)
        width_pixels = 128;

    int total_pixels = (int)(data_size * 8);
    int height_pixels = (total_pixels + width_pixels - 1) / width_pixels;

    indexed_image_t *img = calloc(1, sizeof(*img));
    if (!img) return NULL;

    img->width = width_pixels;
    img->height = height_pixels;
    img->bpp = 1;
    img->pixels = calloc((size_t)(img->width * img->height), 1);
    if (!img->pixels) {
        free(img);
        return NULL;
    }

    for (size_t i = 0; i < data_size; i++) {
        uint8_t byte = data[i];
        for (int bit = 0; bit < 8; bit++) {
            int pixel_idx = (int)(i * 8 + bit);
            int x = pixel_idx % width_pixels;
            int y = pixel_idx / width_pixels;
            if (y >= img->height) break;
            /* MSB first for font bitmaps */
            img->pixels[y * img->width + x] = (byte >> (7 - bit)) & 1;
        }
    }

    return img;
}

rgb_image_t *image_apply_palette(const indexed_image_t *img, const palette_t *pal,
                                 int transparent_idx)
{
    rgb_image_t *rgb = calloc(1, sizeof(*rgb));
    if (!rgb) return NULL;

    rgb->width = img->width;
    rgb->height = img->height;
    rgb->data = calloc((size_t)(img->width * img->height * 3), 1);
    rgb->alpha = calloc((size_t)(img->width * img->height), 1);
    if (!rgb->data || !rgb->alpha) {
        free(rgb->data);
        free(rgb->alpha);
        free(rgb);
        return NULL;
    }

    for (int i = 0; i < img->width * img->height; i++) {
        uint8_t idx = img->pixels[i];
        if (idx < pal->num_colors) {
            rgb->data[i * 3 + 0] = pal->colors[idx].r;
            rgb->data[i * 3 + 1] = pal->colors[idx].g;
            rgb->data[i * 3 + 2] = pal->colors[idx].b;
        }
        rgb->alpha[i] = (transparent_idx >= 0 && idx == transparent_idx) ? 0 : 255;
    }

    return rgb;
}

int tiles_save_raw(const uint8_t *data, size_t size, const char *filename)
{
    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "Error: cannot open '%s' for writing\n", filename);
        return -1;
    }
    fwrite(data, 1, size, f);
    fclose(f);
    return 0;
}

void indexed_image_free(indexed_image_t *img)
{
    if (img) {
        free(img->pixels);
        free(img);
    }
}

void rgb_image_free(rgb_image_t *img)
{
    if (img) {
        free(img->data);
        free(img->alpha);
        free(img);
    }
}
