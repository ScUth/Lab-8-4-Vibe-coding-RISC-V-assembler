#include <assert.h>
#include <stdio.h>
#include "../src/registers.h"

void test_parse_register() {
    // Valid registers
    assert(parse_register("x0") == 0);
    assert(parse_register("x5") == 5);
    assert(parse_register("x31") == 31);
    assert(parse_register("x10") == 10);
    assert(parse_register("x1") == 1);

    // Invalid inputs
    assert(parse_register(NULL) == -1);
    assert(parse_register("") == -1);
    assert(parse_register("x") == -1);
    assert(parse_register("x32") == -1);
    assert(parse_register("x-1") == -1);
    assert(parse_register("y5") == -1);
    assert(parse_register("x5a") == -1);
    assert(parse_register("xx5") == -1);
    assert(parse_register("x 5") == -1);
    assert(parse_register("x05") == 5); // Leading zero should be fine
    assert(parse_register("x000") == 0);

    printf("All tests passed!\n");
}

int main() {
    test_parse_register();
    return 0;
}
