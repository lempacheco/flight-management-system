#ifndef AIRPORT_H
#define AIRPORT_H

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "../../include/validations/airport_validation.h"

typedef enum airportTypes {
	small_airport,
	medium_airport,
	large_airport,
	heliport,
	seaplane_base
} AirportTypes;

typedef struct airport Airport;

int get_airport_integer_id(Airport* airport);

void set_airport_integer_id(Airport* airport, int id);


Airport* initialize_airport();
Airport* create_airport(char**);

/* GETTERS */

char* get_airport_code(Airport*);
const char* get_airport_name(Airport*);
const char* get_airport_city(Airport*);
const char* get_airport_country(Airport*);
AirportTypes get_airport_type(Airport*);
int get_q1_arrivals(Airport*);
int get_q1_departures(Airport*);

/* SETTERS */

void set_airport_code (Airport*, char newValue[]);
void set_airport_name (Airport*, const char* newValue);
void set_airport_city (Airport*, const char* newValue);
void set_airport_country (Airport*, const char* newValue);
void set_airport_type (Airport*, AirportTypes);
void set_q1_arrivals(Airport*, int);
void set_q1_departures(Airport*, int);

/* DESTROY */

void destroy_airport (Airport*);

/* HELPERS */

AirportTypes string_to_airport_type (char*);

/**
 * @brief Structure representing an airport.
 *
 * This structure stores all relevant information about an airport,
 *          including its IATA code, name, city, country and airport type.
 */

typedef struct airport Airport;


/**
 * @brief Allocates and initializes an empty Airport structure.
 *
 * Dynamically allocates memory for an Airport structure and
 *          initializes all fields with default values. String fields are
 *          initialized to NULL and the IATA code is set to an empty string.
 *
 * @return Pointer to the newly allocated Airport structure, or NULL if
 *         memory allocation fails.
 */
Airport* initialize_airport(void);

/**
 * @brief Creates and initializes an Airport using parsed attributes.
 *
 * Allocates a new Airport structure and fills its fields using
 *          the provided attributes array. The airport type is first converted
 *          from string to the corresponding AirportTypes enum.
 *
 * @param attributes Array of strings containing the airport attributes.
 * @return Pointer to the created Airport structure, or NULL if allocation fails.
 */
Airport* create_airport(char** attributes);

char* get_airport_code(Airport*);
const char* get_airport_name(Airport*);
const char* get_airport_city(Airport*);
const char* get_airport_country(Airport*);
AirportTypes get_airport_type(Airport*);
/**
 * @brief Retrieves the airport IATA code.
 *
 * Returns the three-letter IATA code associated with the airport.
 *
 * @param airport Pointer to the Airport structure.
 * @return Pointer to the airport IATA code string.
 */
char* get_airport_code(Airport* airport);

/**
 * @brief Retrieves the airport name.
 *
 * Returns the full name of the airport.
 *
 * @param airport Pointer to the Airport structure.
 * @return Airport name string.
 */
const char* get_airport_name(Airport* airport);

/**
 * @brief Retrieves the airport city.
 *
 * Returns the name of the city where the airport is located.
 *
 * @param airport Pointer to the Airport structure.
 * @return Airport city string.
 */
const char* get_airport_city(Airport* airport);

/**
 * @brief Retrieves the airport country.
 *
 * @Returns the name of the country where the airport is located.
 *
 * @param airport Pointer to the Airport structure.
 * @return Airport country string.
 */
const char* get_airport_country(Airport* airport);

/**
 * @brief Retrieves the airport type.
 *
 * Returns the airport type as an AirportTypes enumeration value.
 *
 * @param airport Pointer to the Airport structure.
 * @return Airport type.
 */
AirportTypes get_airport_type(Airport* airport);

/* HELPERS */
/**
 * @brief Sets the airport IATA code.
 *
 * Copies the provided IATA code into the internal fixed-size array.
 *          Only the first three characters are stored.
 *
 * @param airport Pointer to the Airport structure.
 * @param new_value New IATA code string.
 */
void set_airport_code(Airport* airport, char new_value[]);

/**
 * @brief Sets the airport name.
 *
 * Frees any previously stored name and stores a duplicate of the provided string.
 *
 * @param airport Pointer to the Airport structure.
 * @param new_value Airport name.
 */
void set_airport_name(Airport* airport, const char* new_value);

/**
 * @brief Sets the airport city.
 *
 * Frees any previously stored city and stores a duplicate of the provided string.
 *
 * @param airport Pointer to the Airport structure.
 * @param new_value City name.
 */
void set_airport_city(Airport* airport, const char* new_value);

/**
 * @brief Sets the airport country.
 *
 * Frees any previously stored country and stores a duplicate of the provided string.
 *
 * @param airport Pointer to the Airport structure.
 * @param new_value Country name.
 */
void set_airport_country(Airport* airport, const char* new_value);

/**
 * @brief Sets the airport type.
 *
 * Updates the airport type enumeration value.
 *
 * @param airport Pointer to the Airport structure.
 * @param new_value New airport type.
 */
void set_airport_type(Airport* airport, AirportTypes new_value);

/**
 * @brief Frees all memory associated with an Airport.
 *
 * Releases all dynamically allocated strings and frees the
 *          Airport structure itself.
 *
 * @param airport Pointer to the Airport structure to destroy.
 */
void destroy_airport(Airport* airport);

/**
 * @brief Converts a string to an AirportTypes value.
 *
 * Compares the given string with the known airport type strings
 *          and returns the corresponding AirportTypes enumeration value.
 *          If the string does not match any known type, seaplane_base is returned
 *          by default.
 *
 * @param str String representing the airport type.
 * @return Corresponding AirportTypes value.
 */
AirportTypes string_to_airport_type(char* str);

#endif
