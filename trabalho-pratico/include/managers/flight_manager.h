#ifndef FLIGHT_MANAGER_H
#define FLIGHT_MANAGER_H

#include <glib.h>
#include "../models/voos.h"

GHashTable* flight_ht_new();
void add_flight(GHashTable*, Flight*);

#endif