#ifndef PARSER_H
#define PARSER_H


#include <stdlib.h>
#include <glib.h>
#include "aeroportos.h"

char *myStrsep(char **stringp, char delim);
int parseLine (char *line, char* tokens[], int nTokens, char delim);
int parseFile(FILE* file, char delim, GHashTable*);
void addAirport(GHashTable* airportHT, Airport* airport);
void constructAirport(char **attributes, GHashTable* airportHT);
GHashTable* airportHTNew();
void feeder(char*, GHashTable*);

#endif