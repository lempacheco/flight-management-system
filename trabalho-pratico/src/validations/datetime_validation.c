#include "../../include/validations/datetime_validation.h"

int validate_datetime_value(char value[]){
    //validate length
	int len = strlen(value);
	if (len != 4 && len!= 10 && len !=16) return 0;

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
	/* Datetime* d = create_datetime(value, type); */

	time_t current_time = time(NULL);
	struct tm *t = localtime(&current_time);

	int year, month=0, day=0, hour=0, minute=0;

	year = get_year(value);

	if (year > t->tm_year + 1900) r=0;

	if (len!=4){
    	month = get_month(value);
    	day = get_day(value);

		if (month < 1 || month > 12) r=0;
		if (day < 1 || day > 31) r=0;

		if (year == t->tm_year + 1900 && month > t->tm_mon + 1) r=0;
		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day > t->tm_mday) r=0;
	}
	if (len==16){
    	hour = get_hour(value);
    	minute = get_minute(value);

		if (hour < 0 || hour > 23) r=0;
		if (minute < 0 || minute > 59) r=0;

		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day == t->tm_mday && hour > t->tm_hour) r=0;
		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day == t->tm_mday && hour == t->tm_hour && minute > t->tm_min) r=0;
	}

	return r;
}
