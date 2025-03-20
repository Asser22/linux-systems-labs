# Makefile
CC=gcc
CFLAGS=-Wall -Wextra
TARGETS=parent child

all: $(TARGETS)

parent: parent.c
	$(CC) $(CFLAGS) -o parent parent.c

child: child.c
	$(CC) $(CFLAGS) -o child child.c

run: all
	./parent

clean:
	rm -f $(TARGETS)
