CC = gcc
CFLAGS = -Wall -Wextra -pedantic -O1 -fsanitize=address -fno-omit-frame-pointer
CFLAGS_DEBUG = -Wall -Wextra -pedantic -O0 -fsanitize=address -fno-omit-frame-pointer -g

PKG_CFLAGS := $(shell pkg-config --cflags glib-2.0)
PKG_LIBS   := $(shell pkg-config --libs   glib-2.0)

SRC = src/**/*.c
TEST = tests/*.c

.PHONY: programa-principal
programa-principal:
	$(CC) $(CFLAGS) $(SRC) $(PKG_CFLAGS) main.c -o programa-principal $(PKG_LIBS)

.PHONY: testar
testar:
	$(CC) $(CFLAGS) -lcunit $(SRC) $(TEST) tests/main/main.c -o testar

clean:
	rm -f programa-principal testar debug
	rm -f resultados/*

.PHONY: debug
debug:
	$(CC) $(CFLAGS_DEBUG) $(SRC) $(PKG_CFLAGS) main.c -o debug $(PKG_LIBS)
