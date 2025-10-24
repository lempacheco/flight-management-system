#include "../include/reservas.h"

typedef struct reservation{
    char reservationId[11]; // 'R' followed by 9 digits
    char* flightIds[8]; //max of 2 flight ids
    char documentNumber[10]; // 9 digits
    char* seat[4]; // 2 digits folowed by 1 char
    int price;
    int extraLuggage; // 1 or 0
    char* qrCode;
}Reservation;

Reservation* initReservation(){
    Reservation* reservation= malloc(sizeof(Reservation));
    if (!reservation) return NULL;

    reservation->reservationId[0]='/0';
    reservation->flightIds[0] = NULL;
    reservation->flightIds[1] = NULL;
    reservation->documentNumber[0]='/0';
    reservation->seat[0]='/0';
    reservation->qrCode=NULL;

    return reservation;
}

Reservation* newReservation(char* reservationId, char** FlightIds, int* documentNum, char** seat, int price, int lug, char* qr){
    Reservation* r= initReservation();

    setReservationId(r, reservationId);
    setFlightIds(r, FlightIds);
    setDocumentNumber(r, documentNum);
    setSeat(r,seat);
    setPrice(r,price);
    setExtraLuggage(r,lug);
    setQrCode(r,qr);

    return r;

}

/* GETTERS */

char* getReservationId(Reservation* reservation){
    return reservation->reservationId;
}

const char** getFlightIds(Reservation* reservation){
    return reservation->flightIds;
}

const char* getDocumentNumber(Reservation* reservation){
    return reservation->documentNumber;
}

const char** getSeat(Reservation* reservation){
    return reservation->seat;
}

const int getPrice(Reservation* reservation){
    return reservation->price;
}

const int getExtraLuggage(Reservation* reservation){
    return reservation->extraLuggage;
}

const char* getQrCode(Reservation* reservation){
    return reservation->qrCode;
}

/* SETTERS */

void setReservationId(Reservation* reservation, char* reservationId){
    strcpy(reservation->reservationId,reservationId);
}

void setFlightIds(Reservation* reservation, char** flightIds){
    int i;
    for(i=0;i<2;i++){
        if(flightIds[i]!=NULL){
            free(reservation->flightIds[i]);
            reservation->flightIds[i]=strdup(flightIds);
        }
    }
}

void setDocumentNumber(Reservation* reservation, char* documentNumber){
    strcpy(reservation->documentNumber,documentNumber);
}

void setSeat(Reservation* reservation, char* seat){
    strcpy(reservation->seat,seat);
}

void setPrice(Reservation* reservation, int price){
    reservation->price=price;
}

void setExtraLuggage(Reservation* reservation, int extraLuggage){
    reservation->extraLuggage=extraLuggage;
}

void setQrCode(Reservation* reservation, char* qrCode){
    strcpy(reservation->qrCode,qrCode);
}

/* DESTROY */

void destroyResevation(Reservation* reservation){
    int i;
    free(reservation->documentNumber);
    for(i=0;i<2;i++){
        if(reservation->reservationId[i]!=NULL){
            free(reservation->flightIds[i]);
        }
    }
    free(reservation->flightIds);
    free(reservation->documentNumber);
    free(reservation->seat);
    free(reservation->qrCode);

}

/* MAIN TESTES */

int main(){
    char** flightIdsInit= {"AA11111","BB11111"};
	Reservation* reservation = newReservation("R111111111", flightIdsInit, "11111111", "11A", 100, 1, "aaaaaaa");
	char *reservationid = getReservationId(reservation);
	const char** flightIds = getFlightIds(reservation);
	const char* documentNumber = getDocumentNumber(reservation);
	const char* seat = getSeat(reservation);
	int price = getPrice(reservation);
	int luggage = getExtraLuggage(reservation);
	char *qrcode = getQrCode(reservation);

	printf("ReservationId: %s\nFlightIds: %s\n%s\nDocument Num: %s\nSeat: %s\nPrice: %d\nExtraLuggage: %d\nQr Code: %s\n", reservationid, flightIds[0], flightIds[1], documentNumber, seat, price, luggage, qrcode);
	printf("\n");

    char** flightIdsSet= {"CC22222","DD22222"};
	setReservationId(reservation, "R222222222");
	setFlightIds(reservation, flightIdsSet);
	setDocumentNumber(reservation, "22222222");
	setSeat(reservation, "22B");
    setPrice(reservation, 100);
	setExtraLuggage(reservation, 1);
	setQrCode(reservation, "bbbbbbb");

    char** flightIdsSet=getFlightIds(reservation);

	printf("ReservationId: %s\nFlightIds: %s\n%s\nDocument Num: %s\nSeat: %s\nPrice: %d\nExtraLuggage: %d\nQr Code: %s\n", getReservationId(reservation), flightIdsSet[0], flightIdsSet[1], getDocumentNumber(reservation), getSeat(reservation), getPrice(reservation), getExtraLuggage(reservation), getQrCode(reservation));

	destroyResevation(reservation);

	return 0;
}