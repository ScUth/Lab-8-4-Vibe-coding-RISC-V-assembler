#include "assembler.h"
#include "parser.h"
#include "registers.h"
#include "instr_table.h"
#include "symbols.h"
#include "encode.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Helper to split string by delimiter
char **split_string(const char *str, char delim, int *count) {
    *count = 0;
    int capacity = 10;
    char **result = malloc(sizeof(char*) * capacity);
    if (!result) return NULL;

    const char *start = str;
    while (*str) {
        if (*str == delim) {
            int len = str - start;
            if (len > 0) {
                if (*count >= capacity) {
                    capacity *= 2;
                    result = realloc(result, sizeof(char*) * capacity);
                    if (!result) return NULL;
                }
                result[*count] = malloc(len + 1);
                if (!result[*count]) return NULL;
                memcpy(result[*count], start, len);
                result[*count][len] = '\0';
                (*count)++;
            }
            start = str + 1;
        }
        str++;
    }
    // Last part
    int len = str - start;
    if (len > 0) {
        if (*count >= capacity) {
            capacity *= 2;
            result = realloc(result, sizeof(char*) * capacity);
            if (!result) return NULL;
        }
        result[*count] = malloc(len + 1);
        if (!result[*count]) return NULL;
        memcpy(result[*count], start, len);
        result[*count][len] = '\0';
        (*count)++;
    }
    return result;
}

// Helper to free split result
void free_split(char **split, int count) {
    for (int i = 0; i < count; i++) {
        free(split[i]);
    }
    free(split);
}

// Parse operand: register, immediate, or label
// Returns type: 0=register, 1=immediate, 2=label, -1=error
int parse_operand(const char *op, int *value, SymbolTable *symbols) {
    if (!op) return -1;
    if (op[0] == 'x') {
        *value = parse_register(op);
        if (*value == -1) return -1;
        return 0; // register
    }
    // Try immediate
    char *endptr;
    *value = strtol(op, &endptr, 0); // Allow hex with 0x
    if (*endptr == '\0') {
        return 1; // immediate
    }
    // Try label
    int32_t addr = symbols_find(symbols, op);
    if (addr != -1) {
        *value = addr;
        return 2; // label
    }
    return -1; // error
}

// Parse S-type operand like "8(x2)"
int parse_s_operand(const char *op, int *imm, int *rs1) {
    // Find '('
    const char *paren = strchr(op, '(');
    if (!paren) return -1;
    // imm part
    char imm_str[20];
    int len = paren - op;
    if (len >= 20) return -1;
    memcpy(imm_str, op, len);
    imm_str[len] = '\0';
    *imm = strtol(imm_str, NULL, 0);
    // rs1 part
    const char *rs1_str = paren + 1;
    if (rs1_str[strlen(rs1_str) - 1] != ')') return -1;
    char rs1_copy[10];
    len = strlen(rs1_str) - 1;
    if (len >= 10) return -1;
    memcpy(rs1_copy, rs1_str, len);
    rs1_copy[len] = '\0';
    *rs1 = parse_register(rs1_copy);
    if (*rs1 == -1) return -1;
    return 0;
}

int assemble(const char *assembly, AssembledCode *result) {
    if (!assembly || !result) return -1;

    result->instructions = NULL;
    result->count = 0;

    // Split into lines
    int line_count;
    char **lines = split_string(assembly, '\n', &line_count);
    if (!lines) return -1;

    SymbolTable symbols;
    symbols_init(&symbols);

    ParsedLine parsed;

    // PASS 1: Record labels
    uint32_t address = 0;
    for (int i = 0; i < line_count; i++) {
        if (parse_line(lines[i], &parsed) == 0) {
            if (parsed.label) {
                if (symbols_add(&symbols, parsed.label, address) != 0) {
                    free_parsed_line(&parsed);
                    free_split(lines, line_count);
                    symbols_free(&symbols);
                    return -1;
                }
            }
            if (parsed.mnemonic) {
                address += 4; // Each instruction is 4 bytes
            }
            free_parsed_line(&parsed);
        }
    }

    // PASS 2: Encode instructions
    result->instructions = malloc(sizeof(uint32_t) * (address / 4));
    if (!result->instructions) {
        free_split(lines, line_count);
        symbols_free(&symbols);
        return -1;
    }
    result->count = 0;
    address = 0;
    for (int i = 0; i < line_count; i++) {
        if (parse_line(lines[i], &parsed) == 0) {
            if (parsed.mnemonic) {
                const Instruction *instr = find_instruction(parsed.mnemonic);
                if (!instr) {
                    free_parsed_line(&parsed);
                    free_split(lines, line_count);
                    symbols_free(&symbols);
                    free(result->instructions);
                    return -1;
                }
                uint32_t encoded = 0;
                if (instr->format == FMT_R) {
                    if (parsed.num_operands != 3) goto error;
                    int rd, rs1, rs2;
                    if (parse_operand(parsed.operands[0], &rd, &symbols) != 0 || rd < 0 || rd > 31) goto error;
                    if (parse_operand(parsed.operands[1], &rs1, &symbols) != 0 || rs1 < 0 || rs1 > 31) goto error;
                    if (parse_operand(parsed.operands[2], &rs2, &symbols) != 0 || rs2 < 0 || rs2 > 31) goto error;
                    encoded = encode_r(instr->opcode, rd, instr->funct3, rs1, rs2, instr->funct7);
                } else if (instr->format == FMT_I) {
                    if (parsed.num_operands != 3) goto error;
                    int rd, rs1, imm;
                    if (parse_operand(parsed.operands[0], &rd, &symbols) != 0 || rd < 0 || rd > 31) goto error;
                    if (parse_operand(parsed.operands[1], &rs1, &symbols) != 0 || rs1 < 0 || rs1 > 31) goto error;
                    int type = parse_operand(parsed.operands[2], &imm, &symbols);
                    if (type == -1) goto error;
                    if (type == 2) { // label, for loads assume absolute
                        // For simplicity, use label address
                    }
                    encoded = encode_i(instr->opcode, rd, instr->funct3, rs1, imm);
                } else if (instr->format == FMT_S) {
                    if (parsed.num_operands != 2) goto error;
                    int rs2, imm, rs1;
                    if (parse_operand(parsed.operands[0], &rs2, &symbols) != 0 || rs2 < 0 || rs2 > 31) goto error;
                    if (parse_s_operand(parsed.operands[1], &imm, &rs1) != 0) goto error;
                    encoded = encode_s(instr->opcode, instr->funct3, rs1, rs2, imm);
                } else if (instr->format == FMT_B) {
                    if (parsed.num_operands != 3) goto error;
                    int rs1, rs2, imm;
                    if (parse_operand(parsed.operands[0], &rs1, &symbols) != 0 || rs1 < 0 || rs1 > 31) goto error;
                    if (parse_operand(parsed.operands[1], &rs2, &symbols) != 0 || rs2 < 0 || rs2 > 31) goto error;
                    int type = parse_operand(parsed.operands[2], &imm, &symbols);
                    if (type == -1) goto error;
                    if (type == 2) { // label
                        imm = (imm - address) / 2;
                    }
                    encoded = encode_b(instr->opcode, instr->funct3, rs1, rs2, imm);
                } else if (instr->format == FMT_J) {
                    if (parsed.num_operands != 2) goto error;
                    int rd, imm;
                    if (parse_operand(parsed.operands[0], &rd, &symbols) != 0 || rd < 0 || rd > 31) goto error;
                    int type = parse_operand(parsed.operands[1], &imm, &symbols);
                    if (type == -1) goto error;
                    if (type == 2) { // label
                        imm = (imm - address) / 2;
                    }
                    encoded = encode_j(instr->opcode, rd, imm);
                } else {
                    goto error; // Unsupported format
                }
                result->instructions[result->count++] = encoded;
                address += 4;
            }
            free_parsed_line(&parsed);
        }
    }

    free_split(lines, line_count);
    symbols_free(&symbols);
    return 0;

error:
    free_parsed_line(&parsed);
    free_split(lines, line_count);
    symbols_free(&symbols);
    free(result->instructions);
    return -1;
}

void free_assembled_code(AssembledCode *result) {
    if (result) {
        free(result->instructions);
        result->instructions = NULL;
        result->count = 0;
    }
}
