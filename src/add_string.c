#include <stdlib.h>
#include <string.h>
#include "dynarray.h"

void add_string(DynamicArray *arr, const char *str) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->data = realloc(arr->data, arr->capacity * sizeof(Item));
    }

    char *copy = malloc(strlen(str) + 1);
    if (copy == NULL) return;
    strcpy(copy, str);

    arr->data[arr->size].type = TYPE_STRING;
    arr->data[arr->size].value.s = copy;
    arr->size++;
}