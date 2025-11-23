#ifndef LOADER_H
#define LOADER_H

#include <glib.h>
#include <stdio.h>
#include "../io/parser/parser.h"
#include "../database/database.h"

#define RESULTS_DIR "resultados"
#define MAX_LINE_SIZE 16384

typedef void* (*get_manager_function)(Database*);
typedef void* (*create_model_function)(char**, int, Database*);
typedef void (*add_model_function)(void*, void*);

typedef struct modelInfo ModelInfo;

void loader(Database*, const char*);

#endif
