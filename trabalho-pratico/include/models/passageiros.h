#ifndef PASSAGEIROS_H
#define PASSAGEIROS_H

#include "datas.h"
#include <stdio.h>

typedef struct passenger Passenger;
typedef enum gender {
	M,
	F,
	O
} Gender;


/* CREATE */
Passenger* create_passenger(char documentNumber[],
						   char* firstName,
						   char* lastName,
						   Datetime* dob,
						   char* nationality,
						   Gender gender,
						   char* email,
						   char* phone,
						   char* address,
						   char* photo);

Passenger* initialize_passenger();

/* GETTERS */
char* get_passenger_doc_number(Passenger* passenger);
const char* get_passenger_first_name(Passenger* passenger);
const char* get_passenger_last_name(Passenger* passenger);
Datetime* get_passenger_dob(Passenger* passenger);
const char* get_passenger_nationality(Passenger* passenger);
Gender get_passenger_gender(Passenger* passenger);
const char* get_passenger_email(Passenger* passenger);
const char* get_passenger_phone(Passenger* passenger);
const char* get_passenger_address(Passenger* passenger);
const char* get_passenger_photo(Passenger* passenger);

/* SETTERS */
void set_passenger_doc_number(Passenger* passenger, char newValue[]);
void set_passenger_first_name(Passenger* passenger, const char* newValue);
void set_passenger_last_name(Passenger* passenger, const char* newValue);
void set_passenger_dob(Passenger* passenger, Datetime* newValue);
void set_passenger_nationality(Passenger* passenger, const char* newValue);
void set_passenger_gender(Passenger* passenger, Gender newValue);
void set_passenger_email(Passenger* passenger, const char* newValue);
void set_passenger_phone(Passenger* passenger, const char* newValue);
void set_passenger_address(Passenger* passenger, const char* newValue);
void set_passenger_photo(Passenger* passenger, const char* newValue);

/* DESTROY */
void destroy_passenger(Passenger* passenger);

/* HELPERS */
Gender string_to_gender(char* gender); 

#endif
