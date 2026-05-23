/**
 * @file q1_validate_bst.c
 * @brief Interview Question: Validate Binary Search Tree
 * 
 * Problem Statement:
 * Given the root of a binary tree, determine if it is a valid binary search 
 * tree (BST).
 * 
 * A valid BST is defined as follows:
 * 1. The left subtree of a node contains only nodes with keys less than the 
 *    node's key.
 * 2. The right subtree of a node contains only nodes with keys greater than the 
 *    node's key.
 * 3. Both the left and right subtrees must also be binary search trees.
 * 
 * Target Complexity:
 * - Time Complexity: O(N) where N is the number of nodes.
 * - Space Complexity: O(H) where H is the height of the tree (due to call stack).
 */

#include "bst.h"
#include <stdio.h>
#include <stdbool.h>
#include <limits.h>
#include <assert.h>

static bool isValidBSTHelper(const TreeNode *node, long long min_val, long long max_val) {
    if (node == NULL) {
        return true;
    }
    
    if (node->val <= min_val || node->val >= max_val) {
        return false;
    }
    
    return isValidBSTHelper(node->left, min_val, node->val) &&
           isValidBSTHelper(node->right, node->val, max_val);
}

/**
 * @brief Validates if the binary tree is a valid BST.
 * @param root Pointer to root of the tree.
 * @return true if valid, false otherwise.
 */
bool isValidBST(const TreeNode *root) {
    return isValidBSTHelper(root, LLONG_MIN, LLONG_MAX);
}

int main(void) {
    printf("=== Interview Question: Validate BST ===\n");
    
    /* Test Case 1: Valid BST
     *      2
     *     / \
     *    1   3
     */
    TreeNode *root1 = bst_create_node(2);
    root1->left = bst_create_node(1);
    root1->right = bst_create_node(3);
    
    printf("Tree 1: Root 2, Left 1, Right 3 -> Valid: %s (expected true)\n", 
           isValidBST(root1) ? "true" : "false");
    assert(isValidBST(root1) == true);
    bst_free(root1);
    
    /* Test Case 2: Invalid BST
     *      5
     *     / \
     *    1   4
     *       / \
     *      3   6
     * (Node 4's value is less than root 5, which violates BST property)
     */
    TreeNode *root2 = bst_create_node(5);
    root2->left = bst_create_node(1);
    root2->right = bst_create_node(4);
    root2->right->left = bst_create_node(3);
    root2->right->right = bst_create_node(6);
    
    printf("Tree 2: Invalid structure -> Valid: %s (expected false)\n", 
           isValidBST(root2) ? "true" : "false");
    assert(isValidBST(root2) == false);
    bst_free(root2);
    
    return 0;
}
