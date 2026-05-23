# Compiler and Flags
CC = gcc
CFLAGS = -Wall -Wextra -Werror -pedantic -std=c99 -g -O2

# Directories
DIRS = array linked_list stack queue tree graph algorithms

# Binaries destination
BIN_DIR = bin

# Find all demos and questions
DEMOS = \
    array/dynamic_array_demo \
    linked_list/list_demo \
    stack/stack_demo \
    queue/queue_demo \
    tree/bst_demo \
    graph/graph_demo

QUESTIONS = \
    array/q1_two_sum \
    array/q2_merge_intervals \
    linked_list/q1_reverse_list \
    linked_list/q2_detect_cycle \
    stack/q1_valid_parentheses \
    stack/q2_next_greater \
    queue/q1_stack_using_queues \
    queue/q2_sliding_window \
    tree/q1_validate_bst \
    tree/q2_lowest_common_ancestor \
    graph/q1_detect_cycle_dfs \
    graph/q2_course_schedule \
    algorithms/q1_lcs \
    algorithms/q2_knapsack \
    algorithms/sorting_demo \
    algorithms/searching_demo

# Target executables paths in bin/
DEMO_EXES = $(addprefix $(BIN_DIR)/, $(notdir $(DEMOS)))
QUESTION_EXES = $(addprefix $(BIN_DIR)/, $(notdir $(QUESTIONS)))

.PHONY: all clean run_all dirs

all: dirs $(DEMO_EXES) $(QUESTION_EXES)

dirs:
	@mkdir -p $(BIN_DIR)

# --- ARRAY ---
$(BIN_DIR)/dynamic_array_demo: array/dynamic_array_demo.c array/dynamic_array.c
	$(CC) $(CFLAGS) -o $@ $^

$(BIN_DIR)/q1_two_sum: array/q1_two_sum.c
	$(CC) $(CFLAGS) -o $@ $^

$(BIN_DIR)/q2_merge_intervals: array/q2_merge_intervals.c
	$(CC) $(CFLAGS) -o $@ $^

# --- LINKED LIST ---
$(BIN_DIR)/list_demo: linked_list/list_demo.c linked_list/list.c
	$(CC) $(CFLAGS) -o $@ $^

$(BIN_DIR)/q1_reverse_list: linked_list/q1_reverse_list.c linked_list/list.c
	$(CC) $(CFLAGS) -o $@ $^

$(BIN_DIR)/q2_detect_cycle: linked_list/q2_detect_cycle.c linked_list/list.c
	$(CC) $(CFLAGS) -o $@ $^

# --- STACK ---
$(BIN_DIR)/stack_demo: stack/stack_demo.c stack/stack.c
	$(CC) $(CFLAGS) -o $@ $^

$(BIN_DIR)/q1_valid_parentheses: stack/q1_valid_parentheses.c stack/stack.c
	$(CC) $(CFLAGS) -o $@ $^

$(BIN_DIR)/q2_next_greater: stack/q2_next_greater.c stack/stack.c
	$(CC) $(CFLAGS) -o $@ $^

# --- QUEUE ---
$(BIN_DIR)/queue_demo: queue/queue_demo.c queue/queue.c
	$(CC) $(CFLAGS) -o $@ $^

$(BIN_DIR)/q1_stack_using_queues: queue/q1_stack_using_queues.c queue/queue.c
	$(CC) $(CFLAGS) -o $@ $^

$(BIN_DIR)/q2_sliding_window: queue/q2_sliding_window.c queue/queue.c
	$(CC) $(CFLAGS) -o $@ $^

# --- TREE ---
$(BIN_DIR)/bst_demo: tree/bst_demo.c tree/bst.c
	$(CC) $(CFLAGS) -o $@ $^

$(BIN_DIR)/q1_validate_bst: tree/q1_validate_bst.c tree/bst.c
	$(CC) $(CFLAGS) -o $@ $^

$(BIN_DIR)/q2_lowest_common_ancestor: tree/q2_lowest_common_ancestor.c tree/bst.c
	$(CC) $(CFLAGS) -o $@ $^

# --- GRAPH ---
$(BIN_DIR)/graph_demo: graph/graph_demo.c graph/graph.c
	$(CC) $(CFLAGS) -o $@ $^

$(BIN_DIR)/q1_detect_cycle_dfs: graph/q1_detect_cycle_dfs.c graph/graph.c
	$(CC) $(CFLAGS) -o $@ $^

$(BIN_DIR)/q2_course_schedule: graph/q2_course_schedule.c graph/graph.c
	$(CC) $(CFLAGS) -o $@ $^

# --- ALGORITHMS ---
$(BIN_DIR)/sorting_demo: algorithms/sorting_demo.c algorithms/sorting.c
	$(CC) $(CFLAGS) -o $@ $^

$(BIN_DIR)/searching_demo: algorithms/searching_demo.c algorithms/searching.c
	$(CC) $(CFLAGS) -o $@ $^

$(BIN_DIR)/q1_lcs: algorithms/q1_lcs.c
	$(CC) $(CFLAGS) -o $@ $^

$(BIN_DIR)/q2_knapsack: algorithms/q2_knapsack.c
	$(CC) $(CFLAGS) -o $@ $^

# Run all targets for verification
run_all: all
	@echo "================ Running Array Demos & Questions ================"
	@./$(BIN_DIR)/dynamic_array_demo
	@./$(BIN_DIR)/q1_two_sum
	@./$(BIN_DIR)/q2_merge_intervals
	@echo "================ Running Linked List Demos & Questions ================"
	@./$(BIN_DIR)/list_demo
	@./$(BIN_DIR)/q1_reverse_list
	@./$(BIN_DIR)/q2_detect_cycle
	@echo "================ Running Stack Demos & Questions ================"
	@./$(BIN_DIR)/stack_demo
	@./$(BIN_DIR)/q1_valid_parentheses
	@./$(BIN_DIR)/q2_next_greater
	@echo "================ Running Queue Demos & Questions ================"
	@./$(BIN_DIR)/queue_demo
	@./$(BIN_DIR)/q1_stack_using_queues
	@./$(BIN_DIR)/q2_sliding_window
	@echo "================ Running Tree Demos & Questions ================"
	@./$(BIN_DIR)/bst_demo
	@./$(BIN_DIR)/q1_validate_bst
	@./$(BIN_DIR)/q2_lowest_common_ancestor
	@echo "================ Running Graph Demos & Questions ================"
	@./$(BIN_DIR)/graph_demo
	@./$(BIN_DIR)/q1_detect_cycle_dfs
	@./$(BIN_DIR)/q2_course_schedule
	@echo "================ Running General Algorithms ================"
	@./$(BIN_DIR)/sorting_demo
	@./$(BIN_DIR)/searching_demo
	@./$(BIN_DIR)/q1_lcs
	@./$(BIN_DIR)/q2_knapsack
	@echo "================ All DSA components executed successfully! ================"

clean:
	rm -rf $(BIN_DIR)
