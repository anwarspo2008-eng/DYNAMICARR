#include <dynarray.h>


int is_empty(DynamicArray *arr){
    if (arr ->size == 0 ){
        return 0;
    }
    else{
        return 1;
    }
}
