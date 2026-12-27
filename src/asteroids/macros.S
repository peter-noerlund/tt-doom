# LW2 - Load 64 bits into rd and rd+1 from imm(rs1)
.macro lw2 dst, src
    .insn i 0x3, 0x3, \dst, \src
.endm

# LW4 - Load 128 bits into rd, rd+1, rd+2, and rd+3 from imm(rs1)
.macro lw4 dst, src
    .insn i 0x3, 0x7, \dst, \src
.endm

# SW2 - Store 64 bits from rs1 and rs1+1 into imm(rs2)
.macro sw2 src, dst
    .insn s 0x23, 0x3, \src, \dst
.endm

# SW4 - Store 128 bits from rs1 to rs1+3 into imm(rs2)
.macro sw4 src dst
    .insn s 0x23, 0x7, \src, \dst
.endm

# SW4N - Store rs1 into the 128 bits at imm(rs2)
.macro sw4n src, dst
    .insn s 0x23, 0x6, \src, \dst
.endm

# MUL16 - Multiply rs1 with 16-bit operand rs2
.macro mul16 rd, rs1, rs2
    .insn r 0x33, 0, 0x02, \rd, \rs1, \rs2
.endm

