#ifndef AIRPORT_VALIDATION_H
#define AIRPORT_VALIDATION_H

#include "../models/aeroportos.h"
#include "../validations/datetime_validation.h"
#include "../validations/utils_validation.h"

int validate_airport_code (char code[]);
int validate_icao (char icao[]);
int validate_latitude_longitude (const char* value);
int validate_airport_type (const char* type);
int validate_airport(char **attributes, int size_attributes);

#endif
