#ifndef AIRCRAFT_H
#define AIRCRAFT_H

#include "datetime.h"
#include "../../include/validations/aircraft_validation.h"

/**
 * @brief Structure representing an aircraft.
 *
 * This structure stores all relevant information about an aircraft,
 *          including its unique identifier, manufacturer, model, and an
 *          auxiliary counter used in query 2 to count the number of flights
 *          associated with the aircraft.
 */
typedef struct aircraft {
    const char* identifier;      /**< Unique aircraft identifier */
    int q2_flight_count;         /**< Number of flights used in query 2 */
    const char* manufacturer;    /**< Aircraft manufacturer name */
    const char* model;           /**< Aircraft model name */
} Aircraft;

/**
 * @brief Allocates and initializes an empty Aircraft structure.
 *
 * Dynamically allocates memory for an Aircraft structure and
 *          initializes all string fields to NULL. The flight counter is
 *          not set here and must be done separately.
 *
 * @return Pointer to the newly allocated Aircraft structure, or NULL
 *         if memory allocation fails.
 */
Aircraft* initialize_aircraft(void);

/**
 * @brief Creates and initializes an Aircraft using parsed attributes.
 *
 * Allocates a new Aircraft structure and fills its fields using
 *          the provided attributes array. The flight counter is initialized to zero.
 *
 * @param attributes Array of strings containing the aircraft attributes.
 * @return Pointer to the created Aircraft structure, or NULL if allocation fails.
 */
Aircraft* create_aircraft(char** attributes);

/**
 * @brief Retrieves the aircraft identifier.
 *
 * Returns the unique identifier associated with the aircraft.
 *
 * @param aircraft Pointer to the Aircraft structure.
 * @return Aircraft identifier string.
 */
const char* get_aircraft_identifier(Aircraft* aircraft);

/**
 * @brief Retrieves the aircraft manufacturer.
 *
 * Returns the manufacturer name of the aircraft.
 *
 * @param aircraft Pointer to the Aircraft structure.
 * @return Aircraft manufacturer string.
 */
const char* get_aircraft_manufacturer(Aircraft* aircraft);

/**
 * @brief Retrieves the aircraft model.
 *
 * Returns the model name of the aircraft.
 *
 * @param aircraft Pointer to the Aircraft structure.
 * @return Aircraft model string.
 */
const char* get_aircraft_model(Aircraft* aircraft);

/**
 * @brief Retrieves the number of flights associated with the aircraft.
 *
 * Returns the flight counter used for query 2 statistics.
 *
 * @param aircraft Pointer to the Aircraft structure.
 * @return Number of flights associated with the aircraft.
 */
int get_aircraft_q2_flight_count(Aircraft* aircraft);

/**
 * @brief Sets the aircraft identifier.
 *
 * Frees any previously stored identifier and stores a duplicate of the provided identifier string.
 *
 * @param aircraft Pointer to the Aircraft structure.
 * @param identifier New identifier string.
 */
void set_aircraft_identifier(Aircraft* aircraft, const char* identifier);

/**
 * @brief Sets the aircraft manufacturer.
 *
 * Frees any previously stored manufacturer string and stores a duplicate of the provided value.
 *
 * @param aircraft Pointer to the Aircraft structure.
 * @param manufacterer Manufacturer name.
 */
void set_aircraft_manufacturer(Aircraft* aircraft, const char* manufacterer);

/**
 * @brief Sets the aircraft model.
 *
 * Frees any previously stored model string and stores a duplicate of the provided value.
 *
 * @param aircraft Pointer to the Aircraft structure.
 * @param model Model name.
 */
void set_aircraft_model(Aircraft* aircraft, const char* model);

/**
 * @brief Sets the flight counter for query 2.
 *
 * Updates the internal flight counter used to compute statistics for query 2.
 *
 * @param aircraft Pointer to the Aircraft structure.
 * @param q2_flight_count New flight count value.
 */
void set_aircraft_q2_flight_count(Aircraft* aircraft, int q2_flight_count);

/**
 * @brief Increments the aircraft flight counter by one.
 *
 * Used to increment the flights associated with said aircraft for q2 runtime optimization.
 *
 * @param aircraft Pointer to the Aircraft structure.
 */
void inc_q2_flight_count(Aircraft* aircraft);

/**
 * @brief Frees all memory associated with an Aircraft.
 *
 * Releases all dynamically allocated strings and frees the
 *          Aircraft structure itself.
 *
 * @param aircraft Pointer to the Aircraft structure to destroy.
 */
void destroy_aircraft(Aircraft* aircraft);

typedef struct aircraft Aircraft;

Aircraft* initialize_aircraft();
Aircraft* create_aircraft(char** attributes);


/* GETTERS */
const char* get_aircraft_identifier(Aircraft*);
const char* get_aircraft_manufacturer(Aircraft*);
const char* get_aircraft_model(Aircraft*);
int get_aircraft_q2_flight_count(Aircraft*);

/* SETTERS */
void set_aircraft_identifier(Aircraft*, const char*);
void set_aircraft_manufacturer(Aircraft*, const char*);
void set_aircraft_model(Aircraft*, const char*);
void set_aircraft_q2_flight_count(Aircraft*, int);

void inc_q2_flight_count(Aircraft*);

/* DESTROY */
void destroy_aircraft(Aircraft*);

#endif
