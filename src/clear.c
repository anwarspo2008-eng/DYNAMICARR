#include <stdlib.h>
#include <string.h>
#include "dynarray.h"

size_t clear(DynamicArray *arr) {
    if (arr == NULL || arr->data == NULL) {
        return 0;
    }

    size_t freed_bytes = 0;

    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i].type == TYPE_STRING && arr->data[i].value.s != NULL) {
            freed_bytes += strlen(arr->data[i].value.s) + 1;
            free(arr->data[i].value.s);
            arr->data[i].value.s = NULL;
        }
    }

    arr->size = 0;
    return freed_bytes;
}