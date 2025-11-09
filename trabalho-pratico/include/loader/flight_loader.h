#ifndef FLIGHTLOADER_H
#define FLIGHTLOADER_H

#include <glib.h>
#include "../models/voos.h"
#include "../validations/utils_validation.h"
#include "../validations/flight_validation.h"

GHashTable* flight_ht_new();
void add_flight(GHashTable*, Flight*);
int validate_flight(char **, int);
void construct_flight(char **, GHashTable*, FILE*, int);

#endif
