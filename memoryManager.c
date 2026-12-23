#include "includes/memoryManager.h"

#include <pthread.h>
#include <stdlib.h>

typedef struct MessageNode {
    char *message;
    struct MessageNode *next;
} MessageNode;

static pthread_mutex_t queue_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t queue_cond = PTHREAD_COND_INITIALIZER;
static MessageNode *queue_head;
static MessageNode *queue_tail;
static int queue_shutdown;

int InitializeMessageQueue(void) {
    queue_head = NULL;
    queue_tail = NULL;
    queue_shutdown = 0;
    return 0;
}

int QueueMessage(char *message) {
    MessageNode *node = malloc(sizeof *node);
    if (node == NULL) {
        return -1;
    }
    node->message = message;
    node->next = NULL;

    pthread_mutex_lock(&queue_mutex);
    if (queue_shutdown) {
        pthread_mutex_unlock(&queue_mutex);
        free(node);
        return -1;
    }
    if (queue_tail == NULL) {
        queue_head = node;
    } else {
        queue_tail->next = node;
    }
    queue_tail = node;
    pthread_cond_signal(&queue_cond);
    pthread_mutex_unlock(&queue_mutex);
    return 0;
}

char *DequeueMessage(void) {
    pthread_mutex_lock(&queue_mutex);
    while (queue_head == NULL && !queue_shutdown) {
        pthread_cond_wait(&queue_cond, &queue_mutex);
    }
    if (queue_head == NULL) {
        pthread_mutex_unlock(&queue_mutex);
        return NULL;
    }
    MessageNode *node = queue_head;
    queue_head = node->next;
    if (queue_head == NULL) {
        queue_tail = NULL;
    }
    pthread_mutex_unlock(&queue_mutex);

    char *message = node->message;
    free(node);
    return message;
}

void ShutdownMessageQueue(void) {
    pthread_mutex_lock(&queue_mutex);
    queue_shutdown = 1;
    pthread_cond_broadcast(&queue_cond);
    pthread_mutex_unlock(&queue_mutex);
}

void DestroyMessageQueue(void) {
    pthread_mutex_lock(&queue_mutex);
    while (queue_head != NULL) {
        MessageNode *node = queue_head;
        queue_head = node->next;
        free(node->message);
        free(node);
    }
    queue_tail = NULL;
    pthread_mutex_unlock(&queue_mutex);
}