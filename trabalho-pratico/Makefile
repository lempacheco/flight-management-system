.DEFAULT_GOAL := all

CC = gcc
CFLAGS = -pg -Wall -Wextra -pedantic -O2
CFLAGS_DEBUG = -Wall -Wextra -pedantic -O0 -fsanitize=address,undefined -fno-omit-frame-pointer -g

PKG_CFLAGS := $(shell pkg-config --cflags glib-2.0)
PKG_LIBS   := $(shell pkg-config --libs   glib-2.0)

SRC := $(shell find src -type f -name '*.c' ! -name 'main.c')
TEST := $(shell find testes -type f -name '*.c' ! -name 'main.c')

.PHONY: programa-principal
programa-principal:
	$(CC) $(CFLAGS) $(SRC) src/main.c $(PKG_CFLAGS) -o programa-principal $(PKG_LIBS)

.PHONY: programa-testes
programa-testes:
	$(CC) $(CFLAGS) $(SRC) $(TEST) $(PKG_CFLAGS) testes/main.c -o programa-testes $(PKG_LIBS)

.PHONY: programa-debug
programa-debug:
	$(CC) $(CFLAGS_DEBUG) $(SRC) src/main.c $(PKG_CFLAGS) -o programa-debug $(PKG_LIBS)

.PHONY: programa-testes-debug
programa-testes-debug:
	$(CC) $(CFLAGS_DEBUG) $(SRC) $(TEST) $(PKG_CFLAGS) testes/main.c -o programa-testes-debug $(PKG_LIBS)

.PHONY: all
all: programa-principal programa-testes

clean:
	rm -f programa-*
	rm -f resultados/*
