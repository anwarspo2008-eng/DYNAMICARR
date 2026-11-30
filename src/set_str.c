#include <stdlib.h>
#include <string.h>
#include "dynarray.h"

void set_string(DynamicArray *arr, int index, const char *str) {
    if (index < 0 || index >= arr->size || str == NULL) {
        return;
    }

    char *copy = malloc(strlen(str) + 1);
    if (copy == NULL) {
        return;
    }
    strcpy(copy, str);

    if (arr->data[index].type == TYPE_STRING) {
        free(arr->data[index].value.s);
    }

    arr->data[index].type = TYPE_STRING;
    arr->data[index].value.s = copy;
}