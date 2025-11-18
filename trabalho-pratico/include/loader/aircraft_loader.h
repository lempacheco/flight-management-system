#ifndef AIRCRAFT_LOADER_H
#define AIRCRAFT_LOADER_H

#include <glib.h>
#include <string.h>
#include <stdio.h>

#include "../models/aircraft.h"
#include "../database/aircraft_manager.h"
#include "../validations/aircraft_validation.h"
#include "../validations/utils_validation.h"
#include "../validations/datetime_validation.h"

void construct_aircraft(char **, AircraftManager*, FILE*, int);

#endif
