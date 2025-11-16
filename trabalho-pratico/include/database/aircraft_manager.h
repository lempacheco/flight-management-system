#ifndef AIRCRAFT_MANAGER_H
#define AIRCRAFT_MANAGER_H

#include <glib.h>
#include <string.h>
#include <stdio.h>

#include "../models/aircraft.h"

typedef struct aircraftManager AircraftManager;

AircraftManager* create_aircraft_manager();
void add_aircraft(AircraftManager*, Aircraft*);
const GHashTable* get_all_aircrafts_by_id(AircraftManager*);
const Aircraft* get_aircraft_by_id(AircraftManager*, char*);
void destroy_aircraft_manager(AircraftManager*);

#endif