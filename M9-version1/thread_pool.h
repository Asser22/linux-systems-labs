#ifndef WORKER_THREAD_POOL_H
#define WORKER_THREAD_POOL_H

#include <pthread.h>
#include <stdio.h>
#include "queue.h"
#include "worker_thread.h"

#define MAX_WORKER_THREADS 20

// Structure to hold individual worker thread information.
struct worker_thread {
    int thread_id;     // Sequential thread identifier.
    pthread_t thread;  // Thread identifier returned by pthread_create.
};

// The thread pool structure.
struct thread_pool {
    int next_thread_id;                                // Next thread id to assign.
    int num_threads;                                   // Number of threads in the pool.
    struct worker_thread threads[MAX_WORKER_THREADS];  // Array of worker threads.
    queue_t* que;                                      // Shared request queue.
};

/// @brief Initializes the thread pool.
/// @param que The shared queue for processing requests.
/// @param num_threads Number of worker threads to create.
/// @return Pointer to the initialized thread pool.
extern struct thread_pool* thread_pool_init(queue_t* que, int num_threads);

/// @brief Joins all worker threads and cleans up.
/// @param pool The thread pool.
extern void thread_pool_destroy(struct thread_pool* pool);

#endif
