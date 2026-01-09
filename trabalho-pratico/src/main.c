#include "../include/modes/batch.h"
#include "../include/modes/interactive.h"
#include <string.h>

int main(int argc, char** argv){
    if (argc <= 0) return 1;

    const char *prog = argv[0];
    const char *base = strrchr(prog, '/');
    base = base ? base + 1 : prog;

    /* se o binário for chamado "programa-iterativo" executa modo ncurses */
    if (strcmp(base, "programa-interativo") == 0) {
        interactive();
        return 0;
    }

    /* caso contrário executa em batch (mantém interface existente) */
    batch(argv);

    return 0;
}
