#ifndef QUEUE_INTERNAL_H
#define QUEUE_INTERNAL_H

typedef struct node {
    void* data;
    struct node* next;
} node_t;

#endif
