#ifndef LOADER_H
#define LOADER_H

#include <glib.h>
#include <stdio.h>
#include "airport_loader.h"
#include "../parser/parser.h"

#define MAX_LINE_SIZE 16384
#define MAX_TOKENS 8
#define DATASET_WITHOUT_ERRORS_FOLDER_PATH "datasets/sem_erros/"
#define DATASET_WITH_ERRORS_FOLDER_PATH "datasets/com_erros/"

typedef enum model{
    AIRPORT,
    PASSENGER
}Model;

char* create_filename(const char* data_folder, const char* name);
void load_model(const char*, const char*, GHashTable*, Model);
void loader(GHashTable*);

#endif
