#include "../../include/managers/database.h"

typedef struct database {
	AirportManager* airport_manager;
	PassengerManager* passenger_manager;
	AircraftManager* aircraft_manager;
	ReservationManager* reservation_manager;
	FlightManager* flight_manager;
} Database;

Database* create_hash_tables(void){
    Database* database = malloc(sizeof (struct database));
    database->airport_manager = airport_manager_new();   // <- inicializa aqui
	database->passenger_manager = passenger_manager_new();
	database->aircraft_manager = aircraft_manager_new();
	database->reservation_manager = reservation_manager_new();
	database->flight_manager = flight_manager_new();

    return database;
}

/* GETTERS */

const FlightManager* get_flight_manager(Database* database){
    return database->flight_manager;
}

const AirportManager* get_airport_manager(Database* database){
    return database->airport_manager;
}


const Airport* get_airport_by_id(AirportManager* airport_manager, char* code){
   return (Airport*)g_hash_table_lookup(airport_manager->airport_by_code, code);
}

const PassengerManager* get_passenger_manager(Database* database){
	return database->passenger_manager;
}

const AircraftManager* get_aircraft_manager(Database* database){
	return database->aircraft_ht;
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