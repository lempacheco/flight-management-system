#include "../include/passageiros.h"

typedef struct reservation{
    char* reservationId;
    char flightIds[2][7];
    int documentNumber[9];
    char* seat[3];
    int price;
    int extraLuggage;
    char* qrCode;
}Reservation;

