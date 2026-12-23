#ifndef RECEIVER_H
#define RECEIVER_H

#define MAX_CLIENTS 10
#define MAX_MESSAGES_PER_CLIENT 100
#define MAX_MESSAGE_SIZE 100

void *ReceiveClient(void *arg);

#endif