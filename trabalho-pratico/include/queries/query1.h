#ifndef QUERY1_H
#define QUERY1_H


#include <stdlib.h>
#include <glib.h>
#include <stdio.h>

#include "../models/airport.h"
#include "../loader/loader.h"
#include "../io/parser/parser.h"
#include "../database/database.h"
#include "../validations/utils_validation.h"
#include "../validations/airport_validation.h"

typedef struct command Command;

typedef struct queue Queue;

void query1(AirportManager*, char [], const char*);

#endif
