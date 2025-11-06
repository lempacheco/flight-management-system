#ifndef AEROPORTOS_H
#define AEROPORTOS_H

#include <string.h>
#include <stdlib.h>
#include <stdio.h>

typedef enum airportTypes {
	small_airport,
	medium_airport,
	large_airport,
	heliport,
	seaplane_base
} AirportTypes;

typedef struct airport Airport;


Airport* initialize_airport();
Airport* create_airport(char code[],
					   const char*,
					   const char*,
					   const char*,
					   float,
					   float,
					   char icao[],
					   AirportTypes);

/* GETTERS */

char* get_airport_code(Airport*);
const char* get_airport_name(Airport*);
const char* get_airport_city(Airport*);
const char* get_airport_country(Airport*);
float get_airport_latitude(Airport*);
float get_airport_longitude(Airport*);
char* get_airport_icao(Airport*);
AirportTypes get_airport_type(Airport*);

/* SETTERS */

void set_airport_code (Airport*, char newValue[]);
void set_airport_name (Airport*, const char* newValue);
void set_airport_city (Airport*, const char* newValue);
void set_airport_country (Airport*, const char* newValue);
void set_airport_latitude (Airport*, float);
void set_airport_longitude (Airport*, float);
void set_airport_icao (Airport*, char newValue[]);
void set_airport_type (Airport*, AirportTypes);

/* DESTROY */

void destroy_airport (Airport*);

/* HELPERS */

AirportTypes string_to_airport_type (char*);

#endif
