#include "list.h"
#include <stdio.h>
#include <assert.h>

int main(void) {
    printf("=== Singly Linked List Demo ===\n");
    
    Node *head = NULL;
    
    printf("Inserting 10, 20 at head...\n");
    list_insert_head(&head, 10);
    list_insert_head(&head, 20);
    list_print(head);
    
    printf("\nInserting 30, 40 at tail...\n");
    list_insert_tail(&head, 30);
    list_insert_tail(&head, 40);
    list_print(head);
    
    printf("\nDeleting value 20 (head)...\n");
    bool deleted = list_delete_val(&head, 20);
    assert(deleted);
    list_print(head);
    
    printf("\nDeleting value 30 (middle)...\n");
    deleted = list_delete_val(&head, 30);
    assert(deleted);
    list_print(head);
    
    printf("\nDeleting non-existent value 99...\n");
    deleted = list_delete_val(&head, 99);
    assert(!deleted);
    
    list_free(&head);
    printf("\nList freed. Current head is: %p\n", (void*)head);
    assert(head == NULL);
    
    return 0;
}
