#ifndef QUERY2_H
#define QUERY2_H


#include <stdlib.h>
#include <glib.h>
#include <stdio.h>

#include "../models/aircraft.h"
#include "../models/flight.h"
#include "../database/flight_manager.h"
#include "../database/aircraft_manager.h"

typedef struct aircraft_list Aircraft_list;

typedef struct q2 Q2;

typedef struct topn TopN;


void query2(AircraftManager*, FlightManager*, int, char*, int*, Aircraft***, int**);
void accumulate_flight_for_q2(__attribute__ ((unused)) gpointer, gpointer, gpointer);
/* int make_aircraft_list_hash_table(GList*, GHashTable*, GHashTable*, char*); */
int aircraft_list_insert(GHashTable*, Aircraft*);
int aircraft_cmp (Aircraft_list*, Aircraft_list*);
void insert_topN(TopN*, Aircraft_list*);
/* void create_array(gpointer, gpointer, gpointer);
gint compare_flight_count_and_identifier(gconstpointer, gconstpointer);
 */
#endif
