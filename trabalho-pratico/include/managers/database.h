#ifndef MANAGER_H
#define MANAGER_H

#include <glib.h>
#include <stdio.h>
#include "aircraft_manager.h"
#include "airport_manager.h"
#include "flight_manager.h"
#include "passenger_manager.h"
#include "reservation_manager.h"

typedef struct database Database;

Database* create_database(void);

const FlightManager* get_flight_manager(FlightManager*);
const AirportManager* get_airport_manager(AirportManager*);
const Airport* get_airport_by_id(AirportManager* airport_ht, char* code);
const PassengerManager* get_passenger_manager(PassengerManager*);
const AircraftManager* get_aircraft_ht(AircraftManager*);
const ReservationManager* get_reservation_manager(ReservationManager*);
void set_flight_manager(Database*, FlightManager*);
void set_aircraft_manager(Database*, AircraftManager*);
void set_passenger_manager(Database*, PassengerManager*);
void set_aircraft_manager(Database*, AircraftManager*);
void set_reservation_manager(Database*, ReservationManager*);

void destroy_database(Database* database);

#endif