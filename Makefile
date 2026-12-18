CC=gcc
CFLAGS=-g -std=gnu23 -Wall -Wextra -Wpedantic -fshort-enums -fsanitize=address -fsanitize=undefined
LIBS=-lreadline

jolk: src/jolk.c src/lexer.c src/parser.c
	$(CC) $(CFLAGS) $^ -o $@ $(LIBS)

test: tests/test.c src/lexer.c src/parser.c
	$(CC) $(CFLAGS) $^ -o $@
	./test

clean:
	rm ./jolk ./test
