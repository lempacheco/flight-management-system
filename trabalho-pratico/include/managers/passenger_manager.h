#ifndef PASSENGER_MANAGER_H
#define PASSENGER_MANAGER_H

#include <glib.h>
#include <string.h>
#include "../models/passageiros.h"

GHashTable* passenger_ht_new();
void add_passenger(GHashTable*, Passenger*);

#endif