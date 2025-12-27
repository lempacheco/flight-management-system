#ifndef AIRPORT_MANAGER_H
#define AIRPORT_MANAGER_H

#include <glib.h>
#include <string.h>
#include "../models/airport.h"

typedef struct airportManager AirportManager;

AirportManager* create_airport_manager();
void add_airport(AirportManager*, Airport*);
GHashTable* get_q1_stats(AirportManager*);
int get_q1_built(AirportManager*);
void set_q1_built(AirportManager*, int);
GHashTable* get_all_airports_by_id(AirportManager*);
Airport* get_airport_by_id(AirportManager*, char[]);
void destroy_airport_manager(AirportManager* airport_manager);

#endif
