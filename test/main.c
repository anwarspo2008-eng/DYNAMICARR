#include <stdio.h>
#include "dynarray.h"

void test_io(void) {
    DynamicArray arr;
    DynamicArray loaded;

    create_array(&arr, 4);
    add_int(&arr, 10);
    add_string(&arr, "apple");
    add_int(&arr, 42);
    add_string(&arr, "hello \"world\"");

    printf("=== ORIGINAL ARRAY ===\n");
    print_array(&arr);

    printf("\n=== 1. SAVE & LOAD BINARY ===\n");
    if (save_binary(&arr, "data.bin")) {
        printf("Saved to data.bin\n");
    } else {
        printf("Failed to save data.bin\n");
    }

    if (load_binary(&loaded, "data.bin")) {
        printf("Loaded from data.bin:\n");
        print_array(&loaded);

        if (equals(&arr, &loaded)) {
            printf("Match: OK\n");
        } else {
            printf("Match: FAILED\n");
        }
        delete_array(&loaded);
    } else {
        printf("Failed to load data.bin\n");
    }

    printf("\n=== 2. EXPORT JSON ===\n");
    if (export_json(&arr, "data.json")) {
        printf("Exported to data.json:\n");
        FILE *f = fopen("data.json", "r");
        if (f != NULL) {
            int ch;
            while ((ch = fgetc(f)) != EOF) {
                putchar(ch);
            }
            fclose(f);
        }
    } else {
        printf("Failed to export data.json\n");
    }

    delete_array(&arr);
}

int main(void) {
    test_io();
    return 0;
}