#include <stdio.h>
#include <stdlib.h>
#include <string.h>

FILE* open_file(const char*, const char*);
void write_to_errors_file(FILE*, char**, int);
char* create_file_path(const char*, const char*);
char* create_results_file_path(const char*, int);
int compare_files(char[], char[]);
