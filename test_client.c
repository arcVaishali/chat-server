#define _POSIX_C_SOURCE 200112L

#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define DEFAULT_PORT "8000"

int main(int argc, char **argv) {
    const char *host = argc > 1 ? argv[1] : "127.0.0.1";
    const char *port = argc > 2 ? argv[2] : DEFAULT_PORT;
    struct addrinfo hints, *result;
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    int status = getaddrinfo(host, port, &hints, &result);
    if (status != 0) {
        fprintf(stderr, "getaddrinfo() failed: %s\n", gai_strerror(status));
        return 1;
    }

    int sock_fd = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (sock_fd < 0) {
        perror("socket");
        freeaddrinfo(result);
        return 1;
    }
    if (connect(sock_fd, result->ai_addr, result->ai_addrlen) < 0) {
        perror("connect");
        close(sock_fd);
        freeaddrinfo(result);
        return 1;
    }
    freeaddrinfo(result);

    char line[1024];
    while (fgets(line, sizeof line, stdin) != NULL) {
        size_t length = strcspn(line, "\r\n");
        if (length > 100) {
            fprintf(stderr, "message exceeds 100 bytes\n");
            continue;
        }
        char packet[102];
        memcpy(packet, line, length);
        packet[length] = '\0';
        size_t sent = 0;
        while (sent <= length) {
            ssize_t bytes = send(sock_fd, packet + sent, length + 1 - sent, 0);
            if (bytes <= 0) {
                close(sock_fd);
                return 1;
            }
            sent += (size_t)bytes;
        }
    }

    close(sock_fd);
    return 0;
}
#define _POSIX_C_SOURCE 200112L
