#include <stddef.h>
#include "dynarray.h"

int remove_int(DynamicArray *arr, int val) {
    if (arr == NULL) {
        return 0;
    }

    int idx = indexof_int(arr, val);
    if (idx == -1) {
        return 0;
    }

    remove_at(arr, idx);
    return 1;
}

int remove_string(DynamicArray *arr, const char *str) {
    if (arr == NULL || str == NULL) {
        return 0;
    }

    int idx = indexof_string(arr, str);
    if (idx == -1) {
        return 0;
    }

    remove_at(arr, idx);
    return 1;
}