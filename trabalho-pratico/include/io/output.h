#ifndef OUTPUT_H
#define OUTPUT_H

#include "../../include/models/airport.h"
#include "../../include/models/aircraft.h"
#include "../../include/models/passenger.h"
#include <stdlib.h>
#include <glib.h>

char* format_output_query1(Airport**, int*, int*, char);
char* format_output_query2(int*, Aircraft***, int**, char);
char* format_output_query3(Airport**, int*, char);
char* format_output_query4 (Passenger**, int*, char);
char* format_output_query5(char**, int*, float*, int, int, char);
char* format_output_query6(char*, int*, char);
void write_to_result_file(char*, const char*);

#endif
