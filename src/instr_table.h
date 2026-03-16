#ifndef INSTR_TABLE_H
#define INSTR_TABLE_H

#include <stdint.h>
#include <stddef.h>

typedef enum {
    FMT_R,
    FMT_I,
    FMT_S,
    FMT_B,
    FMT_U,
    FMT_J
} InstrFormat;

typedef struct {
    const char *mnemonic;
    InstrFormat format;
    uint8_t opcode;
    uint8_t funct3;
    uint8_t funct7;
} Instruction;

// Array of all instructions
extern const Instruction instr_table[];

// Number of instructions
extern const size_t instr_table_size;

// Find instruction by mnemonic
const Instruction *find_instruction(const char *mnemonic);

#endif // INSTR_TABLE_H
