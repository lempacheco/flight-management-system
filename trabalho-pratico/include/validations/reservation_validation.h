#ifndef RESERVATION_VALIDATION_H
#define RESERVATION_VALIDATION_H

#include <ctype.h>
#include "../models/reservas.h"
#include "../validations/datetime_validation.h"
#include "../validations/flight_validation.h"

int validate_reservation_id(char* reservation_id);
int validate_reservation_flight_ids(char* flight_ids);
int validate_reservation_seat(char* seat);
int validate_reservation_extra_luggage(char* extra_luggage);
int validate_reservation_priority_boarding(char* priority_boarding);

#endif
