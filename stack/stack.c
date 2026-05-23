#include "stack.h"
#include <stdio.h>
#include <stdlib.h>

bool stack_init(Stack *stack, size_t initial_capacity) {
    if (stack == NULL) return false;
    
    stack->top = -1;
    stack->capacity = initial_capacity;
    
    if (initial_capacity > 0) {
        stack->data = (int *)malloc(initial_capacity * sizeof(int));
        if (stack->data == NULL) {
            stack->capacity = 0;
            return false;
        }
    } else {
        stack->data = NULL;
    }
    
    return true;
}

static bool stack_resize(Stack *stack, size_t new_capacity) {
    if (stack == NULL) return false;
    
    int *new_data = (int *)realloc(stack->data, new_capacity * sizeof(int));
    if (new_data == NULL) {
        return false;
    }
    
    stack->data = new_data;
    stack->capacity = new_capacity;
    return true;
}

bool stack_push(Stack *stack, int value) {
    if (stack == NULL) return false;
    
    if ((size_t)(stack->top + 1) >= stack->capacity) {
        size_t new_capacity = (stack->capacity == 0) ? 2 : stack->capacity * 2;
        if (!stack_resize(stack, new_capacity)) {
            return false;
        }
    }
    
    stack->data[++stack->top] = value;
    return true;
}

bool stack_pop(Stack *stack, int *popped_val) {
    if (stack == NULL || stack->top < 0) return false;
    
    if (popped_val != NULL) {
        *popped_val = stack->data[stack->top];
    }
    
    stack->top--;
    return true;
}

bool stack_peek(const Stack *stack, int *peeked_val) {
    if (stack == NULL || stack->top < 0 || peeked_val == NULL) return false;
    
    *peeked_val = stack->data[stack->top];
    return true;
}

bool stack_is_empty(const Stack *stack) {
    return (stack == NULL || stack->top < 0);
}

size_t stack_size(const Stack *stack) {
    if (stack == NULL || stack->top < 0) return 0;
    return (size_t)(stack->top + 1);
}

void stack_free(Stack *stack) {
    if (stack == NULL) return;
    free(stack->data);
    stack->data = NULL;
    stack->capacity = 0;
    stack->top = -1;
}
