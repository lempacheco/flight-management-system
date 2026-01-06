#ifndef OUTPUT_H
#define OUTPUT_H

#include "../../include/models/airport.h"
#include "../../include/models/aircraft.h"
#include "../../include/models/passenger.h"
#include <stdlib.h>
#include <glib.h>

/**
 * @brief Formats the output for Query 1.
 *
 * @details Constructs a string containing airport information and its arrivals/departures count.
 *          Format: airport_code<sep>name<sep>city<sep>country<sep>type<sep>arrivals<sep>departures\n
 *
 * @param airport Pointer to an Airport object pointer.
 * @param arrivals Pointer to an integer containing the number of arrivals.
 * @param departures Pointer to an integer containing the number of departures.
 * @param separator Character used as the separator in the output.
 * @return Newly allocated string containing the formatted output. Must be freed by caller.
 */
char* format_output_query1(Airport** airport, int* arrivals, int* departures, char separator);

/**
 * @brief Formats the output for Query 2 (aircraft flight counts).
 *
 * @details Constructs a multi-line string for each aircraft including identifier, manufacturer,
 *          model, and flight count.
 *
 * @param len Pointer to the number of aircraft entries.
 * @param result_aircrafts Pointer to an array of Aircraft pointers.
 * @param result_flight_counts Pointer to an array of integers containing flight counts.
 * @param separator Character used as the separator in the output.
 * @return Newly allocated string containing the formatted output. Must be freed by caller.
 */
char* format_output_query2(int* len, Aircraft*** result_aircrafts, int** result_flight_counts, char separator);

/**
 * @brief Formats the output for Query 3 (airport passenger count or other metric).
 *
 * @param airport Pointer to an Airport object pointer.
 * @param count Pointer to an integer containing the count.
 * @param separator Character used as the separator in the output.
 * @return Newly allocated string containing the formatted output. Must be freed by caller.
 */
char* format_output_query3(Airport** airport, int* count, char separator);

/**
 * @brief Formats the output for Query 4 (passenger top N statistics).
 *
 * Produces a string with passenger details and a count (e.g., top 10 reservations).
 *          Format: doc_number<sep>first_name<sep>last_name<sep>dob<sep>nationality<sep>count\n
 *
 * @param passenger Pointer to a Passenger object pointer.
 * @param count_top_10 Pointer to an integer representing the count.
 * @param separator Character used as the separator in the output.
 * @return Newly allocated string containing the formatted output. Must be freed by caller.
 */
char* format_output_query4 (Passenger** passenger, int* count_top_10, char separator);

/**
 * @brief Formats the output for Query 5 (airline delays and average delays).
 *
 * Each line contains airline name, total delayed flights, and average delay.
 *          Format: airline<sep>delayed_count<sep>avg_delay\n
 *
 * @param result_airlines Array of strings containing airline names.
 * @param result_delays_count Array of integers containing total delayed flights.
 * @param result_avg_delays Array of floats containing average delays.
 * @param n Number of elements in the arrays.
 * @param len Maximum number of elements to include in the output.
 * @param separator Character used as the separator in the output.
 * @return Newly allocated string containing the formatted output. Must be freed by caller.
 */
char* format_output_query5(char** result_airlines, int* result_delays_count, float* result_avg_delays, int n, int len, char separator);

/**
 * @brief Formats the output for Query 6 (weekly arrivals per airport).
 *
 * creates a string with the
 * Format: "code<sep>arrival_count\n"
 * 
 * @param code Airport code string.
 * @param arrival_count Pointer to an integer representing the number of arrivals.
 * @param separator Character used as the separator in the output.
 * @return Newly allocated string containing the formatted output. Must be freed by caller.
 */
char* format_output_query6(char* code, int* arrival_count, char separator);

/**
 * @brief Writes a formatted result string to a file.
 *
 * Opens the file at the specified path in write mode and writes the string.
 *          If the result is NULL or file cannot be opened, writes a newline instead.
 *
 * @param result String containing the formatted result.
 * @param result_path Path to the output file.
 */
void write_to_result_file(char* result, const char* result_path);

#endif
