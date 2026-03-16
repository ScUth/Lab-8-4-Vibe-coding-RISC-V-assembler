#include <assert.h>
#include <stdio.h>
#include "../src/symbols.h"

void test_symbols() {
    SymbolTable table;
    symbols_init(&table);

    // Test adding and finding
    assert(symbols_add(&table, "loop", 100) == 0);
    assert(symbols_find(&table, "loop") == 100);

    // Test updating existing
    assert(symbols_add(&table, "loop", 200) == 0);
    assert(symbols_find(&table, "loop") == 200);

    // Test multiple symbols
    assert(symbols_add(&table, "start", 50) == 0);
    assert(symbols_add(&table, "end", 300) == 0);
    assert(symbols_find(&table, "start") == 50);
    assert(symbols_find(&table, "end") == 300);
    assert(symbols_find(&table, "loop") == 200);

    // Test non-existing
    assert(symbols_find(&table, "nonexist") == -1);

    // Test case sensitivity
    assert(symbols_add(&table, "Loop", 400) == 0);
    assert(symbols_find(&table, "Loop") == 400);
    assert(symbols_find(&table, "loop") == 200); // Different

    symbols_free(&table);

    printf("All symbol table tests passed!\n");
}

int main() {
    test_symbols();
    return 0;
}
