#include "../include/aeroportos.h"

typedef struct airport {
	char code[3]; // ABC, AZE
	char* name;
	char* city;
	char* country;
	float latitude;
	float longitude;
	char icao[3];
	AirportTypes type;
} Airport;


