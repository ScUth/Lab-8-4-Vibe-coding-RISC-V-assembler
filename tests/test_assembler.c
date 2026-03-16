#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../src/assembler.h"

void test_assemble() {
    AssembledCode result;

    // Test simple R-type
    const char *asm1 = "add x1, x2, x3";
    assert(assemble(asm1, &result) == 0);
    assert(result.count == 1);
    assert(result.instructions[0] == 0x003100B3); // From earlier test
    free_assembled_code(&result);

    // Test with label
    const char *asm2 = "loop: add x1, x2, x3\nbeq x0, x0, 8";
    assert(assemble(asm2, &result) == 0);
    assert(result.count == 2);
    assert(result.instructions[0] == 0x003100B3);
    assert(result.instructions[1] == 0x00000463); // beq x0, x0, 8
    free_assembled_code(&result);

    // Test I-type
    const char *asm3 = "addi x1, x0, 10";
    assert(assemble(asm3, &result) == 0);
    assert(result.count == 1);
    assert(result.instructions[0] == 0x00A00093);
    free_assembled_code(&result);

    // Test S-type
    const char *asm4 = "sw x1, 8(x2)";
    assert(assemble(asm4, &result) == 0);
    assert(result.count == 1);
    assert(result.instructions[0] == 0x00112423);
    free_assembled_code(&result);

    // Test J-type
    const char *asm5 = "jal x1, 100";
    assert(assemble(asm5, &result) == 0);
    assert(result.count == 1);
    assert(result.instructions[0] == 0x064000EF);
    free_assembled_code(&result);

    printf("All assembler tests passed!\n");
}

int main() {
    test_assemble();
    return 0;
}
