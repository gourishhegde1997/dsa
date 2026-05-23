#include "sorting.h"
#include <stdlib.h>

/* --- Merge Sort Helper Functions --- */
static void merge(int *arr, int *temp, size_t left, size_t mid, size_t right) {
    size_t i = left;
    size_t j = mid + 1;
    size_t k = left;
    
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }
    
    while (i <= mid) {
        temp[k++] = arr[i++];
    }
    
    while (j <= right) {
        temp[k++] = arr[j++];
    }
    
    for (size_t idx = left; idx <= right; idx++) {
        arr[idx] = temp[idx];
    }
}

static void merge_sort_recursive(int *arr, int *temp, size_t left, size_t right) {
    if (left >= right) return;
    
    size_t mid = left + (right - left) / 2;
    merge_sort_recursive(arr, temp, left, mid);
    merge_sort_recursive(arr, temp, mid + 1, right);
    merge(arr, temp, left, mid, right);
}

void merge_sort(int *arr, size_t size) {
    if (arr == NULL || size <= 1) return;
    
    int *temp = (int *)malloc(size * sizeof(int));
    if (temp == NULL) return;
    
    merge_sort_recursive(arr, temp, 0, size - 1);
    free(temp);
}

/* --- Quick Sort Helper Functions --- */
static void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

static size_t partition(int *arr, size_t low, size_t high) {
    /* Choose middle element as pivot and swap with high */
    size_t mid = low + (high - low) / 2;
    swap(&arr[mid], &arr[high]);
    
    int pivot = arr[high];
    size_t i = low;
    
    for (size_t j = low; j < high; j++) {
        if (arr[j] < pivot) {
            swap(&arr[i], &arr[j]);
            i++;
        }
    }
    swap(&arr[i], &arr[high]);
    return i;
}

static void quick_sort_recursive(int *arr, size_t low, size_t high) {
    if (low >= high || high == (size_t)-1) return;
    
    size_t pivot_idx = partition(arr, low, high);
    
    /* Avoid subtraction overflow if pivot_idx is 0 */
    if (pivot_idx > 0) {
        quick_sort_recursive(arr, low, pivot_idx - 1);
    }
    quick_sort_recursive(arr, pivot_idx + 1, high);
}

void quick_sort(int *arr, size_t size) {
    if (arr == NULL || size <= 1) return;
    quick_sort_recursive(arr, 0, size - 1);
}
