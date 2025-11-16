#ifndef FLIGHT_LOADER_H
#define FLIGHT_LOADER_H

#include <glib.h>
#include "../managers/flight_manager.h"
#include "../models/voos.h"
#include "../validations/utils_validation.h"
#include "../validations/flight_validation.h"

void construct_flight(char **, GHashTable*, FILE*, int, GHashTable*);

#endif
