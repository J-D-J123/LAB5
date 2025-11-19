#include "MUCSGraph.h"
#include "queue.h"
#include "BFS.h"
#include <stdio.h>
#include <limits.h>

void PrintBFS(Vertex * V, int countV, Edge * E, int countE, int s) {
    // Initialize all vertices
    for (int i = 0; i < countV; i++) {
        V[i].color = WHITE;
        V[i].d = INT_MAX;  // Distance infinity
        V[i].predecessor = -1;
    }
    
    // Build adjacency list
    BuildAdjacency(V, E, countV, countE);
    
    // Find the starting vertex index
    int startIndex = -1;
    for (int i = 0; i < countV; i++) {
        if (V[i].number == s) {
            startIndex = i;
            break;
        }
    }
    
    if (startIndex == -1) {
        printf("Error: Starting vertex %d not found!\n", s);
        return;
    }
    
    // Initialize the starting vertex
    V[startIndex].color = GRAY;
    V[startIndex].d = 0;
    V[startIndex].predecessor = -1;
    
    // Create queue and enqueue starting vertex
    Queue * q = queue_create();
    if (q == NULL) {
        printf("Error: Failed to create queue!\n");
        return;
    }
    
    queue_enqueue(q, &V[startIndex]);
    
    printf("\nBFS Traversal starting from vertex %d:\n", s);
    printf("=========================================\n");
    
    // BFS main loop
    while (!queue_is_empty(q)) {
        Vertex * u = (Vertex *)queue_dequeue(q);
        
        printf("Visiting vertex %d (distance=%d)\n", u->number, u->d);
        
        // Explore all adjacent vertices
        PAdjacency adj = u->list;
        while (adj != NULL) {
            int to_vertex = adj->pEdge->to;
            
            // Find the vertex index for this 'to' vertex
            int to_index = -1;
            for (int i = 0; i < countV; i++) {
                if (V[i].number == to_vertex) {
                    to_index = i;
                    break;
                }
            }
            
            if (to_index != -1 && V[to_index].color == WHITE) {
                V[to_index].color = GRAY;
                V[to_index].d = u->d + 1;
                V[to_index].predecessor = u->number;
                queue_enqueue(q, &V[to_index]);
                
                printf("  Discovered vertex %d (distance=%d, predecessor=%d)\n", 
                       V[to_index].number, V[to_index].d, V[to_index].predecessor);
            }
            
            adj = adj->next;
        }
        
        u->color = BLACK;
    }
    
    // Clean up queue
    queue_destroy(q);
    
    // Print final results
    printf("\n=========================================\n");
    printf("Final BFS Results:\n");
    printf("Vertex\tColor\tDistance\tPredecessor\n");
    printf("------\t-----\t--------\t-----------\n");
    for (int i = 0; i < countV; i++) {
        char distance_str[20];
        if (V[i].d == INT_MAX) {
            sprintf(distance_str, "INF");
        } else {
            sprintf(distance_str, "%d", V[i].d);
        }
        
        printf("%d\t%s\t%s\t\t%d\n", 
               V[i].number, 
               GetColor(V[i]), 
               distance_str,
               V[i].predecessor);
    }
    
    // Print unreachable vertices if any
    int unreachable = 0;
    for (int i = 0; i < countV; i++) {
        if (V[i].d == INT_MAX) {
            if (!unreachable) {
                printf("\nUnreachable vertices from vertex %d:\n", s);
                unreachable = 1;
            }
            printf("  Vertex %d\n", V[i].number);
        }
    }
}