#ifndef AIRCRAFTLOADER_H
#define AIRCRAFTLOADER_H

#include <glib.h>
#include <string.h>
#include <stdio.h>

#include "../models/aeronaves.h"
#include "../validations/validacoes.h"
#include "../validations/datetime_validation.h"
#include "../validations/validacoes.h"

GHashTable* aircraft_ht_new();
void add_aircraft(GHashTable*, Aircraft*);
int validate_aircraft(char **, int);
void construct_aircraft(char **, GHashTable*, FILE*, int);

#endif