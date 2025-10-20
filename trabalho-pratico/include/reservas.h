#ifndef RESERVAS_H
#define RESERVAS_H


typedef struct reservas Reservas;

char* getReservationId(Reservas);
char* getFlightIds(Reservas);
char* getDocumentNumber(Reservas);
char* getSeat(Reservas);
int getPrice(Reservas);
int getExtraLuggage(Reservas);
char* getQrCode(Reservas);

#endif