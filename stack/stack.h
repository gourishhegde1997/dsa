/**
 * @file stack.h
 * @brief Dynamic Stack implementation in C.
 */

#ifndef STACK_H
#define STACK_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @struct Stack
 * @brief Structure representing a dynamically sized stack.
 */
typedef struct {
    int *data;         /**< Pointer to heap-allocated elements buffer */
    int top;           /**< Index of the top element (-1 when empty) */
    size_t capacity;   /**< Current maximum capacity of the stack */
} Stack;

/**
 * @brief Initializes a stack with an initial capacity.
 * @param stack Pointer to the Stack structure.
 * @param initial_capacity Initial capacity.
 * @return true if successful, false otherwise.
 */
bool stack_init(Stack *stack, size_t initial_capacity);

/**
 * @brief Pushes a value onto the stack. Resizes if full.
 * @param stack Pointer to the Stack.
 * @param value Value to push.
 * @return true if successful, false otherwise.
 */
bool stack_push(Stack *stack, int value);

/**
 * @brief Pops a value from the stack.
 * @param stack Pointer to the Stack.
 * @param popped_val Pointer to store the popped value (can be NULL).
 * @return true if popped successfully, false if stack is empty.
 */
bool stack_pop(Stack *stack, int *popped_val);

/**
 * @brief Peeks at the top value of the stack without removing it.
 * @param stack Pointer to the Stack.
 * @param peeked_val Pointer to store the top value.
 * @return true if successful, false if stack is empty.
 */
bool stack_peek(const Stack *stack, int *peeked_val);

/**
 * @brief Checks if the stack is empty.
 * @param stack Pointer to the Stack.
 * @return true if empty, false otherwise.
 */
bool stack_is_empty(const Stack *stack);

/**
 * @brief Returns the current number of elements in the stack.
 * @param stack Pointer to the Stack.
 * @return Number of elements.
 */
size_t stack_size(const Stack *stack);

/**
 * @brief Frees the memory associated with the stack.
 * @param stack Pointer to the Stack.
 */
void stack_free(Stack *stack);

#endif /* STACK_H */
