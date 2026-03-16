# Test Case 2: Medium RISC-V Assembly (50+ lines)
# Exercises more arithmetic, memory, and control instructions

main:
    addi x1, x0, 5
    addi x2, x0, 10
    add x3, x1, x2
    sub x4, x2, x1
    # mul x5, x1, x2       # RV32M
    # div x6, x2, x1
    # rem x7, x2, x1

    slt x8, x1, x2
    sltu x9, x1, x2
    slti x10, x1, 15
    sltiu x11, x1, 15

    and x12, x1, x2
    or x13, x1, x2
    xor x14, x1, x2
    andi x15, x1, 3
    ori x16, x1, 3
    xori x17, x1, 3

    sll x18, x1, x0
    slli x19, x1, 2
    srl x20, x2, x0
    srli x21, x2, 1
    sra x22, x2, x0
    srai x23, x2, 1

    addi x24, x0, 200
    lw x25, 0(x24)
    lh x26, 2(x24)
    lb x27, 1(x24)
    lhu x28, 2(x24)
    lbu x29, 1(x24)

    sw x25, 4(x24)
    sh x26, 6(x24)
    sb x27, 7(x24)

    beq x1, x2, label1
    bne x1, x2, label2
    blt x1, x2, label3
    bge x1, x2, label4
    bltu x1, x2, label5
    bgeu x1, x2, label6

    jal x0, end
label1:
    addi x30, x0, 1
    jal x0, end
label2:
    addi x30, x0, 2
    jal x0, end
label3:
    addi x30, x0, 3
    jal x0, end
label4:
    addi x30, x0, 4
    jal x0, end
label5:
    addi x30, x0, 5
    jal x0, end
label6:
    addi x30, x0, 6
end:
    jal x0, main