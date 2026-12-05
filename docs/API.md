# DynamicArray API Reference

Complete reference for all data structures, function pointers, and functions in `include/dynarray.h`.

---

## Data Types

```c
typedef enum {
    TYPE_INT,
    TYPE_STRING
} DataType;

typedef struct {
    DataType type;
    union {
        int i;
        char *s;
    } value;
} Item;

typedef struct {
    Item *data;
    int size;
    int capacity;
} DynamicArray;

typedef void (*ItemCallback)(const Item *item);
typedef int  (*ItemPredicate)(const Item *item);
typedef void (*ItemTransform)(Item *item);
```

| Type | Description |
| :--- | :--- |
| `DataType` | Tag identifying whether an `Item` stores an `int` (`TYPE_INT`) or a heap-allocated `char *` (`TYPE_STRING`). |
| `Item` | Single element containing a `type` tag and a `value` union (`value.i` or `value.s`). |
| `DynamicArray` | Container holding the element buffer (`data`), current element count (`size`), and allocated slots (`capacity`). |
| `ItemCallback` | Read-only function pointer passed to `for_each`. |
| `ItemPredicate` | Test function pointer passed to `filter`. Returns non-zero (`1`) to keep an item, `0` to skip it. |
| `ItemTransform` | In-place modifier function pointer passed to `map`. |

---

## 1. Memory & Lifecycle

### `create_array`
```c
void create_array(DynamicArray *arr, int initial_capacity);
```
Initializes a `DynamicArray` and allocates memory for `initial_capacity` items.
* **`arr`**: Pointer to an uninitialized `DynamicArray`.
* **`initial_capacity`**: Starting number of slots to allocate.
* **Returns**: `void`. Sets `size` to `0` and `capacity` to `initial_capacity` (or `data = NULL` if allocation fails).

### `delete_array`
```c
void delete_array(DynamicArray *arr);
```
Frees every heap-allocated `TYPE_STRING` inside the array, frees `arr->data`, and resets `data`, `size`, and `capacity` to `NULL`/`0`.
* **`arr`**: Pointer to the `DynamicArray` to destroy.
* **Returns**: `void`.

### `reserve`
```c
int reserve(DynamicArray *arr, size_t new_cap);
```
Increases allocated capacity to at least `new_cap` without changing `size`. Does nothing if `capacity` is already greater than or equal to `new_cap`.
* **`arr`**: Pointer to the `DynamicArray`.
* **`new_cap`**: Minimum capacity to allocate.
* **Returns**: `1` on success, `0` on invalid input or allocation failure.

### `shrink`
```c
int shrink(DynamicArray *arr);
```
Reduces `capacity` to match `size`, freeing unused trailing memory.
* **`arr`**: Pointer to the `DynamicArray`.
* **Returns**: `1` on success, `0` on failure.

### `clear`
```c
size_t clear(DynamicArray *arr);
```
Removes all elements and frees all stored strings while keeping the underlying `data` buffer allocated for reuse (`size` becomes `0`).
* **`arr`**: Pointer to the `DynamicArray`.
* **Returns**: Number of elements removed.

### `clone`
```c
int clone(DynamicArray *dest, const DynamicArray *src);
```
Creates a full deep copy of `src` into an uninitialized `dest` (allocates fresh copies of all `TYPE_STRING` elements).
* **`dest`**: Pointer to the destination `DynamicArray` (must not be the same as `src`).
* **`src`**: Pointer to the source `DynamicArray`.
* **Returns**: `1` on success, `0` on failure.

---

## 2. Adding & Updating Elements

### `add_int`
```c
void add_int(DynamicArray *arr, int num);
```
Appends an integer to the end of the array, resizing automatically if needed.
* **`arr`**: Pointer to the `DynamicArray`.
* **`num`**: Integer value to append.
* **Returns**: `void`.

### `add_string`
```c
void add_string(DynamicArray *arr, const char *str);
```
Appends a heap-allocated copy of `str` to the end of the array, resizing automatically if needed.
* **`arr`**: Pointer to the `DynamicArray`.
* **`str`**: Null-terminated string to copy and append.
* **Returns**: `void`.

### `add_int_at`
```c
void add_int_at(DynamicArray *arr, int index, int num);
```
Inserts an integer at `index`, shifting existing elements at `index` and above to the right.
* **`arr`**: Pointer to the `DynamicArray`.
* **`index`**: Target insertion index (`0` to `arr->size`).
* **`num`**: Integer value to insert.
* **Returns**: `void`.

### `add_string_at`
```c
void add_string_at(DynamicArray *arr, int index, const char *str);
```
Inserts a heap-allocated copy of `str` at `index`, shifting existing elements to the right.
* **`arr`**: Pointer to the `DynamicArray`.
* **`index`**: Target insertion index (`0` to `arr->size`).
* **`str`**: Null-terminated string to copy and insert.
* **Returns**: `void`.

### `set_int`
```c
void set_int(DynamicArray *arr, int index, int nb);
```
Overwrites the element at `index` with an integer. Frees the previous string if the slot held a `TYPE_STRING`.
* **`arr`**: Pointer to the `DynamicArray`.
* **`index`**: Index of the element to replace (`0` to `arr->size - 1`).
* **`nb`**: New integer value.
* **Returns**: `void`.

### `set_string`
```c
void set_string(DynamicArray *arr, int index, const char *str);
```
Overwrites the element at `index` with a heap-allocated copy of `str`. Frees the previous string if the slot held a `TYPE_STRING`.
* **`arr`**: Pointer to the `DynamicArray`.
* **`index`**: Index of the element to replace (`0` to `arr->size - 1`).
* **`str`**: New null-terminated string.
* **Returns**: `void`.

---

## 3. Removing Elements

### `remove_at`
```c
int remove_at(DynamicArray *arr, int index);
```
Removes the element at `index`, frees its string if `TYPE_STRING`, and shifts trailing elements left.
* **`arr`**: Pointer to the `DynamicArray`.
* **`index`**: Index of the element to remove (`0` to `arr->size - 1`).
* **Returns**: `1` on success, `0` if `arr` is `NULL` or `index` is out of bounds.

### `remove_int`
```c
int remove_int(DynamicArray *arr, int val);
```
Removes the first `TYPE_INT` element equal to `val`.
* **`arr`**: Pointer to the `DynamicArray`.
* **`val`**: Integer value to find and remove.
* **Returns**: `1` if found and removed, `0` otherwise.

### `remove_string`
```c
int remove_string(DynamicArray *arr, const char *str);
```
Removes the first `TYPE_STRING` element matching `str` (via `strcmp`) and frees its memory.
* **`arr`**: Pointer to the `DynamicArray`.
* **`str`**: Null-terminated string to find and remove.
* **Returns**: `1` if found and removed, `0` otherwise.

### `pop`
```c
void pop(DynamicArray *arr);
```
Removes the last element in the array and frees its string if `TYPE_STRING`.
* **`arr`**: Pointer to the `DynamicArray`.
* **Returns**: `void`.

---

## 4. Access & Display

### `get`
```c
void get(DynamicArray *arr, int index);
```
Displays the element at `index` (or reports an out-of-bounds index).
* **`arr`**: Pointer to the `DynamicArray`.
* **`index`**: Index of the element to access (`0` to `arr->size - 1`).
* **Returns**: `void`.

### `is_empty`
```c
int is_empty(DynamicArray *arr);
```
Checks whether the array contains zero elements.
* **`arr`**: Pointer to the `DynamicArray`.
* **Returns**: `1` if empty (or `NULL`), `0` if it contains at least one element.

### `print_array`
```c
void print_array(DynamicArray *arr);
```
Prints all elements in the array to `stdout` in sequence.
* **`arr`**: Pointer to the `DynamicArray`.
* **Returns**: `void`.

---

## 5. Searching, Counting & Comparison

### `indexof_int`
```c
int indexof_int(DynamicArray *arr, int nb);
```
Finds the index of the first `TYPE_INT` element equal to `nb`.
* **`arr`**: Pointer to the `DynamicArray`.
* **`nb`**: Integer value to locate.
* **Returns**: Zero-based index if found, or `-1` if not found.

### `indexof_string`
```c
int indexof_string(DynamicArray *arr, const char *str);
```
Finds the index of the first `TYPE_STRING` element matching `str`.
* **`arr`**: Pointer to the `DynamicArray`.
* **`str`**: Null-terminated string to locate.
* **Returns**: Zero-based index if found, or `-1` if not found.

### `search_int`
```c
int search_int(DynamicArray *arr, int target);
```
Searches the array for an integer value.
* **`arr`**: Pointer to the `DynamicArray`.
* **`target`**: Integer value to search for.
* **Returns**: Index (or match status) if found, `-1` or `0` if absent.

### `search_str`
```c
int search_str(DynamicArray *arr, const char *target);
```
Searches the array for a string value.
* **`arr`**: Pointer to the `DynamicArray`.
* **`target`**: Null-terminated string to search for.
* **Returns**: Index (or match status) if found, `-1` or `0` if absent.

### `count_int`
```c
int count_int(const DynamicArray *arr, int val);
```
Counts how many `TYPE_INT` elements equal `val`.
* **`arr`**: Pointer to the `DynamicArray`.
* **`val`**: Integer value to count.
* **Returns**: Number of matching elements (`0` if none or `arr` is `NULL`).

### `count_string`
```c
int count_string(const DynamicArray *arr, const char *str);
```
Counts how many `TYPE_STRING` elements match `str`.
* **`arr`**: Pointer to the `DynamicArray`.
* **`str`**: Null-terminated string to count.
* **Returns**: Number of matching elements (`0` if none or invalid input).

### `equals`
```c
int equals(const DynamicArray *arr1, const DynamicArray *arr2);
```
Compares two arrays element-by-element for identical size, types, and values in the same order.
* **`arr1`**: Pointer to the first `DynamicArray`.
* **`arr2`**: Pointer to the second `DynamicArray`.
* **Returns**: `1` if equal, `0` otherwise.

---

## 6. Manipulation & Ordering

### `sort_array`
```c
void sort_array(DynamicArray *arr);
```
Sorts the elements of the array in-place.
* **`arr`**: Pointer to the `DynamicArray`.
* **Returns**: `void`.

### `swap`
```c
int swap(DynamicArray *arr, int index_f, int index_t);
```
Exchanges the elements at `index_f` and `index_t` in-place.
* **`arr`**: Pointer to the `DynamicArray`.
* **`index_f`**: First element index.
* **`index_t`**: Second element index.
* **Returns**: `1` on success, `0` if `arr` is `NULL` or either index is out of bounds.

### `concat`
```c
int concat(DynamicArray *dest, const DynamicArray *src);
```
Appends deep copies of all elements from `src` onto the end of `dest`.
* **`dest`**: Pointer to the destination `DynamicArray`.
* **`src`**: Pointer to the source `DynamicArray`.
* **Returns**: `1` on success, `0` on failure.

### `slice`
```c
int slice(DynamicArray *dest, const DynamicArray *src, int start, int end);
```
Populates an uninitialized `dest` with deep copies of elements from `src` in the half-open range `[start, end)` (`start` inclusive, `end` exclusive).
* **`dest`**: Pointer to the destination `DynamicArray` (must not be `src`).
* **`src`**: Pointer to the source `DynamicArray`.
* **`start`**: Starting index (inclusive, must be at least `0`).
* **`end`**: Ending index (exclusive, must be at least `start` and at most `src->size`).
* **Returns**: `1` on success, `0` on invalid bounds or allocation failure.

### `unique`
```c
int unique(DynamicArray *arr);
```
Removes duplicate elements in-place while preserving the order of first appearance, freeing any dropped `TYPE_STRING` allocations.
* **`arr`**: Pointer to the `DynamicArray`.
* **Returns**: Number of duplicate elements removed.

---

## 7. Functional Helpers

### `for_each`
```c
void for_each(const DynamicArray *arr, ItemCallback callback);
```
Invokes `callback(&arr->data[i])` on every element from `0` to `size - 1`.
* **`arr`**: Pointer to the `DynamicArray`.
* **`callback`**: Function of type `void (*)(const Item *item)`.
* **Returns**: `void`.

### `filter`
```c
int filter(DynamicArray *dest, const DynamicArray *src, ItemPredicate predicate);
```
Populates an uninitialized `dest` with deep copies of every element in `src` for which `predicate(item)` returns non-zero.
* **`dest`**: Pointer to the destination `DynamicArray` (must not be `src`).
* **`src`**: Pointer to the source `DynamicArray`.
* **`predicate`**: Function of type `int (*)(const Item *item)`.
* **Returns**: `1` on success, `0` on invalid input or allocation failure.

### `map`
```c
void map(DynamicArray *arr, ItemTransform transform);
```
Applies `transform(&arr->data[i])` to every element in-place. If a transform replaces a `TYPE_STRING` pointer with a newly allocated string, it must `free` the old `item->value.s` first.
* **`arr`**: Pointer to the `DynamicArray`.
* **`transform`**: Function of type `void (*)(Item *item)`.
* **Returns**: `void`.

---

## 8. File I/O & Serialization

### `save_binary`
```c
int save_binary(const DynamicArray *arr, const char *filename);
```
Serializes `arr->size`, each element's `DataType`, and its raw value (integers as `int`; strings as a `size_t` length prefix followed by raw bytes) to a binary file.
* **`arr`**: Pointer to the `DynamicArray` to save.
* **`filename`**: Output file path.
* **Returns**: `1` on success, `0` if the file cannot be opened or a write error occurs.

### `load_binary`
```c
int load_binary(DynamicArray *arr, const char *filename);
```
Reads a binary file created by `save_binary` and reconstructs all elements into an uninitialized `DynamicArray`.
* **`arr`**: Pointer to an uninitialized `DynamicArray` to populate.
* **`filename`**: Input binary file path.
* **Returns**: `1` on success, `0` if the file cannot be opened, is corrupted, or allocation fails (automatically cleans up partial allocations on error).

### `export_json`
```c
int export_json(const DynamicArray *arr, const char *filename);
```
Writes the array to disk as a formatted JSON array (escaping `"`, `\`, `\n`, and `\t` inside strings; writing `NULL` strings as `null`).
* **`arr`**: Pointer to the `DynamicArray` to export.
* **`filename`**: Output `.json` file path.
* **Returns**: `1` on success, `0` if `arr`/`filename` is `NULL` or the file cannot be opened.