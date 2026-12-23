#ifndef MEMORY_MANAGER_H
#define MEMORY_MANAGER_H

int InitializeMessageQueue(void);
int QueueMessage(char *message);
char *DequeueMessage(void);
void ShutdownMessageQueue(void);
void DestroyMessageQueue(void);

#endif