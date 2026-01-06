#ifndef RESERVATION_MANAGER_H
#define RESERVATION_MANAGER_H

#include <glib.h>
#include <string.h>
#include "../models/reservation.h"

/**
 * @brief Manages all reservation-related data.
 *
 * The ReservationManager stores reservations and aggregates statistics
 * such as total revenue per week. Reservations are indexed by reservation
 * ID for fast access. Totals per week are stored in nested hash tables
 * mapping week identifiers to per-passenger totals.
 */
typedef struct reservationManager {
    GHashTable* reservation_by_reservation_id;
    GHashTable* total_per_week; 
} ReservationManager;

/**
 * @brief Creates and initializes a ReservationManager.
 *
 * Allocates memory for a new ReservationManager and initializes internal
 * hash tables. The hash tables are configured to free memory of keys
 * and values when destroyed.
 *
 * @return Pointer to the newly created ReservationManager.
 */
ReservationManager* create_reservation_manager(void);

/**
 * @brief Adds a reservation to the ReservationManager.
 *
 * Inserts a reservation into the hash table using its reservation ID as the key.
 * The reservation ID string is duplicated to ensure safe memory management.
 *
 * @param reservation_manager Pointer to the ReservationManager.
 * @param reservation Pointer to the Reservation to add.
 */
void add_reservation(ReservationManager* reservation_manager, Reservation* reservation);

/**
 * @brief Retrieves all reservations indexed by reservation ID.
 *
 * Provides access to the hash table mapping reservation IDs to Reservation objects.
 *
 * @param reservation_manager Pointer to the ReservationManager.
 * @return Hash table of all reservations.
 */
GHashTable* get_all_reservations_by_id(ReservationManager* reservation_manager);

/**
 * @brief Retrieves the hash table of totals per week.
 *
 * Provides access to the hash table mapping week strings to per-week statistics
 * (nested hash tables).
 *
 * @param reservation_manager Pointer to the ReservationManager.
 * @return Hash table of totals per week.
 */
GHashTable* get_total_per_week(ReservationManager* reservation_manager);

/**
 * @brief Retrieves the per-week hash table for a specific week.
 *
 * Looks up the nested hash table corresponding to a given week key.
 *
 * @param reservation_manager Pointer to the ReservationManager.
 * @param week_key String identifier of the week.
 * @return Pointer to the nested hash table for the week, or NULL if not found.
 */
GHashTable* get_week_table(ReservationManager* reservation_manager, const char* week_key);

/**
 * @brief Retrieves a reservation by its ID.
 *
 * Performs a lookup in the reservations hash table.
 *
 * @param reservation_manager Pointer to the ReservationManager.
 * @param id Reservation ID string.
 * @return Pointer to the Reservation if found, NULL otherwise.
 */
Reservation* get_reservation_by_id(ReservationManager* reservation_manager, char* id);

/**
 * @brief Destroys a ReservationManager.
 *
 * Frees all memory associated with the ReservationManager, including
 * internal hash tables and their contents.
 *
 * @param reservation_manager Pointer to the ReservationManager to destroy.
 */
void destroy_reservation_manager(ReservationManager* reservation_manager);

#endif
