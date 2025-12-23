#ifndef RESERVATION_VALIDATION_H
#define RESERVATION_VALIDATION_H

#include <ctype.h>
#include "../database/flight_manager.h"
#include "../database/passenger_manager.h"
#include "../validations/flight_validation.h"
#include "../validations/datetime_validation.h"
#include "../validations/passenger_validation.h"
#include "../validations/utils_validation.h"
#include <glib.h>

int validate_reservation_id(char* reservation_id);
int validate_reservation_flight_ids(char* flight_ids);
int validate_reservation_seat(char* seat);
int validate_reservation_extra_luggage(char* extra_luggage);
int validate_reservation_priority_boarding(char* priority_boarding);
int validate_reservation_valid_flights(char* attributes, FlightManager*);
int validate_reservation_valid_passengers(char* document_number, PassengerManager*);
int validate_reservation(char **attributes, int size_attributes, PassengerManager*, FlightManager*);
char** string_to_reservation_flight_ids(char* s);

#endif
