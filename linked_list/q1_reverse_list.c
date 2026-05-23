/**
 * @file q1_reverse_list.c
 * @brief Interview Question: Reverse a Singly Linked List
 * 
 * Problem Statement:
 * Given the head of a singly linked list, reverse the list, and return its new head.
 * 
 * Target Complexity:
 * - Time Complexity: O(N) where N is the number of nodes in the list.
 * - Space Complexity:
 *   - Iterative: O(1) auxiliary space.
 *   - Recursive: O(N) implicit call stack space.
 */

#include "list.h"
#include <stdio.h>
#include <assert.h>

/**
 * @brief Reverses a singly linked list iteratively.
 * @param head Pointer to the head of the list.
 * @return The new head of the reversed list.
 */
Node* reverseListIterative(Node* head) {
    Node *prev = NULL;
    Node *curr = head;
    Node *next = NULL;
    
    while (curr != NULL) {
        next = curr->next;  /* Save the next node */
        curr->next = prev;  /* Reverse the link */
        prev = curr;        /* Move prev one step forward */
        curr = next;        /* Move curr one step forward */
    }
    
    return prev; /* prev will point to the new head at the end */
}

/**
 * @brief Reverses a singly linked list recursively.
 * @param head Pointer to the head of the list.
 * @return The new head of the reversed list.
 */
Node* reverseListRecursive(Node* head) {
    /* Base case: if list is empty or has only one node */
    if (head == NULL || head->next == NULL) {
        return head;
    }
    
    /* Recursively reverse the rest of the list */
    Node *new_head = reverseListRecursive(head->next);
    
    /* Adjust links */
    head->next->next = head; /* Point the next node's next back to head */
    head->next = NULL;       /* Break the current forward link */
    
    return new_head;
}

int main(void) {
    printf("=== Interview Question: Reverse Linked List ===\n");
    
    /* Create a list: 1 -> 2 -> 3 -> 4 -> 5 -> NULL */
    Node *head = NULL;
    list_insert_tail(&head, 1);
    list_insert_tail(&head, 2);
    list_insert_tail(&head, 3);
    list_insert_tail(&head, 4);
    list_insert_tail(&head, 5);
    
    printf("Original list:\n");
    list_print(head);
    
    /* Test 1: Iterative Reversal */
    printf("\nReversing iteratively:\n");
    head = reverseListIterative(head);
    list_print(head);
    
    /* Test 2: Recursive Reversal (returns back to original layout) */
    printf("\nReversing recursively (restores original order):\n");
    head = reverseListRecursive(head);
    list_print(head);
    
    list_free(&head);
    return 0;
}
