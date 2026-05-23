/**
 * @file sorting.h
 * @brief Common sorting algorithms in C.
 */

#ifndef SORTING_H
#define SORTING_H

#include <stddef.h>

/**
 * @brief Sorts an array using the Merge Sort algorithm.
 * @param arr Array to sort.
 * @param size Size of the array.
 */
void merge_sort(int *arr, size_t size);

/**
 * @brief Sorts an array using the Quick Sort algorithm.
 * @param arr Array to sort.
 * @param size Size of the array.
 */
void quick_sort(int *arr, size_t size);

#endif /* SORTING_H */
