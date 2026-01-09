#include "../../include/models/aircraft.h"

#include <stdlib.h>
#include <string.h>

typedef struct aircraft {
	const char* identifier;
    int flight_count;
	const char* manufacturer;
	const char* model;
} Aircraft;

Aircraft* initialize_aircraft(void){
    Aircraft* aircraft= malloc(sizeof(Aircraft));
    if (!aircraft) return NULL;

    aircraft->identifier = NULL;
    aircraft->manufacturer = NULL;
    aircraft->model = NULL;

    return aircraft;
}

Aircraft* create_aircraft(char** attributes){

    Aircraft* new_aircraft = initialize_aircraft();
    if (!new_aircraft){
        return NULL;
    }

    new_aircraft->flight_count = 0;

    set_aircraft_identifier(new_aircraft, attributes[0]);
    set_aircraft_manufacturer(new_aircraft, attributes[1]);
    set_aircraft_model(new_aircraft, attributes[2]);

    return new_aircraft;
}

/* GETTERS */

const char* get_aircraft_identifier(Aircraft* aircraft){
    return aircraft->identifier;
}

const char* get_aircraft_manufacturer(Aircraft* aircraft){
    return aircraft->manufacturer;
}

const char* get_aircraft_model(Aircraft* aircraft){
    return aircraft->model;
}

int get_aircraft_flight_count(Aircraft* aircraft){
    return aircraft->flight_count;
}
/* SETTERS */

void set_aircraft_identifier(Aircraft* aircraft, const char* identifier){
    free((void*)aircraft->identifier);
	aircraft->identifier = strdup(identifier);
}

void set_aircraft_manufacturer(Aircraft* aircraft, const char* manufacterer){
    free((void*)aircraft->manufacturer);
	aircraft->manufacturer = strdup(manufacterer);
}

void set_aircraft_model(Aircraft* aircraft, const char* model){
    free((void*)aircraft->model);
	aircraft->model = strdup(model);
}

void set_aircraft_flight_count(Aircraft* aircraft, int flight_count){
    aircraft->flight_count=flight_count;
}

void inc_flight_count(Aircraft* aircraft){
    aircraft->flight_count++;
}

/* DESTROY */

void destroy_aircraft(Aircraft* aircraft){
    free((void*)aircraft->identifier);
    free((void*)aircraft->manufacturer);
    free((void*)aircraft->model);

    free(aircraft);
}
