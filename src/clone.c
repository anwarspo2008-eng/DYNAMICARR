#include <stdlib.h>
#include <string.h>
#include "dynarray.h"

int clone(DynamicArray *dest, const DynamicArray *src) {
    if (dest == NULL || src == NULL || dest == src) {
        return -1;
    }

    if (src->data == NULL || src->size == 0) {
        dest->data = NULL;
        dest->size = 0;
        dest->capacity = 0;
        return 0;
    }

    create_array(dest, src->capacity);
    if (dest->data == NULL) {
        return -1;
    }

    for (int i = 0; i < src->size; i++) {
        dest->data[i].type = src->data[i].type;

        if (src->data[i].type == TYPE_INT) {
            dest->data[i].value.i = src->data[i].value.i;
        } else if (src->data[i].type == TYPE_STRING) {
            if (src->data[i].value.s == NULL) {
                dest->data[i].value.s = NULL;
            } else {
                size_t len = strlen(src->data[i].value.s) + 1;
                dest->data[i].value.s = malloc(len);
                if (dest->data[i].value.s == NULL) {
                    delete_array(dest);
                    return -1;
                }
                memcpy(dest->data[i].value.s, src->data[i].value.s, len);
            }
        }

        dest->size++;
    }

    return 0;
}