    .section .text

#include "macros.S"
#include "scratch.S"
#include "synth.h"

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

#ifdef TT_ENABLE_SOUND

    // Get audio pointers
    lw x5, AUDIO_PTR(gp)
    beqz x5, 2f

    lw x6, AUDIO_END(gp)
    beq x5, x6, 0f

    // Load sample and get period
    lbu x6, 0(x5)
    addi x5, x5, 1
    sw x5, AUDIO_PTR(gp)
    lw x5, AUDIO_TBL(gp)
    slli x6, x6, 1
    add x5, x5, x6
    lhu x5, 0(x5)
    li x6, 63
    j 1f

0:
    // Clear pointers and set period (x6) and amp (x6) to 0
    sw zero, AUDIO_PTR(gp)
    sw zero, AUDIO_END(gp)
    li x5, 0
    li x6, 0

1:
    li x1, SYNTH_ADDR
    sh x5, REG_PERIOD(x1)
    sh x6, REG_AMP(x1)

2:
#endif // TT_ENABLE_SOUND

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
    li t1, 7143
    sw t1, 4(t0)

    li t0, 0x80
    csrs mie, t0

    ret

###############################################################################

    .globl I_GetTime
    .type I_GetTime, @function
I_GetTime:
    lw a0, TICS(gp)
    srli a0, a0, 2
    ret

###############################################################################

    .globl I_Sleep
    .type I_Sleep, @function
I_Sleep:
    beqz a0, 2f
    slli a0, a0, 2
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


