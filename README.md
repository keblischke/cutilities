# C-Utilities

C-Utilities (pronounced like "cue-tilities") is a C23 library of types, containers, and
algorithms. Include the headers you need from [`include/`](include/) and link your program with
`libcutilities` when calling library functions.

| API                       | Headers                              | Reference                 |
| ------------------------- | ------------------------------------ | ------------------------- |
| [Types](#types)           | [`types/`](include/types/)           | [`byte`](#byte)           |
| [Containers](#containers) | [`containers/`](include/containers/) | [`ArrayList`](#arraylist) |

## Requirements

The Makefile targets Linux and uses the following tools and libraries.

- GNU Make
- GCC with C23 support (`-std=c23`), `gcc-ar`, and GNU Binutils
- AddressSanitizer and UndefinedBehaviorSanitizer runtimes for debug builds

## Usage

### Build the library

Run these commands from the repository root.

```sh
make                       # Build both debug libraries in lib/debug/
make release               # Build both release libraries in lib/release/
make static MODE=release   # Build only libcutilities.a
make shared MODE=release   # Build only libcutilities.so
make clean                 # Remove build/ and lib/ for all modes
```

Both `static` and `shared` default to `MODE=debug` when you omit the mode.

### Link your program

The examples assume your source file is `main.c` in the repository root. Use `-Iinclude`
so you can include headers by their path within `include/`, such as `"containers/array_list.h"`.

To link c-utilities statically, pass the archive after your source or object files.

```sh
gcc -std=c23 -Iinclude main.c lib/release/libcutilities.a -o app
```

To link dynamically, use `-L` to specify the library directory and `-lcutilities` to select
the library. The runtime search path below is relative to the executable's directory.
Keep the single quotes around `$ORIGIN/lib/release` so the shell passes it through unchanged.

```sh
gcc -std=c23 -Iinclude main.c -Llib/release -lcutilities -Wl,-rpath,'$ORIGIN/lib/release' -o app
```

For a debug build, replace `lib/release` with `lib/debug` throughout the command and add
`-fsanitize=address,undefined` when compiling and linking your program.

## Types

### byte

[`types/byte.h`](include/types/byte.h)

```c
typedef unsigned char byte;  // One addressable unit of storage (CHAR_BIT bits)
```

Use a `const byte *` to inspect the bytes of any C object. Its representation spans
`sizeof(object)` bytes.

## Containers

### ArrayList

[`containers/array_list.h`](include/containers/array_list.h)

An `ArrayList` stores a sequence of values of the same width and grows as you add elements.
Pass `sizeof(T)` as the width for values of type `T`. Size and capacity count elements.

The list owns its storage. Avoid copying an initialized list by assignment. If an element
contains a pointer, the list copies the pointer and leaves ownership of the pointed-to
resource with the caller.

Operations that return `bool` report success with `true` and failure with `false`.
The `Is*` and `Contains*` functions return the result of the query.

#### Lifetime

```c
// Create an empty list with the default capacity.
bool ArrayList_Init(ArrayList *list, size_t width);

// Create an empty list with room for capacity elements.
bool ArrayList_InitWithCapacity(ArrayList *list, size_t width, size_t capacity);

// Remove all elements and keep the storage for reuse.
bool ArrayList_Clear(ArrayList *list);

// Release the storage. Initialize the list again before reuse.
bool ArrayList_Free(ArrayList *list);
```

#### Element access and insertion

Indices start at zero. Pass the address of one complete element as `in` or `out`.

```c
// Copy the element at index into out.
bool ArrayList_Get(const ArrayList *list, size_t index, void *out);

// Replace the element at index with a copy of in.
bool ArrayList_Set(ArrayList *list, size_t index, const void *in);

// Append a copy of in.
bool ArrayList_Push(ArrayList *list, const void *in);

// Insert before index, or append when index equals the size.
bool ArrayList_Insert(ArrayList *list, size_t index, const void *in);
```

#### Removal

Pass `NULL` for `out` to discard the removed value. All three functions return `false`
when the element can't be removed.

```c
// Remove the last element and optionally copy it into out.
bool ArrayList_Pop(ArrayList *list, void *out);

// Remove the element at index and preserve the order of the remaining elements.
bool ArrayList_Remove(ArrayList *list, size_t index, void *out);

// Remove the element at index and fill the gap with the last element.
bool ArrayList_RemoveUnordered(ArrayList *list, size_t index, void *out);
```

#### Size and state

```c
size_t ArrayList_GetWidth(const ArrayList *list);     // Bytes per element
size_t ArrayList_GetSize(const ArrayList *list);      // Number of stored elements
size_t ArrayList_GetCapacity(const ArrayList *list);  // Total slots, including occupied ones

bool ArrayList_IsValid(const ArrayList *list);        // Is the list state consistent?
bool ArrayList_IsEmpty(const ArrayList *list);        // Is the size zero?
bool ArrayList_IsFull(const ArrayList *list);         // Does the size equal the capacity?
```

#### Search

```c
// Return true if an element matches every byte of in, including padding.
bool ArrayList_Contains(const ArrayList *list, const void *in);

// Return true if equals(stored_element, in) reports a match.
bool ArrayList_ContainsWith(const ArrayList *list,
                            const void *in,
                            bool (*equals)(const void *a, const void *b));
```

Use `ArrayList_ContainsWith` to compare selected fields of a struct or the contents of
strings. For a list of pointers, each argument to `equals` points to a pointer.

#### Capacity

```c
// Ensure room for at least capacity elements in total. Keep all existing elements.
bool ArrayList_Reserve(ArrayList *list, size_t capacity);

// Release unused slots so capacity equals size.
bool ArrayList_Shrink(ArrayList *list);

// Set the exact capacity. A smaller capacity discards elements beyond the new limit.
bool ArrayList_SetCapacity(ArrayList *list, size_t capacity);
```
