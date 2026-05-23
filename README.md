# Datastructures & Algorithms (DSA) in C

A professional, premium-grade C99 codebase covering fundamental data structures, their key algorithms, and optimized solutions to highly popular product-company interview questions.

---

## 📂 Repository Structure

```text
/home/ghegde/Projects/dsa/
├── Makefile                # Unified build system (warning-free, high optimization)
├── README.md               # Visual guide and specifications
├── array/                  # Dynamic Array (Vector) Module
│   ├── dynamic_array.h     # Dynamic array interface
│   ├── dynamic_array.c     # Auto-resizing buffer logic
│   ├── dynamic_array_demo.c# Array operations demo
│   ├── q1_two_sum.c        # Two Sum: O(N) Hash Table approach
│   └── q2_merge_intervals.c# Merge Intervals: O(N log N) Sorting approach
├── linked_list/            # Singly Linked List Module
│   ├── list.h              # Singly Linked list interface
│   ├── list.c              # Linked list insert/delete/print/free logic
│   ├── list_demo.c         # Linked list demo
│   ├── q1_reverse_list.c   # Reverse Linked List (Iterative & Recursive)
│   └── q2_detect_cycle.c   # Detect Cycle Start Node (Floyd's Tortoise & Hare)
├── stack/                  # Dynamic LIFO Stack Module
│   ├── stack.h             # Stack interface
│   ├── stack.c             # Stack operations (push, pop, peek)
│   ├── stack_demo.c        # Stack usage demo
│   ├── q1_valid_parentheses.c # Balanced bracket validator
│   └── q2_next_greater.c   # Next Greater Element: O(N) Monotonic Stack
├── queue/                  # Dynamic Double-ended Queue (Deque) Module
│   ├── queue.h             # Circular buffer Deque interface
│   ├── queue.c             # Deque operations (push/pop front/back)
│   ├── queue_demo.c        # Deque usage demo
│   ├── q1_stack_using_queues.c # LIFO Adapter using single queue
│   └── q2_sliding_window.c # Sliding Window Maximum: O(N) Monotonic Deque
├── tree/                   # Binary Search Tree (BST) Module
│   ├── bst.h               # BST interface
│   ├── bst.c               # Hibbard insertion & standard traversals
│   ├── bst_demo.c          # BST demo
│   ├── q1_validate_bst.c   # Validate BST (optimal boundary check)
│   └── q2_lowest_common_ancestor.c # Lowest Common Ancestor: O(H) iterative
├── graph/                  # Graph (Adjacency List) Module
│   ├── graph.h             # Graph representation interface
│   ├── graph.c             # BFS, DFS & graph building logic
│   ├── graph_demo.c        # BFS/DFS traversal demo
│   ├── q1_detect_cycle_dfs.c # Cycle detection in Directed Graph (Coloring DFS)
│   └── q2_course_schedule.c # Course Schedule: Kahn's BFS Topological Sort
└── algorithms/             # General Search/Sort & DP Module
    ├── sorting.h / .c      # Quick Sort & Merge Sort implementations
    ├── sorting_demo.c      # Sorting algorithm demo
    ├── searching.h / .c    # Binary Search implementation
    ├── searching_demo.c    # Searching algorithm demo
    ├── q1_lcs.c            # Longest Common Subsequence: O(M*N) Dynamic Programming
    └── q2_knapsack.c       # 0/1 Knapsack: O(W) Space-Optimized Dynamic Programming
```

---

## ⚡ Quick Start

### Prerequisites
- GCC Compiler (`gcc`)
- Make Build Utility (`make`)

### Compiling all Modules and Demos
To compile everything under a warning-free environment (`-Wall -Wextra -Werror -pedantic -std=c99`):
```bash
make
```

### Running all Demos and Interview Solutions
To run all compiled programs and see the beautiful console output:
```bash
make run_all
```

### Cleaning Binaries
```bash
make clean
```

---

## 📊 Summary of Implemented Solutions & Complexities

### Data Structure Operations
| Module | Core Implementation | Time (Avg / Worst) | Space Complexity |
| :--- | :--- | :---: | :---: |
| **Array** | Dynamic Array (Vector) | $O(1) / O(N)$ (amortized insert) | $O(N)$ |
| **Linked List** | Singly Linked List | $O(1)$ head insert, $O(N)$ search | $O(N)$ |
| **Stack** | Dynamic Stack (Array-based) | $O(1)$ push/pop | $O(N)$ |
| **Queue** | Circular Buffer Deque | $O(1)$ push/pop front/back | $O(N)$ |
| **Tree** | Binary Search Tree (BST) | $O(\log N) / O(N)$ search/insert | $O(N)$ |
| **Graph** | Adjacency List Representation | $O(V + E)$ BFS & DFS traversal | $O(V + E)$ |

### Classic Interview Problems
| Problem | Category | Time Complexity | Space Complexity | Solution Approach |
| :--- | :--- | :---: | :---: | :--- |
| **Two Sum** | Array | $O(N)$ | $O(N)$ | Custom Linear Probing Hash Map |
| **Merge Intervals** | Array | $O(N \log N)$ | $O(N)$ | Pivot sorting & merging in-place |
| **Reverse Linked List** | Linked List | $O(N)$ | $O(1)$ iterative / $O(N)$ recursive | Pointer inversion |
| **Detect Cycle Start** | Linked List | $O(N)$ | $O(1)$ | Floyd's Tortoise & Hare algorithm |
| **Valid Parentheses** | Stack | $O(N)$ | $O(N)$ | Stack-based bracket pairing |
| **Next Greater Element** | Stack | $O(N)$ | $O(N)$ | Monotonic Stack right-to-left traversal |
| **Stack using Queues** | Queue | $O(N)$ push, $O(1)$ pop | $O(N)$ | Single-Queue rotation on push |
| **Sliding Window Max** | Queue | $O(N)$ | $O(K)$ | Monotonic Deque index pruning |
| **Validate BST** | Tree | $O(N)$ | $O(H)$ | Recursive boundary boundary check |
| **LCA in BST** | Tree | $O(H)$ | $O(1)$ | Split-point lookup |
| **Detect Cycle Directed**| Graph | $O(V + E)$ | $O(V)$ | Tri-color (White/Gray/Black) DFS |
| **Course Schedule** | Graph | $O(V + E)$ | $O(V + E)$ | Kahn's BFS Topological Sort |
| **LCS** | Dynamic Programming| $O(M \times N)$ | $O(M \times N)$ | 2D dynamic programming grid |
| **0/1 Knapsack** | Dynamic Programming| $O(N \times W)$ | $O(W)$ | 1D space-optimized DP |
