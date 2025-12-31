#ifndef QUERY3_H
#define QUERY3_H

#include <glib.h>
#include "../models/flight.h"
#include "../models/airport.h"
#include "../models/datetime.h"
#include "../loader/loader.h"

typedef struct q3Data Q3Data;

void query3(Datetime*, Datetime*, FlightManager*, AirportManager*, Airport**, int*);
void count_origins(gpointer, gpointer, gpointer);
void max_count(gpointer key, gpointer value, gpointer user_data);
void print_query3(Airport*, int, const char*);

#endif
