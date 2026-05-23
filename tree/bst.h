/**
 * @file bst.h
 * @brief Binary Search Tree (BST) interface implementation in C.
 */

#ifndef BST_H
#define BST_H

#include <stdbool.h>

/**
 * @struct TreeNode
 * @brief Structure representing a node in a Binary Search Tree.
 */
typedef struct TreeNode {
    int val;                 /**< Value stored in the node */
    struct TreeNode *left;   /**< Pointer to the left child */
    struct TreeNode *right;  /**< Pointer to the right child */
} TreeNode;

/**
 * @brief Creates a new tree node.
 * @param value Value to initialize the node with.
 * @return Pointer to the newly allocated TreeNode, or NULL.
 */
TreeNode* bst_create_node(int value);

/**
 * @brief Inserts a value into the BST.
 * @param root Pointer to the root of the BST.
 * @param value Value to insert.
 * @return The updated root pointer of the BST.
 */
TreeNode* bst_insert(TreeNode *root, int value);

/**
 * @brief Searches for a value in the BST.
 * @param root Pointer to the root of the BST.
 * @param value Value to search.
 * @return Pointer to the node if found, NULL otherwise.
 */
TreeNode* bst_search(const TreeNode *root, int value);

/**
 * @brief In-order traversal (Left, Root, Right).
 * @param root Pointer to the root of the BST.
 */
void bst_inorder(const TreeNode *root);

/**
 * @brief Pre-order traversal (Root, Left, Right).
 * @param root Pointer to the root of the BST.
 */
void bst_preorder(const TreeNode *root);

/**
 * @brief Post-order traversal (Left, Right, Root).
 * @param root Pointer to the root of the BST.
 */
void bst_postorder(const TreeNode *root);

/**
 * @brief Frees all nodes in the tree using post-order cleanup.
 * @param root Pointer to the root of the BST.
 */
void bst_free(TreeNode *root);

#endif /* BST_H */
