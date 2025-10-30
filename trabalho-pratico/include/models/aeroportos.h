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
	seaplane_base,
	error
} AirportTypes;

typedef struct airport Airport;

Airport* initialize_airport();
Airport* create_airport(char code[],
					   char* name,
					   char* city,
					   char* country,
					   float latitude,
					   float longitude,
					   char icao[],
					   AirportTypes type);

/* GETTERS */
char* get_airport_code(Airport* airport);
const char* get_airport_name(Airport* airport);
const char* get_airport_city(Airport* airport);
const char* get_airport_country(Airport* airport);
float get_airport_latitude(Airport* airport);
float get_airport_longitude(Airport* airport);
char* get_airport_icao(Airport* airport);
AirportTypes get_airport_type(Airport* airport);

/* SETTERS */
void set_airport_code (Airport* airport, char newValue[]);
void set_airport_name (Airport* airport, const char* newValue);
void set_airport_city (Airport* airport, const char* newValue);
void set_airport_country (Airport* airport, const char* newValue);
void set_airport_latitude (Airport* airport, float newValue);
void set_airport_longitude (Airport* airport, float newValue);
void set_airport_icao (Airport* airport, char newValue[]);
void set_airport_type (Airport* airport, AirportTypes newValue);

/* DESTROY */
void destroy_airport (Airport* airport);

/* HELPERS */
AirportTypes string_to_airport_type (char*);

#endif
