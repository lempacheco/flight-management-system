#ifndef LOADER_H
#define LOADER_H

#include <glib.h>
#include <stdio.h>
#include "../io/parser/parser.h"
#include "../database/database.h"

#define RESULTS_DIR "resultados"
#define MAX_LINE_SIZE 16384

typedef struct modelInfo ModelInfo;

void loader(Database*, const char*);

#endif
