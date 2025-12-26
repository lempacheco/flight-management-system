#ifndef OUTPUT_H
#define OUTPUT_H

#include "../../include/models/airport.h"
#include <stdlib.h>

char* format_output_query1(Airport**, int*, int*, char);
char* format_output_query3(Airport**, int*, char);
void write_to_result_file(char*, const char*);

#endif
