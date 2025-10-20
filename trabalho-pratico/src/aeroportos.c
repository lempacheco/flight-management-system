#include "../include/aeroportos.h"

typedef enum airportTypes {
	small_airport,
	medium_airport,
	large_airport,
	heliport,
	seaplane_base
} AirportTypes;

typedef struct airports {
	char code[3]; // ABC, AZE
	char *name;
	char *city;
	char *country;
	float latitude; // rever tipo
	float longitude;
	char icao[3];
	AirportTypes type;
} Airports;


