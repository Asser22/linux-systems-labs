#ifndef COMMON_H
#define COMMON_H

#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>

// Define the request structure holding a pointer to a work function and its argument.
typedef struct request {
    void (*work_fn)(void*);
    void* arg;
} request_t;

#endif
