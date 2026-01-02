#ifndef QUERIES_UTILS_H
#define QUERIES_UTILS_H


#include <stdlib.h>
#include <glib.h>
#include <stdio.h>

#include "../loader/loader.h"
#include "../io/parser/parser.h"
#include "../io/output.h"
#include "query1.h"
#include "query2.h"
#include "query3.h"
#include "query4.h"
#include "query5.h"
#include "query6.h"

void execute_command(Database*, const char*);
void execute_query1(Database*, char**, char*, int, char);
void execute_query2(Database*, char**, char*, int, char);
void execute_query3(Database*, char**, char*, int, char);
void execute_query4(Database*, char**, char*, int, char);
void execute_query5(Database*, char**, char*, int, char);
void execute_query6(Database*, char**, char*, int, char);



#endif
