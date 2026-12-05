# Performance & Memory Guide

## 1. Time & Space Complexity

Let $n$ be the number of elements in the array, $m$ be the size of a second array (`src`), and $L$ be the length of a string.

| Category | Function(s) | Time Complexity | Extra Space | Notes |
| :--- | :--- | :--- | :--- | :--- |
| **Lifecycle** | `create_array` | $O(1)$ | $O(\text{cap})$ | Allocates initial buffer |
| | `delete_array`, `clear` | $O(n)$ | $O(1)$ | Frees each `TYPE_STRING` on the heap |
| | `reserve`, `shrink` | $O(n)$ | $O(\text{new\_cap})$ | Reallocates and copies `Item` buffer |
| | `clone` | $O(n)$ | $O(n)$ | Deep-copies all strings |
| **Insert / Update** | `add_int` | $O(1)$ amortized | $O(1)$ | $O(n)$ only when resizing capacity |
| | `add_string` | $O(L)$ amortized | $O(L)$ | Copies string onto heap; $O(n)$ on resize |
| | `add_int_at`, `add_string_at` | $O(n)$ | $O(1)$ / $O(L)$ | Shifts elements right from `index` |
| | `set_int`, `set_string` | $O(1)$ / $O(L)$ | $O(1)$ / $O(L)$ | Frees old string if overwriting `TYPE_STRING` |
| **Delete** | `pop` | $O(1)$ | $O(1)$ | Frees last element if `TYPE_STRING` |
| | `remove_at`, `remove_int`, `remove_string` | $O(n)$ | $O(1)$ | Shifts trailing elements left |
| **Query** | `get`, `is_empty`, `swap` | $O(1)$ | $O(1)$ | Direct index access |
| | `indexof_*`, `search_*`, `count_*`, `equals` | $O(n)$ | $O(1)$ | Linear scan |
| **Transform** | `concat`, `slice` | $O(m)$ | $O(m)$ | Deep-copies elements into `dest` |
| | `unique` | $O(n^2)$ | $O(1)$ | In-place deduplication, preserves order |
| | `sort_array` | $O(n \log n)$ / $O(n^2)$ | $O(1)$ | Update to match your sort implementation |
| **Functional** | `for_each`, `map` | $O(n)$ | $O(1)$ | Plus cost of user callback |
| | `filter` | $O(n)$ | $O(k)$ | $k$ = number of matched items |
| **I/O** | `save_binary`, `load_binary`, `export_json` | $O(n)$ | $O(1)$ / $O(n)$ | Linear in total bytes written/read |

---

## 2. Memory Footprint (64-bit)

* **`DynamicArray` struct:** `16 bytes` (`8` for `Item *data` + `4` for `size` + `4` for `capacity`).
* **`Item` struct:** `16 bytes` (`4` for `DataType` enum + `4` alignment padding + `8` for `union { int i; char *s; }`).
* **Per-element heap cost:**
  * `TYPE_INT`: **0 extra heap bytes** (stored directly inside `Item`).
  * `TYPE_STRING`: **`strlen(s) + 1` bytes** on the heap, plus `malloc` allocator metadata (typically 16–32 bytes per allocation).

> **Cache behavior:** Integers are contiguous in memory and cache-friendly. Strings store pointers inside the contiguous `Item` array, so scanning strings involves pointer chasing to separate heap allocations.


