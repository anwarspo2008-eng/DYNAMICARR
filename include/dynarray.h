#ifndef DYNARRAY_H
#define DYNARRAY_H

typedef enum {
    TYPE_INT,
    TYPE_STRING
} DataType;

typedef struct {
    DataType type;
    union {
        int   i;
        char *s;
    } value;
} Item;

typedef struct {
    Item *data;
    int size;
    int capacity;
} DynamicArray;

// Core
void create_array(DynamicArray *arr, int initial_capacity);
void delete_array(DynamicArray *arr);

// Add
void add_int(DynamicArray *arr, int num);
void add_string(DynamicArray *arr, const char *str);
void add_int_at(DynamicArray *arr, int index, int num);
void add_string_at(DynamicArray *arr, int index, const char *str);

// Utils
void print_array(DynamicArray *arr);

#endif