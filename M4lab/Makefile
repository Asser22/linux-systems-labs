CC      = gcc
CFLAGS  = -Wall -Wextra
# Debug flags for normal (non-test) build:
DBG     = -g 
# Debug + define UNIT_TEST for the test build:
TESTDEF = -g -ggdb -gdwarf-4 -O0 -DUNIT_TEST
LIBS    = -lcmocka

# Build both executables when user types 'make all'
all: input_main test_input

input_main: input_main.o
	@echo
	@echo "Link step to create input_main:"
	$(CC) -o input_main input_main.o

# Compile input.c into input_main.o WITHOUT -DUNIT_TEST
input_main.o: input.c
	$(CC) $(CFLAGS) -c input.c -o input_main.o

test_input: test_input.o input.o
	@echo
	@echo "Link step to create test_input:"
	$(CC) -o test_input test_input.o input.o $(LIBS)

# Compile test_input.c (the test driver)
test_input.o: test_input.c
	$(CC) $(CFLAGS) -c test_input.c -o test_input.o

# Compile input.c WITH -DUNIT_TEST so it omits the real main and
# just provides validate_double, input_double, etc. for the tests
input.o: input.c
	$(CC) $(TESTDEF) $(CFLAGS) -c input.c -o input.o

clean:
	rm -fv input_main test_input *.o
	@echo
