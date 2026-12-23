#include "includes/receiver.h"
#include "includes/memoryManager.h"

#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

extern pthread_mutex_t client_count_mutex;
extern int active_client_count;

void *ReceiveClient(void *arg) {
    int client_fd = *(int *)arg;
    free(arg);

    unsigned char byte;
    char message[MAX_MESSAGE_SIZE + 1];
    size_t message_length = 0;
    int message_too_long = 0;
    int message_count = 0;

    for (;;) {
        ssize_t received = recv(client_fd, &byte, 1, 0);
        if (received == 0) {
            break;
        }
        if (received < 0) {
            if (errno == EINTR) {
                continue;
            }
            break;
        }

        if (byte == '\0') {
            if (!message_too_long && message_length > 0 &&
                message_count < MAX_MESSAGES_PER_CLIENT) {
                message[message_length] = '\0';
                char *copy = malloc(message_length + 1);
                if (copy != NULL) {
                    memcpy(copy, message, message_length + 1);
                    if (QueueMessage(copy) != 0) {
                        free(copy);
                    }
                }
                message_count++;
            }
            message_length = 0;
            message_too_long = 0;
            if (message_count >= MAX_MESSAGES_PER_CLIENT) {
                break;
            }
            continue;
        }

        if (message_length < MAX_MESSAGE_SIZE) {
            message[message_length++] = (char)byte;
        } else {
            message_too_long = 1;
        }
    }

    close(client_fd);
    pthread_mutex_lock(&client_count_mutex);
    active_client_count--;
    pthread_mutex_unlock(&client_count_mutex);
    return NULL;
}