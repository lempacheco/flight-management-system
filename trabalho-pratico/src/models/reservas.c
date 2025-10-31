#include "../../include/models/reservas.h"

typedef struct reservation{
    char reservation_id[11]; // 'R' followed by 9 digits
    char* flight_ids[8]; //max of 2 flight ids
    char document_number[10]; // 9 digits
    char seat[4]; // 2 digits folowed by 1 char
    float price;
    int extra_luggage; // 1 or 0
    int priority_boarding;//1 ou 0;
    char* qr_code;
}Reservation;

Reservation* init_reservation(){
    Reservation* reservation= malloc(sizeof(Reservation));
    if (!reservation) return NULL;

    reservation->reservation_id[0]='\0';
    reservation->flight_ids[0] = NULL;
    reservation->flight_ids[1] = NULL;
    reservation->document_number[0]='\0';
    reservation->seat[0]='\0';
    reservation->qr_code=NULL;

    return reservation;
}

Reservation* create_reservation(char* reservation_id, char** flight_ids, char* document_num, char* seat, float price, int lug, int priority,char* qr){
    Reservation* r= init_reservation();

    set_reservation_id(r, reservation_id);
    set_reservation_flight_ids(r, flight_ids);
    set_reservation_document_number(r, document_num);
    set_reservation_seat(r,seat);
    set_reservation_price(r,price);
    set_reservation_extra_luggage(r,lug);
    set_reservation_priority_boarding(r,priority);
    set_reservation_qr_code(r,qr);

    return r;

}

/* GETTERS */

char* get_reservation_id(Reservation* reservation){
    return reservation->reservation_id;
}

char** get_reservation_flight_ids(Reservation* reservation){
    return reservation->flight_ids;
}

char* get_reservation_document_number(Reservation* reservation){
    return reservation->document_number;
}

char* get_reservation_seat(Reservation* reservation){
    return reservation->seat;
}

float get_reservation_price(Reservation* reservation){
    return reservation->price;
}

int get_reservation_extra_luggage(Reservation* reservation){
    return reservation->extra_luggage;
}

int get_reservation_priority_boarding(Reservation* reservation){
    return reservation->priority_boarding;
}

char* get_reservation_qr_code(Reservation* reservation){
    return reservation->qr_code;
}

/* SETTERS */

void set_reservation_id(Reservation* reservation, char* reservation_id){
    strcpy(reservation->reservation_id,reservation_id);
}

void set_reservation_flight_ids(Reservation* reservation, char** flight_ids){
    int i;
    for(i=0;i<2;i++){
        if(flight_ids[i]!=NULL){
            free(reservation->flight_ids[i]);
            reservation->flight_ids[i]=strdup(flight_ids[i]);
        }
    }
}

void set_reservation_document_number(Reservation* reservation, char* document_number){
    strcpy(reservation->document_number,document_number);
}

void set_reservation_seat(Reservation* reservation, char* seat){
    strcpy(reservation->seat,seat);
}

void set_reservation_price(Reservation* reservation, float price){
    reservation->price=price;
}

void set_reservation_extra_luggage(Reservation* reservation, int extra_luggage){
    reservation->extra_luggage=extra_luggage;
}

void set_reservation_priority_boarding(Reservation* reservation, int priority_boarding){
    reservation->priority_boarding=priority_boarding;
}

void set_reservation_qr_code(Reservation* reservation, char* qr_code){
    free(reservation->qr_code);
	reservation->qr_code = strdup(qr_code);
}

/* DESTROY */

void destroy_reservation(Reservation* reservation){
    int i;

    for(i=0;i<2;i++){
        if(reservation->flight_ids[i]!=NULL){
            free(reservation->flight_ids[i]);
        }
    }
    free(reservation->qr_code);
    free(reservation);

}

/* HELPERS */
char** string_to_reservation_flight_ids(char* s){
    int i=2,j,r=0;
    char a[8];
    for(;r==0 && s[i]!=']';i++){
        if(s[i]==',') r=1;
    }
    char** f = malloc((r + 2) * sizeof(char*));
    if (!f) return NULL;

    for(i=2,j=0;s[i]!='\'';i++,j++){
        a[j]=s[i];
    }

    a[j]='\0';
    strcpy(f[0],a);
    if(r==1){
        a[0]='\0';
        i+=2;
        for(j=0;s[i]!='\'';i++,j++){
            a[1]=s[i];
        }
        a[j]='\0';
        strcpy(f[1],a);
    }
    return f;
}

/* MAIN TESTES */

/* int main(){
    char* flight_ids_init[]= {"AA11111","BB11111"};
	Reservation* reservation = create_reservation("R111111111", flight_ids_init, "11111111", "11A", 100, 1,1, "aaaaaaa");
	char *reservation_id = get_reservation_id(reservation);
	char** flight_ids = get_reservation_flight_ids(reservation);
	const char* document_number = get_reservation_document_number(reservation);
	const char* seat = get_reservation_seat(reservation);
	float price = get_reservation_price(reservation);
	int luggage = get_reservation_extra_luggage(reservation);
    int priority = get_reservation_priority_boarding(reservation);
	char *qr_code = get_reservation_qr_code(reservation);

	printf("ReservationId: %s\nFlightIds: %s\n%s\nDocument Num: %s\nSeat: %s\nPrice: %d\nExtraLuggage: %d\nPriorityBoarding: %d\nQr Code: %s\n", reservation_id, flight_ids[0], flight_ids[1], document_number, seat, price, luggage, priority,qr_code);
	printf("\n");

    char* flight_ids_set[]= {"CC22222","DD22222"};
	set_reservation_id(reservation, "R222222222");
	set_reservation_flight_ids(reservation, flight_ids_set);
	set_reservation_document_number(reservation, "22222222");
	set_reservation_seat(reservation, "22B");
    set_reservation_price(reservation, 200);
	set_reservation_extra_luggage(reservation, 0);
    set_reservation_priority_boarding(reservation, 0);
	set_reservation_qr_code(reservation, "bbbbbbb");

    char** flight_ids_get=get_reservation_flight_ids(reservation);

	printf("ReservationId: %s\nFlightIds: %s\n%s\nDocument Num: %s\nSeat: %s\nPrice: %d\nExtraLuggage: %d\nPriorityBoarding: %d\nQr Code: %s\n", get_reservation_reservation_id(reservation), flight_ids_get[0], flight_ids_get[1], get_reservation_document_number(reservation), get_reservation_seat(reservation), get_reservation_price(reservation), get_reservation_extra_luggage(reservation), get_reservation_priority_boarding(reservation),get_reservation_qr_code(reservation));

	destroy_resevation(reservation);

	return 0;
}
  */
