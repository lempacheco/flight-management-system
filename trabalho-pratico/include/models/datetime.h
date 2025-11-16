#ifndef DATETIME_H
#define DATETIME_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum dateTimeTypes{
	DATE, DATETIME, YEAR
}DateTimeTypes;

typedef struct datetime Datetime;

Datetime* initialize_datetime();
Datetime* create_datetime(const char*, DateTimeTypes);

/* SETTERS */
void set_datetime_value(Datetime*, const char*);
void set_datetime_type(Datetime*, DateTimeTypes);

/* GETTERS */
const char* get_datetime_value(Datetime*);
DateTimeTypes get_datetime_type(Datetime*);

/* DESTROY */
void destroy_datetime(Datetime*);

void print_datetime_value(Datetime*);

/* HELPERS */
int datetime_cmp(Datetime*, Datetime*);//returns 1 if d1 is more recent, 2 if d2 is more recent and 0 if they're the same and -1 if an error ocurred
int get_year(Datetime*);
int get_month(Datetime*);
int get_day(Datetime*);
int get_hour(Datetime*);
int get_minute(Datetime*);

#endif
