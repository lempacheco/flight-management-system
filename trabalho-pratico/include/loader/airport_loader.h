#ifndef AIRPORT_LOADER_H
#define AIRPORT_LOADER_H

#include <glib.h>
#include <string.h>
#include "../managers/airport_manager.h"
#include "../validations/utils_validation.h"
#include "../validations/airport_validation.h"
#include "../models/aeroportos.h"

void construct_airport(char **, GHashTable*, FILE*, int);

#endif
