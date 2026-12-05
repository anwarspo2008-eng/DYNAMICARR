#include <stdlib.h>
#include <string.h>
#include "dynarray.h"

int concat(DynamicArray *dest, const DynamicArray *src) {
    if (dest == NULL || src == NULL) return 0;
    if (src->size == 0 || src->data == NULL) return 1;

    int old_size = dest->size;
    int src_len = src->size;

    if (!reserve(dest, (size_t)(dest->size + src_len))) {
        return 0;
    }

    for (int i = 0; i < src_len; i++) {
        Item *dst_item = &dest->data[dest->size];
        const Item *src_item = &src->data[i];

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
                    while (dest->size > old_size) {
                        pop(dest);
                    }
                    return 0;
                }
                memcpy(dst_item->value.s, src_item->value.s, len);
            }
        }

        dest->size++;
    }

    return 1;
}