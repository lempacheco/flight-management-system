#ifndef DATE_H
#define DATE_H

#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "utils.h"

typedef enum dateTimeType{
	DATE, DATETIME, YEAR
}DateTimeType;

//date and time, in the format yyyy - mm - dd hh : mm.
typedef struct datetime{
	const char* value;
	DateTimeType type;
}Datetime;

int setDatetime(Datetime*, char*, char*, enum dateTimeType);
int getDatetime(Datetime, char*);
int getDate(Datetime, char*);
int getTime(Datetime, char*);
int getYear(Datetime);
int getMonth(Datetime);
int getDay(Datetime);
int getHour(Datetime);
int getMinute(Datetime);

#endif
