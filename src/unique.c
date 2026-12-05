#include <stdlib.h>
#include <string.h>
#include "dynarray.h"

static int items_equal(const Item *a, const Item *b) {
    if (a->type != b->type) return 0;
    if (a->type == TYPE_INT) {
        return a->value.i == b->value.i;
    }
    if (a->type == TYPE_STRING) {
        if (a->value.s == NULL && b->value.s == NULL) return 1;
        if (a->value.s == NULL || b->value.s == NULL) return 0;
        return strcmp(a->value.s, b->value.s) == 0;
    }
    return 0;
}

int unique(DynamicArray *arr) {
    if (arr == NULL || arr->data == NULL || arr->size <= 1) {
        return 0;
    }

    int write_idx = 0;
    int removed = 0;

    for (int read_idx = 0; read_idx < arr->size; read_idx++) {
        int is_dup = 0;
        for (int k = 0; k < write_idx; k++) {
            if (items_equal(&arr->data[k], &arr->data[read_idx])) {
                is_dup = 1;
                break;
            }
        }

        if (is_dup) {
            if (arr->data[read_idx].type == TYPE_STRING) {
                free(arr->data[read_idx].value.s);
            }
            removed++;
        } else {
            if (write_idx != read_idx) {
                arr->data[write_idx] = arr->data[read_idx];
            }
            write_idx++;
        }
    }

    arr->size = write_idx;
    return removed;
}