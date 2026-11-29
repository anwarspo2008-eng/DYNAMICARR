#include <stdlib.h>
#include <dynarray.h>

void add_int_at(DynamicArray *arr, int index , int num){
    if (index < 0 || index >arr->size){
        return;
    }
    if (arr->size == arr->capacity){
        arr->capacity *=2;
        arr->data =  realloc(arr->data, arr->capacity *sizeof(Item));
    }
    for (int i = arr->size; i>index ; i--){
        arr->data[i] = arr->data[i-1];
    }
    arr->data[index].type = TYPE_INT;
    arr->data[index].value.i = num;
    arr->size++;
}