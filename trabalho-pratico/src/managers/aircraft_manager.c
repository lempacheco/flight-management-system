#include "../../include/managers/aircraft_manager.h"

GHashTable* aircraft_ht_new(){
    GHashTable* aircraft_ht = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_aircraft
    );
    return aircraft_ht;
}

void add_aircraft(GHashTable* aircraft_ht, Aircraft* aircraft){
	char* id = g_strdup(get_aircraft_identifier(aircraft));
	g_hash_table_insert(aircraft_ht, id, aircraft);
}