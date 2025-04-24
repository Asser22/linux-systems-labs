#ifndef QUEUE_H
#define QUEUE_H

#include <pthread.h>

typedef struct queue {
    struct node* head;
    struct node* tail;
    int closed;                 // Indicates whether no further items will be enqueued.
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} queue_t;

#ifdef __cplusplus
extern "C" {
#endif

// Creates and returns a new, empty queue.
queue_t* queue_create(void);

// Enqueues an item into the queue.
void queue_enqueue(queue_t* queue, void* data);

// Dequeues an item from the queue, blocking if none is available.
// Returns NULL if the queue is both empty and closed.
void* queue_dequeue(queue_t* queue);

// Closes the queue so that no more items are enqueued.
// All threads waiting on the queue will be notified.
void queue_close(queue_t* queue);

// Destroys the queue and frees all allocated resources.
void queue_destroy(queue_t* queue);

#ifdef __cplusplus
}
#endif

#endif
