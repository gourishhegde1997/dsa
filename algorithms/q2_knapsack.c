/**
 * @file q2_knapsack.c
 * @brief Interview Question: 0/1 Knapsack Problem (Space-Optimized DP)
 * 
 * Problem Statement:
 * Given weights and values of N items, put these items in a knapsack of capacity 
 * W to get the maximum total value in the knapsack. In other words, you want to 
 * maximize sum of values subject to sum of weights <= W.
 * 
 * Solution:
 * We use 1D Dynamic Programming to optimize space.
 * dp[w] stores the maximum value that can be attained with capacity w.
 * For each item, we update dp[w] from w = W down to item_weight.
 * 
 * Target Complexity:
 * - Time Complexity: O(N * W) where N is number of items, W is capacity.
 * - Space Complexity: O(W) space-optimized representation.
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

static int max_val(int a, int b) {
    return (a > b) ? a : b;
}

/**
 * @brief Solves the 0/1 Knapsack problem.
 * @param W Capacity of knapsack.
 * @param wt Array of item weights.
 * @param val Array of item values.
 * @param n Number of items.
 * @return Maximum value that can be achieved.
 */
int knapSack(int W, const int *wt, const int *val, int n) {
    if (n <= 0 || W <= 0 || wt == NULL || val == NULL) return 0;
    
    int *dp = (int *)calloc(W + 1, sizeof(int));
    if (dp == NULL) return 0;
    
    /* Iterate over all items */
    for (int i = 0; i < n; i++) {
        /* Update dp array backwards to prevent using the same item multiple times */
        for (int w = W; w >= wt[i]; w--) {
            dp[w] = max_val(dp[w], dp[w - wt[i]] + val[i]);
        }
    }
    
    int result = dp[W];
    free(dp);
    return result;
}

int main(void) {
    printf("=== Interview Question: 0/1 Knapsack ===\n");
    
    int val[] = {60, 100, 120};
    int wt[] = {10, 20, 30};
    int W = 50;
    int n = sizeof(val) / sizeof(val[0]);
    
    printf("Item Values:  [60, 100, 120]\n");
    printf("Item Weights: [10, 20, 30]\n");
    printf("Knapsack Capacity: %d\n", W);
    
    int max_profit = knapSack(W, wt, val, n);
    printf("Maximum Profit: %d (expected 220)\n", max_profit);
    assert(max_profit == 220);
    
    /* Test Case 2: Another configuration */
    int val2[] = {10, 40, 30, 50};
    int wt2[] = {5, 4, 6, 3};
    int W2 = 10;
    int n2 = sizeof(val2) / sizeof(val2[0]);
    
    printf("\nItem Values:  [10, 40, 30, 50]\n");
    printf("Item Weights: [5, 4, 6, 3]\n");
    printf("Knapsack Capacity: %d\n", W2);
    
    max_profit = knapSack(W2, wt2, val2, n2);
    printf("Maximum Profit: %d (expected 90)\n", max_profit);
    assert(max_profit == 90);
    
    return 0;
}
