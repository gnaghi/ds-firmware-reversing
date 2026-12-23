/* nioufw-include: NITRO SDK v2.0RC3/include */
/*---------------------------------------------------------------------------*
  Project:  nioufw - DS firmware, ARM9 boot (Part 1), matching reconstruction
  File:     boot_decomp_arm.c

  Hand-written ARM decompressor of the firmware parts (Huffman tables then
  LZ-like copies, data words byte-swapped), transcribed with
  tools/match/arm2cw.py: decomp_huffman (decompressor), decomp_huffman_abort (its
  epilogue, also branched to on error), decomp_huffman_get_bits (bit reader), followed
  by the literal pool shared by the three (dcd).

  Original functions: 0x02328720 .. 0x02328B57 (ARM).
  Check:    python tools/match/check.py --part arm9boot src/match/arm9boot/user/boot_decomp_arm.c --asm
 *---------------------------------------------------------------------------*/

#include <nitro/code32.h>
#include <nitro.h>

void            decomp_huffman(void);
void            decomp_huffman_abort(void);
void            decomp_huffman_get_bits(void);

asm void decomp_huffman(void)
{
        stmdb sp!, {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr}
        sub sp, sp, #4
        ldr r4, [r1, #4]
        eor r5, r4, r4, ror #16
        bic r5, r5, #16711680
        mov r4, r4, ror #8
        eor r4, r4, r5, lsr #8
        bic r4, r4, #0xff000000
        str r4, [sp]
        add r5, r0, r4
        ldr r6, [pc, #1000]
        cmp r5, r6
        bls @8760
        mov r0, #0
        add sp, sp, #4
        bl decomp_huffman_abort
@8760:  ldr r5, [r1, #8]
        eor r6, r5, r5, ror #16
        bic r6, r6, #16711680
        mov r5, r5, ror #8
        eor r5, r5, r6, lsr #8
        ldr r2, [pc, #960]
        add r3, r1, #12
        str r3, [r2, #16]
        add r3, r1, r5
        str r3, [r2, #20]
        mov r3, #0
        str r3, [r2]
        str r3, [r2, #4]
        mov r3, #512
        str r3, [r2, #8]
        mov r3, #2048
        str r3, [r2, #12]
        ldr r11, [pc, #912]
        mov r12, #32
        bl decomp_huffman_get_bits
        ldr r11, [pc, #904]
        mov r12, #32
        bl decomp_huffman_get_bits
        ldr r11, [pc, #888]
        ldr r2, [pc, #892]
        mov r1, r2
        ldr r5, [r11, #8]
        mov r6, r5
@87d0:  ldr r8, [r11]
        ldr r9, [r11, #16]
        ldr r10, [r11, #24]
        mov r7, r10, lsr #31
        cmp r8, #31
        bne @8808
        ldr r3, [r9], #4
        eor r10, r3, r3, ror #16
        bic r10, r10, #16711680
        mov r3, r3, ror #8
        eor r3, r3, r10, lsr #8
        str r9, [r11, #16]
        mov r8, #0
        b @8810
@8808:  mov r3, r10, lsl #1
        add r8, r8, #1
@8810:  str r3, [r11, #24]
        str r8, [r11]
        cmp r7, #0
        beq @883c
        orr r8, r5, #32768
        orr r9, r5, #16384
        strh r8, [r2], #2
        strh r9, [r2], #2
        add r5, r5, #1
        add r6, r6, #1
        b @87d0
@883c:  mov r12, #9
        bl decomp_huffman_get_bits
        mov r10, #16384
        ldr r12, [pc, #760]
        ldr r3, [pc, #760]
        sub r10, r10, #1
@8854:  ldrh r8, [r2, #0xfffffffe]!
        and r9, r8, r10
        mov lr, r9, lsl #1
        tst r8, #32768
        beq @887c
        strh r7, [r3, lr]
        mov r7, r9
        cmp r2, r1
        bne @8854
        b @8888
@887c:  strh r7, [r12, lr]
        mov r5, r6
        b @87d0
@8888:  str r7, [r11, #32]
        ldr r11, [pc, #684]
        ldr r2, [pc, #684]
        mov r1, r2
        ldr r5, [r11, #8]
        mov r6, r5
@88a0:  ldr r8, [r11]
        ldr r9, [r11, #16]
        ldr r10, [r11, #24]
        mov r7, r10, lsr #31
        cmp r8, #31
        bne @88d8
        ldr r3, [r9], #4
        eor r10, r3, r3, ror #16
        bic r10, r10, #16711680
        mov r3, r3, ror #8
        eor r3, r3, r10, lsr #8
        str r9, [r11, #16]
        mov r8, #0
        b @88e0
@88d8:  mov r3, r10, lsl #1
        add r8, r8, #1
@88e0:  str r3, [r11, #24]
        str r8, [r11]
        cmp r7, #0
        beq @890c
        orr r8, r5, #32768
        orr r9, r5, #16384
        strh r8, [r2], #2
        strh r9, [r2], #2
        add r5, r5, #1
        add r6, r6, #1
        b @88a0
@890c:  mov r12, #11
        bl decomp_huffman_get_bits
        mov r10, #16384
        ldr r12, [pc, #560]
        ldr r3, [pc, #560]
        sub r10, r10, #1
@8924:  ldrh r8, [r2, #0xfffffffe]!
        and r9, r8, r10
        mov lr, r9, lsl #1
        tst r8, #32768
        beq @894c
        strh r7, [r3, lr]
        mov r7, r9
        cmp r2, r1
        bne @8924
        b @8958
@894c:  strh r7, [r12, lr]
        mov r5, r6
        b @88a0
@8958:  str r7, [r11, #32]
@895c:  cmp r4, #0
        beq @8a84
        ldr r11, [pc, #464]
        ldr r1, [pc, #472]
        ldr r2, [pc, #472]
        ldr r5, [r11, #32]
        ldr r8, [r11]
        ldr r9, [r11, #16]
        ldr r10, [r11, #24]
@8980:  cmp r5, #512
        bcc @89cc
        mov r7, r10, lsr #31
        cmp r8, #31
        bne @89b0
        ldr r10, [r9], #4
        eor r3, r10, r10, ror #16
        bic r3, r3, #16711680
        mov r10, r10, ror #8
        eor r10, r10, r3, lsr #8
        mov r8, #0
        b @89b8
@89b0:  mov r10, r10, lsl #1
        add r8, r8, #1
@89b8:  mov r3, r5, lsl #1
        cmp r7, #0
        ldreqh r5, [r1, r3]
        ldrneh r5, [r2, r3]
        b @8980
@89cc:  str r8, [r11]
        str r9, [r11, #16]
        str r10, [r11, #24]
        cmp r5, #256
        bcs @89ec
        strb r5, [r0], #1
        sub r4, r4, #1
        b @895c
@89ec:  ldr r11, [pc, #332]
        ldr r1, [pc, #344]
        ldr r2, [pc, #344]
        ldr r6, [r11, #32]
        ldr r8, [r11]
        ldr r9, [r11, #16]
        ldr r10, [r11, #24]
@8a08:  cmp r6, #2048
        bcc @8a54
        mov r7, r10, lsr #31
        cmp r8, #31
        bne @8a38
        ldr r10, [r9], #4
        eor r3, r10, r10, ror #16
        bic r3, r3, #16711680
        mov r10, r10, ror #8
        eor r10, r10, r3, lsr #8
        mov r8, #0
        b @8a40
@8a38:  mov r10, r10, lsl #1
        add r8, r8, #1
@8a40:  mov r3, r6, lsl #1
        cmp r7, #0
        ldreqh r6, [r1, r3]
        ldrneh r6, [r2, r3]
        b @8a08
@8a54:  str r8, [r11]
        str r9, [r11, #16]
        str r10, [r11, #24]
        sub r3, r0, r6
        sub r5, r5, #253
        sub r3, r3, #1
        sub r4, r4, r5
@8a70:  ldrb r11, [r3], #1
        subs r5, r5, #1
        strb r11, [r0], #1
        bne @8a70
        b @895c
@8a84:  ldr r0, [sp], #4
}

asm void decomp_huffman_abort(void)
{
        ldmia sp!, {r4, r5, r6, r7, r8, r9, r10, r11, r12, lr}
        bx lr
}

asm void decomp_huffman_get_bits(void)
{
        ldr r8, [r11]
        ldr r9, [r11, #16]
        ldr r10, [r11, #24]
        mov r7, #32
        sub r7, r7, r12
        mov r7, r10, lsr r7
        add r3, r8, r12
        cmp r3, #32
        beq @8afc
        bcc @8b24
        ldr r3, [r9], #4
        eor r10, r3, r3, ror #16
        bic r10, r10, #16711680
        mov r3, r3, ror #8
        eor r3, r3, r10, lsr #8
        str r9, [r11, #16]
        mov r10, #64
        sub r9, r10, r12
        sub r9, r9, r8
        mov r9, r3, lsr r9
        orr r7, r7, r9
        sub r12, r12, #32
        add r8, r8, r12
        str r8, [r11]
        mov r12, r3, lsl r8
        str r12, [r11, #24]
        bx lr
@8afc:  ldr r3, [r9], #4
        eor r10, r3, r3, ror #16
        bic r10, r10, #16711680
        mov r3, r3, ror #8
        eor r3, r3, r10, lsr #8
        str r9, [r11, #16]
        str r3, [r11, #24]
        mov r3, #0
        str r3, [r11]
        bx lr
@8b24:  mov r3, r10, lsl r12
        str r3, [r11, #24]
        add r10, r8, r12
        str r10, [r11]
        bx lr
        dcd     0x023fe000
        dcd     0x023def20
        dcd     0x023def24
        dcd     0x023def60
        dcd     0x023e0160
        dcd     0x023df160
        dcd     0x023e1160
        dcd     0x023e5160
}

#include <nitro/codereset.h>
