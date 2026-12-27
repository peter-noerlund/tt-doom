    .section .vectors, "ax", @progbits
    .globl _init
    .type _init, @function
    .org 0
_init:
    j _start

    .org 8
    .globl _interrupt_vector
    .type _interrupt_vector, @function
_interrupt_vector:
    j _interrupt_handler 


