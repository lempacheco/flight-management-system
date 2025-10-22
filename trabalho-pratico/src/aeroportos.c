#include "../include/aeroportos.h"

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
					   char* country,
					   float latitude,
					   float longitude,
					   char icao[],
					   AirportTypes type){

	Airport* newAirport = initializeAirport();

	setAirportCode(newAirport, code);
	setAirportName(newAirport, name);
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

/* int validateCode (char code[]){
	if (code == NULL) {
		printf("Erro: code NULL");
		return 1;
	}

	int i, r=0;

	for (i=0; r!=1 && code[i]!='\0'; i++){
		if(code[i]>90 || code[i]<65) {
			r=1;
			printf("ERRO: code inválido");
		}
	}

	return r;
} */
/*
int validateLatitude (Airport* airport){
	if (airport->latitude->deg > 90 || airport->longitude->deg < -90){
		return 1;
		printf("ERRO: latitude compreendida fora do intervalo");
	}
	if (airport->latitude->frac > 99999 || airport->latitude->frac < 0)

} */

/* int validateIcao (Airport* airport){
	if (airport->icao[0] == '\0') {
		printf("Erro: icao NULL");
		return 1;
	}

	int i, r=0;

	for (i=0; r!=1 && airport->icao[i]!='\0'; i++){
		if(airport->icao[i]>90 || airport->icao[i]<65) {
			r=1;
			printf("ERRO: icao inválido");
		}
	}

	return r;
} */