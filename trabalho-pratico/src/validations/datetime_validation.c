#include "../../include/validations/datetime_validation.h"

int validate_datetime_value(char* value, DateTimeTypes type){
    //validate length
	int len = strlen(value);
	if (len != 4 && type == YEAR) return 0;
	else if (len != 10 && type == DATE) return 0;
	else if (len != 16 && type == DATETIME) return 0;

	//characters
	int i, r=1;
	for (i=0; i<len && r; i++){
		if ((i>=0 && i<=3) || (i>=5 && i<=6) || (i>=8 && i<=9) || (i>=11 && i<=12) || (i>=14 && i<=15)){
			if (value[i] < '0' || value[i] > '9') r=0;
		}
		else if (i==10){
			if (value[i] != ' ') r=0;
		}
		else if (i==4 || i==7){
			if (value[i] != '-') r=0;
		}
		else if (i==13){
			if (value[i] != ':') r=0;
		}
	}
	if (!r) return 0;

	//null character
	if (value[len] != '\0') return 0;

	//get values as integers; verify if the values are in the right intervals and if the date is inferior to the current date
	Datetime* d = create_datetime(value, type);

	time_t current_time = time(NULL);
	struct tm *t = localtime(&current_time);

	int year, month, day, hour, minute;
	year = get_hour(d);
	if (year > t->tm_year + 1900) r=0;

	if (type!=YEAR){
		month = get_month(d);
		day = get_day(d);

		if (month < 1 || month > 12) r=0;
		if (day < 1 || day > 31) r=0;

		if (year == t->tm_year + 1900 && month > t->tm_mon + 1) r=0;
		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day > t->tm_mday) r=0;
	}
	if (type==DATETIME){
		hour = get_hour(d);
		minute = get_minute(d);

		if (hour < 0 || hour > 23) r=0;
		if (minute < 0 || minute > 59) r=0;

		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day == t->tm_mday && hour > t->tm_hour) r=0;
		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day == t->tm_mday && hour == t->tm_hour && minute > t->tm_min) r=0;
	}

	destroy_datetime(d);
	return r;
}
