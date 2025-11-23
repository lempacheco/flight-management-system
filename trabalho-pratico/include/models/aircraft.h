#ifndef AIRCRAFT_H
#define AIRCRAFT_H

#include "datetime.h"
#include "../../include/validations/aircraft_validation.h"

typedef struct aircraft Aircraft;

Aircraft* initialize_aircraft();
Aircraft* create_aircraft(char** attributes, int size_attributes);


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
