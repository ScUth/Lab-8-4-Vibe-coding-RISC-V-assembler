#include <assert.h>
#include <stdio.h>
#include "../src/encode.h"

void test_encode_r() {
    // add x1, x2, x3
    uint32_t instr = encode_r(0x33, 1, 0, 2, 3, 0);
    assert(instr == 0x003100B3);

    // sub x1, x2, x3
    instr = encode_r(0x33, 1, 0, 2, 3, 0x20);
    assert(instr == 0x403100B3);

    // xor x5, x6, x7
    instr = encode_r(0x33, 5, 4, 6, 7, 0);
    assert(instr == 0x007342B3);

    printf("R-type encoding tests passed!\n");
}

void test_encode_i() {
    // addi x1, x0, 10
    uint32_t instr = encode_i(0x13, 1, 0, 0, 10);
    assert(instr == 0x00A00093);

    // lw x1, 8(x2)
    instr = encode_i(0x03, 1, 2, 2, 8);
    assert(instr == 0x00812083);

    // srai x1, x2, 3
    instr = encode_i(0x13, 1, 5, 2, 0x403);  // imm = 0x403 for srai
    assert(instr == 0x40315093);

    printf("I-type encoding tests passed!\n");
}

void test_encode_s() {
    // sw x1, 8(x2)
    uint32_t instr = encode_s(0x23, 2, 2, 1, 8);
    assert(instr == 0x00112423);

    // sb x3, 16(x4)
    instr = encode_s(0x23, 0, 4, 3, 16);
    assert(instr == 0x00320823);

    printf("S-type encoding tests passed!\n");
}

void test_encode_b() {
    // beq x1, x2, 8
    uint32_t instr = encode_b(0x63, 0, 1, 2, 8);
    assert(instr == 0x00208463);

    // bne x3, x4, 0
    instr = encode_b(0x63, 1, 3, 4, 0);
    assert(instr == 0x00419063);

    printf("B-type encoding tests passed!\n");
}

void test_encode_j() {
    // jal x1, 100
    uint32_t instr = encode_j(0x6F, 1, 100);
    assert(instr == 0x064000EF);

    // jal x0, 0
    instr = encode_j(0x6F, 0, 0);
    assert(instr == 0x0000006F);

    printf("J-type encoding tests passed!\n");
}

int main() {
    test_encode_r();
    test_encode_i();
    test_encode_s();
    test_encode_b();
    test_encode_j();
    printf("All encoding tests passed!\n");
    return 0;
}
