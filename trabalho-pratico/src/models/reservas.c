#include "../../include/passageiros.h"

typedef struct reservation{
    char* reservationId;
    char* flightIds[7];
    int documentNumber[9];
    char* seat[3];
    int price;
    int extraLuggage;
    char* qrCode;
}Reservation;

char* getReservationId(Reservation reservation){
    return reservation.reservationId;
}

char** getFlightIds(Reservation* reservation){
    return reservation->flightIds;
}

int* getDocumentNumber(Reservation* reservation){
    return reservation->documentNumber;
}

char** getSeat(Reservation* reservation){
    return reservation->seat;
}

int getPrice(Reservation reservation){
    return reservation.price;
}

int getExtraLuggage(Reservation reservation){
    return reservation.extraLuggage;
}

char* getQrCode(Reservation reservation){
    return reservation.qrCode;
}
