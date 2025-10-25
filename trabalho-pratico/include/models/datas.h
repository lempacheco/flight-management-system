#ifndef DATAS_H
#define DATAS_H

#include <stdlib.h>
#include <string.h>

typedef enum dateTimeTypes{
	DATE, DATETIME, YEAR
}DateTimeTypes;

typedef struct datetime Datetime;

Datetime* initialize_datetime();
Datetime* create_datetime(char*, DateTimeTypes);
void set_datetime_value(Datetime*, char*);
void set_datetime_type(Datetime*, DateTimeTypes);
char* get_datetime_value(Datetime*);
DateTimeTypes get_datetime_type(Datetime*);

#endif
