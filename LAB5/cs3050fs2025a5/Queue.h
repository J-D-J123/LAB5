#ifndef _QUEUE_H
#define _QUEUE_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" 
{
#endif

// Data types
typedef struct Node {
    void *data;
    struct Node *next;
} Node;

typedef struct Queue {
    Node *front;
    Node *rear;
    int size;
} Queue;

// Prototypes
Queue* queue_create(void);
void queue_destroy(Queue *q);
bool queue_enqueue(Queue *q, void *data);
void* queue_dequeue(Queue *q);
void* queue_peek(Queue *q);
bool queue_is_empty(Queue *q);
int queue_size(Queue *q);
void queue_clear(Queue *q);

#ifdef __cplusplus
}
#endif

#endif