# Makefile cho Linux/WSL

CC = gcc
CFLAGS = -Wall -O2 -pthread
LIBS = -pthread

# Targets
all: server client server_single

server: src/server.c
	$(CC) $(CFLAGS) src/server.c -o server $(LIBS)
	@echo Server compiled successfully!

server_single: src/server_single.c
	$(CC) $(CFLAGS) src/server_single.c -o server_single $(LIBS)
	@echo Single-threaded server compiled successfully!

client: src/client.c
	$(CC) $(CFLAGS) src/client.c -o client $(LIBS)
	@echo Client compiled successfully!

clean:
	rm -f server client server_single
	@echo Clean done!

run-server: server
	@echo Starting multi-threaded server...
	./server

run-single: server_single
	@echo Starting single-threaded server...
	./server_single

run-client: client
	@echo Starting client...
	./client

.PHONY: all clean run-server run-single run-client

