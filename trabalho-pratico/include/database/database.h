#ifndef DATABASE_H
#define DATABASE_H

#include <glib.h>
#include <stdio.h>
#include "aircraft_manager.h"
#include "airport_manager.h"
#include "flight_manager.h"
#include "passenger_manager.h"
#include "reservation_manager.h"

/**
 * @brief Structure representing the system database.
 *
 * The Database structure aggregates all managers responsible for handling
 * airports, passengers, aircrafts, reservations, and flights.
 */
typedef struct database {
    AirportManager* airport_manager;        
    PassengerManager* passenger_manager;     
    AircraftManager* aircraft_manager;       
    ReservationManager* reservation_manager; 
    FlightManager* flight_manager;            
} Database;

/**
 * @brief Creates and initializes a new database.
 *
 * Allocates memory for the database structure and initializes all internal
 * managers (airports, passengers, aircrafts, reservations, and flights).
 *
 * @return Pointer to the newly created Database.
 */
Database* create_database();

/**
 * @brief Returns the flight manager.
 *
 * This function provides access to the manager responsible
 * for handling flight entities.
 * 
 * @param database Pointer to the Database.
 * @return Pointer to the FlightManager.
 */
FlightManager* get_flight_manager(Database* database);

/**
 * @brief Returns the airport manager.
 *
 * This function provides access to the manager responsible for handling
 * airport entities.
 * 
 * @param database Pointer to the Database.
 * @return Pointer to the AirportManager.
 */
AirportManager* get_airport_manager(Database* database);

/**
 * @brief Returns the passenger manager.
 *
 * This function provides access to the manager responsible for handling
 * passenger entities.
 * 
 * @param database Pointer to the Database.
 * @return Pointer to the PassengerManager.
 */
PassengerManager* get_passenger_manager(Database* database);

/**
 * @brief Returns the aircraft manager.
 *
 * This function provides access to the manager responsible for handling
 * aircraft entities.
 * 
 * @param database Pointer to the Database.
 * @return Pointer to the AircraftManager.
 */
AircraftManager* get_aircraft_manager(Database* database);

/**
 * @brief Returns the reservation manager.
 * 
 * This function provides access to the manager responsible for handling
 * reservation entities.
 *
 * @param database Pointer to the Database.
 * @return Pointer to the ReservationManager.
 */
ReservationManager* get_reservation_manager(Database* database);

/**
 * @brief Replaces the flight manager.
 *
 * Destroys the current flight manager and assigns a new one.
 *
 * @param database Pointer to the Database.
 * @param new_value Pointer to the new FlightManager.
 */
void set_flight_manager(Database* database, FlightManager* new_value);

/**
 * @brief Replaces the airport manager.
 *
 * Destroys the current airport manager and assigns a new one.
 *
 * @param database Pointer to the Database.
 * @param new_value Pointer to the new AirportManager.
 */
void set_airport_manager(Database* database, AirportManager* new_value);

/**
 * @brief Replaces the passenger manager.
 *
 * Destroys the current passenger manager and assigns a new one.
 *
 * @param database Pointer to the Database.
 * @param new_value Pointer to the new PassengerManager.
 */
void set_passenger_manager(Database* database, PassengerManager* new_value);

/**
 * @brief Replaces the aircraft manager.
 *
 * Destroys the current aircraft manager and assigns a new one.
 *
 * @param database Pointer to the Database.
 * @param new_value Pointer to the new AircraftManager.
 */
void set_aircraft_manager(Database* database, AircraftManager* new_value);

/**
 * @brief Replaces the reservation manager.
 *
 * Destroys the current reservation manager and assigns a new one.
 *
 * @param database Pointer to the Database.
 * @param new_value Pointer to the new ReservationManager.
 */
void set_reservation_manager(Database* database, ReservationManager* new_value);

/**
 * @brief Destroys the database and frees all associated memory.
 *
 * This function destroys all the managers and frees the database
 * structure.
 *
 * @param database Pointer to a Database.
 */
void destroy_database(Database* database);

typedef struct database Database;

Database* create_database();

AircraftManager* get_aircraft_manager(Database*);
FlightManager* get_flight_manager(Database*);
AirportManager* get_airport_manager(Database*);
PassengerManager* get_passenger_manager(Database*);
ReservationManager* get_reservation_manager(Database*);
void set_flight_manager(Database*, FlightManager*);
void set_aircraft_manager(Database*, AircraftManager*);
void set_passenger_manager(Database*, PassengerManager*);
void set_aircraft_manager(Database*, AircraftManager*);
void set_reservation_manager(Database*, ReservationManager*);

void destroy_database(Database* database);

#endif
