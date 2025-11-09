CC = gcc
CFLAGS = -Wall -Wextra -pedantic -O1 -fsanitize=address,undefined -fno-omit-frame-pointer
CFLAGS_DEBUG = -Wall -Wextra -pedantic -O0 -fsanitize=address,undefined -fno-omit-frame-pointer -g

PKG_CFLAGS := $(shell pkg-config --cflags glib-2.0)
PKG_LIBS   := $(shell pkg-config --libs   glib-2.0)

SRC = src/**/*.c
<<<<<<< HEAD
TEST = testes/**/*.c
=======
TEST = testes/*.c
>>>>>>> lp

.PHONY: programa-principal
programa-principal:
	$(CC) $(CFLAGS) $(SRC) $(PKG_CFLAGS) src/main.c -o programa-principal $(PKG_LIBS)

.PHONY: programa-testes
programa-testes:
	$(CC) $(CFLAGS) $(SRC) $(TEST) $(PKG_CFLAGS) testes/main.c -o programa-testes $(PKG_LIBS)

.PHONY: programa-debug
programa-debug:
<<<<<<< HEAD
	$(CC) $(CFLAGS_DEBUG) $(SRC) src/main.c $(PKG_CFLAGS) -o programa-debug $(PKG_LIBS)

clean:
	rm -f programa-*
	rm -f resultados/*
=======
	$(CC) $(CFLAGS_DEBUG) $(SRC) $(PKG_CFLAGS) src/main.c -o programa-debug $(PKG_LIBS)
>>>>>>> lp
