#include <stdlib.h>
#include <dynarray.h>

int  remove_at(DynamicArray *arr, int index) {
    if (index < 0 || index >= arr->size) {
        return 0;
    }
    if (arr->data[index].type == TYPE_STRING) {
        free(arr->data[index].value.s);
        return 1;
    }
    for (int i = index; i < arr->size - 1; i++) {
        arr->data[i] = arr->data[i + 1];
    }
    arr->size--;
}
