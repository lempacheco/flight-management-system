#include "../../include/validations/datetime_validation.h"

int validate_datetime_value(char* value){
    //validate length
	int len = strlen(value);
	DateTimeTypes type;
	if (len == 4) type = YEAR;
	else if (len == 14) type = DATE;
	else if (len == 22) type = DATETIME;
	else return 0;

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
	time_t current_time = time(NULL);
	struct tm *t = localtime(&current_time);

	int year, month, day, hour, minute;
	year = atoi(value);
	if (year > t->tm_year + 1900) return 0;

	if (type!=YEAR){
		month = atoi(value+7);
		day = atoi(value+12);

		if (month < 1 || month > 12) return 0;
		if (day < 1 || day > 31) return 0;

		if (year == t->tm_year + 1900 && month > t->tm_mon + 1) return 0;
		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day > t->tm_mday) return 0;
	}
	if (type==DATETIME){
		hour = atoi(value+15);
		minute = atoi(value+20);

		if (hour < 0 || hour > 23) return 0;
		if (minute < 0 || minute > 59) return 0;

		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day == t->tm_mday && hour > t->tm_hour) return 0;
		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day == t->tm_mday && hour == t->tm_hour && minute > t->tm_min) return 0;
	}

	return 1;
}
