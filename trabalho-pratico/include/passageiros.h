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
Passenger* createPassenger(char documentNumber[],
						   char* firstName,
						   char* lastName,
						   Datetime* dob,
						   char* nationality,
						   Gender gender,
						   char* email,
						   char* phone,
						   char* address,
						   char* photo);

Passenger* initializePassenger();

/* GETTERS */
char* getPassengerDocNumber(Passenger* passenger);
const char* getPassengerFirstName(Passenger* passenger);
const char* getPassengerLastName(Passenger* passenger);
Datetime* getPassengerDob(Passenger* passenger);
const char* getPassengerNationality(Passenger* passenger);
Gender getPassengerGender(Passenger* passenger);
const char* getPassengerEmail(Passenger* passenger);
const char* getPassengerPhone(Passenger* passenger);
const char* getPassengerAddress(Passenger* passenger);
const char* getPassengerPhoto(Passenger* passenger);

/* SETTERS */
void setPassengerDocNumber(Passenger* passenger, char newValue[]);
void setPassengerFirstName(Passenger* passenger, const char* newValue);
void setPassengerLastName(Passenger* passenger, const char* newValue);
void setPassengerDob(Passenger* passenger, Datetime* newValue);
void setPassengerNationality(Passenger* passenger, const char* newValue);
void setPassengerGender(Passenger* passenger, Gender newValue);
void setPassengerEmail(Passenger* passenger, const char* newValue);
void setPassengerPhone(Passenger* passenger, const char* newValue);
void setPassengerAddress(Passenger* passenger, const char* newValue);
void setPassengerPhoto(Passenger* passenger, const char* newValue);

/* DESTROY */
void destroyPassenger(Passenger* passenger);

#endif
