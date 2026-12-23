/*
 * os_arena.c  --  Memory arenas + heap (clean-room reimplementation).
 *
 * The firmware only uses arena id 8 (ARM7 WRAM): NitroSpMain sets the
 * bounds (OS_SetArenaHi/Lo), then the subsystems (notably SND) create a
 * heap in it and allocate via OS_AllocFromHeap/OS_FreeToHeap.
 *
 * Original implementation: bounds per id, one heap per arena, first-fit
 * allocation over a free-block list, coalescing on free.
 * Behaviour reference: sdk/os_alloc.c (spec only, not the code).
 */

#include "fw_os.h"

typedef struct FWHeapBlock {
    struct FWHeapBlock *next;
    u32                 size;       /* block size, header included */
} FWHeapBlock;

typedef struct {
    void        *lo;
    void        *hi;
    FWHeapBlock *freeList;          /* NULL as long as the heap does not exist */
    BOOL         heapCreated;
} FWArena;

static FWArena sArenas[OS_ARENA_MAX];

#define FW_HEAP_ALIGN(n)   (((n) + 7u) & ~7u)
#define FW_HEAP_MIN_SPLIT  (sizeof(FWHeapBlock) + 8u)

void OS_InitArena(void)
{
    /* The actual bounds are set by the boot code (OS_SetArenaLo/Hi);
     * nothing to precompute here in this implementation. */
}

void *OS_GetArenaLo(OSArenaId id) { return sArenas[id].lo; }
void *OS_GetArenaHi(OSArenaId id) { return sArenas[id].hi; }
void  OS_SetArenaLo(OSArenaId id, void *lo) { sArenas[id].lo = lo; }
void  OS_SetArenaHi(OSArenaId id, void *hi) { sArenas[id].hi = hi; }

/* Creates the heap of arena `id` on [start..end[. Returns the heap number
 * (always 0: a single heap per arena in this implementation). */
int OS_CreateHeap(OSArenaId id, void *start, void *end)
{
    FWArena     *a = &sArenas[id];
    FWHeapBlock *b;
    u32 base = FW_HEAP_ALIGN((u32)start);

    if ((u32)end <= base + sizeof(FWHeapBlock))
        return -1;

    b = (FWHeapBlock *)base;
    b->next = NULL;
    b->size = ((u32)end & ~7u) - base;

    a->freeList    = b;
    a->heapCreated = TRUE;
    return 0;
}

/* Lazy heap: if no heap has been created explicitly, the first
 * allocation creates one on [arenaLo..arenaHi[. */
static FWArena *OSi_HeapOf(OSArenaId id)
{
    FWArena *a = &sArenas[id];

    if (!a->heapCreated && a->lo != NULL && a->hi != NULL)
        OS_CreateHeap(id, a->lo, a->hi);
    return a;
}

void *OS_AllocFromHeap(OSArenaId id, int heap, u32 size)
{
    OSIntrMode   state = OS_DisableInterrupts();
    FWArena     *a = OSi_HeapOf(id);
    FWHeapBlock *b, **prev;

    (void)heap;
    size = FW_HEAP_ALIGN(size) + sizeof(FWHeapBlock);

    for (prev = &a->freeList, b = a->freeList; b != NULL;
         prev = &b->next, b = b->next) {
        if (b->size < size)
            continue;

        if (b->size - size >= FW_HEAP_MIN_SPLIT) {
            /* Split: the end of the block becomes the allocation. */
            b->size -= size;
            b = (FWHeapBlock *)((u8 *)b + b->size);
            b->size = size;
        } else {
            *prev = b->next;        /* whole block consumed */
        }
        b->next = NULL;
        OS_RestoreInterrupts(state);
        return (u8 *)b + sizeof(FWHeapBlock);
    }

    OS_RestoreInterrupts(state);
    return NULL;
}

void OS_FreeToHeap(OSArenaId id, int heap, void *ptr)
{
    OSIntrMode   state;
    FWArena     *a = &sArenas[id];
    FWHeapBlock *blk, *b, **prev;

    (void)heap;
    if (ptr == NULL)
        return;

    state = OS_DisableInterrupts();
    blk = (FWHeapBlock *)((u8 *)ptr - sizeof(FWHeapBlock));

    /* Address-sorted insertion + coalescing with the neighbours. */
    for (prev = &a->freeList, b = a->freeList;
         b != NULL && b < blk; prev = &b->next, b = b->next)
        ;

    if (b != NULL && (u8 *)blk + blk->size == (u8 *)b) {
        blk->size += b->size;       /* merge with the next one */
        blk->next  = b->next;
    } else {
        blk->next = b;
    }

    if (prev != &a->freeList) {
        FWHeapBlock *before = (FWHeapBlock *)((u8 *)prev - offsetof(FWHeapBlock, next));
        if ((u8 *)before + before->size == (u8 *)blk) {
            before->size += blk->size;      /* merge with the previous one */
            before->next  = blk->next;
            OS_RestoreInterrupts(state);
            return;
        }
    }
    *prev = blk;
    OS_RestoreInterrupts(state);
}
