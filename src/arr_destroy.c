#include <stdlib.h>
#include "dynarray.h"
         
void delete_array(DynamicArray *arr) {
    free(arr->data);
    arr->data = NULL;
    arr->size = 0;
    arr->capacity = 0;
}        

        