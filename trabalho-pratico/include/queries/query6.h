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

void query6(FlightManager*, PassengerManager*, ReservationManager*, char*, char**, int*);
int airport_list_insert(GHashTable*, char*);
int aircraft_list_insert(GHashTable*, Aircraft*);
void create_array_airport_list(gpointer, gpointer, gpointer);
gint compare_arrival_count_and_code(gconstpointer, gconstpointer);

#endif