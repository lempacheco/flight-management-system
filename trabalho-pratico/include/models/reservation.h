#ifndef RESERVAS_H
#define RESERVAS_H

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "flight.h"

/**
 * @struct reservation
 * @brief Represents a reservation made by a passenger.
 *
 * This structure stores all information related to a reservation,
 *          including the reservation identifier, associated flight identifiers,
 *          passenger document number, reservation price, and additional
 *          nationality data used specifically for query 6.
 */
typedef struct reservation {
    char flight_id1[9];          /**< First flight identifier (if applicable) */
    char flight_id2[9];          /**< Second flight identifier (optional) */
    char document_number[10];    /**< Passenger document number (9 digits + '\0') */
    const char* q6_nationality;  /**< Passenger nationality used in query 6 */
    float price;                 /**< Reservation price */
    char reservation_id[11];     /**< Reservation ID ('R' followed by 9 digits) */
} Reservation;

/**
 * @brief Allocates and initializes a Reservation structure.
 *
 * Allocates memory for a Reservation and initializes all fields
 *          to safe default values. 
 *
 * @return Pointer to the initialized Reservation, or NULL on allocation failure.
 */
Reservation* initialize_reservation();

/**
 * @brief Creates a Reservation from dataset attributes.
 *
 * Parses reservation attributes from the dataset, splits flight
 *          identifiers if necessary, converts the price to a float, and
 *          initializes all reservation fields accordingly.
 *
 * @param attributes Array of strings containing reservation data.
 * @return Pointer to the newly created Reservation, or NULL on failure.
 */
Reservation* create_reservation(char** attributes);

/**
 * @brief Retrieves the reservation identifier.
 *
 * Returns the unique identifier of the reservation.
 *
 * @param reservation Pointer to the Reservation.
 * @return Reservation identifier string.
 */
char* get_reservation_id(Reservation* reservation);

/**
 * @brief Retrieves the first flight identifier.
 *
 * Returns the identifier of the first flight associated with
 *          the reservation.
 *
 * @param reservation Pointer to the Reservation.
 * @return First flight identifier.
 */
char* get_reservation_flight_id1(Reservation* reservation);

/**
 * @brief Retrieves the second flight identifier.
 *
 * Returns the identifier of the second flight associated with
 *          the reservation, if any.
 *
 * @param reservation Pointer to the Reservation.
 * @return Second flight identifier or empty string.
 */
char* get_reservation_flight_id2(Reservation* reservation);

/**
 * @brief Retrieves the passenger document number.
 *
 * Returns the document number of the passenger who made
 *          the reservation.
 *
 * @param reservation Pointer to the Reservation.
 * @return Passenger document number.
 */
char* get_reservation_document_number(Reservation* reservation);

/**
 * @brief Retrieves the reservation price.
 *
 * Returns the monetary value associated with the reservation.
 *
 * @param reservation Pointer to the Reservation.
 * @return Reservation price.
 */
float get_reservation_price(Reservation* reservation);

/**
 * @brief Retrieves the nationality associated with query 6.
 *
 * Returns the nationality stored for query 6 calculations.
 *
 * @param reservation Pointer to the Reservation.
 * @return Nationality string.
 */
const char* get_q6_reservation_nationality(Reservation* reservation);

/**
 * @brief Sets the reservation identifier.
 *
 * Copies the reservation identifier into the internal fixed-size
 *          buffer of the Reservation structure.
 *
 * @param reservation Pointer to the Reservation.
 * @param reservation_id Reservation identifier string.
 */
void set_reservation_id(Reservation* reservation, char reservation_id[]);

/**
 * @brief Sets the first flight identifier.
 *
 * Copies the first flight identifier into the Reservation structure.
 *          If the provided value is NULL, the field is set to an empty string.
 *
 * @param reservation Pointer to the Reservation.
 * @param flight_id Flight identifier string.
 */
void set_reservation_flight_id1(Reservation* reservation, char* flight_id);

/**
 * @brief Sets the second flight identifier.
 *
 * Copies the second flight identifier into the Reservation structure.
 *          If the provided value is NULL, the field is set to an empty string.
 *
 * @param reservation Pointer to the Reservation.
 * @param flight_id Flight identifier string.
 */
void set_reservation_flight_id2(Reservation* reservation, char* flight_id);

/**
 * @brief Sets the passenger document number.
 *
 * Copies the passenger document number into the Reservation structure.
 *
 * @param reservation Pointer to the Reservation.
 * @param document_number Passenger document number.
 */
void set_reservation_document_number(Reservation* reservation, char* document_number);

/**
 * @brief Sets the reservation price.
 *
 * Assigns the given price value to the Reservation.
 *
 * @param reservation Pointer to the Reservation.
 * @param price Reservation price.
 */
void set_reservation_price(Reservation* reservation, float price);

/**
 * @brief Sets the nationality used for query 6.
 *
 * Duplicates the nationality string and replaces any previously
 *          stored value, freeing old memory if necessary.
 *
 * @param reservation Pointer to the Reservation.
 * @param nationality Nationality string.
 */
void set_q6_reservation_nationality(Reservation* reservation, const char* nationality);

/**
 * @brief Frees all memory associated with a Reservation.
 *
 * Releases dynamically allocated memory within the Reservation
 *          structure and frees the structure itself.
 *
 * @param reservation Pointer to the Reservation to be destroyed.
 */
void destroy_reservation(Reservation* reservation);

/**
 * @brief Converts a string to a boolean value.
 *
 * Interprets the strings "true" and "false" and converts them
 *          to integer boolean values.
 *
 * @param str Input string.
 * @return 1 if "true", 0 if "false", or -1 if invalid.
 */
int string_to_bool(char* str);

#endif
