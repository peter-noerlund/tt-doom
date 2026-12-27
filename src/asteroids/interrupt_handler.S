    .section .text

#define VIDEO_PTR       -1024
#define CUR_VIDEO_PTR   -1020
#define X1_BACKUP       -1016
#define X5_BACKUP       -1012
#define X6_BACKUP       -1008
#define X7_BACKUP       -1004
#define X8_BACKUP       -1000

.macro lw4 dst, src
    .insn i 0x3, 0x7, \dst, \src
.endm

.macro sw4 src dst
    .insn s 0x23, 0x7, \src, \dst
.endm

    .globl interrupt_handler
    .type interrupt_handler, @function
interrupt_handler:
    // Save state
    sw x1, X1_BACKUP(gp)
    sw4 x5, X5_BACKUP(gp)

    // Clear interrupt pin
    lbu x5, 0x241(tp)

    // Copy data to VGA
    lw x1, CUR_VIDEO_PTR(tp)
    lw4 x5, 0(x1)
    sw4 x5, 0x240(tp)
    lw4 x5, 16(x1)
    sw4 x5, 0x250(tp)
    lw4 x5, 32(x1)
    sw4 x5, 0x260(tp)
    lw4 x5, 48(x1)
    sw4 x5, 0x270(tp)

    // Get current line number
    lhu x1, 0x242(tp)
    li x5, 0x0F2F
    bge x1, x5, .Lreset_pointer

    // Advance pointer
    addi x1, x1, 64

.Lfinish:
    // Store new pointer
    sw x1, CUR_VIDEO_PTR(tp)

    // Restore state
    lw4 x5, X5_BACKUP(gp)
    lw x1, X1_BACKUP(gp)
    mret

.Lreset_pointer:
    lw x1, VIDEO_PTR(tp)
    j .Lfinish


