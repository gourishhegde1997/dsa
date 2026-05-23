/**
 * @file q1_detect_cycle_dfs.c
 * @brief Interview Question: Detect Cycle in a Directed Graph (DFS Coloring)
 * 
 * Problem Statement:
 * Given a directed graph, detect if it contains a cycle.
 * 
 * Solution:
 * We use DFS with three colors (vertex states):
 * - WHITE (0): Unvisited node.
 * - GRAY (1): Node is in current DFS recursion stack (active).
 * - BLACK (2): Node and all its descendants are fully processed.
 * 
 * If a neighbor vertex in GRAY state is encountered during traversal, a back 
 * edge exists, signifying a cycle.
 * 
 * Target Complexity:
 * - Time Complexity: O(V + E) where V is vertices and E is edges.
 * - Space Complexity: O(V) for the coloring array and call stack.
 */

#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define WHITE 0
#define GRAY  1
#define BLACK 2

static bool isCyclicDFS(const Graph *graph, int u, int *color) {
    color[u] = GRAY; /* Mark node as active in current stack */
    
    AdjListNode *temp = graph->array[u].head;
    while (temp != NULL) {
        int v = temp->dest;
        
        if (color[v] == GRAY) {
            /* Cycle detected! */
            return true;
        }
        
        if (color[v] == WHITE) {
            if (isCyclicDFS(graph, v, color)) {
                return true;
            }
        }
        
        temp = temp->next;
    }
    
    color[u] = BLACK; /* Mark node as fully processed */
    return false;
}

/**
 * @brief Detects if a directed graph contains any cycle.
 * @param graph Pointer to the directed Graph.
 * @return true if a cycle is present, false otherwise.
 */
bool graph_has_cycle(const Graph *graph) {
    if (graph == NULL) return false;
    
    int *color = (int *)calloc(graph->num_vertices, sizeof(int));
    if (color == NULL) return false;
    
    /* Handle disconnected components */
    for (int i = 0; i < graph->num_vertices; i++) {
        if (color[i] == WHITE) {
            if (isCyclicDFS(graph, i, color)) {
                free(color);
                return true;
            }
        }
    }
    
    free(color);
    return false;
}

int main(void) {
    printf("=== Interview Question: Detect Cycle in Directed Graph ===\n");
    
    /* Create a directed graph with 4 vertices */
    Graph *g1 = graph_create(4, true);
    assert(g1 != NULL);
    
    /* Cyclic graph: 0 -> 1 -> 2 -> 0 */
    graph_add_edge(g1, 0, 1);
    graph_add_edge(g1, 1, 2);
    graph_add_edge(g1, 2, 0);
    graph_add_edge(g1, 2, 3);
    
    printf("Graph 1 (Directed, has cycle 0->1->2->0):\n");
    graph_print(g1);
    bool cyclic = graph_has_cycle(g1);
    printf("Has cycle: %s (expected true)\n", cyclic ? "true" : "false");
    assert(cyclic == true);
    graph_free(g1);
    
    /* Create an acyclic directed graph with 4 vertices */
    Graph *g2 = graph_create(4, true);
    assert(g2 != NULL);
    
    /* Acyclic graph: 0 -> 1 -> 2 -> 3 */
    graph_add_edge(g2, 0, 1);
    graph_add_edge(g2, 0, 2);
    graph_add_edge(g2, 1, 2);
    graph_add_edge(g2, 2, 3);
    
    printf("\nGraph 2 (Directed, acyclic):\n");
    graph_print(g2);
    cyclic = graph_has_cycle(g2);
    printf("Has cycle: %s (expected false)\n", cyclic ? "true" : "false");
    assert(cyclic == false);
    graph_free(g2);
    
    return 0;
}
