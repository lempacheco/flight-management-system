#include "../../include/models/aeronaves.h"

typedef struct aircraft {
	const char* identifier;
	const char* manufacturer;
	const char* model;
	Datetime* year;
	int capacity;
	int range;
} Aircraft;

Aircraft* initialize_aircraft(){
    Aircraft* aircraft= malloc(sizeof(Aircraft));
    if (!aircraft) return NULL;

    aircraft->identifier = NULL;
    aircraft->manufacturer = NULL;
    aircraft->model = NULL;

    return aircraft;
}

Aircraft* create_aircraft(const char* identifier,
                          const char* manufacturer,
                          const char* model,
                          Datetime* year,
                          int capacity,
                          int range){
    Aircraft* new_aircraft = initialize_aircraft();

    set_aircraft_identifier(new_aircraft, identifier);
    set_aircraft_manufacturer(new_aircraft, manufacturer);
    set_aircraft_model(new_aircraft, model);
    set_aircraft_year(new_aircraft,year);
    set_aircraft_capacity(new_aircraft,capacity);
    set_aircraft_range(new_aircraft,range);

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

/* DESTROY */

void destroy_aircraft(Aircraft* aircraft){
    free((void*)aircraft->identifier);
    free((void*)aircraft->manufacturer);
    free((void*)aircraft->model);
    destroy_datetime(aircraft->year);

    free(aircraft);
}

/* MAIN TESTES */
/*
int main(){
    Datetime* date_time_init = new_datetime(1111,-1,-1,-1,-1,YEAR);
	Aircraft* aircraft = new_aircraft("111111", "aaaaaa", "11111111", dateTimeInit, 100, 5);
	char* identifier = get_aircraft_identifier(aircraft);
	const char* manufacturer = get_aircraft_manufacturer(aircraft);
	const char* model = get_aircraft_model(aircraft);
	Datetime* year = get_aircraft_year(aircraft);
	int capacity = get_aircraft_capacity(aircraft);
	int range = get_aircraft_range(aircraft);

	printf("Identifier: %s\nManufaturer: %s\nModel: %s\nYear: %s\n%s\nCapacity: %d\nRange:%d\n", identifier, manufacturer, model, date_time_init->value, date_time_init->datetype, capacity, range);
	printf("\n");

    Datetime* date_time_set= new_date_time(2222,-1,-1,-1,-1,YEAR);
	set_aircraft_identifier(aircraft, "222222");
	set_aircraft_manufacturer(aircraft, "bbbbbb");
	set_aircraft_model(aircraft, "22222222");
	set_aircraft_year(aircraft, dateTimeSet);
    set_aircraft_capacity(aircraft, 200);
	set_aircraft_range(aircraft, 10);

    Datetime* date_time_get=getAircraftYear(aircraft);

	printf("Identifier: %s\nManufaturer: %s\nModel: %s\nYear: %s\n%s\nCapacity: %d\nRange: %d\n", get_aircraft_identifier(aircraft), get_aircraft_manufacturer(aircraft), get_aircraft_model(aircraft), date_time_get->value, date_time_get->datetype, get_aircraft_capacity(aircraft), get_aircraft_range(aircraft));

	destroy_aircraft(aircraft);

	return 0;
}
 */