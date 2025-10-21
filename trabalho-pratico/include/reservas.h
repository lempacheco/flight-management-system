#ifndef RESERVAS_H
#define RESERVAS_H


typedef struct reservation Reservation;

char* getReservationId(Reservation);
char** getFlightIds(Reservation*);
int* getDocumentNumber(Reservation*);
char** getSeat(Reservation*);
int getPrice(Reservation);
int getExtraLuggage(Reservation);
char* getQrCode(Reservation);

#endif
