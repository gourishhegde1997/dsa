/**
 * @file q1_valid_parentheses.c
 * @brief Interview Question: Valid Parentheses
 * 
 * Problem Statement:
 * Given a string `s` containing just the characters '(', ')', '{', '}', '[' and ']', 
 * determine if the input string is valid.
 * 
 * An input string is valid if:
 * 1. Open brackets must be closed by the same type of brackets.
 * 2. Open brackets must be closed in the correct order.
 * 
 * Target Complexity:
 * - Time Complexity: O(N) where N is the length of the string.
 * - Space Complexity: O(N) auxiliary space for the stack.
 */

#include "stack.h"
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>

/**
 * @brief Validates if a string has balanced brackets.
 * @param s The input string.
 * @return true if valid, false otherwise.
 */
bool isValid(const char *s) {
    if (s == NULL) return true;
    
    Stack st;
    if (!stack_init(&st, 16)) {
        return false;
    }
    
    for (int i = 0; s[i] != '\0'; i++) {
        char ch = s[i];
        
        if (ch == '(' || ch == '{' || ch == '[') {
            stack_push(&st, (int)ch);
        } else if (ch == ')' || ch == '}' || ch == ']') {
            if (stack_is_empty(&st)) {
                stack_free(&st);
                return false;
            }
            
            int top_val = 0;
            stack_pop(&st, &top_val);
            char top_ch = (char)top_val;
            
            if ((ch == ')' && top_ch != '(') ||
                (ch == '}' && top_ch != '{') ||
                (ch == ']' && top_ch != '[')) {
                stack_free(&st);
                return false;
            }
        }
    }
    
    bool balanced = stack_is_empty(&st);
    stack_free(&st);
    return balanced;
}

int main(void) {
    printf("=== Interview Question: Valid Parentheses ===\n");
    
    const char *test1 = "()";
    const char *test2 = "()[]{}";
    const char *test3 = "(]";
    const char *test4 = "([)]";
    const char *test5 = "{[]}";
    
    printf("String: \"%s\" -> Valid: %s (expected true)\n", test1, isValid(test1) ? "true" : "false");
    assert(isValid(test1) == true);
    
    printf("String: \"%s\" -> Valid: %s (expected true)\n", test2, isValid(test2) ? "true" : "false");
    assert(isValid(test2) == true);
    
    printf("String: \"%s\" -> Valid: %s (expected false)\n", test3, isValid(test3) ? "true" : "false");
    assert(isValid(test3) == false);
    
    printf("String: \"%s\" -> Valid: %s (expected false)\n", test4, isValid(test4) ? "true" : "false");
    assert(isValid(test4) == false);
    
    printf("String: \"%s\" -> Valid: %s (expected true)\n", test5, isValid(test5) ? "true" : "false");
    assert(isValid(test5) == true);
    
    return 0;
}
