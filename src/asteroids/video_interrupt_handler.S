    .section .text

#include "macros.S"
#include "scratch.S"

    .globl video_interrupt_handler
    .type video_interrupt_handler, @function
video_interrupt_handler:
    // Clear interrupt pin
    lbu x5, 0x241(tp)

    // Copy data to VGA
    lw x1, CUR_VIDEO_PTR(gp)
    lw4 x5, 0(x1)
    sw4 x5, 0x240(tp)
    lw4 x5, 16(x1)
    sw4 x5, 0x250(tp)
    lw4 x5, 32(x1)
    sw4 x5, 0x260(tp)
    lw4 x5, 48(x1)
    sw4 x5, 0x270(tp)

    // Get current line number
    lhu x5, 0x242(tp)
    li x6, 0x0F2F
    bgeu x5, x6, 1f

    // Advance pointer
    addi x1, x1, 64

0:
    // Store new pointer
    sw x1, CUR_VIDEO_PTR(gp)

    // Restore state
    lw4 x5, X5_BACKUP(gp)
    lw x1, X1_BACKUP(gp)
    mret

1:
    lw x1, VIDEO_PTR(gp)
    j 0b

    .globl asteroids_init_video
    .type asteroids_init_video, @function
asteroids_init_video:
    sw zero, VIDEO_PTR(gp)
    sw zero, CUR_VIDEO_PTR(gp)

    // Set up palette
    li t0, 0x15
    sb t0, 0x245(tp)
    li t0, 0x2A
    sb t0, 0x246(tp)
    li t0, 0x3F
    sb t0, 0x247(tp)

    // Set uo_out[7:0] to peripherals
    li t0, 0xFF
    sw t0, 0x0C(tp)

    // Set uo_out[7:0] to vga_gfx
    li t0, 9
    sw4n t0, 0x60(tp)
    sw4n t0, 0x70(tp)

    // Set up interval (Interrupt with x = 1024 and (y & 0x0C) == 0, so every 4th line
    li t0, 0x0C
    sb t0, 0x241(tp)

    // Enable interrupt
    li t0, 0x2000000
    csrs mie, t0

    ret

    .globl asteroids_deinit_video
    .type asteroids_deinit_video, @function
asteroids_deinit_video:
    li t0, 0x2000000
    csrc mie, t0

    ret


    .globl asteroids_set_video_buffer
    .type asteroids_set_video_buffer, @function
asteroids_set_video_buffer:
    sw a0, VIDEO_PTR(gp)
    ret

