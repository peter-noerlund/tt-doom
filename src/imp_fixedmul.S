    .section .text
    .globl FixedMul

.macro .shift_mcand, count
    slli a4, a4, \count
    srli t2, a3, 32 - \count
    or a4, a4, t2
    slli a3, a3, \count
.endm

.macro .add_mcand
    add t0, t0, a3
    bgeu t0, a3, 1f
    addi t1, t1, 1
1:  add t1, t1, a4
.endm

.macro .add_and_shift_mcand, count
    .add_mcand
    .shift_mcand \count
.endm

FixedMul:
    sw s0, -4(sp)

    # Sign bit
    xor a5, a0, a1

    # Absolute values
    srai t0, a0, 31
    xor a0, a0, t0
    sub a0, a0, t0
    srai t0, a1, 31
    xor a1, a1, t0
    sub a1, a1, t0

    # Swap for optimization
    bgeu a0, a1, .Lno_swap
    mv t0, a0
    mv a0, a1
    mv a1, t0
.Lno_swap:

    # Setup
    mv a2, a1
    mv a3, a0
    li a4, 0
    li t0, 0
    li t1, 0

    lui s0, %hi(.Ltable)
    addi s0, s0, %lo(.Ltable)

.Lloop:
    # Check multiplier bit
    andi t2, a2, 0xF
    srli a2, a2, 4
    slli t2, t2, 2
    add t2, t2, s0
    lw t2, 0(t2)
    jr 0(t2)

.Lmask0:    # 0000
    beqz a2, .Lsign
    .shift_mcand 4
    j .Lloop

.Lmask1:    # 0001
    .add_and_shift_mcand 4
    j .Lloop

.Lmask2:    # 0010
    .shift_mcand 1
    .add_and_shift_mcand 3
    j .Lloop

.Lmask3:    # 0011
    .add_and_shift_mcand 1
    .add_and_shift_mcand 3
    j .Lloop

.Lmask4:    # 0100
    .shift_mcand 2
    .add_and_shift_mcand 2
    j .Lloop

.Lmask5:    # 0101
    .add_and_shift_mcand 2
    .add_and_shift_mcand 2
    j .Lloop

.Lmask6:    # 0110
    .shift_mcand 1
    .add_and_shift_mcand 1
    .add_and_shift_mcand 2
    j .Lloop

.Lmask7:    # 0111
    .add_and_shift_mcand 1
    .add_and_shift_mcand 1
    .add_and_shift_mcand 2
    j .Lloop

.Lmask8:    # 1000
    .shift_mcand 3
    .add_and_shift_mcand 1
    j .Lloop

.Lmask9:    # 1001
    .add_and_shift_mcand 3
    .add_and_shift_mcand 1
    j .Lloop

.LmaskA:    # 1010
    .shift_mcand 1
    .add_and_shift_mcand 2
    .add_and_shift_mcand 1
    j .Lloop

.LmaskB:    #1011
    .add_and_shift_mcand 1
    .add_and_shift_mcand 2
    .add_and_shift_mcand 1
    j .Lloop

.LmaskC:    #1100
    .shift_mcand 2
    .add_and_shift_mcand 1
    .add_and_shift_mcand 1
    j .Lloop

.LmaskD:    #1101
    .add_and_shift_mcand 2
    .add_and_shift_mcand 1
    .add_and_shift_mcand 1
    j .Lloop

.LmaskE:    #1110
    .shift_mcand 1
    .add_and_shift_mcand 1
    .add_and_shift_mcand 1
    .add_and_shift_mcand 1
    j .Lloop

.LmaskF:    #1111
    .add_and_shift_mcand 1
    .add_and_shift_mcand 1
    .add_and_shift_mcand 1
    .add_and_shift_mcand 1
    j .Lloop

.Lsign:
    bgez a5, .Lno_sign
    not t0, t0
    not t1, t1
    addi t0, t0, 1
    bnez t0, .Lno_sign
    addi t1, t1, 1
.Lno_sign:

    # Shift FRACBITS
    srli a0, t0, 16
    slli a1, t1, 16
    or a0, a1, a0

    lw s0, -4(sp)
    ret

.Ltable:
    .word   .Lmask0
    .word   .Lmask1
    .word   .Lmask2
    .word   .Lmask3
    .word   .Lmask4
    .word   .Lmask5
    .word   .Lmask6
    .word   .Lmask7
    .word   .Lmask8
    .word   .Lmask9
    .word   .LmaskA
    .word   .LmaskB
    .word   .LmaskC
    .word   .LmaskD
    .word   .LmaskE
    .word   .LmaskF
