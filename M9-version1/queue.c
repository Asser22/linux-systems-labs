#include <stdio.h>
#include <stdlib.h>
#include "queue.h"
#include "queue_internal.h"

queue_t* queue_create(void) {
    queue_t* q = malloc(sizeof(queue_t));
    if (!q) {
        perror("Failed to allocate queue");
        exit(EXIT_FAILURE);
    }
    q->head = q->tail = NULL;
    q->closed = 0;
    if (pthread_mutex_init(&q->mutex, NULL) != 0) {
        perror("Mutex init failed");
        free(q);
        exit(EXIT_FAILURE);
    }
    if (pthread_cond_init(&q->cond, NULL) != 0) {
        perror("Condition init failed");
        pthread_mutex_destroy(&q->mutex);
        free(q);
        exit(EXIT_FAILURE);
    }
    return q;
}

void queue_enqueue(queue_t* q, void* data) {
    if (!q) return;
    pthread_mutex_lock(&q->mutex);
    if (q->closed) {
        // Do not allow enqueues after close.
        pthread_mutex_unlock(&q->mutex);
        return;
    }
    node_t* node = malloc(sizeof(node_t));
    if (!node) {
        perror("Failed to allocate node");
        pthread_mutex_unlock(&q->mutex);
        exit(EXIT_FAILURE);
    }
    node->data = data;
    node->next = NULL;
    if (q->tail == NULL) {
        // The queue is empty.
        q->head = q->tail = node;
    } else {
        q->tail->next = node;
        q->tail = node;
    }
    pthread_cond_signal(&q->cond);
    pthread_mutex_unlock(&q->mutex);
}

void* queue_dequeue(queue_t* q) {
    if (!q) return NULL;
    pthread_mutex_lock(&q->mutex);
    while (q->head == NULL && !q->closed) {
        pthread_cond_wait(&q->cond, &q->mutex);
    }
    if (q->head == NULL && q->closed) {
        pthread_mutex_unlock(&q->mutex);
        return NULL;
    }
    node_t* node = q->head;
    q->head = node->next;
    if (q->head == NULL)
        q->tail = NULL;
    void* data = node->data;
    free(node);
    pthread_mutex_unlock(&q->mutex);
    return data;
}

void queue_close(queue_t* q) {
    if (!q) return;
    pthread_mutex_lock(&q->mutex);
    q->closed = 1;
    pthread_cond_broadcast(&q->cond);
    pthread_mutex_unlock(&q->mutex);
}

void queue_destroy(queue_t* q) {
    if (!q) return;
    // Free any remaining nodes.
    node_t* current = q->head;
    while (current) {
        node_t* temp = current;
        current = current->next;
        free(temp);
    }
    pthread_mutex_destroy(&q->mutex);
    pthread_cond_destroy(&q->cond);
    free(q);
}
