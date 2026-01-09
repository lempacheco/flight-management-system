#include "../../include/models/airport.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef struct airport {
	char code[4]; // IATA: 3 letter code + '\0'
	const char* name;
	const char* city;
	const char* country;
	AirportTypes type;
	int count_arrivals;
    int count_departures;
    int integer_id;
} Airport;

Airport* initialize_airport(){
	Airport* airport = malloc(sizeof(struct airport));
	if (!airport) return NULL;

	airport->code[0] = '\0';
	airport->name = NULL;
	airport->city = NULL;
	airport->country = NULL;

	airport->count_arrivals = 0;
	airport->count_departures = 0;
	airport->integer_id = -1;

	return airport;
}

Airport* create_airport(char** attributes){
    AirportTypes type = string_to_airport_type(attributes[7]);

	Airport* new_airport = initialize_airport();
	if (!new_airport) return NULL;

	set_airport_code(new_airport, attributes[0]);
	set_airport_name(new_airport, attributes[1]);
	set_airport_city(new_airport, attributes[2]);
	set_airport_country(new_airport, attributes[3]);
	set_airport_type(new_airport, type);

	return new_airport;
}

/* GETTERS */

int get_airport_integer_id(Airport* airport){
    return airport->integer_id;
}

void set_airport_integer_id(Airport* airport, int id){
    airport->integer_id = id;
}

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

AirportTypes get_airport_type(Airport* airport){

	return airport->type;
}

int get_airport_count_arrivals(Airport* airport){

	return airport->count_arrivals;
}

int get_airport_count_departures(Airport* airport){

	return airport->count_departures;
}

/* SETTERS */

void set_airport_code (Airport* airport, char new_value[]){

    snprintf(airport->code, 4, "%s", new_value);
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

void set_airport_type (Airport* airport, AirportTypes new_value){

	airport->type = new_value;
}

void set_airport_count_arrivals(Airport* airport, int new_value){

	airport->count_arrivals = new_value;
}

void set_airport_count_departures(Airport* airport, int new_value){

	airport->count_departures = new_value;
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
