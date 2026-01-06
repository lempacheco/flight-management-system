#ifndef FLIGHT_VALIDATION_H
#define FLIGHT_VALIDATION_H

#include <glib.h>
#include "../validations/utils_validation.h"
#include "../validations/datetime_validation.h"
#include "../validations/aircraft_validation.h"
#include "../validations/airport_validation.h"
#include "../validations/utils_validation.h"
#include "../database/aircraft_manager.h"

int validate_flight(char**, int, AircraftManager*, int*);
int validate_flight_syntactic(char **, int, int*);
int validate_flight_id(char*);
int validate_flight_datetime_value(char [],char*, int, int*);
int validate_flight_gate(char*);
int validate_flight_status(char*);
int validate_flight_logic(char** attributes, AircraftManager* aircraft_manager);

#endif
