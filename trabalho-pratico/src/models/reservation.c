#include "../../include/models/reservation.h"

typedef struct reservation{
    char reservation_id[11]; // 'R' followed by 9 digits
    char flight_id1[9];
    char flight_id2[9];
    char document_number[10]; // 9 digits
    char seat[4]; // 2 digits folowed by 1 char
    float price;
    int extra_luggage; // 1 or 0
    int priority_boarding; //1 ou 0;
    const char* q6_nationality;
}Reservation;

Reservation* initialize_reservation(){
    Reservation* reservation= malloc(sizeof(Reservation));
    if (!reservation) return NULL;

    reservation->reservation_id[0]='\0';
    reservation->flight_id1[0] = '\0';
    reservation->flight_id2[0] = '\0';
    reservation->document_number[0]='\0';
    reservation->seat[0]='\0';

    return reservation;
}

Reservation* create_reservation(char** attributes){
    int i;
    Reservation* r = initialize_reservation();
    char** flight_ids= string_to_reservation_flight_ids(attributes[1]);
    if (!flight_ids) {
            fprintf(stderr, "ERROR: no memory for flight_ids\n");
            return NULL;
    }

    float price = atof(attributes[4]);
    int extra_luggage = string_to_bool(attributes[5]);
    int priority_boarding = string_to_bool(attributes[6]);

    set_reservation_id(r, attributes[0]);
    set_reservation_flight_id1(r, flight_ids[0]);
    set_reservation_flight_id2(r, flight_ids[1]);
    set_reservation_document_number(r, attributes[2]);
    set_reservation_seat(r,attributes[3]);
    set_reservation_price(r,price);
    set_reservation_extra_luggage(r,extra_luggage);
    set_reservation_priority_boarding(r,priority_boarding);

    for (i=0; i<2; i++){
        if (flight_ids[i] != NULL) free(flight_ids[i]);
    }
    free(flight_ids);

    return r;

}

/* GETTERS */

char* get_reservation_id(Reservation* reservation){
    return reservation->reservation_id;
}

char* get_reservation_flight_id1(Reservation* reservation){
    return reservation->flight_id1;
}

char* get_reservation_flight_id2(Reservation* reservation){
    return reservation->flight_id2;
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

const char* get_q6_reservation_nationality(Reservation* reservation){
    return reservation->q6_nationality;
}

/* SETTERS */

void set_reservation_id(Reservation* reservation, char* reservation_id){
    snprintf(reservation->reservation_id, 11, "%s", reservation_id);
}

void set_reservation_flight_id1(Reservation* reservation, char* flight_id){
    if(flight_id!=NULL){
        snprintf(reservation->flight_id1, 9, "%s", flight_id);
    }
    else reservation->flight_id1[0] = '\0';
}

void set_reservation_flight_id2(Reservation* reservation, char* flight_id){
    if(flight_id!=NULL){
        snprintf(reservation->flight_id2, 9, "%s", flight_id);
    }
    else reservation->flight_id2[0] = '\0';
}

void set_reservation_document_number(Reservation* reservation, char* document_number){
    snprintf(reservation->document_number, 10, "%s", document_number);
}

void set_reservation_seat(Reservation* reservation, char* seat){
    snprintf(reservation->seat, 4, "%s", seat);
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

void set_reservation_qr_code(Reservation* reservation, const char* qr_code){
    free((void*)reservation->qr_code);
	reservation->qr_code = strdup(qr_code);
}

void set_q6_reservation_nationality(Reservation* reservation, const char* nationality){
    reservation->q6_nationality = strdup(nationality);
}

/* DESTROY */

void destroy_reservation(Reservation* reservation){
    if (!reservation) return;
    free(reservation);
}

/* HELPERS */

int string_to_bool(char* str){
    if (strcmp(str, "true")==0) return 1;
    else if (strcmp(str, "false")==0) return 0;

    return -1;
}
