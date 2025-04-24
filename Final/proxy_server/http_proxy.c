#define _GNU_SOURCE

#include "http_proxy.h"

#include <arpa/inet.h>
#include <errno.h>
#include <netdb.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include "common.h"

#define BUFFER_SIZE 4096  // buffer for reads/writes

static void handle_client_request(int client_socket);
static bool receive_client_request(int client_socket, char *buffer);
static bool parse_http_request(const char *buffer, char *hostname, int *port);
static int connect_to_target_server(const char *hostname, int port);
static void forward_request(int target_socket, const char buffer[]);
static void forward_response(int target_socket, int client_socket);

void handle_client_request_thread(void *arg) {
    int client_socket = *((int *)arg);
    free(arg);
    handle_client_request(client_socket);
}

static void handle_client_request(int client_socket) {
    char buffer[BUFFER_SIZE];

    if (!receive_client_request(client_socket, buffer)) {
        close(client_socket);
        return;
    }

    char hostname[256];
    int port;
    if (!parse_http_request(buffer, hostname, &port)) {
        close(client_socket);
        return;
    }

    int target_socket = connect_to_target_server(hostname, port);
    if (target_socket < 0) {
        close(client_socket);
        return;
    }

    forward_request(target_socket, buffer);
    forward_response(target_socket, client_socket);

    close(target_socket);
    close(client_socket);
    printf("Request completed successfully.\n");
}

static bool receive_client_request(int client_socket, char *buffer) {
    memset(buffer, 0, BUFFER_SIZE);
    ssize_t n = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
    if (n <= 0) {
        perror("Failed to receive data from client");
        return false;
    }
    printf("Request received from client:\n%s\n", buffer);
    return true;
}

static bool parse_http_request(const char *buffer, char *hostname, int *port) {
    char method[16], url[1024], protocol[16];
    if (sscanf(buffer, "%15s %1023s %15s", method, url, protocol) != 3) {
        fprintf(stderr, "Malformed HTTP request line\n");
        return false;
    }

    *port = 80;  // default HTTP
    if (strncmp(url, "http://", 7) == 0) {
        // try host:port
        if (sscanf(url + 7, "%255[^:/]:%d", hostname, port) == 2) {
            // ok
        } else if (sscanf(url + 7, "%255[^/]", hostname) == 1) {
            // host only
        } else {
            perror("Failed to parse hostname");
            return false;
        }
        printf("Parsed host %s port %d\n", hostname, *port);
        return true;
    } else {
        fprintf(stderr, "Proxy requires absolute http:// URL\n");
        return false;
    }
}

static int connect_to_target_server(const char *hostname, int port) {
    struct addrinfo hints = {0}, *res, *p;
    int sockfd;
    char port_str[6];
    snprintf(port_str, sizeof(port_str), "%d", port);

    hints.ai_family   = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(hostname, port_str, &hints, &res) != 0) {
        perror("getaddrinfo failed");
        return -1;
    }

    for (p = res; p; p = p->ai_next) {
        if ((sockfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol)) < 0)
            continue;
        if (connect(sockfd, p->ai_addr, p->ai_addrlen) == 0)
            break;
        close(sockfd);
    }
    freeaddrinfo(res);

    if (!p) {
        fprintf(stderr, "Unable to connect to %s:%d\n", hostname, port);
        return -1;
    }
    return sockfd;
}

static void forward_request(int target_socket, const char buffer[]) {
    char method[16], url[1024], protocol[16];
    char path[1024] = "/";
    // Extract request line
    sscanf(buffer, "%15s %1023s %15s", method, url, protocol);

    // Derive the path portion
    if (strncmp(url, "http://", 7) == 0) {
        char *p = strchr(url + 7, '/');
        if (p) strncpy(path, p, sizeof(path)-1);
    }

    // Rebuild request
    char req[BUFFER_SIZE];
    int len = snprintf(req, sizeof(req), "%s %s %s\r\n", method, path, protocol);
    // append remaining headers/body
    char *headers = strstr(buffer, "\r\n");
    if (headers) {
        strncat(req, headers+2, sizeof(req)-len-1);
    }

    printf("Forwarding to target:\n%s\n", req);
    if (send(target_socket, req, strlen(req), MSG_NOSIGNAL) < 0) {
        perror("send to target failed");
    }
}

static void forward_response(int target_socket, int client_socket) {
    char buf[BUFFER_SIZE];
    ssize_t n;
    while ((n = recv(target_socket, buf, BUFFER_SIZE, 0)) > 0) {
        ssize_t sent = 0;
        while (sent < n) {
            ssize_t s = send(client_socket, buf + sent, n - sent, MSG_NOSIGNAL);
            if (s < 0) {
                perror("send to client failed");
                return;
            }
            sent += s;
        }
    }
    if (n < 0) {
        perror("recv from target failed");
    }
}
