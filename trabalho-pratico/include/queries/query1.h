#ifndef QUERY1_H
#define QUERY1_H


#include <stdlib.h>
#include <glib.h>
#include <stdio.h>

#include "../models/aeroportos.h"
#include "../loader/loader.h"
#include "../parser/parser.h"
#include "../validations/utils_validation.h"
#include "../validations/airport_validation.h"

typedef struct command Command;

typedef struct queue Queue;

void query1(GHashTable* airport_ht, char code[], const char* filename_output);

#endif