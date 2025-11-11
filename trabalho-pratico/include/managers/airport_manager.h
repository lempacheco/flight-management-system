#ifndef AIRPORT_MANAGER_H
#define AIRPORT_MANAGER_H

#include <glib.h>
#include <string.h>
#include "../models/aeroportos.h"

GHashTable* airport_ht_new();
void add_airport(GHashTable*, Airport*);

#endif
