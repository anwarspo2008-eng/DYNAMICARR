#include <stdlib.h>
#include <dynarray.h>

void create_array(DynamicArray *arr, int capacity)
{       
        
    arr->size = 0;
    arr->capacity = capacity;
    arr->data = malloc(capacity * sizeof(Item));

}