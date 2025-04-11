CC=gcc
LINKER=gcc
CFLAGS=-Wall -Wextra -O0
LDFLAGS=-g
LIBS=-lpthread
OBJS=worker_thread.o thread_pool.o main.o queue.o tasks.o
TARGETS=request_server

all: $(TARGETS)

request_server: $(OBJS)
	$(LINKER) $(LDFLAGS) $(OBJS) $(LIBS) -o request_server

queue.o: queue.c queue_internal.h queue.h
	$(CC) $(CFLAGS) -c queue.c -o queue.o

worker_thread.o: worker_thread.c worker_thread.h common.h queue.h
	$(CC) $(CFLAGS) -c worker_thread.c -o worker_thread.o

thread_pool.o: thread_pool.c thread_pool.h worker_thread.h common.h queue.h
	$(CC) $(CFLAGS) -c thread_pool.c -o thread_pool.o

main.o: main.c common.h queue.h tasks.h thread_pool.h
	$(CC) $(CFLAGS) -c main.c -o main.o

tasks.o: tasks.c tasks.h common.h
	$(CC) $(CFLAGS) -c tasks.c -o tasks.o

clean:
	rm -fr *.o $(TARGETS)
