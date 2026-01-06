#ifndef AIRCRAFT_VALIDATION_H
#define AIRCRAFT_VALIDATION_H

#include <string.h>
#include "../validations/datetime_validation.h"
#include "../validations/utils_validation.h"

/**
 * @brief Validates an aircraft identifier.
 *
 * An aircraft ID is considered valid if:
 * - It has exactly 8 characters;
 * - The 3rd character is a dash '-';
 * - All other characters are uppercase letters (A–Z) or digits (0–9).
 *
 * Example of a valid ID: "AB-12345"
 *
 * @param id String representing the aircraft identifier.
 * @return 1 if the ID is valid, 0 otherwise.
 */
int validate_aircraft_id(char* id);

/**
 * @brief Validates an aircraft attribute record.
 *
 * This function verifies that:
 * - No required attribute is empty
 * - The aircraft production or registration date is valid and doesn't
 *   go over the current date
 *
 * The date validation is performed using an external datetime validation
 * function.
 *
 * @param attributes Array of strings representing aircraft attributes.
 * @param size_attributes Number of attributes in the array.
 * @param today Pointer to an integer array representing the current date.
 * @return 1 if the aircraft data is valid, 0 otherwise.
 */
int validate_aircraft(char **attributes, int size_attributes, int* today);

#endif
