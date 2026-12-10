CC = gcc
CFLAGS = -Wall -Wextra

TARGETS = client server

all: $(TARGETS)

client: client.c common.h
	$(CC) $(CFLAGS) client.c -o client

server: server.c common.h
	$(CC) $(CFLAGS) server.c -o server

format:
	clang-format -i client.c server.c common.h

clean:
	rm -f $(TARGETS)

.PHONY: all format clean