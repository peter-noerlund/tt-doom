    .section .text
    
#define CSR_MSTATUS 0x300
#define CSR_MIE 0x304
#define CSR_MTVEC 0x305

#define MSTATUS_MIE 0x8

#define MIE_TIMER 0x80

#define TIMER_VALUE (TT_FREQUENCY * 1000000 / 140)

#define X1_BACKUP   -1024
#define X2_BACKUP   -1020
#define X5_BACKUP   -1016
#define X6_BACKUP   -1012
#define X7_BACKUP   -1008
#define X8_BACKUP   -1004
#define X9_BACKUP   -1000
#define X10_BACKUP  -996
#define X11_BACKUP  -992
#define X12_BACKUP  -988
#define X13_BACKUP  -984
#define X14_BACKUP  -980
#define X15_BACKUP  -976
#define TICS	    -972
#define AUDIO_PTR   -968
#define AUDIO_END   -964
#define AUDIO_TBL   -960

    .globl _interrupt_handler
    .type _interrupt_handler, @function
_interrupt_handler:
    # Save state
    sw x1, X1_BACKUP(gp)
    sw x2, X2_BACKUP(gp)

    # Increment tics
    lw x1, TICS(gp)
    addi x1, x1, 1
    sw x1, TICS(gp)

    # Rearm timer
    lui x1, 0x02000
    li x2, TIMER_VALUE
    sw x2, 0(x1)

#ifdef TT_ENABLE_SOUND

    # Get audio pointer
    lw x1, AUDIO_PTR(gp)
    beqz x1, .Lno_audio

    lw x2, AUDIO_END(gp)
    beq x1, x2, .Lstop_audio

    # Load sample and increment
    lbu x2, 0(x1)
    addi x1, x1, 1
    sw x1, AUDIO_PTR(gp)
    lw x1, AUDIO_TBL(gp)
    slli x2, x2, 2
    add x1, x1, x2
    lw x2, 0(x1)
    j .Lwrite_audio

.Lstop_audio:
    # No audio sample
    mv x2, zero
    sw zero, AUDIO_PTR(gp)
    sw zero, AUDIO_END(gp)

.Lwrite_audio:
    # Write to audio device
    lui x1, 0x02000
    sw x2, 8(x1)

.Lno_audio:
#endif

    # Restore state
    lw x2, X2_BACKUP(gp)
    lw x1, X1_BACKUP(gp)
    mret

###############################################################################

    .globl I_InitTimer
    .type I_InitTimer, @function
I_InitTimer:
    sw zero, AUDIO_PTR(gp)
    sw zero, AUDIO_END(gp)
    lui t0, %hi(g_audio_table)
    addi t0, t0, %lo(g_audio_table)
    sw t0, AUDIO_TBL(gp)

    li t0, MIE_TIMER
    csrs CSR_MIE, t0
    csrsi CSR_MSTATUS, MSTATUS_MIE
    lui t0, 0x02000
    li t1, TIMER_VALUE
    sw t1, 0(t0)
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
    beqz a0, .Lsleep_end
    lw t0, TICS(gp)
    srli t0, t0, 2

.Lsleep_loop:
    lw t1, TICS(gp)
    srli t1, t1, 2
    beq t0, t1, .Lsleep_loop
    addi a0, a0, -1
    bnez a0, .Lsleep_loop

.Lsleep_end:
    ret

###############################################################################

    .globl I_WaitVBL
    .type I_WaitVBL, @function
I_WaitVBL:
    ret

###############################################################################

    .globl imp_play_audio
    .type imp_play_audio, @function
imp_play_audio:
    sw a0, AUDIO_PTR(gp)
    sw a1, AUDIO_END(gp)
    ret

###############################################################################

    .globl imp_stop_audio
    .type imp_stop_audio, @function
imp_stop_audio:
    lw t0, AUDIO_END(gp)
    sw t0, AUDIO_PTR(gp)
    ret

###############################################################################

    .globl imp_playing
    .type imp_playing, @function
imp_playing:
    li a0, 0
    lw t0, AUDIO_PTR(gp)
    lw t1, AUDIO_END(gp)
    beq t0, t1, 1f
    addi a0, a0, 1
1:
    ret


