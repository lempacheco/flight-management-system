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
 * @brief Structure that stores statistics for Query 1.
 *
 *Contains the total number of arrivals and departures
 *          associated with a given airport, considering only
 *          non-cancelled flights.
 */
typedef struct q1{
    int arrivals;     /**< Number of arrivals at the airport */
    int departures;   /**< Number of departures from the airport */
} Q1;

/**
 * @brief Auxiliary structure used during Query 1 statistics construction.
 *
 * Groups the required managers so they can be passed as
 *          user data to the hash table traversal callback function.
 */
typedef struct q1Data {
    AirportManager* airport_manager; /**< Airport manager */
    FlightManager* flight_manager;   /**< Flight manager */
} Q1Data;

/**
 * @brief Retrieves or creates Query 1 statistics for a given airport.
 *
 *Searches the Query 1 statistics hash table for the specified
 *          airport code. If no statistics entry exists, a new one is
 *          created, initialized with zero arrivals and departures, and
 *          inserted into the hash table.
 *
 * @param airport_manager Pointer to the AirportManager.
 * @param code IATA airport code.
 *
 * @return Pointer to the Q1 statistics structure for the airport,
 *         or NULL if an error occurs.
 */
Q1* get_or_create_q1_stats (AirportManager* airport_manager, const char code[]);

/**
 * @brief Accumulates arrival and departure statistics from a reservation.
 *
 * Callback function used when iterating over all reservations.
 *          For each reservation, retrieves the associated flights,
 *          and if they are not cancelled, updates the arrival and
 *          departure counters of the corresponding origin and
 *          destination airports.
 *
 * @param key Reservation identifier (unused).
 * @param value Pointer to the Reservation.
 * @param user_data Pointer to a Q1Data structure containing the managers.
 */
void q1_accumulate_reservation(__attribute__ ((unused)) gpointer key,
                               gpointer value,
                               gpointer user_data);

/**
 * @brief Builds Query 1 statistics for all airports.
 *
 * Iterates over all reservations and accumulates arrival and
 *          departure counts for each airport involved in non-cancelled
 *          flights. This computation is performed only once and cached
 *          inside the AirportManager.
 *
 * @param airport_manager Pointer to the AirportManager.
 * @param reservation_manager Pointer to the ReservationManager.
 * @param flight_manager Pointer to the FlightManager.
 */
void build_q1_stats (AirportManager* airport_manager,
                     ReservationManager* reservation_manager,
                     FlightManager* flight_manager);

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
void query1(AirportManager* airport_manager,
            ReservationManager* reservation_manager,
            FlightManager* flight_manager,
            char code[],
            Airport** airport_result,
            int* arrivals,
            int* departures);

#endif
