#include "../../include/models/aeroportos.h"

typedef struct airport {
	char code[4]; // IATA: 3 letter code + '\0'
	const char* name;
	const char* city;
	const char* country;
	float latitude;
	float longitude;
	char icao[5]; // ICAO: 4 letter code + '\0'
	AirportTypes type;
} Airport;

Airport* initialize_airport(){
	Airport* airport = malloc(sizeof(struct airport));
	if (!airport) return NULL;

	airport->code[0] = '\0';
	airport->name = NULL;
	airport->city = NULL;
	airport->country = NULL;
	airport->icao[0] = '\0';

	return airport;
}

Airport* create_airport(char code[],
					   const char* name,
					   const char* city,
					   const char* country,
					   float latitude,
					   float longitude,
					   char icao[],
					   AirportTypes type){

	Airport* new_airport = initialize_airport();

	set_airport_code(new_airport, code);
	set_airport_name(new_airport, name);
	set_airport_city(new_airport, city);
	set_airport_country(new_airport, country);
	set_airport_latitude(new_airport, latitude);
	set_airport_longitude(new_airport, longitude);
	set_airport_icao(new_airport, icao);
	set_airport_type(new_airport, type);

	return new_airport;
}

/* GETTERS */

char* get_airport_code(Airport* airport){

	return airport->code;
}

const char* get_airport_name(Airport* airport){

	return airport->name;
}

const char* get_airport_city(Airport* airport){

	return airport->city;
}

const char* get_airport_country(Airport* airport){

	return airport->country;
}

float get_airport_latitude(Airport* airport){

	return airport->latitude;
}

float get_airport_longitude(Airport* airport){

	return airport->longitude;
}

char* get_airport_icao(Airport* airport){

	return airport->icao;
}

AirportTypes get_airport_type(Airport* airport){

	return airport->type;
}

/* SETTERS */

void set_airport_code (Airport* airport, char new_value[]){

	strcpy(airport->code, new_value);
}

void set_airport_name (Airport* airport, const char* new_value){

	free((void*)airport->name);
	airport->name = strdup(new_value);
}

void set_airport_city (Airport* airport, const char* new_value){

	free((void*)airport->city);
	airport->city = strdup(new_value);
}

void set_airport_country (Airport* airport, const char* new_value){

	free((void*)airport->country);
	airport->country = strdup(new_value);
}

void set_airport_latitude (Airport* airport, float new_value){

	airport->latitude = new_value;
}

void set_airport_longitude (Airport* airport, float new_value){

	airport->longitude = new_value;
}

void set_airport_icao (Airport* airport, char new_value[]){

	strcpy(airport->icao, new_value);
}

void set_airport_type (Airport* airport, AirportTypes new_value){

	airport->type = new_value;
}

/* DESTROY */

void destroy_airport (Airport* airport){

	free((void*)airport->name);
	free((void*)airport->city);
	free((void*)airport->country);

	free(airport);
}

/* HELPERS */

AirportTypes string_to_airport_type (char* str){
	if (strcmp(str, "small_airport")==0) return small_airport;
	else if (strcmp(str, "medium_airport")==0) return medium_airport;
	else if (strcmp(str, "large_airport")==0) return large_airport;
	else if (strcmp(str, "heliport")==0) return heliport;
	else return seaplane_base;
}


/* MAIN TESTES */

/* int main(){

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
 */
