    .section .text

#include "scratch.S"
#include "synth.h"

    .globl I_InitSound
    .type I_InitSound, @function
I_InitSound:
    lla t0, g_audio_table
    sw t0, AUDIO_TBL(gp)

    li t0, 8
    sw t0, 0x50(tp)

    li t0, SYNTH_ADDR
    li t1, 8
    sb t1, REG_SLOPE_R(t0)
    sb t1, REG_SLOPE_F(t0)

    ret

###############################################################################

    .globl I_ShutdownSound
    .type I_ShutdownSound, @function
I_ShutdownSound:
    sw zero, AUDIO_PTR(gp)
    sw zero, AUDIO_END(gp)
    sw zero, 0x50(tp)

    li t0, SYNTH_ADDR
    sb zero, REG_SLOPE_R(t0)
    sb zero, REG_SLOPE_F(t0)
    
    ret

###############################################################################

    .globl I_SoundIsPlaying
    .type I_SoundIsPlaying, @function
I_SoundIsPlaying:
    lw t0, AUDIO_PTR(gp)
    lw t1, AUDIO_END(gp)
    sub t0, t0, t1
    snez a0, t0
    ret

###############################################################################

    .globl I_StopSound
    .type I_StopSound, @function
I_StopSound:
    sw zero, AUDIO_PTR(gp)
    sw zero, AUDIO_END(gp)
    ret

###############################################################################

    .globl asteroids_start_sound
    .type asteroids_start_sound, @function
asteroids_start_sound:
    sw a0, AUDIO_PTR(gp)
    sw a1, AUDIO_END(gp)
    ret

