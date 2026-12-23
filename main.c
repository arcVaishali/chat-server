#include "includes/connectionManager.h"
#include "includes/memoryManager.h"
#include "includes/receiver.h"
#include "includes/writer.h"

#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

pthread_mutex_t client_count_mutex = PTHREAD_MUTEX_INITIALIZER;
int active_client_count = 0;
static volatile sig_atomic_t stop_requested = 0;

static void HandleSignal(int signal_number) {
    (void)signal_number;
    stop_requested = 1;
}

int main(void) {
    struct sigaction action;
    action.sa_handler = HandleSignal;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;
    sigaction(SIGINT, &action, NULL);
    sigaction(SIGTERM, &action, NULL);

    if (InitializeMessageQueue() != 0) {
        return 1;
    }

    pthread_t writer_thread;
    if (pthread_create(&writer_thread, NULL, WriteMessages, "message.txt") != 0) {
        fprintf(stderr, "Failed to start writer thread\n");
        return 1;
    }

    if (GetAddressInfo() != 0) {
        ShutdownMessageQueue();
        pthread_join(writer_thread, NULL);
        return 1;
    }
    int server_fd = Socket();
    if (server_fd < 0 ||
        Bind(server_fd) != 0 ||
        Listen(server_fd) != 0) {
        if (server_fd >= 0) {
            Close(server_fd);
        }
        FreeAddressInfo();
        ShutdownMessageQueue();
        pthread_join(writer_thread, NULL);
        return 1;
    }

    printf("Server running on port 8000\n");
    fflush(stdout);

    while (!stop_requested) {
        struct pollfd descriptor = {
            .fd = server_fd,
            .events = POLLIN
        };
        int poll_status = poll(&descriptor, 1, 500);
        if (poll_status < 0) {
            continue;
        }
        if (poll_status == 0) {
            continue;
        }

        int client_fd = Accept(server_fd);
        if (client_fd < 0) {
            continue;
        }

        pthread_mutex_lock(&client_count_mutex);
        if (active_client_count >= MAX_CLIENTS) {
            pthread_mutex_unlock(&client_count_mutex);
            Close(client_fd);
            continue;
        }
        active_client_count++;
        pthread_mutex_unlock(&client_count_mutex);

        int *client_arg = malloc(sizeof *client_arg);
        if (client_arg == NULL) {
            Close(client_fd);
            pthread_mutex_lock(&client_count_mutex);
            active_client_count--;
            pthread_mutex_unlock(&client_count_mutex);
            continue;
        }
        *client_arg = client_fd;

        pthread_t receiver_thread;
        if (pthread_create(&receiver_thread, NULL, ReceiveClient, client_arg) != 0) {
            free(client_arg);
            Close(client_fd);
            pthread_mutex_lock(&client_count_mutex);
            active_client_count--;
            pthread_mutex_unlock(&client_count_mutex);
            continue;
        }
        pthread_detach(receiver_thread);
    }

    Close(server_fd);
    FreeAddressInfo();

    ShutdownMessageQueue();
    pthread_join(writer_thread, NULL);
    DestroyMessageQueue();
    printf("Server stopped\n");
    return 0;
}