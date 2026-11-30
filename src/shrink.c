#include <stdlib.h>
#include "dynarray.h"

int shrink(DynamicArray *arr) {
    if (arr == NULL) {
        return 0;
    }

    int old_capacity = arr->capacity;

    if (arr->size == arr->capacity) {
        return 0;
    }

    if (arr->size == 0) {
        free(arr->data);
        arr->data = NULL;
        arr->capacity = 0;
        return old_capacity;
    }

    if (arr->capacity > arr->size) {
        Item *temp = realloc(arr->data, arr->size * sizeof(Item));
        if (!temp) {
            return 0;
        }
        arr->data = temp;
        arr->capacity = arr->size;
        return old_capacity - arr->capacity;
    }

    return 0;
}