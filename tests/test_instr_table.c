#include <assert.h>
#include <stdio.h>
#include "../src/instr_table.h"

void test_find_instruction() {
    // Test existing instructions
    const Instruction *instr;

    instr = find_instruction("add");
    assert(instr != NULL);
    assert(instr->format == FMT_R);
    assert(instr->opcode == 0x33);
    assert(instr->funct3 == 0x0);
    assert(instr->funct7 == 0x00);

    instr = find_instruction("sub");
    assert(instr != NULL);
    assert(instr->format == FMT_R);
    assert(instr->opcode == 0x33);
    assert(instr->funct3 == 0x0);
    assert(instr->funct7 == 0x20);

    instr = find_instruction("addi");
    assert(instr != NULL);
    assert(instr->format == FMT_I);
    assert(instr->opcode == 0x13);
    assert(instr->funct3 == 0x0);

    instr = find_instruction("lw");
    assert(instr != NULL);
    assert(instr->format == FMT_I);
    assert(instr->opcode == 0x03);
    assert(instr->funct3 == 0x2);

    instr = find_instruction("sw");
    assert(instr != NULL);
    assert(instr->format == FMT_S);
    assert(instr->opcode == 0x23);
    assert(instr->funct3 == 0x2);

    instr = find_instruction("beq");
    assert(instr != NULL);
    assert(instr->format == FMT_B);
    assert(instr->opcode == 0x63);
    assert(instr->funct3 == 0x0);

    instr = find_instruction("lui");
    assert(instr != NULL);
    assert(instr->format == FMT_U);
    assert(instr->opcode == 0x37);

    instr = find_instruction("jal");
    assert(instr != NULL);
    assert(instr->format == FMT_J);
    assert(instr->opcode == 0x6F);

    // Test non-existing instruction
    instr = find_instruction("invalid");
    assert(instr == NULL);

    // Test case sensitivity (assuming case sensitive)
    instr = find_instruction("ADD");
    assert(instr == NULL);

    printf("All instruction table tests passed!\n");
}

int main() {
    test_find_instruction();
    return 0;
}
