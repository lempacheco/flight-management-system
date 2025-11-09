#ifndef PASSENGER_VALIDATION_H
#define PASSENGER_VALIDATION_H

#include "../models/passageiros.h"
#include "../validations/datetime_validation.h"

int validate_email (const char* email);
int validate_document_number(char* document_number);
int validate_gender (const char* gender);

#endif
