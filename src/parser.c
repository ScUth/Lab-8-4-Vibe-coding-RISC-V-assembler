#include "parser.h"
#include <string.h>
#include <ctype.h>
#include <stdio.h>

// Helper function to trim whitespace from both ends
char *trim(char *str) {
    if (!str) return NULL;
    while (isspace(*str)) str++;
    if (*str == '\0') return str;
    char *end = str + strlen(str) - 1;
    while (end > str && isspace(*end)) end--;
    *(end + 1) = '\0';
    return str;
}

// Helper to duplicate string
char *my_strdup(const char *s) {
    if (!s) return NULL;
    size_t len = strlen(s) + 1;
    char *d = malloc(len);
    if (d) memcpy(d, s, len);
    return d;
}

int parse_line(const char *line, ParsedLine *result) {
    if (!line || !result) return -1;

    // Initialize result
    result->label = NULL;
    result->mnemonic = NULL;
    result->operands = NULL;
    result->num_operands = 0;

    // Make a copy to work with
    char *copy = my_strdup(line);
    if (!copy) return -1;

    // Trim the line
    char *trimmed = trim(copy);

    // Remove comments
    char *comment = strchr(trimmed, '#');
    if (comment) {
        *comment = '\0';
        trimmed = trim(trimmed);
    }

    // Skip if empty after comment removal
    if (*trimmed == '\0') {
        free(copy);
        return -1;
    }

    // Check for label
    char *colon = strchr(trimmed, ':');
    if (colon) {
        *colon = '\0';
        result->label = my_strdup(trim(trimmed));
        trimmed = trim(colon + 1);
    }

    // Now parse mnemonic and operands
    // Split by whitespace first
    char *token = strtok(trimmed, " \t");
    if (token) {
        result->mnemonic = my_strdup(token);

        // Remaining part is operands
        char *operands_str = strtok(NULL, "");
        if (operands_str) {
            operands_str = trim(operands_str);
            // Split by comma
            char *op = strtok(operands_str, ",");
            while (op) {
                op = trim(op);
                result->operands = realloc(result->operands, sizeof(char*) * (result->num_operands + 1));
                if (!result->operands) {
                    free(copy);
                    return -1;
                }
                result->operands[result->num_operands] = my_strdup(op);
                result->num_operands++;
                op = strtok(NULL, ",");
            }
        }
    } else {
        // No mnemonic
        result->mnemonic = NULL;
    }

    // If no label and no mnemonic, invalid
    if (!result->label && !result->mnemonic) {
        free(copy);
        return -1;
    }

    free(copy);
    return 0;
}

void free_parsed_line(ParsedLine *result) {
    if (!result) return;
    free(result->label);
    free(result->mnemonic);
    for (int i = 0; i < result->num_operands; i++) {
        free(result->operands[i]);
    }
    free(result->operands);
    result->label = NULL;
    result->mnemonic = NULL;
    result->operands = NULL;
    result->num_operands = 0;
}
