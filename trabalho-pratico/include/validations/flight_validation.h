#ifndef FLIGHT_VALIDATION_H
#define FLIGHT_VALIDATION_H

#include <glib.h>
#include "../validations/utils_validation.h"
#include "../validations/datetime_validation.h"
#include "../validations/aircraft_validation.h"
#include "../validations/airport_validation.h"
#include "../validations/utils_validation.h"
#include "../database/aircraft_manager.h"

int validate_flight(char**, int, AircraftManager*, int*);
int validate_flight_syntactic(char **, int, int*);
int validate_flight_id(char*);
int validate_flight_datetime_value(char [],char*, int, int*);
int validate_flight_gate(char*);
int validate_flight_status(char*);
int validate_flight_logic(char** attributes, AircraftManager* aircraft_manager);

/**
 * @brief Validates a complete flight record.
 *
 * This function performs both syntactic and logical validation of a flight.
 * A flight is considered valid only if both are respected.
 *
 * @param attributes Array of strings representing flight attributes.
 * @param size_attributes Number of attributes in the array.
 * @param aircraft_manager Pointer to the AircraftManager containing the flight hash table.
 * @param today Pointer to an integer array representing the current date.
 * @return 1 if the flight is valid, 0 otherwise.
 */
int validate_flight(char **attributes, int size_attributes,
                    AircraftManager* aircraft_manager, int* today);

/**
 * @brief Performs syntactic validation of flight attributes.
 *
 * This function checks whether all flight attributes follow the expected
 * formats, including identifiers, datetime values, airport codes,
 * flight status, and aircraft identifiers.
 *
 * @param attributes Array of strings representing flight attributes.
 * @param size_attributes Number of attributes in the array.
 * @param today Pointer to an integer array representing the current date.
 * @return 1 if all syntactic checks pass, 0 otherwise.
 */
int validate_flight_syntactic(char **attributes, int size_attributes, int* today);

/**
 * @brief Validates the format of a flight identifier.
 *
 * A valid flight identifier:
 *  - Has 7 or 8 characters
 *  - Starts with two uppercase letters (A–Z)
 *  - Is followed by digits (0–9)
 *
 * @param id String representing the flight identifier.
 * @return 1 if the identifier is valid, 0 otherwise.
 */
int validate_flight_id(char* id);

/**
 * @brief Validates a flight datetime field.
 *
 * This function validates a datetime value according to the flight status.
 * If the value is "N/A", it is only accepted when the flight status is
 * "Cancelled" and the field represents an actual datetime of departure/arrival.
 * Otherwise, the datetime must be valid and not go over the current date.
 *
 * @param value Datetime string to validate.
 * @param status Flight status.
 * @param isActual Flag indicating whether the datetime is an actual value (1) or scheduled (0).
 * @param today Pointer to an integer array representing the current date.
 * @return 1 if the datetime value is valid, 0 otherwise.
 */
int validate_flight_datetime_value(char value[], char* status, int isActual, int* today);

/**
 * @brief Validates the flight status.
 *
 * A flight status is considered valid if it is one of the following:
 *  - "Cancelled"
 *  - "On Time"
 *  - "Delayed"
 *
 * @param status String representing the flight status.
 * @return 1 if the status is valid, 0 otherwise.
 */
int validate_flight_status(char* status);

/**
 * @brief Performs logical validation of flight attributes.
 *
 * This function verifies the following:
 *  - Origin and destination airports must be different
 *  - Cancelled flights must have "N/A" actual datetimes
 *  - Arrival times must be after departure times
 *  - Delayed flights must have actual times later than scheduled times
 *  - The referenced aircraft must exist in the system
 *
 * @param attributes Array of strings representing flight attributes.
 * @param aircraft_manager Pointer to the AircraftManager.
 * @return 1 if all the rules are followed, 0 otherwise.
 */
int validate_flight_logic(char** attributes, AircraftManager* aircraft_manager);

#endif
