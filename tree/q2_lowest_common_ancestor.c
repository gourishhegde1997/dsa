/**
 * @file q2_lowest_common_ancestor.c
 * @brief Interview Question: Lowest Common Ancestor (LCA) in a BST
 * 
 * Problem Statement:
 * Given a binary search tree (BST), find the lowest common ancestor (LCA) node 
 * of two given nodes in the BST.
 * 
 * Target Complexity:
 * - Time Complexity: O(H) where H is the height of the tree.
 * - Space Complexity: O(1) iterative implementation.
 */

#include "bst.h"
#include <stdio.h>
#include <assert.h>

/**
 * @brief Finds the Lowest Common Ancestor of two nodes in a BST.
 * @param root Pointer to root of the BST.
 * @param p Pointer to node p.
 * @param q Pointer to node q.
 * @return TreeNode* The LCA node.
 */
TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
    if (root == NULL || p == NULL || q == NULL) return NULL;
    
    TreeNode *curr = root;
    while (curr != NULL) {
        if (p->val < curr->val && q->val < curr->val) {
            /* Both values are smaller, LCA must be in the left subtree */
            curr = curr->left;
        } else if (p->val > curr->val && q->val > curr->val) {
            /* Both values are larger, LCA must be in the right subtree */
            curr = curr->right;
        } else {
            /* We found the split point, so this is the LCA node */
            return curr;
        }
    }
    
    return NULL;
}

int main(void) {
    printf("=== Interview Question: Lowest Common Ancestor in a BST ===\n");
    
    /* Build tree:
     *          6
     *        /   \
     *       2     8
     *      / \   / \
     *     0   4 7   9
     *        / \
     *       3   5
     */
    TreeNode *root = bst_create_node(6);
    root->left = bst_create_node(2);
    root->right = bst_create_node(8);
    root->left->left = bst_create_node(0);
    root->left->right = bst_create_node(4);
    root->left->right->left = bst_create_node(3);
    root->left->right->right = bst_create_node(5);
    root->right->left = bst_create_node(7);
    root->right->right = bst_create_node(9);
    
    TreeNode *p = root->left;        /* Node 2 */
    TreeNode *q = root->right;       /* Node 8 */
    TreeNode *lca = lowestCommonAncestor(root, p, q);
    printf("LCA of node %d and node %d is: %d (expected 6)\n", p->val, q->val, lca->val);
    assert(lca->val == 6);
    
    p = root->left;                  /* Node 2 */
    q = root->left->right;           /* Node 4 */
    lca = lowestCommonAncestor(root, p, q);
    printf("LCA of node %d and node %d is: %d (expected 2)\n", p->val, q->val, lca->val);
    assert(lca->val == 2);
    
    p = root->left->right->left;     /* Node 3 */
    q = root->left->right->right;    /* Node 5 */
    lca = lowestCommonAncestor(root, p, q);
    printf("LCA of node %d and node %d is: %d (expected 4)\n", p->val, q->val, lca->val);
    assert(lca->val == 4);
    
    bst_free(root);
    return 0;
}
