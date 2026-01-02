#include "../../include/models/datetime.h"

typedef struct datetime{
	const char* value;
	DateTimeTypes type;
}Datetime;

Datetime* initialize_datetime(){
	Datetime* datetime = malloc(sizeof(struct datetime));

	datetime->value = NULL;
	datetime->type = -1;
	return datetime;
}

Datetime* create_datetime(const char* value, DateTimeTypes type){
    Datetime* new_datetime = initialize_datetime();
	set_datetime_value(new_datetime, value);
	set_datetime_type(new_datetime, type);

	return new_datetime;
}

/* SETTERS */

void set_datetime_value(Datetime* datetime, const char* n_value){
	free((void*)datetime->value);
	datetime->value = strdup(n_value);
}

void set_datetime_type(Datetime* datetime, DateTimeTypes n_type){
    datetime->type = n_type;
}

/* GETTERS */

const char* get_datetime_value(Datetime* datetime){
    return datetime->value;
}

DateTimeTypes get_datetime_type(Datetime* datetime){
    return datetime->type;
}

/* DESTROY */

void destroy_datetime(Datetime* datetime){
    if (datetime->value) free((void*)datetime->value);
    if (datetime) free(datetime);
}

/* HELPERS */

int get_year_from_string(const char* value){
    char temp[5];
    snprintf(temp, 5, "%s", value);
    return atoi(temp);
}

int get_year(Datetime* datetime){
    return get_year_from_string(datetime->value);
}

int get_month_from_string(const char* value){
    char temp[3];
    strncpy(temp, value+5, 2);
    temp[2] = '\0';
    return atoi(temp);
}

int get_month(Datetime* datetime){
    return get_month_from_string(datetime->value);
}

int get_day_from_string(const char* value){
    char temp[3];
    snprintf(temp, 3, "%s", value+8);
    return atoi(temp);
}

int get_day(Datetime* datetime){
    return get_day_from_string(datetime->value);
}

int get_hour_from_string(const char* value){
    char temp[3];
    snprintf(temp, 3, "%s", value+11);
    return atoi(temp);
}

int get_hour(Datetime* datetime){
    return get_hour_from_string(datetime->value);
}

int get_minute_from_string(const char* value){
    char temp[3];
    snprintf(temp, 3, "%s", value+14);
    return atoi(temp);
}

int get_minute(Datetime* datetime){
    return get_minute_from_string(datetime->value);
}

int datetime_cmp_from_string(const char* d1, const char* d2, int t1, int t2){ //returns 1 if d1 is more recent, -1 if d2 is more recent and 0 if they're the same
    if (!d1 && d2) return -1;
    else if (d1 && !d2) return 1;
    else if (!d1 && !d2) return 0;

    int year1=0, year2=0,
        month1=0, month2=0,
        day1=0, day2=0,
        hour1=0, hour2=0,
        minute1=0, minute2=0;

    year1 = get_year_from_string(d1);
    year2 = get_year_from_string(d2);

    if (year1 > year2) return 1;
    else if (year1 < year2) return -1;

    if (t1==2 || t2==2) return 0;

    month1 = get_month_from_string(d1);
    day1 = get_day_from_string(d1);
    month2 = get_month_from_string(d2);
    day2 = get_day_from_string(d2);

    if (month1 > month2) return 1;
    else if (month1 < month2) return -1;

    if (day1 > day2) return 1;
    else if (day1 < day2) return -1;

    if (t1==0 || t2==0) return 0;

    hour1 = get_hour_from_string(d1);
    minute1 = get_minute_from_string(d1);
    hour2 = get_hour_from_string(d2);
    minute2 = get_minute_from_string(d2);

    if (hour1 > hour2) return 1;
    else if (hour1 < hour2) return -1;

    if (minute1 > minute2) return 1;
    else if (minute1 < minute2) return -1;

    return 0;
}

int datetime_cmp(Datetime* d1, Datetime* d2){
    if (!d1 && d2) return -1;
    else if (d1 && !d2) return 1;
    else if (!d1 && !d2) return 0;
    else return datetime_cmp_from_string(d1->value, d2->value, d1->type, d2->type);
}

long long int datetime_to_minutes(Datetime* d){
    if (!d) return -1;

    long long int total = (long long int)get_year(d)*365*12*30*60 +
                            (long long int)get_month(d)*12*30*60 +
                            (long long int)get_day(d)*30*60 +
                            (long long int)get_hour(d)*60 +
                            (long long int)get_minute(d);

    return total;
}

int datetime_diff(Datetime* d1, Datetime* d2){
    return llabs(datetime_to_minutes(d1)-datetime_to_minutes(d2));
}

void print_datetime_value(Datetime* datetime){
    if (datetime){
        if (datetime->value)
            printf("%s %d;", datetime->value, datetime->type);
        else printf("NULL");
    }
    else printf("NULL");
}
