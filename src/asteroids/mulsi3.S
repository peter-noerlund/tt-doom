    .section .text

#include "macros.S"

    .globl __mulsi3
    .type __mulsi3, @function
__mulsi3:
    mul16 a2, a0, a1
    srai a1, a1, 16
    mul16 a0, a0, a1
    slli a0, a0, 16
    add a0, a0, a2
    ret
