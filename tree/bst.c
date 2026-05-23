#include "bst.h"
#include <stdio.h>
#include <stdlib.h>

TreeNode* bst_create_node(int value) {
    TreeNode *node = (TreeNode *)malloc(sizeof(TreeNode));
    if (node == NULL) return NULL;
    node->val = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

TreeNode* bst_insert(TreeNode *root, int value) {
    if (root == NULL) {
        return bst_create_node(value);
    }
    
    if (value < root->val) {
        root->left = bst_insert(root->left, value);
    } else if (value > root->val) {
        root->right = bst_insert(root->right, value);
    }
    
    return root;
}

TreeNode* bst_search(const TreeNode *root, int value) {
    if (root == NULL || root->val == value) {
        return (TreeNode *)root;
    }
    
    if (value < root->val) {
        return bst_search(root->left, value);
    }
    return bst_search(root->right, value);
}

void bst_inorder(const TreeNode *root) {
    if (root == NULL) return;
    bst_inorder(root->left);
    printf("%d ", root->val);
    bst_inorder(root->right);
}

void bst_preorder(const TreeNode *root) {
    if (root == NULL) return;
    printf("%d ", root->val);
    bst_preorder(root->left);
    bst_preorder(root->right);
}

void bst_postorder(const TreeNode *root) {
    if (root == NULL) return;
    bst_postorder(root->left);
    bst_postorder(root->right);
    printf("%d ", root->val);
}

void bst_free(TreeNode *root) {
    if (root == NULL) return;
    bst_free(root->left);
    bst_free(root->right);
    free(root);
}
