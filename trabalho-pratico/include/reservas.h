#ifndef RESERVAS_H
#define RESERVAS_H

#include <string.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct reservation Reservation;

Reservation* newReservation(char* reservationId, char** FlightIds, char* documentNum, char* seat, int price, int lug, char* qr);

char* getReservationId(Reservation* reservation);
char** getFlightIds(Reservation* reservation);
char* getDocumentNumber(Reservation* reservation);
char* getSeat(Reservation* reservation);
int getPrice(Reservation* reservation);
int getExtraLuggage(Reservation* reservation);
char* getQrCode(Reservation* reservation);

void setReservationId(Reservation* reservation, char* reservationId);
void setFlightIds(Reservation* reservation, char** flightIds);
void setDocumentNumber(Reservation* reservation, char* documentNumber);
void setSeat(Reservation* reservation, char* seat);
void setPrice(Reservation* reservation, int price);
void setExtraLuggage(Reservation* reservation, int extraLuggage);
void setQrCode(Reservation* reservation, char* qrCode);

void destroyResevation(Reservation* reservation);

#endif
