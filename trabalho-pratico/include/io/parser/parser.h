#ifndef PARSER_H
#define PARSER_H

#include <stdlib.h>
#include <glib.h>
#include <stdio.h>
#include "../../../include/database/database.h"
#include "../../../include/io/file.h"

#define SEPARATOR "\",\""

void parse_model(const char*,
                 const char*,
                 const char*,
                 const char*,
                 int,
                 int,
                 void* (*get_manager)(Database*),
                 void* (*create_model)(char**, int),
                 void (*add_model)(void*,void*),
                 Database*);
int parse_line(char* line, char* tokens[], int num_tokens);
char* string_separator(char** line, const char* separator);
char* trim_quotes_and_newlines(char* line);

#endif
