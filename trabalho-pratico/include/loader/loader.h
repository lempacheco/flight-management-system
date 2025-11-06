#ifndef LOADER_H
#define LOADER_H

#include <glib.h>
#include <stdio.h>
#include "airport_loader.h"
#include "passenger_loader.h"
#include "aircraft_loader.h"
#include "reservation_loader.h"
#include "flight_loader.h"
#include "../parser/parser.h"

typedef struct hashTables HashTables;

#define MAX_LINE_SIZE 16384
#define MAX_TOKENS_AIRPORTS 8
#define MAX_TOKENS_AIRCRAFTS 6
#define MAX_TOKENS_PASSENGERS 10
#define MAX_TOKENS_RESERVATIONS 8
#define MAX_TOKENS_FLIGHTS 12

#define RESULTS_FOLDER_PATH "resultados/"

typedef enum model{
    AIRPORT,
    PASSENGER,
    AIRCRAFT,
    RESERVATION,
    FLIGHT
}Model;

char* create_filename(const char* data_folder, const char* name);
HashTables* create_hash_tables();

GHashTable* get_passenger_ht(HashTables* hts);

void destroy_hash_tables(HashTables* hts);
void load_model(const char*, const char*, GHashTable*, Model);
void loader(HashTables*, const char*);
GHashTable* get_flight_ht(HashTables*);
GHashTable* get_airport_ht(HashTables*);
GHashTable* get_passenger_ht(HashTables*);
GHashTable* get_aircraft_ht(HashTables*);
GHashTable* get_reservation_ht(HashTables*);
void set_flight_ht(HashTables*, GHashTable*);
void set_aircraft_ht(HashTables*, GHashTable*);
void set_passenger_ht(HashTables*, GHashTable*);
void set_aircraft_ht(HashTables*, GHashTable*);
void set_reservation_ht(HashTables*, GHashTable*);

#endif
