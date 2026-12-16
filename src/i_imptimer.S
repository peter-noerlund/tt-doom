    .section .text
    
#define CSR_MSTATUS 0x300
#define CSR_MIE 0x304
#define CSR_MTVEC 0x305

#define MSTATUS_MIE 0x8

#define MIE_TIMER 0x80

#define TIMER_VALUE (TT_FREQUENCY * 1000000 / 140)

    .globl _interrupt_handler
    .type _interrupt_handler, @function
_interrupt_handler:
    sw t0, -1024(gp)
    sw t1, -1020(gp)

    lui t0, %hi(s_tics)
    lw t1, %lo(s_tics)(t0)
    addi t1, t1, 1
    sw t1, %lo(s_tics)(t0)

# TODO - Audio

    lui t0, 0x02000
    li t1, TIMER_VALUE
    sw t1, 0(t0)

    lw t1, -1020(gp)
    lw t0, -1024(gp)
    mret


    .globl I_InitTimer
    .type I_InitTimer, @function
I_InitTimer:
    li t0, MIE_TIMER
    csrs CSR_MIE, t0
    csrsi CSR_MSTATUS, MSTATUS_MIE
    lui t0, 0x02000
    li t1, TIMER_VALUE
    sw t1, 0(t0)
    ret


    .globl I_GetTime
    .type I_GetTime, @function
I_GetTime:
    lui a0, %hi(s_tics)
    lw a0, %lo(s_tics)(a0)
    srli a0, a0, 2
    ret


    .globl I_Sleep
    .type I_Sleep, @function
I_Sleep:
    beqz a0, 2f
    lui t0, %hi(s_tics)
    lw t1, %lo(s_tics)(t0)
    srli t1, t1, 2

1:
    lw t2, %lo(s_tics)(t0)
    srli t2, t2, 2
    beq t1, t2, 1b
    addi a0, a0, -1
    bnez a0, 1b

2:
    ret


    .globl I_WaitVBL
    .type I_WaitVBL, @function
I_WaitVBL:
    ret


    .section .data
s_tics:
    .word	0

