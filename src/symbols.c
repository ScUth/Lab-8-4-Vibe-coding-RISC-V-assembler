#include "symbols.h"
#include <string.h>
#include <stdlib.h>

void symbols_init(SymbolTable *table) {
    table->count = 0;
}

int symbols_add(SymbolTable *table, const char *name, uint32_t value) {
    // Check if already exists
    for (size_t i = 0; i < table->count; i++) {
        if (strcmp(table->symbols[i].name, name) == 0) {
            // Update value
            table->symbols[i].value = value;
            return 0;
        }
    }
    // Add new
    if (table->count >= MAX_SYMBOLS) {
        return -1; // Table full
    }
    table->symbols[table->count].name = strdup(name);
    if (!table->symbols[table->count].name) {
        return -1; // Memory error
    }
    table->symbols[table->count].value = value;
    table->count++;
    return 0;
}

int32_t symbols_find(SymbolTable *table, const char *name) {
    for (size_t i = 0; i < table->count; i++) {
        if (strcmp(table->symbols[i].name, name) == 0) {
            return (int32_t)table->symbols[i].value;
        }
    }
    return -1; // Not found
}

void symbols_free(SymbolTable *table) {
    for (size_t i = 0; i < table->count; i++) {
        free(table->symbols[i].name);
    }
    table->count = 0;
}
