#ifndef PASSENGERLOADER_H
#define PASSENGERLOADER_H

#include <glib.h>
#include <string.h>
#include "../models/passageiros.h"
#include "../validations/validacoes.h"
#include "../validations/datetime_validation.h"

GHashTable* passenger_ht_new();
void add_passenger(GHashTable* passenger_ht, Passenger* passenger);
int validate_passenger(char doc_number[], char* dob, Gender gender, char* email);
void construct_passenger(char **attributes, GHashTable* ht, FILE* errors_file, int len);


#endif