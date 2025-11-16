#ifndef FLIGHT_H
#define FLIGHT_H

#include "datetime.h"

typedef enum flightStatus{
    ON_TIME,
    DELAYED,
    CANCELLED
}FlightStatus;

typedef struct flight Flight;

Flight* initialize_flight();
Flight* create_flight(char[], Datetime*, Datetime*, Datetime*, Datetime*, int, FlightStatus, char[], char[], char[], const char*, const char*);

/* SETTERS */

void set_flight_id(Flight*, char[]);
void set_flight_departure(Flight*, Datetime*);
void set_flight_actual_departure(Flight*, Datetime*);
void set_flight_arrival(Flight*, Datetime*);
void set_flight_actual_arrival(Flight*, Datetime*);
void set_flight_gate(Flight*, int);
void set_flight_status(Flight*, FlightStatus);
void set_flight_origin(Flight*, char[]);
void set_flight_destination(Flight*, char[]);
void set_flight_aircraft(Flight*, char[]);
void set_flight_airline(Flight*, const char*);
void set_flight_tracking_url(Flight*, const char*);

/* GETTERS */

char* get_flight_id(Flight*);
Datetime* get_flight_departure(Flight*);
Datetime* get_flight_actual_departure(Flight*);
Datetime* get_flight_arrival(Flight*);
Datetime* get_flight_actual_arrival(Flight*);
int get_flight_gate(Flight*);
FlightStatus get_flight_status(Flight*);
char* get_flight_origin(Flight*);
char* get_flight_destination(Flight*);
const char* get_flight_aircraft(Flight*);
const char* get_flight_airline(Flight*);
const char* get_flight_tracking_url(Flight*);

/* DESTROY */
void destroy_flight(Flight*);

void print_flight(Flight*);

#endif
