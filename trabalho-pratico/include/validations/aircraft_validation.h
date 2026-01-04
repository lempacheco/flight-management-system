#ifndef AIRCRAFT_VALIDATION_H
#define AIRCRAFT_VALIDATION_H

#include <string.h>
#include "../validations/datetime_validation.h"
#include "../validations/utils_validation.h"

int validate_aircraft_id(char*);
int validate_aircraft(char **attributes, int size_attributes, int*);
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
 * @brief Validates all relevant attributes of an aircraft.
 *
 * This function does all the individual validations required to confirm
 * if an aircraft is valid, including:
 * - Date of manufacture.
 *
 * @param attributes Array of strings containing the aircraft attributes.
 * @param size_attributes Number of attributes in the array.
 * @return 1 if the aircraft is valid, 0 otherwise.
 */
int validate_aircraft(char **attributes, int size_attributes);

#endif
