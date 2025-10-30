#ifndef DATAS_H
#define DATAS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum dateTimeTypes{
	DATE, DATETIME, YEAR
}DateTimeTypes;

typedef struct datetime Datetime;

Datetime* initialize_datetime();
Datetime* create_datetime(char*, DateTimeTypes);

/* SETTERS */
void set_datetime_value(Datetime*, char*);
void set_datetime_type(Datetime*, DateTimeTypes);

/* GETTERS */
char* get_datetime_value(Datetime*);
DateTimeTypes get_datetime_type(Datetime*);

/* DESTROY */
void destroy_datetime(Datetime*);

#endif
