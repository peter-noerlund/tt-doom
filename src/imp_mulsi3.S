    .section .text
    .globl __mulsi3
    .type __mulsi3, @function

__mulsi3:
    # Sign bit
    xor a4, a0, a1

    # Absolute values
    srai t0, a0, 31
    xor a0, a0, t0
    sub a2, a0, t0
    srai t0, a1, 31
    xor a1, a1, t0
    sub a1, a1, t0

    # Swap for optimization
    bgeu a1, a2, .Lno_swap
    mv t0, a2
    mv a2, a1
    mv a1, t0
.Lno_swap:

    # Setup
    li a0, 0

    # Loop
.Lloop:
    andi a3, a2, 1
    beqz a3, .Lno_add
    add a0, a0, a1
.Lno_add:

    srli a2, a2, 1
    slli a1, a1, 1
    bnez a2, .Lloop

    # Restore sign
    bgez a4, .Lno_sign
    not a0, a0
    addi a0, a0, 1
.Lno_sign:

    ret
