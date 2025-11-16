#ifndef AIRCRAFT_MANAGER_H
#define AIRCRAFT_MANAGER_H

#include <glib.h>
#include <string.h>
#include <stdio.h>

#include "../models/aeronaves.h"

typedef struct aircraft_manager AircraftManager;

GHashTable* aircraft_ht_new();
void add_aircraft(AircraftManager*, Aircraft*);
GHashTable* get_aircraft_hashtable(AircraftManager*);
Aircraft* lookup_aircraft(AircraftManager*, char*);
void insert_aircraft_in_hashtable(AircraftManager*, Aircraft*);
void destroy_aircraft(AircraftManager*);

#endif