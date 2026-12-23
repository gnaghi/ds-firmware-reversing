/* nioufw-flags: -opt speed -O1 */
/* nioufw-include: NITRO SDK v2.0RC3/include */
/* nioufw-include-local: ../../arm9boot/user */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 GUI (Part 3), matching reconstruction
  File:     gui_acsign_heap.c

  Heap of the big-number code of the signature check (32 KB, first fit,
  blocks [size in words, magic] ... [magic, size in words]).

  Original functions: 0x0236FD54 .. 0x0236FEBF (Thumb).
  Compiler: mwccarm 1.2/base, -thumb -O1 -opt speed, NitroSDK 2.0 headers
            (this file was built with less optimisation than the rest).
  Check:    python tools/match/check.py --part arm9gui src/match/arm9gui/user/gui_acsign_heap.c --asm
 *---------------------------------------------------------------------------*/

#include "gui9.h"

#define HEAP_WORDS              0x2000  /* 32 KB */
#define HEAP_BLOCK_FREE         0xF055550F
#define HEAP_BLOCK_USED         0xF0AAAA0F
#define HEAP_MIN_SIZE           16

void            acsign_free(void *ptr);
void           *acsign_alloc(int size);
void            acsign_heap_init(void);


static u32      sHeap[HEAP_WORDS];      /* 0x02390A14 */
extern u32      gui_acsign_heap_end[];  /* 0x02398A14: end of sHeap */

/*---------------------------------------------------------------------------*
  Name:         acsign_free

  Description:  frees a block, merged with its free neighbours. A block is
                [size in words, magic] ... [magic, size in words].

  Original:     0x0236FD54
 *---------------------------------------------------------------------------*/
void acsign_free(void *ptr)
{
    if (ptr != NULL)
    {
        u32    *block = (u32 *)ptr - 2;
        u32    *next = block + ((vu32 *)ptr)[-2];
        u32     size = ((vu32 *)ptr)[-2];

        if (((vu32 *)ptr)[-2] == next[-1] && block[1] == next[-2])
        {
            u32    *other;

            if (block != sHeap && (other = block - block[-1], other[1] == HEAP_BLOCK_FREE))
            {
                size += other[0];
                block = other;
            }
            if (next != gui_acsign_heap_end && (other = next + next[0], other[-2] == HEAP_BLOCK_FREE))
            {
                size += other[-1];
                next = other;
            }
            next[-1] = size;
            block[0] = next[-1];
            next[-2] = HEAP_BLOCK_FREE;
            block[1] = next[-2];
        }
    }
}

/*---------------------------------------------------------------------------*
  Name:         acsign_alloc

  Description:  first fit allocation, cleared.

  Original:     0x0236FDE8
 *---------------------------------------------------------------------------*/
void *acsign_alloc(int size)
{
    u32    *block = sHeap;
    u32     total;
    u32    *end = gui_acsign_heap_end;

    if (size == 0)
    {
        return NULL;
    }
    if (size < HEAP_MIN_SIZE)
    {
        size = HEAP_MIN_SIZE;
    }
    total = (((u32)size + 3) & ~3) / 4 + 4;     /* header and trailer included */
    while (TRUE)
    {
        u32     blockSize;

        if (block >= end)
        {
            block = NULL;
            break;
        }
        blockSize = block[0];
        if (block[1] == HEAP_BLOCK_USED)
        {
            block += blockSize;
            continue;
        }
        if (blockSize >= total + 8)     /* room left for a free block */
        {
            break;
        }
        block += blockSize;
    }
    if (block == NULL)
    {
        return NULL;
    }
    {
        u32    *next;
        u32     freeMagic;
        u32     freeSize;

        freeSize = block[0];
        freeMagic = block[1];
        block[0] = total;
        block[1] = HEAP_BLOCK_USED;
        next = block + block[0];
        next[-1] = total;
        next[-2] = HEAP_BLOCK_USED;
        if (next < end)
        {
            u32    *after;

            next[0] = freeSize - total;
            next[1] = freeMagic;
            after = next + next[0];
            after[-1] = freeSize - total;
            after[-2] = freeMagic;
        }
    }
    (void)acsign_memset(block + 2, 0, (total - 4) * 4);
    return block + 2;
}

/*---------------------------------------------------------------------------*
  Name:         acsign_heap_init

  Original:     0x0236FE9C
 *---------------------------------------------------------------------------*/
void acsign_heap_init(void)
{
    u32    *end = gui_acsign_heap_end;
    u32     words = (u32)((u8 *)end - (u8 *)sHeap) >> 2;

    sHeap[0] = words;
    sHeap[1] = HEAP_BLOCK_FREE;
    end[-1] = words;
    end[-2] = HEAP_BLOCK_FREE;
}
