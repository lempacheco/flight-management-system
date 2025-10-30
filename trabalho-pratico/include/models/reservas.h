#ifndef RESERVAS_H
#define RESERVAS_H

#include <string.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct reservation Reservation;

/* Construtores */
Reservation* init_reservation(void);
Reservation* new_reservation(char* reservationId,
                             char** FlightIds,
                             char* documentNum,
                             char* seat,
                             int price,
                             int lug,
                             char* qr);

/* Getters */
char*  get_reservation_id(Reservation* reservation);
char** get_reservation_flight_ids(Reservation* reservation);
char*  get_reservation_document_number(Reservation* reservation);
char*  get_reservation_seat(Reservation* reservation);
int    get_reservation_price(Reservation* reservation);
int    get_reservation_extra_luggage(Reservation* reservation);
char*  get_reservation_qr_code(Reservation* reservation);

/* Setters */
void set_reservation_id(Reservation* reservation, char* reservationId);
void set_reservation_flight_ids(Reservation* reservation, char** flightIds);
void set_reservation_document_number(Reservation* reservation, char* documentNumber);
void set_reservation_seat(Reservation* reservation, char* seat);
void set_reservation_price(Reservation* reservation, int price);
void set_reservation_extra_luggage(Reservation* reservation, int extraLuggage);
void set_reservation_qr_code(Reservation* reservation, char* qrCode);

/* Destrutor */
void destroy_resevation(Reservation* reservation);

#endif
