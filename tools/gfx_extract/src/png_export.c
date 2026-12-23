#include "png_export.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef HAS_LIBPNG
#include <png.h>

int png_write_indexed(const char *filename, const indexed_image_t *img,
                      const palette_t *pal, int transparent_idx)
{
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error: cannot open '%s' for writing\n", filename);
        return -1;
    }

    png_structp png = png_create_write_struct(PNG_LIBPNG_VER_STRING,
                                              NULL, NULL, NULL);
    if (!png) {
        fclose(fp);
        return -1;
    }

    png_infop info = png_create_info_struct(png);
    if (!info) {
        png_destroy_write_struct(&png, NULL);
        fclose(fp);
        return -1;
    }

    if (setjmp(png_jmpbuf(png))) {
        png_destroy_write_struct(&png, &info);
        fclose(fp);
        return -1;
    }

    png_init_io(png, fp);

    /* Determine bit depth: 4bpp images use 4-bit palette, otherwise 8-bit */
    int bit_depth = (img->bpp <= 4 && pal->num_colors <= 16) ? 4 : 8;

    png_set_IHDR(png, info,
                 (png_uint_32)img->width, (png_uint_32)img->height,
                 bit_depth, PNG_COLOR_TYPE_PALETTE,
                 PNG_INTERLACE_NONE,
                 PNG_COMPRESSION_TYPE_DEFAULT,
                 PNG_FILTER_TYPE_DEFAULT);

    /* Set palette */
    png_color png_pal[256];
    for (int i = 0; i < pal->num_colors; i++) {
        png_pal[i].red   = pal->colors[i].r;
        png_pal[i].green = pal->colors[i].g;
        png_pal[i].blue  = pal->colors[i].b;
    }
    png_set_PLTE(png, info, png_pal, pal->num_colors);

    /* Set transparency */
    if (transparent_idx >= 0 && transparent_idx < pal->num_colors) {
        png_byte trans[256];
        memset(trans, 255, sizeof(trans));
        trans[transparent_idx] = 0;
        png_set_tRNS(png, info, trans, transparent_idx + 1, NULL);
    }

    png_write_info(png, info);

    /* For 4-bit depth, libpng expects packed pixels (2 per byte) */
    if (bit_depth == 4) {
        png_set_packing(png);
    }

    /* Write rows */
    for (int y = 0; y < img->height; y++) {
        png_write_row(png, img->pixels + y * img->width);
    }

    png_write_end(png, NULL);
    png_destroy_write_struct(&png, &info);
    fclose(fp);
    return 0;
}

int png_write_rgba(const char *filename, const rgb_image_t *img)
{
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error: cannot open '%s' for writing\n", filename);
        return -1;
    }

    png_structp png = png_create_write_struct(PNG_LIBPNG_VER_STRING,
                                              NULL, NULL, NULL);
    if (!png) {
        fclose(fp);
        return -1;
    }

    png_infop info = png_create_info_struct(png);
    if (!info) {
        png_destroy_write_struct(&png, NULL);
        fclose(fp);
        return -1;
    }

    if (setjmp(png_jmpbuf(png))) {
        png_destroy_write_struct(&png, &info);
        fclose(fp);
        return -1;
    }

    png_init_io(png, fp);

    int has_alpha = (img->alpha != NULL);
    int color_type = has_alpha ? PNG_COLOR_TYPE_RGBA : PNG_COLOR_TYPE_RGB;
    int channels = has_alpha ? 4 : 3;

    png_set_IHDR(png, info,
                 (png_uint_32)img->width, (png_uint_32)img->height,
                 8, color_type,
                 PNG_INTERLACE_NONE,
                 PNG_COMPRESSION_TYPE_DEFAULT,
                 PNG_FILTER_TYPE_DEFAULT);

    png_write_info(png, info);

    uint8_t *row_buf = malloc((size_t)(img->width * channels));
    if (!row_buf) {
        png_destroy_write_struct(&png, &info);
        fclose(fp);
        return -1;
    }

    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            int si = y * img->width + x;
            row_buf[x * channels + 0] = img->data[si * 3 + 0];
            row_buf[x * channels + 1] = img->data[si * 3 + 1];
            row_buf[x * channels + 2] = img->data[si * 3 + 2];
            if (has_alpha)
                row_buf[x * channels + 3] = img->alpha[si];
        }
        png_write_row(png, row_buf);
    }

    free(row_buf);
    png_write_end(png, NULL);
    png_destroy_write_struct(&png, &info);
    fclose(fp);
    return 0;
}

int png_write_palette_preview(const char *filename, const palette_t *pal,
                              int square_size)
{
    if (square_size <= 0) square_size = 16;

    int cols = pal->num_colors;
    if (cols > 16) cols = 16;
    int rows = (pal->num_colors + cols - 1) / cols;

    int width = cols * square_size;
    int height = rows * square_size;

    rgb_image_t img;
    img.width = width;
    img.height = height;
    img.data = calloc((size_t)(width * height * 3), 1);
    img.alpha = NULL;
    if (!img.data) return -1;

    for (int i = 0; i < pal->num_colors; i++) {
        int cx = (i % cols) * square_size;
        int cy = (i / cols) * square_size;

        for (int dy = 0; dy < square_size; dy++) {
            for (int dx = 0; dx < square_size; dx++) {
                int px = cx + dx;
                int py = cy + dy;
                if (px < width && py < height) {
                    int idx = (py * width + px) * 3;
                    img.data[idx + 0] = pal->colors[i].r;
                    img.data[idx + 1] = pal->colors[i].g;
                    img.data[idx + 2] = pal->colors[i].b;
                }
            }
        }
    }

    int ret = png_write_rgba(filename, &img);
    free(img.data);
    return ret;
}

#else /* !HAS_LIBPNG */

/*
 * Minimal BMP writer fallback when libpng is not available.
 * Writes 24-bit uncompressed BMP.
 */

static int write_bmp(const char *filename, int width, int height,
                     const uint8_t *rgb_data, const uint8_t *alpha_data)
{
    (void)alpha_data; /* BMP doesn't support alpha easily; ignore */
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Error: cannot open '%s' for writing\n", filename);
        return -1;
    }

    int row_stride = ((width * 3 + 3) / 4) * 4; /* align to 4 bytes */
    int pixel_data_size = row_stride * height;
    int file_size = 14 + 40 + pixel_data_size; /* BMP header + DIB header + data */

    /* BMP file header (14 bytes) */
    uint8_t bmp_hdr[14] = {0};
    bmp_hdr[0] = 'B'; bmp_hdr[1] = 'M';
    bmp_hdr[2] = (uint8_t)(file_size);
    bmp_hdr[3] = (uint8_t)(file_size >> 8);
    bmp_hdr[4] = (uint8_t)(file_size >> 16);
    bmp_hdr[5] = (uint8_t)(file_size >> 24);
    bmp_hdr[10] = 54; /* offset to pixel data */
    fwrite(bmp_hdr, 1, 14, fp);

    /* DIB header (BITMAPINFOHEADER, 40 bytes) */
    uint8_t dib[40] = {0};
    dib[0] = 40;
    dib[4] = (uint8_t)(width);
    dib[5] = (uint8_t)(width >> 8);
    dib[8] = (uint8_t)(height);
    dib[9] = (uint8_t)(height >> 8);
    dib[12] = 1; /* planes */
    dib[14] = 24; /* bits per pixel */
    fwrite(dib, 1, 40, fp);

    /* Pixel data (bottom-up) */
    uint8_t *row_buf = calloc((size_t)row_stride, 1);
    for (int y = height - 1; y >= 0; y--) {
        for (int x = 0; x < width; x++) {
            int si = (y * width + x) * 3;
            row_buf[x * 3 + 0] = rgb_data[si + 2]; /* B */
            row_buf[x * 3 + 1] = rgb_data[si + 1]; /* G */
            row_buf[x * 3 + 2] = rgb_data[si + 0]; /* R */
        }
        fwrite(row_buf, 1, (size_t)row_stride, fp);
    }

    free(row_buf);
    fclose(fp);
    return 0;
}

int png_write_indexed(const char *filename, const indexed_image_t *img,
                      const palette_t *pal, int transparent_idx)
{
    /* Convert to RGB and write as BMP */
    fprintf(stderr, "Warning: libpng not available, writing BMP instead of PNG\n");

    /* Change extension to .bmp */
    char *bmp_name = malloc(strlen(filename) + 5);
    strcpy(bmp_name, filename);
    char *dot = strrchr(bmp_name, '.');
    if (dot) strcpy(dot, ".bmp");
    else strcat(bmp_name, ".bmp");

    rgb_image_t *rgb = image_apply_palette(img, pal, transparent_idx);
    if (!rgb) {
        free(bmp_name);
        return -1;
    }

    int ret = write_bmp(bmp_name, rgb->width, rgb->height, rgb->data, rgb->alpha);
    rgb_image_free(rgb);
    free(bmp_name);
    return ret;
}

int png_write_rgba(const char *filename, const rgb_image_t *img)
{
    fprintf(stderr, "Warning: libpng not available, writing BMP instead of PNG\n");

    char *bmp_name = malloc(strlen(filename) + 5);
    strcpy(bmp_name, filename);
    char *dot = strrchr(bmp_name, '.');
    if (dot) strcpy(dot, ".bmp");
    else strcat(bmp_name, ".bmp");

    int ret = write_bmp(bmp_name, img->width, img->height, img->data, img->alpha);
    free(bmp_name);
    return ret;
}

int png_write_palette_preview(const char *filename, const palette_t *pal,
                              int square_size)
{
    if (square_size <= 0) square_size = 16;

    int cols = pal->num_colors;
    if (cols > 16) cols = 16;
    int rows = (pal->num_colors + cols - 1) / cols;

    int width = cols * square_size;
    int height = rows * square_size;

    rgb_image_t img;
    img.width = width;
    img.height = height;
    img.data = calloc((size_t)(width * height * 3), 1);
    img.alpha = NULL;
    if (!img.data) return -1;

    for (int i = 0; i < pal->num_colors; i++) {
        int cx = (i % cols) * square_size;
        int cy = (i / cols) * square_size;
        for (int dy = 0; dy < square_size; dy++) {
            for (int dx = 0; dx < square_size; dx++) {
                int px = cx + dx;
                int py = cy + dy;
                if (px < width && py < height) {
                    int idx = (py * width + px) * 3;
                    img.data[idx + 0] = pal->colors[i].r;
                    img.data[idx + 1] = pal->colors[i].g;
                    img.data[idx + 2] = pal->colors[i].b;
                }
            }
        }
    }

    int ret = png_write_rgba(filename, &img);
    free(img.data);
    return ret;
}

#endif /* HAS_LIBPNG */
