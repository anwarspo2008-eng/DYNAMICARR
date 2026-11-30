#include <stdlib.h>
#include "dynarray.h"

void pop(DynamicArray *arr){
    if (arr ->size == 0){
        return;
    }    
    if (arr ->data[arr->size - 1].type =  TYPE_STRING){
            free(arr->data[arr->size -1].value.s);
    }
    arr -> size--;
}