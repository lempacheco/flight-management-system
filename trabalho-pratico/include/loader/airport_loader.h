#ifndef AIRPORTLOADER_H
#define AIRPORTLOADER_H

#include <glib.h>
#include <string.h>
#include "../models/aeroportos.h"

GHashTable* airport_ht_new();
void add_airport(GHashTable*, Airport*);
void construct_airport(char **, GHashTable*, FILE*, int);

#endif
