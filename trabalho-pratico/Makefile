CC = gcc
CFLAGS = -Wall -Wextra -pedantic -O1 -fsanitize=address -fno-omit-frame-pointer 
CFLAGS_DEBUG = -Wall -Wextra -pedantic -O0 -fsanitize=address -fno-omit-frame-pointer -g

SRC = src/*.c
TEST = tests/*.c

.PHONY: programa-principal
programa-principal:
	$(CC) $(CFLAGS) $(SRC) src/main/main.c -o programa-principal  

.PHONY: testar
testar:
	$(CC) $(CFLAGS) -lcunit $(SRC) $(TEST) tests/main/main.c -o testar

clean:
	rm -f programa-principal testar debug
	rm -f resultados/*

.PHONY: debug
debug:
	$(CC) $(CFLAGS_DEBUG) $(SRC) src/main/main.c -o debug