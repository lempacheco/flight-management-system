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

/* void count_reservation_flights(__attribute__ ((unused)) gpointer key, gpointer value, gpointer user_data);

void q1_count_arrivals_departures(ReservationManager* reservation_manager,
                                  FlightManager* flight_manager,
                                  char code[],
                                  int *arrivals,
                                  int *departures);
 */

Q1* get_or_create_q1_stats (AirportManager* airport_manager, const char code[]);
void q1_accumulate_reservation(__attribute__ ((unused)) gpointer key, gpointer value, gpointer user_data);
void build_q1_stats (AirportManager*, ReservationManager*, FlightManager*);
void query1(AirportManager* airport_manager, ReservationManager* reservation_manager, FlightManager* flight_manager, char code[], Airport** airport_result, int* arrivals, int* departures);

#endif
