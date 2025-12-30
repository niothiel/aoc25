#pragma once

typedef struct queue_node_t {
    void* value;
    struct queue_node_t* next;
} queue_node_t;

typedef struct {
    queue_node_t* first;
    queue_node_t* last;
} queue_t;

void queue_push(queue_t* q, void* value);
void* queue_pop(queue_t* q);
int queue_size(queue_t* q);
