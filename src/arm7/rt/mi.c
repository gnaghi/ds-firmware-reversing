/*
 * mi.c  --  Memory/DMA helpers (clean-room reimplementation).
 *
 * MIi_CpuClear16/32 : CPU fill (the firmware uses them to clear state
 * areas). MIi_StopDmaChannel : clean stop of a DMA channel
 * (GBATEK sequence: clear the enable bit, then clear the registers).
 */

#include "fw_os.h"

#define FW_REG_DMA_BASE  0x040000B0     /* DMA0SAD ; 12 bytes per channel */

typedef struct {
    vu32 sad;
    vu32 dad;
    vu32 cnt;
} FWDmaChannel;

#define FW_DMA(n)        (((volatile FWDmaChannel *)FW_REG_DMA_BASE) + (n))
#define FW_DMA_ENABLE    (1u << 31)

void MIi_CpuClear16(u16 value, void *dest, u32 size)
{
    u16 *p   = (u16 *)dest;
    u16 *end = (u16 *)((u8 *)dest + size);

    while (p < end)
        *p++ = value;
}

void MIi_CpuClear32(u32 value, void *dest, u32 size)
{
    u32 *p   = (u32 *)dest;
    u32 *end = (u32 *)((u8 *)dest + size);

    while (p < end)
        *p++ = value;
}

void MIi_StopDmaChannel(u32 dmaNo)
{
    volatile FWDmaChannel *ch = FW_DMA(dmaNo);

    ch->cnt &= ~FW_DMA_ENABLE;
    /* Stop latency: re-read until the bit drops (GBATEK). */
    while (ch->cnt & FW_DMA_ENABLE)
        ;
    ch->sad = 0;
    ch->dad = 0;
    ch->cnt = 0;
}
