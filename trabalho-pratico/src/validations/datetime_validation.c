#include "../../include/validations/datetime_validation.h"

int validate_datetime_value(char* value, char* type){
    //validate length
	int len = strlen(value);
	if (len != 4 && (strcmp(type, "year")==0)) return 0;
	else if (len != 10 && (strcmp(type, "date")==0)) return 0;
	else if (len != 16 && (strcmp(type, "datetime")==0)) return 0;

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

	year = get_year_from_string(value);

	if (year > t->tm_year + 1900) r=0;

	if ((strcmp(type, "year")!=0)){
    	month = get_month_from_string(value);
    	day = get_day_from_string(value);

		if (month < 1 || month > 12) r=0;
		if (day < 1 || day > 31) r=0;

		if (year == t->tm_year + 1900 && month > t->tm_mon + 1) r=0;
		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day > t->tm_mday) r=0;
	}
	if ((strcmp(type, "datetime")==0)){
    	hour = get_hour_from_string(value);
    	minute = get_minute_from_string(value);

		if (hour < 0 || hour > 23) r=0;
		if (minute < 0 || minute > 59) r=0;

		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day == t->tm_mday && hour > t->tm_hour) r=0;
		if (year == t->tm_year + 1900 && month == t->tm_mon + 1 && day == t->tm_mday && hour == t->tm_hour && minute > t->tm_min) r=0;
	}

	return r;
}
