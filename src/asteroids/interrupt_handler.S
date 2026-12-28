    .section .text

#include "macros.S"
#include "scratch.S"

    .globl interrupt_handler
    .type interrupt_handler, @function
interrupt_handler:
    // Save state
    sw x1, X1_BACKUP(gp)
    sw4 x5, X5_BACKUP(gp)

    csrr x1, mcause
    li x5, 0x80000007
    beq x1, x5, timer_interrupt_handler
    j video_interrupt_handler

