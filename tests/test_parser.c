#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../src/parser.h"

void test_parse_line() {
    ParsedLine result;

    // Test 1: Label with mnemonic and operands
    assert(parse_line("loop: add x1, x2, x3", &result) == 0);
    assert(result.label && strcmp(result.label, "loop") == 0);
    assert(result.mnemonic && strcmp(result.mnemonic, "add") == 0);
    assert(result.num_operands == 3);
    assert(strcmp(result.operands[0], "x1") == 0);
    assert(strcmp(result.operands[1], "x2") == 0);
    assert(strcmp(result.operands[2], "x3") == 0);
    free_parsed_line(&result);

    // Test 2: No label
    assert(parse_line("addi x1, x0, 10", &result) == 0);
    assert(result.label == NULL);
    assert(strcmp(result.mnemonic, "addi") == 0);
    assert(result.num_operands == 3);
    assert(strcmp(result.operands[0], "x1") == 0);
    assert(strcmp(result.operands[1], "x0") == 0);
    assert(strcmp(result.operands[2], "10") == 0);
    free_parsed_line(&result);

    // Test 3: Label only
    assert(parse_line("start:", &result) == 0);
    assert(result.label && strcmp(result.label, "start") == 0);
    assert(result.mnemonic == NULL);
    assert(result.num_operands == 0);
    free_parsed_line(&result);

    // Test 4: Mnemonic only
    assert(parse_line("nop", &result) == 0);
    assert(result.label == NULL);
    assert(strcmp(result.mnemonic, "nop") == 0);
    assert(result.num_operands == 0);
    free_parsed_line(&result);

    // Test 5: Empty line
    assert(parse_line("", &result) == -1);

    // Test 6: Whitespace only
    assert(parse_line("   ", &result) == -1);

    // Test 7: Label with spaces
    assert(parse_line("  my_label :   add   x1  ,  x2   ", &result) == 0);
    assert(result.label && strcmp(result.label, "my_label") == 0);
    assert(strcmp(result.mnemonic, "add") == 0);
    assert(result.num_operands == 2);
    assert(strcmp(result.operands[0], "x1") == 0);
    assert(strcmp(result.operands[1], "x2") == 0);
    free_parsed_line(&result);

    // Test 8: No operands
    assert(parse_line("ret", &result) == 0);
    assert(result.label == NULL);
    assert(strcmp(result.mnemonic, "ret") == 0);
    assert(result.num_operands == 0);
    free_parsed_line(&result);

    printf("All parser tests passed!\n");
}

int main() {
    test_parse_line();
    return 0;
}
