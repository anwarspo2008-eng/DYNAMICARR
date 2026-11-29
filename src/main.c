#include <stdio.h>
#include "dynarray.h"

int main(void) {
    DynamicArray arr;

    // 1. Create an array with starting capacity of 2
    create_array(&arr, 2);
    printf("--- 1. Created (size: %d, capacity: %d) ---\n", arr.size, arr.capacity);

    // 2. Add an int and a string (fills the initial capacity of 2)
    add_int(&arr, 10);
    add_string(&arr, "hello");
    printf("\n--- 2. Added 2 items (size: %d, capacity: %d) ---\n", arr.size, arr.capacity);
    print_array(&arr);

    // 3. Add a 3rd item (array is full, so capacity automatically doubles to 4)
    add_int(&arr, 30);
    printf("\n--- 3. Added 3rd item - GREW! (size: %d, capacity: %d) ---\n", arr.size, arr.capacity);
    print_array(&arr);

    // 4. Insert at a specific index (shifts existing items to the right)
    add_int_at(&arr, 1, 20);           // Puts 20 at index 1
    add_string_at(&arr, 0, "START");   // Puts "START" at index 0 (doubles capacity to 8)
    printf("\n--- 4. Inserted at index 1 and 0 (size: %d, capacity: %d) ---\n", arr.size, arr.capacity);
    print_array(&arr);

    // 5. Free all memory
    delete_array(&arr);
    printf("\n--- 5. Deleted (size: %d, capacity: %d) ---\n", arr.size, arr.capacity);

    return 0;
}