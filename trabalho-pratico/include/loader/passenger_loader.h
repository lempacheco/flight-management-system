#ifndef PASSENGERLOADER_H
#define PASSENGERLOADER_H

#include <glib.h>
#include <string.h>
#include "../models/passageiros.h"
#include "../validations/utils_validation.h"
#include "../validations/passenger_validation.h"
#include "../validations/datetime_validation.h"

GHashTable* passenger_ht_new();
void add_passenger(GHashTable*, Passenger*);
int validate_passenger(char**, int);
void construct_passenger(char **, GHashTable*, FILE*, int);


#endif