#include "../../include/models/datas.h"

typedef struct datetime{
	char* value;
	DateTimeTypes type;
}Datetime;

Datetime* initialize_datetime(){
	Datetime* datetime = malloc(sizeof(struct datetime));
	datetime->value = NULL;
	datetime->type = -1;
	return datetime;
}

Datetime* create_datetime(char* value, DateTimeTypes type){
    Datetime* new_datetime = initialize_datetime();

	set_datetime_value(new_datetime, value);
	set_datetime_type(new_datetime, type);

	return new_datetime;
}

/* SETTERS */

void set_datetime_value(Datetime* datetime, char* n_value){
	free(datetime->value);
	datetime->value = strdup(n_value);
}

void set_datetime_type(Datetime* datetime, DateTimeTypes n_type){
    datetime->type = n_type;
}

/* GETTERS */

char* get_datetime_value(Datetime* datetime){
    return datetime->value;
}

DateTimeTypes get_datetime_type(Datetime* datetime){
    return datetime->type;
}

/* DESTROY */
void destroy_datetime(Datetime* datetime){
    if (datetime->value) free(datetime->value);
    if (datetime) free(datetime);
}

/* HELPERS */
int get_year(Datetime* datetime){
    char temp[5];
    strncpy(temp, datetime->value, 4);
    temp[4] = '\0';
    return atoi(temp);
}

int get_month(Datetime* datetime){
    char temp[3];
    strncpy(temp, datetime->value+5, 2);
    temp[2] = '\0';
    return atoi(temp);
}

int get_day(Datetime* datetime){
    char temp[3];
    strncpy(temp, datetime->value+8, 2);
    temp[2] = '\0';
    return atoi(temp);
}

int get_hour(Datetime* datetime){
    char temp[3];
    strncpy(temp, datetime->value+11, 2);
    temp[2] = '\0';
    return atoi(temp);
}

int get_minute(Datetime* datetime){
    char temp[3];
    strncpy(temp, datetime->value+14, 2);
    temp[2] = '\0';
    return atoi(temp);
}

int datetime_cmp(Datetime* d1, Datetime* d2){//returns 1 if d1 is more recent, 2 if d2 is more recent and 0 if they're the same and -1 if an error ocurred
    if (d1 == NULL || d2 == NULL) return -1;
    if (d1->type != d2->type) return -1;
    DateTimeTypes type = d1->type;
    int year1=0, year2=0,
        month1=0, month2=0,
        day1=0, day2=0,
        hour1=0, hour2=0,
        minute1=0, minute2=0;

    year1 = get_year(d1);
    year2 = get_year(d2);

    if(type != YEAR){
        month1 = get_month(d1);
        month2 = get_month(d2);

        day1 = get_day(d1);
        day2 = get_day(d2);
    }

    if (type == DATETIME){
        hour1 = get_hour(d1);
        hour2 = get_hour(d2);

        minute1 = get_minute(d1);
        minute2 = get_minute(d2);
    }

    if (year1 > year2) return 1;
    else if (year1 < year2) return 2;

    if (type == YEAR) return 0;

    if (month1 > month2) return 1;
    else if (month1 < month2) return 2;

    if (day1 > day2) return 1;
    else if (day1 < day2) return 2;

    if (type == DATE) return 0;

    if (hour1 > hour2) return 1;
    else if (hour1 < hour2) return 2;

    if (minute1 > minute2) return 1;
    else if (minute1 < minute2) return 2;

    return 0;
}

void print_datetime_value(Datetime* datetime){
    if (datetime){
        if (datetime->value)
            printf("%s %d;", datetime->value, datetime->type);
            else printf("NULL");
    }
    else printf("NULL");
}
