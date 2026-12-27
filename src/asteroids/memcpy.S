    .section .text

#include "macros.S"

    .globl memcpy
    .type memcpy, @function
memcpy:
    mv t0, a0
    mv t1, a2
    
    // t0 = ptr
    // t1 = remaining bytes
    // t2 = chunk size
    // a0 = res
    // a1 = src
    // a2-5 = buffer

    li t2, 16
    bltu t1, t2, .Lloop_16_done

.Lloop_16:
    lw4 a2, 0(a1)
    sw4 a2, 0(t0)
    add a1, a1, t2
    add t0, t0, t2
    sub t1, t1, t2
    bgeu t1, t2, .Lloop_16

.Lloop_16_done:
    li t2, 4
    bltu t1, t2, .Lloop_4_done

.Lloop_4:
    lw a2, 0(a1)
    sw a2, 0(t0)
    add a1, a1, t2
    add t0, t0, t2
    sub t1, t1, t2
    bgeu t1, t2, .Lloop_4

.Lloop_4_done:
    beqz t1, .Ldone

.Lloop_1:
    lbu a2, 0(a1)
    sb a2, 0(t0)
    addi a1, a1, 1
    addi t0, t0, 1
    addi t1, t1, -1
    bnez t1, .Lloop_1

.Ldone:
    ret
