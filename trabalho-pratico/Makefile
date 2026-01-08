.DEFAULT_GOAL := all

CC = gcc

OPT_FLAGS = -O3 -march=native -mtune=native -flto -DNDEBUG -fno-plt -pipe
CFLAGS = -Wall -Wextra -pedantic $(OPT_FLAGS)
WARN_ERROR_FLAGS = -Werror=discarded-qualifiers
CFLAGS = -Wall -Wextra -pedantic $(OPT_FLAGS) $(WARN_ERROR_FLAGS)
CFLAGS_DEBUG = -Wall -Wextra -pedantic -O2 -fsanitize=address,undefined -fno-omit-frame-pointer -g

# Profile flags (gprof)
CFLAGS_PROFILE = -pg -O2 $(WARN_ERROR_FLAGS)
LDFLAGS_PROFILE = -pg

PKG_CFLAGS := $(shell pkg-config --cflags glib-2.0)
PKG_LIBS   := $(shell pkg-config --libs   glib-2.0)

# ncurses: tenta usar pkg-config; se não houver, usa -lncurses simples
NCURSES_CFLAGS := $(shell pkg-config --cflags ncurses 2>/dev/null || pkg-config --cflags ncursesw 2>/dev/null || echo "")
NCURSES_LIBS   := $(shell pkg-config --libs   ncurses 2>/dev/null || pkg-config --libs   ncursesw 2>/dev/null || echo "-lncurses")

SRC  := $(shell find src    -type f -name '*.c' ! -name 'main.c')
TEST := $(shell find testes -type f -name '*.c' ! -name 'main.c')

.PHONY: programa-principal
programa-principal:
	$(CC) $(CFLAGS) $(SRC) src/main.c \
	    $(PKG_CFLAGS) $(NCURSES_CFLAGS) \
	    -o programa-principal \
	    $(PKG_LIBS) $(NCURSES_LIBS)

.PHONY: programa-interativo
programa-interativo:
	$(CC) $(CFLAGS) $(SRC) src/main.c \
	    $(PKG_CFLAGS) $(NCURSES_CFLAGS) \
	    -o programa-interativo \
	    $(PKG_LIBS) $(NCURSES_LIBS)

.PHONY: programa-testes
programa-testes:
	$(CC) $(CFLAGS) $(SRC) $(TEST) testes/main.c \
	    $(PKG_CFLAGS) $(NCURSES_CFLAGS) \
	    -o programa-testes \
	    $(PKG_LIBS) $(NCURSES_LIBS)

.PHONY: programa-debug
programa-debug:
	$(CC) $(CFLAGS_DEBUG) $(SRC) src/main.c \
	    $(PKG_CFLAGS) $(NCURSES_CFLAGS) \
	    -o programa-debug \
	    $(PKG_LIBS) $(NCURSES_LIBS)

.PHONY: programa-testes-debug
programa-testes-debug:
	$(CC) $(CFLAGS_DEBUG) $(SRC) $(TEST) testes/main.c \
	    $(PKG_CFLAGS) $(NCURSES_CFLAGS) \
	    -o programa-testes-debug \
	    $(PKG_LIBS) $(NCURSES_LIBS)

.PHONY: profile
profile:
	$(CC) $(CFLAGS_PROFILE) $(SRC) src/main.c \
	    $(PKG_CFLAGS) $(NCURSES_CFLAGS) \
	    $(LDFLAGS_PROFILE) \
	    -o programa-profile \
	    $(PKG_LIBS) $(NCURSES_LIBS)

.PHONY: all
all: programa-principal programa-testes programa-interativo

clean:
	rm -f programa-* programa-profile
	rm -f resultados/*
