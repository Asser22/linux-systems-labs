#include "thread_pool.h"
#include <stdlib.h>
#include <pthread.h>
#include "worker_thread.h"

struct thread_pool* thread_pool_init(queue_t* que, int num_threads) {
    struct thread_pool* pool = malloc(sizeof(struct thread_pool));
    if (!pool) {
        perror("Failed to allocate thread pool");
        exit(EXIT_FAILURE);
    }
    pool->num_threads = num_threads;
    pool->next_thread_id = 1;
    pool->que = que;
    
    for (int i = 0; i < num_threads; i++) {
        // Allocate parameters for the worker thread.
        struct worker_thread_params* params = malloc(sizeof(struct worker_thread_params));
        if (!params) {
            perror("Failed to allocate worker thread parameters");
            exit(EXIT_FAILURE);
        }
        params->thread_id = pool->next_thread_id++;
        params->que = que;
        
        // Create the worker thread.
        if (pthread_create(&pool->threads[i].thread, NULL, do_work, params) != 0) {
            perror("Failed to create worker thread");
            exit(EXIT_FAILURE);
        }
        pool->threads[i].thread_id = params->thread_id;
    }
    return pool;
}

void thread_pool_destroy(struct thread_pool* pool) {
    // Wait for all threads to finish.
    for (int i = 0; i < pool->num_threads; i++) {
        pthread_join(pool->threads[i].thread, NULL);
    }
    free(pool);
}
