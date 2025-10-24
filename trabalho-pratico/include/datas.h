#ifndef DATAS_H
#define DATAS_H

#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "utils.h"

typedef enum dateTimeTypes{
	DATE, DATETIME, YEAR
}DateTimeTypes;

typedef struct datetime Datetime; //date and time, in the format yyyy - mm - dd hh : mm.

Datetime* newDatetime(char*, DateTimeTypes);
int validateDatetimeValue(char*, DateTimeTypes);
void setDatetimeValue(Datetime*, char*);
char* getDatetimeValue(Datetime*);
void setYear(Datetime*, int);
int getYear(Datetime*);
void setMonth(Datetime*, int);
int getMonth(Datetime*); //returns -1 if not set
void setDay(Datetime*, int);
int getDay(Datetime*); //returns -1 if not set
void setHour(Datetime*, int);
int getHour(Datetime*); //returns -1 if not set
void setMinute(Datetime*, int);
int getMinute(Datetime*); //returns -1 if not set

#endif
