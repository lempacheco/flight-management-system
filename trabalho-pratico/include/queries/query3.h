#ifndef QUERY3_H
#define QUERY3_H

#include <glib.h>
#include "../models/flight.h"
#include "../models/airport.h"
#include "../models/datetime.h"
#include "../loader/loader.h"

/**
 * @brief Auxiliary structure used to count flights within a date range.
 *
 *This structure is used as user data during the traversal of a
 *          GTree that maps dates to flight counts. It stores the start and
 *          end dates of the interval and accumulates the total number of
 *          flights that occur within that range.
 */
typedef struct {
    const char* start; /**< Initial date of the interval (inclusive) */
    const char* end;   /**< Final date of the interval (inclusive) */
    int total;         /**< Accumulated number of flights in the interval */
} DateRangeCounter;

/**
 * @brief Counts flights that occur within a given date range.
 *
 *This function is used as a callback for g_tree_foreach().
 *          For each date (key) and corresponding flight count (value),
 *          it verifies whether the date lies between the start and end
 *          dates defined in the DateRangeCounter. If so, the count is
 *          added to the total accumulator.
 *
 * @param key Pointer to the date string (YYYY-MM-DD).
 * @param value Pointer encoded integer representing the number of flights
 *              on that date.
 * @param user_data Pointer to a DateRangeCounter structure.
 *
 * @return FALSE to continue iterating over the GTree.
 */
gboolean count_in_range(gpointer key, gpointer value, gpointer user_data);

/**
 * @brief Executes Query 3.
 *
 *Determines the airport with the highest number of flights
 *          within a given date interval. For each airport, all flights
 *          are grouped by date in a GTree. The function counts the number
 *          of flights between the initial and final dates (inclusive)
 *          and selects the airport with the highest total. In case of a
 *          tie, the airport with the lexicographically smaller code is
 *          chosen.
 *
 * @param initial_date Initial date of the interval (YYYY-MM-DD).
 * @param final_date Final date of the interval (YYYY-MM-DD).
 * @param flight_manager Pointer to the FlightManager.
 * @param airport_manager Pointer to the AirportManager.
 * @param result_airport Output parameter with the resulting Airport.
 * @param result_count Output parameter with the total number of flights.
 */
void query3(char initial_date[], char final_date[], FlightManager* flight_manager, AirportManager* airport_manager, Airport** result_airport, int* result_count);

#endif
