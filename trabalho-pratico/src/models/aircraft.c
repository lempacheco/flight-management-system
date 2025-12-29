#include "../../include/models/aircraft.h"

typedef struct aircraft {
	const char* identifier;
	const char* manufacturer;
	const char* model;
	Datetime* year;
	int capacity;
	int range;
    int q2_flight_count; // nº de voos não cancelados
} Aircraft;

Aircraft* initialize_aircraft(){
    Aircraft* aircraft= malloc(sizeof(Aircraft));
    if (!aircraft) return NULL;

    aircraft->identifier = NULL;
    aircraft->manufacturer = NULL;
    aircraft->model = NULL;

    return aircraft;
}

Aircraft* create_aircraft(char** attributes){
    Datetime* year = create_datetime(attributes[3], YEAR);

    Aircraft* new_aircraft = initialize_aircraft();
    if (!new_aircraft){
        return NULL;
    }

    new_aircraft->q2_flight_count = 0;

    set_aircraft_identifier(new_aircraft, attributes[0]);
    set_aircraft_manufacturer(new_aircraft, attributes[1]);
    set_aircraft_model(new_aircraft, attributes[2]);
    set_aircraft_year(new_aircraft,year);
    set_aircraft_capacity(new_aircraft,atoi(attributes[4]));
    set_aircraft_range(new_aircraft,atoi(attributes[5]));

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

int get_aircraft_year(Aircraft* aircraft){
    return atoi(get_datetime_value(aircraft->year));
}

int get_aircraft_capacity(Aircraft* aircraft){
    return aircraft->capacity;
}

int get_aircraft_range(Aircraft* aircraft){
    return aircraft->range;
}

int get_aircraft_q2_flight_count(Aircraft* aircraft){
    return aircraft->q2_flight_count;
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

void set_aircraft_year(Aircraft* aircraft, Datetime* year){
    aircraft->year = year;
}

void set_aircraft_capacity(Aircraft* aircraft, int capacity){
    aircraft->capacity=capacity;
}

void set_aircraft_range(Aircraft* aircraft, int range){
    aircraft->range=range;
}

void set_aircraft_q2_flight_count(Aircraft* aircraft, int q2_flight_count){
    aircraft->q2_flight_count=q2_flight_count;
}

void inc_q2_flight_count(Aircraft* aircraft){
    aircraft->q2_flight_count++;
}

/* DESTROY */

void destroy_aircraft(Aircraft* aircraft){
    free((void*)aircraft->identifier);
    free((void*)aircraft->manufacturer);
    free((void*)aircraft->model);
    destroy_datetime(aircraft->year);

    free(aircraft);
}
