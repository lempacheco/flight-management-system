#ifndef RESERVAS_H
#define RESERVAS_H

#include <string.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct reservation Reservation;

char* getReservationId(Reservation* reservation);
const char** getFlightIds(Reservation* reservation);
const char* getDocumentNumber(Reservation* reservation);
const char** getSeat(Reservation* reservation);
const int getPrice(Reservation* reservation);
const int getExtraLuggage(Reservation* reservation);
const char* getQrCode(Reservation* reservation);

void setReservationId(Reservation* reservation, char* reservationId);


#endif
