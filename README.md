# DynamicArray (C)

A lightweight, mixed-type dynamic array library written in C. It supports storing both integers (`TYPE_INT`) and heap-allocated strings (`TYPE_STRING`) in the same resizable container, with automatic memory management, deep cloning, sorting, and binary search.

---

## Project Structure

```text
dynamic/
├── include/
│   └── dynarray.h      # Struct definitions and function prototypes
└── src/                # Library source files
```

---

## Build & Usage

mingw32-make          # Compiles src/*.c into bin/app.exe
mingw32-make run      # Builds (if needed) and runs bin/app.exe
mingw32-make clean    # Removes the bin/ directory
mingw32-make rebuild  # Cleans and rebuilds from scratch


## Function Reference & Roadmap

### Lifecycle & Memory Management

| Function | Status | Description |
| :--- | :---: | :--- |
| `create_array(arr, initial_capacity);` | **Yes** | Initializes the dynamic array and allocates memory for the initial capacity. |
| `delete_array(arr);` | **Yes** | Frees all heap-allocated strings, releases the internal buffer, and resets the struct. |
| `shrink(arr);` | **Yes** | Reduces the array's allocated capacity to match its current size, returning the number of freed slots. |
| `clear(arr);` | **Yes** | Removes all elements and frees all string memory while keeping the allocated capacity; returns bytes freed. |
| `clone(dest, src);` | **Yes** | Creates a full deep copy of `src` into `dest` (allocating independent copies of all strings). |
| `reserve(arr, new_cap);` | **No** | Pre-allocates capacity up front to avoid repeated `realloc()` calls during bulk insertions. |

### Insertion & Modification

| Function | Status | Description |
| :--- | :---: | :--- |
| `add_int(arr, num);` | **Yes** | Appends an integer to the end of the array, resizing automatically if full. |
| `add_string(arr, str);` | **Yes** | Duplicates a string onto the heap and appends it to the end of the array. |
| `add_int_at(arr, index, num);` | **Yes** | Inserts an integer at the specified index, shifting subsequent elements right. |
| `add_string_at(arr, index, str);` | **Yes** | Inserts a heap-allocated copy of a string at the specified index, shifting subsequent elements right. |
| `set_int(arr, index, nb);` | **Yes** | Replaces the value at `index` with a new integer (frees existing string memory if needed). |
| `set_string(arr, index, str);` | **Yes** | Replaces the value at `index` with a new string copy (frees old string memory if needed). |
| `remove_at(arr, index);` | **Yes** | Removes the element at `index`, frees it if it is a string, and shifts remaining elements left. |
| `pop(arr);` | **Yes** | Removes the last element in the array (freeing string memory if applicable). |
| `reverse(arr);` | **No** | Reverses all elements in the array in-place. |
| `swap(arr, idx1, idx2);` | **No** | Swaps the elements located at `idx1` and `idx2`. |
| `concat(dest, src);` | **No** | Deep-copies and appends all elements from `src` onto the end of `dest`. |
| `slice(dest, src, start, end);` | **No** | Extracts a deep-copied sub-array from `start` index to `end` index into `dest`. |
| `remove_int(arr, val);` | **No** | Finds and removes the first occurrence of the specified integer. |
| `remove_string(arr, str);` | **No** | Finds and removes the first occurrence of the specified string. |
| `unique(arr);` | **No** | Removes duplicate integers and strings from the array while freeing removed string memory. |

### Access, Search & Sorting

| Function | Status | Description |
| :--- | :---: | :--- |
| `get(arr, index);` | **Yes** | Prints or retrieves the item at the specified index with bounds checking. |
| `is_empty(arr);` | **Yes** | Returns `1` if the array has no elements (`size == 0`), otherwise `0`. |
| `print_array(arr);` | **Yes** | Displays all elements currently stored in the array. |
| `indexof_int(arr, nb);` | **Yes** | Linear search that returns the first index of `nb`, or `-1` if not found. |
| `indexof_string(arr, str);` | **Yes** | Linear search that returns the first index of `str`, or `-1` if not found. |
| `sort_array(arr);` | **Yes** | Sorts the array in-place using `qsort()`: integers first (ascending), then strings (alphabetical). |
| `search_int(arr, target);` | **Yes** | Binary search ($O(\log n)$) for an integer on a sorted array; returns index or `-1`. |
| `search_str(arr, target);` | **Yes** | Binary search ($O(\log n)$) for a string on a sorted array; returns index or `-1`. |
| `equals(arr1, arr2);` | **No** | Compares two arrays element-by-element; returns `1` if identical in size, types, and values. |
| `count_int(arr, val);` | **No** | Counts how many times a given integer appears in the array. |
| `count_string(arr, str);` | **No** | Counts how many times a given string appears in the array. |

### Functional Utilities

| Function | Status | Description |
| :--- | :---: | :--- |
| `for_each(arr, callback);` | **No** | Executes a user-defined callback function on every element in the array. |
| `filter(dest, src, predicate);` | **No** | Populates `dest` with deep copies of items from `src` that satisfy a predicate function. |
| `map(arr, transform);` | **No** | Transforms elements in-place using a user-supplied function pointer. |

### Persistence & Serialization

| Function | Status | Description |
| :--- | :---: | :--- |
| `save_binary(arr, filename);` | **No** | Serializes the array's types and values to a binary file on disk. |
| `load_binary(arr, filename);` | **No** | Loads and reconstructs a `DynamicArray` from a saved binary file. |
| `export_json(arr, filename);` | **No** | Exports the mixed-type array as a formatted JSON array file. |

---

## Quick Example

```c
#include <stdio.h>
#include "dynarray.h"

int main(void) {
    DynamicArray arr, copy;
    create_array(&arr, 4);

    add_int(&arr, 30);
    add_string(&arr, "banana");
    add_int(&arr, 10);
    add_string(&arr, "apple");

    clone(&copy, &arr);

    sort_array(&arr);
    print_array(&arr); // [10, 30, "apple", "banana"]

    printf("Found 30 at index: %d\n", search_int(&arr, 30));
    printf("Found \"apple\" at index: %d\n", search_str(&arr, "apple"));

    delete_array(&arr);
    delete_array(&copy);
    return 0;
}
```