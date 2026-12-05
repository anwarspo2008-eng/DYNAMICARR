#include <stdlib.h>
#include <string.h>
#include "dynarray.h"

int slice(DynamicArray *dest, const DynamicArray *src, int start, int end) {
    if (dest == NULL || src == NULL || dest == src) {
        return 0;
    }
    if (start < 0 || end < start || end > src->size) {
        return 0;
    }

    int slice_len = end - start;
    if (slice_len == 0) {
        dest->data = NULL;
        dest->size = 0;
        dest->capacity = 0;
        return 1;
    }

    create_array(dest, slice_len);
    if (dest->data == NULL) {
        return 0;
    }

    for (int i = start; i < end; i++) {
        const Item *src_item = &src->data[i];
        Item *dst_item = &dest->data[dest->size];

        dst_item->type = src_item->type;

        if (src_item->type == TYPE_INT) {
            dst_item->value.i = src_item->value.i;
        } else if (src_item->type == TYPE_STRING) {
            if (src_item->value.s == NULL) {
                dst_item->value.s = NULL;
            } else {
                size_t len = strlen(src_item->value.s) + 1;
                dst_item->value.s = malloc(len);
                if (dst_item->value.s == NULL) {
                    delete_array(dest);
                    return 0;
                }
                memcpy(dst_item->value.s, src_item->value.s, len);
            }
        }

        dest->size++;
    }

    return 1;
}