#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dynarray.h"

int save_binary(const DynamicArray *arr, const char *filename) {
    if (arr == NULL || filename == NULL) {
        return 0;
    }

    FILE *f = fopen(filename, "wb");
    if (f == NULL) {
        return 0;
    }

    // Write total number of elements
    fwrite(&arr->size, sizeof(int), 1, f);

    // Write each element
    for (int i = 0; i < arr->size; i++) {
        Item item = arr->data[i];
        int type = (int)item.type;
        fwrite(&type, sizeof(int), 1, f);

        if (item.type == TYPE_INT) {
            fwrite(&item.value.i, sizeof(int), 1, f);
        } else if (item.type == TYPE_STRING) {
            size_t len = 0;
            if (item.value.s != NULL) {
                len = strlen(item.value.s);
            }

            fwrite(&len, sizeof(size_t), 1, f);
            if (len > 0) {
                fwrite(item.value.s, sizeof(char), len, f);
            }
        }
    }

    int ok = 1;
    if (ferror(f)) {
        ok = 0;
    }

    fclose(f);
    return ok;
}

int load_binary(DynamicArray *arr, const char *filename) {
    if (arr == NULL || filename == NULL) {
        return 0;
    }

    FILE *f = fopen(filename, "rb");
    if (f == NULL) {
        return 0;
    }

    int count = 0;
    if (fread(&count, sizeof(int), 1, f) != 1 || count < 0) {
        fclose(f);
        return 0;
    }

    if (count == 0) {
        arr->data = NULL;
        arr->size = 0;
        arr->capacity = 0;
        fclose(f);
        return 1;
    }

    create_array(arr, count);
    if (arr->data == NULL) {
        fclose(f);
        return 0;
    }

    for (int i = 0; i < count; i++) {
        int type = 0;
        if (fread(&type, sizeof(int), 1, f) != 1) {
            delete_array(arr);
            fclose(f);
            return 0;
        }

        if (type == TYPE_INT) {
            int val = 0;
            if (fread(&val, sizeof(int), 1, f) != 1) {
                delete_array(arr);
                fclose(f);
                return 0;
            }
            add_int(arr, val);
        } else if (type == TYPE_STRING) {
            size_t len = 0;
            if (fread(&len, sizeof(size_t), 1, f) != 1) {
                delete_array(arr);
                fclose(f);
                return 0;
            }

            char *buf = malloc(len + 1);
            if (buf == NULL) {
                delete_array(arr);
                fclose(f);
                return 0;
            }

            if (len > 0 && fread(buf, sizeof(char), len, f) != len) {
                free(buf);
                delete_array(arr);
                fclose(f);
                return 0;
            }

            buf[len] = '\0';
            add_string(arr, buf);
            free(buf);
        } else {
            delete_array(arr);
            fclose(f);
            return 0;
        }
    }

    fclose(f);
    return 1;
}

