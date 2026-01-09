#include "../../include/models/passenger.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct passenger {
	char document_number[10]; 
	const char* first_name;
	const char* last_name;
	char dob[11];
	const char* nationality;
} Passenger;


Passenger* create_passenger (char** attributes) {
	Passenger* passenger = initialize_passenger();

	set_passenger_doc_number(passenger, attributes[0]);
	set_passenger_first_name(passenger, attributes[1]);
	set_passenger_last_name(passenger, attributes[2]);
	set_passenger_dob(passenger, attributes[3]);
	set_passenger_nationality(passenger, attributes[4]);

	return passenger;

}

Passenger* initialize_passenger(){
	Passenger* passenger = malloc(sizeof(struct passenger));

	passenger->document_number[0] = '\0';
	passenger->first_name = NULL;
	passenger->last_name = NULL;
	passenger->dob[0] = '\0';
	passenger->nationality = NULL;

	return passenger;
}

/* GETTERS */

char* get_passenger_doc_number (Passenger* passenger){
	return passenger->document_number;
}

const char* get_passenger_first_name (Passenger* passenger){
	return passenger->first_name;
}

const char* get_passenger_last_name (Passenger* passenger){
	return passenger->last_name;
}

char* get_passenger_dob (Passenger* passenger){
	return passenger->dob;
}

const char* get_passenger_nationality (Passenger* passenger){
	return passenger->nationality;
}

/* SETTERS */

void set_passenger_doc_number (Passenger* passenger, char new_value[]){

    snprintf(passenger->document_number, 10, "%s", new_value);
}

void set_passenger_first_name (Passenger* passenger, const char* new_value){

	free((void*)passenger->first_name);
	passenger->first_name = strdup(new_value);
}

void set_passenger_last_name (Passenger* passenger, const char* new_value){

	free((void*)passenger->last_name);
	passenger->last_name = strdup(new_value);
}

void set_passenger_dob (Passenger* passenger, char new_value[]){
    snprintf(passenger->dob, 11, "%s", new_value);
}

void set_passenger_nationality (Passenger* passenger, const char* new_value){

	free((void*)passenger->nationality);
	passenger->nationality = strdup(new_value);
}

/* DESTROY */
void destroy_passenger(Passenger* passenger){

	free((void*)passenger->first_name);
	free((void*)passenger->last_name);
	free((void*)passenger->nationality);

	free(passenger);
}
