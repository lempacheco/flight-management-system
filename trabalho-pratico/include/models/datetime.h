#ifndef DATAS_H
#define DATAS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* HELPERS */
int datetime_cmp(char [], char []);
int get_year(char []);
int get_month(char []);
int get_day(char []);
int get_hour(char []);
int get_minute(char []);


int datetime_diff(char d1[], char d2[]);

#endif
