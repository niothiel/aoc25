#include "queue.h"
#include <stdlib.h>
#include <string.h>

void queue_push(queue_t* q, void* value)
{
    queue_node_t* new_node = (queue_node_t*)malloc(sizeof(*new_node));
    new_node->next = NULL;
    new_node->value = value;

    if (q->first == NULL) {
        q->first = new_node;
        q->last = new_node;
        return;
    }

    q->last->next = new_node;
    q->last = new_node;
}

void* queue_pop(queue_t* q)
{
    if (q == NULL || q->first == NULL) {
        return NULL;
    }

    queue_node_t* first = q->first;
    void* value = first->value;
    q->first = q->first->next;
    if (q->first == NULL)
        q->last = NULL;
    free(first);
    return value;
}

int queue_size(queue_t* q)
{
    queue_node_t* node = q->first;
    if(node == NULL) {
        return 0;
    }
    int size = 0;
    while(node != NULL) {
        node = node->next;
        size++;
    }
    
    return size;
}
