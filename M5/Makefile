CC=gcc
CFLAGS=-Wall -Wextra
TARGET=system_info

all: $(TARGET)

$(TARGET): system_info.c
	$(CC) $(CFLAGS) system_info.c -o $(TARGET)

clean:
	rm -f $(TARGET)
