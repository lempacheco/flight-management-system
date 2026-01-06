#ifndef AIRCRAFT_MANAGER_H
#define AIRCRAFT_MANAGER_H

#include <glib.h>
#include <string.h>
#include <stdio.h>

#include "../models/aircraft.h"

/**
 * @brief Structure that manages all aircrafts.
 *
 * The AircraftManager keeps a hash table mapping aircraft identifiers
 * to their corresponding Aircraft objects.
 * 
 * @param aircraft_by_id Hash table of aircrafts by identifier
 */
typedef struct aircraftManager {
    GHashTable* aircraft_by_id; /**< Hash table of aircrafts keyed by id */
} AircraftManager;

/**
 * @brief Creates and initializes a new AircraftManager.
 *
 * Allocates memory for the manager and initializes its internal hash table.
 *
 * @return Pointer to the created AircraftManager.
 */
AircraftManager* create_aircraft_manager();

/**
 * @brief Adds an aircraft to the manager.
 *
 * Inserts the given Aircraft into the manager's hash table,
 * using its identifier as the key.
 *
 * @param aircraft_manager Pointer to the AircraftManager.
 * @param aircraft Pointer to the Aircraft to add.
 */
void add_aircraft(AircraftManager* aircraft_manager, Aircraft* aircraft);

/**
 * @brief Returns the internal hash table of all aircrafts keyed by their id.
 * 
 * 
 *
 * @param aircraft_manager Pointer to the AircraftManager.
 * @return GHashTable* containing all aircrafts keyed by their identifier.
 */
GHashTable* get_all_aircrafts_by_id(AircraftManager* aircraft_manager);

/**
 * @brief Returns an aircraft acording to the given identifier.
 *
 * Looks up an aircraft in the manager's hash table by its ID.
 *
 * @param aircraft_manager Pointer to the AircraftManager.
 * @param id String representing the aircraft identifier.
 * @return Pointer to the Aircraft if found, NULL otherwise.
 */
Aircraft* get_aircraft_by_id(AircraftManager* aircraft_manager, const char* id);

/**
 * @brief Frees all the associated memory with the given aircraft manager.
 *
 * This function destroys the internal hash table and frees the manager struct.
 *
 * @param aircraft_manager Pointer to the AircraftManager to destroy.
 */
void destroy_aircraft_manager(AircraftManager* aircraft_manager);
typedef struct aircraftManager AircraftManager;

#endif
