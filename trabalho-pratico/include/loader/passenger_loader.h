#ifndef PASSENGER_LOADER_H
#define PASSENGER_LOADER_H

#include <glib.h>
#include <string.h>
#include "../managers/passenger_manager.h"
#include "../models/passageiros.h"
#include "../validations/utils_validation.h"
#include "../validations/passenger_validation.h"
#include "../validations/datetime_validation.h"

void construct_passenger(char **, GHashTable*, FILE*, int);


#endif