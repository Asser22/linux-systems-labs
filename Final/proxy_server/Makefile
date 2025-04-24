CC      = gcc
LINKER  = gcc
CFLAGS  = -Wall -Wextra -O0 -I../librequest/include
LDFLAGS = -g
LIBS    = -lpthread -L../librequest/lib -lrequest

OBJS    = main.o http_proxy.o
TARGET  = http_proxy

all: $(TARGET)

$(TARGET): $(OBJS)
	$(LINKER) $(LDFLAGS) -o $@ $(OBJS) $(LIBS)

main.o: main.c http_proxy.h
	$(CC) $(CFLAGS) -c main.c

http_proxy.o: http_proxy.c http_proxy.h
	$(CC) $(CFLAGS) -c http_proxy.c

clean:
	rm -f $(OBJS) $(TARGET)
