#include "../include/aeroportos.h""

typedef struct airport {
	char code[4]; // ABC\0, AZE
	const char* name;
	const char* city;
	const char* country;
	float latitude;
	float longitude;
	char icao[4];
	AirportTypes type;
} Airport;

char* getCode(Airport* airport){

	return airport->code;
}

const char* getName(Airport* airport){

	return airport->name;
}

const char* getCity(Airport* airport){

	return airport->city;
}

const char* getCountry(Airport* airport){

	return airport->country;
}

float getLatitude(Airport* airport){

	return airport->latitude;
}

float getLongitude(Airport* airport){
	return airport->longitude;
}

char* getIcao(Airport* airport){

	return airport->icao;
}

AirportTypes getAirportType(Airport* airport){
	return airport->type;
}

/* int setAirport (Airport airport, ) */