#ifndef DATABASE_H
#define DATABASE_H

#include <glib.h>
#include <stdio.h>
#include "aircraft_manager.h"
#include "airport_manager.h"
#include "flight_manager.h"
#include "passenger_manager.h"
#include "reservation_manager.h"

typedef struct database Database;

Database* create_database(void);

const FlightManager* get_flight_manager(Database*);
const AirportManager* get_airport_manager(Database*);
const PassengerManager* get_passenger_manager(Database*);
const AircraftManager* get_aircraft_ht(Database*);
const ReservationManager* get_reservation_manager(Database*);
void set_flight_manager(Database*, FlightManager*);
void set_aircraft_manager(Database*, AircraftManager*);
void set_passenger_manager(Database*, PassengerManager*);
void set_aircraft_manager(Database*, AircraftManager*);
void set_reservation_manager(Database*, ReservationManager*);

void destroy_database(Database* database);

#endif