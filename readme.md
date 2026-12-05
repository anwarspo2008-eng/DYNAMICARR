# DynamicArray

A lightweight, mixed-type dynamic array library in C supporting `int` and heap-allocated `char *` elements.

## Features

* **Memory Management:** Automatic resizing, pre-allocation (`reserve`), shrinking (`shrink`), deep cloning (`clone`), and safe cleanup (`clear`, `delete_array`).
* **Manipulation:** Append, insert at index, overwrite, pop, remove by index or value, swap, concatenate, slice, sort, and deduplicate (`unique`).
* **Query & Comparison:** Index lookup, search, counting, and deep equality comparison (`equals`).
* **Functional Helpers:** `for_each`, `filter`, and `map` via function pointers.
* **Serialization & Export:** Native binary save/load (`save_binary`, `load_binary`) and formatted JSON export (`export_json`).

## Project Structure

```text
.
├── include/
│   └── dynarray.h      # Public header
├── src/                # Library source files
├── test/               # Test suite
├── docs/
│   ├── API.md          # Full API reference
│   └── PERFORMANCE.md  # Time and space complexity
└── Makefile            # Build and test automation
```

## Build & Test

Requires `gcc` and `make` (Linux, macOS, WSL, or MinGW/MSYS2).

```bash
make        # Build the static library (lib/libdynamicarr.a)
make run    # Build the library and run the test suite
make clean  # Remove generated build artifacts
```

## Quick Start

Include `dynarray.h` in your C file:

```c
#include <stdio.h>
#include "dynarray.h"

int main(void) {
    DynamicArray arr;
    create_array(&arr, 4);

    // Add mixed types
    add_int(&arr, 10);
    add_string(&arr, "hello");
    add_int(&arr, 42);
    print_array(&arr);

    // Save to disk
    save_binary(&arr, "data.bin");
    export_json(&arr, "data.json");

    // Free all allocated memory
    delete_array(&arr);
    return 0;
}
```

Compile and link against `libdynamicarr.a` (keep `-ldynamicarr` **after** your `.c` file):

```bash
gcc main.c -Iinclude -Llib -ldynamicarr -o app
./app
```

> **Using a pre-built release?** Extract the `.zip` archive into your project directory and run the same `gcc` command above.

## Documentation

* [API Reference](docs/API.md) — Data structures, function signatures, parameters, and return values.
* [Performance](docs/PERFORMANCE.md) — Time and space complexity breakdown.

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.