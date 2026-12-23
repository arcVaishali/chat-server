#include "includes/writer.h"
#include "includes/memoryManager.h"

#include <stdio.h>
#include <stdlib.h>

void *WriteMessages(void *arg) {
    const char *path = arg != NULL ? (const char *)arg : "message.txt";
    FILE *file = fopen(path, "a");
    if (file == NULL) {
        perror("fopen(message.txt)");
        return NULL;
    }

    for (;;) {
        char *message = DequeueMessage();
        if (message == NULL) {
            break;
        }
        fprintf(file, "%s\n", message);
        fflush(file);
        free(message);
    }

    fclose(file);
    return NULL;
}