#ifndef AIRPORTLOADER_H
#define AIRPORTLOADER_H

#include "../validations/utils_validation.h"
#include "../validations/airport_validation.h"
#include <glib.h>
#include <string.h>
#include "../models/aeroportos.h"

GHashTable* airport_ht_new();
int validate_airport(char **, int);
void add_airport(GHashTable*, Airport*);
void construct_airport(char **, GHashTable*, FILE*, int);

#endif
