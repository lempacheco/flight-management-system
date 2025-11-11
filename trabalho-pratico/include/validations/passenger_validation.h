#ifndef PASSENGER_VALIDATION_H
#define PASSENGER_VALIDATION_H

#include "../models/passageiros.h"
#include "../validations/datetime_validation.h"
#include "../validations/utils_validation.h"
#include <ctype.h>

int validate_passenger_email (const char* email);
int validate_passenger_document_number(char* document_number);
int validate_passenger_gender (const char* gender);
int validate_passenger(char **attributes, int size_attributes);

#endif
