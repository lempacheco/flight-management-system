#ifndef RESERVATION_VALIDATION_H
#define RESERVATION_VALIDATION_H

#include <ctype.h>
#include "../models/reservas.h"
#include "../validations/datetime_validation.h"

int validate_reservation_id(char* reservation_id);
int validate_flight_ids(char** flight_ids);
int validate_seat(char* seat);
int validate_extra_luggage(int extra_luggage);
int validate_priority_boarding(int priority_boarding);

#endif
