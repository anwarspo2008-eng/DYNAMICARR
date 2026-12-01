#include <string.h>
#include "dynarray.h"

int search_int(DynamicArray *arr, int target) {
    if (arr == NULL || arr->data == NULL || arr->size == 0) {
        return -1;
    }

    int left = 0;
    int right = arr->size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        Item *item = &arr->data[mid];

        // Strings are always to the right of ints
        if (item->type != TYPE_INT) {
            right = mid - 1;
        } else if (item->value.i == target) {
            return mid;
        } else if (item->value.i < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int search_str(DynamicArray *arr, const char *target) {
    if (arr == NULL || arr->data == NULL || arr->size == 0 || target == NULL) {
        return -1;
    }

    int left = 0;
    int right = arr->size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        Item *item = &arr->data[mid];

        // Ints are always to the left of strings
        if (item->type != TYPE_STRING) {
            left = mid + 1;
        } else {
            int cmp = strcmp(item->value.s, target);
            if (cmp == 0) {
                return mid;
            } else if (cmp < 0) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
    }
    return -1;
}