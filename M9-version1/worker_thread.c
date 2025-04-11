#include "worker_thread.h"
#include <stdio.h>
#include <stdlib.h>
#include "common.h"

void* do_work(void* worker_thread_params) {
    struct worker_thread_params* params = (struct worker_thread_params*)worker_thread_params;
    fprintf(stderr, "thread-%d starting\n", params->thread_id);

    int req_count = 0;
    request_t* req = NULL;

    // Continuously dequeue and process requests until queue_dequeue returns NULL.
    while ((req = queue_dequeue(params->que)) != NULL) {
        req->work_fn(req->arg);
        free(req);  // Free the request structure after processing.
        req_count++;
    }

    fprintf(stderr, "thread-%d exiting. Processed %d requests.\n", params->thread_id, req_count);
    free(params);  // Free the parameters allocated during thread pool creation.
    pthread_exit(NULL);
    return NULL;
}
