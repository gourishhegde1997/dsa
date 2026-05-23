#include "searching.h"
#include <stdio.h>
#include <assert.h>

int main(void) {
    printf("=== Searching Algorithms Demo ===\n");
    
    int sorted_arr[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    size_t size = sizeof(sorted_arr) / sizeof(sorted_arr[0]);
    
    printf("Sorted Array: ");
    printf("[");
    for (size_t i = 0; i < size; i++) {
        printf("%d%s", sorted_arr[i], (i == size - 1) ? "" : ", ");
    }
    printf("]\n");
    
    int target = 23;
    printf("\nSearching for target %d...\n", target);
    int index = binary_search(sorted_arr, size, target);
    printf("Found at index: %d (expected 5)\n", index);
    assert(index == 5);
    
    target = 99;
    printf("\nSearching for target %d (not in array)...\n", target);
    index = binary_search(sorted_arr, size, target);
    printf("Result index: %d (expected -1)\n", index);
    assert(index == -1);
    
    return 0;
}
