#include "../../include/managers/flight_manager.h"

GHashTable* flight_ht_new(){
    GHashTable* flight_ht = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_flight
    );
    return flight_ht;
}

void add_flight(GHashTable* flight_ht, Flight* flight){
    char* id = g_strdup(get_flight_id(flight));
    g_hash_table_insert(flight_ht, id, flight);
}