; nioufw: CodeWarrior runtime 64-bit multiply (original 0x03804B54, 32 bytes, ARM), written out by
; hand from the firmware: _ll_mul and _ull_mul are the same code (the low 64 bits of the product do
; not depend on the sign). Two global labels on one body cannot be written in C or inline asm, and an
; LCF alias of a function crashes mwldarm, hence this assembler unit (mwasmarm, relink only).
        .text
        .arm
        .global _ll_mul
        .type   _ll_mul,@function
        .global _ull_mul
        .type   _ull_mul,@function
_ll_mul:
_ull_mul:
        stmfd   sp!, {r4, r5, lr}
        umull   r5, r4, r0, r2
        mla     r4, r0, r3, r4
        mla     r4, r2, r1, r4
        mov     r1, r4
        mov     r0, r5
        ldmfd   sp!, {r4, r5, lr}
        bx      lr
