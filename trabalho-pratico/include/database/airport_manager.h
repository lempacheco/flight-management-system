#ifndef AIRPORT_MANAGER_H
#define AIRPORT_MANAGER_H

#include <glib.h>
#include "../models/airport.h"

/**
 * @brief Central index and storage for all airports.
 *
 * The AirportManager provides two complementary indexing mechanisms:
 *
 * 1. A hash table that maps airport codes to Airport objects.
 * 2. A dense integer-indexed array that maps a unique integer ID to each Airport.
 *
 * Each airport inserted into the manager is assigned a unique integer ID in
 * insertion order. This integer ID allows airports to be used as array indexes
 * in other modules to achieve fast, cache-friendly access.
 */
typedef struct airportManager AirportManager;

/**
 * @brief Creates and initializes a new AirportManager.
 *
 * Allocates memory for the manager and initializes its internal hash tables.
 *
 * @return Pointer to the created AirportManager.
 */
AirportManager* create_airport_manager(void);

/**
 * @brief Adds an airport to the manager.
 *
 * Inserts the given Airport into the manager's "airport_by_code" hash table,
 * using its IATA code as the key.
 *
 * @param airport_manager Pointer to the AirportManager.
 * @param airport Pointer to the Airport to add.
 */
void add_airport(AirportManager*, Airport*);

/**
 * @brief Returns the internal hash table with all the airports.
 *
 * Returns a pointer to the hash table with all the airports by their id.
 * 
 * @param airport_manager Pointer to the AirportManager.
 * @return GHashTable* containing all airports keyed by their code.
 */
GHashTable* get_all_airports_by_id(AirportManager*);

/**
 * @brief Encounters an airport by its IATA code.
 * 
 * Searches in the hash table for an airport with the given IATA code using g_hash_table_lookup.
 *
 * @param airport_manager Pointer to the AirportManager.
 * @param code String representing the IATA code of the airport.
 * @return Pointer to the Airport if found, NULL otherwise.
 */
Airport* get_airport_by_id(AirportManager*, char[]);

/**
 * @brief Get the array of all airports indexed by integer ID.
 *
 *
 * @param airport_manager AirportManager instance
 * @return Array of Airport pointers
 */
Airport** get_all_airports_by_int_id(AirportManager*);

/**
 * @brief Get the number of airports stored.
 *
 * @param airport_manager AirportManager instance
 * @return Number of airports
 */
int get_airports_by_int_id_size(AirportManager*);

/**
 * @brief Destroys an AirportManager and frees all associated memory.
 *
 * This function destroys the internal hash tables and frees the manager struct.
 *
 * @param airport_manager Pointer to the AirportManager to destroy.
 */
void destroy_airport_manager(AirportManager*);

#endif
