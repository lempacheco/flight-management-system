#include "../../include/models/flight.h"

typedef struct flight{
    char flight_id[9];
    Datetime* departure;
    Datetime* actual_departure;
    Datetime* arrival;
    Datetime* actual_arrival;
    int gate;
    FlightStatus status;
    char origin[4];
    char destination[4];
    char aircraft[9];
    const char* airline;
    const char* tracking_url;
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
    Datetime* departure = create_datetime(attributes[1], DATETIME);
    Datetime* arrival = create_datetime(attributes[3], DATETIME);

    Datetime* actual_departure = NULL;
    Datetime* actual_arrival = NULL;
    if (status != CANCELLED){
        actual_departure = create_datetime(attributes[2], DATETIME);
        actual_arrival   = create_datetime(attributes[4], DATETIME);
    }

    set_flight_id(new_flight, attributes[0]);
	set_flight_departure(new_flight, departure);
	set_flight_actual_departure(new_flight, actual_departure);
	set_flight_arrival(new_flight, arrival);
	set_flight_actual_arrival(new_flight, actual_arrival);
	set_flight_gate(new_flight, gate);
	set_flight_status(new_flight, status);
	set_flight_origin(new_flight, attributes[7]);
	set_flight_destination(new_flight, attributes[8]);
	set_flight_aircraft(new_flight, attributes[9]);
	// set_flight_airline(new_flight, attributes[10]);
	// set_flight_tracking_url(new_flight, attributes[11]); -- eliminar

	return new_flight;
}

/* SETTERS */

void set_flight_id(Flight* flight, char id[]){
    snprintf(flight->flight_id, 9, "%s", id);
}

void set_flight_departure(Flight* flight, Datetime* departure){
    flight->departure = departure;
}

void set_flight_actual_departure(Flight* flight, Datetime* actual_departure){
    flight->actual_departure = actual_departure;
}

void set_flight_arrival(Flight* flight, Datetime* arrival){
    flight->arrival = arrival;
}

void set_flight_actual_arrival(Flight* flight, Datetime* actual_arrival){
    flight->actual_arrival = actual_arrival;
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

Datetime* get_flight_departure(Flight* flight){
    return flight->departure;
}

Datetime* get_flight_actual_departure(Flight* flight){
    return flight->actual_departure;
}

Datetime* get_flight_arrival(Flight* flight){
    return flight->arrival;
}

Datetime* get_flight_actual_arrival(Flight* flight){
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
    destroy_datetime(flight->departure);
    if (flight->actual_departure) destroy_datetime(flight->actual_departure);
    destroy_datetime(flight->arrival);
    if (flight->actual_arrival) destroy_datetime(flight->actual_arrival);
	free((void*)flight->airline);
	//free((void*)flight->tracking_url);

	free(flight);
}

void print_flight(Flight* flight){
    printf("%s; %d; %d; %s; %s; %s; %s; %s", flight->flight_id, flight->gate, flight->status, flight->origin, flight->destination, flight->aircraft, flight->airline, flight->tracking_url);
    print_datetime_value(flight->departure);
    print_datetime_value(flight->actual_departure);
    print_datetime_value(flight->arrival);
    print_datetime_value(flight->actual_arrival);
    printf("\n");
}
