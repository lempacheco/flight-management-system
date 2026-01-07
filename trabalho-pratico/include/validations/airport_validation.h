#ifndef AIRPORT_VALIDATION_H
#define AIRPORT_VALIDATION_H

#include "../validations/datetime_validation.h"
#include "../validations/utils_validation.h"

int validate_airport_code (char code[]);
int validate_icao (char icao[]);
int validate_latitude_longitude (const char* value);
int validate_airport_type (const char* type);
int validate_airport(char **attributes, int size_attributes);

/**
 * @brief Validates an airport IATA code.
 *
 * An airport code is considered valid if:
 * - It's not an empty string;
 * - It has exactly 3 characters;
 * - All characters are uppercase letters.
 *
 * @param code String representing the airport code.
 * @return 1 if the code is valid, 0 otherwise.
 */
int validate_airport_code(char code[]);

/**
 * @brief Validates an airport ICAO code.
 *
 * An ICAO code is considered valid if:
 * - It has exactly 4 characters;
 * - All characters are uppercase letters.
 *
 * @param icao String representing the ICAO code.
 * @return 1 if the code is valid, 0 otherwise.
 */
int validate_icao(char icao[]);

/**
 * @brief Syntactically validates a latitude/longitude.
 *
 * Checks whether the string represents a valid numeric value, possibly
 * containing a negative sign and a decimal point.
 *
 * @param value String representing the latutude/longitude.
 * @return 1 if the syntax is valid, 0 otherwise.
 */
int validate_latitude_longitude_syntactic(const char* value);

/**
 * @brief Validates the latitude of an airport.
 *
 * In addition to syntactic validation, this function verifies if
 * the numeric value is within the valid range [-90, 90].
 *
 * @param value String representing the latitude.
 * @return 1 if the latitude is valid, 0 otherwise.
 */
int validate_latitude(const char *value);

/**
 * @brief Validates the longitude of an airport.
 *
 * In addition to syntactic validation, this function verifies if
 * the numeric value is within the valid range [-180, 180].
 *
 * @param value String representing the longitude.
 * @return 1 if the longitude is valid, 0 otherwise.
 */
int validate_longitude(const char *value);

/**
 * @brief Validates the type of an airport.
 *
 * The valid airport types are:
 * - "small_airport"
 * - "medium_airport"
 * - "large_airport"
 * - "heliport"
 * - "seaplane_base"
 *
 * @param type String representing the airport type.
 * @return 1 if the type is valid, 0 otherwise.
 */
int validate_airport_type(const char* type);

/**
 * @brief Validates all relevant airport attributes.
 *
 * This function does all the individual validations required to confirm
 * if an airport is valid, including:
 * - IATA code;
 * - Coordinates;
 * - ICAO code;
 * - Airport type.
 *
 * @param attributes Array of strings containing the airport attributes.
 * @param size_attributes Number of attributes in the array.
 * @return 1 if the airport is valid, 0 otherwise.
 */
int validate_airport(char **attributes, int size_attributes);

#endif
