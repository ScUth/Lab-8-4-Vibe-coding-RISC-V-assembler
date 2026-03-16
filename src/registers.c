#include "registers.h"

int parse_register(const char *name) {
    if (name == NULL || name[0] != 'x' || name[1] == '\0') {
        return -1;
    }
    // Check that name[1] is a digit
    if (name[1] < '0' || name[1] > '9') {
        return -1;
    }
    char *endptr;
    long num = strtol(name + 1, &endptr, 10);
    if (*endptr != '\0' || num < 0 || num > 31) {
        return -1;
    }
    return (int)num;
}
