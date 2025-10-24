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

Airport* initializeAirport();
Airport* createAirport(char code[],
					   char* name,
					   char* city,
					   char* country,
					   float latitude,
					   float longitude,
					   char icao[],
					   AirportTypes type);

/* GETTERS */
char* getAirportCode(Airport* airport);
const char* getAirportName(Airport* airport);
const char* getAirportCity(Airport* airport);
const char* getAirportCountry(Airport* airport);
float getAirportLatitude(Airport* airport);
float getAirportLongitude(Airport* airport);
char* getAirportIcao(Airport* airport);
AirportTypes getAirportType(Airport* airport);

/* SETTERS */
void setAirportCode (Airport* airport, char newValue[]);
void setAirportName (Airport* airport, const char* newValue);
void setAirportCity (Airport* airport, const char* newValue);
void setAirportCountry (Airport* airport, const char* newValue);
void setAirportLatitude (Airport* airport, float newValue);
void setAirportLongitude (Airport* airport, float newValue);
void setAirportIcao (Airport* airport, char newValue[]);
void setAirportType (Airport* airport, AirportTypes newValue);

/* DESTROY */
void destroyAirport (Airport* airport);

#endif
