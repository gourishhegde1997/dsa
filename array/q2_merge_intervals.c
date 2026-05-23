/**
 * @file q2_merge_intervals.c
 * @brief Interview Question: Merge Intervals
 * 
 * Problem Statement:
 * Given an array of intervals where intervals[i] = [start_i, end_i], merge all 
 * overlapping intervals, and return an array of the non-overlapping intervals 
 * that cover all the intervals in the input.
 * 
 * Target Complexity:
 * - Time Complexity: O(N log N) due to sorting.
 * - Space Complexity: O(N) or O(1) auxiliary (ignoring output space).
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int start;
    int end;
} Interval;

/* Comparator function for qsort based on interval start times */
static int compare_intervals(const void *a, const void *b) {
    const Interval *ia = (const Interval *)a;
    const Interval *ib = (const Interval *)b;
    if (ia->start < ib->start) return -1;
    if (ia->start > ib->start) return 1;
    return 0;
}

/**
 * @brief Merges overlapping intervals.
 * @param intervals Input array of intervals.
 * @param size Size of intervals array.
 * @param returnSize Pointer to store the size of the returned array.
 * @return Dynamically allocated merged intervals array.
 */
Interval* mergeIntervals(Interval* intervals, int size, int* returnSize) {
    if (size <= 0) {
        *returnSize = 0;
        return NULL;
    }
    
    /* 1. Sort intervals based on starting values */
    qsort(intervals, size, sizeof(Interval), compare_intervals);
    
    /* Allocate maximum possible memory for results */
    Interval *merged = (Interval *)malloc(size * sizeof(Interval));
    if (merged == NULL) {
        *returnSize = 0;
        return NULL;
    }
    
    int count = 0;
    merged[count] = intervals[0];
    
    for (int i = 1; i < size; i++) {
        /* If current interval overlaps with the last merged interval */
        if (intervals[i].start <= merged[count].end) {
            /* Merge them by updating the end time to the max */
            if (intervals[i].end > merged[count].end) {
                merged[count].end = intervals[i].end;
            }
        } else {
            /* No overlap, add current interval to the merged list */
            count++;
            merged[count] = intervals[i];
        }
    }
    
    *returnSize = count + 1;
    
    /* Shrink the allocated buffer to save memory */
    Interval *temp = (Interval *)realloc(merged, (*returnSize) * sizeof(Interval));
    if (temp != NULL) {
        merged = temp;
    }
    
    return merged;
}

int main(void) {
    printf("=== Interview Question: Merge Intervals ===\n");
    
    Interval intervals[] = {
        {1, 3}, {2, 6}, {8, 10}, {15, 18}
    };
    int size = sizeof(intervals) / sizeof(intervals[0]);
    int returnSize = 0;
    
    printf("Input intervals: ");
    for (int i = 0; i < size; i++) {
        printf("[%d, %d] ", intervals[i].start, intervals[i].end);
    }
    printf("\n");
    
    Interval *merged = mergeIntervals(intervals, size, &returnSize);
    
    printf("Merged intervals: ");
    for (int i = 0; i < returnSize; i++) {
        printf("[%d, %d] ", merged[i].start, merged[i].end);
    }
    printf("\n");
    
    free(merged);
    
    /* Test Case 2: Nested and adjacent intervals */
    Interval intervals2[] = {
        {1, 4}, {4, 5}
    };
    int size2 = sizeof(intervals2) / sizeof(intervals2[0]);
    
    printf("\nInput intervals: ");
    for (int i = 0; i < size2; i++) {
        printf("[%d, %d] ", intervals2[i].start, intervals2[i].end);
    }
    printf("\n");
    
    merged = mergeIntervals(intervals2, size2, &returnSize);
    
    printf("Merged intervals: ");
    for (int i = 0; i < returnSize; i++) {
        printf("[%d, %d] ", merged[i].start, merged[i].end);
    }
    printf("\n");
    
    free(merged);
    
    return 0;
}
