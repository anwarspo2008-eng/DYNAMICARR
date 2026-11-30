#include <stdio.h>
#include "dynarray.h"

void get(DynamicArray *arr, int index) {
    if (index < 0 || index >= arr->size) {
        fprintf(stderr, "OUT_OF_BOUND_INDEX: %d\n", index);
        return;
    }

    Item *item = &arr->data[index];

    if (item->type == TYPE_INT) {
        printf("[%d] int: %d\n", index, item->value.i);
    } else if (item->type == TYPE_STRING) {
        printf("[%d] string: %s\n", index, item->value.s);
    }
}