all: build run

.PHONY: build
build:
	gcc -fsanitize=address -g -Werror -Wall -Wextra -pedantic -std=c99 -lm ./src/*.c -o aoc

.PHONY: run
run:
	./aoc

.PHONY: clean
clean:
	rm aoc
