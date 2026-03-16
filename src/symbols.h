#ifndef SYMBOLS_H
#define SYMBOLS_H

#include <stdint.h>
#include <stddef.h>

#define MAX_SYMBOLS 1000

typedef struct {
    char *name;
    uint32_t value;
} Symbol;

typedef struct {
    Symbol symbols[MAX_SYMBOLS];
    size_t count;
} SymbolTable;

// Initialize symbol table
void symbols_init(SymbolTable *table);

// Add a symbol, returns 0 on success, -1 if table full or symbol exists
int symbols_add(SymbolTable *table, const char *name, uint32_t value);

// Find a symbol, returns value or -1 if not found
int32_t symbols_find(SymbolTable *table, const char *name);

// Free memory (for names)
void symbols_free(SymbolTable *table);

#endif // SYMBOLS_H
