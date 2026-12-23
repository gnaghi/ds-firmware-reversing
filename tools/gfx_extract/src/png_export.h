#ifndef PNG_EXPORT_H
#define PNG_EXPORT_H

#include "tiles.h"
#include "palette.h"

/*
 * Write an indexed PNG with embedded palette.
 * If transparent_idx >= 0, that palette entry is marked transparent.
 * Returns 0 on success, -1 on failure.
 */
int png_write_indexed(const char *filename, const indexed_image_t *img,
                      const palette_t *pal, int transparent_idx);

/*
 * Write an RGBA PNG from an RGB image (with optional alpha channel).
 * Returns 0 on success, -1 on failure.
 */
int png_write_rgba(const char *filename, const rgb_image_t *img);

/*
 * Write a palette preview PNG (a horizontal strip of colored squares).
 * Each color is rendered as a square_size x square_size block.
 * Returns 0 on success, -1 on failure.
 */
int png_write_palette_preview(const char *filename, const palette_t *pal,
                              int square_size);

#endif /* PNG_EXPORT_H */
