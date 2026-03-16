#ifndef PARSER_H
#define PARSER_H

#include <stdlib.h>

typedef struct {
    char *label;        // Optional label, NULL if none
    char *mnemonic;     // Instruction mnemonic
    char **operands;    // Array of operand strings
    int num_operands;   // Number of operands
} ParsedLine;

// Parse a single line of assembly code
// Returns 0 on success, -1 on error
int parse_line(const char *line, ParsedLine *result);

// Free the memory allocated in ParsedLine
void free_parsed_line(ParsedLine *result);

#endif // PARSER_H
