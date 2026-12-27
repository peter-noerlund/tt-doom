    .section .text

#include "macros.S"

    .globl memset
    .type memset, @function
memset:
    mv t0, a0

    // t0 = ptr
    // t1 = chunk size
    // a0 = res
    // a1 = value
    // a2 = remaining bytes

    slli t1, a1, 8
    or a1, a1, t1
    slli a1, a1, 16
    or a1, a1, t1

    li t1, 16
    bltu a2, t1, .Lloop_16_done

.Lloop_16:
    sw4n a1, 0(t0)
    add t0, t0, t1
    sub a2, a2, t1
    bgeu a2, t1, .Loop_16

.Lloop_16_done:
    li t1, 4
    bltu a2, t1, .Lloop_4_done

.Lloop_4:
    sw a1, 0(t0)
    add t0, t0, t1
    sub a2, a2, t1
    bgeu a2, t1, .Loop_4

.Lloop_4_done:
    beqz a2, .Ldone

.Lloop_1:
    sb a1, 0(t0)
    addi t0, t0, 1
    addi a2, a2, -1
    bnez a2, .Lloop_1

.Ldone:
    ret
