#ifndef QUERY1_H
#define QUERY1_H


#include <stdlib.h>
#include <string.h>
#include <glib.h>
#include <stdio.h>

#include "../models/airport.h"
#include "../loader/loader.h"
#include "../parser/parser.h"
#include "../database/database.h"
#include "../validations/utils_validation.h"
#include "../validations/airport_validation.h"

typedef struct query1_result{
    char code[4];
    const char *name;
    const char *city;
    const char *country;
    const char *type;
    int valid;
} Query1Result;

Query1Result query1(AirportManager*, const char[]);
/*
const char* get_q1_code(const Query1Result*);
const char* get_q1_city(const Query1Result*);
const char* get_q1_name(const Query1Result*);
const char* get_q1_country(const Query1Result*);
const char* get_q1_type(const Query1Result*);

int get_q1_valid (const Query1Result*);
 */
#endif