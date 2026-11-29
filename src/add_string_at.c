#include <stdlib.h>
#include <string.h>
#include <dynarray.h>

void add_string_at(DynamicArray *arr,int index,const char *str){
    if (index < 0 || index > arr->size){
        return;
    }
    if (arr->size == arr->capacity){
        arr->capacity *=2 ;
        arr->data = realloc(arr->data, arr->capacity *sizeof(Item));
    }
    for(int i = arr->size ; i > index ; i--){
        arr->data[i] = arr->data[i-1];
    }
    char *copy = malloc(strlen(str) + 1);
    strcpy(copy , str);
    arr->data[index].type = TYPE_STRING;
    arr->data[index].value.s=copy;
    arr->size++;
}