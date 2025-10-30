#ifndef PASSENGERLOADER_H
#define PASSENGERLOADER_H

#include <glib.h>
#include <string.h>
#include "../models/passageiros.h"

GHashTable* passenger_ht_new();
void add_passenger(GHashTable* passenger_ht, Passenger* passenger);
void construct_passenger(char **attributes, GHashTable* ht, FILE* errors_file, int len);


#endif