#ifndef FLIGHT_MANAGER_H
#define FLIGHT_MANAGER_H

#include <glib.h>
#include "../models/flight.h"

typedef struct flightManager FlightManager;
typedef struct avlNode AVLNode;
typedef struct avlTree AVLTree;
typedef struct avlFlightsByAirport AVLFlightsByAirport;

FlightManager* create_flight_manager();
void destroy_flight_manager(FlightManager* fm);

void add_flight(FlightManager* fm, Flight* flight);

GHashTable* get_all_flights_by_id(FlightManager* fm);
Flight* get_flight_by_id(FlightManager* fm, char* id);

AVLFlightsByAirport* get_all_flights_by_airport(FlightManager* fm);
AVLTree* get_flights_by_airport(FlightManager* fm, char* code);

AVLTree* avl_create_tree();
void avl_destroy_tree(AVLTree* tree);
void avl_insert(AVLTree* tree, Flight* flight, int (*cmp)(Datetime*, Datetime*));
int avl_get_size(AVLTree* tree);
int count_between_nodes(AVLNode* node, Datetime* from, Datetime* to, int (*cmp)(Datetime*, Datetime*));
int avl_count_between(AVLTree* tree, Datetime* from, Datetime* to);
int max_count_between(AVLFlightsByAirport* flights_by_airport, Datetime* from, Datetime* to, char* max_code);

#endif
