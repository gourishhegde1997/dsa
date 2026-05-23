/**
 * @file dynamic_array.h
 * @brief Dynamic Array (Vector) interface implementation in C.
 * 
 * Provides an auto-resizing, robust dynamic array data structure with safety checks.
 */

#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stddef.h>
#include <stdbool.h>

/**
 * @struct DynamicArray
 * @brief Structure representing a dynamically sizing array.
 */
typedef struct {
    int *data;         /**< Pointer to the underlying heap-allocated buffer */
    size_t size;       /**< Number of current elements in the array */
    size_t capacity;   /**< Total capacity of the array before resizing is needed */
} DynamicArray;

/**
 * @brief Initializes a new dynamic array with the given initial capacity.
 * @param array Pointer to the DynamicArray structure to initialize.
 * @param initial_capacity The initial capacity of the array.
 * @return true if initialization was successful, false otherwise.
 */
bool da_init(DynamicArray *array, size_t initial_capacity);

/**
 * @brief Appends a value to the end of the array.
 * @param array Pointer to the DynamicArray.
 * @param value The integer value to append.
 * @return true if successful, false otherwise (e.g. out of memory).
 */
bool da_push_back(DynamicArray *array, int value);

/**
 * @brief Removes the last element from the array.
 * @param array Pointer to the DynamicArray.
 * @param popped_val Optional pointer to store the removed value (can be NULL).
 * @return true if an element was popped, false if array is empty.
 */
bool da_pop_back(DynamicArray *array, int *popped_val);

/**
 * @brief Inserts an element at a specific index, shifting subsequent elements.
 * @param array Pointer to the DynamicArray.
 * @param index The index at which to insert. Must be <= array->size.
 * @param value The integer value to insert.
 * @return true if successful, false on index out-of-bounds or out of memory.
 */
bool da_insert_at(DynamicArray *array, size_t index, int value);

/**
 * @brief Removes an element at a specific index, shifting subsequent elements.
 * @param array Pointer to the DynamicArray.
 * @param index The index at which to delete. Must be < array->size.
 * @param deleted_val Optional pointer to store the deleted value (can be NULL).
 * @return true if successful, false on index out-of-bounds.
 */
bool da_delete_at(DynamicArray *array, size_t index, int *deleted_val);

/**
 * @brief Retrieves the element at a specific index (bounds checked).
 * @param array Pointer to the DynamicArray.
 * @param index The index to access.
 * @param out_val Pointer to store the retrieved value.
 * @return true if successful, false if index is out of bounds.
 */
bool da_get(const DynamicArray *array, size_t index, int *out_val);

/**
 * @brief Modifies the element at a specific index (bounds checked).
 * @param array Pointer to the DynamicArray.
 * @param index The index to modify.
 * @param value The new value to set.
 * @return true if successful, false if index is out of bounds.
 */
bool da_set(DynamicArray *array, size_t index, int value);

/**
 * @brief Utility function to print all elements in the array.
 * @param array Pointer to the DynamicArray.
 */
void da_print(const DynamicArray *array);

/**
 * @brief Frees the internal buffer and resets the size/capacity to zero.
 * @param array Pointer to the DynamicArray.
 */
void da_free(DynamicArray *array);

#endif /* DYNAMIC_ARRAY_H */
