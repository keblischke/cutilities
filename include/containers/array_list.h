/**
 * @file include/containers/array_list.h
 * @brief Declares a dynamically sized array of fixed-width elements.
 */

#ifndef CUTILITIES_CONTAINERS_ARRAY_LIST_H
#define CUTILITIES_CONTAINERS_ARRAY_LIST_H

#include <stddef.h>

#include "types/byte.h"

/**
 * @brief A contiguous, growable array that owns its element buffer.
 *
 * Initialize the list with the size of one element in bytes. The size of the list counts
 * stored elements, while its capacity counts all available slots, including occupied ones.
 *
 * @warning Treat the fields as internal. Copying an initialized `ArrayList` by assignment
 * shares the buffer and can lead to a double free. Operations that reallocate the buffer
 * invalidate pointers into it.
 *
 * ```c
 * #include "containers/array_list.h"
 *
 * ArrayList numbers;
 * if (ArrayList_Init(&numbers, sizeof(int))) {
 *     int value = 42;
 *     if (ArrayList_Push(&numbers, &value)) {
 *         int first;
 *         ArrayList_Get(&numbers, 0, &first);
 *     }
 *     ArrayList_Free(&numbers);
 * }
 * ```
 */
typedef struct
{
    byte *Cutilities_ArrayList_Data;      /**< Owned buffer for contiguous element storage. */
    size_t Cutilities_ArrayList_Width;    /**< Number of bytes in one element. */
    size_t Cutilities_ArrayList_Size;     /**< Number of elements currently stored. */
    size_t Cutilities_ArrayList_Capacity; /**< Number of element slots in the buffer. */
} ArrayList;

/**
 * @brief Initializes an empty list with the default initial capacity.
 *
 * Use `ArrayList_InitWithCapacity()` to specify the initial number of slots explicitly.
 * Release an existing list with `ArrayList_Free()` before initializing it again.
 *
 * @param[out] list Destination for the new list.
 * @param[in] width Size of one element in bytes, typically `sizeof(T)` for element type `T`.
 * @return `true` on success, or `false` if list is `NULL`, `width` is zero or storage cannot be
 *         allocated.
 */
bool ArrayList_Init(ArrayList *list, size_t width);

/**
 * @brief Initializes an empty list with a specified capacity.
 *
 * The initial size is zero. Reserving slots does not create elements. A successful
 * initialization allows `capacity` elements to be appended without growing the buffer.
 *
 * @param[out] list Destination for the new list, which must own no existing buffer.
 * @param[in] width Size of one element in bytes. Must be greater than zero.
 * @param[in] capacity Initial number of element slots.
 * @return `true` on success, or `false` if the arguments are invalid, the required byte
 *         count overflows `size_t` or allocation fails.
 */
bool ArrayList_InitWithCapacity(ArrayList *list, size_t width, size_t capacity);

/**
 * @brief Copies the element at a given index into caller-provided storage.
 *
 * The element remains in the list. Modifying the copy leaves the stored bytes unchanged.
 *
 * @param[in] list Initialized list to read.
 * @param[in] index Zero-based index strictly below the current size.
 * @param[out] out Destination with room for one complete element.
 * @return `true` if the element was copied, or `false` if the list, `index` or `out` is invalid.
 */
bool ArrayList_Get(const ArrayList *list, size_t index, void *out);

/**
 * @brief Replaces the element at a given index without changing the list size.
 *
 * The previous value is overwritten. Use `ArrayList_Push()` to add an element at the end.
 *
 * @param[in,out] list Initialized list to modify.
 * @param[in] index Zero-based index strictly below the current size.
 * @param[in] in Address of the replacement element to copy.
 * @return `true` if the element was replaced, or `false` if the list, `index` or `in` is invalid.
 */
bool ArrayList_Set(ArrayList *list, size_t index, const void *in);

/**
 * @brief Appends a copy of an element to the end of the list.
 *
 * The new element occupies the index equal to the previous size. The list grows its
 * buffer if necessary and increases its size by one on success.
 *
 * @param[in,out] list Initialized list to extend.
 * @param[in] in Address of the element to copy.
 * @return `true` on success, or `false` if an argument is invalid or the buffer cannot grow.
 */
bool ArrayList_Push(ArrayList *list, const void *in);

/**
 * @brief Inserts a copy of an element at a given position.
 *
 * Elements at and after the insertion point move one slot toward the end. Inserting at
 * the current size appends the element. The buffer grows if necessary.
 *
 * @param[in,out] list Initialized list to extend.
 * @param[in] index Zero-based insertion position from zero through the current size.
 * @param[in] in Address of the element to copy.
 * @return `true` on success, or `false` if an argument is invalid or the buffer cannot grow.
 */
bool ArrayList_Insert(ArrayList *list, size_t index, const void *in);

/**
 * @brief Removes the last element.
 *
 * On success the size decreases by one. All remaining indices stay the same.
 *
 * @param[in,out] list Initialized list to shorten.
 * @param[out] out Destination for one removed element, or `NULL` to discard the value.
 * @return `true` if an element was removed, or `false` if the list is empty or an argument
 *         is invalid.
 */
bool ArrayList_Pop(ArrayList *list, void *out);

/**
 * @brief Removes an element while preserving the order of the remaining elements.
 *
 * Each subsequent element moves one slot toward the beginning. Removing the first
 * element therefore moves all remaining elements. See `ArrayList_RemoveUnordered()`
 * when the order of the remaining elements is unimportant.
 *
 * @param[in,out] list Initialized list to shorten.
 * @param[in] index Zero-based index strictly below the current size.
 * @param[out] out Destination for one removed element, or `NULL` to discard the value.
 * @return `true` if an element was removed, or `false` if the list is empty or an argument
 *         is invalid.
 */
bool ArrayList_Remove(ArrayList *list, size_t index, void *out);

/**
 * @brief Removes an element by filling its slot with the last element.
 *
 * Removing the last element only decreases the size. Otherwise the former last element
 * takes the removed index, which can change the order. At most one element moves
 * regardless of the list size. See `ArrayList_Remove()` to preserve order.
 *
 * @param[in,out] list Initialized list to shorten.
 * @param[in] index Zero-based index strictly below the current size.
 * @param[out] out Destination for one removed element, or `NULL` to discard the value.
 * @return `true` if an element was removed, or `false` if the list is empty or an argument
 *         is invalid.
 */
bool ArrayList_RemoveUnordered(ArrayList *list, size_t index, void *out);

/**
 * @brief Returns the size of a single element in bytes.
 *
 * The width is fixed at initialization and remains the same after `ArrayList_Clear()`.
 *
 * @param[in] list Initialized list to inspect.
 * @return Number of bytes copied for one element.
 */
size_t ArrayList_GetWidth(const ArrayList *list);

/**
 * @brief Returns the number of stored elements.
 *
 * This count excludes unused slots and is the next index for an append operation.
 *
 * @param[in] list Initialized list to inspect.
 * @return Current element count, or zero for an empty list.
 */
size_t ArrayList_GetSize(const ArrayList *list);

/**
 * @brief Returns the total number of allocated element slots.
 *
 * Subtract `ArrayList_GetSize()` from this value to obtain the number of unused slots.
 *
 * @param[in] list Initialized list to inspect.
 * @return Number of elements the buffer can hold without growing.
 */
size_t ArrayList_GetCapacity(const ArrayList *list);

/**
 * @brief Checks the internal consistency of a list.
 *
 * Checks include a nonzero element width, a size no greater than the capacity and a
 * buffer consistent with the capacity. This check cannot establish that a pointer
 * still refers to a live allocation.
 *
 * @param[in] list Pointer to a list with defined field values, or `NULL`.
 * @return `true` if the list is consistent, or `false` for a null pointer or invalid state.
 */
bool ArrayList_IsValid(const ArrayList *list);

/**
 * @brief Checks whether the list contains any elements.
 *
 * An empty list can still have storage reserved for future elements.
 *
 * @param[in] list Initialized list to inspect.
 * @return `true` if the size is zero, or `false` otherwise.
 */
bool ArrayList_IsEmpty(const ArrayList *list);

/**
 * @brief Checks whether all available slots are occupied.
 *
 * Appending to a full list requires the buffer to grow.
 *
 * @param[in] list Initialized list to inspect.
 * @return `true` if the size equals the capacity, or `false` otherwise.
 */
bool ArrayList_IsFull(const ArrayList *list);

/**
 * @brief Searches for an element with the same byte representation as the input.
 *
 * The search compares all bytes of each element, including any padding. Two structures
 * with equal fields can have different padding bytes. Use `ArrayList_ContainsWith()` to
 * compare individual fields or values referenced by pointers.
 *
 * @param[in] list Initialized list to search.
 * @param[in] in Address of one complete element to compare against.
 * @return `true` if a byte-for-byte match exists, or `false` otherwise.
 */
bool ArrayList_Contains(const ArrayList *list, const void *in);

/**
 * @brief Searches for an element using a caller-supplied equality predicate.
 *
 * The search stops at the first match. The predicate receives pointers to the stored
 * element and the search value. Both pointers refer to objects of the element type.
 * For a list of pointers, each argument points to a pointer.
 *
 * @param[in] list Initialized list to search.
 * @param[in] in Address of the search value.
 * @param[in] equals Function returning `true` when its two arguments compare equal.
 * @return `true` if the predicate reports a match, or `false` otherwise.
 */
bool ArrayList_ContainsWith(const ArrayList *list,
                            const void *in,
                            bool (*equals)(const void *a, const void *b));

/**
 * @brief Changes the capacity to exactly the requested number of slots.
 *
 * Growing the buffer leaves the size unchanged. On success the new size is the smaller
 * of the previous size and the requested capacity. Retained elements keep their order.
 *
 * @warning If `capacity` is smaller than the current size, all elements at indices greater
 * than or equal to `capacity` are discarded. For example, reducing a five-element list to
 * capacity three keeps only elements `0`, `1` and `2`. Release any resources owned by discarded
 * elements before shrinking the buffer.
 *
 * @param[in,out] list Initialized list to resize.
 * @param[in] capacity Desired total number of element slots.
 * @return `true` on success, or `false` if the list is invalid, the required byte count
 *         overflows `size_t` or the buffer cannot be resized.
 * @see `ArrayList_Reserve()`, `ArrayList_Shrink()`
 */
bool ArrayList_SetCapacity(ArrayList *list, size_t capacity);

/**
 * @brief Ensures that the list can hold at least the requested number of elements.
 *
 * If the current capacity is sufficient, the operation succeeds without reallocating.
 * Otherwise the buffer grows. Existing elements and the list size are preserved.
 *
 * @param[in,out] list Initialized list for which to reserve storage.
 * @param[in] capacity Minimum total number of slots, including those already occupied.
 * @return `true` if the requested capacity is available, or `false` if the list is invalid
 *         or the requested storage cannot be provided.
 */
bool ArrayList_Reserve(ArrayList *list, size_t capacity);

/**
 * @brief Reduces the capacity to the current number of elements.
 *
 * Releases unused slots while preserving all elements and their order. A list whose
 * size already equals its capacity requires no change.
 *
 * @param[in,out] list Initialized list to shrink.
 * @return `true` if capacity equals size after the operation, or `false` if the list is
 *         invalid or the buffer cannot be resized.
 */
bool ArrayList_Shrink(ArrayList *list);

/**
 * @brief Removes all elements while retaining the allocated buffer.
 *
 * The size becomes zero. The width and capacity remain unchanged so the list can be
 * reused immediately. Release resources owned by individual elements before clearing.
 *
 * @param[in,out] list Initialized list to empty.
 * @return `true` on success, including for an already empty list, or `false` for an invalid list.
 * @see `ArrayList_Free()`
 */
bool ArrayList_Clear(ArrayList *list);

/**
 * @brief Releases the element buffer and resets the list.
 *
 * The caller retains ownership of the `ArrayList` structure itself. Release resources
 * owned by individual elements before calling this function. Initialize the list again
 * before storing new elements.
 *
 * @param[in,out] list Initialized list whose buffer should be released.
 * @return `true` on success, or `false` if the list is invalid.
 */
bool ArrayList_Free(ArrayList *list);

#endif
