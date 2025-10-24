#include "../../include/aeroportos.h"

typedef struct airport {
	char code[4]; // IATA: 3 letter code + '\0'
	char* name;
	char* city;
	char* country;
	float latitude;
	float longitude;
	char icao[5]; // ICAO: 4 letter code + '\0'
	AirportTypes type;
} Airport;

Airport* initializeAirport(){
	Airport* airport = malloc(sizeof(struct airport));
	if (!airport) return NULL;

	airport->code[0] = '\0';
	airport->name = NULL;
	airport->city = NULL;
	airport->country = NULL;
	airport->icao[0] = '\0';

	return airport;
}

Airport* createAirport(char code[],
					   char* name,
					   char* city,
					   char* country,
					   float latitude,
					   float longitude,
					   char icao[],
					   AirportTypes type){

	Airport* newAirport = initializeAirport();

	setAirportCode(newAirport, code);
	setAirportName(newAirport, name);
	setAirportCity(newAirport, city);
	setAirportCountry(newAirport, country);
	setAirportLatitude(newAirport, latitude);
	setAirportLongitude(newAirport, longitude);
	setAirportIcao(newAirport, icao);
	setAirportType(newAirport, type);

	return newAirport;
}

/* GETTERS */

char* getAirportCode(Airport* airport){

	return airport->code;
}

const char* getAirportName(Airport* airport){

	return airport->name;
}

const char* getAirportCity(Airport* airport){

	return airport->city;
}

const char* getAirportCountry(Airport* airport){

	return airport->country;
}

float getAirportLatitude(Airport* airport){

	return airport->latitude;
}

float getAirportLongitude(Airport* airport){

	return airport->longitude;
}

char* getAirportIcao(Airport* airport){

	return airport->icao;
}

AirportTypes getAirportType(Airport* airport){

	return airport->type;
}

/* SETTERS */

void setAirportCode (Airport* airport, char newValue[]){

	strcpy(airport->code, newValue);
}

void setAirportName (Airport* airport, const char* newValue){

	free(airport->name);
	airport->name = strdup(newValue);
}

void setAirportCity (Airport* airport, const char* newValue){

	free(airport->city);
	airport->city = strdup(newValue);
}

void setAirportCountry (Airport* airport, const char* newValue){

	free(airport->country);
	airport->country = strdup(newValue);
}

void setAirportLatitude (Airport* airport, float newValue){

	airport->latitude = newValue;
}

void setAirportLongitude (Airport* airport, float newValue){

	airport->longitude = newValue;
}

void setAirportIcao (Airport* airport, char newValue[]){

	strcpy(airport->icao, newValue);
}

void setAirportType (Airport* airport, AirportTypes newValue){

	airport->type = newValue;
}

/* DESTROY */

void destroyAirport (Airport* airport){

	free(airport->name);
	free(airport->city);
	free(airport->country);

	free(airport);
}


/* PARSER */

/* MAIN TESTES */

int main(){

	Airport* airport = createAirport("ABC", "Lisboa PT", "Lisboa", "Portugal", -90, 7.6666, "DEFG", small_airport);
	char *code = getAirportCode(airport);
	const char* name = getAirportName(airport);
	const char* city = getAirportCity(airport);
	const char* country = getAirportCountry(airport);
	float latitude = getAirportLatitude(airport);
	float longitude = getAirportLongitude(airport);
	char *icao = getAirportIcao(airport);
	AirportTypes type = getAirportType(airport);

	printf("Code: %s\nName: %s\nCity: %s\nCountry: %s\nLatitude: %.8f\nLongitude: %.8f\nIcao: %s\nType: %d\n", code, name, city, country, latitude, longitude, icao, type);
	printf("\n");

	setAirportCode(airport, "DER");
	setAirportName(airport, "OPO");
	setAirportCity(airport, "PORTO");
	setAirportCountry(airport, "PORTUGAL");
	setAirportLatitude(airport, 6.7777);
	setAirportType(airport, large_airport);

	printf("Code: %s\nName: %s\nCity: %s\nCountry: %s\nLatitude: %.8f\nLongitude: %.8f\nIcao: %s\nType: %d\n", code, name, city, country, getAirportLatitude(airport), getAirportLongitude(airport), icao, getAirportType(airport));

	destroyAirport(airport);

	return 0;
}