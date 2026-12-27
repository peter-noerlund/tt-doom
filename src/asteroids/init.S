    .section .vectors, "ax", @progbits

    .globl _init
    .type _init, @function
    .org 0
_init:
    j _start

    .org 4
    .globl _trap_vector
    .type _trap_vector, @function
_trap_vector:
    mret

    .org 8
    .globl _interrupt_vector
    .type _interrupt_vector, @function
_interrupt_vector:
    j interrupt_handler

