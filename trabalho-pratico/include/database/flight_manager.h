#ifndef FLIGHT_MANAGER_H
#define FLIGHT_MANAGER_H

#include <glib.h>
#include "../models/flight.h"

typedef struct flightManager FlightManager;

FlightManager* create_flight_manager();
void destroy_flight_manager(FlightManager* fm);

void add_flight(FlightManager* fm, Flight* flight);

GHashTable* get_all_flights_by_id(FlightManager* fm);
Flight* get_flight_by_id(FlightManager* fm, char* id);

GHashTable* get_all_flights_by_airport(FlightManager* fm);
GTree* get_flights_by_airport(FlightManager* fm, char*);

#endif
