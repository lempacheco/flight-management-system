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

Datetime* newDatetime(int year, int, int day, int hour, int minute, DateTimeTypes type); //use -1 for fields you don't wish to use
const char* getDatetime(Datetime* datetime);
const char* getDate(Datetime* datetime);
int getYear(Datetime* datetime);
int getMonth(Datetime* datetime); //returns -1 if not set
int getDay(Datetime* datetime); //returns -1 if not set
int getHour(Datetime* datetime); //returns -1 if not set
int getMinute(Datetime* datetime); //returns -1 if not set

#endif
