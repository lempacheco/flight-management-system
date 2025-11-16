#include "../../include/database/database.h"

typedef struct database {
	AirportManager* airport_manager;
	PassengerManager* passenger_manager;
	AircraftManager* aircraft_manager;
	ReservationManager* reservation_manager;
	FlightManager* flight_manager;
} Database;

Database* create_database(void){
    Database* database = malloc(sizeof (struct database));
    database->airport_manager = create_airport_manager();   // <- inicializa aqui
	database->passenger_manager = create_passenger_manager();
	database->aircraft_manager = create_aircraft_manager();
	database->reservation_manager = create_reservation_manager();
	database->flight_manager = create_flight_manager();

    return database;
}

/* GETTERS */

const FlightManager* get_flight_manager(Database* database){
    return database->flight_manager;
}

const AirportManager* get_airport_manager(Database* database){
    return database->airport_manager;
}

const PassengerManager* get_passenger_manager(Database* database){
	return database->passenger_manager;
}

const AircraftManager* get_aircraft_manager(Database* database){
	return database->aircraft_manager;
}

const ReservationManager* get_reservation_manager(Database* database){
	return database->reservation_manager;
}

/* SETTERS */

void set_flight_manager(Database* database, FlightManager* new_value){
	destroy_flight_manager(database->flight_manager);
	database->flight_manager=new_value;
}

void set_airport_manager(Database* database, AirportManager* new_value){
	destroy_airport_manager(database->airport_manager);
	database->airport_manager=new_value;
}

void set_passenger_manager(Database* database, PassengerManager* new_value){
	destroy_passenger_manager(database->passenger_manager);
	database->passenger_manager=new_value;
}

void set_aircraft_manager(Database* database, AircraftManager* new_value){
	destroy_aircraft_manager(database->aircraft_manager);
	database->aircraft_manager=new_value;
}

void set_reservation_manager(Database* database, ReservationManager* new_value){
	destroy_reservation_manager(database->reservation_manager);
	database->reservation_manager=new_value;
}

void destroy_database(Database* database){
	destroy_airport_manager(database->airport_manager);
	destroy_passenger_manager(database->passenger_manager);
	destroy_aircraft_manager(database->aircraft_manager);
	destroy_reservation_manager(database->reservation_manager);
	destroy_flight_manager(database->flight_manager);

	free(database);
}