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

/**
 * @brief Stores arrival statistics for an airport.
 *
 *This structure is used in Query 6 to keep track of:
 *          - the airport identifier;
 *          - the number of arrivals of passengers with a given nationality.
 */
typedef struct airport_list{
    char* code;           /**< Airport identifier */
    int arrival_count;    /**< Number of arrivals */
} AirportList;

/**
 * @brief Auxiliary structure used during Query 6 execution.
 *
 *This structure groups together all the data structures
 *          required to compute Query 6, namely:
 *          - hash table accumulating arrival counts per airport;
 *          - hash tables of flights and passengers;
 *          - nationality used as filter.
 */
typedef struct q6{
    GHashTable* q6_data;        /**< Hash table of AirportList entries */
    GHashTable* flight_ht;     /**< Hash table of flights indexed by ID */
    GHashTable* passenger_ht;  /**< Hash table of passengers indexed by ID */
    char* nationality;         /**< Nationality filter */
} Q6;

/**
 * @brief Executes Query 6.
 *
 *DeterminesDetermines the airport with the highest number of arrivals
 *          of passengers with a given nationality.
 *          The function:
 *          - iterates over all reservations;
 *          - considers only passengers with the specified nationality;
 *          - counts arrivals at destination airports of non-cancelled flights;
 *          - selects the airport with the highest arrival count
 *            (lexicographically smallest in case of ties).
 *
 * @param flight_manager Pointer to the FlightManager.
 * @param passenger_manager Pointer to the PassengerManager.
 * @param reservation_manager Pointer to the ReservationManager.
 * @param nationality Nationality used to filter passengers.
 * @param result_code Output parameter with the airport code.
 * @param result_arrival_count Output parameter with the arrival count.
 */
void query6(FlightManager* flight_manager,
            PassengerManager* passenger_manager,
            ReservationManager* reservation_manager,
            char* nationality,
            char** result_code,
            int* result_arrival_count);

/**
 * @brief Accumulates arrival counts for Query 6.
 *
 *Callback function used with g_hash_table_foreach().
 *          For each reservation:
 *          - checks if the passenger nationality matches the filter;
 *          - retrieves up to two associated flights;
 *          - ignores cancelled flights;
 *          - increments arrival count for destination airports.
 *
 * @param key Reservation identifier (unused).
 * @param value Pointer to a Reservation structure.
 * @param user_data Pointer to a Q6 structure.
 */
void accumulate_arrival_for_q6(gpointer key, gpointer value, gpointer user_data);

/**
 * @brief Inserts or updates an airport entry in the Query 6 hash table.
 *
 *If the airport already exists in the hash table, its arrival
 *          count is incremented. Otherwise, a new AirportList entry is
 *          created and inserted.
 *
 * @param q6_data Hash table storing AirportList entries.
 * @param airport Airport identifier.
 *
 * @return 1 if a new airport was inserted, 0 otherwise.
 */
int airport_list_insert(GHashTable* q6_data, char* airport);

/**
 * @brief Compares two AirportList entries.
 *
 *Airports are ordered according to:
 *          - descending arrival count;
 *          - ascending lexicographical order of airport codes in case of ties.
 *
 * @param a Pointer to the first AirportList.
 * @param b Pointer to the second AirportList.
 *
 * @return A negative value if a should come before b,
 *         a positive value if a should come after b,
 *         or zero if they are equivalent.
 */
int airport_cmp(AirportList* a, AirportList* b);

/**
 * @brief Frees an AirportList structure.
 *
 * Releases all dynamically allocated memory associated
 *          with an AirportList entry. Intended to be used as a
 *          GDestroyNotify callback.
 *
 * @param data Pointer to an AirportList structure.
 */
void free_airport_list(gpointer data);

#endif