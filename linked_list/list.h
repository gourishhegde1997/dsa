/**
 * @file list.h
 * @brief Singly Linked List interface implementation in C.
 */

#ifndef LIST_H
#define LIST_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @struct Node
 * @brief Structure representing a node in a singly linked list.
 */
typedef struct Node {
    int data;           /**< Integer data held by the node */
    struct Node *next;  /**< Pointer to the next node in the list */
} Node;

/**
 * @brief Creates a new node with the specified value.
 * @param value The value to be stored in the node.
 * @return Pointer to the newly allocated Node, or NULL on failure.
 */
Node* list_create_node(int value);

/**
 * @brief Inserts a new node at the head of the list.
 * @param head Pointer to the head pointer of the list.
 * @param value The value to insert.
 * @return true if insertion was successful, false otherwise.
 */
bool list_insert_head(Node **head, int value);

/**
 * @brief Inserts a new node at the tail of the list.
 * @param head Pointer to the head pointer of the list.
 * @param value The value to insert.
 * @return true if insertion was successful, false otherwise.
 */
bool list_insert_tail(Node **head, int value);

/**
 * @brief Deletes the first occurrence of a node with the specified value.
 * @param head Pointer to the head pointer of the list.
 * @param value The value to delete.
 * @return true if a node was deleted, false if value was not found.
 */
bool list_delete_val(Node **head, int value);

/**
 * @brief Utility function to print all values in the linked list.
 * @param head Pointer to the head of the list.
 */
void list_print(const Node *head);

/**
 * @brief Frees all nodes in the linked list and sets the head pointer to NULL.
 * @param head Pointer to the head pointer of the list.
 */
void list_free(Node **head);

#endif /* LIST_H */
