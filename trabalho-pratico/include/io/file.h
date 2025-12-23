#include <stdio.h>
#include <stdlib.h>
#include <string.h>

FILE* open_file(const char*, const char*);
void write_to_errors_file(FILE*, char**, int);
char* create_path(const char*, const char*);
