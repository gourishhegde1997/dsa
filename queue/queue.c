#include "queue.h"
#include <stdio.h>
#include <stdlib.h>

bool deque_init(Deque *deque, size_t initial_capacity) {
    if (deque == NULL) return false;
    
    deque->size = 0;
    deque->capacity = initial_capacity;
    deque->front = -1;
    deque->rear = -1;
    
    if (initial_capacity > 0) {
        deque->data = (int *)malloc(initial_capacity * sizeof(int));
        if (deque->data == NULL) {
            deque->capacity = 0;
            return false;
        }
    } else {
        deque->data = NULL;
    }
    
    return true;
}

static bool deque_resize(Deque *deque, size_t new_capacity) {
    if (deque == NULL) return false;
    
    int *new_data = (int *)malloc(new_capacity * sizeof(int));
    if (new_data == NULL) {
        return false;
    }
    
    // Copy circular elements into flat order in the new array
    for (size_t i = 0; i < deque->size; i++) {
        new_data[i] = deque->data[(deque->front + i) % deque->capacity];
    }
    
    free(deque->data);
    deque->data = new_data;
    deque->front = 0;
    deque->rear = (deque->size == 0) ? -1 : (int)(deque->size - 1);
    deque->capacity = new_capacity;
    return true;
}

bool deque_push_front(Deque *deque, int value) {
    if (deque == NULL) return false;
    
    if (deque->size >= deque->capacity) {
        size_t new_cap = (deque->capacity == 0) ? 2 : deque->capacity * 2;
        if (!deque_resize(deque, new_cap)) {
            return false;
        }
    }
    
    if (deque->size == 0) {
        deque->front = 0;
        deque->rear = 0;
    } else {
        deque->front = (deque->front - 1 + (int)deque->capacity) % (int)deque->capacity;
    }
    
    deque->data[deque->front] = value;
    deque->size++;
    return true;
}

bool deque_push_back(Deque *deque, int value) {
    if (deque == NULL) return false;
    
    if (deque->size >= deque->capacity) {
        size_t new_cap = (deque->capacity == 0) ? 2 : deque->capacity * 2;
        if (!deque_resize(deque, new_cap)) {
            return false;
        }
    }
    
    if (deque->size == 0) {
        deque->front = 0;
        deque->rear = 0;
    } else {
        deque->rear = (deque->rear + 1) % (int)deque->capacity;
    }
    
    deque->data[deque->rear] = value;
    deque->size++;
    return true;
}

bool deque_pop_front(Deque *deque, int *popped_val) {
    if (deque == NULL || deque->size == 0) return false;
    
    if (popped_val != NULL) {
        *popped_val = deque->data[deque->front];
    }
    
    deque->front = (deque->front + 1) % (int)deque->capacity;
    deque->size--;
    
    if (deque->size == 0) {
        deque->front = -1;
        deque->rear = -1;
    }
    
    return true;
}

bool deque_pop_back(Deque *deque, int *popped_val) {
    if (deque == NULL || deque->size == 0) return false;
    
    if (popped_val != NULL) {
        *popped_val = deque->data[deque->rear];
    }
    
    deque->rear = (deque->rear - 1 + (int)deque->capacity) % (int)deque->capacity;
    deque->size--;
    
    if (deque->size == 0) {
        deque->front = -1;
        deque->rear = -1;
    }
    
    return true;
}

bool deque_get_front(const Deque *deque, int *front_val) {
    if (deque == NULL || deque->size == 0 || front_val == NULL) return false;
    *front_val = deque->data[deque->front];
    return true;
}

bool deque_get_back(const Deque *deque, int *back_val) {
    if (deque == NULL || deque->size == 0 || back_val == NULL) return false;
    *back_val = deque->data[deque->rear];
    return true;
}

bool deque_is_empty(const Deque *deque) {
    return (deque == NULL || deque->size == 0);
}

size_t deque_size(const Deque *deque) {
    if (deque == NULL) return 0;
    return deque->size;
}

void deque_free(Deque *deque) {
    if (deque == NULL) return;
    free(deque->data);
    deque->data = NULL;
    deque->size = 0;
    deque->capacity = 0;
    deque->front = -1;
    deque->rear = -1;
}
