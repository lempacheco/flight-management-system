CC = gcc
CFLAGS = -Wall -Wextra -pedantic -O1 -fsanitize=address -fno-omit-frame-pointer
CFLAGS_DEBUG = -Wall -Wextra -pedantic -O0 -fsanitize=address -fno-omit-frame-pointer -g

PKG_CFLAGS := $(shell pkg-config --cflags glib-2.0)
PKG_LIBS   := $(shell pkg-config --libs   glib-2.0)

SRC = src/**/*.c
TEST = tests/*.c

programa-principal:
	$(CC) $(CFLAGS) $(SRC) $(PKG_CFLAGS) src/main.c -o programa-principal.out $(PKG_LIBS)

programa-testes:
	$(CC) $(CFLAGS) $(SRC) $(TEST) $(PKG_CFLAGS) tests/main/main.c -o programa-testes.out $(PKG_LIBS)

clean:
	rm -f programa-*
	rm -f resultados/*
	rm -f resultados-esperados/*

programa-debug:
	$(CC) $(CFLAGS_DEBUG) $(SRC) $(PKG_CFLAGS) src/main.c -o programa-debug.out $(PKG_LIBS)
