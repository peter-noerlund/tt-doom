    .section .text

#include "macros.S"

    .globl FixedMul
    .type FixedMul, @function
FixedMul:
    // t0 = a * bh
    srli t0, a1, 16
    mul16 t0, a0, t0

    // t0 += ah * bl
    srai t1, a0, 16
    mul16 t1, t1, a1
    add t0, t0, t1

    slli t1, a0, 16
    srai t2, a1, 31
    and t2, t2, t1
    sub t0, t0, t2

    srli t1, t1, 16
    mul16 t1, t1, a1
    srli t1, t1, 16
    add a0, t0, t1
    ret
