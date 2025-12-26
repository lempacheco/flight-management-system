#ifndef QUERY3_H
#define QUERY3_H

#include <glib.h>
#include "../models/flight.h"
#include "../models/airport.h"
#include "../models/datetime.h"
#include "../loader/loader.h"

typedef struct q3Data Q3Data;

typedef struct maxData MaxData;

void query3(Datetime*, Datetime*, FlightManager*, AirportManager*, Airport**, int*);
void count_origins(gpointer, gpointer, gpointer);
char* find_most_common_origin(GHashTable*, MaxData*);
void max_count(gpointer, gpointer, gpointer);
void print_query3(Airport*, int, const char*);

#endif
