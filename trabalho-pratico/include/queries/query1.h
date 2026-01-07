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



void q1_inc_from_flight(AirportManager* airport_manager, Flight* flight);
void q1_on_reservation_added(AirportManager* airport_manager, FlightManager* flight_manager, Reservation* reservation);
void query1(AirportManager* airport_manager, char code[], Airport** airport_result, int* arrivals, int* departures);


#endif
