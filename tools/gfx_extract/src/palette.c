#include "palette.h"
#include <stdio.h>
#include <string.h>

rgb_color_t rgb555_to_rgb888(uint16_t color)
{
    rgb_color_t c;
    /* NDS RGB555: bits 0-4=R, 5-9=G, 10-14=B */
    uint8_t r5 = (color >>  0) & 0x1F;
    uint8_t g5 = (color >>  5) & 0x1F;
    uint8_t b5 = (color >> 10) & 0x1F;

    /* Convert 5-bit to 8-bit: multiply by 255/31 ~ (val << 3) | (val >> 2) */
    c.r = (r5 << 3) | (r5 >> 2);
    c.g = (g5 << 3) | (g5 >> 2);
    c.b = (b5 << 3) | (b5 >> 2);

    return c;
}

palette_t palette_read_n(const uint8_t *data, int num_colors)
{
    palette_t pal;
    memset(&pal, 0, sizeof(pal));

    if (num_colors > 256)
        num_colors = 256;

    pal.num_colors = num_colors;
    for (int i = 0; i < num_colors; i++) {
        pal.raw[i] = (uint16_t)data[i * 2] | ((uint16_t)data[i * 2 + 1] << 8);
        pal.colors[i] = rgb555_to_rgb888(pal.raw[i]);
    }

    return pal;
}

palette_t palette_read_16(const uint8_t *data)
{
    return palette_read_n(data, 16);
}

palette_t palette_read_256(const uint8_t *data)
{
    return palette_read_n(data, 256);
}

int palette_save_raw(const palette_t *pal, const char *filename)
{
    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "Error: cannot open '%s' for writing\n", filename);
        return -1;
    }

    for (int i = 0; i < pal->num_colors; i++) {
        uint8_t lo = (uint8_t)(pal->raw[i] & 0xFF);
        uint8_t hi = (uint8_t)((pal->raw[i] >> 8) & 0xFF);
        fwrite(&lo, 1, 1, f);
        fwrite(&hi, 1, 1, f);
    }

    fclose(f);
    return 0;
}

palette_t palette_grayscale(int num_colors)
{
    palette_t pal;
    memset(&pal, 0, sizeof(pal));

    if (num_colors > 256)
        num_colors = 256;

    pal.num_colors = num_colors;
    for (int i = 0; i < num_colors; i++) {
        int gray8 = (i * 255) / (num_colors > 1 ? num_colors - 1 : 1);
        int gray5 = gray8 >> 3;
        pal.raw[i] = (uint16_t)(gray5 | (gray5 << 5) | (gray5 << 10));
        pal.colors[i].r = (uint8_t)gray8;
        pal.colors[i].g = (uint8_t)gray8;
        pal.colors[i].b = (uint8_t)gray8;
    }

    return pal;
}
