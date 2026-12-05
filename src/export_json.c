#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dynarray.h"

static void write_json_string(FILE *f, const char *str) {
    fputc('"', f);
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '"') {
            fputs("\\\"", f);
        } else if (str[i] == '\\') {
            fputs("\\\\", f);
        } else if (str[i] == '\n') {
            fputs("\\n", f);
        } else if (str[i] == '\t') {
            fputs("\\t", f);
        } else {
            fputc(str[i], f);
        }
    }
    fputc('"', f);
}

int export_json(const DynamicArray *arr, const char *filename) {
    if (arr == NULL || filename == NULL) {
        return 0;
    }

    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        return 0;
    }

    fprintf(f, "[\n");

    for (int i = 0; i < arr->size; i++) {
        Item item = arr->data[i];
        fprintf(f, "  ");

        if (item.type == TYPE_INT) {
            fprintf(f, "%d", item.value.i);
        } else if (item.type == TYPE_STRING) {
            if (item.value.s == NULL) {
                fprintf(f, "null");
            } else {
                write_json_string(f, item.value.s);
            }
        }

        if (i < arr->size - 1) {
            fprintf(f, ",");
        }
        fprintf(f, "\n");
    }

    fprintf(f, "]\n");
    fclose(f);
    return 1;
}