#include <dynarray.h>
#include <stdio.h>

void get(DynamicArray *arr , int index){
    if(index < 0 || index > arr->size){
        perror("OUT_OF_BOUND_INDEX");
    }

    Item *item = &arr->data[index];

    if(item->type = TYPE_INT){
        printf("[%d] int: %d\n", index, item->value.i);
    }
    else if (item-> type = TYPE_STRING)
    {
        printf("[%d] string ; %c\n" , index ,item->value.i);
    }
    
    
}