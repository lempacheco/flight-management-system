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
#include "../database/database.h"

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

char* create_filename(const char*, const char*);
<<<<<<< HEAD
int load_model(const char*, const char*, HashTables*, Model);
void loader(HashTables*, const char*);
=======
void load_model(const char*, const char*, Database*, Model);
void loader(Database*, const char*);
>>>>>>> main

#endif
