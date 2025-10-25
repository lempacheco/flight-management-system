#include "../../include/models/reservas.h"

typedef struct reservation{
    char reservationId[11]; // 'R' followed by 9 digits
    char* flightIds[8]; //max of 2 flight ids
    char documentNumber[10]; // 9 digits
    char seat[4]; // 2 digits folowed by 1 char
    int price;
    int extraLuggage; // 1 or 0
    char* qrCode;
}Reservation;

Reservation* initReservation(){
    Reservation* reservation= malloc(sizeof(Reservation));
    if (!reservation) return NULL;

    reservation->reservationId[0]='\0';
    reservation->flightIds[0] = NULL;
    reservation->flightIds[1] = NULL;
    reservation->documentNumber[0]='\0';
    reservation->seat[0]='\0';
    reservation->qrCode=NULL;

    return reservation;
}

Reservation* newReservation(char* reservationId, char** FlightIds, char* documentNum, char* seat, int price, int lug, char* qr){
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

char* getReservationReservationId(Reservation* reservation){
    return reservation->reservationId;
}

char** getReservationFlightIds(Reservation* reservation){
    return reservation->flightIds;
}

char* getReservationDocumentNumber(Reservation* reservation){
    return reservation->documentNumber;
}

char* getReservationSeat(Reservation* reservation){
    return reservation->seat;
}

int getReservationPrice(Reservation* reservation){
    return reservation->price;
}

int getReservationExtraLuggage(Reservation* reservation){
    return reservation->extraLuggage;
}

char* getReservationQrCode(Reservation* reservation){
    return reservation->qrCode;
}

/* SETTERS */

void setRreservationReservationId(Reservation* reservation, char* reservationId){
    strcpy(reservation->reservationId,reservationId);
}

void setReservationFlightIds(Reservation* reservation, char** flightIds){
    int i;
    for(i=0;i<2;i++){
        if(flightIds[i]!=NULL){
            free(reservation->flightIds[i]);
            reservation->flightIds[i]=strdup(flightIds[i]);
        }
    }
}

void setReservationDocumentNumber(Reservation* reservation, char* documentNumber){
    strcpy(reservation->documentNumber,documentNumber);
}

void setReservationSeat(Reservation* reservation, char* seat){
    strcpy(reservation->seat,seat);
}

void setReservationPrice(Reservation* reservation, int price){
    reservation->price=price;
}

void setReservationExtraLuggage(Reservation* reservation, int extraLuggage){
    reservation->extraLuggage=extraLuggage;
}

void setReservationQrCode(Reservation* reservation, char* qrCode){
    free(reservation->qrCode);
	reservation->qrCode = strdup(qrCode);
}

/* DESTROY */

void destroyResevation(Reservation* reservation){
    int i;

    for(i=0;i<2;i++){
        if(reservation->flightIds[i]!=NULL){
            free(reservation->flightIds[i]);
        }
    }
    free(reservation->qrCode);
    free(reservation);

}

/* MAIN TESTES */
/*
int main(){
    char* flightIdsInit[]= {"AA11111","BB11111"};
	Reservation* reservation = newReservation("R111111111", flightIdsInit, "11111111", "11A", 100, 1, "aaaaaaa");
	char *reservationid = getReservationReservationId(reservation);
	char** flightIds = getReservationFlightIds(reservation);
	const char* documentNumber = getReservationDocumentNumber(reservation);
	const char* seat = getReservationSeat(reservation);
	int price = getReservationPrice(reservation);
	int luggage = getReservationExtraLuggage(reservation);
	char *qrcode = getReservationQrCode(reservation);

	printf("ReservationId: %s\nFlightIds: %s\n%s\nDocument Num: %s\nSeat: %s\nPrice: %d\nExtraLuggage: %d\nQr Code: %s\n", reservationid, flightIds[0], flightIds[1], documentNumber, seat, price, luggage, qrcode);
	printf("\n");

    char* flightIdsSet[]= {"CC22222","DD22222"};
	setReservationReservationId(reservation, "R222222222");
	setReservationFlightIds(reservation, flightIdsSet);
	setReservationDocumentNumber(reservation, "22222222");
	setReservationSeat(reservation, "22B");
    setReservationPrice(reservation, 200);
	setReservationExtraLuggage(reservation, 0);
	setReservationQrCode(reservation, "bbbbbbb");

    char** flightIdsGet=getReservationFlightIds(reservation);

	printf("ReservationId: %s\nFlightIds: %s\n%s\nDocument Num: %s\nSeat: %s\nPrice: %d\nExtraLuggage: %d\nQr Code: %s\n", getReservationReservationId(reservation), flightIdsGet[0], flightIdsGet[1], getReservationDocumentNumber(reservation), getReservationSeat(reservation), getReservationPrice(reservation), getReservationExtraLuggage(reservation), getReservationQrCode(reservation));

	destroyResevation(reservation);

	return 0;
} */
