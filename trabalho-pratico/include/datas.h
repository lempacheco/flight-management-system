#ifndef DATAS_H
#define DATAS_H

#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "utils.h"

typedef enum dateTimeTypes{
	DATE, DATETIME, YEAR
}DateTimeTypes;

//date and time, in the format yyyy - mm - dd hh : mm.
typedef struct datetime{
	char* value;
	DateTimeType type;
}Datetime;

int setDatetime(Datetime*, const char*, DateTimeTypes);
int getDatetime(Datetime, char*);
int getDate(Datetime, char*);
int getTime(Datetime, char*);
int getYear(Datetime);
int getMonth(Datetime);
int getDay(Datetime);
int getHour(Datetime);
int getMinute(Datetime);

#endif
