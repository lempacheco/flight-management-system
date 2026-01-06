#ifndef FLIGHT_MANAGER_H
#define FLIGHT_MANAGER_H

#include <glib.h>
#include "../models/flight.h"

typedef struct delayedFlightsByAirline DelayedFlightsByAirline;
typedef struct avgDelayByAirline AvgDelayByAirline;
typedef struct flightManager FlightManager;

FlightManager* create_flight_manager();
void destroy_flight_manager(FlightManager* fm);

void add_flight(FlightManager* fm, Flight* flight);

GHashTable* get_all_flights_by_id(FlightManager* fm);
Flight* get_flight_by_id(FlightManager* fm, char* id);

GHashTable* get_all_flights_by_airport(FlightManager* fm);
GTree* get_flights_by_airport(FlightManager* fm, char*);

GHashTable* get_all_delayed_flights_by_airline(FlightManager* flight_manager);
DelayedFlightsByAirline* get_delayed_flight_by_airline(FlightManager* flight_manager, char* airline);
int get_delayed_flight_by_airline_total_delay(DelayedFlightsByAirline* flight_manager);
int get_delayed_flight_by_airline_delayed_flights(DelayedFlightsByAirline* flight_manager);
GArray* get_all_airlines_avg_delay(FlightManager* flight_manager);
void set_all_airlines_avg_delay(FlightManager* flight_manager, GArray*);

#endif
