    .section .text

    .globl imp_print
    .type imp_print, @function

imp_print:
    mv a1, a0
    li a0, 1
    ecall
