#ifndef AERONAVES_H
#define AERONAVES_H

#include "datetime.h"

typedef struct aircraft Aircraft;

Aircraft* initialize_aircraft();
Aircraft* create_aircraft(const char*,
						  const char*,
						  const char*,
						  Datetime*,
						  int,
						  int
						 );


/* GETTERS */

const char* get_aircraft_identifier(Aircraft*);
const char* get_aircraft_manufacturer(Aircraft*);
const char* get_aircraft_model(Aircraft*);
int get_aircraft_year(Aircraft*);
int get_aircraft_capacity(Aircraft*);
int get_aircraft_range(Aircraft*);

/* SETTERS */

void set_aircraft_identifier(Aircraft*, const char*);
void set_aircraft_manufacturer(Aircraft*, const char*);
void set_aircraft_model(Aircraft*, const char*);
void set_aircraft_year (Aircraft*, Datetime*);
void set_aircraft_capacity(Aircraft*, int);
void set_aircraft_range(Aircraft*, int);

/* DESTROY */

void destroy_aircraft(Aircraft*);

#endif
