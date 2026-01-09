#ifndef RESERVATION_VALIDATION_H
#define RESERVATION_VALIDATION_H

#include "../database/flight_manager.h"
#include "../database/passenger_manager.h"

/**
 * @file reservation_validation.h
 * @brief Validation functions for reservation records.
 *
 * This module provides all semantic and syntactic validation
 * functions related to reservations. These include checks for:
 *  - Reservation identifiers
 *  - Flight identifiers
 *  - Seat formats
 *  - Boolean attributes
 *  - Referential integrity against flights and passengers
 */

/**
 * @brief Validates the format of a reservation ID.
 *
 * A valid reservation ID must:
 *  - Have exactly 10 characters
 *  - Start with the letter 'R'
 *  - Be followed by 9 digits
 *
 * @param reservation_id String containing the reservation ID.
 * @return 1 if valid, 0 otherwise.
 */
int validate_reservation_id(char *);

/**
 * @brief Validates the format of a reservation's flight ID list.
 *
 * The expected format is:
 *  - "['FLIGHT1']"
 *  - "['FLIGHT1', 'FLIGHT2']"
 *
 * Each flight ID must follow the flight ID format rules.
 *
 * @param flight_ids String representing the flight ID list.
 * @return 1 if valid, 0 otherwise.
 */
int validate_reservation_flight_ids(char *);

/**
 * @brief Validates the seat format of a reservation.
 *
 * A valid seat is:
 *  - 2 or 3 characters long
 *  - Starts with one or two digits
 *  - Ends with an uppercase letter (A–Z)
 *
 * Examples: "12A", "3F", "23C"
 *
 * @param seat Seat string.
 * @return 1 if valid, 0 otherwise.
 */
int validate_reservation_seat(char *);

/**
 * @brief Validates the "extra luggage" boolean field.
 *
 * Accepts only the strings "true" or "false".
 *
 * @param extra_luggage Boolean string.
 * @return 1 if valid, 0 otherwise.
 */
int validate_reservation_extra_luggage(char *);

/**
 * @brief Validates the "priority boarding" boolean field.
 *
 * Accepts only the strings "true" or "false".
 *
 * @param priority_boarding Boolean string.
 * @return 1 if valid, 0 otherwise.
 */
int validate_reservation_priority_boarding(char *);

/**
 * @brief Converts a reservation flight ID list into individual IDs.
 *
 * Parses a string of the form:
 *   "['F1']" or "['F1', 'F2']"
 *
 * and returns a dynamically allocated array with:
 *   - r[0] = first flight ID
 *   - r[1] = second flight ID (or NULL if not present)
 *
 * The caller is responsible for freeing the returned strings.
 *
 * @param s Flight ID list string.
 * @return Array of strings, or NULL on error.
 */
char **string_to_reservation_flight_ids(char *);

/**
 * @brief Checks whether the reservation's flights exist and are consistent.
 *
 * If two flights are provided, the destination of the first flight
 * must match the origin of the second.
 *
 * @param attributes Flight ID list string.
 * @param flight_manager Flight manager used to look up flights.
 * @return 1 if valid, 0 otherwise.
 */
int validate_reservation_valid_flights(char *, FlightManager *);

/**
 * @brief Checks whether the passenger exists in the system.
 *
 * @param document_number Passenger document number.
 * @param passenger_manager Passenger manager.
 * @return 1 if the passenger exists, 0 otherwise.
 */
int validate_reservation_valid_passengers(char *, PassengerManager *);

/**
 * @brief Validates a full reservation record.
 *
 * This performs:
 *  - Field presence checks
 *  - Reservation ID validation
 *  - Flight ID format validation
 *  - Passenger document validation
 *  - Referential integrity against flights and passengers
 *
 * @param attributes Array of reservation fields.
 * @param size_attributes Number of fields.
 * @param passenger_manager Passenger manager.
 * @param flight_manager Flight manager.
 * @return 1 if the reservation is valid, 0 otherwise.
 */
int validate_reservation(char **,
                         int,
                         PassengerManager *,
                         FlightManager *);

#endif
