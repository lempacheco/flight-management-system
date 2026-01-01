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
#define WEEK_KEY_SIZE 50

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

int parse_line(char* line, char* tokens[], int num_tokens);
char* string_separator(char** line, const char* separator);
char* trim_quotes_and_newlines(char* line);
int parse_command(char* line, char* tokens[], int num_tokens);

// AUX
void get_week_by_datetime(Datetime* departure, char out[WEEK_KEY_SIZE]);

void update_week(ReservationManager* reservation_manager,
                 const char* doc,
                 float price,
                 const char* week_key);


#endif
