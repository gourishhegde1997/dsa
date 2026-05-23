#include "dynamic_array.h"
#include <stdio.h>
#include <assert.h>

int main(void) {
    printf("=== Dynamic Array (Vector) Demo ===\n");
    
    DynamicArray arr;
    bool success = da_init(&arr, 2);
    assert(success);
    
    printf("Initial empty array:\n");
    da_print(&arr);
    
    printf("\nPushing 10, 20, 30, 40...\n");
    da_push_back(&arr, 10);
    da_push_back(&arr, 20);
    da_push_back(&arr, 30);
    da_push_back(&arr, 40);
    da_print(&arr);
    
    printf("\nInserting 15 at index 1 and 25 at index 3...\n");
    da_insert_at(&arr, 1, 15);
    da_insert_at(&arr, 3, 25);
    da_print(&arr);
    
    int val = 0;
    da_get(&arr, 2, &val);
    printf("\nElement at index 2 is: %d (expected 20)\n", val);
    assert(val == 20);
    
    printf("\nSetting index 2 to 99...\n");
    da_set(&arr, 2, 99);
    da_print(&arr);
    
    printf("\nPopping two elements from back...\n");
    da_pop_back(&arr, &val);
    printf("Popped: %d\n", val);
    da_pop_back(&arr, &val);
    printf("Popped: %d\n", val);
    da_print(&arr);
    
    printf("\nDeleting index 1...\n");
    da_delete_at(&arr, 1, &val);
    printf("Deleted: %d\n", val);
    da_print(&arr);
    
    da_free(&arr);
    printf("\nArray freed.\n");
    return 0;
}
