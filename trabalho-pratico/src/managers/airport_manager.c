#include "../../include/managers/airport_manager.h"

GHashTable* airport_ht_new(){
    GHashTable* airport_ht = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_airport
    );
    return airport_ht;
}

void add_airport(GHashTable* airport_ht, Airport* airport){
	char* id = g_strdup(get_airport_code(airport));
	g_hash_table_insert(airport_ht, id, airport);
}
