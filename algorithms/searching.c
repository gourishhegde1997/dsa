#include "searching.h"

int binary_search(const int *arr, size_t size, int target) {
    if (arr == NULL || size == 0) return -1;
    
    int low = 0;
    int high = (int)size - 1;
    
    while (low <= high) {
        int mid = low + (high - low) / 2;
        
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    
    return -1;
}
