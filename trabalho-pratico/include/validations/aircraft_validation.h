#ifndef AIRCRAFT_VALIDATION_H
#define AIRCRAFT_VALIDATION_H

#include <string.h>
#include "../models/aeronaves.h"
#include "../validations/datetime_validation.h"
#include "../validations/utils_validation.h"

int validate_aircraft_id(char*);
int validate_aircraft(char **attributes, int size_attributes);

#endif
