#ifndef FLIGHT_MANAGER_H
#define FLIGHT_MANAGER_H

#include <glib.h>
#include "../models/flight.h"

typedef struct flightManager FlightManager;

FlightManager* create_flight_manager();
void add_flight(FlightManager*, Flight*);
const GHashTable* get_all_flights_by_id(FlightManager*);
const Flight* get_flight_by_id(FlightManager*, char*);
void destroy_flight_manager(FlightManager*);

#endif