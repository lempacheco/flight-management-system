#include "../../include/datas.h"

#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct datetime{
	char* value;
	DateTimeTypes type;
}Datetime;

/* Datetime* newDateTime(int year, int month, int day, int hour, int minute, DateTimeTypes type){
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

	strcpy(r, sprintf(year));
	if (type != YEAR){
		strcpy(r+4, " - ");
		strcpy(r+7, sprintf(month));
		strcpy(r+9, " - ");
		strcpy(r+12,sprintf(day));
	}
	if (type == DATETIME){
		strcpy(r+14, " ");
		strcpy(r+15,snprintf(hour));
		strcpy(r+17, " : ");
		strcpy(r+20,snprintf(minute));
	}
	r[len-1] = '\0';

	datetime->value = strdup(r);

	datetime->type = type;

	return datetime;
} */

/* const char* getDatetime(Datetime* datetime){
	if (datetime->type != DATETIME) return NULL;

	//characters
	int i, r=1;
	for (i=0; i<len && r; i++){
		if ((i>=0 && i<4) || (i>=7 && i<9) || (i>=12 && i<14) || (i>=15 && i<17) || (i>=20 && i<22)){
			if (value[i] < '0' || value[i] > '9') r=0;
		}
		else if (i==4 || i==6 || i==9 || i==11 || i==14 || i==17 || i==19){
			if (value[i] != ' ') r=0;
		}
		else if (i==5 || i==10){
			if (value[i] != '-') r=0;
		}
		else if (i==18){
			if (value[i] != ':') r=0;
		}
	}
	if (!r) return 0;

	//null character
	if (value[len] != '\0') return 0;

	//get values as integers; verify if the values are in the right intervals and if the date is inferior to the current date
	time_t currentTime = time(NULL);
	struct tm *t = localtime(&currentTime);

	int year, month, day, hour, minute;
	year = string2Int(value, 4);
	if (year > t->tm_year + 1900) return 0;

	if (type!=YEAR){
		month = string2Int(value+7, 2);
		day = string2Int(value+12, 2);

		if (month < 1 || month > 12) return 0;
		if (day < 1 || day > 31) return 0;

		if (year == t->tm_year + 1900 && month > t->tm_mon + 1) return 0;
		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day > t->tm_mday) return 0;
	}
	if (type==DATETIME){
		hour = string2Int(value+15, 2);
		minute = string2Int(value+20, 2);

		if (hour < 0 || hour > 23) return 0;
		if (minute < 0 || minute > 59) return 0;

		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day == t->tm_mday && hour > t->tm_hour) return 0;
		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day == t->tm_mday && hour == t->tm_hour && minute > t->tm_min) return 0;
	}

	return 1;
}

void setDatetimeValue(Datetime* datetime, char* nValue){
	if (validateDatetimeValue(nValue, datetime->type)){
		free(datetime->value);
		datetime->value = strdup(nValue);
	}
}

char* getDatetimeValue(Datetime* datetime){
	return datetime->value;
}

void setYear(Datetime* datetime, int nYear){
	char* temp = strdup(datetime->value);
	free(datetime->value);
	strncpy(temp, int2String(nYear,4), 4);
	datetime->value = strdup(temp);
	free(temp);
}

int getYear(Datetime* datetime){
	return atoi(datetime->value);
}

void setMonth(Datetime* datetime, int nMonth){
	if (datetime->type == YEAR) return;

	char* temp = strdup(datetime->value);
	free(datetime->value);
	strncpy(temp+7, int2String(nMonth,2), 2);
	datetime->value = strdup(temp);
	free(temp);
}

int getMonth(Datetime* datetime){
	if (datetime->type == YEAR) return -1;
	return atoi(datetime->value+4);
}

void setDay(Datetime* datetime, int nDay){
	if (datetime->type == YEAR) return;

	char* temp = strdup(datetime->value);
	free(datetime->value);
	strncpy(temp+12, int2String(nDay,2), 2);
	datetime->value = strdup(temp);
	free(temp);
}

int getDay(Datetime* datetime){
	if (datetime->type == YEAR) return -1;
	return atoi(datetime->value+6);
}

void setHour(Datetime* datetime, int nHour){
	if (datetime->type != DATETIME) return;

	char* temp = strdup(datetime->value);
	free(datetime->value);
	strncpy(temp+15, int2String(nHour,2), 2);
	datetime->value = strdup(temp);
	free(temp);
}

int getHour(Datetime* datetime){
	if (datetime->type != DATETIME) return -1;
	return atoi(datetime->value+8);
}

void setMinute(Datetime* datetime, int nMinute){
	if (datetime->type != DATETIME) return;

	char* temp = strdup(datetime->value);
	free(datetime->value);
	strncpy(temp+20, int2String(nMinute,2), 2);
	datetime->value = strdup(temp);
	free(temp);
}

int getMinute(Datetime* datetime){
	if (datetime->type != DATETIME) return -1;
	return atoi(datetime->value+10);
}
 */
