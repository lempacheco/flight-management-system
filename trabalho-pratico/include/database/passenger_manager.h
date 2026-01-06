#ifndef PASSENGER_MANAGER_H
#define PASSENGER_MANAGER_H

#include <glib.h>
#include <string.h>
#include "../models/passenger.h"

/**
 * @brief Manages all passenger-related data.
 *
 * The PassengerManager is responsible for storing passenger records and
 * providing efficient access to them using the passenger document number
 * as a unique identifier.
 */
typedef struct passengerManager {
    GHashTable* passenger_by_document_number; 
} PassengerManager;

/**
 * @brief Creates and initializes a PassengerManager.
 *
 * This function allocates memory for a new PassengerManager and initializes
 * the internal hash table used to store passengers. The hash table is
 * configured to automatically free keys and passenger structures when
 * destroyed.
 *
 * @return Pointer to the newly created PassengerManager.
 */
PassengerManager* create_passenger_manager(void);

/**
 * @brief Adds a passenger to the PassengerManager.
 *
 * This function inserts a passenger into the internal hash table using
 * the passenger document number as the key. The document number is
 * duplicated to ensure safe memory management.
 *
 * @param passenger_manager Pointer to the PassengerManager.
 * @param passenger Pointer to the Passenger to be added.
 */
void add_passenger(PassengerManager* passenger_manager, Passenger* passenger);

/**
 * @brief Retrieves all passengers indexed by document number.
 *
 * This function provides access to the hash table that maps passenger
 * document numbers to Passenger structures.
 *
 * @param passenger_manager Pointer to the PassengerManager.
 * @return Hash table mapping document numbers to Passenger objects.
 */
GHashTable* get_all_passengers_by_id(PassengerManager* passenger_manager);

/**
 * @brief Retrieves a passenger by document number.
 *
 * This function performs a lookup in the passenger hash table and returns
 * the corresponding Passenger structure if it exists.
 *
 * @param passenger_manager Pointer to the PassengerManager.
 * @param document_number Passenger document number.
 * @return Pointer to the Passenger if found, NULL otherwise.
 */
Passenger* get_passenger_by_id(PassengerManager* passenger_manager,
                               char* document_number);

/**
 * @brief Destroys a PassengerManager.
 *
 * This function frees all resources associated with the PassengerManager,
 * including the internal hash table and the manager structure itself.
 *
 * @param passenger_manager Pointer to the PassengerManager to be destroyed.
 */
void destroy_passenger_manager(PassengerManager* passenger_manager);

#endif
