#ifndef PASSAGEIROS_H
#define PASSAGEIROS_H

#include "datetime.h"
#include <stdio.h>

typedef struct passenger Passenger;
typedef enum gender {
	M,
	F,
	O
} Gender;

Passenger* create_passenger(char** attributes);

Passenger* initialize_passenger();

/* GETTERS */

char* get_passenger_doc_number(Passenger*);
const char* get_passenger_first_name(Passenger*);
const char* get_passenger_last_name(Passenger*);
char* get_passenger_dob(Passenger*);
const char* get_passenger_nationality(Passenger*);

/* SETTERS */

void set_passenger_doc_number(Passenger*, char newValue[]);
void set_passenger_first_name(Passenger*, const char*);
void set_passenger_last_name(Passenger*, const char*);
void set_passenger_dob(Passenger*, char[]);
void set_passenger_nationality(Passenger*, const char*);

/* DESTROY */

void destroy_passenger(Passenger*);

#endif
