#include <string.h>
#include <stdlib.h>
#include "runner.h"


char *parse_program_name(const char *program) {
    unsigned long program_name_start_index = strlen(program);

    while (program_name_start_index != 0) {
        program_name_start_index--;
        if (program[program_name_start_index] == '/') {
            // We've walked one too far, a / could be included
            program_name_start_index++;
            break;
        }
    }

    const unsigned long size = strlen(program) - program_name_start_index;
    char *output = calloc(size + 1, sizeof(char));

    memcpy(output, &program[program_name_start_index], size);

    return output;
}
