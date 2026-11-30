#include <stdlib.h>
#include "dynarray.h"

void set_int(DynamicArray *arr, int index, int nb) {
    if (index < 0 || index >= arr->size) {
        return;
    }

    if (arr->data[index].type == TYPE_STRING) {
        free(arr->data[index].value.s);
    }

    arr->data[index].type = TYPE_INT;
    arr->data[index].value.i = nb;
}