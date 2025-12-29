#ifndef QUERY6_H
#define QUERY6_H


#include <stdlib.h>
#include <glib.h>
#include <stdio.h>

#include "../models/passenger.h"
#include "../models/flight.h"
#include "../models/reservation.h"
#include "../database/flight_manager.h"
#include "../database/passenger_manager.h"
#include "../database/reservation_manager.h"

typedef struct q6 Q6;
typedef struct airport_list AirportList;

void query6(FlightManager*, PassengerManager*, ReservationManager*, char*, char**, int*);
void accumulate_arrival_for_q6(gpointer, gpointer, gpointer);
int airport_list_insert(GHashTable*, char*);
int airport_cmp(AirportList*, AirportList*);
void free_airport_list(gpointer);

#endif