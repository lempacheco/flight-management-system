#include "../include/datas.h"

typedef struct datetime{
	const char* value;
	DateTimeTypes type;
}Datetime;

Datetime* newDateTime(int year, int month, int day, int hour, int minute, DateTimeTypes type){
	time_t currentTime = time(NULL);
	struct tm *t = localtime(&currentTime);
	
	if (year > t->tm_year + 1900) return NULL;
	
	if (type != YEAR){
		if (month < 1 || month > 12) return NULL;
		if (day < 1 || day > 31) return NULL;

		if (year == t->tm_year + 1900 && month > t->tm_mon + 1) return NULL;
		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day > t->tm_mday) return NULL;
	}
	if (type==DATETIME){
		if (hour < 0 || hour > 23) return NULL;
		if (minute < 0 || minute > 59) return NULL;

		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day == t->tm_mday && hour > t->tm_hour) return NULL;
		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day == t->tm_mday && hour == t->tm_hour && minute > t->tm_min) return NULL;
	}
	
	Datetime* datetime = malloc(sizeof(struct datetime));
	
	int len;
	if (type == YEAR) len = 5;
	else if (type == DATE) len = 15;
	else len = 23;

	char* r = malloc(sizeof(char)*len);

	strcpy(r, int2String(year, 4));
	if (type != YEAR){
		strcpy(r+4, " - ");
		strcpy(r+7, int2String(month, 2));
		strcpy(r+9, " - ");
		strcpy(r+12, int2String(day, 2));
	}
	if (type == DATETIME){
		strcpy(r+14, " ");
		strcpy(r+15, int2String(hour, 2));
		strcpy(r+17, " : ");
		strcpy(r+20, int2String(minute, 2));
	}
	r[len-1] = '\0';

	datetime->value = strdup(r);

	datetime->type = type;

	return datetime;
}

const char* getDatetime(Datetime* datetime){
	if (datetime->type != DATETIME) return NULL;

	return datetime->value;
}

const char* getDate(Datetime* datetime){
	if (datetime->type != DATE) return NULL;
	
	return datetime->value;
}

int getYear(Datetime* datetime){
	return string2Int(datetime->value, 4);
}

int getMonth(Datetime* datetime){
	if (datetime->type == YEAR) return -1;
	return string2Int(datetime->value+4, 2);
}

int getDay(Datetime* datetime){
	if (datetime->type == YEAR) return -1;
	return string2Int(datetime->value+6, 2);
}

int getHour(Datetime* datetime){
	if (datetime->type != DATETIME) return -1;
	return string2Int(datetime->value+8, 2);
}

int getMinute(Datetime* datetime){
	if (datetime->type != DATETIME) return -1;
	return string2Int(datetime->value+10, 2);
}


