#ifndef QUERY1_H
#define QUERY1_H


#include <stdlib.h>
#include <glib.h>
#include <stdio.h>

#include "../models/airport.h"
#include "../loader/loader.h"
#include "../io/parser/parser.h"
#include "../database/database.h"
#include "../validations/utils_validation.h"
#include "../validations/airport_validation.h"

typedef struct q1 Q1;
typedef struct q1Data Q1Data;

void count_reservation_flights(__attribute__ ((unused)) gpointer, gpointer, gpointer);
GHashTable* count_reservation_by_fligth_id(ReservationManager *);
void q1_process_flight(__attribute__ ((unused)) gpointer, gpointer, gpointer);
void q1_count_arrivals_departures (ReservationManager*, FlightManager*, char [], int *, int *); 

void query1(AirportManager*, ReservationManager*, FlightManager*, char [], Airport*, int*, int*);

#endif
