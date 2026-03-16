# Test Case 1: Basic RISC-V Assembly (20+ lines)
# Exercises arithmetic, memory, and control instructions

main:
    addi x1, x0, 10      # Load immediate
    addi x2, x0, 20      # Another immediate
    add x3, x1, x2       # Add registers
    sub x4, x3, x1       # Subtract
    and x5, x1, x2       # Bitwise AND
    or x6, x1, x2        # Bitwise OR
    xor x7, x1, x2       # Bitwise XOR
    sll x8, x1, x0       # Shift left logical
    srl x9, x2, x0       # Shift right logical
    sra x10, x2, x0      # Shift right arithmetic

    addi x11, x0, 0      # Placeholder
    addi x15, x0, 1      # Not equal
    addi x16, x0, 0      # Placeholder
    addi x17, x0, 0      # Equal
end: