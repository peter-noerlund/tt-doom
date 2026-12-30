    .section .text

#include "macros.S"
#include "scratch.S"

.macro encode_pixel reg, pixel_no

    // Isolate source pixel
.if \pixel_no % 4 == 3
    srli a4, \reg, 8
.else
.if \pixel_no % 4 > 0
    srli \reg, \reg, 8
.endif
    andi a4, \reg, 0xFF
.endif

    // Get table position
    add a4, a4, t1

    // Load pixel, shift and add to result
.if \pixel_no == 0
    lbu a5, 0(a4)
.else
    lbu a4, 0(a4)
    slli a4, a4, (\pixel_no) * 2
    or a5, a5, a4
.endif

.endm

.macro encode_pixels4 reg, pixel_no
    encode_pixel \reg, \pixel_no
    encode_pixel \reg, \pixel_no + 1
    encode_pixel \reg, \pixel_no + 2
    encode_pixel \reg, \pixel_no + 3
.endm

.macro encode_pixels16 offset
    lw4 a0, (\offset)(t0)

    encode_pixels4 a0, 0
    encode_pixels4 a1, 4
    encode_pixels4 a2, 8
    encode_pixels4 a3, 12

    sw a5, ((\offset) / 4)(t2)
.endm

.macro encode_pixels32 offset
    encode_pixels16 \offset
    encode_pixels16 \offset + 16
.endm

.macro encode_pixels64 offset
    encode_pixels32 \offset
    encode_pixels32 \offset + 32
.endm

.macro encode_pixels128 offset
    encode_pixels64 \offset
    encode_pixels64 \offset + 64
.endm

.macro encode_line offset
    encode_pixels128 \offset
    encode_pixels128 \offset + 128
.endm

.macro encode_lines2 offset
    encode_line \offset
    encode_line \offset + 256
.endm

.macro encode_lines4
    encode_lines2 0
    encode_lines2 512
    addi t0, t0, 1024
    addi t2, t2, 256
.endm

    .globl I_FinishUpdate
    .type I_FinishUpdate, @function
I_FinishUpdate:
    // t0 = source
    // t1 = color table
    // t2 = target
    // s0 = iteration counter
    // s1 = iteration limit
    // a0-3 = source pixels
    // a4 = temp
    // a5 = target pixels

    addi sp, sp, -8
    sw2 s0, 0(sp)

    lla t0, I_VideoBuffer
    lw t0, 0(t0)

    lla t1, g_colors

    lla t2, g_screen_buffer
    lw t2, 0(t2)

    li s0, 0
    li s1, 192 / 4

0:
    encode_lines4
    addi s0, s0, 1
    bne s0, s1, 0b

    lw2 s0, 0(sp)
    addi sp, sp, 8

    lla a0, g_screen_buffer
    lw a0, 0(a0)
    sw a0, VIDEO_PTR(gp)

    ret

