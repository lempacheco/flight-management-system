#ifndef RESERVAS_H
#define RESERVAS_H

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "flight.h"

typedef struct reservation Reservation;

Reservation* initialize_reservation();
Reservation* create_reservation(char**);

char* get_reservation_id(Reservation*);
char* get_reservation_flight_id1(Reservation*);
char* get_reservation_flight_id2(Reservation*);
char* get_reservation_document_number(Reservation*);
float get_reservation_price(Reservation*);
const char* get_q6_reservation_nationality(Reservation*);
void set_reservation_id(Reservation*, char[]);
void set_reservation_flight_id1(Reservation*, char[]);
void set_reservation_flight_id2(Reservation*, char[]);
void set_reservation_document_number(Reservation*, char[]);
void set_reservation_price(Reservation*, float);
void set_q6_reservation_nationality(Reservation*, const char*);

void destroy_reservation(Reservation*);

char** string_to_reservation_flight_ids(char*);
int string_to_bool(char* str);

#endif
