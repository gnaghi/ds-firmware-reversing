#!/bin/bash
#
# Example nitrogfx conversion script for DS firmware GUI graphics
#
# This script shows how to use nitrogfx to convert the raw tile/palette
# files extracted by gfx_extract into PNG images.
#
# Prerequisites:
#   - nitrogfx (from devkitPro or standalone build)
#   - Run gfx_extract first: ./gfx_extract gui_data.bin output/
#
# nitrogfx reference:
#   nitrogfx <input> <output> [-width <tiles>] [-palette <file>]
#

NITROGFX=nitrogfx
OUTDIR="${1:-output}"

if [ ! -d "$OUTDIR" ]; then
    echo "Error: output directory '$OUTDIR' not found."
    echo "Run gfx_extract first: ./gfx_extract gui_data.bin $OUTDIR/"
    exit 1
fi

echo "Converting raw files in $OUTDIR using nitrogfx..."

# --- Background tiles ---
if [ -f "$OUTDIR/bg_tiles/bg_tiles.4bpp" ]; then
    echo "Converting BG tiles..."
    # Convert 4bpp tile data to PNG (needs palette)
    # Width 32 = 256 pixels wide (32 tiles of 8 pixels each)
    if [ -f "$OUTDIR/palettes/pal_00.gbapal" ]; then
        $NITROGFX "$OUTDIR/bg_tiles/bg_tiles.4bpp" \
            "$OUTDIR/bg_tiles/bg_tiles_nitro.png" \
            -width 32 \
            -palette "$OUTDIR/palettes/pal_00.gbapal"
    fi
fi

# --- Cell sprite tiles ---
for cell_dir in "$OUTDIR"/cells_*/; do
    if [ -f "${cell_dir}tiles.4bpp" ]; then
        idx=$(basename "$cell_dir" | sed 's/cells_//')
        echo "Converting cell tiles $idx..."
        if [ -f "$OUTDIR/palettes/pal_00.gbapal" ]; then
            $NITROGFX "${cell_dir}tiles.4bpp" \
                "${cell_dir}tiles_nitro.png" \
                -width 16 \
                -palette "$OUTDIR/palettes/pal_00.gbapal"
        fi
    fi
done

# --- Manual conversion examples ---
echo ""
echo "Manual conversion examples:"
echo "  # Convert specific tile data with specific palette:"
echo "  $NITROGFX output/bg_tiles/bg_tiles.4bpp output/bg.png -width 32 -palette output/palettes/pal_00.gbapal"
echo ""
echo "  # Convert palette to PNG preview:"
echo "  $NITROGFX output/palettes/pal_00.gbapal output/palettes/pal_00.png"
echo ""
echo "  # Use gfx_extract manual mode for precise control:"
echo "  ./gfx_extract gui_data.bin tiles.png -offset 0x7800 -size 0x10000 -bpp 4 -width 32 -pal_offset 0x18000"

echo ""
echo "Done."
