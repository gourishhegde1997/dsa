#include "list.h"
#include <stdio.h>
#include <stdlib.h>

Node* list_create_node(int value) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    if (new_node == NULL) {
        return NULL;
    }
    new_node->data = value;
    new_node->next = NULL;
    return new_node;
}

bool list_insert_head(Node **head, int value) {
    if (head == NULL) return false;
    
    Node *new_node = list_create_node(value);
    if (new_node == NULL) return false;
    
    new_node->next = *head;
    *head = new_node;
    return true;
}

bool list_insert_tail(Node **head, int value) {
    if (head == NULL) return false;
    
    Node *new_node = list_create_node(value);
    if (new_node == NULL) return false;
    
    if (*head == NULL) {
        *head = new_node;
        return true;
    }
    
    Node *curr = *head;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    curr->next = new_node;
    return true;
}

bool list_delete_val(Node **head, int value) {
    if (head == NULL || *head == NULL) return false;
    
    Node *curr = *head;
    Node *prev = NULL;
    
    while (curr != NULL && curr->data != value) {
        prev = curr;
        curr = curr->next;
    }
    
    if (curr == NULL) {
        return false; /* Value not found */
    }
    
    if (prev == NULL) {
        /* Deleting the head node */
        *head = curr->next;
    } else {
        prev->next = curr->next;
    }
    
    free(curr);
    return true;
}

void list_print(const Node *head) {
    const Node *curr = head;
    while (curr != NULL) {
        printf("%d -> ", curr->data);
        curr = curr->next;
    }
    printf("NULL\n");
}

void list_free(Node **head) {
    if (head == NULL || *head == NULL) return;
    
    Node *curr = *head;
    while (curr != NULL) {
        Node *next = curr->next;
        free(curr);
        curr = next;
    }
    *head = NULL;
}
