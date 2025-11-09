#ifndef UTILS_VALIDATION_H
#define UTILS_VALIDATION_H

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>


int validate_parameter_empty(char**, int);
void write_to_error_file(FILE* errors_file, char** attributes, int size_attributes);

#endif
