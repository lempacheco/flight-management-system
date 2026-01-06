#ifndef PASSAGEIROS_H
#define PASSAGEIROS_H

#include "datetime.h"
#include <stdio.h>

typedef struct passenger Passenger;
typedef enum gender {
	M,
	F,
	O
} Gender;

/**
 * @struct passenger
 * Represents a passenger in the system.
 *
 * This structure stores all relevant personal information of a
 *          passenger, including document number, first and last names,
 *          date of birth, and nationality. It is used to associate
 *          passengers with reservations and flights.
 */
typedef struct passenger {
    char document_number[10]; /**< Passenger document number (9 digits + '\0') */
    const char* first_name;   /**< Passenger first name */
    const char* last_name;    /**< Passenger last name */
    char dob[11];             /**< Date of birth (YYYY-MM-DD) */
    const char* nationality; /**< Passenger nationality */
} Passenger;

/**
 * @brief Allocates and initializes a Passenger structure.
 *
 * Allocates memory for a new Passenger and initializes all fields
 *          to safe default values.
 *
 * @return Pointer to the newly initialized Passenger.
 */
Passenger* initialize_passenger();

/**
 * @brief Creates a Passenger from dataset attributes.
 *
 * This function creates and initializes a Passenger structure
 *          using the values provided in the attributes array.
 *
 * @param attributes Array of strings containing passenger attributes in
 *                   the order defined by the dataset.
 * @return Pointer to the newly created Passenger.
 */
Passenger* create_passenger(char** attributes);

/**
 * @brief Retrieves the passenger document number.
 *
 * Returns the unique document number that identifies the passenger.
 *
 * @param passenger Pointer to the Passenger.
 * @return Passenger document number string.
 */
char* get_passenger_doc_number(Passenger* passenger);

/**
 * @brief Retrieves the passenger first name.
 *
 * Returns the passenger's first name.
 *
 * @param passenger Pointer to the Passenger.
 * @return Passenger first name.
 */
const char* get_passenger_first_name(Passenger* passenger);

/**
 * @brief Retrieves the passenger last name.
 *
 * Returns the passenger's last name.
 *
 * @param passenger Pointer to the Passenger.
 * @return Passenger last name.
 */
const char* get_passenger_last_name(Passenger* passenger);

/**
 * @brief Retrieves the passenger date of birth.
 *
 * Returns the date of birth stored in the passenger structure.
 *
 * @param passenger Pointer to the Passenger.
 * @return Date of birth string (YYYY-MM-DD).
 */
char* get_passenger_dob(Passenger* passenger);

/**
 * @brief Retrieves the passenger nationality.
 *
 * Returns the nationality associated with the passenger.
 *
 * @param passenger Pointer to the Passenger.
 * @return Passenger nationality.
 */
const char* get_passenger_nationality(Passenger* passenger);

/**
 * @brief Sets the passenger document number.
 *
 * Copies the provided document number into the passenger structure,
 *          ensuring it fits within the allocated fixed-size buffer.
 *
 * @param passenger Pointer to the Passenger.
 * @param new_value Document number string.
 */
void set_passenger_doc_number(Passenger* passenger, char new_value[]);

/**
 * @brief Sets the passenger first name.
 *
 * Duplicates the provided first name string and replaces any
 *          previously stored value, freeing old memory if necessary.
 *
 * @param passenger Pointer to the Passenger.
 * @param new_value Passenger first name.
 */
void set_passenger_first_name(Passenger* passenger, const char* new_value);

/**
 * @brief Sets the passenger last name.
 *
 *  Duplicates the provided last name string and replaces any
 *          previously stored value, freeing old memory if necessary.
 *
 * @param passenger Pointer to the Passenger.
 * @param new_value Passenger last name.
 */
void set_passenger_last_name(Passenger* passenger, const char* new_value);

/**
 * @brief Sets the passenger date of birth.
 *
 * Copies the date of birth string into the passenger structure
 *          using a fixed-size buffer.
 *
 * @param passenger Pointer to the Passenger.
 * @param new_value Date of birth string (YYYY-MM-DD).
 */
void set_passenger_dob(Passenger* passenger, char new_value[]);

/**
 * @brief Sets the passenger nationality.
 *
 *  Duplicates the nationality string and replaces any previously
 *          stored value, freeing old memory if necessary.
 *
 * @param passenger Pointer to the Passenger.
 * @param new_value Passenger nationality.
 */
void set_passenger_nationality(Passenger* passenger, const char* new_value);

/**
 * @brief Frees all memory associated with a Passenger.
 *
 *  Releases all dynamically allocated fields inside the Passenger
 *          structure and frees the structure itself, preventing memory
 *          leaks.
 *
 * @param passenger Pointer to the Passenger to be destroyed.
 */
void destroy_passenger(Passenger* passenger);



#endif
