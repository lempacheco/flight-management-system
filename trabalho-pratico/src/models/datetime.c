#include "../../include/models/datetime.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* HELPERS */

int get_year(char value[]){
    char temp[5];
    snprintf(temp, 5, "%s", value);
    return atoi(temp);
}

int get_month(char value[]){
    if (strlen(value) == 4) return 0;

    char temp[3];
    strncpy(temp, value+5, 2);
    temp[2] = '\0';
    return atoi(temp);
}

int get_day(char value[]){
    if (strlen(value) == 4) return 0;

    char temp[3];
    snprintf(temp, 3, "%s", value+8);
    return atoi(temp);
}

int get_hour(char value[]){
    if (strlen(value) != 16) return 0;

    char temp[3];
    snprintf(temp, 3, "%s", value+11);
    return atoi(temp);
}

int get_minute(char value[]){
    if (strlen(value) != 16) return 0;

    char temp[3];
    snprintf(temp, 3, "%s", value+14);
    return atoi(temp);
}

int datetime_cmp(char d1 [], char d2[]){ //returns 1 if d1 is more recent, -1 if d2 is more recent and 0 if they're the same
    int len1 = strlen(d1);
    int len2 = strlen(d2);

    int year1=0, year2=0,
        month1=0, month2=0,
        day1=0, day2=0,
        hour1=0, hour2=0,
        minute1=0, minute2=0;

    year1 = get_year(d1);
    year2 = get_year(d2);

    if (year1 > year2) return 1;
    else if (year1 < year2) return -1;

    if (len1==4 || len2==4) return 0;

    month1 = get_month(d1);
    day1 = get_day(d1);
    month2 = get_month(d2);
    day2 = get_day(d2);

    if (month1 > month2) return 1;
    else if (month1 < month2) return -1;

    if (day1 > day2) return 1;
    else if (day1 < day2) return -1;

    if (len1==10 || len2==10) return 0;

    hour1 = get_hour(d1);
    minute1 = get_minute(d1);
    hour2 = get_hour(d2);
    minute2 = get_minute(d2);

    if (hour1 > hour2) return 1;
    else if (hour1 < hour2) return -1;

    if (minute1 > minute2) return 1;
    else if (minute1 < minute2) return -1;

    return 0;
}

long long int datetime_to_minutes(char d[]){
    if (!d) return -1;

    long long int total = (long long int)get_year(d)*365*12*30*60 +
                            (long long int)get_month(d)*12*30*60 +
                            (long long int)get_day(d)*30*60 +
                            (long long int)get_hour(d)*60 +
                            (long long int)get_minute(d);

    return total;
}

int datetime_diff(char d1[], char d2[]){
    return llabs(datetime_to_minutes(d1)-datetime_to_minutes(d2));
}

int date_to_integer(char *dt) {
    int y = atoi(dt);
    int m = atoi(dt + 5);
    int d = atoi(dt + 8);
    return y * 10000 + m * 100 + d;
}

int* get_today() {
    time_t t = time(NULL);
    struct tm tm;
    localtime_r(&t, &tm);

    int* today = malloc(sizeof(int)*3);

    today[0] = tm.tm_year + 1900;
    today[1] = tm.tm_mon + 1;
    today[2] =    tm.tm_mday;

    return today;
}