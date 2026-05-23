#include "stack.h"
#include <stdio.h>
#include <assert.h>

int main(void) {
    printf("=== Dynamic Stack Demo ===\n");
    
    Stack s;
    bool success = stack_init(&s, 2);
    assert(success);
    
    printf("Stack empty status: %s\n", stack_is_empty(&s) ? "Empty (Correct)" : "Not Empty");
    assert(stack_is_empty(&s));
    
    printf("\nPushing 100, 200, 300...\n");
    stack_push(&s, 100);
    stack_push(&s, 200);
    stack_push(&s, 300);
    
    printf("Stack size: %zu\n", stack_size(&s));
    assert(stack_size(&s) == 3);
    
    int val = 0;
    stack_peek(&s, &val);
    printf("Peek top element: %d (expected 300)\n", val);
    assert(val == 300);
    
    printf("\nPopping all elements...\n");
    while (!stack_is_empty(&s)) {
        stack_pop(&s, &val);
        printf("Popped: %d\n", val);
    }
    
    printf("\nStack empty status: %s\n", stack_is_empty(&s) ? "Empty (Correct)" : "Not Empty");
    assert(stack_is_empty(&s));
    
    stack_free(&s);
    printf("Stack freed.\n");
    
    return 0;
}
