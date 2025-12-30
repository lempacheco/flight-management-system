#ifndef PARSER_H
#define PARSER_H

#include <stdlib.h>
#include <glib.h>
#include <stdio.h>
#include "time.h"
#include "../../../include/database/database.h"
#include "../../../include/io/file.h"
#include "../../../include/validations/passenger_validation.h"
#include "../../../include/validations/reservation_validation.h"

#define SEPARATOR "\",\""

typedef enum modelType{
    AIRCRAFT, AIRPORT, FLIGHT, PASSENGER, RESERVATION
}ModelType;

void parse_model(const char*,
                 const char*,
                 const char*,
                 const char*,
                 int,
                 int,
                 ModelType,
                 Database*);
char* trim_field_inplace(char *start, char *end);
int parse_line(char* line, char* tokens[], int num_tokens);
char* string_separator(char** line, const char* separator);
char* trim_quotes_and_newlines(char* line);
int parse_command(char* line, char* tokens[], int num_tokens);

// AUX
char* get_week_by_datetime(Datetime*);
void update_week(ReservationManager*, const char*, float, char*);


#endif
