#include <stddef.h>
#include "dynarray.h"

void for_each(const DynamicArray *arr, ItemCallback callback) {
    if (arr == NULL || arr->data == NULL || callback == NULL) {
        return;
    }

    for (int i = 0; i < arr->size; i++) {
        callback(&arr->data[i]);
    }
}

int filter(DynamicArray *dest, const DynamicArray *src, ItemPredicate predicate) {
    if (dest == NULL || src == NULL || dest == src || predicate == NULL) {
        return 0;
    }

    if (src->size == 0 || src->data == NULL) {
        dest->data = NULL;
        dest->size = 0;
        dest->capacity = 0;
        return 1;
    }

    create_array(dest, 4);
    if (dest->data == NULL) {
        return 0;
    }

    for (int i = 0; i < src->size; i++) {
        const Item *item = &src->data[i];

        if (predicate(item)) {
            if (item->type == TYPE_INT) {
                add_int(dest, item->value.i);
            } else if (item->type == TYPE_STRING && item->value.s != NULL) {
                add_string(dest, item->value.s);
            }
        }
    }

    return 1;
}

void map(DynamicArray *arr, ItemTransform transform) {
    if (arr == NULL || arr->data == NULL || transform == NULL) {
        return;
    }

    for (int i = 0; i < arr->size; i++) {
        transform(&arr->data[i]);
    }
}