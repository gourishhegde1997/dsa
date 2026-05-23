/**
 * @file q2_detect_cycle.c
 * @brief Interview Question: Linked List Cycle II (Detect Cycle Start)
 * 
 * Problem Statement:
 * Given the head of a linked list, return the node where the cycle begins. 
 * If there is no cycle, return NULL.
 * Do not modify the linked list (except for test teardown).
 * 
 * Target Complexity:
 * - Time Complexity: O(N) where N is the number of nodes in the list.
 * - Space Complexity: O(1) auxiliary space.
 */

#include "list.h"
#include <stdio.h>
#include <assert.h>

/**
 * @brief Detects a cycle and returns the starting node of the cycle.
 * @param head Pointer to the head of the list.
 * @return Node* Pointer to the cycle start node, or NULL if no cycle exists.
 */
Node *detectCycle(Node *head) {
    if (head == NULL || head->next == NULL) {
        return NULL;
    }
    
    Node *slow = head;
    Node *fast = head;
    bool cycle_found = false;
    
    /* Phase 1: Determine if a cycle exists */
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
        
        if (slow == fast) {
            cycle_found = true;
            break;
        }
    }
    
    if (!cycle_found) {
        return NULL;
    }
    
    /* Phase 2: Find the starting node of the cycle */
    slow = head;
    while (slow != fast) {
        slow = slow->next;
        fast = fast->next;
    }
    
    return slow;
}

int main(void) {
    printf("=== Interview Question: Detect Linked List Cycle II ===\n");
    
    /* Create list: 3 -> 2 -> 0 -> -4 -> NULL */
    Node *head = NULL;
    list_insert_tail(&head, 3);
    list_insert_tail(&head, 2);
    list_insert_tail(&head, 0);
    list_insert_tail(&head, -4);
    
    printf("Created linear list: ");
    list_print(head);
    
    /* Verify no cycle first */
    Node *cycle_start = detectCycle(head);
    printf("Detect cycle on linear list: %s\n", 
           (cycle_start == NULL) ? "No cycle detected (Correct)" : "Cycle detected (Incorrect!)");
    assert(cycle_start == NULL);
    
    /* Create a cycle: Connect the tail node (-4) back to node 2 (index 1) */
    Node *node2 = head->next; /* Node containing value 2 */
    Node *tail = head;
    while (tail->next != NULL) {
        tail = tail->next;
    }
    tail->next = node2; /* Create cycle: -4 -> 2 */
    printf("\nCreated cycle in the list pointing back to node: %d\n", node2->data);
    
    /* Detect cycle again */
    cycle_start = detectCycle(head);
    if (cycle_start != NULL) {
        printf("Cycle detected! Starts at node with value: %d (expected %d)\n", 
               cycle_start->data, node2->data);
        assert(cycle_start == node2);
    } else {
        printf("Cycle NOT detected! (Incorrect!)\n");
    }
    
    /* TEARDOWN: Break the cycle so list_free won't run into an infinite loop */
    tail->next = NULL;
    list_free(&head);
    
    printf("\nList freed and verified.\n");
    return 0;
}
