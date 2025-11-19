#include "MUCSGraph.h"
#include "DFS.h"
#include <stdio.h>

static int time_counter;

void DFS_Visit(Vertex * vertices, int vertex_index, int countV) {
    // Mark vertex as being processed
    vertices[vertex_index].color = GRAY;
    time_counter++;
    vertices[vertex_index].d = time_counter;
    
    printf("Visiting vertex %d (d=%d)\n", vertices[vertex_index].number, vertices[vertex_index].d);
    
    // Explore all adjacent vertices
    PAdjacency adj = vertices[vertex_index].list;
    while (adj != NULL) {
        int to_vertex = adj->pEdge->to;
        
        // Find the vertex index for this 'to' vertex
        int to_index = -1;
        for (int i = 0; i < countV; i++) {
            if (vertices[i].number == to_vertex) {
                to_index = i;
                break;
            }
        }
        
        if (to_index != -1 && vertices[to_index].color == WHITE) {
            vertices[to_index].predecessor = vertices[vertex_index].number;
            DFS_Visit(vertices, to_index, countV);
        }
        
        adj = adj->next;
    }
    
    // Mark vertex as completely processed
    vertices[vertex_index].color = BLACK;
    time_counter++;
    vertices[vertex_index].f = time_counter;
    
    printf("Finished vertex %d (f=%d)\n", vertices[vertex_index].number, vertices[vertex_index].f);
}

void PrintDFS(Vertex * V, int countV, Edge * E, int countE) {
    // Initialize all vertices
    for (int i = 0; i < countV; i++) {
        V[i].color = WHITE;
        V[i].d = 0;
        V[i].f = 0;
        V[i].predecessor = -1;
    }
    
    time_counter = 0;
    
    // Build adjacency list
    BuildAdjacency(V, E, countV, countE);
    
    // Get the starting node
    int startNode = GetStartNode();
    int startIndex = -1;
    
    // Find the starting vertex index
    for (int i = 0; i < countV; i++) {
        if (V[i].number == startNode) {
            startIndex = i;
            break;
        }
    }
    
    printf("\nDFS Traversal starting from vertex %d:\n", startNode);
    printf("=========================================\n");
    
    // Start DFS from the starting node
    if (startIndex != -1) {
        DFS_Visit(V, startIndex, countV);
    }
    
    // Visit any remaining unvisited vertices
    for (int i = 0; i < countV; i++) {
        if (V[i].color == WHITE) {
            printf("\nStarting new DFS tree from vertex %d:\n", V[i].number);
            DFS_Visit(V, i, countV);
        }
    }
    
    // Print final results
    printf("\n=========================================\n");
    printf("Final DFS Results:\n");
    printf("Vertex\tColor\td\tf\tPredecessor\n");
    printf("------\t-----\t--\t--\t-----------\n");
    for (int i = 0; i < countV; i++) {
        printf("%d\t%s\t%d\t%d\t%d\n", 
               V[i].number, 
               GetColor(V[i]), 
               V[i].d, 
               V[i].f, 
               V[i].predecessor);
    }
}