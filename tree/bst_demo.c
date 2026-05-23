#include "bst.h"
#include <stdio.h>
#include <assert.h>

int main(void) {
    printf("=== Binary Search Tree (BST) Demo ===\n");
    
    TreeNode *root = NULL;
    
    printf("Inserting elements: 50, 30, 20, 40, 70, 60, 80\n");
    root = bst_insert(root, 50);
    root = bst_insert(root, 30);
    root = bst_insert(root, 20);
    root = bst_insert(root, 40);
    root = bst_insert(root, 70);
    root = bst_insert(root, 60);
    root = bst_insert(root, 80);
    
    printf("\nIn-order Traversal (expected sorted): ");
    bst_inorder(root);
    printf("\n");
    
    printf("Pre-order Traversal: ");
    bst_preorder(root);
    printf("\n");
    
    printf("Post-order Traversal: ");
    bst_postorder(root);
    printf("\n");
    
    printf("\nSearching for element 60...\n");
    TreeNode *search_res = bst_search(root, 60);
    assert(search_res != NULL && search_res->val == 60);
    printf("Element 60 found at address: %p\n", (void*)search_res);
    
    printf("\nSearching for element 99 (not in tree)...\n");
    search_res = bst_search(root, 99);
    assert(search_res == NULL);
    printf("Element 99 is not present in the tree (Correct)\n");
    
    bst_free(root);
    printf("\nBST freed.\n");
    return 0;
}
