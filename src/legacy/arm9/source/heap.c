/*
 * heap.c - Simple heap allocator
 * Decompiled from arm9gui.bin @ 0x020172C8+
 *
 * Block allocator with coalescing free.
 * Each block has an 8-byte header:
 *   -8: block size (including header)
 *   -4: guard value (copy of size for integrity check)
 */

#include "gui.h"

/* Heap state */
extern void *heap_free_list;  /* at some RAM address, resolved from DAT */

/*
 * heap_alloc @ 0x020172c8
 *
 * Allocates 'size' bytes from the heap.
 * Returns pointer to usable memory (past the 8-byte header).
 * Returns NULL if no block large enough.
 */
void *heap_alloc(int size)
{
    /* TODO: full implementation from decompilation
     * Algorithm:
     * 1. Walk free list looking for block >= size + 8
     * 2. If found, split block if remainder >= minimum
     * 3. Set header: block[-2] = total_size, block[-1] = total_size (guard)
     * 4. Return block pointer (past header)
     */
    return NULL;
}

/*
 * heap_free @ 0x02017234
 *
 * Frees a previously allocated block.
 * Checks guard values for heap corruption detection.
 * Merges with adjacent free blocks (coalescing).
 */
void heap_free(void *ptr)
{
    if (ptr == NULL) return;

    int *header = (int*)ptr - 2;
    int size = header[0];

    /* Integrity check: guard must match size */
    int *footer = (int*)((u8*)header + size);
    if (header[0] != footer[-1] || header[1] != footer[-2]) {
        /* Heap corruption detected! */
        return;
    }

    /* TODO: full implementation
     * 1. Check if previous block is free → merge backward
     * 2. Check if next block is free → merge forward
     * 3. Add to free list
     */
}

/*
 * mem_copy @ 0x020171f0
 *
 * Safe memcpy wrapper — checks for NULL pointers.
 */
void *mem_copy(void *dest, void *src, int size)
{
    if (dest != NULL && src != NULL) {
        bios_memcpy(size, dest);  /* BIOS memcpy */
        return dest;
    }
    return NULL;
}
