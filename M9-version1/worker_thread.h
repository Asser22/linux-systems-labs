#ifndef WORKER_THREAD_H
#define WORKER_THREAD_H

#include <pthread.h>
#include <stdio.h>
#include "queue.h"

// Parameters passed to a worker thread.
struct worker_thread_params {
    int thread_id;  // Sequential thread identifier.
    queue_t* que;   // Pointer to the shared request queue.
};

/// @brief Entry function for worker threads.
/// @param thread_params Pointer to a worker_thread_params struct.
/// @return Always returns NULL.
extern void* do_work(void* thread_params);

#endif
