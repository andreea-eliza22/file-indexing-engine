CC = gcc
CFLAGS = -Wall -Wextra -g

.PHONY: build clean run

build: search_index

run: build
	./search_index

search_index: search_index.c
	$(CC) $(CFLAGS) search_index.c -o search_index

clean:
	rm -f search_index