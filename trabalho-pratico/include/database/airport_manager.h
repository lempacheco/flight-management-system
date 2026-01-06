#ifndef AIRPORT_MANAGER_H
#define AIRPORT_MANAGER_H

#include <glib.h>
#include <string.h>
#include "../models/airport.h"

/**
 * @brief Structure that manages all airports.
 *
 * The AirportManager keeps a hash table of airports keyed by code,
 * as well as additional statistics (q1_stats) and a flag indicating
 * whether q1_stats has been built.
 */
typedef struct airportManager {
    GHashTable* airport_by_code; /**< Hash table of airports keyed by code */
    GHashTable* q1_stats;        /**< Hash table storing Q1 statistics */
    int q1_built;                /**< Flag indicating if Q1 statistics have been built */
} AirportManager;

/**
 * @brief Creates and initializes a new AirportManager.
 *
 * Allocates memory for the manager and initializes its internal hash tables.
 *
 * @return Pointer to the created AirportManager.
 */
AirportManager* create_airport_manager();

/**
 * @brief Adds an airport to the manager.
 *
 * Inserts the given Airport into the manager's "airport_by_code" hash table,
 * using its IATA code as the key.
 *
 * @param airport_manager Pointer to the AirportManager.
 * @param airport Pointer to the Airport to add.
 */
void add_airport(AirportManager* airport_manager, Airport* airport);

/**
 * @brief Returns the internal hash table with all the airports.
 *
 * Returns a pointer to the hash table with all the airports by their id.
 * 
 * @param airport_manager Pointer to the AirportManager.
 * @return GHashTable* containing all airports keyed by their code.
 */
GHashTable* get_all_airports_by_id(AirportManager* airport_manager);

/**
 * @brief Returns the Q1 statistics hash table.
 *
 * Returns a pointer to the Q1 statistics hash table
 * 
 * @param airport_manager Pointer to the AirportManager.
 * @return GHashTable* containing Q1 statistics.
 */
GHashTable* get_q1_stats(AirportManager* airport_manager);

/**
 * @brief Returns the Q1 built flag.
 *
 * Indicates whether the Q1 statistics hash table has been calculated and stored.
 *
 * @param airport_manager Pointer to the AirportManager.
 * @return 1 if Q1 stats are built, 0 otherwise.
 */
int get_q1_built(AirportManager* airport_manager);

/**
 * @brief Sets the Q1 built flag.
 * 
 * Sets the Q1 built flag to a value its either 0 or 1.
 *
 * @param airport_manager Pointer to the AirportManager.
 * @param new_value New value for the Q1 built flag (1 = built, 0 = not built).
 */
void set_q1_built(AirportManager* airport_manager, int new_value);

/**
 * @brief Encounters an airport by its IATA code.
 * 
 * Searches in the hash table for an airport with the given IATA code using g_hash_table_lookup.
 *
 * @param airport_manager Pointer to the AirportManager.
 * @param code String representing the IATA code of the airport.
 * @return Pointer to the Airport if found, NULL otherwise.
 */
Airport* get_airport_by_id(AirportManager* airport_manager, char code[]);

/**
 * @brief Destroys an AirportManager and frees all associated memory.
 *
 * This function destroys the internal hash tables and frees the manager struct.
 *
 * @param airport_manager Pointer to the AirportManager to destroy.
 */
void destroy_airport_manager(AirportManager* airport_manager);

#endif
