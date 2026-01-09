#ifndef QUERY3_H
#define QUERY3_H

#include <glib.h>

#include "../models/flight.h"
#include "../models/airport.h"
#include "../database/flight_manager.h"
#include "../database/airport_manager.h"


/**
 * @brief Executes Query 3: finds the airport with the most departures in a given date range.
 *
 * This query scans all airports and determines which one has the highest number
 * of departures between two given dates (inclusive). If multiple airports have
 * the same maximum number of departures, the airport with the lexicographically
 * smallest IATA code is selected.
 *
 * Dates must be provided in the format "YYYY-MM-DD".
 *
 * @param initial_date Start date of the interval (inclusive), in "YYYY-MM-DD" format.
 * @param final_date   End date of the interval (inclusive), in "YYYY-MM-DD" format.
 * @param flight_manager   Pointer to the FlightManager containing flight data.
 * @param airport_manager  Pointer to the AirportManager containing airport data.
 * @param result_airport   Output parameter that will point to the airport with the
 *                         highest number of departures in the given period, or NULL
 *                         if no departures exist in the interval.
 * @param result_count     Output parameter that will store the number of departures
 *                         for the selected airport (0 if no airport qualifies).
 *
 * @note The returned Airport pointer is owned by the AirportManager and must not
 *       be freed by the caller.
 */
void query3(char[], char[], FlightManager*, AirportManager*, Airport**, int*);

#endif
