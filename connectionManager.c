#define _POSIX_C_SOURCE 200112L

#include "includes/connectionManager.h"

#include <arpa/inet.h>
#include <errno.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#ifndef PORT
#define PORT "8000"
#endif

#define BACKLOG 12

static struct addrinfo *res = NULL;

int GetAddressInfo(void) {
    struct addrinfo hints;
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    int status = getaddrinfo(NULL, PORT, &hints, &res);
    if (status != 0) {
        fprintf(stderr, "getaddrinfo() failed: %s\n", gai_strerror(status));
        return -1;
    }
    return 0;
}

int Socket(void) {
    if (res == NULL) {
        return -1;
    }
    int sock_fd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (sock_fd < 0) {
        fprintf(stderr, "socket() failed: %s\n", strerror(errno));
    }
    return sock_fd;
}

int Bind(int sock_fd) {
    int status = bind(sock_fd, res->ai_addr, res->ai_addrlen);
    if (status < 0) {
        fprintf(stderr, "bind() failed: %s\n", strerror(errno));
        return -1;
    }
    return 0;
}

int Listen(int sock_fd) {
    int status = listen(sock_fd, BACKLOG);
    if (status < 0) {
        fprintf(stderr, "listen() failed: %s\n", strerror(errno));
        return -1;
    }
    return 0;
}

int Accept(int sock_fd) {
    struct sockaddr_storage client_addr;
    socklen_t client_addrlen = sizeof client_addr;
    int client_fd = accept(sock_fd, (struct sockaddr *)&client_addr, &client_addrlen);
    if (client_fd < 0) {
        if (errno != EINTR) {
            fprintf(stderr, "accept() failed: %s\n", strerror(errno));
        }
    }
    return client_fd;
}

int Close(int sock_fd) {
    return close(sock_fd);
}

void FreeAddressInfo(void) {
    if (res != NULL) {
        freeaddrinfo(res);
        res = NULL;
    }
}
