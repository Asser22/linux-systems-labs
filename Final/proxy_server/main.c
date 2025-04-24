#define _GNU_SOURCE

#include <arpa/inet.h>
#include <errno.h>
#include <netdb.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include "common.h"
#include "http_proxy.h"
#include "queue.h"
#include "thread_pool.h"

#define LISTEN_PORT 8080
#define BACKLOG     16

static volatile sig_atomic_t stop_flag = 0;
static int listen_fd = -1;

static void handle_sigint(int sig) {
    (void)sig;
    stop_flag = 1;
    if (listen_fd >= 0) close(listen_fd);
}

int main(int argc, char* argv[]) {
    int num_threads = 2;
    if (argc == 2) {
        num_threads = atoi(argv[1]);
        if (num_threads < 1 || num_threads > 20) num_threads = 2;
    }

    // install SIGINT handler
    struct sigaction sa = { .sa_handler = handle_sigint };
    sigaction(SIGINT, &sa, NULL);

    // create request queue & thread pool
    queue_t* que = queue_create();
    struct thread_pool* pool = thread_pool_init(que, num_threads);

    // create listening socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    int opt = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(LISTEN_PORT)
    };
    if (bind(listen_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }
    if (listen(listen_fd, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    printf("Proxy listening on port %d with %d threads\n", LISTEN_PORT, num_threads);

    // accept loop
    while (!stop_flag) {
        struct sockaddr_in client_addr;
        socklen_t addrlen = sizeof(client_addr);
        int client_fd = accept(listen_fd,
                               (struct sockaddr*)&client_addr,
                               &addrlen);
        if (client_fd < 0) {
            if (stop_flag) break;  // interrupted by SIGINT
            perror("accept");
            continue;
        }

        // hand off to worker threads
        int *pclient = malloc(sizeof(int));
        if (!pclient) {
            perror("malloc client_fd");
            close(client_fd);
            continue;
        }
        *pclient = client_fd;

        request_t* req = malloc(sizeof(request_t));
        if (!req) {
            perror("malloc request_t");
            close(client_fd);
            free(pclient);
            continue;
        }
        req->work_fn = handle_client_request_thread;
        req->arg     = pclient;
        queue_enqueue(que, req);
    }

    // shutdown
    queue_close(que);
    thread_pool_destroy(pool);
    queue_destroy(que);
    printf("Proxy server shutting down.\n");
    return EXIT_SUCCESS;
}
