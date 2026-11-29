#include <stdlib.h>
#include "dynarray.h"

void add_int(DynamicArray *arr , int nb){
        if(arr->size == arr->capacity){
            arr->capacity *=2;
            arr->data = realloc(arr->data , arr->capacity *sizeof(Item));
        }
        arr->data[arr->size].type = TYPE_INT;
        arr->data[arr->size].value.i = nb;
        arr->size++;
}