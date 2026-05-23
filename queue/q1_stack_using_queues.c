/**
 * @file q1_stack_using_queues.c
 * @brief Interview Question: Implement Stack using Queues (Single Queue)
 * 
 * Problem Statement:
 * Implement a last-in-first-out (LIFO) stack using only a standard queue.
 * The implemented stack should support all the functions of a normal stack 
 * (push, top, pop, and empty).
 * 
 * Solution:
 * We use a single Queue (Deque in our case, using push_back/pop_front).
 * On push, we append the element and then rotate the queue (pop front and 
 * push back) for (size - 1) times so that the newly pushed element is at the 
 * front of the queue.
 * 
 * Target Complexity:
 * - Push: O(N) where N is the number of elements in the stack.
 * - Pop/Top/Empty: O(1) time complexity.
 * - Space Complexity: O(N) storage.
 */

#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct {
    Deque q;
} MyStack;

/**
 * @brief Initializes the stack structure.
 */
MyStack* myStackCreate() {
    MyStack *obj = (MyStack *)malloc(sizeof(MyStack));
    if (obj != NULL) {
        deque_init(&obj->q, 8);
    }
    return obj;
}

/**
 * @brief Pushes element x onto stack.
 */
void myStackPush(MyStack* obj, int x) {
    if (obj == NULL) return;
    
    size_t size = deque_size(&obj->q);
    deque_push_back(&obj->q, x);
    
    /* Rotate the queue to make the new element the front */
    for (size_t i = 0; i < size; i++) {
        int temp = 0;
        deque_pop_front(&obj->q, &temp);
        deque_push_back(&obj->q, temp);
    }
}

/**
 * @brief Removes the element on top of the stack and returns that element.
 */
int myStackPop(MyStack* obj) {
    int val = 0;
    if (obj != NULL) {
        deque_pop_front(&obj->q, &val);
    }
    return val;
}

/**
 * @brief Get the top element.
 */
int myStackTop(MyStack* obj) {
    int val = 0;
    if (obj != NULL) {
        deque_get_front(&obj->q, &val);
    }
    return val;
}

/**
 * @brief Returns whether the stack is empty.
 */
bool myStackEmpty(MyStack* obj) {
    if (obj == NULL) return true;
    return deque_is_empty(&obj->q);
}

/**
 * @brief Frees the stack memory.
 */
void myStackFree(MyStack* obj) {
    if (obj == NULL) return;
    deque_free(&obj->q);
    free(obj);
}

int main(void) {
    printf("=== Interview Question: Implement Stack using Queues ===\n");
    
    MyStack *st = myStackCreate();
    printf("Created Stack. Empty: %s\n", myStackEmpty(st) ? "true" : "false");
    assert(myStackEmpty(st) == true);
    
    printf("\nPushing 1, 2, 3 onto stack...\n");
    myStackPush(st, 1);
    myStackPush(st, 2);
    myStackPush(st, 3);
    
    printf("Top element: %d (expected 3)\n", myStackTop(st));
    assert(myStackTop(st) == 3);
    
    printf("Popped: %d (expected 3)\n", myStackPop(st));
    assert(myStackTop(st) == 2);
    
    printf("Popped: %d (expected 2)\n", myStackPop(st));
    printf("Popped: %d (expected 1)\n", myStackPop(st));
    
    printf("\nStack Empty: %s\n", myStackEmpty(st) ? "true" : "false");
    assert(myStackEmpty(st) == true);
    
    myStackFree(st);
    printf("Stack freed.\n");
    return 0;
}
