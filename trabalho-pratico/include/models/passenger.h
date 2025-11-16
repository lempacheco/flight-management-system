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

Passenger* create_passenger(char documentNumber[],
						   const char*,
						   const char*,
						   Datetime*,
						   const char*,
						   Gender,
						   const char*,
						   const char*,
						   const char*,
						   const char*);

Passenger* initialize_passenger();

/* GETTERS */

char* get_passenger_doc_number(Passenger*);
const char* get_passenger_first_name(Passenger*);
const char* get_passenger_last_name(Passenger*);
Datetime* get_passenger_dob(Passenger*);
const char* get_passenger_nationality(Passenger*);
Gender get_passenger_gender(Passenger*);
const char* get_passenger_email(Passenger*);
const char* get_passenger_phone(Passenger*);
const char* get_passenger_address(Passenger*);
const char* get_passenger_photo(Passenger*);

/* SETTERS */

void set_passenger_doc_number(Passenger*, char newValue[]);
void set_passenger_first_name(Passenger*, const char*);
void set_passenger_last_name(Passenger*, const char*);
void set_passenger_dob(Passenger*, Datetime*);
void set_passenger_nationality(Passenger*, const char*);
void set_passenger_gender(Passenger*, Gender);
void set_passenger_email(Passenger*, const char*);
void set_passenger_phone(Passenger*, const char*);
void set_passenger_address(Passenger*, const char*);
void set_passenger_photo(Passenger*, const char*);

/* DESTROY */

void destroy_passenger(Passenger*);

/* HELPERS */

Gender string_to_gender(char*);

#endif
