#include "../../include/managers/manager.h"

typedef struct hashTables {
	GHashTable* airport_ht;
	GHashTable* passenger_ht;
	GHashTable* aircraft_ht;
	GHashTable* reservation_ht;
	GHashTable* flight_ht;
} HashTables;

HashTables* create_hash_tables(void){
    HashTables* hts = malloc(sizeof (struct hashTables));
    hts->airport_ht = airport_ht_new();   // <- inicializa aqui
	hts->passenger_ht = passenger_ht_new();
	hts->aircraft_ht = aircraft_ht_new();
	hts->reservation_ht = reservation_ht_new();
	hts->flight_ht = flight_ht_new();

    return hts;
}

/* GETTERS */

GHashTable* get_flight_ht(HashTables* hts){
    return hts->flight_ht;
}

GHashTable* get_airport_ht(HashTables* hts){
    return hts->airport_ht;
}

Airport* get_airport_by_id(GHashTable* airport_ht, char* code){
   return (Airport*)g_hash_table_lookup(airport_ht, code);
}

GHashTable* get_passenger_ht(HashTables* hts){
	return hts->passenger_ht;
}

GHashTable* get_aircraft_ht(HashTables* hts){
	return hts->aircraft_ht;
}

GHashTable* get_reservation_ht(HashTables* hts){
	return hts->reservation_ht;
}

/* SETTERS */

void set_flight_ht(HashTables* hts, GHashTable* new_value){
	g_hash_table_destroy(hts->flight_ht);
	hts->flight_ht=new_value;
}

void set_airport_ht(HashTables* hts, GHashTable* new_value){
	g_hash_table_destroy(hts->airport_ht);
	hts->airport_ht=new_value;
}

void set_passenger_ht(HashTables* hts, GHashTable* new_value){
	g_hash_table_destroy(hts->passenger_ht);
	hts->passenger_ht=new_value;
}

void set_aircraft_ht(HashTables* hts, GHashTable* new_value){
	g_hash_table_destroy(hts->aircraft_ht);
	hts->aircraft_ht=new_value;
}

void set_reservation_ht(HashTables* hts, GHashTable* new_value){
	g_hash_table_destroy(hts->reservation_ht);
	hts->reservation_ht=new_value;
}

void destroy_hash_tables(HashTables* hts){
	g_hash_table_destroy(hts->airport_ht);
	g_hash_table_destroy(hts->passenger_ht);
	g_hash_table_destroy(hts->aircraft_ht);
	g_hash_table_destroy(hts->reservation_ht);
	g_hash_table_destroy(hts->flight_ht);

	free(hts);
}