#include "graph.h"
#include <stdio.h>
#include <assert.h>

int main(void) {
    printf("=== Adjacency List Graph Demo ===\n");
    
    /* Create an undirected graph with 5 vertices */
    Graph *g = graph_create(5, false);
    assert(g != NULL);
    
    graph_add_edge(g, 0, 1);
    graph_add_edge(g, 0, 4);
    graph_add_edge(g, 1, 2);
    graph_add_edge(g, 1, 3);
    graph_add_edge(g, 1, 4);
    graph_add_edge(g, 2, 3);
    graph_add_edge(g, 3, 4);
    
    printf("\nGraph representation:\n");
    graph_print(g);
    
    printf("\nRunning Graph Traversals:\n");
    graph_bfs(g, 0);
    graph_dfs(g, 0);
    
    graph_free(g);
    printf("\nGraph freed.\n");
    return 0;
}
