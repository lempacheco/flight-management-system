#ifndef AIRPORTLOADER_H
#define AIRPORTLOADER_H

#include "../validations/validacoes.h"
#include <glib.h>
#include <string.h>
#include "../models/aeroportos.h"

GHashTable* airport_ht_new();
int validate_airport(char code[], const char* latitude, const char* longitude, char icao[], AirportTypes type);
void add_airport(GHashTable*, Airport*);
void construct_airport(char **, GHashTable*, FILE*, int);

#endif
