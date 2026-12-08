//
// Created by Jamario Rankins on 12/6/26.
//

#include "core.h"
#include <stdbool.h>
#include <stdlib.h>

#define INITIAL_CAPACITY 50


static int CharArray_grow(struct CharArray *array) {
    char **new = realloc(array->data, (array->capacity * 2) * sizeof(char *));

    if (new == NULL) {
        return false;
    }

    array->data = new;
    array->capacity = array->capacity * 2;

    return true;
}

struct CharArray *CharArray_Init(void) {
    struct CharArray *ca = malloc(sizeof(struct CharArray));
    ca->length = 0;
    ca->capacity = INITIAL_CAPACITY;
    ca->data = calloc(INITIAL_CAPACITY, sizeof(char *));
    return ca;
}

int CharArray_At(const struct CharArray *array, const int index, char **output) {
    if (index > array->length || index < 0) {
        return false;
    }

    *output = array->data[index];

    return true;
}

int CharArray_Push(struct CharArray *array, char *value) {
    if (array->length + 1 == array->capacity) {
        CharArray_grow(array);
    }
    array->data[array->length++] = value;

    return true;
}
