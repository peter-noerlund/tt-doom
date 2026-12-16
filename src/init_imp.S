    .section .vectors, "ax", @progbits
    .globl _init
    .type _init, @function
    .align 2

_init:
    j _start

    .org 8
    .globl _interrupt_vector
    .type _interrupt_vector, @function
_interrupt_vector:
    j _interrupt_handler 


