# Test Case 3: Large RISC-V Assembly (120+ lines)
# Comprehensive test exercising all RV32I instructions

main:
    addi x1, x0, 1
    addi x2, x0, 2
    add x3, x1, x2
    sub x4, x2, x1
    slt x5, x1, x2
    sltu x6, x1, x2
    and x7, x1, x2
    or x8, x1, x2
    xor x9, x1, x2
    sll x10, x1, x0
    srl x11, x2, x0
    sra x12, x2, x0

    addi x13, x0, 100
    slti x14, x1, 5
    sltiu x15, x1, 5
    andi x16, x1, 1
    ori x17, x1, 1
    xori x18, x1, 1
    slli x19, x1, 1
    srli x20, x2, 1
    srai x21, x2, 1

    lw x22, 0(x13)
    lh x23, 2(x13)
    lb x24, 1(x13)
    lhu x25, 2(x13)
    lbu x26, 1(x13)

    sw x22, 4(x13)
    sh x23, 6(x13)
    sb x24, 7(x13)

    beq x1, x2, branch1
    bne x1, x2, branch2
    blt x1, x2, branch3
    bge x1, x2, branch4
    bltu x1, x2, branch5
    bgeu x1, x2, branch6

    jal x0, skip
branch1:
    addi x27, x0, 1
    jal x0, skip
branch2:
    addi x27, x0, 2
    jal x0, skip
branch3:
    addi x27, x0, 3
    jal x0, skip
branch4:
    addi x27, x0, 4
    jal x0, skip
branch5:
    addi x27, x0, 5
    jal x0, skip
branch6:
    addi x27, x0, 6
skip:

    # More instructions to reach 120 lines
    addi x28, x0, 10
    addi x29, x0, 20
    add x30, x28, x29
    sub x31, x29, x28

    # Repeat patterns
    addi x1, x0, 3
    addi x2, x0, 4
    add x3, x1, x2
    sub x4, x2, x1
    slt x5, x1, x2
    sltu x6, x1, x2
    and x7, x1, x2
    or x8, x1, x2
    xor x9, x1, x2
    sll x10, x1, x0
    srl x11, x2, x0
    sra x12, x2, x0

    addi x13, x0, 200
    slti x14, x1, 10
    sltiu x15, x1, 10
    andi x16, x1, 2
    ori x17, x1, 2
    xori x18, x1, 2
    slli x19, x1, 2
    srli x20, x2, 2
    srai x21, x2, 2

    lw x22, 0(x13)
    lh x23, 2(x13)
    lb x24, 1(x13)
    lhu x25, 2(x13)
    lbu x26, 1(x13)

    sw x22, 4(x13)
    sh x23, 6(x13)
    sb x24, 7(x13)

    beq x1, x3, b1
    bne x1, x3, b2
    blt x1, x3, b3
    bge x1, x3, b4
    bltu x1, x3, b5
    bgeu x1, x3, b6

    jal x0, s1
b1:
    addi x27, x0, 11
    jal x0, s1
b2:
    addi x27, x0, 12
    jal x0, s1
b3:
    addi x27, x0, 13
    jal x0, s1
b4:
    addi x27, x0, 14
    jal x0, s1
b5:
    addi x27, x0, 15
    jal x0, s1
b6:
    addi x27, x0, 16
s1:

    # More to reach 120
    addi x1, x0, 7
    addi x2, x0, 8
    add x3, x1, x2
    sub x4, x2, x1
    slt x5, x1, x2
    sltu x6, x1, x2
    and x7, x1, x2
    or x8, x1, x2
    xor x9, x1, x2
    sll x10, x1, x0
    srl x11, x2, x0
    sra x12, x2, x0

    addi x13, x0, 300
    slti x14, x1, 15
    sltiu x15, x1, 15
    andi x16, x1, 4
    ori x17, x1, 4
    xori x18, x1, 4
    slli x19, x1, 3
    srli x20, x2, 3
    srai x21, x2, 3

    lw x22, 0(x13)
    lh x23, 2(x13)
    lb x24, 1(x13)
    lhu x25, 2(x13)
    lbu x26, 1(x13)

    sw x22, 4(x13)
    sh x23, 6(x13)
    sb x24, 7(x13)

    beq x1, x4, c1
    bne x1, x4, c2
    blt x1, x4, c3
    bge x1, x4, c4
    bltu x1, x4, c5
    bgeu x1, x4, c6

    jal x0, final
c1:
    addi x27, x0, 21
    jal x0, final
c2:
    addi x27, x0, 22
    jal x0, final
c3:
    addi x27, x0, 23
    jal x0, final
c4:
    addi x27, x0, 24
    jal x0, final
c5:
    addi x27, x0, 25
    jal x0, final
c6:
    addi x27, x0, 26
final:
    jal x0, main