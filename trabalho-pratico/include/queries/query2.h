#ifndef QUERY2_H
#define QUERY2_H


#include <stdlib.h>
#include <glib.h>
#include <stdio.h>

#include "../models/aeronaves.h"
#include "../models/voos.h"
#include "../loader/aircraft_loader.h"

void query2(GHashTable*, GHashTable*, int, char*, const char*);
int make_aircraft_list_hash_table(GList*, GHashTable*, GHashTable*, char*);
void aircraft_list_insert(GHashTable*, Aircraft*);
void create_array(gpointer, gpointer, gpointer);
gint compare_identifier(gconstpointer, gconstpointer);
gint compare_flight_count(gconstpointer, gconstpointer);
void write_query2(GArray*, const char*, int);

#endif