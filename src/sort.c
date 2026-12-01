#include <stdlib.h>
#include <string.h>
#include "dynarray.h"

static int compare_items(const void *a, const void *b) {
    const Item *itemA = (const Item *)a;
    const Item *itemB = (const Item *)b;

    if (itemA->type != itemB->type) {
        return (itemA->type > itemB->type) - (itemA->type < itemB->type);
    }

    if (itemA->type == TYPE_INT) {
        return (itemA->value.i > itemB->value.i) - (itemA->value.i < itemB->value.i);
    }

    if (itemA->value.s == NULL && itemB->value.s == NULL) return 0;
    if (itemA->value.s == NULL) return -1;
    if (itemB->value.s == NULL) return 1;
    return strcmp(itemA->value.s, itemB->value.s);
}

void sort_array(DynamicArray *arr) {
    if (arr == NULL || arr->data == NULL || arr->size < 2) {
        return;
    }
    qsort(arr->data, arr->size, sizeof(Item), compare_items);
}