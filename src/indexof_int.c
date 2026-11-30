#include "dynarray.h"
            
int indexof_int(DynamicArray *arr , int nb){
    for(int i = 0 ; i <= arr->size ; i++){
        if(arr->data[i].type = TYPE_INT && arr->data[i].value.i == nb){
            return i;
        }   
    }       
    return -1;
}       