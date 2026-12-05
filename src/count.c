#include <stddef.h>
#include <string.h>
#include "dynarray.h"

int count_int(const DynamicArray *arr, int val) {
    if (arr == NULL || arr->data == NULL) {
        return 0;
    }

    int count = 0;
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i].type == TYPE_INT && arr->data[i].value.i == val) {
            count++;
        }
    }

    return count;
}

int count_string(const DynamicArray *arr, const char *str) {
    if (arr == NULL || arr->data == NULL || str == NULL) {
        return 0;
    }

    int count = 0;
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i].type == TYPE_STRING &&
            arr->data[i].value.s != NULL &&
            strcmp(arr->data[i].value.s, str) == 0) {
            count++;
        }
    }

    return count;
}