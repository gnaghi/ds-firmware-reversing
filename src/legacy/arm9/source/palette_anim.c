/*
 * palette_anim.c - Palette animation system
 * Decompiled from arm9gui.bin @ 0x0200F5E4+
 *
 * Manages up to 4 animated palette slots per frame.
 * Each slot can crossfade or lerp between palette states.
 */

#include "gui.h"
#include "gui_structs.h"

#define PAL_ANIM_ENTRY_SIZE   0x2B4   /* 692 bytes per entry */
#define PAL_ANIM_ARRAY_OFFSET 0x2F8   /* offset from context base to anim array */
#define PAL_BUFFER_SIZE       0x200   /* 512 bytes = full 256-color palette */
#define PAL_OUTPUT_OFFSET     0x210   /* offset within entry to the 32-byte output */

/*
 * gamelist_vblank @ 0x02368104
 *
 * Called each frame. For each of the 4 palette animation slots,
 * if active: copies source palette to buffer, then DMA copies
 * the processed 32-byte sub-palette to hardware palette RAM.
 */
void palette_anim_update(int context)
{
    for (int i = 0; i < PAL_ANIM_SLOT_COUNT; i++) {
        PaletteAnimEntry *entry = (PaletteAnimEntry *)(
            context + PAL_ANIM_ARRAY_OFFSET + PAL_ANIM_ENTRY_SIZE * i);

        if (entry->enabled && entry->source) {
            /* Copy full source palette to internal buffer */
            bios_copy_pal_data(&entry->buffer, entry->source, PAL_BUFFER_SIZE);

            /* DMA the processed 16-color output to hardware palette slot */
            bios_dma_copy16((u8*)entry + PAL_OUTPUT_OFFSET,
                           entry->slot_index << 5,  /* slot * 32 bytes */
                           32);
        }
    }
}

/*
 * gamelist_remove_step @ 0x0236815C
 *
 * Crossfade between two palette states over 10 frames.
 * Uses BLDALPHA register for hardware alpha blending.
 * After completion, traverses linked list to clean up animation nodes.
 */
void palette_blend_step(int context)
{
    int *counter = (int *)(context + 0x100);  /* blend frame counter */
    (*counter)++;

    if (*counter < 11) {
        /* Interpolate alpha: counter goes 0→10, alpha 0→16 */
        s16 alpha = bios_div(*counter << 4, 10);
        REG_SUB_BLDALPHA = (16 - alpha) | (alpha << 8);
    } else {
        /* Blend complete — clean up animation chain */
        *counter = 0;

        /* Walk linked list of animation descriptors */
        void **node = *(void***)(context + 0x104);
        while (node != NULL) {
            void **next = (void **)*node;
            if (((int*)node)[10] != 0) {
                if (((int*)node)[2] != 0) {
                    *(int*)(((int*)node)[2] + 8) = 0;
                }
            }
            node = next;
        }
    }
}

/*
 * gamelist_scroll_step @ 0x023681D4
 *
 * Linear interpolation of color values over 16 frames.
 * For each animation item in the linked list:
 *   result = (counter * target + (16 - counter) * source) / 16
 */
void color_lerp_step(int context)
{
    int *counter = (int *)(context + 0x120);
    (*counter)++;

    if (*counter < 17) {
        int t = *counter;

        /* Walk linked list */
        u32 *node = *(u32**)(context + 0x124);
        while (node != NULL) {
            if (node[6] != node[4]) {
                /* Lerp: weighted average */
                node[6] = bios_div(t * node[4] + (16 - t) * node[5], 16);
            }
            node = (u32*)node[0];  /* next pointer */
        }
    } else {
        /* Lerp complete — finalize */
        *counter = 0;

        u32 *node = *(u32**)(context + 0x124);
        while (node != NULL) {
            node[6] = node[4];  /* snap to target */
            node = (u32*)node[0];
        }
    }
}
