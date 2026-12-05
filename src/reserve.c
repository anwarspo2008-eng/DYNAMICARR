#include <stdlib.h>
#include <stdint.h>
#include "dynarray.h"

int reserve(DynamicArray *arr, size_t new_cap) {
    if (!arr) return 0;
    if (new_cap <= (size_t)arr->capacity) return 1;
    if (new_cap > SIZE_MAX / sizeof(Item)) return 0; 

    Item *new_data = realloc(arr->data, new_cap * sizeof(Item));
    if (!new_data) return 0;

    arr->data = new_data;
    arr->capacity = new_cap;
    return 1;
}