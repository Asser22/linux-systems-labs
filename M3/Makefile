CC=gcc
CFLAGS=-g -Wall -Wextra
SRC=compare.c
OBJ=compare.o

all: compare_static compare_dynamic

compare.o: $(SRC)
	$(CC) $(CFLAGS) -c $(SRC)

compare_static: compare.o
	$(CC) -static -o compare_static compare.o

compare_dynamic: compare.o
	$(CC) -o compare_dynamic compare.o

clean:
	rm -fv *.o compare_static compare_dynamic

compare: all
	@echo "compare_static:"
	@ls -lh compare_static
	@echo "compare_dynamic:"
	@ls -lh compare_dynamic
	@./compare_static
	@./compare_dynamic
