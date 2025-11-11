#ifndef MANAGER_H
#define MANAGER_H

#include <glib.h>
#include <stdio.h>
#include "aircraft_manager.h"
#include "airport_manager.h"
#include "flight_manager.h"
#include "passenger_manager.h"
#include "reservation_manager.h"

typedef struct hashTables HashTables;

HashTables* create_hash_tables(void);

GHashTable* get_flight_ht(HashTables*);
GHashTable* get_airport_ht(HashTables*);
Airport* get_airport_by_id(GHashTable* airport_ht, char* code);
GHashTable* get_passenger_ht(HashTables*);
GHashTable* get_aircraft_ht(HashTables*);
GHashTable* get_reservation_ht(HashTables*);
void set_flight_ht(HashTables*, GHashTable*);
void set_aircraft_ht(HashTables*, GHashTable*);
void set_passenger_ht(HashTables*, GHashTable*);
void set_aircraft_ht(HashTables*, GHashTable*);
void set_reservation_ht(HashTables*, GHashTable*);

void destroy_hash_tables(HashTables* hts);

#endif