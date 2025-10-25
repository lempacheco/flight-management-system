#ifndef PARSER_H
#define PARSER_H


#include <stdlib.h>
#include <glib.h>
#include "aeroportos.h"


int parseFile(FILE* file, GHashTable*);
void addAirport(GHashTable* airportHT, Airport* airport);
void constructAirport(char **attributes, GHashTable* airportHT);
GHashTable* airportHTNew();
char* string_separator(char** line, const char* separator);
int parseLine(char* line, char* tokens[], int num_tokens);
/* Airport* airportFromCSV(char* line); */
AirportTypes string2AirportType (char* str);
void printAirport(const Airport* a);
void feeder(char* path, GHashTable* airport);

#endif