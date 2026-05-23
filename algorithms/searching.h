/**
 * @file searching.h
 * @brief Common searching algorithms in C.
 */

#ifndef SEARCHING_H
#define SEARCHING_H

#include <stddef.h>

/**
 * @brief Performs a Binary Search on a sorted array.
 * @param arr Sorted array to search.
 * @param size Size of the array.
 * @param target Value to search for.
 * @return Index of the target if found, -1 otherwise.
 */
int binary_search(const int *arr, size_t size, int target);

#endif /* SEARCHING_H */
