    .section .text

#include "macros.S"
#include "scratch.S"

###############################################################################
    
    .globl timer_interrupt_handler
    .type timer_interrupt_handler, @function
timer_interrupt_handler:
    lw x1, TICS(gp)
    addi x1, x1, 1
    sw x1, TICS(gp)

    // Reset timer
    li x1, 0xFFFFF00
    sw zero, 0(x1)

    lw4 x5, X5_BACKUP(gp)
    lw x1, X1_BACKUP(gp)
    mret

###############################################################################

    .globl I_InitTimer
    .type I_InitTimer, @function
I_InitTimer:
    sw zero, TICS(gp)

    li t0, TT_FREQUENCY
    sw t0, 0x2C(tp)

    li t0, 0xFFFFF00
    sw zero, 0(t0)
    li t1, 28571
    sw t1, 4(t0)

    li t0, 0x80
    csrs mie, t0

    ret

###############################################################################

    .globl I_GetTime
    .type I_GetTime, @function
I_GetTime:
    lw a0, TICS(gp)
    ret

###############################################################################

    .globl I_Sleep
    .type I_Sleep, @function
I_Sleep:
    beqz a0, 2f
0:
    lw t0, TICS(gp)
    
1:
    lw t1, TICS(gp)
    beq t0, t1, 1b
    addi a0, a0, -1
    bnez a0, 0b

2:
    ret

###############################################################################

    .globl I_WaitVBL
    .type I_WaitVBL, @function
I_WaitVBL:
    ret


