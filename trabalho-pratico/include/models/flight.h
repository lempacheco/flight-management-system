#ifndef FLIGHTS_H
#define FLIGHTS_H

/**
 * @enum FlightStatus
 * @brief Enumeration of supported flight status.
 */
typedef enum flightStatus{
    ON_TIME,
    DELAYED,
    CANCELLED
}FlightStatus;

/**
 * @struct flight
 * @brief Represents a flight in the system.
 *
 * @details This structure stores all data related to a flight, including
 *          its identification code, origin and destination airports,
 *          scheduled and actual departure datetimes, the aircraft used,
 *          the operating airline, and the current flight status.
 */
typedef struct flight Flight;
/**
 * @brief Allocates and initializes a Flight structure.
 *
 * Allocates memory for a new Flight structure and initializes
 *          all its fields to default values.
 *
 * @return Pointer to the newly initialized Flight, or NULL if memory
 *         allocation fails.
 */
Flight* initialize_flight(void);

/**
 * @brief Creates and initializes a Flight from dataset attributes.
 *
 * This function receives an array of strings representing a
 *          dataset line and initializes a Flight structure accordingly.
 *
 * @param attributes Array of strings containing flight attributes in the
 *                   order defined by the dataset.
 * @return Pointer to the newly created Flight.
 */
Flight* create_flight(char **);

/**
 * @brief Sets the flight identifier.
 *
 * Copies the provided identifier string into the flight structure,
 *          ensuring it does not exceed the maximum allowed size.
 *
 * @param flight Pointer to the Flight.
 * @param id Flight identifier string.
 */
void set_flight_id(Flight*, char[]);

/**
 * @brief Sets the scheduled departure datetime.
 *
 * Copies the scheduled departure datetime string into the flight
 *          structure using a fixed-size buffer.
 *
 * @param flight Pointer to the Flight.
 * @param departure Scheduled departure datetime string.
 */
void set_flight_departure(Flight*, char[]);

/**
 * @brief Sets the actual departure datetime.
 *
 * Stores the actual departure datetime of the flight. For cancelled
 *          flights, this value is typically an empty string.
 *
 * @param flight Pointer to the Flight.
 * @param actual_departure Actual departure datetime string.
 */
void set_flight_actual_departure(Flight*, char[]);

/**
 * @brief Sets the flight status.
 *
 * Updates the flight status to indicate whether the flight is
 *          on time, delayed, or cancelled.
 *
 * @param flight Pointer to the Flight.
 * @param status New flight status.
 */
void set_flight_status(Flight*, FlightStatus);

/**
 * @brief Sets the origin airport code.
 *
 * Copies the IATA airport code of the origin airport into the
 *          flight structure.
 *
 * @param flight Pointer to the Flight.
 * @param origin IATA airport code.
 */
void set_flight_origin(Flight*, char[]);

/**
 * @brief Sets the destination airport code.
 *
 * Copies the IATA airport code of the destination airport into
 *          the flight structure.
 *
 * @param flight Pointer to the Flight.
 * @param destination IATA airport code.
 */
void set_flight_destination(Flight*, char[]);

/**
 * @brief Sets the aircraft identifier.
 *
 * Copies the identifier of the aircraft assigned to the flight
 *          into the flight structure.
 *
 * @param flight Pointer to the Flight.
 * @param aircraft Aircraft identifier.
 */
void set_flight_aircraft(Flight*, char[]);

/**
 * @brief Sets the airline operating the flight.
 *
 * Duplicates the airline string and replaces any previously
 *          stored airline value, freeing the old memory if necessary.
 *
 * @param flight Pointer to the Flight.
 * @param airline Airline code.
 */
void set_flight_airline(Flight*, const char*);

/**
 * @brief Retrieves the flight identifier.
 *
 * Returns the unique identifier associated with the flight.
 *
 * @param flight Pointer to the Flight.
 * @return Flight identifier string.
 */
char* get_flight_id(Flight*);

/**
 * @brief Retrieves the scheduled departure datetime.
 *
 * Returns the scheduled departure datetime of the flight.
 *
 * @param flight Pointer to the Flight.
 * @return Scheduled departure datetime string.
 */
char* get_flight_departure(Flight*);

/**
 * @brief Retrieves the actual departure datetime.
 *
 * Returns the actual departure datetime of the flight. For
 *          cancelled flights, this can be an empty string.
 *
 * @param flight Pointer to the Flight.
 * @return Actual departure datetime string.
 */
char* get_flight_actual_departure(Flight*);

/**
 * @brief Retrieves the flight status.
 *
 * Returns the current status of the flight.
 *
 * @param flight Pointer to the Flight.
 * @return Flight status.
 */
FlightStatus get_flight_status(Flight*);

/**
 * @brief Retrieves the origin airport code.
 *
 * Returns the IATA code of the origin airport.
 *
 * @param flight Pointer to the Flight.
 * @return Origin airport code.
 */
char* get_flight_origin(Flight*);

/**
 * @brief Retrieves the destination airport code.
 *
 * Returns the IATA code of the destination airport.
 *
 * @param flight Pointer to the Flight.
 * @return Destination airport code.
 */
char* get_flight_destination(Flight*);

/**
 * @brief Retrieves the aircraft identifier.
 *
 * Returns the identifier of the aircraft assigned to the flight.
 *
 * @param flight Pointer to the Flight.
 * @return Aircraft identifier.
 */
const char* get_flight_aircraft(Flight*);

/**
 * @brief Retrieves the airline code.
 *
 * Returns the code of the airline operating the flight.
 *
 * @param flight Pointer to the Flight.
 * @return Airline code.
 */
const char* get_flight_airline(Flight*);

/**
 * @brief Frees all memory associated with a Flight.
 *
 * Releases all dynamically allocated fields inside the Flight
 *          structure and frees the Flight itself to avoid memory leaks.
 *
 * @param flight Pointer to the Flight to be destroyed.
 */
void destroy_flight(Flight*);

#endif
