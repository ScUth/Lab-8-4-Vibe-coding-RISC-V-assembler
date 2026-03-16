#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint32_t *instructions;
    size_t count;
} AssembledCode;

// Assemble the given assembly code string
// Returns 0 on success, -1 on error
int assemble(const char *assembly, AssembledCode *result);

// Free the assembled code memory
void free_assembled_code(AssembledCode *result);

#endif // ASSEMBLER_H
