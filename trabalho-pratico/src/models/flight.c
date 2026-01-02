#include "../../include/models/flight.h"

typedef struct flight{
    char flight_id[9];
    char departure[17];
    char actual_departure[17];
    char arrival[17];
    char actual_arrival[17];
    int gate;
    FlightStatus status;
    char origin[4];
    char destination[4];
    char aircraft[9];
    const char* airline;
}Flight;

Flight* initialize_flight() {
    Flight *f = malloc(sizeof(Flight));
    if (!f) return NULL;
    memset(f, 0, sizeof(Flight));   // todos os ponteiros viram NULL
    return f;
}

Flight* create_flight(char **attributes){
	Flight* new_flight = initialize_flight();

	FlightStatus status;
    if (!strcmp(attributes[6], "On Time")) status=ON_TIME;
    else if (!strcmp(attributes[6], "Delayed")) status=DELAYED;
    else status=CANCELLED;

    int gate = atoi(attributes[5]);

    if (status != CANCELLED){
        set_flight_actual_departure(new_flight, attributes[2]);
        set_flight_actual_arrival(new_flight, attributes[4]);
    } else {
        set_flight_actual_departure(new_flight, "\0");
        set_flight_actual_arrival(new_flight, "\0");
    }

    set_flight_id(new_flight, attributes[0]);
	set_flight_departure(new_flight,  attributes[1]);
	set_flight_arrival(new_flight, attributes[3]);
	set_flight_gate(new_flight, gate);
	set_flight_status(new_flight, status);
	set_flight_origin(new_flight, attributes[7]);
	set_flight_destination(new_flight, attributes[8]);
	set_flight_aircraft(new_flight, attributes[9]);
	set_flight_airline(new_flight, attributes[10]);

	return new_flight;
}

/* SETTERS */

void set_flight_id(Flight* flight, char id[]){
    snprintf(flight->flight_id, 9, "%s", id);
}

void set_flight_departure(Flight* flight, char departure[]){
    snprintf(flight->departure, 17, "%s", departure);
}

void set_flight_actual_departure(Flight* flight, char actual_departure[]){
    snprintf(flight->actual_departure, 17, "%s", actual_departure);
}

void set_flight_arrival(Flight* flight, char arrival[]){
    snprintf(flight->arrival, 17, "%s", arrival);
}

void set_flight_actual_arrival(Flight* flight, char actual_arrival[]){
    snprintf(flight->actual_arrival, 17, "%s", actual_arrival);
}

void set_flight_gate(Flight* flight, int gate){
    flight->gate = gate;
}

void set_flight_status(Flight* flight, FlightStatus status){
    flight->status = status;
}

void set_flight_origin(Flight* flight, char origin[]){
    snprintf(flight->origin, 4, "%s", origin);
}

void set_flight_destination(Flight* flight, char destination[]){
    snprintf(flight->destination, 4, "%s", destination);
}

void set_flight_aircraft(Flight* flight, char aircraft[]){
    snprintf(flight->aircraft, 9, "%s", aircraft);
}

void set_flight_airline(Flight* flight, const char* airline){
    const char* temp = flight->airline;
    if (airline)
        flight->airline = strdup(airline);
    else flight->airline = NULL;
    free((void*)temp);
}

/* void set_flight_tracking_url(Flight* flight, const char* tracking_url){
    const char* temp = flight->tracking_url;
    if (tracking_url){
        flight->tracking_url = strdup(tracking_url);
    }
    else flight->tracking_url = NULL;
    free((void*)temp);
}
 */
/* GETTERS */

char* get_flight_id(Flight* flight){
    return flight->flight_id;
}

char* get_flight_departure(Flight* flight){
    return flight->departure;
}

char* get_flight_actual_departure(Flight* flight){
    return flight->actual_departure;
}

char* get_flight_arrival(Flight* flight){
    return flight->arrival;
}

char* get_flight_actual_arrival(Flight* flight){
    return flight->actual_arrival;
}

int get_flight_gate(Flight* flight){
    return flight->gate;
}

FlightStatus get_flight_status(Flight* flight){
    return flight->status;
}

char* get_flight_origin(Flight* flight){
    return flight->origin;
}

char* get_flight_destination(Flight* flight){
    return flight->destination;
}

const char* get_flight_aircraft(Flight* flight){
    return flight->aircraft;
}

const char* get_flight_airline(Flight* flight){
    return flight->airline;
}

/* const char* get_flight_tracking_url(Flight* flight){
    return flight->tracking_url;
}
 */
/* DESTROY */
void destroy_flight(Flight* flight){

	free((void*)flight->airline);


	free(flight);
}
