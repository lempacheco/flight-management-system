#ifndef AIRPORT_H
#define AIRPORT_H

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "../../include/validations/airport_validation.h"

typedef enum airportTypes {
	small_airport,
	medium_airport,
	large_airport,
	heliport,
	seaplane_base
} AirportTypes;

typedef struct airport Airport;


Airport* initialize_airport();
Airport* create_airport(char**);

/* GETTERS */

char* get_airport_code(Airport*);
const char* get_airport_name(Airport*);
const char* get_airport_city(Airport*);
const char* get_airport_country(Airport*);
AirportTypes get_airport_type(Airport*);
int get_q1_arrivals(Airport*);
int get_q1_departures(Airport*);

/* SETTERS */

void set_airport_code (Airport*, char newValue[]);
void set_airport_name (Airport*, const char* newValue);
void set_airport_city (Airport*, const char* newValue);
void set_airport_country (Airport*, const char* newValue);
void set_airport_type (Airport*, AirportTypes);
void set_q1_arrivals(Airport*, int);
void set_q1_departures(Airport*, int);

/* DESTROY */

void destroy_airport (Airport*);

/* HELPERS */

AirportTypes string_to_airport_type (char*);

#endif
