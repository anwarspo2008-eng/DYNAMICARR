#include <stdlib.h>
#include "dynarray.h"

int swap(DynamicArray *arr,int index_f , int index_t){
    if (arr == NULL || arr->data == NULL){
        return 0;
    }
    if (index_f < 0 || index_t < 0 || index_f >= arr->size || index_t >= arr->size){
        return 0;
    }
    if (index_f == index_t){
        return 1;
    }

    Item temp =  arr->data[index_f];
    arr->data[index_f] = arr->data[index_f];
    arr->data[index_t] = temp;
    return 1;
}