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

/**
 * @brief Updates Query 1 statistics using a single flight.
 *
 *This function updates arrival and departure counters
 *          for Query 1 based on a given flight:
 *          - cancelled flights are ignored;
 *          - the origin airport departure counter is incremented;
 *          - the destination airport arrival counter is incremented.
 *
 * @param airport_manager Pointer to the AirportManager.
 * @param flight Pointer to the Flight used to update statistics.
 */
void q1_inc_from_flight(AirportManager* airport_manager, Flight* flight);

/**
 * @brief Updates Query 1 statistics when a reservation is added.
 *
 *Triggered when a new reservation is processed.
 *          The function:
 *          - retrieves up to two flight identifiers from the reservation;
 *          - fetches the corresponding flights;
 *          - updates arrival and departure counters for each valid
 *            and non-cancelled flight using q1_inc_from_flight().
 *
 * @param airport_manager Pointer to the AirportManager.
 * @param flight_manager Pointer to the FlightManager.
 * @param reservation Pointer to the newly added Reservation.
 */
void q1_on_reservation_added(AirportManager* airport_manager,
                             FlightManager* flight_manager,
                             Reservation* reservation);

/**
 * @brief Executes Query 1.
 *
 *Retrieves arrival and departure statistics for a given airport.
 *          The function:
 *          - validates the airport code;
 *          - retrieves the corresponding Airport structure;
 *          - returns the number of arrivals and departures
 *            previously accumulated for Query 1.
 *
 * @param airport_manager Pointer to the AirportManager.
 * @param code Airport identifier.
 * @param airport_result Output parameter with the Airport pointer.
 * @param arrivals Output parameter with the number of arrivals.
 * @param departures Output parameter with the number of departures.
 */
void query1(AirportManager* airport_manager,
            char code[],
            Airport** airport_result,
            int* arrivals,
            int* departures);


#endif
