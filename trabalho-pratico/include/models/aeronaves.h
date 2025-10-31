#ifndef AERONAVES_H
#define AERONAVES_H

#include "datas.h"

typedef struct aircraft Aircraft;

Aircraft* init_aircraft();
Aircraft* create_aircraft(char* identifier,
						  char* manufacturer,
						  char* model,
						  Datetime* year,
						  int capacity,
						  int range
						 );


/* GETTERS */

char* get_aircraft_identifier(Aircraft* aircraft);
char* get_aircraft_manufacturer(Aircraft* aircraft);
char* get_aircraft_model(Aircraft* aircraft);
int get_aircraft_year(Aircraft* aircraft);
int get_aircraft_capacity(Aircraft* aircraft);
int get_aircraft_range(Aircraft* aircraft);

/* SETTERS */

void set_aircraft_identifier(Aircraft* aircraft, char* identifier);
void set_aircraft_manufacturer(Aircraft* aircraft, char* manufacturer);
void set_aircraft_model(Aircraft* aircraft, char* model);
void set_aircraft_year (Aircraft* aircraft, Datetime* year);
void set_aircraft_capacity(Aircraft* aircraft, int capacity);
void set_aircraft_range(Aircraft* aircraft, int range);

/* DESTROY */

void destroy_aircraft(Aircraft* aircraft);

#endif
