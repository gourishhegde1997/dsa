#include "dynamic_array.h"
#include <stdio.h>
#include <stdlib.h>

bool da_init(DynamicArray *array, size_t initial_capacity) {
    if (array == NULL) return false;
    
    array->size = 0;
    array->capacity = initial_capacity;
    
    if (initial_capacity > 0) {
        array->data = (int *)malloc(initial_capacity * sizeof(int));
        if (array->data == NULL) {
            array->capacity = 0;
            return false;
        }
    } else {
        array->data = NULL;
    }
    
    return true;
}

static bool da_resize(DynamicArray *array, size_t new_capacity) {
    if (array == NULL) return false;
    
    int *new_data = (int *)realloc(array->data, new_capacity * sizeof(int));
    if (new_data == NULL) {
        return false;
    }
    
    array->data = new_data;
    array->capacity = new_capacity;
    return true;
}

bool da_push_back(DynamicArray *array, int value) {
    if (array == NULL) return false;
    
    if (array->size >= array->capacity) {
        size_t new_capacity = (array->capacity == 0) ? 2 : array->capacity * 2;
        if (!da_resize(array, new_capacity)) {
            return false;
        }
    }
    
    array->data[array->size++] = value;
    return true;
}

bool da_pop_back(DynamicArray *array, int *popped_val) {
    if (array == NULL || array->size == 0) return false;
    
    array->size--;
    if (popped_val != NULL) {
        *popped_val = array->data[array->size];
    }
    
    // Optional: downsize capacity if size falls below capacity/4 to conserve memory
    return true;
}

bool da_insert_at(DynamicArray *array, size_t index, int value) {
    if (array == NULL || index > array->size) return false;
    
    if (array->size >= array->capacity) {
        size_t new_capacity = (array->capacity == 0) ? 2 : array->capacity * 2;
        if (!da_resize(array, new_capacity)) {
            return false;
        }
    }
    
    // Shift elements to the right
    for (size_t i = array->size; i > index; i--) {
        array->data[i] = array->data[i - 1];
    }
    
    array->data[index] = value;
    array->size++;
    return true;
}

bool da_delete_at(DynamicArray *array, size_t index, int *deleted_val) {
    if (array == NULL || index >= array->size) return false;
    
    if (deleted_val != NULL) {
        *deleted_val = array->data[index];
    }
    
    // Shift elements to the left
    for (size_t i = index; i < array->size - 1; i++) {
        array->data[i] = array->data[i + 1];
    }
    
    array->size--;
    return true;
}

bool da_get(const DynamicArray *array, size_t index, int *out_val) {
    if (array == NULL || index >= array->size || out_val == NULL) return false;
    
    *out_val = array->data[index];
    return true;
}

bool da_set(DynamicArray *array, size_t index, int value) {
    if (array == NULL || index >= array->size) return false;
    
    array->data[index] = value;
    return true;
}

void da_print(const DynamicArray *array) {
    if (array == NULL) return;
    printf("[");
    for (size_t i = 0; i < array->size; i++) {
        printf("%d", array->data[i]);
        if (i < array->size - 1) {
            printf(", ");
        }
    }
    printf("] (size: %zu, capacity: %zu)\n", array->size, array->capacity);
}

void da_free(DynamicArray *array) {
    if (array == NULL) return;
    free(array->data);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
}
