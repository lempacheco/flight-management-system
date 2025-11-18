#ifndef QUERY2_H
#define QUERY2_H


#include <stdlib.h>
#include <glib.h>
#include <stdio.h>

#include "../models/aircraft.h"
#include "../models/flight.h"
#include "../loader/aircraft_loader.h"
#include "../database/flight_manager.h"
#include "../database/aircraft_manager.h"

void query2(AircraftManager*, FlightManager*, int, char*, const char*);
int make_aircraft_list_hash_table(GList*, GHashTable*, GHashTable*, char*);
int aircraft_list_insert(GHashTable*, Aircraft*);
void create_array(gpointer, gpointer, gpointer);
gint compare_flight_count_and_identifier(gconstpointer, gconstpointer);
void write_query2(GArray*, const char*, int);

#endif
