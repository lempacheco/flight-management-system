#ifndef RESERVAS_H
#define RESERVAS_H

#include <string.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct reservation Reservation;

Reservation* init_reservation();
Reservation* create_reservation(char* reservation_id,
								char** flight_ids,
								char* document_num,
								char* seat,
								float price,
								int lug,
								int priority,
								char* qr
							   );

/* GETTERS */

char* get_reservation_id(Reservation* reservation);
char** get_reservation_flight_ids(Reservation* reservation);
char* get_reservation_document_number(Reservation* reservation);
char* get_reservation_seat(Reservation* reservation);
float get_reservation_price(Reservation* reservation);
int get_reservation_extra_luggage(Reservation* reservation);
char* get_reservation_qr_code(Reservation* reservation);

/* SETTERS */

void set_reservation_id(Reservation* reservation, char* reservation_id);
void set_reservation_flight_ids(Reservation* reservation, char** flight_ids);
void set_reservation_document_number(Reservation* reservation, char* document_number);
void set_reservation_seat(Reservation* reservation, char* seat);
void set_reservation_price(Reservation* reservation, float price);
void set_reservation_extra_luggage(Reservation* reservation, int extra_luggage);
void set_reservation_priority_boarding(Reservation* reservation, int priority_boarding);
void set_reservation_qr_code(Reservation* reservation, char* qrCode);

/* DESTROY */

void destroy_reservation(Reservation* reservation);

/* HELPERS */

char** string_to_flight_id(char* s);

#endif
