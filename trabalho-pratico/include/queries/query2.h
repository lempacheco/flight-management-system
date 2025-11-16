#ifndef QUERY2_H
#define QUERY2_H


#include <stdlib.h>
#include <glib.h>
#include <stdio.h>

#include "../database/flight_manager.h"
#include "../database/aircraft_manager.h"
#include "../models/aircraft.h"
#include "../models/flight.h"
#include "../loader/aircraft_loader.h"


typedef struct aircraftList AircraftList;

typedef struct aircraftList {
    Aircraft* aircraft;
    int flight_count;
} AircraftList;

typedef struct query2_result {
    GArray *results;   // array de AircraftList*
    int valid;   // 0 = imprime só "\n", 1 = tem dados
} Query2Result;


Query2Result query2(AircraftManager*, FlightManager*, int, char*);
int make_aircraft_list_hash_table(GList*, GHashTable*, GHashTable*, char*);
int aircraft_list_insert(GHashTable*, Aircraft*);
void create_array(gpointer, gpointer, gpointer);
gint compare_flight_count_and_identifier(gconstpointer, gconstpointer);

#endif