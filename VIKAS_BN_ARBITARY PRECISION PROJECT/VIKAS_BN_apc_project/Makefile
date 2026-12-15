CC = gcc
CFLAGS = -Wall -Wextra -std=c99
OBJS = main.o apc.o add.o sub.o mul.o div.o

apc: $(OBJS)
	$(CC) $(CFLAGS) -o apc $(OBJS)

%.o: %.c apc.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o apc
