/*
 * pxi.c  --  ARM7<->ARM9 IPC FIFO (clean-room reimplementation).
 *
 * Behaviour reference: kameware/docs/spec/05_pxi_shared_memory.md section 2 (and the
 * runtime notes of section 13) + GBATEK "IPC/FIFO".
 *  - 32-bit FIFO word = tag (bits 0-4) | err (bit 5) | data (bits 6-31);
 *  - table of 32 receive callbacks indexed by tag; registering a callback
 *    sets bit `tag` of the ARM7 "callback ready" mask at 0x027FFF8C, which
 *    the ARM9 busy-waits on before using a service (PM, TP, RTC, sound);
 *  - a word arriving on a tag with no callback and err = 0 is sent back
 *    unchanged with err = 1 (tells the ARM9 "no service");
 *  - the FIFO error flag is checked and acknowledged before each send and
 *    before each read;
 *  - init: clear table + mask, receive IRQ, 0xC408 to the FIFO control,
 *    then the IPCSYNC count-down handshake 8 -> 0 (ARM7 leads).
 *
 * Registers (GBATEK): IPCSYNC 0x04000180, IPCFIFOCNT 0x04000184,
 * IPCFIFOSEND 0x04000188, IPCFIFORECV 0x04100000.
 */

#include "fw_os.h"

#define FW_REG_IPCSYNC      (*(vu16 *)0x04000180)
#define FW_REG_IPCFIFOCNT   (*(vu16 *)0x04000184)
#define FW_REG_IPCFIFOSEND  (*(vu32 *)0x04000188)
#define FW_REG_IPCFIFORECV  (*(vu32 *)0x04100000)

#define FW_FIFO_SEND_FULL   0x0002
#define FW_FIFO_SEND_CLEAR  0x0008
#define FW_FIFO_RECV_EMPTY  0x0100
#define FW_FIFO_RECV_IRQ    0x0400
#define FW_FIFO_ERROR       0x4000      /* read: error; write 1: acknowledge */
#define FW_FIFO_ENABLE      0x8000

#define FW_PXI_TAG_MAX      32
#define FW_PXI_TAG(w)       ((w) & 0x1F)
#define FW_PXI_ERR(w)       (((w) >> 5) & 1)
#define FW_PXI_DATA(w)      ((w) >> 6)

/* IPCSYNC handshake: own output in bits 8-11, the ARM9 output in bits 0-3. */
#define FW_IPCSYNC_OUT_SHIFT        8
#define FW_IPCSYNC_IN_MASK          0x000F
#define FW_HANDSHAKE_FIRST_STEP     8
#define FW_HANDSHAKE_STEP_CYCLES    1000    /* ~1000 CPU cycles per step */

static PXIFifoCallback sRecvCallback[FW_PXI_TAG_MAX];
static BOOL            sPxiInited;

/* Acknowledges a pending FIFO error. Returns TRUE if one was pending. */
static BOOL PXIi_AcknowledgeFifoError(void)
{
    if ((FW_REG_IPCFIFOCNT & FW_FIFO_ERROR) == 0)
        return FALSE;
    FW_REG_IPCFIFOCNT |= FW_FIFO_ENABLE | FW_FIFO_ERROR;
    return TRUE;
}

/* ======================================================================== */
/* PXI_SendWordByFifo  --  Original: PXI_SendWordByFifo @ 0x03801F30         */
/* Returns PXI_FIFO_SUCCESS (0), PXI_FIFO_FAIL_SEND_ERR (-1) when the error  */
/* flag was set (it is acknowledged, nothing is sent) or                     */
/* PXI_FIFO_FAIL_SEND_FULL (-2) when the send FIFO is full. Never retries.   */
/* ======================================================================== */

int PXI_SendWordByFifo(u32 tag, u32 data, BOOL err)
{
    OSIntrMode state;

    if (PXIi_AcknowledgeFifoError())
        return PXI_FIFO_FAIL_SEND_ERR;

    state = OS_DisableInterrupts();
    if (FW_REG_IPCFIFOCNT & FW_FIFO_SEND_FULL) {
        OS_RestoreInterrupts(state);
        return PXI_FIFO_FAIL_SEND_FULL;
    }
    FW_REG_IPCFIFOSEND = (tag & 0x1F) | ((err & 1u) << 5) | (data << 6);
    OS_RestoreInterrupts(state);
    return PXI_FIFO_SUCCESS;
}

/* ======================================================================== */
/* PXIi_HandlerRecvFifoNotEmpty  --  Original @ 0x03801E58                   */
/* Drains the receive FIFO and dispatches by tag, in interrupt context.      */
/* (No IRQ check flag is raised: nothing waits on the FIFO interrupt.)       */
/* ======================================================================== */

static void PXIi_HandlerRecvFifoNotEmpty(void)
{
    for (;;) {
        OSIntrMode state;
        u32 word;
        u32 tag;

        if (PXIi_AcknowledgeFifoError())
            continue;
        if (FW_REG_IPCFIFOCNT & FW_FIFO_RECV_EMPTY)
            return;

        state = OS_DisableInterrupts();
        word = FW_REG_IPCFIFORECV;
        OS_RestoreInterrupts(state);

        tag = FW_PXI_TAG(word);
        if (tag == 0)
            continue;                           /* extended format: unused */

        if (sRecvCallback[tag] != NULL) {
            sRecvCallback[tag](tag, FW_PXI_DATA(word), FW_PXI_ERR(word));
        } else if (!FW_PXI_ERR(word)) {
            /* No service on this tag: echo the word with err = 1. */
            PXI_SendWordByFifo(tag, FW_PXI_DATA(word), TRUE);
        }
        /* No callback and err = 1: dropped (prevents ping-pong). */
    }
}

/* ======================================================================== */
/* PXI_SetFifoRecvCallback  --  Original @ 0x03801FB8                        */
/* ======================================================================== */

void PXI_SetFifoRecvCallback(u32 tag, void *callback)
{
    OSIntrMode state = OS_DisableInterrupts();
    u32 tagBit = 1u << (tag & 0x1F);

    sRecvCallback[tag & 0x1F] = (PXIFifoCallback)callback;
    if (callback == NULL)
        PXI_ARM7_CALLBACK_READY_MASK &= ~tagBit;
    else
        PXI_ARM7_CALLBACK_READY_MASK |= tagBit;
    OS_RestoreInterrupts(state);
}

/* ======================================================================== */
/* PXI_Init  --  Original: PXI_InitFifo @ 0x03802008                         */
/* ======================================================================== */

void PXI_Init(void)
{
    OSIntrMode state = OS_DisableInterrupts();

    if (!sPxiInited) {
        int tag;
        int step;

        sPxiInited = TRUE;
        for (tag = 0; tag < FW_PXI_TAG_MAX; tag++)
            sRecvCallback[tag] = NULL;
        PXI_ARM7_CALLBACK_READY_MASK = 0;

        OS_SetIrqFunction(OS_IE_FIFO_RECV, PXIi_HandlerRecvFifoNotEmpty);
        OS_EnableIrqMask(OS_IE_FIFO_RECV);
        FW_REG_IPCFIFOCNT = FW_FIFO_ENABLE | FW_FIFO_ERROR |
                            FW_FIFO_RECV_IRQ | FW_FIFO_SEND_CLEAR;   /* 0xC408 */

        /* IPCSYNC count-down: publish n = 8..0 and wait for the ARM9 to
         * mirror it; on a mismatch restart from n = 7. */
        for (step = FW_HANDSHAKE_FIRST_STEP; step >= 0; step--) {
            FW_REG_IPCSYNC = (u16)(step << FW_IPCSYNC_OUT_SHIFT);
            OS_SpinWait(FW_HANDSHAKE_STEP_CYCLES);
            if ((FW_REG_IPCSYNC & FW_IPCSYNC_IN_MASK) != (u16)step)
                step = FW_HANDSHAKE_FIRST_STEP;  /* loop decrement -> 7 */
        }
    }
    OS_RestoreInterrupts(state);
}
