#ifndef FLIGHTVALIDATION_H
#define FLIGHTVALIDATION_H

#include "../models/voos.h"
#include "../validations/validacoes.h"
#include "../validations/datetime_validation.h"
#include "../validations/aircraft_validation.h"

int validate_flight_syntactic(char **, int);
int validate_flight_id(char*);
int validate_flight_datetime_value(char*,char*, int);
int validate_flight_gate(char*);
int validate_flight_status(char*);
int validate_flight_logic(Flight*);

#endif
