CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -pthread
SERVER_SOURCES := main.c connectionManager.c receiver.c writer.c memoryManager.c

.PHONY: all clean test

all: server.out test_client

server.out: $(SERVER_SOURCES) includes/*.h
	$(CC) $(CFLAGS) $(SERVER_SOURCES) -o server.out

test_client: test_client.c
	$(CC) $(CFLAGS) test_client.c -o test_client

test: all
	./test_client 127.0.0.1 8000 </dev/null

clean:
	rm -f server.out test_client message.txt
