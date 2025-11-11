#include "../../include/managers/passenger_manager.h"

GHashTable* passenger_ht_new(){
    GHashTable* passenger_ht = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_passenger
    );
    return passenger_ht;
}

void add_passenger(GHashTable* passenger_ht, Passenger* passenger){
	char* id = g_strdup(get_passenger_doc_number(passenger));
	g_hash_table_insert(passenger_ht, id, passenger);
}