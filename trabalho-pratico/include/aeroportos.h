#ifndef AEROPORTOS_H
#define AEROPORTOS_H

#include <string.h>
#include <stdlib.h>

typedef enum airportTypes {
	small_airport,
	medium_airport,
	large_airport,
	heliport,
	seaplane_base
} AirportTypes;

typedef struct airport Airport;

char* getCode(Airport* airport);
const char* getName(Airport* airport);
const char* getCity(Airport* airport);
const char* getCountry(Airport* airport);
float getLatitude(Airport* airport);
float getLongitude(Airport* airport);
char* getIcao(Airport* airport);
AirportTypes getAirportType(Airport* airport);

#endif
