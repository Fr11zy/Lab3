CC = gcc
CFLAGS = -Wall -Werror -Wextra

TARGETS = client server

HEADERS = common.h

all: $(TARGETS)

client: client.c $(HEADERS)
	$(CC) $(CFLAGS) -o $@ client.c

server: server.c $(HEADERS)
	$(CC) $(CFLAGS) -o $@ server.c

clean:
	rm -f $(TARGETS) *.o

re: clean all

ipcs_check:
	ipcs -q

format:
	clang-format -i *.c

run-client:
	./client

run-server:
	./server

.PHONY: all clean re ipcs_check format run