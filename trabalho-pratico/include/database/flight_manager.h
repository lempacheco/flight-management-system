#ifndef FLIGHT_MANAGER_H
#define FLIGHT_MANAGER_H

#include <glib.h>
#include "../models/flight.h"

/**
 * @brief Aggregated delay statistics for a specific airline.
 *
 * This structure stores the total accumulated delay time and the
 * number of delayed flights associated with a given airline.
 */
typedef struct delayedFlightsByAirline DelayedFlightsByAirline;

/**
 * @brief Average delay statistics for an airline.
 *
 * This structure is used to store precomputed average delay values
 * for each airline, allowing efficient access during query processing.
 */
typedef struct avgDelayByAirline AvgDelayByAirline;

/**
 * @brief Dynamic list of departure days for one airport.
 *
 * This structure stores all departure dates (as integers) for a given airport.
 */
typedef struct dayList DayList;

/**
 * @brief Manages all flight-related data.
 *
 * The FlightManager stores flights indexed by ID, groups flights by
 * airport and departure time, and maintains airline delay statistics.
 */
typedef struct flightManager FlightManager;

/**
 * @brief Creates and initializes a FlightManager.
 *
 * Allocates memory for a new FlightManager and initializes all
 * internal data structures used to manage flight information.
 *
 * @return Pointer to the newly created FlightManager.
 */
FlightManager* create_flight_manager(void);

/**
 * @brief Comparison function for string keys used in GTree.
 *
 * Compares two strings. This function is used internally 
 * to order keys in trees indexed by datetime strings.
 *
 * @param a Pointer to the first string.
 * @param b Pointer to the second string.
 * @param user_data Optional user data (unused).
 * @return An integer less than, equal to, or greater than zero if
 *         the first string is found to be less than, equal to, or
 *         greater than the second string.
 */
gint compare_strings_with_data(gconstpointer, gconstpointer, gpointer);

/**
 * @brief Adds a flight to the FlightManager.
 *
 * Inserts a flight into the flight-by-ID table and, if applicable,
 * updates auxiliary structures:
 *  - Groups the flight by origin airport and actual departure time
 *  - Updates airline delay statistics for delayed flights
 *
 * @param flight_manager Pointer to the FlightManager.
 * @param flight Pointer to the Flight to be added.
 */
void add_flight(FlightManager*, Flight*, int, int);

/**
 * @brief Retrieves all flights indexed by ID.
 *
 * This function provides access to the hash table that maps flight IDs
 * to their corresponding Flight structures
 * 
 * @param flight_manager Pointer to the FlightManager.
 * @return GHashTable mapping flight IDs to Flight objects.
 */
GHashTable* get_all_flights_by_id(FlightManager*);

/**
 * @brief Retrieves a flight by its identifier.
 *
 * This function performs a lookup in the flight-by-ID index and returns
 * the corresponding Flight if it exists.
 * 
 * @param flight_manager Pointer to the FlightManager.
 * @param id Flight identifier.
 * @return Pointer to the Flight if found, NULL otherwise.
 */
Flight* get_flight_by_id(FlightManager*, char*);

/**
 * @brief Retrieves all flights grouped by airport.
 *
 * This function returns the hash table that associates airport codes
 * with trees containing flights departing from those airports.
 * 
 * @param flight_manager Pointer to the FlightManager.
 * @return GHashTable mapping airport codes to GTree structures.
 */
GHashTable* get_all_flights_by_airport(FlightManager*);

/**
 * @brief Retrieves flights associated with a specific airport.
 *
 * The returned tree contains flights indexed by their actual departure
 * datetime, allowing ordered traversal.
 * 
 * @param flight_manager Pointer to the FlightManager.
 * @param code Airport code.
 * @return GTree containing flights indexed by actual departure datetime.
 */
GTree* get_flights_by_airport(FlightManager*, char*);

/**
 * @brief Retrieves all delayed flight statistics by airline.
 *
 * This function looks up the delay statistics associated with a given
 * airline and returns the corresponding structure.
 * 
 * @param flight_manager Pointer to the FlightManager.
 * @return GHashTable mapping airline identifiers to delay statistics.
 */
GHashTable* get_all_delayed_flights_by_airline(FlightManager*);

/**
 * @brief Retrieves delay statistics for a specific airline.
 *
 * This function extracts the total delay time from a delay statistics
 * structure.
 * 
 * @param flight_manager Pointer to the FlightManager.
 * @param airline Airline identifier.
 * @return Pointer to DelayedFlightsByAirline structure or NULL if not found.
 */
DelayedFlightsByAirline* get_delayed_flight_by_airline(FlightManager*, char*);

/**
 * @brief Retrieves the total accumulated delay time for an airline.
 *
 * This function extracts the number of delayed flights from a delay
 * statistics structure.
 * 
 * @param r Pointer to a DelayedFlightsByAirline structure.
 * @return Total delay time.
 */
int get_delayed_flight_by_airline_total_delay(DelayedFlightsByAirline*);

/**
 * @brief Retrieves the number of delayed flights for an airline.
 *
 * This function returns the array containing precomputed average delay
 * values per airline, typically used to speed up query processing.
 * 
 * @param r Pointer to a DelayedFlightsByAirline structure.
 * @return Number of delayed flights.
 */
int get_delayed_flight_by_airline_delayed_flights(DelayedFlightsByAirline*);

/**
 * @brief Retrieves the array containing average delay statistics per airline.
 *
 * This function replaces any previously stored average delay data with
 * a new array. Existing data is properly freed before assignment.
 * 
 * @param flight_manager Pointer to the FlightManager.
 * @return GArray containing AvgDelayByAirline structures.
 */
GArray* get_all_airlines_avg_delay(FlightManager*);

/**
 * @brief Sets the array containing average delay statistics per airline.
 *
 * Frees any previously stored array before assigning the new one.
 *
 * @param flight_manager Pointer to the FlightManager.
 * @param airlines_avg_delay GArray containing average delay statistics.
 */
void set_all_airlines_avg_delay(FlightManager*, GArray*);

/**
 * @brief Destroys a FlightManager and frees all associated resources.
 *
 * Frees all internal hash tables, trees, arrays, and the FlightManager
 * structure itself.
 *
 * @param flight_manager Pointer to the FlightManager to be destroyed.
 */
void destroy_flight_manager(FlightManager*);

/**
 * @brief Get the list of departure days for an airport.
 *
 * @param fm FlightManager instance
 * @param airport_id Airport index
 * @return Pointer to DayList, or NULL if airport_id is invalid
 */
const DayList* get_departure_days_for_airport(FlightManager*, int);

/**
 * @brief Get number of departure days stored in a DayList.
 */
int get_departure_days_size(const DayList*);

/**
 * @brief Sort all departure-day lists.
 */
void sort_flight_manager_tmp_departure_days(FlightManager*);

/**
 * @brief Count departures between two days (inclusive).
 *
 * @param dl DayList (must be sorted)
 * @param start_day Start day
 * @param end_day End day
 * @return Number of departures in the range
 */
int count_departures_in_range(const DayList*, int, int);

#endif
