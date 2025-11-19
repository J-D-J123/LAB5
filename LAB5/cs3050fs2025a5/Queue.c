#include "queue.h"
#include <stdlib.h>

Queue* queue_create(void) {
    Queue *q = (Queue*)malloc(sizeof(Queue));
    if (q == NULL) {
        return NULL;
    }
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
    return q;
}

void queue_destroy(Queue *q) {
    if (q == NULL) {
        return;
    }
    queue_clear(q);
    free(q);
}

bool queue_enqueue(Queue *q, void *data) {
    if (q == NULL) {
        return false;
    }
    
    Node *new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) {
        return false;
    }
    
    new_node->data = data;
    new_node->next = NULL;
    
    if (queue_is_empty(q)) {
        q->front = new_node;
        q->rear = new_node;
    } else {
        q->rear->next = new_node;
        q->rear = new_node;
    }
    
    q->size++;
    return true;
}

void* queue_dequeue(Queue *q) {
    if (q == NULL || queue_is_empty(q)) {
        return NULL;
    }
    
    Node *temp = q->front;
    void *data = temp->data;
    
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    
    free(temp);
    q->size--;
    return data;
}

void* queue_peek(Queue *q) {
    if (q == NULL || queue_is_empty(q)) {
        return NULL;
    }
    return q->front->data;
}

bool queue_is_empty(Queue *q) {
    return (q == NULL || q->front == NULL);
}

int queue_size(Queue *q) {
    if (q == NULL) {
        return 0;
    }
    return q->size;
}

void queue_clear(Queue *q) {
    if (q == NULL) {
        return;
    }
    
    while (!queue_is_empty(q)) {
        queue_dequeue(q);
    }
}