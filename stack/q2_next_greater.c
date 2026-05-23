/**
 * @file q2_next_greater.c
 * @brief Interview Question: Next Greater Element I (Monotonic Stack)
 * 
 * Problem Statement:
 * Given an array of integers, find the next greater element for each element.
 * The next greater element of an element x is the first greater element to its
 * right. If it does not exist, return -1 for that element.
 * 
 * Target Complexity:
 * - Time Complexity: O(N) since each element is pushed and popped at most once.
 * - Space Complexity: O(N) auxiliary space for the stack.
 */

#include "stack.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

/**
 * @brief Computes the next greater element for each element in the array.
 * @param nums Input array.
 * @param size Size of input array.
 * @return Dynamically allocated array of sizes containing the next greater elements.
 */
int* nextGreaterElement(const int* nums, int size) {
    if (size <= 0) return NULL;
    
    int *result = (int *)malloc(size * sizeof(int));
    if (result == NULL) return NULL;
    
    Stack st;
    if (!stack_init(&st, (size_t)size)) {
        free(result);
        return NULL;
    }
    
    /* Traverse the array from right to left */
    for (int i = size - 1; i >= 0; i--) {
        int curr = nums[i];
        int top_val = 0;
        
        /* Pop elements smaller than or equal to current element */
        while (!stack_is_empty(&st)) {
            stack_peek(&st, &top_val);
            if (top_val <= curr) {
                stack_pop(&st, NULL);
            } else {
                break;
            }
        }
        
        /* If stack is empty, no greater element exists to the right */
        if (stack_is_empty(&st)) {
            result[i] = -1;
        } else {
            stack_peek(&st, &result[i]);
        }
        
        /* Push current element to stack */
        stack_push(&st, curr);
    }
    
    stack_free(&st);
    return result;
}

int main(void) {
    printf("=== Interview Question: Next Greater Element ===\n");
    
    int nums[] = {4, 5, 2, 25};
    int size = sizeof(nums) / sizeof(nums[0]);
    
    printf("Input Array:  [");
    for (int i = 0; i < size; i++) {
        printf("%d%s", nums[i], (i == size - 1) ? "" : ", ");
    }
    printf("]\n");
    
    int *nge = nextGreaterElement(nums, size);
    
    printf("Next Greater: [");
    for (int i = 0; i < size; i++) {
        printf("%d%s", nge[i], (i == size - 1) ? "" : ", ");
    }
    printf("]\n");
    
    assert(nge[0] == 5);
    assert(nge[1] == 25);
    assert(nge[2] == 25);
    assert(nge[3] == -1);
    
    free(nge);
    
    /* Test Case 2: Decreasing array */
    int nums2[] = {13, 7, 6, 12};
    int size2 = sizeof(nums2) / sizeof(nums2[0]);
    
    printf("\nInput Array:  [");
    for (int i = 0; i < size2; i++) {
        printf("%d%s", nums2[i], (i == size2 - 1) ? "" : ", ");
    }
    printf("]\n");
    
    nge = nextGreaterElement(nums2, size2);
    
    printf("Next Greater: [");
    for (int i = 0; i < size2; i++) {
        printf("%d%s", nge[i], (i == size2 - 1) ? "" : ", ");
    }
    printf("]\n");
    
    assert(nge[0] == -1);
    assert(nge[1] == 12);
    assert(nge[2] == 12);
    assert(nge[3] == -1);
    
    free(nge);
    return 0;
}
