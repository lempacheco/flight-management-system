#ifndef QUERIES_UTILS_H
#define QUERIES_UTILS_H


#include <stdlib.h>
#include <glib.h>
#include <stdio.h>

#include "../loader/loader.h"
#include "../io/parser/parser.h"
#include "query1.h"
#include "query2.h"
#include "query3.h"

int parse_command(char*, char**, int);
void execute_command(Database*, const char*);
char* create_filename_results(char* results_path, int command_number);


#endif
