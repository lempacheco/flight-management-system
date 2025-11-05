#ifndef PARSER_H
#define PARSER_H


#include <stdlib.h>
#include <glib.h>
#include <stdio.h>

int parse_line(char* line, char* tokens[], int num_tokens);
char* string_separator(char** line, const char* separator);
char* trim_quotes_and_newlines(char* line);

#endif
