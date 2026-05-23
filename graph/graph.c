#include "graph.h"
#include <stdio.h>
#include <stdlib.h>

Graph* graph_create(int num_vertices, bool is_directed) {
    if (num_vertices <= 0) return NULL;
    
    Graph *graph = (Graph *)malloc(sizeof(Graph));
    if (graph == NULL) return NULL;
    
    graph->num_vertices = num_vertices;
    graph->is_directed = is_directed;
    
    graph->array = (AdjList *)malloc(num_vertices * sizeof(AdjList));
    if (graph->array == NULL) {
        free(graph);
        return NULL;
    }
    
    for (int i = 0; i < num_vertices; i++) {
        graph->array[i].head = NULL;
    }
    
    return graph;
}

static AdjListNode* create_node(int dest) {
    AdjListNode *new_node = (AdjListNode *)malloc(sizeof(AdjListNode));
    if (new_node == NULL) return NULL;
    new_node->dest = dest;
    new_node->next = NULL;
    return new_node;
}

bool graph_add_edge(Graph *graph, int src, int dest) {
    if (graph == NULL || src < 0 || src >= graph->num_vertices || 
        dest < 0 || dest >= graph->num_vertices) {
        return false;
    }
    
    /* Add edge from src to dest */
    AdjListNode *new_node = create_node(dest);
    if (new_node == NULL) return false;
    
    new_node->next = graph->array[src].head;
    graph->array[src].head = new_node;
    
    /* If undirected, add edge from dest to src as well */
    if (!graph->is_directed) {
        new_node = create_node(src);
        if (new_node == NULL) return false;
        new_node->next = graph->array[dest].head;
        graph->array[dest].head = new_node;
    }
    
    return true;
}

void graph_bfs(const Graph *graph, int start_vertex) {
    if (graph == NULL || start_vertex < 0 || start_vertex >= graph->num_vertices) return;
    
    bool *visited = (bool *)calloc(graph->num_vertices, sizeof(bool));
    if (visited == NULL) return;
    
    /* Simple local queue */
    int *queue = (int *)malloc(graph->num_vertices * sizeof(int));
    if (queue == NULL) {
        free(visited);
        return;
    }
    int front = 0, rear = 0;
    
    /* Enqueue start vertex */
    visited[start_vertex] = true;
    queue[rear++] = start_vertex;
    
    printf("BFS starting from vertex %d: ", start_vertex);
    
    while (front < rear) {
        int curr = queue[front++];
        printf("%d ", curr);
        
        AdjListNode *temp = graph->array[curr].head;
        while (temp != NULL) {
            int adj_v = temp->dest;
            if (!visited[adj_v]) {
                visited[adj_v] = true;
                queue[rear++] = adj_v;
            }
            temp = temp->next;
        }
    }
    printf("\n");
    
    free(queue);
    free(visited);
}

static void dfs_helper(const Graph *graph, int vertex, bool *visited) {
    visited[vertex] = true;
    printf("%d ", vertex);
    
    AdjListNode *temp = graph->array[vertex].head;
    while (temp != NULL) {
        int adj_v = temp->dest;
        if (!visited[adj_v]) {
            dfs_helper(graph, adj_v, visited);
        }
        temp = temp->next;
    }
}

void graph_dfs(const Graph *graph, int start_vertex) {
    if (graph == NULL || start_vertex < 0 || start_vertex >= graph->num_vertices) return;
    
    bool *visited = (bool *)calloc(graph->num_vertices, sizeof(bool));
    if (visited == NULL) return;
    
    printf("DFS starting from vertex %d: ", start_vertex);
    dfs_helper(graph, start_vertex, visited);
    printf("\n");
    
    free(visited);
}

void graph_print(const Graph *graph) {
    if (graph == NULL) return;
    
    for (int v = 0; v < graph->num_vertices; v++) {
        AdjListNode *temp = graph->array[v].head;
        printf("Vertex %d: ", v);
        while (temp != NULL) {
            printf("-> %d ", temp->dest);
            temp = temp->next;
        }
        printf("\n");
    }
}

void graph_free(Graph *graph) {
    if (graph == NULL) return;
    
    for (int v = 0; v < graph->num_vertices; v++) {
        AdjListNode *curr = graph->array[v].head;
        while (curr != NULL) {
            AdjListNode *next = curr->next;
            free(curr);
            curr = next;
        }
    }
    
    free(graph->array);
    free(graph);
}
