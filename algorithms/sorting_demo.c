#include "sorting.h"
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>

static void print_array(const int *arr, size_t size) {
    printf("[");
    for (size_t i = 0; i < size; i++) {
        printf("%d%s", arr[i], (i == size - 1) ? "" : ", ");
    }
    printf("]\n");
}

static bool is_sorted(const int *arr, size_t size) {
    for (size_t i = 1; i < size; i++) {
        if (arr[i] < arr[i - 1]) return false;
    }
    return true;
}

int main(void) {
    printf("=== Sorting Algorithms Demo ===\n");
    
    int arr1[] = {38, 27, 43, 3, 9, 82, 10};
    size_t size1 = sizeof(arr1) / sizeof(arr1[0]);
    
    printf("\nOriginal Array for Merge Sort: ");
    print_array(arr1, size1);
    
    merge_sort(arr1, size1);
    
    printf("Sorted Array:                 ");
    print_array(arr1, size1);
    assert(is_sorted(arr1, size1));
    
    int arr2[] = {38, 27, 43, 3, 9, 82, 10};
    size_t size2 = sizeof(arr2) / sizeof(arr2[0]);
    
    printf("\nOriginal Array for Quick Sort: ");
    print_array(arr2, size2);
    
    quick_sort(arr2, size2);
    
    printf("Sorted Array:                 ");
    print_array(arr2, size2);
    assert(is_sorted(arr2, size2));
    
    return 0;
}
