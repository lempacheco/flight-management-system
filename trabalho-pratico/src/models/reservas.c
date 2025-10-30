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

Reservation* init_reservation(){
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

Reservation* new_reservation(char* reservationId, char** FlightIds, char* documentNum, char* seat, int price, int lug, char* qr){
    Reservation* r= init_reservation();

    set_reservation_id(r, reservationId);
    set_flight_ids(r, FlightIds);
    set_document_number(r, documentNum);
    set_seat(r,seat);
    set_price(r,price);
    set_extra_luggage(r,lug);
    set_qr_code(r,qr);

    return r;

}

/* GETTERS */

char* get_reservation_id(Reservation* reservation){
    return reservation->reservationId;
}

char** get_reservation_flight_ids(Reservation* reservation){
    return reservation->flightIds;
}

char* get_reservation_document_number(Reservation* reservation){
    return reservation->documentNumber;
}

char* get_reservation_seat(Reservation* reservation){
    return reservation->seat;
}

int get_reservation_price(Reservation* reservation){
    return reservation->price;
}

int get_reservation_extra_luggage(Reservation* reservation){
    return reservation->extraLuggage;
}

char* get_reservation_qr_code(Reservation* reservation){
    return reservation->qrCode;
}

/* SETTERS */

void set_reservation_id(Reservation* reservation, char* reservationId){
    strcpy(reservation->reservationId,reservationId);
}

void set_reservation_flight_ids(Reservation* reservation, char** flightIds){
    int i;
    for(i=0;i<2;i++){
        if(flightIds[i]!=NULL){
            free(reservation->flightIds[i]);
            reservation->flightIds[i]=strdup(flightIds[i]);
        }
    }
}

void set_reservation_document_number(Reservation* reservation, char* documentNumber){
    strcpy(reservation->documentNumber,documentNumber);
}

void set_reservation_seat(Reservation* reservation, char* seat){
    strcpy(reservation->seat,seat);
}

void set_reservation_price(Reservation* reservation, int price){
    reservation->price=price;
}

void set_reservation_extra_luggage(Reservation* reservation, int extraLuggage){
    reservation->extraLuggage=extraLuggage;
}

void set_reservation_qr_code(Reservation* reservation, char* qrCode){
    free(reservation->qrCode);
	reservation->qrCode = strdup(qrCode);
}

/* DESTROY */

void destroy_resevation(Reservation* reservation){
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

/* int main(){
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
	setReservationId(reservation, "R222222222");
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
}
 */