#ifndef QUERY5
#define QUERY5

#include <glib.h>
#include "../database/flight_manager.h"

/**
 * @brief Stores average delay statistics for an airline.
 *
 *This structure aggregates delay-related metrics for a single
 *          airline, including:
 *          - the total number of delayed flights;
 *          - the average delay in minutes (floating-point);
 *          - the average delay rounded to milliseconds (integer),
 *            used for stable and precise sorting.
 */
typedef struct avgDelayByAirline{
    char* airline;             /**< Airline identifier */
    int delay_count;           /**< Number of delayed flights */
    float avg_delay;           /**< Average delay (floating-point) */
    int avg_delay_rounded;     /**< Average delay rounded for comparison */
} AvgDelayByAirline;

/**
 * @brief Computes average delay statistics for a single airline.
 *
 *Callback function used with g_hash_table_foreach().
 *          For each airline entry in the hash table of delayed flights,
 *          this function:
 *          - retrieves the total delay and number of delayed flights;
 *          - computes the average delay;
 *          - stores the result in an AvgDelayByAirline structure;
 *          - appends the structure to a GArray.
 *
 * @param key Airline identifier (hash table key).
 * @param value Pointer to a DelayedFlightsByAirline structure.
 * @param user_data Pointer to a GArray where results are accumulated.
 */
void calc_avg_delay_by_airline(gpointer key, gpointer value, gpointer user_data);

/**
 * @brief Comparison function for sorting airlines by average delay.
 *
 *Compares two AvgDelayByAirline entries according to:
 *          1) descending order of rounded average delay;
 *          2) ascending lexicographical order of airline identifiers
 *             in case of ties.
 *          This function is used by g_array_sort().
 *
 * @param x Pointer to the first AvgDelayByAirline element.
 * @param y Pointer to the second AvgDelayByAirline element.
 *
 * @return A negative, zero, or positive value depending on ordering.
 */
int compare_airline_avg_delay(const void* x, const void* y);

/**
 * @brief Executes Query 5.
 *
 *Computes the Top-N airlines with the highest average delay.
 *          The function:
 *          - retrieves delayed flight data grouped by airline;
 *          - lazily computes and caches average delay statistics
 *            (to avoid recomputation on subsequent calls);
 *          - sorts airlines by average delay (descending);
 *          - returns the top N results, including:
 *              • airline identifiers,
 *              • number of delayed flights,
 *              • average delay values.
 *
 * @param fm Pointer to the FlightManager.
 * @param n Maximum number of airlines to return.
 * @param result_airlines Output array of airline identifiers.
 * @param result_delay_count Output array of delayed flight counts.
 * @param result_avg_delay Output array of average delay values.
 * @param len Output parameter with the total number of available results.
 */
void query5(FlightManager* fm,
            int n,
            char*** result_airlines,
            int** result_delay_count,
            float** result_avg_delay,
            int* len);

#endif
