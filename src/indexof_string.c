#include <string.h>
#include "dynarray.h"

int indexof_string(DynamicArray *arr, const char *str) {
    if (str == NULL) {
        return -1;
    }

    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i].type == TYPE_STRING && strcmp(arr->data[i].value.s, str) == 0) {
            return i;
        }
    }
    return -1;
}