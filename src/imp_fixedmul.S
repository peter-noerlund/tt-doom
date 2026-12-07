    .section .text
    .globl FixedMul

FixedMul:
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

.Lloop:
    # Check multiplier bit
    andi t2, a2, 1
    beqz t2, .Lno_add

    # Add multiplicand to product
    add t0, t0, a3  # lo += lo
    bgeu t0, a3, .Lno_carry
    addi t1, t1, 1  # hi += carry
.Lno_carry:
    add t1, t1, a4  # hi += hi
.Lno_add:

    # Shift multiplier
    srli a2, a2, 1
    beqz a2, .Lsign

    # Shift multiplicand
    slli a4, a4, 1
    srli t2, a3, 31
    or a4, a4, t2
    slli a3, a3, 1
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
    ret

