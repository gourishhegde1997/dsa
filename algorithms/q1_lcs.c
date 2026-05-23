/**
 * @file q1_lcs.c
 * @brief Interview Question: Longest Common Subsequence (Dynamic Programming)
 * 
 * Problem Statement:
 * Given two strings text1 and text2, return the length of their longest common 
 * subsequence. If there is no common subsequence, return 0.
 * 
 * Target Complexity:
 * - Time Complexity: O(M * N) where M and N are string lengths.
 * - Space Complexity: O(M * N) for the DP table.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

static int max_val(int a, int b) {
    return (a > b) ? a : b;
}

/**
 * @brief Computes the length of the longest common subsequence of two strings.
 * @param text1 First string.
 * @param text2 Second string.
 * @return Length of LCS.
 */
int longestCommonSubsequence(const char* text1, const char* text2) {
    if (text1 == NULL || text2 == NULL) return 0;
    
    int m = (int)strlen(text1);
    int n = (int)strlen(text2);
    
    /* Dynamically allocate 2D DP array: (m + 1) x (n + 1) */
    int **dp = (int **)calloc(m + 1, sizeof(int *));
    if (dp == NULL) return 0;
    
    for (int i = 0; i <= m; i++) {
        dp[i] = (int *)calloc(n + 1, sizeof(int));
        if (dp[i] == NULL) {
            /* Cleanup previously allocated rows */
            for (int k = 0; k < i; k++) {
                free(dp[k]);
            }
            free(dp);
            return 0;
        }
    }
    
    /* Fill the DP grid */
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (text1[i - 1] == text2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = max_val(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    
    int result = dp[m][n];
    
    /* Free dynamically allocated memory */
    for (int i = 0; i <= m; i++) {
        free(dp[i]);
    }
    free(dp);
    
    return result;
}

int main(void) {
    printf("=== Interview Question: Longest Common Subsequence ===\n");
    
    const char *text1 = "abcde";
    const char *text2 = "ace";
    printf("text1 = \"%s\", text2 = \"%s\" -> LCS Length: %d (expected 3)\n", 
           text1, text2, longestCommonSubsequence(text1, text2));
    assert(longestCommonSubsequence(text1, text2) == 3);
    
    const char *t1 = "abc";
    const char *t2 = "abc";
    printf("text1 = \"%s\", text2 = \"%s\" -> LCS Length: %d (expected 3)\n", 
           t1, t2, longestCommonSubsequence(t1, t2));
    assert(longestCommonSubsequence(t1, t2) == 3);
    
    const char *s1 = "abc";
    const char *s2 = "def";
    printf("text1 = \"%s\", text2 = \"%s\" -> LCS Length: %d (expected 0)\n", 
           s1, s2, longestCommonSubsequence(s1, s2));
    assert(longestCommonSubsequence(s1, s2) == 0);
    
    return 0;
}
