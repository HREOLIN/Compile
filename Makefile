CC = gcc
CFLAGS = -Wall -Wextra -g -std=c99
OUTPUT = compiler

SOURCES = main.c lexer.c parser.c codegen.c
OBJECTS = $(SOURCES:.c=.o)

all: $(OUTPUT)

$(OUTPUT): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(OUTPUT) $(OBJECTS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(OUTPUT)

run: $(OUTPUT)
	./$(OUTPUT)

test: $(OUTPUT)
	./$(OUTPUT) sample.c

.PHONY: all clean run test
