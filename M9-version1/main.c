#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "common.h"
#include "queue.h"
#include "tasks.h"
#include "thread_pool.h"

// Prototypes for helper functions.
static request_t* create_request(int task_type);
static void random_sleep_time_in_range(int min_ms, int max_ms, struct timespec* ts);
static void nap_random();

int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <num_threads> <num_requests>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    int num_threads = atoi(argv[1]);
    int num_requests = atoi(argv[2]);
    if (num_threads < 1 || num_threads > 20) {
        fprintf(stderr, "Number of threads must be between 1 and 20.\n");
        exit(EXIT_FAILURE);
    }
    // Seed the random number generator.
    srand(time(NULL));

    // Initialize the request queue and thread pool.
    queue_t* que = queue_create();
    struct thread_pool* pool = thread_pool_init(que, num_threads);

    // Generate and enqueue the requests.
    for (int count = 1; count <= num_requests; count++) {
        int task_type = rand() % 3;
        request_t* req = create_request(task_type);
        queue_enqueue(que, req);
        nap_random();
    }

    // Signal that no more requests will be enqueued.
    queue_close(que);

    // Wait for all worker threads to finish processing.
    thread_pool_destroy(pool);
    queue_destroy(que);

    pthread_exit(NULL);
}

/// Sleeps for a random duration between 50ms and 500ms.
static void nap_random() {
    struct timespec sleep_time;
    random_sleep_time_in_range(50, 500, &sleep_time);
    nanosleep(&sleep_time, NULL);
}

/// Fills a timespec with a random time in milliseconds between min_ms and max_ms.
static void random_sleep_time_in_range(int min_ms, int max_ms, struct timespec* ts) {
    if (min_ms > max_ms || min_ms < 0) {
        min_ms = max_ms = 0;
    }
    int millis = min_ms + rand() % (max_ms - min_ms + 1);
    ts->tv_sec = millis / 1000;
    ts->tv_nsec = (millis % 1000) * 1000000L;
}

/// Creates a new request based on the specified task type.
/// Task types:
///   0 – Log a message.
///   1 – Compute the sum of numbers.
///   2 – Perform a simulated delay.
static request_t* create_request(int task_type) {
    static int msg_count = 1;
    request_t* r = malloc(sizeof(request_t));
    if (!r) {
        perror("Failed to allocate request");
        exit(EXIT_FAILURE);
    }
    switch (task_type) {
        case 0:
        {
            char* msg = malloc(64);
            if (!msg) {
                perror("Failed to allocate message");
                exit(EXIT_FAILURE);
            }
            snprintf(msg, 64, "Log message %d", msg_count++);
            r->work_fn = write_log;
            r->arg = msg;
            break;
        }
        case 1:
        {
            int* val = malloc(sizeof(int));
            if (!val) {
                perror("Failed to allocate integer");
                exit(EXIT_FAILURE);
            }
            *val = rand() % 1000;
            r->work_fn = compute_sum;
            r->arg = val;
            break;
        }
        case 2:
        {
            struct timespec* delay = malloc(sizeof(struct timespec));
            if (!delay) {
                perror("Failed to allocate timespec");
                exit(EXIT_FAILURE);
            }
            random_sleep_time_in_range(25, 250, delay);
            r->work_fn = delay_task;
            r->arg = delay;
            break;
        }
        default:
            free(r);
            fprintf(stderr, "Unknown task type %d.\n", task_type);
            return NULL;
    }
    return r;
}
