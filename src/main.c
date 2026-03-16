#include "assembler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *read_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return NULL;
    }
    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);
    char *buffer = malloc(length + 1);
    if (!buffer) {
        fclose(file);
        return NULL;
    }
    fread(buffer, 1, length, file);
    buffer[length] = '\0';
    fclose(file);
    return buffer;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <assembly_file>\n", argv[0]);
        return 1;
    }

    char *assembly = read_file(argv[1]);
    if (!assembly) {
        return 1;
    }

    AssembledCode result;
    if (assemble(assembly, &result) != 0) {
        fprintf(stderr, "Assembly failed\n");
        free(assembly);
        return 1;
    }

    // Output the machine code
    for (size_t i = 0; i < result.count; i++) {
        printf("%08X\n", result.instructions[i]);
    }

    free_assembled_code(&result);
    free(assembly);
    return 0;
}
