#ifndef PASSENGER_VALIDATION_H
#define PASSENGER_VALIDATION_H

#include "../validations/datetime_validation.h"
#include "../validations/utils_validation.h"
#include <ctype.h>

int validate_passenger_email (const char* email);
int validate_passenger_document_number(char* document_number);
int validate_passenger_gender (const char* gender);
int validate_passenger(char **attributes, int size_attributes, int*);

/**
 * @brief Validates a passenger email address.
 *
 * This function checks whether an email address follows this structure:
 *  - Contains exactly one '@' character
 *  - The username part (before '@') may contain lowercase letters,
 *    digits, and dots
 *  - The domain is composed of lowercase letters separated by a dot
 *  - The top-level domain length must be between 2 and 3 characters
 *
 * @param email String representing the passenger email.
 * @return 1 if the email is valid, 0 otherwise.
 */
int validate_passenger_email(const char* email);

/**
 * @brief Validates a passenger document number.
 *
 * A document number is considered valid if:
 *  - It has exactly 9 characters
 *  - All characters are digits (0–9)
 *
 * @param document_number String representing the passenger document number.
 * @return 1 if the document number is valid, 0 otherwise.
 */
int validate_passenger_document_number(char* document_number);

/**
 * @brief Validates a passenger gender value.
 *
 * A gender value is considered valid if it matches one of the following:
 *  - "F" (Female)
 *  - "M" (Male)
 *  - "O" (Other)
 *
 * @param gender String representing the passenger gender.
 * @return 1 if the gender value is valid, 0 otherwise.
 */
int validate_passenger_gender(const char* gender);

/**
 * @brief Validates all of a passengers atributes.
 *
 * This function performs validation on all relevant passenger attributes,
 * including:
 *  - Document number format
 *  - Date of birth validity
 *  - Email format
 *  - Gender value
 *
 * It also ensures that no mandatory attribute is empty.
 *
 * @param attributes Array of strings representing passenger attributes.
 * @param size_attributes Number of attributes in the array.
 * @param today Pointer to an integer array representing the current date.
 * @return 1 if valid, 0 otherwise.
 */
int validate_passenger(char **attributes, int size_attributes, int* today);

#endif
