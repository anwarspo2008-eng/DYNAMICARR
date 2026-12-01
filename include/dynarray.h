#ifndef DYNARRAY_H
#define DYNARRAY_H

#include <stddef.h>

typedef enum {
    TYPE_INT,
    TYPE_STRING
} DataType;

typedef struct {
    DataType type;
    union {
        int i;
        char *s;
    } value;
} Item;

typedef struct {
    Item *data;
    int size;
    int capacity;
} DynamicArray;

void    create_array(DynamicArray *arr, int initial_capacity);
void    delete_array(DynamicArray *arr);
int     shrink(DynamicArray *arr);

void    add_int(DynamicArray *arr, int num);
void    add_string(DynamicArray *arr, const char *str);
void    add_int_at(DynamicArray *arr, int index, int num);
void    add_string_at(DynamicArray *arr, int index, const char *str);

void    set_int(DynamicArray *arr, int index, int nb);
void    set_string(DynamicArray *arr, int index, const char *str);
int     remove_at(DynamicArray *arr, int index);
void    pop(DynamicArray *arr);
size_t  clear(DynamicArray *arr);
int     clone(DynamicArray *dest, const DynamicArray *src);


void    get(DynamicArray *arr, int index);
int     indexof_int(DynamicArray *arr, int nb);
int     indexof_string(DynamicArray *arr, const char *str);
int     is_empty(DynamicArray *arr);
void    print_array(DynamicArray *arr);
int     search_int(DynamicArray *arr, int target);
int     search_str(DynamicArray *arr, const char *target);
void    sort_array(DynamicArray *arr);



#endif