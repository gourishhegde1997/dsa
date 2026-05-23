/**
 * @file q2_course_schedule.c
 * @brief Interview Question: Course Schedule (Topological Sort / Kahn's BFS Algorithm)
 * 
 * Problem Statement:
 * There are a total of numCourses courses you have to take, labeled from 0 to 
 * numCourses - 1. You are given an array prerequisites where prerequisites[i] = 
 * [a_i, b_i] indicates that you must take course b_i first if you want to take 
 * course a_i. Return true if you can finish all courses. Otherwise, return false.
 * 
 * Solution:
 * We construct a directed graph where an edge from b_i to a_i denotes that course 
 * b_i is a prerequisite for a_i. We then apply Kahn's Algorithm (in-degree BFS):
 * 1. Calculate the in-degree of each vertex.
 * 2. Enqueue all vertices with in-degree 0.
 * 3. Pop a vertex, decrement the in-degree of all its adjacent vertices. If any 
 *    in-degree becomes 0, enqueue it.
 * 4. If the number of popped vertices equals numCourses, then a valid schedule 
 *    exists (no cycle).
 * 
 * Target Complexity:
 * - Time Complexity: O(V + E) where V is numCourses and E is prerequisites.
 * - Space Complexity: O(V + E) for Graph storage and auxiliary structures.
 */

#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

/**
 * @brief Determines if all courses can be finished.
 * @param numCourses Number of courses.
 * @param prerequisites Array of prerequisite pairs.
 * @param prereqSize Total number of prerequisites.
 * @return true if all courses can be finished, false otherwise.
 */
bool canFinish(int numCourses, int (*prerequisites)[2], int prereqSize) {
    if (numCourses <= 0) return true;
    
    /* 1. Build Directed Graph and calculate in-degrees */
    Graph *g = graph_create(numCourses, true);
    if (g == NULL) return false;
    
    int *in_degree = (int *)calloc(numCourses, sizeof(int));
    if (in_degree == NULL) {
        graph_free(g);
        return false;
    }
    
    for (int i = 0; i < prereqSize; i++) {
        int dest = prerequisites[i][0];
        int src = prerequisites[i][1];
        graph_add_edge(g, src, dest);
        in_degree[dest]++;
    }
    
    /* 2. Initialize Queue with in-degree 0 nodes */
    int *queue = (int *)malloc(numCourses * sizeof(int));
    if (queue == NULL) {
        free(in_degree);
        graph_free(g);
        return false;
    }
    int front = 0, rear = 0;
    
    for (int i = 0; i < numCourses; i++) {
        if (in_degree[i] == 0) {
            queue[rear++] = i;
        }
    }
    
    int processed_count = 0;
    
    /* 3. Process BFS */
    while (front < rear) {
        int u = queue[front++];
        processed_count++;
        
        AdjListNode *temp = g->array[u].head;
        while (temp != NULL) {
            int v = temp->dest;
            in_degree[v]--;
            if (in_degree[v] == 0) {
                queue[rear++] = v;
            }
            temp = temp->next;
        }
    }
    
    /* 4. Cleanup and check if a topological sort was fully generated */
    free(queue);
    free(in_degree);
    graph_free(g);
    
    return (processed_count == numCourses);
}

int main(void) {
    printf("=== Interview Question: Course Schedule ===\n");
    
    /* Test Case 1: Possible Schedule
     * numCourses = 2, prerequisites = [[1, 0]]
     * Means course 0 must be completed before course 1. (Valid)
     */
    int numCourses1 = 2;
    int prereqs1[][2] = {{1, 0}};
    int size1 = sizeof(prereqs1) / sizeof(prereqs1[0]);
    
    printf("Courses: 2, Prerequisites: [[1, 0]] -> Can Finish: %s (expected true)\n", 
           canFinish(numCourses1, prereqs1, size1) ? "true" : "false");
    assert(canFinish(numCourses1, prereqs1, size1) == true);
    
    /* Test Case 2: Impossible Schedule (Cyclic prerequisite)
     * numCourses = 2, prerequisites = [[1, 0], [0, 1]]
     * Course 0 requires 1, and course 1 requires 0. (Deadlock cycle)
     */
    int numCourses2 = 2;
    int prereqs2[][2] = {{1, 0}, {0, 1}};
    int size2 = sizeof(prereqs2) / sizeof(prereqs2[0]);
    
    printf("Courses: 2, Prerequisites: [[1, 0], [0, 1]] -> Can Finish: %s (expected false)\n", 
           canFinish(numCourses2, prereqs2, size2) ? "true" : "false");
    assert(canFinish(numCourses2, prereqs2, size2) == false);
    
    return 0;
}
