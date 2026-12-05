#include <stddef.h>
#include <string.h>
#include "dynarray.h"

int equals(const DynamicArray *arr1, const DynamicArray *arr2) {
    if (arr1 == arr2) return 1;
    if (arr1 == NULL || arr2 == NULL) return 0;
    if (arr1->size != arr2->size) return 0;

    for (int i = 0; i < arr1->size; i++) {
        const Item *a = &arr1->data[i];
        const Item *b = &arr2->data[i];

        if (a->type != b->type) return 0;

        if (a->type == TYPE_INT) {
            if (a->value.i != b->value.i) return 0;
        } else if (a->type == TYPE_STRING) {
            if (a->value.s == NULL && b->value.s == NULL) continue;
            if (a->value.s == NULL || b->value.s == NULL) return 0;
            if (strcmp(a->value.s, b->value.s) != 0) return 0;
        }
    }

    return 1;
}