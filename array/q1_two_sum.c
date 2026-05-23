/**
 * @file q1_two_sum.c
 * @brief Interview Question: Two Sum
 * 
 * Problem Statement:
 * Given an array of integers `nums` and an integer `target`, return indices of 
 * the two numbers such that they add up to `target`.
 * You may assume that each input would have exactly one solution, and you may 
 * not use the same element twice.
 * 
 * Target Complexity:
 * - Time Complexity: O(N) using a Hash Map
 * - Space Complexity: O(N) for Hash Map storage
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/* A simple, lightweight hash map implementation for linear probing */
typedef struct {
    int key;    /* Number value */
    int value;  /* Index of number in the array */
    bool occupied;
} HashEntry;

typedef struct {
    HashEntry *table;
    size_t size;
} HashMap;

static size_t hash(int key, size_t size) {
    /* Using absolute value to handle negative keys */
    long long k = key;
    if (k < 0) k = -k;
    return (size_t)(k % size);
}

static void map_init(HashMap *map, size_t capacity) {
    /* Set capacity to a prime or double the array size to reduce collisions */
    map->size = capacity * 2 + 1;
    map->table = (HashEntry *)calloc(map->size, sizeof(HashEntry));
}

static void map_insert(HashMap *map, int key, int val) {
    size_t idx = hash(key, map->size);
    while (map->table[idx].occupied) {
        if (map->table[idx].key == key) {
            map->table[idx].value = val; /* Update */
            return;
        }
        idx = (idx + 1) % map->size;
    }
    map->table[idx].key = key;
    map->table[idx].value = val;
    map->table[idx].occupied = true;
}

static bool map_find(const HashMap *map, int key, int *out_val) {
    if (map->table == NULL) return false;
    size_t idx = hash(key, map->size);
    size_t start = idx;
    
    while (map->table[idx].occupied) {
        if (map->table[idx].key == key) {
            *out_val = map->table[idx].value;
            return true;
        }
        idx = (idx + 1) % map->size;
        if (idx == start) break; /* Cycled through table */
    }
    return false;
}

static void map_free(HashMap *map) {
    free(map->table);
    map->table = NULL;
    map->size = 0;
}

/**
 * @brief Finds two indices that sum to target.
 * @param nums Input array.
 * @param numsSize Size of input array.
 * @param target Target sum.
 * @param returnSize Pointer to store the size of the returned array (should be 2).
 * @return Dynamically allocated array of size 2 containing indices, or NULL.
 */
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    HashMap map;
    map_init(&map, (size_t)numsSize);
    
    int *result = (int *)malloc(2 * sizeof(int));
    *returnSize = 0;
    
    for (int i = 0; i < numsSize; i++) {
        int complement = target - nums[i];
        int complement_idx = 0;
        
        if (map_find(&map, complement, &complement_idx)) {
            result[0] = complement_idx;
            result[1] = i;
            *returnSize = 2;
            map_free(&map);
            return result;
        }
        map_insert(&map, nums[i], i);
    }
    
    map_free(&map);
    free(result);
    return NULL;
}

int main(void) {
    printf("=== Interview Question: Two Sum ===\n");
    
    int nums[] = {2, 7, 11, 15};
    int target = 9;
    int size = sizeof(nums) / sizeof(nums[0]);
    int returnSize = 0;
    
    printf("Input: nums = [2, 7, 11, 15], target = %d\n", target);
    int *indices = twoSum(nums, size, target, &returnSize);
    
    if (indices && returnSize == 2) {
        printf("Indices found: [%d, %d] -> values [%d, %d]\n", 
               indices[0], indices[1], nums[indices[0]], nums[indices[1]]);
        free(indices);
    } else {
        printf("No solution found!\n");
    }
    
    /* Test case 2: Negative numbers and zero */
    int nums2[] = {-3, 4, 3, 90};
    int target2 = 0;
    int size2 = sizeof(nums2) / sizeof(nums2[0]);
    
    printf("\nInput: nums = [-3, 4, 3, 90], target = %d\n", target2);
    indices = twoSum(nums2, size2, target2, &returnSize);
    
    if (indices && returnSize == 2) {
        printf("Indices found: [%d, %d] -> values [%d, %d]\n", 
               indices[0], indices[1], nums2[indices[0]], nums2[indices[1]]);
        free(indices);
    } else {
        printf("No solution found!\n");
    }
    
    return 0;
}
