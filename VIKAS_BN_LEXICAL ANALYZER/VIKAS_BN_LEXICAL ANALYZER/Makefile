CC ?= gcc
CFLAGS ?= -Wall -Wextra -std=c99

TARGET = lexer
SOURCES = main.c lexer.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) lexer.h
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe
