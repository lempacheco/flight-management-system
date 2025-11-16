#ifndef QUERY3_H
#define QUERY3_H

#include <glib.h>
#include "../models/flight.h"
#include "../models/airport.h"
#include "../models/datetime.h"
#include "../loader/loader.h"

typedef struct q3Data Q3Data;

typedef struct maxData MaxData;

typedef struct query3_result {
    Airport *airport;  // aeroporto mais frequente (ou NULL)
    int count;         // nº de voos que partiram dele
    int valid;    // 0 = imprime só "\n", 1 = tem dados
} Query3Result;

Query3Result query3(Datetime*, Datetime*, FlightManager*, AirportManager*);
void count_origins(gpointer, gpointer, gpointer);
char* find_most_common_origin(GHashTable*, MaxData*);
void max_count(gpointer, gpointer, gpointer);

#endif
