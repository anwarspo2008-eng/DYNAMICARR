#include <stdio.h>
#include "dynarray.h"

void print_array(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i].type == TYPE_INT) {
            printf("[%d] int: %d\n", i, arr->data[i].value.i);
        } else if (arr->data[i].type == TYPE_STRING) {
            printf("[%d] str: %s\n", i, arr->data[i].value.s);
        }
    }
}