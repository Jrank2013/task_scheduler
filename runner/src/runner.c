#include <string.h>

#include "core.h"


struct CharArray *parse_program_name(char *program) {
    struct CharArray *array = CharArray_Init();
    unsigned long program_name_start_index = strlen(program);
    while (program[program_name_start_index--] != '/' && program_name_start_index != 0) {}




    return array;
}
