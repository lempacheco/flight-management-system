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

/**
 * @brief Executes Query 1.
 *
 * Given an airport code, computes the total number of arrivals
 *          and departures associated with that airport. The computation
 *          considers only non-cancelled flights and uses cached statistics
 *          when available.
 *
 * @param airport_manager Pointer to the AirportManager.
 * @param reservation_manager Pointer to the ReservationManager.
 * @param flight_manager Pointer to the FlightManager.
 * @param code IATA airport code.
 * @param airport_result Output pointer to the Airport structure.
 * @param arrivals Output pointer to the number of arrivals.
 * @param departures Output pointer to the number of departures.
 */
void query1(AirportManager* airport_manager, char code[], Airport** airport_result, int* arrivals, int* departures);

#endif
