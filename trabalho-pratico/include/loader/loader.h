#ifndef LOADER_H
#define LOADER_H

#include <glib.h>
#include <stdio.h>
#include "airport_loader.h"
#include "../parser/parser.h"

#define MAX_LINE_SIZE 16384
#define MAX_TOKENS 8
#define DATASET_FOLDER_PATH "datasets/"

typedef enum model{
    AIRPORT
}Model;

void load_model(const char*, const char*, GHashTable*, Model);
void loader(GHashTable*);

#endif
