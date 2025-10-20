#include "../include/date.h"

//date and time, in the format yyyy - mm - dd hh : mm.
typedef struct datetime{
	const char* value;
	DateTimeType type;
}Datetime;

typedef enum dateTimeType{
	DATE, DATETIME, YEAR
}DateTimeType;

int setDateTime(Datetime* datetime, char* value, DateTimeType type){
	int len = strlen(value);

	if (type == YEAR){
		if(len != 4) return 1;
		
		int r=0;
		for (int i=0; i<4 && r=0; i++)
			if (value[i] < '0' || value[i] > '9') r=1;
		if (r==1) return 1;
		
		int year = string2Int(value, 4);
		
		int currentTime = time(NULL);
		struct tm *t = localtime(&currentTime);
		if (year > t->tm_year + 1900) return 1;
	}else if(type==DATE){
		if(len != 8) return 1;

		int r=0;
		for (int i=0; i<8 && r=0; i++)
			if (value[i] < '0' || value[i] > '9') r=1;
		if (r==1) return 1;

		int day = string2Int(value[6], 2);
		int month = getMonth(value[4], 2);
		int year = getYear(value, 4);

		if (day < 1 || day > 31) return 1;
		if (month < 1 || month > 12) return 1;

		int currentTime = time(NULL);
		struct tm *t = localtime(&currentTime);
		if (year > t->tm_year + 1900) return 1;
		if (year == t->tm_year + 1900 && month > t->tm_mon + 1) return 1;
		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day > t->tm_mday) return 1;
	}else{
		if(len != 12) return 1;

		int r=0;
		for (int i=0; i<12 && r=0; i++)
			if (value[i] < '0' || value[i] > '9') r=1;
		if (r==1) return 1;

		int day = string2Int(value[6], 2);
		int month = string2Int(value[4], 2);
		int year = string2Int(value, 4);
		int hour = string2Int(value[8], 2);
		int minute = string2Int(value[10], 2);

		if (day < 1 || day > 31) return 1;
		if (month < 1 || month > 12) return 1;
		if (hour < 0 || hour > 23) return 1;
		if (minute < 0 || minute > 59) return 1;

		int currentTime = time(NULL);
		struct tm *t = localtime(&currentTime);
		if (year > t->tm_year + 1900) return 1;
		if (year == t->tm_year + 1900 && month > t->tm_mon + 1) return 1;
		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day > t->tm_mday) return 1;
		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day == t->tm_mday && hour > t->tm_hour) return 1;
		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day == t->tm_mday && hour == t->tm_hour && minute > t->tm_min) return 1;
	}

	datetime->value = malloc(sizeof(char)*len);
	strcpy(datetime->value, date);
	datetime->type = type;
	return 0;
}

int getDatetime(Datetime datetime, char* r){
	if (datetime.type != DATETIME) return 1;
	
	r = malloc(sizeof(char)*23);

	strncpy(r, datetime.value, 4);
	strcpy(r[4], " − ");
	strncpy(r[7], datetime.value[4], 2);
	strcpy(r[9], " − ");
	strncpy(r[12], datetime.value[6], 2);
	strcpy(r[14], " ");
	strncpy(r[15], datetime.value[8], 2);
	strcpy(r[17], " - ");
	strncpy(r[19], datetime.value[10], 2);
	strcpy(r[22], "\0");

	return 0;
}

int getDate(Datetime datetime, char* r){
	if (datetime.type == YEAR) return 1;

	r = malloc(sizeof(char)*15);

	strncpy(r, datetime.value, 4);
	strcpy(r[4], " − ");
	strncpy(r[7], datetime.value[4], 2);
	strcpy(r[9], " − ");
	strncpy(r[12], datetime.value[6], 2);
	strcpy(r[14], "\0");

	return 0;
}

int getTime(Datetime datetime, char* r){
	if (datetime.type != DATETIME) return 1;
	
	r = malloc(sizeof(char)*8);

	strncpy(r, datetime.value[8], 2);
	strcpy(r[2], " : ");
	strncpy(r[5], datetime.value[10], 2);
	strcpy(r[7], "\0");

	return 0;
}

int getYear(Datetime datetime){
	return string2Int(datetime.value, 4);
}

int getMonth(Datetime datetime){
	if (datetime.type == YEAR) return NULL;
	return string2Int(datetime.value[4], 2);
}

int getDay(Datetime datetime){
	if (datetime.type == YEAR) return NULL;
	return string2Int(datetime.value[6], 2);
}

int getHour(Datetime datetime){
	if (datetime.type != DATETIME) return NULL;
	return string2Int(datetime.value[8], 2);
}

int getMinute(Datetime datetime){
	if (datetime.type != DATETIME) return NULL;
	return string2Int(datetime.value[10], 2);
}
