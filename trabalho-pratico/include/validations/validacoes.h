#ifndef VALIDACOES_H
#define VALIDACOES_H

#include "../models/reservas.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include "../../include/models/reservas.h"

int validate_code (char code[]);
int validate_icao (char icao[]);
int validate_email (char* email);
int validate_latitude_longitude (const char* value);
int validate_reservation(Reservation* reservation);
int validate_reservation_id(char* reservation_id);
int validate_flight_ids(char** flight_ids);
int validate_document_number(char* document_number);
int validate_seat(char* seat);
int validate_extra_luggage(int extra_luggage);
int validate_priority_boarding(int priority_boarding);

#endif