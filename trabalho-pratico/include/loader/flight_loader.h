#ifndef FLIGHT_LOADER_H
#define FLIGHT_LOADER_H

#include <glib.h>
#include "../database/flight_manager.h"
#include "../database/aircraft_manager.h"
#include "../models/flight.h"
#include "../validations/utils_validation.h"
#include "../validations/flight_validation.h"

void construct_flight(char **, FlightManager*, FILE*, int, AircraftManager*);

#endif
