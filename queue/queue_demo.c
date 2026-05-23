#include "queue.h"
#include <stdio.h>
#include <assert.h>

int main(void) {
    printf("=== Dynamic Deque (Double-ended Queue) Demo ===\n");
    
    Deque dq;
    bool success = deque_init(&dq, 2);
    assert(success);
    
    printf("Pushing 10, 20 to back...\n");
    deque_push_back(&dq, 10);
    deque_push_back(&dq, 20);
    
    printf("Pushing 5, 2 to front...\n");
    deque_push_front(&dq, 5);
    deque_push_front(&dq, 2);
    
    int val = 0;
    deque_get_front(&dq, &val);
    printf("Front: %d (expected 2)\n", val);
    assert(val == 2);
    
    deque_get_back(&dq, &val);
    printf("Back: %d (expected 20)\n", val);
    assert(val == 20);
    
    printf("\nPopping from front:\n");
    deque_pop_front(&dq, &val);
    printf("Popped front: %d (expected 2)\n", val);
    assert(val == 2);
    
    printf("\nPopping from back:\n");
    deque_pop_back(&dq, &val);
    printf("Popped back: %d (expected 20)\n", val);
    assert(val == 20);
    
    printf("\nRemaining size: %zu (expected 2)\n", deque_size(&dq));
    assert(deque_size(&dq) == 2);
    
    deque_free(&dq);
    printf("\nDeque freed.\n");
    return 0;
}
