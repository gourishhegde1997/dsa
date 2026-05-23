/**
 * @file queue.h
 * @brief Dynamic Double-ended Queue (Deque) and Circular Queue implementation in C.
 */

#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @struct Deque
 * @brief Double-ended Queue structure implementing circular array logic.
 */
typedef struct {
    int *data;         /**< Pointer to circular array */
    int front;         /**< Index of the front element */
    int rear;          /**< Index of the rear element */
    size_t size;       /**< Current size of the deque */
    size_t capacity;   /**< Capacity of the deque */
} Deque;

/**
 * @brief Initializes a Deque with a given initial capacity.
 * @param deque Pointer to the Deque.
 * @param initial_capacity Initial capacity.
 * @return true if successful, false otherwise.
 */
bool deque_init(Deque *deque, size_t initial_capacity);

/**
 * @brief Pushes a value to the front of the deque. Resizes if full.
 * @param deque Pointer to the Deque.
 * @param value Value to push.
 * @return true if successful, false otherwise.
 */
bool deque_push_front(Deque *deque, int value);

/**
 * @brief Pushes a value to the back of the deque. Resizes if full.
 * @param deque Pointer to the Deque.
 * @param value Value to push.
 * @return true if successful, false otherwise.
 */
bool deque_push_back(Deque *deque, int value);

/**
 * @brief Pops a value from the front of the deque.
 * @param deque Pointer to the Deque.
 * @param popped_val Pointer to store the popped value (can be NULL).
 * @return true if successful, false if empty.
 */
bool deque_pop_front(Deque *deque, int *popped_val);

/**
 * @brief Pops a value from the back of the deque.
 * @param deque Pointer to the Deque.
 * @param popped_val Pointer to store the popped value (can be NULL).
 * @return true if successful, false if empty.
 */
bool deque_pop_back(Deque *deque, int *popped_val);

/**
 * @brief Gets the front element without popping.
 * @param deque Pointer to the Deque.
 * @param front_val Pointer to store the front value.
 * @return true if successful, false if empty.
 */
bool deque_get_front(const Deque *deque, int *front_val);

/**
 * @brief Gets the back element without popping.
 * @param deque Pointer to the Deque.
 * @param back_val Pointer to store the back value.
 * @return true if successful, false if empty.
 */
bool deque_get_back(const Deque *deque, int *back_val);

/**
 * @brief Checks if the deque is empty.
 * @param deque Pointer to the Deque.
 * @return true if empty, false otherwise.
 */
bool deque_is_empty(const Deque *deque);

/**
 * @brief Returns the current number of elements in the deque.
 * @param deque Pointer to the Deque.
 * @return Current size.
 */
size_t deque_size(const Deque *deque);

/**
 * @brief Frees the deque and releases its memory.
 * @param deque Pointer to the Deque.
 */
void deque_free(Deque *deque);

#endif /* QUEUE_H */
