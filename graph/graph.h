/**
 * @file graph.h
 * @brief Graph (Adjacency List) interface implementation in C.
 */

#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>
#include <stddef.h>

/**
 * @struct AdjListNode
 * @brief Node representing an edge in adjacency list.
 */
typedef struct AdjListNode {
    int dest;                   /**< Destination vertex index */
    struct AdjListNode *next;   /**< Pointer to next adjacent vertex node */
} AdjListNode;

/**
 * @struct AdjList
 * @brief List representing adjacent vertices for a single vertex.
 */
typedef struct {
    AdjListNode *head;          /**< Head pointer of adjacency list */
} AdjList;

/**
 * @struct Graph
 * @brief Structure representing the graph.
 */
typedef struct {
    int num_vertices;           /**< Total number of vertices in the graph */
    bool is_directed;           /**< Flag specifying if directed or undirected */
    AdjList *array;             /**< Array of adjacency lists */
} Graph;

/**
 * @brief Creates a Graph with the specified number of vertices.
 * @param num_vertices Number of vertices.
 * @param is_directed True if directed, false if undirected.
 * @return Pointer to the newly allocated Graph, or NULL.
 */
Graph* graph_create(int num_vertices, bool is_directed);

/**
 * @brief Adds an edge between source and destination vertices.
 * @param graph Pointer to the Graph.
 * @param src Source vertex.
 * @param dest Destination vertex.
 * @return true if successful, false otherwise.
 */
bool graph_add_edge(Graph *graph, int src, int dest);

/**
 * @brief Performs a Breadth-First Search (BFS) starting from a given vertex.
 * @param graph Pointer to the Graph.
 * @param start_vertex The vertex to begin traversal from.
 */
void graph_bfs(const Graph *graph, int start_vertex);

/**
 * @brief Performs a Depth-First Search (DFS) starting from a given vertex.
 * @param graph Pointer to the Graph.
 * @param start_vertex The vertex to begin traversal from.
 */
void graph_dfs(const Graph *graph, int start_vertex);

/**
 * @brief Prints the representation of the Graph's adjacency list.
 * @param graph Pointer to the Graph.
 */
void graph_print(const Graph *graph);

/**
 * @brief Frees the Graph and all its adjacency list nodes.
 * @param graph Pointer to the Graph.
 */
void graph_free(Graph *graph);

#endif /* GRAPH_H */
