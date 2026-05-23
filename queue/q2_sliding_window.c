/**
 * @file q2_sliding_window.c
 * @brief Interview Question: Sliding Window Maximum
 * 
 * Problem Statement:
 * Given an array of integers nums, there is a sliding window of size k which is 
 * moving from the very left of the array to the very right. You can only see 
 * the k numbers in the window. Each time the sliding window moves right by one 
 * position. Return the max sliding window.
 * 
 * Solution:
 * We use a monotonic double-ended queue (Deque) to store indices of elements in 
 * the current window. We maintain the Deque in decreasing order of values.
 * 
 * Target Complexity:
 * - Time Complexity: O(N) since each index is pushed and popped from Deque at 
 *   most once.
 * - Space Complexity: O(K) auxiliary space for the Deque.
 */

#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

/**
 * @brief Computes the sliding window maximum.
 * @param nums Input array of integers.
 * @param numsSize Size of the input array.
 * @param k Sliding window size.
 * @param returnSize Pointer to store the size of the returned array.
 * @return Dynamically allocated array of size (numsSize - k + 1) containing max values.
 */
int* maxSlidingWindow(int* nums, int numsSize, int k, int* returnSize) {
    if (numsSize <= 0 || k <= 0) {
        *returnSize = 0;
        return NULL;
    }
    
    int result_capacity = numsSize - k + 1;
    int *result = (int *)malloc(result_capacity * sizeof(int));
    if (result == NULL) {
        *returnSize = 0;
        return NULL;
    }
    
    Deque dq;
    if (!deque_init(&dq, (size_t)k)) {
        free(result);
        *returnSize = 0;
        return NULL;
    }
    
    int count = 0;
    
    for (int i = 0; i < numsSize; i++) {
        int front_idx = 0;
        int back_idx = 0;
        
        /* 1. Remove indices from the front that are outside the sliding window */
        while (!deque_is_empty(&dq)) {
            deque_get_front(&dq, &front_idx);
            if (front_idx < i - k + 1) {
                deque_pop_front(&dq, NULL);
            } else {
                break;
            }
        }
        
        /* 2. Remove indices from the back whose values are <= current value */
        while (!deque_is_empty(&dq)) {
            deque_get_back(&dq, &back_idx);
            if (nums[back_idx] <= nums[i]) {
                deque_pop_back(&dq, NULL);
            } else {
                break;
            }
        }
        
        /* 3. Push the current index to the back of the Deque */
        deque_push_back(&dq, i);
        
        /* 4. The front of the Deque represents the maximum for the window */
        if (i >= k - 1) {
            deque_get_front(&dq, &front_idx);
            result[count++] = nums[front_idx];
        }
    }
    
    deque_free(&dq);
    *returnSize = count;
    return result;
}

int main(void) {
    printf("=== Interview Question: Sliding Window Maximum ===\n");
    
    int nums[] = {1, 3, -1, -3, 5, 3, 6, 7};
    int size = sizeof(nums) / sizeof(nums[0]);
    int k = 3;
    int returnSize = 0;
    
    printf("Input: nums = [");
    for (int i = 0; i < size; i++) {
        printf("%d%s", nums[i], (i == size - 1) ? "" : ", ");
    }
    printf("], k = %d\n", k);
    
    int *res = maxSlidingWindow(nums, size, k, &returnSize);
    
    printf("Output:       [");
    for (int i = 0; i < returnSize; i++) {
        printf("%d%s", res[i], (i == returnSize - 1) ? "" : ", ");
    }
    printf("]\n");
    
    assert(returnSize == 6);
    assert(res[0] == 3);
    assert(res[1] == 3);
    assert(res[2] == 5);
    assert(res[3] == 5);
    assert(res[4] == 6);
    assert(res[5] == 7);
    
    free(res);
    return 0;
}
